// **SimplifyCfg** (the design's passes 3 and 10): branches on constants made jumps, unreachable blocks removed, a
// block merged into its only predecessor, blocks that only jump on skipped, and a diamond or triangle whose arms
// compute a few cheap values turned into selects (phi-to-select: the -O1 if-conversion the target's cheapSelect and
// ifConvertLimit allow), and a select on a condition the way in has already decided made the value it picks there
// (a phi when the ways in differ). It runs to a fixed point. The scheme is the usual one (LLVM's SimplifyCFG, GCC's cfgcleanup
// and phiopt); written here for this IR.

#include "Passes.h"

#include <algorithm>
#include <cstdint>
#include <map>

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

// The way d's branch takes to a join m: straight to it, or through an arm that ends in a jump to m. An arm with
// instructions is d's alone; an empty one may serve other predecessors too.
struct Way {
    Block *arm = nullptr;
    Block *join = nullptr;
};

Way wayThrough(Function &f, Block *d, Block *t) {
    Way w;
    Inst *end = t->terminator();
    if (end == nullptr || end->op() != Op::Br || t == f.entry() || t == d || end->target(0) == t) return w;
    if (t->numPreds() != 1 && t->first() != t->last()) return w;
    w.arm = t;
    w.join = end->target(0);
    return w;
}

// d's condbr reaches one block m both ways, through at most one small arm each: m's phis take selects made in d.
// Whether an object's member i loads is of an object d, or the one way to it, reads as well.
bool besideOne(const Inst *i, const Block *d) {
    if (i->op() != Op::Load || !(i->op(0)->isArg() || i->op(0)->isInst())) return false;
    for (int up = 0; up < 4 && d != nullptr; up++) {
        for (const Inst *k = d->first(); k != nullptr; k = k->next())
            if (k->op() == Op::Load && k->op(0) == i->op(0) && k->imm - i->imm < 64 && i->imm - k->imm < 64) return true;
        d = d->numPreds() == 1 ? d->preds()[0] : nullptr;
    }
    return false;
}

bool phiToSelect(Function &f, Block *d, PassContext &cx) {
    Inst *dt = d->terminator();
    if (dt == nullptr || dt->op() != Op::CondBr || dt->target(0) == dt->target(1)) return false;
    Way way[2] = { wayThrough(f, d, dt->target(0)), wayThrough(f, d, dt->target(1)) };
    Block *m = nullptr;
    if (way[0].arm != nullptr && way[0].join == way[1].join) m = way[0].join;
    else if (way[0].arm != nullptr && way[0].join == dt->target(1)) { m = dt->target(1); way[1] = Way(); }
    else if (way[1].arm != nullptr && way[1].join == dt->target(0)) { m = dt->target(0); way[0] = Way(); }
    if (m == nullptr || m == d) return false;
    const std::vector<Inst *> phis = m->phis();
    if (phis.empty()) return false;
    // a join of more ways takes the values of two of them as one: worth it for one value, not for a loop's whole state
    if (m->numPreds() > 2 && phis.size() > 1) return false;
    int count = 0;
    for (const Way &w : way) {
        if (w.arm == nullptr) continue;
        for (Inst *i = w.arm->first(); i != w.arm->last(); i = i->next()) {
            if (!speculatable(i) && !(cx.target.loadsAhead() && besideOne(i, d))) return false;
            count++;
        }
    }
    for (Inst *phi : phis)
        if (!cx.target.cheapSelect(phi->type()) || phi->type().isVector()) return false;
    if (count > cx.target.ifConvertLimit()) return false;
    // the arms' instructions move to d, before its branch
    for (const Way &w : way) {
        if (w.arm == nullptr) continue;
        while (w.arm->first() != w.arm->last()) {
            Inst *i = w.arm->first();
            w.arm->unlink(i);
            d->insertBefore(i, dt);
        }
    }
    std::vector<Value *> picked;
    for (Inst *phi : phis) {
        Value *v[2];
        for (int k = 0; k < 2; k++) v[k] = phi->op(static_cast<unsigned>(m->predIndex(way[k].arm != nullptr ? way[k].arm : d)));
        Value *r = v[0];
        if (v[0] != v[1]) {
            Inst *s = f.newInst(Op::Select, phi->type());
            s->addOp(dt->op(0));
            s->addOp(v[0]);
            s->addOp(v[1]);
            d->insertBefore(s, dt);
            r = s;
        }
        picked.push_back(r);
    }
    // d jumps to m; an arm no one else reaches goes
    for (unsigned k = dt->numTargets(); k-- > 0;) {
        Block *to = dt->target(k);
        dt->removeTarget(k);
        to->removePred(static_cast<unsigned>(to->predIndex(d)));
    }
    for (const Way &w : way) {
        if (w.arm == nullptr || w.arm->numPreds() > 0) continue;
        w.arm->terminator()->removeTarget(0);
        m->removePred(static_cast<unsigned>(m->predIndex(w.arm)));
        f.eraseBlock(w.arm);
    }
    Inst *br = f.newInst(Op::Br, voidTy());
    br->addTarget(m);
    replaceTerminator(d, br);
    m->addPred(d);
    for (std::size_t k = 0; k < phis.size(); k++) phis[k]->addOp(picked[k]);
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
                if (b->parent() != nullptr && phiToSelect(f, b, cx)) changed = true;
        changed |= removeUnreachable(f);
        for (Block *b : f.blockList())
            if (b->parent() != nullptr && selectsOfKnownConditions(f, b)) changed = true;
        if (!changed) break;
        any = true;
    }
    if (any) f.reorderBlocks(reversePostOrder(f));
    return any;
}

