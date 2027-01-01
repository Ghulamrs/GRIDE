// **Values carried from one turn of a loop to the next** (-O2, after the induction variables are in place): a load
// that reads what the turn before it stored or read - row[j - 1] after row[j] = c - takes that value from a register
// instead of from memory. Every address is put as invariant parts, a constant and a stride per turn; where a load on
// every turn lies one stride behind a store or a load on every turn, and nothing between them may write there, the
// load becomes a phi of the header that starts from one load before the loop. The scheme is GCC's predictive
// commoning and LLVM's loop load elimination, for a distance of one turn; the code is the project's own.

#include "Scev.h"

#include "../Pipeline.h"
#include "../analysis/Dom.h"

#include <cstdlib>
#include <map>

namespace ir {

namespace {

// invariant values times their coefficients, plus offset, plus stride on each turn
struct Linear {
    std::map<const Value *, std::int64_t> parts;
    std::int64_t offset = 0;
    std::int64_t stride = 0;
    bool sameLine(const Linear &o) const { return stride == o.stride && parts == o.parts; }
};

struct Access {
    Inst *inst;
    Linear at;
    int bytes;
    bool known;
    Value *value;      // what it stores or reads
};

class Carrier {
public:
    Carrier(Function &f, const Loop &l, const DomTree &dom, const MemInfo &mi)
        : f_(f), l_(l), dom_(dom), mi_(mi), ptrBits_(f.module()->ptrBits()), ivs_(inductionVars(l)) {}
    bool run();

private:
    Function &f_;
    const Loop &l_;
    const DomTree &dom_;
    const MemInfo &mi_;
    int ptrBits_;
    std::vector<InductionVar> ivs_;
    std::vector<std::pair<Block *, unsigned> > exits_;

