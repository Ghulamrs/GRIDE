// **Induction variables: strength reduction of addresses** (the design's pass 7). In an innermost loop, the address
// of a load or store that moves by a fixed amount on each turn - base + f(i), f made of adds, subtracts, multiplies
// and shifts by constants and extensions of an induction variable i - is computed once before the loop and then
// stepped: the multiplies, shifts and extensions leave the loop. What it is stepped as is the target's choice (the
// design's "cost per target"): on the C6747, which has post-increment addressing, each address becomes a pointer of
// its own ({start, +, delta}, a *A4++ to come); on x86-64, which has [base + index], the addresses that move by the
// same amount share one i64 offset ({0, +, delta}) added to each one's start. The scheme of GCC's ivopts and LLVM's
// LoopStrengthReduce, much reduced (no cost search: the target's addressing decides); the code is the project's own.
//
// Exactness: the moved address equals the one computed on each turn as long as nothing in f wraps. Arithmetic of the
// pointer's width wraps the same way the pointer does; an extension from a narrower type is taken only when the
// induction variable is the loop's counter tested by a signed compare (C's signed overflow is undefined, so a signed
// counter and the signed index arithmetic on it do not wrap), and a zero-extension only of an unsigned counter
// stepping by 1 under its own < test (it stays below its bound).

#include "Scev.h"

#include "../Pipeline.h"
#include "../Target.h"
#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <functional>
#include <map>
#include <unordered_map>

namespace ir {

namespace {

class Reducer {
public:
    Reducer(Function &f, const LoopInfo &li, const Loop &l, bool pointers)
        : f_(f), li_(li), l_(l), pointers_(pointers), ph_(l.preheader()), latch_(l.latch()) {}

    bool run() {
        if (ph_ == nullptr || latch_ == nullptr) return false;
        ExitTest t;
        const bool tested = findExitTest(l_, &t);
        std::vector<Inst *> accesses;
        for (Block *b : l_.blocks())
            for (Inst *i = b->first(); i != nullptr; i = i->next())
                if ((i->op() == Op::Load || i->op() == Op::Store) && asInst(i->op(0), Op::PtrAdd) != nullptr &&
                    l_.defines(i->op(0)))
                    accesses.push_back(i);
        if (accesses.empty()) return false;
        bool changed = false;
        for (const InductionVar &iv : inductionVars(l_)) {
            if (!iv.phi->type().isInt()) continue;
            iv_ = &iv;
            signedOk_ = tested && t.iv.phi == iv.phi &&
                        (t.pred == Pred::Slt || t.pred == Pred::Sle || t.pred == Pred::Sgt || t.pred == Pred::Sge);
            unsignedOk_ = tested && t.iv.phi == iv.phi && t.pred == Pred::Ult && iv.constStep && iv.stepValue == 1;
            if (!iv.constStep && !signedOk_) continue;       // a loop-invariant step is extended as signed
            for (Inst *&a : accesses) {
                if (a == nullptr || (!pointers_ && indexed(a->op(0)))) continue;
                std::int64_t c = 0;
                if (!linear(a->op(0), &c, 0) || c == 0) continue;
                Value *addr = a->op(0);
                Value *now = reduce(addr, c);
                if (now == nullptr) continue;
                a->setOp(0, now);
                if (Inst *old = asInst(addr)) if (!old->hasUses()) eraseDead(f_, old);
                a = nullptr;
                changed = true;
            }
        }
        return changed;
    }

private:
    Function &f_;
    const LoopInfo &li_;
    const Loop &l_;
    bool pointers_;
    Block *ph_, *latch_;
    const InductionVar *iv_ = nullptr;
    bool signedOk_ = false, unsignedOk_ = false;
    std::unordered_map<const Value *, Value *> start_, done_;
    std::map<std::pair<const Value *, std::int64_t>, Inst *> offsets_;     // (iv, c) -> the shared offset phi