namespace {

// What the branches on the one way down to p's end into b say of v: the signed range it lies in there.
struct Range64 {
    std::int64_t lo = INT64_MIN, hi = INT64_MAX;
    bool notZero = false;
};

void narrow(Range64 &r, Pred pred, std::int64_t c) {
    switch (pred) {
    case Pred::Eq: r.lo = std::max(r.lo, c); r.hi = std::min(r.hi, c); break;
    case Pred::Ne: if (c == 0) r.notZero = true; break;
    case Pred::Slt: if (c != INT64_MIN) r.hi = std::min(r.hi, c - 1); break;
    case Pred::Sle: r.hi = std::min(r.hi, c); break;
    case Pred::Sgt: if (c != INT64_MAX) r.lo = std::max(r.lo, c + 1); break;
    case Pred::Sge: r.lo = std::max(r.lo, c); break;
    default: break;
    }
}

Range64 rangeOnEdge(const Value *v, Block *p, Block *to) {
    Range64 r;
    for (int depth = 0; depth < 8; depth++) {
        Inst *t = p->terminator();
        if (t != nullptr && t->op() == Op::CondBr && t->target(0) != t->target(1)) {
            Inst *cmp = asInst(t->op(0), Op::ICmp);
            if (cmp != nullptr && cmp->op(0) == v && cmp->op(1)->isConstInt())
                narrow(r, t->target(0) == to ? cmp->pred() : invertPred(cmp->pred()), asInt(cmp->op(1))->value());
        }
        const Inst *made = v->isInst() ? static_cast<const Inst *>(v) : nullptr;
        if ((made != nullptr && made->parent() == p) || p->numPreds() != 1 || p->preds()[0] == p) break;
        to = p;
        p = p->preds()[0];
    }
    return r;
}

// v pred c over the range: 1 true, 0 false, -1 not decided.
int decided(const Range64 &r, Pred pred, std::int64_t c) {
    if (r.lo > r.hi) return -1;
    switch (pred) {
    case Pred::Eq: return c < r.lo || c > r.hi || (c == 0 && r.notZero) ? 0 : r.lo == r.hi ? 1 : -1;
    case Pred::Ne: return c < r.lo || c > r.hi || (c == 0 && r.notZero) ? 1 : r.lo == r.hi ? 0 : -1;
    case Pred::Slt: return r.hi < c ? 1 : r.lo >= c ? 0 : -1;
    case Pred::Sle: return r.hi <= c ? 1 : r.lo > c ? 0 : -1;
    case Pred::Sgt: return r.lo > c ? 1 : r.hi <= c ? 0 : -1;
    case Pred::Sge: return r.lo >= c ? 1 : r.hi < c ? 0 : -1;
    default: return -1;
    }
}

// **p, a predecessor of b, made to jump past b to b's successor s**: b's phis then have two definitions, b's own and
// what p brings, and every use of them past b is given the one that reaches it - phis made where both do.
class Threaded {
public:
    Threaded(Function &f, Block *b, Block *p) : f_(f), b_(b), p_(p) {
        const unsigned k = static_cast<unsigned>(b->predIndex(p));
        for (Inst *phi : b->phis()) brings_[phi] = phi->op(k);
    }
    void go(unsigned edge, Block *s) {
        s_ = s;
        const unsigned fromB = static_cast<unsigned>(s->predIndex(b_));
        redirectEdge(p_, edge, s, [&](Inst *q) { return f_.undef(q->type()); });
        const unsigned fromP = static_cast<unsigned>(s->predIndex(p_));
        std::vector<std::pair<Inst *, Use> > uses;
        for (const std::pair<Inst *const, Value *> &v : brings_)
            for (const Use &u : v.first->uses()) uses.push_back(std::make_pair(v.first, u));
        for (Inst *q : s->phis()) {
            Inst *v = asInst(q->op(fromB));
            q->setOp(fromP, v != nullptr && brings_.count(v) ? atEnd(v) : q->op(fromB));
        }
        for (const std::pair<Inst *, Use> &u : uses) {
            Inst *user = u.second.user;
            Block *at = user->isPhi() ? user->parent()->preds()[u.second.index] : user->parent();
            if (at != b_) user->setOp(u.second.index, atEntry(u.first, at));
        }
        for (bool again = true; again;) {
            again = false;
            for (Inst *&phi : made_) {
                if (phi == nullptr) continue;
                Value *one = nullptr;
                bool same = true;
                for (Value *v : phi->ops())
                    if (v != phi) { same = same && (one == nullptr || one == v); one = v; }
                if (!same || one == nullptr) continue;
                phi->replaceAllUsesWith(one);
                f_.erase(phi);
                phi = nullptr;
                again = true;
            }
        }
    }

private:
    Function &f_;
    Block *b_, *p_, *s_ = nullptr;
    std::map<Inst *, Value *, InOrder> brings_;
    std::map<std::pair<Inst *, Block *>, Value *, InOrder> entry_;
    std::vector<Inst *> made_;

