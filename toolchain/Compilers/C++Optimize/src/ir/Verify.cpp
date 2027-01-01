// **The verifier** (the design's section 3.1): run after the build and, in test builds and under --ir-verify, after
// every pass - the scheme of LLVM's -verify-each. It says the first fault it finds.

#include "Ir.h"
#include "analysis/Dom.h"

#include <algorithm>
#include <sstream>
#include <unordered_map>

namespace ir {

namespace {

class Verifier {
public:
    explicit Verifier(const Function &f) : f_(f), bits_(f.module() != nullptr ? f.module()->ptrBits() : 64) {}
    bool run(std::string *why);

private:
    const Function &f_;
    int bits_;
    std::ostringstream err_;
    bool ok_ = true;

    bool fault(const Inst *i, const std::string &what) {
        if (!ok_) return false;
        ok_ = false;
        err_ << f_.name() << ": ";
        if (i != nullptr) {
            err_ << "%" << i->id() << " (" << opName(i->op()) << ")";
            if (i->parent() != nullptr) err_ << " in b" << i->parent()->id();
            err_ << ": ";
        }
        err_ << what;
        return false;
    }
    bool sameType(const Inst *i, unsigned from, Type t) {
        for (unsigned k = from; k < i->numOps(); k++)
            if (i->op(k)->type() != t)
                return fault(i, "operand " + std::to_string(k) + " is " + typeName(i->op(k)->type()) + ", not " + typeName(t));
        return true;
    }
    bool count(const Inst *i, unsigned n) {
        if (i->numOps() != n) return fault(i, std::to_string(i->numOps()) + " operands, not " + std::to_string(n));
        return true;
    }
    bool types(const Inst *i);
};

bool Verifier::types(const Inst *i) {
    const Type t = i->type();
    const Op op = i->op();
    if (op >= Op::Add && op <= Op::Xor) {
        if (!count(i, 2)) return false;
        if (!t.isInt()) return fault(i, "integer arithmetic of " + typeName(t));
        return sameType(i, 0, t);
    }
    if (op >= Op::FAdd && op <= Op::FDiv) {
        if (!count(i, 2)) return false;
        if (!t.isFloat()) return fault(i, "floating arithmetic of " + typeName(t));
        return sameType(i, 0, t);
    }
    switch (op) {
    case Op::FNeg: case Op::FAbs: case Op::Sqrt:
        if (!count(i, 1)) return false;
        if (!t.isFloat()) return fault(i, "of " + typeName(t));
        return sameType(i, 0, t);
    case Op::Abs:
        if (!count(i, 1)) return false;
        if (!t.isInt()) return fault(i, "of " + typeName(t));
        return sameType(i, 0, t);
    case Op::MulHiS: case Op::MulHiU:
        if (!count(i, 2)) return false;
        if (t != i32()) return fault(i, "of " + typeName(t));
        return sameType(i, 0, t);
    case Op::SMin: case Op::SMax: case Op::UMin: case Op::UMax:
        if (!count(i, 2)) return false;
        if (!t.isInt()) return fault(i, "of " + typeName(t));
        return sameType(i, 0, t);
    case Op::ICmp:
        if (!count(i, 2)) return false;
        if (i->pred() < Pred::Eq || i->pred() > Pred::Uge) return fault(i, "a floating predicate");
        if (!i->op(0)->type().isIntOrPtr()) return fault(i, "compares " + typeName(i->op(0)->type()));
        if (t.kind != Ty::I1 || t.lanes != i->op(0)->type().lanes) return fault(i, "gives " + typeName(t));
        return sameType(i, 1, i->op(0)->type());
    case Op::FCmp:
        if (!count(i, 2)) return false;
        if (i->pred() < Pred::FEq) return fault(i, "an integer predicate");
        if (!i->op(0)->type().isFloat()) return fault(i, "compares " + typeName(i->op(0)->type()));
        if (t.kind != Ty::I1 || t.lanes != i->op(0)->type().lanes) return fault(i, "gives " + typeName(t));
        return sameType(i, 1, i->op(0)->type());
    case Op::Select:
        if (!count(i, 3)) return false;
        if (i->op(0)->type().kind != Ty::I1) return fault(i, "a condition of " + typeName(i->op(0)->type()));
        if (t.isVoid()) return fault(i, "of void");
        return sameType(i, 1, t);
    case Op::Trunc: case Op::ZExt: case Op::SExt: {
        if (!count(i, 1)) return false;
        const Type s = i->op(0)->type();
        if (!s.isInt() || !t.isInt() || s.lanes != t.lanes) return fault(i, typeName(s) + " to " + typeName(t));
        if (op == Op::Trunc ? s.bits(bits_) <= t.bits(bits_) : s.bits(bits_) >= t.bits(bits_))
            return fault(i, typeName(s) + " to " + typeName(t) + " is the wrong way");
        return true;
    }
    case Op::FPTrunc: case Op::FPExt: {
        if (!count(i, 1)) return false;
        const Type s = i->op(0)->type();
        if (!s.isFloat() || !t.isFloat() || (op == Op::FPTrunc ? s.bits(64) <= t.bits(64) : s.bits(64) >= t.bits(64)))
            return fault(i, typeName(s) + " to " + typeName(t));
        return true;
    }
    case Op::SIToFP: case Op::UIToFP:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isInt() || !t.isFloat()) return fault(i, typeName(i->op(0)->type()) + " to " + typeName(t));
        return true;
    case Op::FPToSI: case Op::FPToUI:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isFloat() || !t.isInt()) return fault(i, typeName(i->op(0)->type()) + " to " + typeName(t));
        return true;
    case Op::PtrToInt:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isPtr() || !t.isInt()) return fault(i, typeName(i->op(0)->type()) + " to " + typeName(t));
        return true;
    case Op::IntToPtr:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isInt() || !t.isPtr()) return fault(i, typeName(i->op(0)->type()) + " to " + typeName(t));
        return true;
    case Op::Load:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isPtr()) return fault(i, "an address of " + typeName(i->op(0)->type()));
        if (t.isVoid() || i->memType != t) return fault(i, "reads " + typeName(i->memType) + " as " + typeName(t));
        return true;
    case Op::Store:
        if (!count(i, 2)) return false;
        if (!i->op(0)->type().isPtr()) return fault(i, "an address of " + typeName(i->op(0)->type()));
        if (!t.isVoid() || i->memType != i->op(1)->type() || i->memType.isVoid()) return fault(i, "writes " + typeName(i->memType));
        return true;
    case Op::PtrAdd:
        if (!count(i, 2)) return false;
        if (!t.isPtr() || !i->op(0)->type().isPtr()) return fault(i, "not of pointers");
        if (i->op(1)->type() != intOfBits(bits_)) return fault(i, "an offset of " + typeName(i->op(1)->type()));
        return true;
    case Op::Call:
        if (i->sym.empty() && (i->numOps() == 0 || !i->op(0)->type().isPtr())) return fault(i, "no callee");
        for (unsigned k = 0; k < i->numOps(); k++)
            if (i->op(k)->type().isVoid()) return fault(i, "a void argument");
        return true;
    case Op::Phi:
        if (i->numOps() != i->parent()->numPreds())
            return fault(i, std::to_string(i->numOps()) + " operands for " + std::to_string(i->parent()->numPreds()) + " predecessors");
        if (t.isVoid()) return fault(i, "of void");
        return sameType(i, 0, t);
    case Op::Copy:
        if (!count(i, 1)) return false;
        return sameType(i, 0, t);
    case Op::MemCpy:
        if (!count(i, 3)) return false;
        if (!i->op(0)->type().isPtr() || !i->op(1)->type().isPtr() || !i->op(2)->type().isInt()) return fault(i, "operands");
        return true;
    case Op::MemSet:
        if (!count(i, 3)) return false;
        if (!i->op(0)->type().isPtr() || i->op(1)->type() != i8() || !i->op(2)->type().isInt()) return fault(i, "operands");
        return true;
    case Op::Splat:
        if (!count(i, 1)) return false;
        if (!t.isVector() || i->op(0)->type() != t.element()) return fault(i, "splat of " + typeName(i->op(0)->type()));
        return true;
    case Op::Extract:
        if (!count(i, 2)) return false;
        if (!i->op(0)->type().isVector() || i->op(0)->type().element() != t || !i->op(1)->isConstInt()) return fault(i, "operands");
        return true;
    case Op::Insert:
        if (!count(i, 3)) return false;
        if (!t.isVector() || i->op(0)->type() != t || i->op(1)->type() != t.element() || !i->op(2)->isConstInt())
            return fault(i, "operands");
        return true;
    case Op::Ret: {
        const Type r = f_.returnType();
        if (r.isVoid()) return count(i, 0);
        if (!count(i, 1)) return false;
        return sameType(i, 0, r);
    }
    case Op::Br:
        if (i->numTargets() != 1) return fault(i, "not one target");
        return count(i, 0);
    case Op::CondBr:
        if (i->numTargets() != 2) return fault(i, "not two targets");
        if (!count(i, 1)) return false;
        if (i->op(0)->type() != i1()) return fault(i, "a condition of " + typeName(i->op(0)->type()));
        return true;
    case Op::Switch:
        if (!count(i, 1)) return false;
        if (!i->op(0)->type().isInt() || i->op(0)->type().isVector()) return fault(i, "on " + typeName(i->op(0)->type()));
        if (i->numTargets() != i->caseValues.size() + 1) return fault(i, "targets and cases disagree");
        return true;
    case Op::Enter:
        if (i->parent() != f_.entry() || i->numTargets() < 1) return fault(i, "not the entry's");
        return count(i, 0);
    case Op::Landing:
        if (!i->parent()->phis().empty()) return fault(i, "after a phi");
        return count(i, 2);
    case Op::Unreachable:
        return count(i, 0);
    default:
        return fault(i, "an opcode the verifier does not know");
    }
}

