// **Simplify** (the design's pass 2): constants folded, and each instruction put in a canonical form the later passes
// and the instruction selectors expect - a constant on the right, compares normalised, a mask of 0xff or 0xffff as a
// zero-extension, a multiply or unsigned divide by a power of two as a shift, a member's offset in the load's
// displacement, the C library's sqrt, fabs and abs as the instructions the target has, and a select between the two
// sides of a compare as min, max or abs. A worklist runs until nothing changes. The scheme is LLVM's InstCombine's
// and GCC's forwprop/match.pd's, much reduced; the rules are written here from C's semantics.

#include "Passes.h"

#include <cmath>
#include <unordered_set>

namespace ir {

int log2Exact(std::uint64_t v) {
    if (v == 0 || (v & (v - 1)) != 0) return -1;
    int k = 0;
    while ((v >> k) != 1) k++;
    return k;
}

static double roundTo(Type t, double v) { return t.kind == Ty::F32 ? static_cast<double>(static_cast<float>(v)) : v; }

Value *foldConstant(Function &f, Op op, Type t, Pred pred, Value *const *ops, std::size_t n) {
    const int pb = f.module() != nullptr ? f.module()->ptrBits() : 64;
    if (n == 0) return nullptr;
    for (std::size_t k = 0; k < n; k++)
        if (ops[k] == nullptr || !ops[k]->isConst()) return nullptr;
    if (t.isVector()) return nullptr;
    auto I = [&](std::size_t k) { return static_cast<ConstInt *>(ops[k])->value(); };
    auto U = [&](std::size_t k) { return static_cast<ConstInt *>(ops[k])->uvalue(pb); };
    auto D = [&](std::size_t k) { return static_cast<ConstFP *>(ops[k])->value(); };
    const int bits = t.bits(pb);
    if ((op >= Op::Add && op <= Op::Xor) || (op >= Op::SMin && op <= Op::UMax)) {
        if (!ops[0]->isConstInt() || !ops[1]->isConstInt()) return nullptr;
        const std::int64_t a = I(0), b = I(1);
        const std::uint64_t ua = U(0), ub = U(1);
        std::int64_t r;
        switch (op) {
        case Op::Add: r = static_cast<std::int64_t>(ua + ub); break;
        case Op::Sub: r = static_cast<std::int64_t>(ua - ub); break;
        case Op::Mul: r = static_cast<std::int64_t>(ua * ub); break;
        case Op::SDiv: if (b == 0 || (b == -1 && a == normalize(std::int64_t(1) << (bits - 1), bits))) return nullptr; r = a / b; break;
        case Op::SRem: if (b == 0 || b == -1) return b == -1 ? f.constInt(t, 0) : nullptr; r = a % b; break;
        case Op::UDiv: if (ub == 0) return nullptr; r = static_cast<std::int64_t>(ua / ub); break;
        case Op::URem: if (ub == 0) return nullptr; r = static_cast<std::int64_t>(ua % ub); break;
        case Op::Shl: if (ub >= static_cast<std::uint64_t>(bits)) return nullptr; r = static_cast<std::int64_t>(ua << ub); break;
        case Op::LShr: if (ub >= static_cast<std::uint64_t>(bits)) return nullptr; r = static_cast<std::int64_t>(ua >> ub); break;
        case Op::AShr: if (ub >= static_cast<std::uint64_t>(bits)) return nullptr; r = a >> ub; break;
        case Op::And: r = a & b; break;
        case Op::Or: r = a | b; break;
        case Op::Xor: r = a ^ b; break;
        case Op::SMin: r = a < b ? a : b; break;
        case Op::SMax: r = a > b ? a : b; break;
        case Op::UMin: r = ua < ub ? a : b; break;
        case Op::UMax: r = ua > ub ? a : b; break;
        default: return nullptr;
        }
        return f.constInt(t, r);
    }
    switch (op) {
    case Op::FAdd: return f.constFP(t, roundTo(t, D(0) + D(1)));
    case Op::FSub: return f.constFP(t, roundTo(t, D(0) - D(1)));
    case Op::FMul: return f.constFP(t, roundTo(t, D(0) * D(1)));
    case Op::FDiv: return f.constFP(t, roundTo(t, D(0) / D(1)));
    case Op::FNeg: return f.constFP(t, -D(0));
    case Op::FAbs: return f.constFP(t, std::fabs(D(0)));
    case Op::Sqrt: return f.constFP(t, roundTo(t, std::sqrt(D(0))));
    case Op::Abs: { const std::int64_t a = I(0); return f.constInt(t, a < 0 ? static_cast<std::int64_t>(0 - static_cast<std::uint64_t>(a)) : a); }
    case Op::ICmp: {
        const std::int64_t a = I(0), b = I(1);
        const std::uint64_t ua = U(0), ub = U(1);
        bool r;
        switch (pred) {
        case Pred::Eq: r = ua == ub; break;
        case Pred::Ne: r = ua != ub; break;
        case Pred::Slt: r = a < b; break;
        case Pred::Sle: r = a <= b; break;
        case Pred::Sgt: r = a > b; break;
        case Pred::Sge: r = a >= b; break;
        case Pred::Ult: r = ua < ub; break;
        case Pred::Ule: r = ua <= ub; break;
        case Pred::Ugt: r = ua > ub; break;
        case Pred::Uge: r = ua >= ub; break;
        default: return nullptr;
        }
        return f.boolConst(r);
    }
    case Op::FCmp: {
        const double a = D(0), b = D(1);
        bool r;
        switch (pred) {
        case Pred::FEq: r = a == b; break;
        case Pred::FNe: r = a != b; break;
        case Pred::FLt: r = a < b; break;
        case Pred::FLe: r = a <= b; break;
        case Pred::FGt: r = a > b; break;
        case Pred::FGe: r = a >= b; break;
        default: return nullptr;
        }
        return f.boolConst(r);
    }
    case Op::Select: return I(0) != 0 ? ops[1] : ops[2];
    case Op::Trunc: case Op::SExt: case Op::PtrToInt: case Op::IntToPtr:
        return f.constInt(t, I(0));
    case Op::ZExt: return f.constInt(t, static_cast<std::int64_t>(U(0)));
    case Op::FPTrunc: case Op::FPExt: return f.constFP(t, roundTo(t, D(0)));
    case Op::SIToFP: return f.constFP(t, t.kind == Ty::F32 ? static_cast<double>(static_cast<float>(I(0))) : static_cast<double>(I(0)));
    case Op::UIToFP: return f.constFP(t, t.kind == Ty::F32 ? static_cast<double>(static_cast<float>(U(0))) : static_cast<double>(U(0)));
    case Op::FPToSI: case Op::FPToUI: {
        const double d = D(0);
        if (!(d > -9.2e18 && d < 9.2e18)) return nullptr;           // out of range: what the machine gives, not folded
        if (op == Op::FPToUI && d < 0) return nullptr;
        const std::int64_t v = static_cast<std::int64_t>(d);
        if (normalize(v, bits) != v && op == Op::FPToSI) return nullptr;
        return f.constInt(t, v);
    }
    case Op::PtrAdd: return f.constInt(t, static_cast<std::int64_t>(U(0) + U(1)));
    case Op::Copy: return ops[0];
    default: return nullptr;
    }
}

int eraseDead(Function &f, Inst *i) {
    int n = 0;
    std::vector<Inst *> stack(1, i);
    while (!stack.empty()) {
        Inst *d = stack.back();
        stack.pop_back();
        if (d->erased() || d->hasUses() || d->hasSideEffects() || d->parent() == nullptr) continue;
        const SmallVec<Value *, 3> ops = d->ops();
        f.erase(d);
        n++;
        for (Value *v : ops)
            if (Inst *o = asInst(v)) stack.push_back(o);
    }
    return n;
}

namespace {

class Simplifier {
public:
    Simplifier(Function &f, PassContext &cx) : f_(f), cx_(cx), pb_(f.module()->ptrBits()) {}
    bool run();

private:
    Function &f_;
    PassContext &cx_;
    int pb_;
    std::vector<Inst *> work_;
    std::vector<char> queued_;          // by value id: on the worklist
    bool changed_ = false;

