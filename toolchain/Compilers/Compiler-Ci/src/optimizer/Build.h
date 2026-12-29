#pragma once

// **The AST to the IR** (Build.cpp): each function of the unit in SSA, built in one walk by Braun, Buchwald, Hack,
// Leissa, Mallon and Zwinkau's construction ("Simple and Efficient Construction of Static Single Assignment Form",
// 2013) - no dominance frontiers; a block is sealed once every predecessor it will have is known, and a variable read
// in an unsealed block gets a phi whose operands come at the sealing. A scalar local whose address is never formed
// becomes values (the scheme of mem2reg and of GCC's into-SSA); every other local is a frame slot reached by load and
// store. A function the IR declines (Declines.h) is left out, with its reason, for the walker to write as before.

#include "Ir.h"

#include <memory>

struct Program;
class Target;

namespace ir {

struct BuildOptions {
    bool debug = false;        // -g: every function stays on the walker at first (the design's section 2)
};

DataLayout layoutFor(const ::Target &target);

std::unique_ptr<Module> buildModule(const ::Program &program, const ::Target &target, const BuildOptions &options);

} // namespace ir