    const InductionVar *ivOf(const Value *v) const {
        for (const InductionVar &iv : ivs_)
            if (iv.phi == v && iv.constStep) return &iv;
        return nullptr;
    }
    bool everyTurn(const Block *b) const {
        if (!dom_.dominates(b, l_.latch())) return false;
        for (const std::pair<Block *, unsigned> &e : exits_)
            if (!dom_.dominates(b, e.first)) return false;
        return true;
    }
    bool gather(Value *v, std::int64_t by, Linear &out, int depth) const;
    Value *before(Value *v, Block *ph);
    bool quiet(const std::vector<Access> &writes, const Access &from, const Access &load) const;
};

bool Carrier::gather(Value *v, std::int64_t by, Linear &out, int depth) const {
    if (v->isConstInt()) { out.offset += by * static_cast<ConstInt *>(v)->value(); return true; }
    const Inst *made = v->isInst() ? static_cast<const Inst *>(v) : nullptr;
    if (made != nullptr && made->op() == Op::PtrAdd && l_.invariant(v) && depth < 12)
        return gather(made->op(0), by, out, depth + 1) && gather(made->op(1), by, out, depth + 1);
    if (l_.invariant(v)) {
        std::int64_t &c = out.parts[v];
        c += by;
        if (c == 0) out.parts.erase(v);
        return true;
    }
    if (depth > 12 || v->type().bits(ptrBits_) != ptrBits_) return false;
    if (const InductionVar *iv = ivOf(v)) {
        out.stride += by * iv->stepValue;
        return gather(iv->init, by, out, depth + 1);
    }
    const Inst *i = static_cast<const Inst *>(v);
    const ConstInt *c = i->numOps() == 2 && i->op(1)->isConstInt() ? static_cast<const ConstInt *>(i->op(1)) : nullptr;
    switch (i->op()) {
    case Op::Add: case Op::PtrAdd: return gather(i->op(0), by, out, depth + 1) && gather(i->op(1), by, out, depth + 1);
    case Op::Sub: return gather(i->op(0), by, out, depth + 1) && gather(i->op(1), -by, out, depth + 1);
    case Op::Mul: return c != nullptr && std::llabs(c->value()) < 65536 && gather(i->op(0), by * c->value(), out, depth + 1);
    case Op::Shl: return c != nullptr && c->value() >= 0 && c->value() < 16 && gather(i->op(0), by << c->value(), out, depth + 1);
    default: return false;
    }
}

// v as it is on the first turn, computed at the end of ph (v was taken apart by gather).
Value *Carrier::before(Value *v, Block *ph) {
    if (l_.invariant(v)) return v;
    if (const InductionVar *iv = ivOf(v)) return iv->init;
    const Inst *i = static_cast<const Inst *>(v);
    ValueMap none;
    Inst *c = cloneInst(f_, i, none);
    for (unsigned k = 0; k < i->numOps(); k++) c->setOp(k, before(i->op(k), ph));
    ph->insertBefore(c, ph->terminator());
    return c;
}

// Nothing the loop writes between `from` on one turn and `load` on the next may touch the bytes between them.
bool Carrier::quiet(const std::vector<Access> &writes, const Access &from, const Access &load) const {
    for (const Access &w : writes) {
        if (w.inst == from.inst || !mi_.mayClobber(w.inst, load.inst)) continue;
        if (!w.known || !w.at.sameLine(load.at)) return false;
        for (const Access *a : { &from, &load })
            if (w.at.offset < a->at.offset + a->bytes && a->at.offset < w.at.offset + w.bytes) return false;
    }
    return true;
}

bool Carrier::run() {
    Block *ph = l_.preheader(), *latch = l_.latch(), *header = l_.header();
    if (ph == nullptr || latch == nullptr || header->numPreds() != 2 || ivs_.empty()) return false;
    exits_ = l_.exitEdges();
    std::vector<Access> loads, sources, writes;
    for (Block *b : l_.blocks()) {
        const bool every = everyTurn(b);
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            const bool access = i->op() == Op::Load || i->op() == Op::Store;
            if (!access && !i->writesMemory()) continue;
            Access a{ i, Linear(), 0, false, i->op() == Op::Store ? i->op(1) : i };
            if (access && !i->memType.isVector()) {
                a.at.offset = i->imm;
                a.bytes = accessBytes(i, ptrBits_);
                a.known = gather(i->op(0), 1, a.at, 0);
            }
            if (i->writesMemory()) writes.push_back(a);
            if (!every || !a.known || std::llabs(a.at.stride) < a.bytes) continue;
            sources.push_back(a);
            if (i->op() == Op::Load) loads.push_back(a);
        }
    }
    bool changed = false;
    int fromLoads = 0;
    for (const Access &to : loads) {
        const Access *best = nullptr;
        for (const Access &s : sources) {
            if (s.inst == to.inst || !s.at.sameLine(to.at) || s.at.offset - to.at.offset != to.at.stride) continue;
            if (s.value->type() != to.inst->type() || s.inst->memType != to.inst->memType || !quiet(writes, s, to)) continue;
            if (best == nullptr || s.inst->op() == Op::Store) best = &s;
        }
        if (best == nullptr) continue;
        if (best->inst->op() == Op::Load && ++fromLoads > 2) continue;
        ValueMap none;
        Inst *first = cloneInst(f_, to.inst, none);
        first->setOp(0, before(to.inst->op(0), ph));
        ph->insertBefore(first, ph->terminator());
        Inst *phi = f_.newInst(Op::Phi, to.inst->type());
        header->insertBefore(phi, header->first());
        Value *carried = best->value;
        for (Block *p : header->preds()) phi->addOp(p == ph ? static_cast<Value *>(first) : carried);
        to.inst->replaceAllUsesWith(phi);
        f_.erase(to.inst);
        for (Access &s : sources)
            if (s.value == to.inst) s.value = phi;
        changed = true;
    }
    return changed;
}

bool carry(Function &f, PassContext &cx) {
    (void)cx;
    bool changed = formLoops(f);
    DomTree dom(f);
    LoopInfo li(f, dom);
    if (li.empty()) return changed;
    for (Loop *l : li.postOrder()) {
        if (!l->innermost()) continue;
        MemInfo mi(f);
        if (Carrier(f, *l, dom, mi).run()) changed = true;
    }
    return changed;
}

RegisterPass regCarry("carry", Stage::Loop, 2, carry, 70);

} // namespace

} // namespace ir