    // [base + i*scale] as it stands: an invariant base and a pointer-width counter (widened) times 1, 2, 4 or 8 - the
    // x86 addressing takes it whole, and a stepped offset would only be a second counter
    bool indexed(Value *addr) const {
        Inst *a = asInst(addr, Op::PtrAdd);
        if (a == nullptr || !l_.invariant(a->op(0))) return false;
        Value *x = a->op(1);
        if (Inst *s = asInst(x)) {
            ConstInt *k = asInt(s->op(s->numOps() - 1));
            if (s->op() == Op::Shl && k != nullptr && k->value() >= 0 && k->value() <= 3) x = s->op(0);
            else if (s->op() == Op::Mul && k != nullptr && (k->value() == 1 || k->value() == 2 || k->value() == 4 || k->value() == 8)) x = s->op(0);
        }
        if (x != iv_->phi && x != iv_->next) return false;
        return x->type() == f_.module()->intPtrType();
    }

    // v moves by c times the induction variable's step on each turn (c = 0: v is loop-invariant)
    bool linear(Value *v, std::int64_t *c, int depth) {
        if (v == iv_->phi) { *c = 1; return true; }
        if (!l_.defines(v)) { *c = 0; return true; }
        if (depth > 24) return false;
        Inst *i = static_cast<Inst *>(v);
        std::int64_t a = 0, b = 0;
        switch (i->op()) {
        case Op::Add: case Op::Sub: case Op::PtrAdd:
            if (!linear(i->op(0), &a, depth + 1) || !linear(i->op(1), &b, depth + 1)) return false;
            *c = i->op() == Op::Sub ? a - b : a + b;
            return true;
        case Op::Mul:
            for (int k = 0; k < 2; k++)
                if (ConstInt *m = asInt(i->op(static_cast<unsigned>(1 - k)))) {
                    if (!linear(i->op(static_cast<unsigned>(k)), &a, depth + 1)) return false;
                    if (m->value() > (1 << 20) || m->value() < -(1 << 20)) return false;
                    *c = a * m->value();
                    return true;
                }
            return false;
        case Op::Shl: {
            ConstInt *s = asInt(i->op(1));
            if (s == nullptr || s->value() < 0 || s->value() > 20 || !linear(i->op(0), &a, depth + 1)) return false;
            *c = a * (std::int64_t(1) << s->value());
            return true;
        }
        case Op::SExt:
            return signedOk_ && linear(i->op(0), c, depth + 1);
        case Op::ZExt:
            if (i->op(0) == iv_->phi && unsignedOk_) { *c = 1; return true; }
            return false;
        default:
            return false;
        }
    }

    // v's value on the first turn: its computation copied into the preheader with the counter's start
    Value *start(Value *v) {
        if (v == iv_->phi) return iv_->init;
        if (!l_.defines(v)) return v;
        std::unordered_map<const Value *, Value *>::iterator it = start_.find(v);
        if (it != start_.end()) return it->second;
        Inst *i = static_cast<Inst *>(v);
        ValueMap m;
        std::vector<Value *> ops;
        bool allConst = true;
        for (Value *o : i->ops()) {
            m[o] = start(o);
            ops.push_back(m[o]);
            if (!m[o]->isConst()) allConst = false;
        }
        if (allConst)
            if (Value *k = foldConstant(f_, i->op(), i->type(), i->pred(), ops)) { start_[v] = k; return k; }
        Inst *c = cloneInst(f_, i, m);
        ph_->insertBefore(c, ph_->terminator());
        start_[v] = c;
        return c;
    }

    // the amount an address with coefficient c moves on one turn, as a pointer-width integer before the loop
    Value *delta(std::int64_t c) {
        const Type ip = f_.module()->intPtrType();
        if (iv_->constStep) return f_.constInt(ip, iv_->stepValue * c);
        Value *s = iv_->step;
        if (s->type() != ip) {
            Inst *x = f_.newInst(Op::SExt, ip);
            x->addOp(s);
            ph_->insertBefore(x, ph_->terminator());
            s = x;
        }
        if (c == 1) return s;
        Inst *m = f_.newInst(Op::Mul, ip);
        m->addOp(s);
        m->addOp(f_.constInt(ip, c));
        ph_->insertBefore(m, ph_->terminator());
        return m;
    }

    // a phi in the header: {first, +, step}
    Inst *stepped(Type t, Value *first, Value *step, Op add) {
        Block *h = l_.header();
        Inst *phi = f_.newInst(Op::Phi, t);
        Inst *next = f_.newInst(add, t);
        for (Block *p : h->preds()) phi->addOp(p == ph_ ? first : static_cast<Value *>(next));
        h->insertBefore(phi, h->first());
        next->addOp(phi);
        next->addOp(step);
        latch_->insertBefore(next, latch_->terminator());
        return phi;
    }

