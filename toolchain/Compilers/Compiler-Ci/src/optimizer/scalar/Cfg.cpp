// **SimplifyCfg** (the design's passes 3 and 10): branches on constants made jumps, unreachable blocks removed, a
// block merged into its only predecessor, blocks that only jump on skipped, and a diamond or triangle whose arms
// compute a few cheap values turned into selects (phi-to-select: the -O1 if-conversion the target's cheapSelect and
// ifConvertLimit allow), and a select on a condition the way in has already decided made the value it picks there
// (a phi when the ways in differ). It runs to a fixed point. The scheme is the usual one (LLVM's SimplifyCFG, GCC's cfgcleanup
// and phiopt); written here for this IR.

#include "Passes.h"

namespace ir {

namespace {

// A terminator on a constant: a jump to the one target it takes, the other edges removed.
bool foldBranch(Function &f, Block *b) {
    Inst *t = b->terminator();
    if (t == nullptr) return false;
    Block *keep = nullptr;
    if (t->op() == Op::CondBr) {
        if (t->target(0) == t->target(1)) keep = t->target(0);
        else if (ConstInt *c = asInt(t->op(0))) keep = t->target(c->value() != 0 ? 0 : 1);
        else if (t->op(0)->isUndef()) keep = t->target(1);
    } else if (t->op() == Op::Switch) {
        if (ConstInt *c = asInt(t->op(0))) {
            keep = t->target(0);
            for (std::size_t k = 0; k < t->caseValues.size(); k++)
                if (normalize(t->caseValues[k], t->op(0)->type().bits(f.module()->ptrBits())) == c->value()) {
                    keep = t->target(static_cast<unsigned>(k + 1));
                    break;
                }
        } else if (t->numTargets() == 1) {
            keep = t->target(0);
        } else {
            bool same = true;
            for (unsigned k = 1; k < t->numTargets(); k++) same = same && t->target(k) == t->target(0);
            if (same) keep = t->target(0);
        }
    }
    if (keep == nullptr) return false;
    // every edge but one to keep removed (keep's phis keep the operand of the edge left)
    bool kept = false;
    for (unsigned k = t->numTargets(); k-- > 0;) {
        if (t->target(k) == keep && !kept) { kept = true; continue; }
        removeEdge(b, k);
    }
    Inst *br = f.newInst(Op::Br, voidTy());
    br->addTarget(keep);
    replaceTerminator(b, br);
    return true;
}

// b's only predecessor jumps to b alone: b's instructions moved to the end of it.
bool mergeIntoPred(Function &f, Block *b) {
    if (b == f.entry() || b->numPreds() != 1) return false;
    Block *p = b->preds()[0];
    if (p == b) return false;
    Inst *pt = p->terminator();
    if (pt == nullptr || pt->op() != Op::Br) return false;
    for (Inst *phi : b->phis()) {
        phi->replaceAllUsesWith(phi->op(0) != phi ? phi->op(0) : f.undef(phi->type()));
        f.erase(phi);
    }
    f.erase(pt);
    while (Inst *i = b->first()) {
        b->unlink(i);
        p->append(i);
    }
    if (Inst *t = p->terminator())
        for (Block *s : t->targets())
            for (unsigned k = 0; k < s->numPreds(); k++)
                if (s->preds()[k] == b) s->replacePred(k, p);
    b->removePred(0);
    f.eraseBlock(b);
    return true;
}

// b holds only a jump to s: each predecessor jumps to s itself, when s's phis allow it.
bool skipForwarder(Function &f, Block *b) {
    if (b == f.entry() || b->first() != b->last()) return false;
    Inst *t = b->terminator();
    if (t == nullptr || t->op() != Op::Br) return false;
    Block *s = t->target(0);
    if (s == b || b->numPreds() == 0) return false;
    const int bi = s->predIndex(b);
    std::vector<Inst *> phis = s->phis();
    // a predecessor already reaching s: only when each phi has the same value on both ways in
    for (Block *p : b->preds()) {
        if (p == b) return false;
        const int pi = s->predIndex(p);
        if (pi >= 0)
            for (Inst *phi : phis)
                if (phi->op(static_cast<unsigned>(pi)) != phi->op(static_cast<unsigned>(bi))) return false;
        // a switch with b on several targets: fine, each edge is moved
    }
    if (!phis.empty() && s == f.entry()) return false;
    std::vector<Block *> preds = b->preds();
    bool changed = false;
    for (Block *p : preds) {
        Inst *pt = p->terminator();
        for (unsigned k = 0; k < pt->numTargets(); k++) {
            if (pt->target(k) != b) continue;
            const int now = s->predIndex(b);
            redirectEdge(p, k, s, [&](Inst *phi) { return phi->op(static_cast<unsigned>(now)); });
            changed = true;
        }
    }
    return changed;
}

bool speculatable(const Inst *i) {
    if (i->isPhi() || i->isTerminator() || i->hasSideEffects() || i->readsMemory() || i->mayTrap()) return false;
    return i->op() != Op::Call;
}

// m has two predecessors reached from d's condbr, through at most one small arm each: m's phis become selects in d.
bool phiToSelect(Function &f, Block *m, PassContext &cx) {
    if (m->numPreds() != 2) return false;
    std::vector<Inst *> phis = m->phis();
    if (phis.empty()) return false;
    Block *p0 = m->preds()[0], *p1 = m->preds()[1];
    if (p0 == p1) return false;
    // each way in: straight from d, or through an arm a with d its only predecessor and m its only successor
    auto armOf = [&](Block *p) -> Block * {
        Inst *t = p->terminator();
        if (t->op() == Op::Br && p->numPreds() == 1 && p != f.entry()) return p;
        return nullptr;
    };
    Block *a0 = armOf(p0), *a1 = armOf(p1);
    Block *d0 = a0 != nullptr ? a0->preds()[0] : p0;
    Block *d1 = a1 != nullptr ? a1->preds()[0] : p1;
    Block *d = nullptr;
    if (d0 == d1) d = d0;
    else if (a0 != nullptr && d0 == p1) { d = p1; a1 = nullptr; }
    else if (a1 != nullptr && d1 == p0) { d = p0; a0 = nullptr; }
    if (d == nullptr || d == m) return false;
    Inst *dt = d->terminator();
    if (dt->op() != Op::CondBr || dt->target(0) == dt->target(1)) return false;
    Block *in0 = a0 != nullptr ? a0 : m, *in1 = a1 != nullptr ? a1 : m;
    // which way is the true one
    bool zeroIsTrue;
    if (dt->target(0) == in0 && dt->target(1) == in1) zeroIsTrue = true;
    else if (dt->target(0) == in1 && dt->target(1) == in0) zeroIsTrue = false;
    else return false;
    if (in0 == in1) return false;
    int count = 0;
    for (Block *a : { a0, a1 }) {
        if (a == nullptr) continue;
        for (Inst *i = a->first(); i != a->last(); i = i->next()) {
            if (!speculatable(i)) return false;
            count++;
        }
    }
    for (Inst *phi : phis)
        if (!cx.target.cheapSelect(phi->type()) || phi->type().isVector()) return false;
    if (count > cx.target.ifConvertLimit()) return false;
    // the arms' instructions move to d, before its branch
    for (Block *a : { a0, a1 }) {
        if (a == nullptr) continue;
        while (a->first() != a->last()) {
            Inst *i = a->first();
            a->unlink(i);
            d->insertBefore(i, dt);
        }
    }
    const unsigned it = zeroIsTrue ? 0u : 1u;
    for (Inst *phi : phis) {
        Value *vt = phi->op(it), *vf = phi->op(1 - it);
        Value *r = vt;
        if (vt != vf) {
            Inst *s = f.newInst(Op::Select, phi->type());
            s->addOp(dt->op(0));
            s->addOp(vt);
            s->addOp(vf);
            d->insertBefore(s, dt);
            r = s;
        }
        phi->replaceAllUsesWith(r);
        f.erase(phi);
    }
    // d jumps to m; the arms are left with no predecessor
    while (m->numPreds() > 0) m->removePred(m->numPreds() - 1);
    for (Block *a : { a0, a1 })
        if (a != nullptr) {
            Inst *at = a->terminator();
            at->removeTarget(0);
        }
    for (unsigned k = dt->numTargets(); k-- > 0;) {
        Block *to = dt->target(k);
        dt->removeTarget(k);
        const int pi = to->predIndex(d);
        if (pi >= 0) to->removePred(static_cast<unsigned>(pi));
    }
    Inst *br = f.newInst(Op::Br, voidTy());
    br->addTarget(m);
    replaceTerminator(d, br);
    m->addPred(d);
    for (Block *a : { a0, a1 })
        if (a != nullptr) {
            while (a->numPreds() > 0) a->removePred(0);
            f.eraseBlock(a);
        }
    return true;
}

// What c is on the way into to from p: decided where p, or the block that alone leads to p (and so on up, at most
// 8 blocks), ends in a condbr on c with two different targets. 1 true, 0 false, -1 not known.
int knownOnEdge(const Value *c, Block *p, Block *to) {
    for (int depth = 0; depth < 8; depth++) {
        Inst *t = p->terminator();
        if (t != nullptr && t->op() == Op::CondBr && t->op(0) == c && t->target(0) != t->target(1))
            return t->target(0) == to ? 1 : 0;
        if (p->numPreds() != 1 || p->preds()[0] == p) return -1;
        to = p;
        p = p->preds()[0];
    }
    return -1;
}

// A select in m on a condition every way into m has decided (a dominating condbr on the same value, the way taken
// known from the edge - the select's condition after if-conversion of a second test of it): the operand each way
// picks, a phi of them when they differ. Its operands must be there at the end of each predecessor: not made in m,
// or made there for the select alone, from values made before m, cheaply, and picked by one way in only - it then
// moves to the end of that predecessor (computed on the one way that needs it, as before if-conversion).
bool selectsOfKnownConditions(Function &f, Block *m) {
    if (m->numPreds() == 0 || m == f.entry()) return false;
    for (Block *p : m->preds())
        if (p == m) return false;
    bool changed = false;
    Inst *next = nullptr;
    for (Inst *s = m->firstNonPhi(); s != nullptr; s = next) {
        next = s->next();
        if (s->op() != Op::Select) continue;
        const Value *c = s->op(0);
        if (!c->isInst() && !c->isArg()) continue;
        SmallVec<int, 4> way;
        bool all = true, same = true;
        for (Block *p : m->preds()) {
            const int w = knownOnEdge(c, p, m);
            if (w < 0) { all = false; break; }
            if (!way.empty() && way.front() != w) same = false;
            way.push_back(w);
        }
        if (!all) continue;
        // an operand made in m: movable to the one predecessor that picks it, or the select stays
        bool stays = false;
        Inst *move[2] = { nullptr, nullptr };
        Block *to[2] = { nullptr, nullptr };
        for (unsigned k = 1; k < 3 && !stays; k++) {
            Inst *d = asInst(s->op(k));
            if (d == nullptr || d->parent() != m) continue;
            int picks = 0;
            for (std::size_t n = 0; n < way.size(); n++)
                if ((way[n] != 0) == (k == 1)) {
                    picks++;
                    to[k - 1] = m->preds()[n];
                }
            bool ok = picks == 1 && !d->isPhi() && speculatable(d) && d->uses().size() == 1 && s->op(1) != s->op(2);
            for (unsigned o = 0; ok && o < d->numOps(); o++) {
                const Inst *od = asInst(d->op(o));
                if (od != nullptr && od->parent() == m) ok = false;
            }
            if (!ok) stays = true;
            else move[k - 1] = d;
        }
        if (stays) continue;
        for (unsigned k = 0; k < 2; k++)
            if (move[k] != nullptr && move[k]->uses().size() == 1) {
                if (next == move[k]) next = move[k]->next();
                m->unlink(move[k]);
                to[k]->insertBefore(move[k], to[k]->terminator());
            }
        Value *r;
        if (same) {
            r = s->op(way.front() != 0 ? 1u : 2u);
        } else {
            Inst *phi = f.newInst(Op::Phi, s->type());
            m->insertBefore(phi, m->first());
            for (int w : way) phi->addOp(s->op(w != 0 ? 1u : 2u));
            r = phi;
        }
        s->replaceAllUsesWith(r);
        f.erase(s);
        changed = true;
    }
    return changed;
}

} // namespace

bool simplifyCfg(Function &f, PassContext &cx) {
    bool any = false;
    for (int round = 0; round < 32; round++) {
        bool changed = false;
        for (Block *b : f.blockList()) changed |= foldBranch(f, b);
        changed |= removeUnreachable(f);
        for (Block *b : f.blockList()) {
            if (b->parent() == nullptr) continue;
            if (b->numPreds() == 0 && b != f.entry()) continue;
            if (mergeIntoPred(f, b)) { changed = true; continue; }
            if (skipForwarder(f, b)) { changed = true; continue; }
        }
        changed |= removeUnreachable(f);
        if (!cx.linearOnly)
            for (Block *b : f.blockList())
                if (b->numPreds() == 2 && phiToSelect(f, b, cx)) changed = true;
        changed |= removeUnreachable(f);
        for (Block *b : f.blockList())
            if (b->parent() != nullptr && selectsOfKnownConditions(f, b)) changed = true;
        if (!changed) break;
        any = true;
    }
    if (any) f.reorderBlocks(reversePostOrder(f));
    return any;
}

// **Jump threading** (-O2): a block b that only decides - phis, at most one compare of a phi with a constant, and a
// condbr on it - and whose values are used nowhere else: a predecessor whose phi operand is a constant knows the way
// b takes, and jumps there itself. The scheme is GCC's thread-jumps and LLVM's JumpThreading, much reduced.
bool jumpThreading(Function &f, PassContext &cx) {
    bool any = false;
    const int pb = f.module()->ptrBits();
    for (Block *b : f.blockList()) {
        if (b->parent() == nullptr || b == f.entry() || b->numPreds() < 2) continue;
        Inst *t = b->terminator();
        if (t == nullptr || t->op() != Op::CondBr || t->target(0) == t->target(1)) continue;
        Inst *cmp = asInst(t->op(0));
        Inst *phi = nullptr;
        if (cmp != nullptr && cmp->isPhi() && cmp->parent() == b) { phi = cmp; cmp = nullptr; }
        else if (cmp != nullptr && cmp->op() == Op::ICmp && cmp->parent() == b && asInt(cmp->op(1)) != nullptr &&
                 asInst(cmp->op(0)) != nullptr && asInst(cmp->op(0))->isPhi() && asInst(cmp->op(0))->parent() == b)
            phi = asInst(cmp->op(0));
        else continue;
        // b holds nothing else, and its values are used in b alone
        bool alone = true;
        for (Inst *i = b->first(); i != nullptr && alone; i = i->next()) {
            if (i != t && i != cmp && !i->isPhi()) alone = false;
            for (const Use &u : i->uses())
                if (u.user->parent() != b || u.user->isPhi()) alone = false;
        }
        if (!alone) continue;
        std::vector<Block *> preds = b->preds();
        for (Block *p : preds) {
            const int k = b->predIndex(p);
            if (k < 0) continue;
            ConstInt *c = asInt(phi->op(static_cast<unsigned>(k)));
            if (c == nullptr) continue;
            Value *r = c;
            if (cmp != nullptr) {
                std::vector<Value *> ops;
                ops.push_back(c);
                ops.push_back(cmp->op(1));
                r = foldConstant(f, Op::ICmp, i1(), cmp->pred(), ops);
                if (r == nullptr) continue;
            }
            Block *to = t->target(static_cast<ConstInt *>(r)->value() != 0 ? 0 : 1);
            if (to->predIndex(p) >= 0 || to == b) continue;      // p reaches it already: its phis could disagree
            Inst *pt = p->terminator();
            if (pt->op() == Op::Switch) continue;
            const int bi = to->predIndex(b);
            for (unsigned e = 0; e < pt->numTargets(); e++)
                if (pt->target(e) == b) {
                    redirectEdge(p, e, to, [&](Inst *q) { return q->op(static_cast<unsigned>(bi)); });
                    any = true;
                    break;
                }
        }
    }
    (void)pb;
    if (any) {
        removeUnreachable(f);
        simplifyCfg(f, cx);
    }
    return any;
}

} // namespace ir