    // v as p leaves it: what it brings, itself read as p sees it when that is a phi of b
    Value *atEnd(Inst *v) {
        Value *n = brings_[v];
        Inst *i = asInst(n);
        return i != nullptr && brings_.count(i) ? atEntry(i, p_) : n;
    }
    Value *atEntry(Inst *v, Block *at) {
        if (at == b_) return v;
        const std::pair<Inst *, Block *> key(v, at);
        std::map<std::pair<Inst *, Block *>, Value *, InOrder>::iterator known = entry_.find(key);
        if (known != entry_.end()) return known->second;
        auto out = [&](Block *q) -> Value * { return q == b_ ? v : q == p_ && at == s_ ? atEnd(v) : atEntry(v, q); };
        if (at->numPreds() == 0) return f_.undef(v->type());
        if (at->numPreds() == 1) {
            Value *const one = out(at->preds()[0]);      // first: it looks the table through
            entry_[key] = one;
            return one;
        }
        Inst *phi = f_.newInst(Op::Phi, v->type());
        at->insertBefore(phi, at->first());
        made_.push_back(phi);
        entry_[key] = phi;
        const std::vector<Block *> preds(at->preds().begin(), at->preds().end());
        for (Block *q : preds) phi->addOp(out(q));
        return phi;
    }
};

// **A block of phis and a jump** - the one latch loop passes gave a loop with several - whose phis only the next
// block's phis read: each way into it goes to the next block itself, one set of moves on it instead of two.
bool skipJoin(Function &f, Block *b) {
    Inst *t = b->terminator();
    if (t == nullptr || t->op() != Op::Br || b == f.entry() || b->numPreds() < 2 || b->first() == t || b->firstNonPhi() != t) return false;
    Block *s = t->target(0);
    if (s == b || s == f.entry()) return false;
    for (Block *p : b->preds())
        if (p == b || s->predIndex(p) >= 0 || p->terminator()->op() == Op::Switch || p->terminator()->op() == Op::Enter) return false;
    for (Inst *phi : b->phis())
        for (const Use &u : phi->uses())
            if (!u.user->isPhi() || u.user->parent() != s || s->preds()[u.index] != b) return false;
    const std::vector<Block *> preds(b->preds().begin(), b->preds().end());
    for (Block *p : preds) {
        const unsigned mine = static_cast<unsigned>(b->predIndex(p)), from = static_cast<unsigned>(s->predIndex(b));
        std::vector<Value *> brings;
        for (Inst *q : s->phis()) {
            Inst *v = asInst(q->op(from));
            brings.push_back(v != nullptr && v->isPhi() && v->parent() == b ? v->op(mine) : q->op(from));
        }
        Inst *pt = p->terminator();
        for (unsigned e = 0; e < pt->numTargets(); e++)
            if (pt->target(e) == b) {
                std::size_t n = 0;
                redirectEdge(p, e, s, [&](Inst *) { return brings[n++]; });
                break;
            }
    }
    return true;
}

} // namespace