    Value *reduce(Value *addr, std::int64_t c) {
        std::unordered_map<const Value *, Value *>::iterator it = done_.find(addr);
        if (it != done_.end()) return it->second;
        Value *first = start(addr);
        Value *now;
        if (pointers_) {
            now = stepped(ptrTy(), first, delta(c), Op::PtrAdd);
        } else {
            Inst *&o = offsets_[std::make_pair(static_cast<const Value *>(iv_->phi), c)];
            const Type ip = f_.module()->intPtrType();
            if (o == nullptr) o = stepped(ip, f_.constInt(ip, 0), delta(c), Op::Add);
            Inst *a = f_.newInst(Op::PtrAdd, ptrTy());
            a->addOp(first);
            a->addOp(o);
            Block *h = l_.header();
            h->insertBefore(a, h->firstNonPhi());
            now = a;
        }
        done_[addr] = now;
        return now;
    }
};

// **Widening** of an int counter on a target whose pointers are 64 bits (x86-64): a counter of an innermost loop - an
// i32 header phi stepped by an add, tested by a signed compare or not tested at all (quicksort's scans) - whose
// sign-extensions feed addresses becomes an i64 phi counted (and tested) in 64 bits, and the extensions go: sieve's
// `movsxd r8,edx` per turn. The same of the i32 sums
// and products of the counter that are extended (a[j + 1]). Uses that need the i32 value read a truncation (free on
// x86). The scheme of LLVM's IndVarSimplify widening, much reduced; the code is the project's own.
//
// Exactness: C's signed overflow is undefined, so the counter, its step and the int arithmetic on it never wrap in
// a correct program, and each extended value equals its 64-bit computation. An i32 counter only - a short or char
// one wraps by conversion, which C defines. A constant beyond 2^30 is left alone: the IR's own folding makes some
// (i - INT_MIN is add i, -2147483648, which wraps where the C did not).
class Widener {
public:
    Widener(Function &f, const Loop &l) : f_(f), l_(l) {}

    bool run() {
        ph_ = l_.preheader();
        if (ph_ == nullptr || l_.latch() == nullptr || f_.module()->intPtrType() != i64()) return false;
        bool changed = false;
        for (int round = 0; round < 8; round++) {
            bool did = false;
            for (const InductionVar &iv : inductionVars(l_))
                if (iv.phi->type() == i32() && iv.next->op() == Op::Add && widen(iv)) { did = true; break; }
            if (!did) break;
            changed = true;
        }
        return changed;
    }

private:
    // one counter: the loop's test on it, when there is one, must be signed (an unsigned or == counter may wrap by
    // C's rules); with none (quicksort's while (a[i] < p) i++) the extensions say it is an int
    bool widen(const InductionVar &iv) {
        ExitTest t;
        const bool tested = findExitTest(l_, &t) && t.iv.phi == iv.phi;
        if (tested && t.pred != Pred::Slt && t.pred != Pred::Sle && t.pred != Pred::Sgt && t.pred != Pred::Sge)
            return false;
        if (!tested && !iv.constStep) return false;
        iv_ = iv;
        wide_.clear();
        Block *h = l_.header();
        // the extensions to widen
        std::vector<Inst *> exts;
        for (Block *b : l_.blocks())
            for (Inst *i = b->first(); i != nullptr; i = i->next())
                if (i->op() == Op::SExt && i->type() == i64() && can(i->op(0), 0)) exts.push_back(i);
        if (exts.empty()) return false;
        // the 64-bit counter
        w_ = f_.newInst(Op::Phi, i64());
        wn_ = f_.newInst(Op::Add, i64());
        Value *init = invariant(iv_.init);
        for (Block *p : h->preds()) w_->addOp(p == ph_ ? init : static_cast<Value *>(wn_));
        h->insertBefore(w_, h->first());
        wn_->addOp(w_);
        wn_->addOp(invariant(iv_.step));
        iv_.next->parent()->insertAfter(wn_, iv_.next);
        for (Inst *x : exts) {
            Value *v = x->op(0);
            x->replaceAllUsesWith(wide(v));
            f_.erase(x);
            if (Inst *o = asInst(v)) if (!o->hasUses()) eraseDead(f_, o);
        }
        // the test in 64 bits
        if (tested) {
            Inst *c = t.compare;
            Inst *n = f_.newInst(Op::ICmp, c->type());
            n->setPred(c->pred());
            for (Value *o : c->ops()) n->addOp(o == iv_.phi ? w_ : o == iv_.next ? wn_ : invariant(o));
            c->parent()->insertBefore(n, c);
            c->replaceAllUsesWith(n);
            f_.erase(c);
        }
        // what still reads the i32 counter reads a truncation; the counter itself goes when nothing else does
        truncate(iv_.phi, w_, iv_.next, h->firstNonPhi());
        truncate(iv_.next, wn_, iv_.phi, wn_->next());
        if (iv_.phi->uses().size() == 1 && iv_.next->uses().size() == 1) {
            iv_.phi->dropOps();
            f_.erase(iv_.next);
            f_.erase(iv_.phi);
        }
        return true;
    }

