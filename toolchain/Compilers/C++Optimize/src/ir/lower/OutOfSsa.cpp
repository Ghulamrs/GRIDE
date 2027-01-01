// **Out of SSA** (the design's pass 11; Lowering.h's contract): conventional SSA by the first step of Boissinot et
// al. (2009) - critical edges into a block with phis split, a phi's operands copied at the ends of the predecessors
// and its result copied after the phis - and lowerUnit, which takes each function of the unit there and allocates
// it (RegAlloc.cpp) for the generator. The code is c90's.

#include "Lowering.h"

#include "../analysis/Dom.h"
#include "../loop/Loops.h"

namespace ir {

namespace {

// A pure instruction of p computed for a phi of p's one successor alone moves down to just before p's jump: what it
// reads is then dead where it is defined (its last use is the instruction itself), so the allocator can give it the
// same register - a loop's `sp + 1` written over sp, not into another register copied back at the join.
void sinkPhiOperands(Block *p) {
    Inst *t = p->terminator();
    if (t == nullptr || t->numTargets() != 1) return;
    Block *s = t->target(0);
    if (s->first() == nullptr || !s->first()->isPhi()) return;
    SmallVec<Inst *, 4> down;
    for (Inst *i = p->first(); i != nullptr && i != t; i = i->next())
        if (!i->isPhi() && i->isPure() && i->uses().size() == 1 && i->uses()[0].user->isPhi() &&
            i->uses()[0].user->parent() == s && i->next() != t)
            down.push_back(i);
    for (Inst *i : down) {
        p->unlink(i);
        p->insertBefore(i, t);
    }
}

// The copy of a phi's result (made at the top of its block) whose only use is a copy into a successor's phi at the
// block's end: the later copy reads the phi itself and the first goes - one move on the edge instead of two. The
// phi's group has no other member live in its own block, so the phi may live to the end; not when the block jumps
// to itself, where its own phi's operand copy may stand before the copy that reads the phi.
bool foldCopyChains(Function &f, Block *b) {
    Inst *t = b->terminator();
    if (t == nullptr) return false;
    for (Block *s : t->targets())
        if (s == b) return false;
    bool changed = false;
    for (Inst *c = b->firstNonPhi(); c != nullptr && c != t; c = c->next()) {
        if (c->op() != Op::Copy || c->uses().size() != 1) continue;
        Inst *phi = c->op(0)->isInst() ? static_cast<Inst *>(c->op(0)) : nullptr;
        if (phi == nullptr || !phi->isPhi() || phi->parent() != b) continue;
        Inst *u = c->uses()[0].user;
        if (u->op() != Op::Copy || u->parent() != b || u->uses().size() != 1 || !u->uses()[0].user->isPhi()) continue;
        u->setOp(0, phi);
        changed = true;
    }
    for (Inst *c = b->firstNonPhi(); c != nullptr && c != t;) {
        Inst *n = c->next();
        if (c->op() == Op::Copy && !c->hasUses() && c->op(0)->isInst() && static_cast<Inst *>(c->op(0))->isPhi()) f.erase(c);
        c = n;
    }
    return changed;
}

// A compare only its block's branch or a select of the block reads goes down to just before that one: with a loop's
// other counters stepped between the two, its flags were gone and its value was made, kept and tested again.
void sinkCompares(Block *b) {
    for (Inst *c = b->first(), *next; c != nullptr; c = next) {
        next = c->next();
        if ((c->op() != Op::ICmp && c->op() != Op::FCmp) || c->uses().size() != 1) continue;
        Inst *user = c->uses()[0].user;
        if (user->parent() != b || c->uses()[0].index != 0 || c->next() == user) continue;
        if (user->op() != Op::CondBr && user->op() != Op::Select) continue;
        b->unlink(c);
        b->insertBefore(c, user);
    }
}

// **A critical edge that only brings a constant to its block's one phi needs no block of its own**: the constant is
// put in place before the branch (`x = 1; if (n == 3) goto join;`), and the way that does not take it overwrites it.
// Not on a way out of a loop, where every turn would pay for the last.
class EdgeConstants {
public:
    explicit EdgeConstants(Function &f) : f_(f) {}
    bool take(Block *p, Block *b, unsigned k) {
        Inst *phi = b->first();
        if (phi->next() == nullptr || phi->next()->isPhi() || !phi->op(k)->isConstInt()) return false;
        Inst *t = p->terminator();
        if (t->op() != Op::CondBr) return false;
        if (!loops_) {
            dom_.reset(new DomTree(f_));
            loops_.reset(new LoopInfo(f_, *dom_));
        }
        if (loops_->loopOf(p) != loops_->loopOf(b)) return false;
        Inst *test = t->op(0)->isInst() ? static_cast<Inst *>(t->op(0)) : nullptr;
        Inst *c = f_.newInst(Op::Copy, phi->type());
        c->addOp(phi->op(k));
        p->insertBefore(c, test != nullptr && test->next() == t && !test->isPhi() ? test : t);
        phi->setOp(k, c);
        return true;
    }

private:
    Function &f_;
    std::unique_ptr<DomTree> dom_;
    std::unique_ptr<LoopInfo> loops_;
};

} // namespace

bool toConventionalSsa(Function &f) {
    bool changed = false;
    EdgeConstants constants(f);
    for (std::size_t k = 0; k < f.numBlocks(); k++) sinkPhiOperands(f.block(k));
    for (Block *b : f.blockList()) {
        if (b->first() == nullptr || !b->first()->isPhi()) continue;
        // a critical edge into b: a block of its own for the copies
        if (b->numPreds() > 1)
            for (unsigned k = 0; k < b->numPreds(); k++) {
                Block *p = b->preds()[k];
                Inst *t = p->terminator();
                if (t->numTargets() < 2) continue;
                if (constants.take(p, b, k)) { changed = true; continue; }
                for (unsigned e = 0; e < t->numTargets(); e++)
                    if (t->target(e) == b && b->preds()[k] == p) {
                        splitEdge(p, e);
                        changed = true;
                        break;
                    }
            }
        for (Inst *phi : b->phis()) {
            for (unsigned k = 0; k < phi->numOps(); k++) {
                Block *p = b->preds()[k];
                // an operand computed in this predecessor for the phi alone needs no copy: it lives from its
                // definition to the end of p, where no other member of the phi's group is live (the phi itself only
                // until its own copy at the top of b, the other operands in their own predecessors), so it can be
                // computed straight into the group's place
                Inst *src = phi->op(k)->isInst() ? static_cast<Inst *>(phi->op(k)) : nullptr;
                if (src != nullptr && !src->isPhi() && src->parent() == p && src->uses().size() == 1 &&
                    (p->terminator()->numTargets() == 1 || src->op() == Op::Copy))
                    continue;
                Inst *c = f.newInst(Op::Copy, phi->type());
                c->addOp(phi->op(k));
                p->insertBefore(c, p->terminator());
                phi->setOp(k, c);
            }
            Inst *own = f.newInst(Op::Copy, phi->type());
            Inst *before = b->firstNonPhi();
            b->insertBefore(own, before);
            phi->replaceAllUsesWith(own);
            own->addOp(phi);
            changed = true;
        }
    }
    for (std::size_t k = 0; k < f.numBlocks(); k++) changed |= foldCopyChains(f, f.block(k));
    return changed;
}

std::unique_ptr<LoweredUnit> lowerUnit(std::unique_ptr<Module> m, std::unique_ptr<TargetInfo> target, bool check,
                                       std::ostream &diag, bool dump, int level) {
    std::unique_ptr<LoweredUnit> u(new LoweredUnit);
    for (std::unique_ptr<Function> &f : m->functions) {
        if (target->comparesSetFlags())
            for (std::size_t k = 0; k < f->numBlocks(); k++) sinkCompares(f->block(k));
        toConventionalSsa(*f);
        f->renumber();
        std::string why;
        if (check && !verify(*f, &why)) {
            diag << "cpp11: the IR is wrong after out of SSA: " << why << "\n";
            print(diag, *f);
            return nullptr;
        }
        LoweredFunction lf;
        lf.function = f.get();
        lf.allocation = allocateRegisters(*f, *target);
        if (level >= 2 && lf.allocation.spillSlots > 0 && splitSpilled(*f, *target, lf.allocation) > 0 && check &&
            !verify(*f, &why)) {
            diag << "cpp11: the IR is wrong after splitting: " << why << "\n";
            print(diag, *f);
            return nullptr;
        }
        if (check && !checkAllocation(*f, *target, lf.allocation, &why)) {
            diag << "cpp11: the allocation is wrong: " << why << "\n";
            print(diag, *f);
            return nullptr;
        }
        if (dump) {
            diag << "; after ra\n";
            print(diag, *f);
            int spilled = 0;
            for (std::size_t v = 0; v < lf.allocation.reg.size(); v++) {
                const int r = lf.allocation.reg[v];
                if (r == -2) continue;
                if (r == -1) spilled++;
                diag << ";   %" << v << " " << (r >= 0 ? target->registers()[static_cast<std::size_t>(r)].name
                                                         : "spill " + std::to_string(lf.allocation.spill[v])) << "\n";
            }
            diag << "; " << spilled << " spilled, " << lf.allocation.spillSlots << " spill slots\n";
        }
        u->functions[f->name()] = lf;
    }
    u->module = std::move(m);
    u->target = std::move(target);
    return u;
}

} // namespace ir
