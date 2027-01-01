#pragma once

// **The lowering contract** (Setup 1.10.49): what a generator that emits code from the IR (X86_64Lower,
// Tms6747Lower) receives from the optimizer group, and what it may rely on.
//
// The route. With the IR on at -O1/-O2, the Driver builds and optimizes the unit (Pipeline.h, optimizeUnit), then
// lowerUnit takes each function out of SSA and allocates its registers with the generator's own description
// (Backend::irTarget; the ABI's default, Target.h's defaultTargetInfo, when it gives none), and hands the result to
// the generator before its run: CodeGen::setIr (backend/Backend.h). The generator emits each function the unit holds
// (LoweredUnit::find) from its IR and allocation, and every other function - one the IR declined
// (Module::declined), or one it chooses not to take - with its walker, as before. Data, the frame's layout,
// prologue and epilogue, unwind and debug output stay the generator's.
//
// What a lowered function is:
//   - Ir.h's IR in conventional SSA (OutOfSsa.cpp): blocks in the order to emit them, the entry first. A phi emits
//     nothing. A copy (Op::Copy) is a move from its operand's place to its own, nothing when the two are one. A phi,
//     its operands (each a copy at the end of a predecessor) and nothing else share one place, so no parallel moves
//     are left on any edge. Critical edges into a block with phis are split.
//   - Every value with a type - an instruction's result or an argument - has a place by its id (Value::id(), the
//     function renumbered): Allocation::reg[id] >= 0 is a register, an index into the generator's
//     TargetInfo::registers(); -1 is spill slot Allocation::spill[id] (8 bytes each, laid out in the frame by the
//     generator; a pair's 8 bytes too). -2: the id is no value (a void instruction).
//   - Constants (ConstInt, ConstFP), addresses (Global, Slot) and Undef have no place: the generator puts them
//     where an instruction needs them (an immediate, a constant pool, a scratch it keeps out of registers() or marks
//     not allocatable). A Slot is a frame object of Slot::size() bytes and Slot::align() (Slot::astOffset is the
//     AST's frame offset of the local it holds, 0 for one the passes made - an inlined callee's slots included).
//   - Arguments arrive where the ABI puts them; the allocation says where each lives in the body (a move at the
//     entry, none when TargetInfo::preferredRegister gave the ABI's register and the allocator could follow it).
//   - A call (Op::Call): Inst::sym the callee when direct, else operand 0 the address; the arguments from
//     Inst::firstArg(); Inst::astCall the AST's call, for the ABI (named and variadic arguments, C types). The
//     generator moves the arguments to the ABI's places and the result from the return register to the call's place.
//     A value live across any instruction is never in a register TargetInfo::clobbers lists for it (a call: the
//     caller-saved ones), so nothing needs saving around a call.
//   - Allocation::calleeSaved: the callee-saved registers the body uses, for the prologue to save.
//   - Memory: Load and Store address [operand 0 + Inst::imm] (store: operand 1 the value), Inst::memType the type.
//     PtrAdd is pointer + byte offset (an i64 or i32 by the target's pointer). Switch: a dense switch is left for a
//     jump table (Switch.cpp lowered the rest to compares). Every other operation is in Ir.h's Op list.
//   - A function over the pipeline's size caps had only the linear passes; it is lowered all the same.

#include "../Ir.h"
#include "../Target.h"
#include "RegAlloc.h"

#include <map>
#include <memory>
#include <ostream>
#include <string>

namespace ir {

// Out of SSA (OutOfSsa.cpp): the scheme is the first step of Boissinot et al. (2009). Whether anything changed.
bool toConventionalSsa(Function &f);

struct LoweredFunction {
    Function *function = nullptr;   // in conventional SSA, renumbered
    Allocation allocation;
};

struct LoweredUnit {
    std::unique_ptr<Module> module;
    std::unique_ptr<TargetInfo> target;                 // the description the passes and the allocator used
    std::map<std::string, LoweredFunction> functions;   // by the C name
    const LoweredFunction *find(const std::string &name) const {
        std::map<std::string, LoweredFunction>::const_iterator it = functions.find(name);
        return it == functions.end() ? nullptr : &it->second;
    }
};

// Each function of m out of SSA and allocated with target; check: verified after out of SSA and the allocation
// checked (checkAllocation), a fault said on diag and null returned; dump: each function printed on diag with
// each value's place (--dump-ir=ra). At level 2 a function with spills has their live ranges split (splitSpilled)
// and is allocated again.
std::unique_ptr<LoweredUnit> lowerUnit(std::unique_ptr<Module> m, std::unique_ptr<TargetInfo> target, bool check,
                                       std::ostream &diag, bool dump = false, int level = 1);

} // namespace ir
