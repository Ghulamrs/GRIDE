// **Unrolling** (the design's pass 8 and the C6747's -O2 loop shaping).
//
// Full unrolling ("unroll", -O1): an innermost loop tested at the bottom whose trip count is a constant of at most
// 16 turns, and whose turns together come to at most 128 instructions that do not fold away (what is computed from
// the counters alone becomes constants once each copy knows its turn), is written out turn after turn - the loop
// and its test are gone, and each copy's addresses and counters are constants for the clean-up to fold. The scheme
// of LLVM's LoopFullUnroll and GCC's cunroll (their thresholds' shape, c90's numbers).
//
// Runtime unrolling ("unroll-rt", -O2, when the target unrolls for a pipeliner - the C6747): a one-block innermost
// loop with a trip count known before it (Scev's tripCountValue: any constant step, or an invariant step known
// positive) runs its first count mod U turns in a copy of itself (a prologue loop counted down), then the rest U
// turns at a time in a body holding U copies, which tests only once, at the end of each group - the original test,
// unchanged, since a group always holds whole turns. U is the target's factor (2 or 4). A constant count that U
// divides needs no prologue. This gives the pipeliner U independent turns to overlap and the widening pairs of
// adjacent accesses (LDDW/STDW). The scheme of LLVM's runtime LoopUnroll (here with the remainder first, as GCC's
// unroller places it); the code is the project's own.

#include "Scev.h"

#include "../Pipeline.h"
#include "../Target.h"
#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <unordered_map>
#include <unordered_set>

