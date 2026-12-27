// Optimizer.cpp - 2026-12-27 - G. R. Akhtar
// Stage 4: the passes in their order, over each function of a module.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"

namespace shalimar {

namespace {

// More rounds than a function has needed; each must find something to go on.
const int kRounds = 12;

void settle(IrFunction& function) {
    for (int round = 0; round < kRounds && simplify(function); ++round) {}
}

}

void optimize(IrModule& module, const Target& target, int level) {
    if (level < 1) return;
    const std::map<std::string, Counting> counting = countingOf(module);
    for (IrFunction& function : module.functions) {
        promote(function);
        tidy(function);
        settle(function);   // constants reach the calls that expand by them
        expand(function, target, counting.at(function.name));
        promote(function);
        tidy(function);
        settle(function);
    }
    if (level > 1) inlineCalls(module);
    for (IrFunction& function : module.functions) {
        if (level > 1) {
            quicken(function);
            tidy(function);
            settle(function);
        }
        dropLines(function);
        settle(function);
        if (level > 1) {
            skipTests(function);   // with the lines that remain: one in a test's block is wanted there
            tidy(function);
            settle(function);
        }
    }
}

}