// **Jump threading** (-O2): a block b that only decides - phis, at most one compare of a phi with a constant, and a
// condbr on it: a predecessor for which the phi's operand is a constant, or a value the branches before it have
// already told enough about, knows the way b takes, and jumps there itself. The scheme is GCC's thread-jumps and
// LLVM's JumpThreading, much reduced.
bool jumpThreading(Function &f, PassContext &cx) {
    int left = 24;
    // what the passes before left unused, or a second reader of a compare the branches have decided, would stand in
    // the way of "b holds nothing else"
    bool any = dce(f, cx);
    any |= simplifyCfg(f, cx);
    if (!cx.target.unrollForPipeliner())
        for (Block *b : f.blockList())
            if (skipJoin(f, b)) any = true;
    if (any) removeUnreachable(f);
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
        // b holds nothing else, and its compare is its branch's alone
        bool alone = cmp == nullptr || cmp->uses().size() == 1;
        std::size_t phis = 0;
        for (Inst *i = b->first(); i != nullptr && alone; i = i->next()) {
            if (i->isPhi()) phis++;
            else if (i != t && i != cmp) alone = false;
        }
        if (!alone || phis > 6) continue;
        const std::vector<Block *> preds(b->preds().begin(), b->preds().end());
        for (Block *p : preds) {
            const int k = b->predIndex(p);
            if (k < 0 || p == b || b->numPreds() < 2) continue;
            Value *v = phi->op(static_cast<unsigned>(k));
            int way = -1;
            if (ConstInt *c = asInt(v)) {
                if (cmp == nullptr) way = c->value() != 0 ? 1 : 0;
                else {
                    std::vector<Value *> ops;
                    ops.push_back(c);
                    ops.push_back(cmp->op(1));
                    if (Value *r = foldConstant(f, Op::ICmp, i1(), cmp->pred(), ops)) way = static_cast<ConstInt *>(r)->value() != 0 ? 1 : 0;
                }
            } else if (cmp != nullptr) {
                way = decided(rangeOnEdge(v, p, b), cmp->pred(), asInt(cmp->op(1))->value());
            }
            if (way < 0) continue;
            Block *to = t->target(way != 0 ? 0 : 1);
            if (to->predIndex(p) >= 0 || to == b) continue;      // p reaches it already: its phis could disagree
            Inst *pt = p->terminator();
            if (pt->op() == Op::Switch || pt->op() == Op::Enter || left-- <= 0) continue;
            for (unsigned e = 0; e < pt->numTargets(); e++)
                if (pt->target(e) == b) {
                    Threaded(f, b, p).go(e, to);
                    any = true;
                    break;
                }
        }
    }
    if (any) {
        removeUnreachable(f);
        simplifyCfg(f, cx);
    }
    return any;
}

} // namespace ir
