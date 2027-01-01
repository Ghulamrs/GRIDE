// **TailRec** (-O2, after inlining): a function's calls to itself in tail position become a jump back to its start,
// the parameters phis there. A call whose result is combined once more before the return - r = f(a) op x; return r,
// op an associative and commutative integer operation (+ * & | ^) and x computed before the call - also: the x's
// gather in an accumulator that starts at op's identity, and every other return gives acc op its value. fib's
// fib(n-1) + fib(n-2) keeps one call and loops on the other. The scheme is LLVM's tail recursion elimination with
// its accumulator and GCC's tree-tailcall; written here for this IR.

#include "Passes.h"
#include "../analysis/Dom.h"

namespace ir {

namespace {

struct Site {
    Block *block;
    Inst *call;
    Inst *combine;      // the op applied to the call's result, or null
    Value *other;       // its other operand
};

std::int64_t identityOf(Op op) {
    switch (op) {
    case Op::Mul: return 1;
    case Op::And: return -1;
    default: return 0;      // add, or, xor
    }
}

} // namespace

bool tailRecursion(Function &f, PassContext &cx) {
    (void)cx;
    if (f.isVariadic || f.entry() == nullptr || f.hasPads()) return false;
    // a frame object could be pointed at from the frame the call would have made: left alone
    for (Slot *s : f.slots()) if (s->hasUses()) return false;
    // a return of a phi (ret %p, %p = phi [...]): each predecessor that jumps there returns its own value, so that a
    // call in it is in tail position
    bool selfCall = false;
    for (Block *b : f.blockList())
        for (Inst *i = b->first(); i != nullptr && !selfCall; i = i->next())
            selfCall = i->op() == Op::Call && i->sym == f.name();
    if (!selfCall) return false;
    bool split = false;
    for (Block *m : f.blockList()) {
        Inst *phi = m->first();
        Inst *ret = m->terminator();
        // a block that only returns nothing (the join after a void call in each arm) is copied the same way
        const bool bare = ret != nullptr && ret->op() == Op::Ret && phi == ret && ret->numOps() == 0 && m != f.entry();
        if (!bare && (phi == nullptr || !phi->isPhi() || ret == nullptr || ret->op() != Op::Ret || phi->next() != ret ||
                      ret->numOps() != 1 || ret->op(0) != phi || phi->uses().size() != 1))
            continue;
        std::vector<Block *> preds = m->preds();
        for (Block *p : preds) {
            Inst *pt = p->terminator();
            if (pt->op() != Op::Br || p == m) continue;
            const int k = m->predIndex(p);
            Inst *r = f.newInst(Op::Ret, voidTy());
            if (!bare) r->addOp(phi->op(static_cast<unsigned>(k)));
            removeEdge(p, 0);
            replaceTerminator(p, r);
            split = true;
        }
    }
    removeUnreachable(f);
    std::vector<Site> sites;
    Op accOp = Op::Count_;
    for (Block *b : f.blockList()) {
        Inst *ret = b->terminator();
        if (ret == nullptr || ret->op() != Op::Ret) continue;
        Inst *prev = ret->prev();
        Inst *combine = nullptr;
        Value *other = nullptr;
        if (prev != nullptr && prev->op() != Op::Call && ret->numOps() == 1 && ret->op(0) == prev && prev->numOps() == 2 &&
            (prev->op() == Op::Add || prev->op() == Op::Mul || prev->op() == Op::And || prev->op() == Op::Or ||
             prev->op() == Op::Xor) && prev->type().isInt() && !prev->type().isVector()) {
            combine = prev;
            prev = prev->prev();
        }
        if (prev == nullptr || prev->op() != Op::Call || prev->sym != f.name()) continue;
        Inst *call = prev;
        if (combine != nullptr) {
            if (call->uses().size() != 1) continue;
            if (combine->op(0) == call) other = combine->op(1);
            else if (combine->op(1) == call) other = combine->op(0);
            else continue;
            if (other == call) continue;
            if (accOp != Op::Count_ && accOp != combine->op()) continue;
        } else {
            if (ret->numOps() == 1 ? ret->op(0) != call : call->hasUses()) continue;
        }
        if (call->numOps() != f.args().size()) continue;
        bool typesOk = true;
        for (std::size_t k = 0; k < f.args().size(); k++)
            typesOk = typesOk && call->op(static_cast<unsigned>(k))->type() == f.args()[k]->type();
        if (!typesOk) continue;
        if (combine != nullptr) accOp = combine->op();
        sites.push_back(Site{ b, call, combine, other });
    }
    if (sites.empty()) return split;
    const Type rt = f.returnType();

    // a new entry jumping to the old one, which becomes the loop's header
    Block *old = f.entry();
    Block *entry = f.newBlock();
    entry->sealed = true;
    std::vector<Block *> order = f.blockList();
    order.pop_back();
    order.insert(order.begin(), entry);
    f.reorderBlocks(order);
    Inst *br = f.newInst(Op::Br, voidTy());
    br->addTarget(old);
    entry->append(br);
    old->addPred(entry);
    // the parameters as phis
    std::vector<Inst *> params;
    for (Arg *a : f.args()) {
        Inst *phi = f.newInst(Op::Phi, a->type());
        old->insertBefore(phi, old->first());
        a->replaceAllUsesWith(phi);
        phi->addOp(a);
        params.push_back(phi);
    }
    // keep the phis in parameter order
    for (std::size_t k = params.size(); k-- > 0;) {
        old->unlink(params[k]);
        old->insertBefore(params[k], old->first());
    }
    Inst *acc = nullptr;
    if (accOp != Op::Count_) {
        acc = f.newInst(Op::Phi, rt);
        old->insertBefore(acc, old->firstNonPhi());
        acc->addOp(f.constInt(rt, identityOf(accOp)));
    }
    for (const Site &s : sites) {
        Inst *ret = s.block->terminator();
        Value *nextAcc = acc;
        if (acc != nullptr) {
            if (s.combine != nullptr) {
                Inst *a2 = f.newInst(accOp, rt);
                a2->addOp(acc);
                // the parameters are phis now: an argument read before the call is the phi of this turn
                a2->addOp(s.other->isArg() ? static_cast<Value *>(params[static_cast<std::size_t>(static_cast<Arg *>(s.other)->index())]) : s.other);
                s.block->insertBefore(a2, s.call);
                nextAcc = a2;
            }
        }
        for (std::size_t k = 0; k < params.size(); k++) params[k]->addOp(s.call->op(static_cast<unsigned>(k)));
        if (acc != nullptr) acc->addOp(nextAcc);
        old->addPred(s.block);
        f.erase(ret);
        if (s.combine != nullptr) f.erase(s.combine);
        f.erase(s.call);
        Inst *back = f.newInst(Op::Br, voidTy());
        back->addTarget(old);
        s.block->append(back);
    }
    // every other return gives acc op its value
    if (acc != nullptr)
        for (Block *b : f.blockList()) {
            Inst *ret = b->terminator();
            if (ret == nullptr || ret->op() != Op::Ret || ret->numOps() != 1) continue;
            Inst *c = f.newInst(accOp, rt);
            c->addOp(acc);
            c->addOp(ret->op(0));
            b->insertBefore(c, ret);
            ret->setOp(0, c);
        }
    return true;
}

} // namespace ir