namespace ir {

namespace {

const int kFullTurns = 16;
const int kFullInsts = 128;
const int kFullBody = 64;           // a body larger than this is not written out at all
const int kRuntimeBody = 96;        // nor unrolled at run time (matmul's j loop with its k loop written out: 85)

// Instructions of the loop that do not fold once the counters are constants: the counters are the header phis that
// start from a constant and step by what folds; an instruction folds when every operand is a constant or folds.
int unfoldedCost(const Loop &l) {
    Block *h = l.header(), *ph = l.preheader(), *lt = l.latch();
    const unsigned pi = static_cast<unsigned>(h->predIndex(ph)), li = static_cast<unsigned>(h->predIndex(lt));
    std::unordered_set<const Value *> folds;
    for (Inst *phi : h->phis())
        if (phi->op(pi)->isConst()) folds.insert(phi);
    for (int round = 0; round < 8; round++) {
        std::unordered_set<const Value *> now(folds.begin(), folds.end());
        for (Block *b : l.blocks())
            for (Inst *i = b->firstNonPhi(); i != nullptr && !i->isTerminator(); i = i->next()) {
                if (!i->isPure()) continue;
                bool all = i->numOps() > 0;
                for (Value *v : i->ops())
                    if (!v->isConst() && now.count(v) == 0) { all = false; break; }
                if (all) now.insert(i);
            }
        bool stable = true;
        for (Inst *phi : h->phis())
            if (now.count(phi) != 0 && !phi->op(li)->isConst() && now.count(phi->op(li)) == 0) {
                now.erase(phi);
                stable = false;
            }
        folds.swap(now);
        if (stable) break;
    }
    int cost = 0;
    for (Block *b : l.blocks())
        for (Inst *i = b->firstNonPhi(); i != nullptr && !i->isTerminator(); i = i->next())
            if (folds.count(i) == 0) cost++;
    return cost;
}

// The loop's instructions used outside it, with each use.
struct OutsideUse { Inst *user; unsigned index; Inst *def; };

std::vector<OutsideUse> outsideUses(const Loop &l, const std::unordered_set<const Block *> &inside) {
    std::vector<OutsideUse> out;
    for (Block *b : l.blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            for (const Use &u : i->uses())
                if (inside.count(u.user->parent()) == 0) out.push_back(OutsideUse{ u.user, u.index, i });
    return out;
}

bool fullUnroll(Function &f, Loop &l) {
    Block *ph = l.preheader(), *lt = l.latch(), *h = l.header();
    Block *e = l.latchExit();
    if (ph == nullptr || e == nullptr || !l.innermost()) return false;
    for (Block *b : l.blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->op() == Op::Switch) return false;
    const std::size_t body = l.instCount();
    if (body > static_cast<std::size_t>(kFullBody)) return false;
    const std::int64_t turns = constantTripCount(f, l, kFullTurns);
    if (turns < 1) return false;
    if (turns > 1 && unfoldedCost(l) * turns > kFullInsts) return false;
    const int n = static_cast<int>(turns);
    const unsigned li = static_cast<unsigned>(h->predIndex(lt));
    const std::vector<Block *> blocks = l.blocks();
    Block *after = nullptr;
    for (std::size_t k = 0; k < f.numBlocks(); k++)
        for (Block *b : blocks)
            if (f.block(k) == b) after = b;
    std::vector<ValueMap> maps(1);
    std::vector<Block *> heads(1, h), latches(1, lt);
    std::unordered_set<const Block *> inside(blocks.begin(), blocks.end());
    for (int t = 1; t < n; t++) {
        ValueMap m;
        for (Inst *phi : h->phis()) m[phi] = mapped(maps[t - 1], phi->op(li));
        std::unordered_map<const Block *, Block *> bm;
        std::vector<Block *> copies = cloneBlocks(f, blocks, after, m, bm);
        after = copies.back();
        inside.insert(copies.begin(), copies.end());
        maps.push_back(m);
        heads.push_back(bm[h]);
        latches.push_back(bm[lt]);
    }
    // the copies in a row: each latch jumps to the next copy's header, the last one's to the exit
    for (int t = 0; t < n; t++) {
        Block *b = latches[t];
        Inst *term = b->terminator();
        const unsigned hi = term->target(0) == heads[t] ? 0u : 1u;
        if (t + 1 < n) {
            removeEdge(b, 1);
            removeEdge(b, 0);
            Inst *br = f.newInst(Op::Br, voidTy());
            br->addTarget(heads[t + 1]);
            replaceTerminator(b, br);
            heads[t + 1]->addPred(b);
        } else {
            removeEdge(b, hi);
            Inst *br = f.newInst(Op::Br, voidTy());
            br->addTarget(e);
            replaceTerminator(b, br);
        }
    }
    const std::vector<OutsideUse> outs = outsideUses(l, inside);    // while the header's phis are still there
    // the first copy's counters start where they start
    ValueMap starts;
    for (Inst *phi : h->phis()) {
        Value *v = phi->op(0);
        if (v == phi) v = f.undef(phi->type());
        starts[phi] = v;
        phi->replaceAllUsesWith(v);
        f.erase(phi);
    }
    // after the loop, the last turn's values
    for (const OutsideUse &u : outs) u.user->setOp(u.index, mapped(starts, mapped(maps[n - 1], u.def)));
    // the copies of a one-block loop in one block, so that a loop around it can be unrolled again (unroll-rt)
    for (int t = 1; t < n; t++) mergeIntoPredecessor(f, heads[t]);
    mergeIntoPredecessor(f, h);
    mergeIntoPredecessor(f, e);
    return true;
}

bool fullUnrollPass(Function &f, PassContext &cx) {
    bool changed = formLoops(f);
    for (int guard = 0; guard < 256; guard++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        bool did = false;
        for (Loop *l : li.postOrder())
            if (fullUnroll(f, *l)) { did = true; break; }
        if (!did) break;
        changed = true;
        // each copy's counters folded and the copies' dead tests gone (T1's Simplify), before the next loop is weighed
        simplify(f, cx);
        formLoops(f);
    }
    return changed;
}

// ---- runtime unrolling -------------------------------------------------------------------------------------------
bool runtimeUnroll(Function &f, const LoopInfo &li, Loop &l, int u, std::unordered_set<const Block *> &done) {
    Block *b = l.header(), *ph = l.preheader();
    if (l.blocks().size() != 1 || ph == nullptr || l.latch() != b || l.latchExit() == nullptr) return false;
    if (b->size() > static_cast<std::size_t>(kRuntimeBody)) return false;
    for (Inst *i = b->first(); i != nullptr; i = i->next())
        if (i->op() == Op::Call || i->op() == Op::Switch) return false;
    ExitTest t;
    if (!findExitTest(l, &t)) return false;
    // a constant count: whether U divides it (the count found by folding alone)
    Value *k = tripCountValue(f, li, l, t, nullptr);
    std::int64_t known = -1;
    if (ConstInt *c = asInt(k)) known = c->value();
    if (known >= 0 && known < 2 * u) return false;
    const unsigned exitIdx = b->terminator()->target(0) == b ? 1u : 0u;
    Block *e = b->terminator()->target(exitIdx);
    // the count before the loop (nothing is added when it cannot be computed: then no unrolling)
    Value *cnt = known >= 0 ? f.constInt(i64(), known) : nullptr;
    if (cnt == nullptr) {
        // try on a block of its own first, so that a failure leaves the preheader untouched
        Block *probe = f.newBlock();
        Inst *pbr = f.newInst(Op::Unreachable, voidTy());
        probe->append(pbr);
        Value *c = tripCountValue(f, li, l, t, probe);
        if (c == nullptr) {
            while (Inst *i = probe->first()) {
                if (i->hasUses()) i->replaceAllUsesWith(f.undef(i->type()));
                f.erase(i);
            }
            f.eraseBlock(probe);
            return false;
        }
        while (Inst *i = probe->first()) {
            if (i->isTerminator()) { f.erase(i); continue; }
            probe->unlink(i);
            ph->insertBefore(i, ph->terminator());
        }
        f.eraseBlock(probe);
        cnt = c;
    }
    // a dedicated exit with no phis, so that the values used after the loop can merge there
    if (e->numPreds() != 1) e = splitEdge(b, exitIdx);
    foldSinglePhis(f, e);
    const unsigned pi = static_cast<unsigned>(b->predIndex(ph));
    const unsigned li2 = static_cast<unsigned>(b->predIndex(b));
    std::vector<Inst *> phis = b->phis();
    std::unordered_set<const Block *> inside;
    inside.insert(b);
    std::vector<OutsideUse> outs = outsideUses(l, inside);
    std::vector<Inst *> body;
    for (Inst *i = b->firstNonPhi(); i != b->terminator(); i = i->next()) body.push_back(i);
    Inst *term = b->terminator();

    const bool prologue = known < 0 || known % u != 0;
    Block *m = nullptr;
    ValueMap pm;              // values on leaving the prologue
    if (prologue) {
        // P: rem = cnt & (U-1); the prologue when rem != 0, else straight on
        Block *pph = f.newBlock(), *pro = f.newBlock();
        m = f.newBlock();
        f.moveBlockAfter(pph, ph);
        f.moveBlockAfter(pro, pph);
        f.moveBlockAfter(m, pro);
        done.insert(pro);
        pph->sealed = pro->sealed = m->sealed = true;
        Inst *rem = f.newInst(Op::And, i64());
        rem->addOp(cnt);
        rem->addOp(f.constInt(i64(), u - 1));
        ph->insertBefore(rem, ph->terminator());
        Inst *remz = f.newInst(Op::ICmp, i1());
        remz->setPred(Pred::Eq);
        remz->addOp(rem);
        remz->addOp(f.constInt(i64(), 0));
        ph->insertBefore(remz, ph->terminator());
        Inst *mz = f.newInst(Op::ICmp, i1());
        mz->setPred(Pred::Eq);
        mz->addOp(cnt);
        mz->addOp(rem);
        ph->insertBefore(mz, ph->terminator());
        // the prologue loop: the body once more, counted down from rem
        for (Inst *phi : phis) {
            Inst *np = f.newInst(Op::Phi, phi->type());
            pro->append(np);
            pm[phi] = np;
        }
        for (Inst *i : body) {
            Inst *c = cloneInst(f, i, pm);
            pro->append(c);
            pm[i] = c;
        }
        // the prologue's own count
        Inst *cp = f.newInst(Op::Phi, i64());
        pro->insertBefore(cp, pro->first());
        Inst *cn = f.newInst(Op::Add, i64());
        cn->addOp(cp);
        cn->addOp(f.constInt(i64(), -1));
        pro->append(cn);
        Inst *cz = f.newInst(Op::ICmp, i1());
        cz->setPred(Pred::Ne);
        cz->addOp(cn);
        cz->addOp(f.constInt(i64(), 0));
        pro->append(cz);
        Inst *pbr = f.newInst(Op::CondBr, voidTy());
        pbr->addOp(cz);
        pbr->addTarget(pro);
        pbr->addTarget(m);
        pro->append(pbr);
        Inst *jb = f.newInst(Op::Br, voidTy());
        jb->addTarget(pro);
        pph->append(jb);
        // the preheader: on rem
        Inst *old = ph->terminator();
        f.erase(old);
        Inst *g = f.newInst(Op::CondBr, voidTy());
        g->addOp(remz);
        g->addTarget(m);
        g->addTarget(pph);
        ph->append(g);
        pph->addPred(ph);
        pro->addPred(pph);
        pro->addPred(pro);
        m->addPred(ph);
        m->addPred(pro);
        for (Inst *phi : phis) {
            Inst *np = static_cast<Inst *>(pm[phi]);
            np->addOp(phi->op(pi));
            np->addOp(mapped(pm, phi->op(li2)));
        }
        cp->addOp(rem);
        cp->addOp(cn);
        // m: the counters' values for the loop (after the prologue's last turn: their next values), and the values
        // used after the loop as the prologue's last turn left them (for the way to the exit when no group is left;
        // the way from the preheader always goes on into the loop)
        ValueMap mv, lo;
        for (Inst *phi : phis) {
            Inst *x = f.newInst(Op::Phi, phi->type());
            x->addOp(phi->op(pi));
            x->addOp(mapped(pm, phi->op(li2)));
            m->append(x);
            mv[phi] = x;
        }
        for (const OutsideUse &o : outs)
            if (lo.count(o.def) == 0) {
                Inst *x = f.newInst(Op::Phi, o.def->type());
                x->addOp(f.undef(o.def->type()));
                x->addOp(mapped(pm, o.def));
                m->append(x);
                lo[o.def] = x;
            }
        Block *mph = f.newBlock();
        mph->sealed = true;
        f.moveBlockAfter(mph, m);
        Inst *mb = f.newInst(Op::CondBr, voidTy());
        mb->addOp(mz);
        mb->addTarget(e);
        mb->addTarget(mph);
        m->append(mb);
        Inst *jl = f.newInst(Op::Br, voidTy());
        jl->addTarget(b);
        mph->append(jl);
        mph->addPred(m);
        b->replacePred(pi, mph);
        for (Inst *phi : phis) phi->setOp(pi, mv[phi]);
        pm.swap(lo);          // from here, pm: the values on the way from m to the exit
    }
    // the body U times in the block; the test of the last copy decides
    std::vector<ValueMap> maps(1);
    for (int c = 1; c < u; c++) {
        ValueMap mm;
        for (Inst *phi : phis) mm[phi] = mapped(maps[c - 1], phi->op(li2));
        for (Inst *i : body) {
            Inst *x = cloneInst(f, i, mm);
            b->insertBefore(x, term);
            mm[i] = x;
        }
        maps.push_back(mm);
    }
    const ValueMap &last = maps[u - 1];
    for (Inst *phi : phis) phi->setOp(li2, mapped(last, phi->op(li2)));
    term->setOp(0, mapped(last, term->op(0)));
    // after the loop: the last copy's values, or (prologue) the values m had when no group ran
    if (prologue) {
        e->addPred(m);
        std::unordered_map<const Inst *, Value *> merged;
        for (const OutsideUse &o : outs) {
            Value *&x = merged[o.def];
            if (x == nullptr) {
                Inst *ph2 = f.newInst(Op::Phi, o.def->type());
                for (Block *p : e->preds()) ph2->addOp(p == m ? pm[o.def] : mapped(last, o.def));
                e->insertBefore(ph2, e->first());
                x = ph2;
            }
            o.user->setOp(o.index, x);
        }
    } else {
        for (const OutsideUse &o : outs) o.user->setOp(o.index, mapped(last, o.def));
    }
    return true;
}

bool runtimeUnrollPass(Function &f, PassContext &cx) {
    if (!shapeForPipeliner(cx.target, cx.level)) return false;
    const int u = pipelinerUnrollFactor(cx.target);
    bool changed = formLoops(f);
    std::unordered_set<const Block *> done;
    for (int guard = 0; guard < 256; guard++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        bool did = false;
        for (Loop *l : li.postOrder()) {
            if (!l->innermost() || done.count(l->header()) != 0) continue;
            done.insert(l->header());
            if (runtimeUnroll(f, li, *l, u, done)) { did = true; break; }
        }
        if (!did) break;
        changed = true;
        formLoops(f);
    }
    return changed;
}

RegisterPass regUnroll("unroll", Stage::Loop, 1, fullUnrollPass, 50);
RegisterPass regUnrollRt("unroll-rt", Stage::Loop, 2, runtimeUnrollPass, 60);

} // namespace

} // namespace ir
