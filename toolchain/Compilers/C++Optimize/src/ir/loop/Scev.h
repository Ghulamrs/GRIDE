#pragma once

// **Induction variables and trip counts** (the design's analysis\Scev, in the small, here for the loop passes): a
// header phi that steps by a loop-invariant amount on each turn is an induction variable {init, +, step}; a loop
// whose one exit is its latch's compare of an induction variable with a loop-invariant bound has a trip count - a
// constant when everything is (found by running the test, exactly as the IR computes it, wrap-around included), or
// a value computed before the loop for a step of either sign (the C6747's pipeliner and SPLOOP need it, and the
// runtime unroller). The scheme of LLVM's ScalarEvolution and GCC's scev and niter analysis, much reduced; the code
// is the project's own.
//
// "Trip count" here is the number of times the body runs: at least 1, the loop being tested at the bottom (rotated).

#include "Loops.h"

#include <cstdint>

namespace ir {

struct InductionVar {
    Inst *phi = nullptr;          // in the header
    Value *init = nullptr;        // the preheader's operand
    Inst *next = nullptr;         // the latch's operand: phi + step (add, sub of a constant, ptradd)
    Value *step = nullptr;        // loop-invariant (for a ptradd: bytes)
    bool constStep = false;
    std::int64_t stepValue = 0;   // when constStep
};

// The loop's induction variables (it needs a preheader and one latch).
std::vector<InductionVar> inductionVars(const Loop &l);

// The loop's one exit - its latch's condbr on a compare of an induction variable (before or after its step) with a
// loop-invariant bound. The loop goes on while pred(tested, bound).
struct ExitTest {
    InductionVar iv;
    bool testsNext = false;       // the compare reads iv.next, not iv.phi
    Pred pred = Pred::None;
    Value *bound = nullptr;
    Inst *compare = nullptr;
    Block *exit = nullptr;
};
bool findExitTest(const Loop &l, ExitTest *out);

// The trip count when it is a constant of at most limit turns: the loop's test run on constants (every header phi
// the test depends on must start from a constant and step by values computed from constants). -1 when it is not.
std::int64_t constantTripCount(Function &f, const Loop &l, int limit);

// Whether v is known to be greater than 0 on every turn of l: a positive constant, or an induction variable of a
// loop around l that starts positive, steps up by a constant and is bounded by a signed test.
bool knownPositive(const LoopInfo &li, const Loop &l, Value *v);

// The trip count as an i64 value computed at the end of block at (before its terminator, which must be dominated
// by the loop's preheader values: the preheader itself, or a block before it): for an exit test whose step is a
// constant +-1, any constant step on a signed compare, or a loop-invariant step known positive on a signed compare
// (sieve's j += i). Null when the loop has no such test. A signed compare's operands are taken as signed (C's
// signed overflow being undefined, the counter does not wrap), an unsigned compare's as unsigned with a step of
// +-1 only, an inequality's exactly modulo the width.
Value *tripCountValue(Function &f, const LoopInfo &li, const Loop &l, const ExitTest &t, Block *at);

// What the C6747's pipeliner and SPLOOP need of each innermost counted loop: the header, the constant trip count
// (-1 when not constant) and, materialised at the end of the preheader when asked, the count as an i64 value.
// The generator's lowering asks this of the final IR (thread T3).
struct TripFacts {
    Block *header = nullptr;
    Block *preheader = nullptr;
    std::int64_t constant = -1;
    Value *count = nullptr;       // i64, when materialised
    bool singleBlock = false;     // the loop is one block (header == latch)
};
std::vector<TripFacts> tripFacts(Function &f, bool materialize);

} // namespace ir
