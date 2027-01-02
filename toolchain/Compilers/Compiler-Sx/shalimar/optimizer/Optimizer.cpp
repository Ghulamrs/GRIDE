// Optimizer.cpp - 2026-12-27 - G. R. Akhtar
// Stage 4: the passes in their order, over each function of a module.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"

namespace shalimar {

namespace {

// More rounds than a function has needed; each must find something to go on.
const int kRounds = 12;

void settle(IrFunction& function, bool matrices) {
    for (int round = 0; round < kRounds && simplify(function, matrices); ++round) {}
}

// Whether a function works on a matrix, a quat or a rotrix: it then calls the runtime for one, before any such call
// is written out. What was added to the passes for those types is done for such a function alone, and for one that
// such a function is written into: any other is optimized as it was before they came.
bool holdsMatrix(const IrFunction& function) {
    for (const IrBlock& block : function.blocks)
        for (const IrInst& inst : block)
            if (inst.op == IrInst::Call)
                for (const char* family : {"shm_matrix_", "shm_vector_", "shm_quat_", "shm_rotrix_", "shm_qrotrix_", "shm_print_matrix"})
                    if (inst.name.compare(0, std::string(family).size(), family) == 0) return true;
    return false;
}

}

void optimize(IrModule& module, const Target& target, int level) {
    if (level < 1) return;
    const std::map<std::string, Counting> counting = countingOf(module);
    for (IrFunction& function : module.functions) {
        const bool holds = function.holdsMatrix = holdsMatrix(function);
        promote(function);
        tidy(function);
        settle(function, holds);   // constants reach the calls that expand by them
        expand(function, target, counting.at(function.name), level);
        if (holds) settle(function, holds);   // a slot whose address was taken only for what is now done in place
        promote(function);
        tidy(function);
        settle(function, holds);
    }
    if (level > 1) inlineCalls(module);
    for (IrFunction& function : module.functions) {
        const bool holds = function.holdsMatrix;
        if (level > 1) {
            if (holds) {
                settle(function, holds);   // a slot whose address was given to a function now written here
                promote(function);
                tidy(function);
                settle(function, holds);
            }
            quicken(function);
            tidy(function);
            settle(function, holds);
        }
        dropLines(function);
        settle(function, holds);
        if (level > 1) {
            skipTests(function);   // with the lines that remain: one in a test's block is wanted there
            tidy(function);
            settle(function, holds);
        }
    }
}

}