    void push(Inst *i) {
        if (i == nullptr || i->erased()) return;
        const std::size_t id = static_cast<std::size_t>(i->id());
        if (id >= queued_.size()) queued_.resize(id + id / 2 + 64, 0);
        if (queued_[id]) return;
        queued_[id] = 1;
        work_.push_back(i);
    }
    void pushUsers(Value *v) { for (const Use &u : v->uses()) push(u.user); }
    Inst *before(Inst *at, Op op, Type t) {
        Inst *n = f_.newInst(op, t);
        at->parent()->insertBefore(n, at);
        push(n);
        return n;
    }
    Value *mk1(Inst *at, Op op, Type t, Value *a) { Inst *n = before(at, op, t); n->addOp(a); return n; }
    Value *mk2(Inst *at, Op op, Type t, Value *a, Value *b) { Inst *n = before(at, op, t); n->addOp(a); n->addOp(b); return n; }
    Value *notOf(Inst *at, Value *c) { return mk2(at, Op::Xor, i1(), c, f_.boolConst(true)); }
    Value *visit(Inst *i);
    Value *intBinary(Inst *i);
    Value *divideByConstant(Inst *i, Value *a, std::int64_t c);
    Value *compare(Inst *i);
    Value *select(Inst *i);
    Value *cast(Inst *i);
};

bool isAllOnes(ConstInt *c) { return c != nullptr && c->value() == -1; }

Value *Simplifier::intBinary(Inst *i) {
    const Type t = i->type();
    const int bits = t.bits(pb_);
    Value *a = i->op(0), *b = i->op(1);
    ConstInt *cb = asInt(b);
    const Op op = i->op();
    if (isCommutative(op) && a->isConst() && !b->isConst()) {
        i->setOp(0, b);
        i->setOp(1, a);
        changed_ = true;
        std::swap(a, b);
        cb = asInt(b);
    }
    const std::int64_t c = cb != nullptr ? cb->value() : 0;
    const std::uint64_t uc = cb != nullptr ? cb->uvalue(pb_) : 0;
    switch (op) {
    case Op::Add:
        if (cb != nullptr && c == 0) return a;
        if (cb != nullptr)
            if (Inst *in = asInst(a, Op::Add))
                if (ConstInt *c1 = asInt(in->op(1))) return mk2(i, Op::Add, t, in->op(0), f_.constInt(t, c1->value() + c));
        break;
    case Op::Sub:
        if (cb != nullptr && c == 0) return a;
        if (a == b) return f_.constInt(t, 0);
        if (cb != nullptr) return mk2(i, Op::Add, t, a, f_.constInt(t, -c));
        if (ConstInt *ca = asInt(a))
            if (ca->value() == 0)
                if (Inst *in = asInst(b, Op::Sub))
                    if (ConstInt *z = asInt(in->op(0)))
                        if (z->value() == 0) return in->op(1);
        break;
    case Op::Mul: {
        if (cb != nullptr && c == 0) return b;
        if (cb != nullptr && c == 1) return a;
        const int k = cb != nullptr ? log2Exact(uc) : -1;
        if (k > 0) return mk2(i, Op::Shl, t, a, f_.constInt(t, k));
        if (cb != nullptr)
            if (Inst *in = asInst(a, Op::Mul))
                if (ConstInt *c1 = asInt(in->op(1)))
                    return mk2(i, Op::Mul, t, in->op(0), f_.constInt(t, static_cast<std::int64_t>(c1->uvalue(pb_) * uc)));
        break;
    }
    case Op::UDiv: {
        if (cb != nullptr && c == 1) return a;
        const int k = cb != nullptr ? log2Exact(uc) : -1;
        if (k > 0) return mk2(i, Op::LShr, t, a, f_.constInt(t, k));
        if (cb != nullptr) return divideByConstant(i, a, c);
        break;
    }
    case Op::URem: {
        if (cb != nullptr && c == 1) return f_.constInt(t, 0);
        const int k = cb != nullptr ? log2Exact(uc) : -1;
        if (k > 0) return mk2(i, Op::And, t, a, f_.constInt(t, static_cast<std::int64_t>(uc - 1)));
        if (cb != nullptr) return divideByConstant(i, a, c);
        break;
    }
    case Op::SDiv: case Op::SRem: {
        if (cb != nullptr && c == 1) return op == Op::SDiv ? a : f_.constInt(t, 0);
        const int k = cb != nullptr && c > 1 ? log2Exact(static_cast<std::uint64_t>(c)) : -1;
        if (k > 0 && bits >= 32) {
            // round toward zero: add 2^k - 1 to a negative dividend first
            Value *sign = mk2(i, Op::AShr, t, a, f_.constInt(t, bits - 1));
            Value *bias = mk2(i, Op::LShr, t, sign, f_.constInt(t, bits - k));
            Value *sum = mk2(i, Op::Add, t, a, bias);
            if (op == Op::SDiv) return mk2(i, Op::AShr, t, sum, f_.constInt(t, k));
            Value *down = mk2(i, Op::And, t, sum, f_.constInt(t, -c));
            return mk2(i, Op::Sub, t, a, down);
        }
        if (cb != nullptr) return divideByConstant(i, a, c);
        break;
    }
    case Op::And:
        if (cb != nullptr && c == 0) return b;
        if (isAllOnes(cb)) return a;
        if (a == b) return a;
        if (cb != nullptr && (uc == 0xff || uc == 0xffff) && bits > (uc == 0xff ? 8 : 16) && t.kind != Ty::I1) {
            const Type narrow = uc == 0xff ? i8() : i16();
            if (Inst *z = asInst(a, Op::ZExt))
                if (z->op(0)->type().bits(pb_) <= narrow.bits(pb_)) return a;
            return mk1(i, Op::ZExt, t, mk1(i, Op::Trunc, narrow, a));
        }
        if (cb != nullptr)
            if (Inst *z = asInst(a, Op::ZExt))     // (zext x) & mask that keeps all of x
                if (z->op(0)->type().bits(pb_) < 64 && (uc | ((std::uint64_t(1) << z->op(0)->type().bits(pb_)) - 1)) == uc) return a;
        break;
    case Op::Or:
        if (cb != nullptr && c == 0) return a;
        if (isAllOnes(cb)) return b;
        if (a == b) return a;
        break;
    case Op::Xor:
        if (cb != nullptr && c == 0) return a;
        if (a == b) return f_.constInt(t, 0);
        if (cb != nullptr)
            if (Inst *in = asInst(a, Op::Xor))
                if (ConstInt *c1 = asInt(in->op(1))) {
                    const std::int64_t both = c1->value() ^ c;
                    if (both == 0) return in->op(0);
                    return mk2(i, Op::Xor, t, in->op(0), f_.constInt(t, both));
                }
        if (t.kind == Ty::I1 && cb != nullptr && c != 0)
            if (Inst *cmp = asInst(a))
                if ((cmp->op() == Op::ICmp || cmp->op() == Op::FCmp) && cmp->hasUses()) {
                    const Pred inv = invertPred(cmp->pred());
                    if (inv != Pred::None) {
                        Inst *n = before(i, cmp->op(), i1());
                        n->setPred(inv);
                        n->addOp(cmp->op(0));
                        n->addOp(cmp->op(1));
                        return n;
                    }
                }
        break;
    case Op::Shl: case Op::LShr: case Op::AShr:
        if (cb != nullptr && c == 0) return a;
        if (ConstInt *ca = asInt(a)) if (ca->value() == 0) return a;
        break;
    case Op::SMin: case Op::SMax: case Op::UMin: case Op::UMax:
        if (a == b) return a;
        break;
    default:
        break;
    }
    return nullptr;
}

// **Division by a constant as a multiply** (Granlund and Montgomery, 1994): n / d for a 32-bit n is the high part of
// n times a "magic" reciprocal m = ceil(2^p / d), shifted, for the least p at which m's error (m d - 2^p) times any n
// stays under 2^p - so the result is exact for every n, as each case below is derived. A 64-bit multiply and shifts
// stand for the high-part multiply the IR has no operation for. A reciprocal of 33 bits is applied as n * (m - 2^32)
// plus n. Signed: the quotient of the magnitude, one added for a negative n (truncation toward zero); a negative
// divisor is the positive one negated (a remainder keeps the dividend's sign, so a % -d is a % d). A remainder is
// n - q d. Only where TargetInfo::divideByMultiply says the multiply is cheap (and never a division that could trap).
Value *Simplifier::divideByConstant(Inst *i, Value *a, std::int64_t c) {
    const Type t = i->type();
    const Op op = i->op();
    if (!cx_.target.divideByMultiply(t) || t != i32()) return nullptr;
    const bool sgn = op == Op::SDiv || op == Op::SRem, rem = op == Op::SRem || op == Op::URem;
    const std::int64_t c32 = normalize(c, 32);
    if (sgn && c32 < 0) {
        if (c32 == -1 || c32 == std::int64_t(INT32_MIN)) return nullptr;
        // a / -d is -(a / d); a % -d is a % d
        Value *pos = mk2(i, op, t, a, f_.constInt(t, -c32));
        return rem ? pos : mk2(i, Op::Sub, t, f_.constInt(t, 0), pos);
    }
    const std::uint64_t d = sgn ? static_cast<std::uint64_t>(c32) : static_cast<std::uint64_t>(c32) & 0xffffffffull;
    if (d < 3 || log2Exact(d) >= 0) return nullptr;
    // the least p (32 at the least) whose m = ceil(2^p / d) errs by at most 2^(p-32) (unsigned) or 2^(p-31) (signed)
    int p = 32;
    std::uint64_t m = 0;
    for (; p <= 64; p++) {
        const std::uint64_t down = p < 64 ? (std::uint64_t(1) << p) / d : ~std::uint64_t(0) / d;   // d is no power of 2
        m = down + 1;
        const std::uint64_t err = m * d - (p < 64 ? std::uint64_t(1) << p : 0);     // mod 2^64: the true error, < d
        const int room = p - (sgn ? 31 : 32);
        if (err <= (std::uint64_t(1) << room)) break;
    }
    if (p > (sgn ? 63 : 64)) return nullptr;
    if (cx_.target.multipliesHigh()) {
        const bool more = m >= (std::uint64_t(1) << 32);          // a reciprocal of 33 bits
        Value *hi = mk2(i, sgn ? Op::MulHiS : Op::MulHiU, t, a, f_.constInt(t, static_cast<std::int64_t>(m & 0xffffffffull)));
        const int by = p - 32;
        Value *q;
        if (more) {
            // n may carry out of hi + n: half their difference, then hi
            q = mk2(i, Op::Add, t, mk2(i, Op::LShr, t, mk2(i, Op::Sub, t, a, hi), f_.constInt(t, 1)), hi);
            if (by > 1) q = mk2(i, Op::LShr, t, q, f_.constInt(t, by - 1));
        } else {
            q = by > 0 ? mk2(i, sgn ? Op::AShr : Op::LShr, t, hi, f_.constInt(t, by)) : hi;
        }
        if (sgn) q = mk2(i, Op::Sub, t, q, mk2(i, Op::AShr, t, a, f_.constInt(t, 31)));
        if (!rem) return q;
        return mk2(i, Op::Sub, t, a, mk2(i, Op::Mul, t, q, f_.constInt(t, c32)));
    }
    const Type w = i64();
    Value *n = mk1(i, sgn ? Op::SExt : Op::ZExt, w, a);
    const Op shr = sgn ? Op::AShr : Op::LShr;
    Value *q64;
    if (m < (std::uint64_t(1) << 32)) {
        q64 = mk2(i, shr, w, mk2(i, Op::Mul, w, n, f_.constInt(w, static_cast<std::int64_t>(m))), f_.constInt(w, p));
    } else {
        const std::uint64_t low = m - (std::uint64_t(1) << 32);
        Value *hi = mk2(i, shr, w, mk2(i, Op::Mul, w, n, f_.constInt(w, static_cast<std::int64_t>(low))), f_.constInt(w, 32));
        q64 = mk2(i, shr, w, mk2(i, Op::Add, w, hi, n), f_.constInt(w, p - 32));
    }
    Value *q = mk1(i, Op::Trunc, t, q64);
    if (sgn) q = mk2(i, Op::Sub, t, q, mk2(i, Op::AShr, t, a, f_.constInt(t, 31)));
    if (!rem) return q;
    return mk2(i, Op::Sub, t, a, mk2(i, Op::Mul, t, q, f_.constInt(t, c32)));
}

Value *Simplifier::compare(Inst *i) {
    Value *a = i->op(0), *b = i->op(1);
    if (a->isConst() && !b->isConst()) {
        i->setOp(0, b);
        i->setOp(1, a);
        i->setPred(swapPred(i->pred()));
        changed_ = true;
        std::swap(a, b);
    }
    if (i->op() == Op::FCmp) return nullptr;
    const Pred p = i->pred();
    if (a == b) {
        switch (p) {
        case Pred::Eq: case Pred::Sle: case Pred::Sge: case Pred::Ule: case Pred::Uge: return f_.boolConst(true);
        default: return f_.boolConst(false);
        }
    }
    ConstInt *cb = asInt(b);
    if (cb == nullptr) return nullptr;
    const std::uint64_t uc = cb->uvalue(pb_);
    if (p == Pred::Ult && uc == 0) return f_.boolConst(false);
    if (p == Pred::Uge && uc == 0) return f_.boolConst(true);
    // a truth made an int and tested again: the truth itself
    if (Inst *z = asInst(a, Op::ZExt))
        if (z->op(0)->type() == i1() && (p == Pred::Eq || p == Pred::Ne) && (uc == 0 || uc == 1)) {
            const bool same = (p == Pred::Ne) == (uc == 0);
            return same ? z->op(0) : notOf(i, z->op(0));
        }
    // a widened value against a constant the narrow type holds: compared narrow
    if (Inst *x = asInst(a))
        if ((x->op() == Op::ZExt || x->op() == Op::SExt) && x->op(0)->type() != i1()) {
            const Type n = x->op(0)->type();
            const int nb = n.bits(pb_);
            const std::int64_t c = cb->value();
            const bool fits = x->op() == Op::SExt ? normalize(c, nb) == c
                                                  : (nb < 64 && uc < (std::uint64_t(1) << nb));
            const bool signedPred = p == Pred::Slt || p == Pred::Sle || p == Pred::Sgt || p == Pred::Sge;
            const bool unsignedPred = p == Pred::Ult || p == Pred::Ule || p == Pred::Ugt || p == Pred::Uge;
            // sext keeps signed order, zext keeps unsigned order; equality both
            if (fits && (p == Pred::Eq || p == Pred::Ne || (signedPred && x->op() == Op::SExt) || (unsignedPred && x->op() == Op::ZExt))) {
                Inst *n2 = before(i, Op::ICmp, i1());
                n2->setPred(p);
                n2->addOp(x->op(0));
                n2->addOp(f_.constInt(n, c));
                return n2;
            }
        }
    return nullptr;
}

Value *Simplifier::select(Inst *i) {
    Value *c = i->op(0), *a = i->op(1), *b = i->op(2);
    if (ConstInt *k = asInt(c)) return k->value() != 0 ? a : b;
    if (a == b) return a;
    const Type t = i->type();
    {
        // select c, 1, 0: the truth widened; select c, 0, 1: its negation
        ConstInt *ka = asInt(a), *kb = asInt(b);
        if (ka != nullptr && kb != nullptr && t.isInt() && !t.isVector()) {
            const bool one0 = (ka->value() & 1) != 0 && ka->uvalue(pb_) == 1 && kb->value() == 0;
            const bool zero1 = ka->value() == 0 && kb->uvalue(pb_) == 1;
            if (t == i1()) return one0 || ka->value() != 0 ? c : notOf(i, c);
            if (one0) return mk1(i, Op::ZExt, t, c);
            if (zero1) return mk1(i, Op::ZExt, t, notOf(i, c));
        }
    }
    Inst *cmp = asInst(c, Op::ICmp);
    if (cmp == nullptr || !t.isInt() || t.isVector()) return nullptr;
    Value *x = cmp->op(0), *y = cmp->op(1);
    const Pred p = cmp->pred();
    // min and max: select (x < y), x, y and the like
    Op mm = Op::Count_;
    if ((a == x && b == y) || (a == y && b == x)) {
        const bool first = a == x;
        switch (p) {
        case Pred::Slt: case Pred::Sle: mm = first ? Op::SMin : Op::SMax; break;
        case Pred::Sgt: case Pred::Sge: mm = first ? Op::SMax : Op::SMin; break;
        case Pred::Ult: case Pred::Ule: mm = first ? Op::UMin : Op::UMax; break;
        case Pred::Ugt: case Pred::Uge: mm = first ? Op::UMax : Op::UMin; break;
        default: break;
        }
    }
    if (mm != Op::Count_ && x->type() == t && cx_.target.hasInstruction(mm, t)) return mk2(i, mm, t, x, y);
    // abs: select (x < 0), -x, x and select (x > -1), x, -x
    ConstInt *ky = asInt(y);
    auto negOf = [](Value *v, Value *of) {
        Inst *s = asInst(v, Op::Sub);
        if (s == nullptr || s->op(1) != of) return false;
        ConstInt *z = asInt(s->op(0));
        return z != nullptr && z->value() == 0;
    };
    if (ky != nullptr && x->type() == t && cx_.target.hasInstruction(Op::Abs, t)) {
        if ((p == Pred::Slt && ky->value() == 0) || (p == Pred::Sle && ky->value() == -1))
            if (negOf(a, x) && b == x) return mk1(i, Op::Abs, t, x);
        if ((p == Pred::Sgt && ky->value() == -1) || (p == Pred::Sge && ky->value() == 0))
            if (a == x && negOf(b, x)) return mk1(i, Op::Abs, t, x);
    }
    return nullptr;
}

Value *Simplifier::cast(Inst *i) {
    const Type t = i->type();
    Value *a = i->op(0);
    Inst *in = asInst(a);
    const Op op = i->op();
    if (in == nullptr) return nullptr;
    switch (op) {
    case Op::Trunc:
        if (in->op() == Op::Trunc) return mk1(i, Op::Trunc, t, in->op(0));
        if (in->op() == Op::ZExt || in->op() == Op::SExt) {
            Value *x = in->op(0);
            const int xb = x->type().bits(pb_), tb = t.bits(pb_);
            if (xb == tb) return x;
            if (xb < tb) return mk1(i, in->op(), t, x);
            return mk1(i, Op::Trunc, t, x);
        }
        break;
    case Op::ZExt:
        if (in->op() == Op::ZExt) return mk1(i, Op::ZExt, t, in->op(0));
        break;
    case Op::SExt:
        if (in->op() == Op::SExt || in->op() == Op::ZExt) return mk1(i, in->op(), t, in->op(0));
        break;
    case Op::PtrToInt:
        if (in->op() == Op::IntToPtr && in->op(0)->type() == t) return in->op(0);
        break;
    case Op::IntToPtr:
        if (in->op() == Op::PtrToInt && in->type() == f_.module()->intPtrType()) return in->op(0);
        break;
    default:
        break;
    }
    return nullptr;
}

Value *Simplifier::visit(Inst *i) {
    const Op op = i->op();
    if (op != Op::Phi && op != Op::Call && !i->isTerminator() && op != Op::Load && op != Op::Store &&
        op != Op::MemCpy && op != Op::MemSet) {
        bool allConst = i->numOps() > 0;
        for (Value *v : i->ops()) if (!v->isConst()) { allConst = false; break; }
        if (allConst)
            if (Value *k = foldConstant(f_, op, i->type(), i->pred(), i->ops())) return k;
    }
    if ((op >= Op::Add && op <= Op::Xor) || (op >= Op::SMin && op <= Op::UMax)) return intBinary(i);
    switch (op) {
    case Op::FAdd: case Op::FMul:
        if (i->op(0)->isConst() && !i->op(1)->isConst()) {
            Value *a = i->op(0);
            i->setOp(0, i->op(1));
            i->setOp(1, a);
            changed_ = true;
        }
        if (op == Op::FMul)
            if (ConstFP *k = asFP(i->op(1))) if (k->value() == 1.0) return i->op(0);
        return nullptr;
    case Op::FSub:
        if (ConstFP *k = asFP(i->op(1))) if (k->value() == 0.0 && !std::signbit(k->value())) return i->op(0);
        return nullptr;
    case Op::FDiv:
        if (ConstFP *k = asFP(i->op(1))) if (k->value() == 1.0) return i->op(0);
        return nullptr;
    case Op::ICmp: case Op::FCmp: return compare(i);
    case Op::Select: return select(i);
    case Op::Phi: {
        Value *same = nullptr;
        for (Value *v : i->ops()) {
            if (v == i || v == same) continue;
            if (same != nullptr) return nullptr;
            same = v;
        }
        return same != nullptr ? same : f_.undef(i->type());
    }
    case Op::PtrAdd: {
        ConstInt *c = asInt(i->op(1));
        if (c != nullptr && c->value() == 0) return i->op(0);
        if (c != nullptr)
            if (Inst *in = asInst(i->op(0), Op::PtrAdd))
                if (ConstInt *c1 = asInt(in->op(1)))
                    return mk2(i, Op::PtrAdd, ptrTy(), in->op(0), f_.constInt(c->type(), c->value() + c1->value()));
        return nullptr;
    }
    case Op::Load: case Op::Store:
        // a constant offset goes into the displacement
        if (Inst *in = asInst(i->op(0), Op::PtrAdd))
            if (ConstInt *c = asInt(in->op(1))) {
                const std::int64_t d = i->imm + c->value();
                if (d >= -0x40000000LL && d <= 0x40000000LL) {
                    i->setOp(0, in->op(0));
                    i->imm = d;
                    changed_ = true;
                    push(i);
                    push(in);
                }
            }
        // a character of a literal
        if (op == Op::Load && i->op(0)->isGlobal() && i->memType == i8() && i->imm >= 0) {
            const std::unordered_map<std::string, const std::string *> &texts = f_.module()->texts;
            const std::unordered_map<std::string, const std::string *>::const_iterator t = texts.find(static_cast<Global *>(i->op(0))->name());
            const std::size_t at = static_cast<std::size_t>(i->imm);
            if (t != texts.end() && at <= t->second->size())
                return f_.constInt(i8(), at < t->second->size() ? static_cast<signed char>((*t->second)[at]) : 0);
        }
        return nullptr;
    case Op::Call: {
        if (i->sym.empty() || i->numOps() != 1 || i->type().isVoid() || i->op(0)->type() != i->type()) return nullptr;
        // the library's function, not one of the unit's own by that name
        if (f_.module()->find(i->sym) != nullptr || f_.module()->declined.count(i->sym) != 0) return nullptr;
        const Op as = cx_.target.callAsInstruction(i->sym, i->type());
        if (as == Op::Count_) return nullptr;
        return mk1(i, as, i->type(), i->op(0));
    }
    case Op::CondBr:
        // a branch on a negated truth: on the truth, the arms the other way round
        if (Inst *x = asInst(i->op(0), Op::Xor))
            if (ConstInt *c = asInt(x->op(1)))
                if (c->value() != 0) {
                    Block *t0 = i->target(0);
                    i->setTarget(0, i->target(1));
                    i->setTarget(1, t0);
                    i->setOp(0, x->op(0));
                    changed_ = true;
                    push(x);
                }
        return nullptr;
    default:
        if (isCast(op)) return cast(i);
        return nullptr;
    }
}

bool Simplifier::run() {
    std::vector<Block *> order = reversePostOrder(f_);
    for (std::size_t k = order.size(); k-- > 0;)
        for (Inst *i = order[k]->last(); i != nullptr; i = i->prev()) push(i);
    std::size_t guard = 0;
    const std::size_t limit = 64 * (f_.instCount() + 16);
    while (!work_.empty() && guard++ < limit) {
        Inst *i = work_.back();
        work_.pop_back();
        queued_[static_cast<std::size_t>(i->id())] = 0;
        if (i->erased() || i->parent() == nullptr) continue;
        if (!i->hasUses() && !i->hasSideEffects()) {
            const SmallVec<Value *, 3> ops = i->ops();
            f_.erase(i);
            changed_ = true;
            for (Value *v : ops) push(asInst(v));
            continue;
        }
        Value *r = visit(i);
        if (r == nullptr || r == i) continue;
        pushUsers(i);
        i->replaceAllUsesWith(r);
        push(asInst(r));
        const SmallVec<Value *, 3> ops = i->ops();
        if (!i->hasSideEffects() || i->op() == Op::Call) f_.erase(i);
        for (Value *v : ops) push(asInst(v));
        changed_ = true;
    }
    return changed_;
}

} // namespace

bool simplify(Function &f, PassContext &cx) {
    Simplifier s(f, cx);
    return s.run();
}

} // namespace ir
