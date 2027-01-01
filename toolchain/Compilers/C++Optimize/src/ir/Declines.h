#pragma once

// **The functions the IR declines** (the design's section 2, condition 1): each goes through the walker unchanged, as
// GCC's pass gates leave a function alone. Volatile storage, asm, setjmp and its kin, variadic functions, alloca,
// interrupt functions, long double kept in the x87 unit; and at first -g and structs passed or returned by value,
// and bit-fields. The reason is what --dump-ir and --opt-time say.

class Function;
class Target;

namespace ir {

// Null when the IR takes the function, else why not (a short phrase).
const char *declineReason(const ::Function &fn, const ::Target &target, bool debug);

} // namespace ir
