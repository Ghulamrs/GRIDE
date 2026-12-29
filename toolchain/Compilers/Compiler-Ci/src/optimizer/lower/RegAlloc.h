#pragma once

// **Out of SSA and register allocation** (the design's pass 11, the target-independent part): what a generator that
// lowers the IR (X86_64Lower, Tms6747Lower) calls after the passes. The generator's TargetInfo says which registers
// there are, which class holds a type, which a call or a division clobbers; the allocation says, for each value,
// the register (an index into TargetInfo::registers()) or the spill slot that holds it.

#include "../Ir.h"
#include "../Target.h"

#include <string>
#include <vector>

namespace ir {

struct Allocation {
    std::vector<int> reg;          // by value id: the register; -1 spilled; -2 not a value (void)
    std::vector<int> spill;        // by value id: the spill slot (each of 8 bytes, a pair's 8 too), -1 none
    int spillSlots = 0;
    std::vector<int> calleeSaved;  // the callee-saved registers handed out, for the prologue
};

// Linear scan over f in conventional SSA (Poletto and Sarkar 1999, with Wimmer and Franz's live ranges with holes,
// without splitting): each value's live ranges in the block order; a phi with its operands one interval and one
// register; a value whose last use is where another is defined may share its register; a copy's two sides get one
// register where they can (no move left); a value live across an instruction that clobbers registers is given none
// of them (a call: a callee-saved one, or a spill); when a class runs out, the lightest - uses weighted by loop
// depth - of the intervals in the way and the new one is spilled. f is renumbered.
Allocation allocateRegisters(Function &f, const TargetInfo &t);

// **Live-range splitting** (-O2; Wimmer and Franz's splitting, reduced to its commonest case): a value the allocation
// a spilled is read from memory at every use. Within each stretch of a block between calls, a spilled value used
// there twice or more is copied once before its first use there and the later uses read the copy - one load, and
// a register for the stretch, where the whole life found none. Then f is allocated again; a copy that is spilled
// in turn shares its source's slot (a copy from memory to the same memory is no move). The result replaces a; the
// number of copies made is returned (0: a is left as it was).
int splitSpilled(Function &f, const TargetInfo &t, Allocation &a);

// The allocation checked against f with its own liveness: at every point, no two live values in one register (a
// pair's two), none of a class that cannot hold it, none live across an instruction that clobbers its register, a
// phi's operands and result in one place. For tests (--ir-verify).
bool checkAllocation(const Function &f, const TargetInfo &t, const Allocation &a, std::string *why);

} // namespace ir
