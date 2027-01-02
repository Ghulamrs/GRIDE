// Optimizer.h - 2026-12-27 - G. R. Akhtar
// Stage 4: from the intermediate representation to the same, made to run faster. At level 1 what the
// runtime was called for is done in place, in registers; level 2 also spends room to save time.
// ISO C++14.
#pragma once

#include "Ir.h"
#include "Target.h"

#include <map>
#include <string>

namespace shalimar {

// The module's Stack instructions must be constants already: Lower's withStack.
void optimize(IrModule& module, const Target& target, int level);

// How a function takes part in the runtime's count of the calls in progress, which stops a recursion too deep.
// One that no recursion can be under or over is not counted; one that only leads to a recursion counts itself; one
// that a recursion can reach also asks whether there are too many; a recursive one keeps its own count besides.
enum class Counting { None, Counts, Asks, Recurs };
std::map<std::string, Counting> countingOf(const IrModule& module);

// The passes, each over one function.
void expand(IrFunction& function, const Target& target, Counting counting, int level);   // the runtime's work, in place
void promote(IrFunction& function);                                           // variables into temporaries
bool simplify(IrFunction& function, bool matrices);                           // whether anything changed
void dropLines(IrFunction& function);                                         // the lines nobody can ask for
void quicken(IrFunction& function);                                           // loops: what need not be done each time
void skipTests(IrFunction& function);                                         // tests whose answer is settled on the way

// The small functions of the module, written into the functions that call them.
void inlineCalls(IrModule& module);

}
