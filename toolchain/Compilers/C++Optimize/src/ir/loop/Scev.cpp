#include "Scev.h"

#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <functional>
#include <unordered_map>

namespace ir {

std::vector<InductionVar> inductionVars(const Loop &l) {
    std::vector<InductionVar> out;
    Block *ph = l.preheader(), *lt = l.latch();
    if (ph == nullptr || lt == nullptr) return out;
    Block *h = l.header();
    const int pi = h->predIndex(ph), li = h->predIndex(lt);
    for (Inst *phi : h->phis()) {
        Inst *n = asInst(phi->op(static_cast<unsigned>(li)));
        if (n == nullptr || !l.defines(n) || n->numOps() != 2) continue;
        InductionVar iv;
        iv.phi = phi;
        iv.init = phi->op(static_cast<unsigned>(pi));
        iv.next = n;
        if ((n->op() == Op::Add || n->op() == Op::PtrAdd) && n->op(0) == phi && l.invariant(n->op(1))) iv.step = n->op(1);
        else if (n->op() == Op::Add && n->op(1) == phi && l.invariant(n->op(0))) iv.step = n->op(0);
        else continue;
        if (ConstInt *c = asInt(iv.step)) {
            iv.constStep = true;
            iv.stepValue = c->value();
        }
        out.push_back(iv);
    }
    return out;
}

bool findExitTest(const Loop &l, ExitTest *out) {
    Block *e = l.latchExit();
    if (e == nullptr) return false;
    Inst *t = l.latch()->terminator();
    Inst *c = asInst(t->op(0), Op::ICmp);
    if (c == nullptr || !l.defines(c)) return false;
    const bool onTrue = t->target(0) == l.header();
    for (const InductionVar &iv : inductionVars(l))
        for (int side = 0; side < 2; side++) {
            Value *x = c->op(static_cast<unsigned>(side)), *other = c->op(static_cast<unsigned>(1 - side));
            if ((x != iv.phi && x != iv.next) || !l.invariant(other)) continue;
            Pred q = side == 0 ? c->pred() : swapPred(c->pred());
            if (!onTrue) q = invertPred(q);
            if (q == Pred::None) continue;
            out->iv = iv;
            out->testsNext = x == iv.next;
            out->pred = q;
            out->bound = other;
            out->compare = c;
            out->exit = e;
            return true;
        }
    return false;
}

std::int64_t constantTripCount(Function &f, const Loop &l, int limit) {
    Block *e = l.latchExit(), *ph = l.preheader();
    if (e == nullptr || ph == nullptr) return -1;
    Block *lt = l.latch(), *h = l.header();
    Inst *t = lt->terminator();
    const bool onTrue = t->target(0) == h;
    const unsigned pi = static_cast<unsigned>(h->predIndex(ph)), li = static_cast<unsigned>(h->predIndex(lt));
    std::unordered_map<const Value *, Value *> env, memo;
    for (Inst *phi : h->phis())
        if (phi->op(pi)->isConst()) env[phi] = phi->op(pi);
    std::function<Value *(Value *, int)> eval = [&](Value *v, int depth) -> Value * {
        if (v->isConst()) return v;
        if (!l.defines(v)) return nullptr;
        Inst *i = static_cast<Inst *>(v);
        if (i->isPhi()) {
            if (i->parent() != h) return nullptr;
            std::unordered_map<const Value *, Value *>::iterator it = env.find(i);
            return it != env.end() ? it->second : nullptr;
        }
        std::unordered_map<const Value *, Value *>::iterator m = memo.find(i);
        if (m != memo.end()) return m->second;
        Value *r = nullptr;
        if (depth < 64 && i->isPure() && i->numOps() > 0) {
            std::vector<Value *> ops;
            for (Value *o : i->ops()) {
                Value *x = eval(o, depth + 1);
                if (x == nullptr) { ops.clear(); break; }
                ops.push_back(x);
            }
            if (!ops.empty()) r = foldConstant(f, i->op(), i->type(), i->pred(), ops);
        }
        memo[i] = r;
        return r;
    };
    for (int k = 1; k <= limit; k++) {
        memo.clear();
        ConstInt *c = asInt(eval(t->op(0), 0));
        if (c == nullptr) return -1;
        if ((c->value() != 0) != onTrue) return k;
        std::unordered_map<const Value *, Value *> next;
        for (Inst *phi : h->phis()) {
            if (env.count(phi) == 0) continue;
            Value *x = eval(phi->op(li), 0);
            if (x != nullptr && x->isConst()) next[phi] = x;
        }
        env.swap(next);
    }
    return -1;
}

bool knownPositive(const LoopInfo &li, const Loop &l, Value *v) {
    if (ConstInt *c = asInt(v)) return c->value() > 0;
    Inst *phi = asInst(v, Op::Phi);
    if (phi == nullptr) return false;
    Loop *outer = li.loopOf(phi->parent());
    if (outer == nullptr || outer == &l || outer->header() != phi->parent() || !outer->contains(&l)) return false;
    ExitTest t;
    if (!findExitTest(*outer, &t) || t.iv.phi != phi) return false;
    ConstInt *init = asInt(t.iv.init);
    return init != nullptr && init->value() > 0 && t.iv.constStep && t.iv.stepValue > 0 &&
           (t.pred == Pred::Slt || t.pred == Pred::Sle);
}

namespace {

// Builds at the end of a block, folding constants; with no block it only folds (null for what is not constant).
class Emit {
public:
    Emit(Function &f, Block *at) : f_(f), at_(at) {}
    Value *op(Op op, Type t, Value *a, Value *b = nullptr, Pred p = Pred::None) {
        if (a == nullptr || (b == nullptr && op != Op::SExt && op != Op::ZExt && op != Op::Trunc)) return nullptr;
        std::vector<Value *> ops(1, a);
        if (b != nullptr) ops.push_back(b);
        bool allConst = true;
        for (Value *v : ops) if (!v->isConst()) allConst = false;
        if (allConst)
            if (Value *k = foldConstant(f_, op, t, p, ops)) return k;
        if (at_ == nullptr) return nullptr;
        Inst *i = f_.newInst(op, t);
        i->setPred(p);
        for (Value *v : ops) i->addOp(v);
        at_->insertBefore(i, at_->terminator());
        return i;
    }
    Value *c64(std::int64_t v) { return f_.constInt(i64(), v); }
private:
    Function &f_;
    Block *at_;
};

} // namespace

Value *tripCountValue(Function &f, const LoopInfo &li, const Loop &l, const ExitTest &t, Block *at) {
    const Type ty = t.iv.phi->type();
    if (!ty.isInt() || ty.isVector() || ty.bits(64) > 32 || ty.bits(64) < 8) return nullptr;
    const Pred p = t.pred;
    const bool sgn = p == Pred::Slt || p == Pred::Sle || p == Pred::Sgt || p == Pred::Sge;
    const bool uns = p == Pred::Ult || p == Pred::Ule || p == Pred::Ugt || p == Pred::Uge;
    Emit e(f, at);
    const int w = ty.bits(64);
    std::int64_t d = 0;
    Value *dv = nullptr;          // a loop-invariant step known positive (i64)
    if (t.iv.constStep) {
        d = normalize(t.iv.stepValue, w);
        if (d == 0) return nullptr;
    } else {
        if (!(p == Pred::Slt || p == Pred::Sle) || !knownPositive(li, l, t.iv.step)) return nullptr;
        dv = e.op(Op::SExt, i64(), t.iv.step);
        if (dv == nullptr) return nullptr;
    }
    if (uns && d != 1 && d != -1) return nullptr;
    if (!sgn && !uns && p != Pred::Ne) return nullptr;
    if (p == Pred::Ne && d != 1 && d != -1) return nullptr;
    const bool up = dv != nullptr || d > 0;
    if ((p == Pred::Slt || p == Pred::Sle || p == Pred::Ult || p == Pred::Ule) != up && p != Pred::Ne) return nullptr;
    // the first value tested, in the counter's width, then extended
    Value *t0 = t.iv.init;
    if (t.testsNext) t0 = e.op(Op::Add, ty, t0, dv != nullptr ? t.iv.step : f.constInt(ty, d));
    const Op ext = uns || p == Pred::Ne ? Op::ZExt : Op::SExt;
    Value *bound = t.bound;
    if (p == Pred::Ule || p == Pred::Uge) {
        // x <= UMAX and x >= 0 never fail: only a constant bound that makes the test finite
        ConstInt *b = asInt(bound);
        if (b == nullptr) return nullptr;
        const std::uint64_t ub = b->uvalue(64);
        if (p == Pred::Ule && ub == (w >= 64 ? ~0ULL : (1ULL << w) - 1)) return nullptr;
        if (p == Pred::Uge && ub == 0) return nullptr;
    }
    Value *fails;                 // how many turns pass the test before one fails
    if (p == Pred::Ne) {
        Value *diff = up ? e.op(Op::Sub, ty, bound, t0) : e.op(Op::Sub, ty, t0, bound);
        fails = e.op(Op::ZExt, i64(), diff);
    } else {
        Value *n = e.op(ext, i64(), bound), *x = e.op(ext, i64(), t0);
        if (p == Pred::Sle || p == Pred::Ule) n = e.op(Op::Add, i64(), n, e.c64(1));
        if (p == Pred::Sge || p == Pred::Uge) n = e.op(Op::Sub, i64(), n, e.c64(1));
        Value *diff = up ? e.op(Op::Sub, i64(), n, x) : e.op(Op::Sub, i64(), x, n);
        diff = e.op(Op::SMax, i64(), diff, e.c64(0));
        Value *by = dv != nullptr ? dv : e.c64(d > 0 ? d : -d);
        if (dv == nullptr && (d == 1 || d == -1)) {
            fails = diff;
        } else {
            Value *num = e.op(Op::Add, i64(), diff, e.op(Op::Sub, i64(), by, e.c64(1)));
            fails = e.op(Op::SDiv, i64(), num, by);
        }
    }
    return e.op(Op::Add, i64(), fails, e.c64(1));
}

std::vector<TripFacts> tripFacts(Function &f, bool materialize) {
    std::vector<TripFacts> out;
    DomTree dom(f);
    LoopInfo li(f, dom);
    for (Loop *l : li.postOrder()) {
        if (!l->innermost() || l->preheader() == nullptr || l->latchExit() == nullptr) continue;
        TripFacts t;
        t.header = l->header();
        t.preheader = l->preheader();
        t.singleBlock = l->blocks().size() == 1;
        ExitTest et;
        if (findExitTest(*l, &et)) {
            if (ConstInt *c = asInt(tripCountValue(f, li, *l, et, nullptr))) t.constant = c->value();
            if (materialize) t.count = tripCountValue(f, li, *l, et, t.preheader);
        }
        if (t.constant < 0) t.constant = constantTripCount(f, *l, 64);
        if (t.constant >= 0 && t.count == nullptr && materialize) t.count = f.constInt(i64(), t.constant);
        if (t.constant < 0 && t.count == nullptr) continue;
        out.push_back(t);
    }
    return out;
}

} // namespace ir
