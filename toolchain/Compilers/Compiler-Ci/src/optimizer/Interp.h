#pragma once

// **The IR run as a program** (--ir-exec, a test of the optimizer group alone): the unit's main and every function
// it reaches executed from their IR, on this machine, with the C library's common functions (printf and its kin, the
// string and memory functions, malloc, the math functions) done by the host's. Until a generator lowers the IR it is
// how the build and every pass are proved on real programs: a program's output through the IR, before and after the
// passes, against the output cl gave (the tests' .expected files).
//
// Only for a target whose pointers are the host's 64 bits (x86-64); a function the IR declined, a symbol the unit
// does not define and a library function not known here stop the run with a message.

#include "Ir.h"

#include <string>

struct Program;
class Target;

namespace ir {

// Runs main; its output is written to stdout as the program would. Returns main's value (or exit's), or -1 with
// *why set when the run could not go on.
int interpret(Module &m, const ::Program &program, const ::Target &target, std::string *why);

} // namespace ir