    Function &f_;
    const Loop &l_;
    Block *ph_ = nullptr;
    InductionVar iv_;
    Inst *w_ = nullptr, *wn_ = nullptr;
    std::unordered_map<const Value *, Value *> wide_;

    static bool arith(const Inst *i) {
        return i->op() == Op::Add || i->op() == Op::Sub || i->op() == Op::Mul ||
               (i->op() == Op::Shl && asInt(i->op(1)) != nullptr);
    }

    // v is the counter, or i32 arithmetic of it and loop-invariant values
    bool can(Value *v, int depth) {
        if (v == iv_.phi || v == iv_.next) return true;
        if (v->type() != i32() || depth > 8 || !l_.defines(v)) return false;
        Inst *i = static_cast<Inst *>(v);
        if (!arith(i)) return false;
        bool counter = false;
        for (Value *o : i->ops()) {
            if (l_.invariant(o)) {
                ConstInt *k = asInt(o);
                if (k != nullptr && (k->value() > (1 << 30) || k->value() < -(1 << 30))) return false;
                continue;
            }
            if (!can(o, depth + 1)) return false;
            counter = true;
        }
        return counter;
    }

    // a loop-invariant i32 value extended before the loop
    Value *invariant(Value *v) {
        std::unordered_map<const Value *, Value *>::iterator it = wide_.find(v);
        if (it != wide_.end()) return it->second;
        Value *r;
        if (ConstInt *k = asInt(v)) {
            r = f_.constInt(i64(), k->value());
        } else {
            Inst *x = f_.newInst(Op::SExt, i64());
            x->addOp(v);
            ph_->insertBefore(x, ph_->terminator());
            r = x;
        }
        wide_[v] = r;
        return r;
    }

    // v (can(v)) computed in 64 bits, right after v
    Value *wide(Value *v) {
        if (v == iv_.phi) return w_;
        if (v == iv_.next) return wn_;
        if (l_.invariant(v)) return invariant(v);
        std::unordered_map<const Value *, Value *>::iterator it = wide_.find(v);
        if (it != wide_.end()) return it->second;
        Inst *i = static_cast<Inst *>(v);
        Inst *x = f_.newInst(i->op(), i64());
        for (Value *o : i->ops())
            x->addOp(i->op() == Op::Shl && o == i->op(1) ? f_.constInt(i64(), asInt(o)->value()) : wide(o));
        i->parent()->insertAfter(x, i);
        wide_[v] = x;
        return x;
    }

    void truncate(Inst *v, Inst *w, Inst *keep, Inst *at) {
        std::vector<Use> uses = v->uses();
        Inst *tr = nullptr;
        for (const Use &u : uses) {
            if (u.user == keep) continue;
            if (tr == nullptr) {
                tr = f_.newInst(Op::Trunc, i32());
                tr->addOp(w);
                at->parent()->insertBefore(tr, at);
            }
            u.user->setOp(u.index, tr);
        }
    }
};

bool indVars(Function &f, PassContext &cx) {
    bool changed = formLoops(f);
    DomTree dom(f);
    LoopInfo li(f, dom);
    const bool pointers = stepPointers(cx.target);
    for (Loop *l : li.postOrder()) {
        if (!l->innermost()) continue;
        if (!pointers) {
            Widener w(f, *l);
            if (w.run()) changed = true;
        }
        Reducer r(f, li, *l, pointers);
        if (r.run()) changed = true;
    }
    return changed;
}

RegisterPass regIndVars("indvars", Stage::Loop, 1, indVars, 40);

} // namespace

} // namespace ir