bool Verifier::run(std::string *why) {
    if (f_.entry() == nullptr) { fault(nullptr, "no blocks"); *why = err_.str(); return false; }
    if (f_.entry()->numPreds() != 0) fault(nullptr, "the entry block has predecessors");
    // the edges each block's predecessors should name
    std::unordered_map<const Block *, std::vector<int> > into;
    std::unordered_map<const Block *, bool> inFunction;
    for (std::size_t k = 0; k < f_.numBlocks(); k++) inFunction[f_.block(k)] = true;
    std::unordered_map<const Value *, std::size_t> uses;
    for (std::size_t k = 0; k < f_.numBlocks() && ok_; k++) {
        const Block *b = f_.block(k);
        if (b->parent() != &f_) fault(nullptr, "b" + std::to_string(b->id()) + " belongs to another function");
        if (b->empty()) { fault(nullptr, "b" + std::to_string(b->id()) + " is empty"); break; }
        bool phis = true;
        for (const Inst *i = b->first(); i != nullptr && ok_; i = i->next()) {
            if (i->parent() != b) fault(i, "its parent is another block");
            if (i->erased()) fault(i, "erased, still in a block");
            if (i->isPhi() && !phis) fault(i, "a phi after other instructions");
            if (!i->isPhi()) phis = false;
            if (i->isTerminator() != (i == b->last())) fault(i, i->isTerminator() ? "a terminator before the end" : "the block's end is no terminator");
            for (unsigned o = 0; o < i->numOps() && ok_; o++) {
                const Value *v = i->op(o);
                if (v == nullptr) { fault(i, "a null operand"); break; }
                uses[v]++;
                if (v->isInst()) {
                    const Inst *d = static_cast<const Inst *>(v);
                    if (d->erased() || d->parent() == nullptr) fault(i, "uses an erased instruction %" + std::to_string(d->id()));
                    else if (!inFunction.count(d->parent())) fault(i, "uses an instruction of another function");
                    else if (d->type().isVoid()) fault(i, "uses a value of void");
                }
            }
            for (const Block *t : i->targets()) {
                if (!inFunction.count(t)) fault(i, "a target outside the function");
                else into[t].push_back(b->id());
            }
            if (ok_) types(i);
        }
    }
    // the predecessor lists against the edges
    for (std::size_t k = 0; k < f_.numBlocks() && ok_; k++) {
        const Block *b = f_.block(k);
        std::vector<int> want = into[b], have;
        for (const Block *p : b->preds()) have.push_back(p->id());
        std::sort(want.begin(), want.end());
        std::sort(have.begin(), have.end());
        if (want != have) fault(nullptr, "b" + std::to_string(b->id()) + "'s predecessors disagree with the edges into it");
    }
    // every use recorded, and every recorded use real
    for (std::unordered_map<const Value *, std::size_t>::const_iterator it = uses.begin(); it != uses.end() && ok_; ++it) {
        if (it->first->useCount() != it->second) {
            fault(nullptr, "a value used " + std::to_string(it->second) + " times records " + std::to_string(it->first->useCount()));
            break;
        }
        for (const Use &u : it->first->uses())
            if (u.index >= u.user->numOps() || u.user->op(u.index) != it->first) { fault(u.user, "a use recorded wrongly"); break; }
    }
    // each use dominated by its definition
    if (ok_) {
        DomTree dom(f_);
        std::unordered_map<const Inst *, std::size_t> pos;     // place in its block, for uses in the same block
        for (Block *b : dom.rpo()) {
            std::size_t n = 0;
            for (const Inst *i = b->first(); i != nullptr; i = i->next()) pos[i] = n++;
        }
        for (Block *b : dom.rpo()) {
            for (const Inst *i = b->first(); i != nullptr && ok_; i = i->next()) {
                for (unsigned o = 0; o < i->numOps() && ok_; o++) {
                    if (!i->op(o)->isInst()) continue;
                    const Inst *d = static_cast<const Inst *>(i->op(o));
                    if (i->isPhi()) {
                        const Block *p = b->preds()[o];
                        if (!dom.reachable(p)) continue;
                        if (!dom.dominates(d->parent(), p)) fault(i, "operand " + std::to_string(o) + " (%" + std::to_string(d->id()) + ") does not dominate the edge from b" + std::to_string(p->id()));
                    } else if (!dom.reachable(d->parent()) ||
                               (d->parent() == b ? pos[d] >= pos[i] : !dom.dominates(d->parent(), b))) {
                        fault(i, "uses %" + std::to_string(d->id()) + ", which does not dominate it");
                    }
                }
            }
        }
    }
    if (!ok_) *why = err_.str();
    return ok_;
}

} // namespace

bool verify(const Function &f, std::string *why) {
    std::string local;
    Verifier v(f);
    return v.run(why != nullptr ? why : &local);
}

} // namespace ir
