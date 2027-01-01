#pragma once

// The scalar passes of the optimizer group (the design's sections 3.2 and 3.3), each a FunctionPassFn or a
// ModulePassFn of Pipeline.h: whether it changed the function. Pipeline.cpp lists them in order.

#include "../Pipeline.h"
#include "../Target.h"

#include <vector>

namespace ir {

// ---- what more than one pass uses --------------------------------------------------------------------------------
inline ConstInt *asInt(Value *v) { return v != nullptr && v->isConstInt() ? static_cast<ConstInt *>(v) : nullptr; }
inline ConstFP *asFP(Value *v) { return v != nullptr && v->isConstFP() ? static_cast<ConstFP *>(v) : nullptr; }
inline Inst *asInst(Value *v) { return v != nullptr && v->isInst() ? static_cast<Inst *>(v) : nullptr; }
inline Inst *asInst(Value *v, Op op) { Inst *i = asInst(v); return i != nullptr && i->op() == op ? i : nullptr; }
// k when v is 2^k (as the width's unsigned value), else -1
int log2Exact(std::uint64_t v);

// The constant an operation gives on constant operands (op, its type, a compare's predicate, the operands as they
// are or as a lattice knows them); null when it is not constant or folding it would hide a trap (a division by 0).
Value *foldConstant(Function &f, Op op, Type t, Pred pred, Value *const *ops, std::size_t n);
inline Value *foldConstant(Function &f, Op op, Type t, Pred pred, const std::vector<Value *> &ops) {
    return foldConstant(f, op, t, pred, ops.data(), ops.size());
}
template <unsigned N>
inline Value *foldConstant(Function &f, Op op, Type t, Pred pred, const SmallVec<Value *, N> &ops) {
    return foldConstant(f, op, t, pred, ops.data(), ops.size());
}

// An instruction no one uses and that has no effect: erased, and so are the operands it was the last user of.
// Returns how many were erased.
int eraseDead(Function &f, Inst *i);

// ---- the passes (section 3.2: -O1; 3.3: what -O2 adds) -----------------------------------------------------------
bool splitObjects(Function &f, PassContext &cx);    // local objects apart, each part a value (Objects.cpp)
bool simplify(Function &f, PassContext &cx);        // 2: folding and canonical forms (Simplify.cpp)
bool sccp(Function &f, PassContext &cx);            // 2: sparse conditional constants (Sccp.cpp)
bool simplifyCfg(Function &f, PassContext &cx);     // 3, 10: the CFG cleaned, phis to selects (Cfg.cpp)
bool inlineCalls(Module &m, PassContext &cx);       // 4 (-O2: the larger threshold) (Inline.cpp)
bool earlyCse(Function &f, PassContext &cx);        // 5: dominator-scoped value numbering, available loads (Cse.cpp)
bool gvn(Function &f, PassContext &cx);             // -O2: loads forwarded across blocks, conditions known (Cse.cpp)
bool lowerSwitches(Function &f, PassContext &cx);   // 10: compare trees, bit tests, dense clusters (Switch.cpp)
bool dce(Function &f, PassContext &cx);             // 10: aggressive dead code (Dce.cpp)
bool tailRecursion(Function &f, PassContext &cx);   // -O2: self tail calls to loops, with an accumulator (TailRec.cpp)
bool inlineItself(Function &f, PassContext &cx);    // -O2: a small function's calls of itself, a few levels (Inline.cpp)
bool jumpThreading(Function &f, PassContext &cx);   // -O2: branches on known values threaded (Cfg.cpp)

} // namespace ir
