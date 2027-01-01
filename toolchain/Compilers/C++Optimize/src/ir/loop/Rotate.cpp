// **Loop form and loop rotation** (the design's pass 6, the first of the Loop stage): every loop gets a preheader and
// one latch ("loops"), then a loop tested at the top is turned into one tested at the bottom ("rotate"): the
// header's test is copied into the preheader as a guard, and the header's work moves to the end of the latch, so the
// body is entered once by the guard and then runs test-at-the-bottom - the form LICM, the induction variables, the
// unrollers and a pipeliner want (one block that both loops and exits). The scheme of LLVM's LoopRotate and GCC's
// copy-header pass (ch); the code is the project's own.
//
// Rotated: a header with at most eight cheap instructions (no call, no store), the loop's one exit edge leaving from
// the header, and a latch that only jumps back. The guard folds when the first test is constant (a counted loop from
// a constant), so such a loop loses the test before its first turn.

#include "Scev.h"

#include "../Pipeline.h"
#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <unordered_map>

namespace ir {

namespace {

const int kMaxHeaderInsts = 8;

bool rotateOne(Function &f, Loop *l) {
    Block *h = l->header();
    Block *p = l->preheader();
    Block *lt = l->latch();
    if (p == nullptr || lt == nullptr || lt == h) return false;
    Inst *t = h->terminator();
    Inst *ltt = lt->terminator();
    if (t == nullptr || t->op() != Op::CondBr || ltt == nullptr || ltt->op() != Op::Br) return false;
    std::vector<std::pair<Block *, unsigned> > exits = l->exitEdges();
    if (exits.size() != 1 || exits[0].first != h) return false;
    const unsigned eIdx = exits[0].second, bIdx = 1 - eIdx;
    if (t->target(bIdx) == h || t->target(0) == t->target(1)) return false;
    int n = 0;
    for (Inst *i = h->firstNonPhi(); i != t; i = i->next()) {
        if (i->op() == Op::Call || i->hasSideEffects()) return false;
        if (++n > kMaxHeaderInsts) return false;
    }
    // the exit and the body each reached from the header alone (a block on the edge where not), their phis folded
    Block *midB = nullptr;
    if (t->target(eIdx)->numPreds() != 1) splitEdge(h, eIdx);
    if (t->target(bIdx)->numPreds() != 1) midB = splitEdge(h, bIdx);
    Block *e = t->target(eIdx), *b = t->target(bIdx);
    foldSinglePhis(f, e);
    foldSinglePhis(f, b);
    auto inLoop = [&](const Block *x) { return x == midB || l->contains(x); };

    // the header's values on the way in, computed in the preheader (folded where constant)
    ValueMap m;
    const int pi = h->predIndex(p);
    for (Inst *phi : h->phis()) m[phi] = phi->op(static_cast<unsigned>(pi));
    for (Inst *i = h->firstNonPhi(); i != t; i = i->next()) {
        std::vector<Value *> ops;
        bool allConst = i->numOps() > 0;
        for (Value *v : i->ops()) {
            Value *x = mapped(m, v);
            ops.push_back(x);
            if (!x->isConst()) allConst = false;
        }
        if (allConst && i->op() != Op::Load)
            if (Value *k = foldConstant(f, i->op(), i->type(), i->pred(), ops)) { m[i] = k; continue; }
        Inst *c = cloneInst(f, i, m);
        p->insertBefore(c, p->terminator());
        m[i] = c;
    }
    Value *g = mapped(m, t->op(0));
    bool toB = true, toE = true;
    if (ConstInt *c = asInt(g)) {
        const bool goesB = t->target(c->value() != 0 ? 0 : 1) == b;
        toB = goesB;
        toE = !goesB;
    }

    // the uses of the header's values to change, found before any new phi adds its own: a use in the loop (or at the
    // end of the latch, a header phi's operand) takes the value at the top of the body, a use outside the value at
    // the exit
    struct Fix { Inst *user; unsigned index; Inst *def; bool inLoop; };
    std::vector<Fix> fixes;
    const int li = h->predIndex(lt);
    for (Inst *d = h->first(); d != t; d = d->next())
        for (const Use &u : d->uses()) {
            Inst *user = u.user;
            const bool latchOperand = user->isPhi() && user->parent() == h && static_cast<int>(u.index) == li;
            if (user->parent() == h && !latchOperand) continue;
            const Block *at = user->isPhi() ? user->parent()->preds()[u.index] : user->parent();
            // a header phi loses the preheader's operand below: its latch operand moves down one when after it
            const unsigned index = latchOperand && li > pi ? u.index - 1 : u.index;
            fixes.push_back(Fix{ user, index, d, inLoop(at) });
        }

    // the edges: the preheader jumps on the guard; the header keeps the latch's edge alone
    h->removePred(static_cast<unsigned>(pi));
    f.erase(p->terminator());
    Inst *guard;
    if (toB && toE) {
        guard = f.newInst(Op::CondBr, voidTy());
        guard->addOp(g);
        guard->addTarget(t->target(0));
        guard->addTarget(t->target(1));
    } else {
        guard = f.newInst(Op::Br, voidTy());
        guard->addTarget(toB ? b : e);
    }
    p->append(guard);
    if (toB) b->addPred(p);
    if (toE) e->addPred(p);

    std::unordered_map<Inst *, Value *> atB, atE;
    auto merged = [&](Block *at, std::unordered_map<Inst *, Value *> &memo, Inst *d, bool fromP) -> Value * {
        if (!fromP) return d;
        std::unordered_map<Inst *, Value *>::iterator it = memo.find(d);
        if (it != memo.end()) return it->second;
        Inst *ph = f.newInst(Op::Phi, d->type());
        for (Block *q : at->preds()) ph->addOp(q == p ? mapped(m, d) : d);
        at->insertBefore(ph, at->first());
        memo[d] = ph;
        return ph;
    };
    for (const Fix &x : fixes)
        x.user->setOp(x.index, x.inLoop ? merged(b, atB, x.def, toB) : merged(e, atE, x.def, toE));

    // the header's phis: the latch's value is theirs now
    for (Inst *phi : h->phis()) {
        Value *x = phi->op(0);
        if (x == phi) x = m[phi];
        phi->replaceAllUsesWith(x);
        f.erase(phi);
    }
    mergeIntoPredecessor(f, h);
    if (!toB || !toE) removeUnreachable(f);
    return true;
}

bool loopForm(Function &f, PassContext &cx) {
    (void)cx;
    return formLoops(f);
}

bool rotateLoops(Function &f, PassContext &cx) {
    (void)cx;
    bool any = formLoops(f);
    for (std::size_t guard = 0; guard < 4096; guard++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        bool did = false;
        for (Loop *l : li.postOrder())
            if (rotateOne(f, l)) { did = true; break; }
        if (!did) break;
        any = true;
        formLoops(f);
    }
    return any;
}

// **What a counted loop leaves in its counters is known before it runs**: after `for (i = 0; i < 16; i++)` i is 16, so
// the next loop's first turn, and whether it has one, are known too. (LLVM's indvars rewrites exit values so.)
bool finalValues(Function &f, PassContext &cx) {
    bool any = false;
    for (int round = 0; round < 4; round++) {
        if (simplify(f, cx)) any = true;
        if (simplifyCfg(f, cx)) any = true;
        if (formLoops(f)) any = true;
        bool again = false;
        DomTree dom(f);
        LoopInfo li(f, dom);
        for (Loop *l : li.postOrder()) {
            if (l->preheader() == nullptr || l->latchExit() == nullptr) continue;
            ExitTest test;
            std::int64_t turns = -1;
            if (findExitTest(*l, &test)) {
                Value *n = tripCountValue(f, li, *l, test, nullptr);
                if (n != nullptr && n->isConstInt()) turns = static_cast<ConstInt *>(n)->value();
            }
            if (turns < 1) turns = constantTripCount(f, *l, 64);
            if (turns < 1) continue;
            for (const InductionVar &iv : inductionVars(*l)) {
                const Type t = iv.phi->type();
                if (!iv.constStep || !t.isInt() || t.isVector() || !iv.init->isConstInt()) continue;
                const std::uint64_t from = static_cast<std::uint64_t>(static_cast<ConstInt *>(iv.init)->value());
                const std::uint64_t by = static_cast<std::uint64_t>(iv.stepValue);
                Inst *const made[2] = { iv.phi, iv.next };
                for (unsigned k = 0; k < 2; k++) {
                    std::vector<Use> outside;
                    for (const Use &u : made[k]->uses()) if (!l->contains(u.user->parent())) outside.push_back(u);
                    if (outside.empty()) continue;
                    Value *last = f.constInt(t, static_cast<std::int64_t>(from + (static_cast<std::uint64_t>(turns) - 1 + k) * by));
                    for (const Use &u : outside) u.user->setOp(u.index, last);
                    again = true;
                }
            }
        }
        if (!again) break;
        any = true;
    }
    return any;
}

RegisterPass regLoops("loops", Stage::Loop, 1, loopForm, 10);
RegisterPass regRotate("rotate", Stage::Loop, 1, rotateLoops, 20);
RegisterPass regFinals("finals", Stage::Loop, 1, finalValues, 25);

} // namespace

} // namespace ir
