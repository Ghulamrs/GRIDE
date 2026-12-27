// Lines.cpp - 2026-12-27 - G. R. Akhtar
// The runtime is told the line a program has reached so that it can name it when it stops the program.
// Where nothing can stop the program, or ask, before the next line is told, the telling is left out.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"
#include "Known.h"

namespace shalimar {

namespace {

bool asks(const IrInst& inst) {
    return inst.op == IrInst::Call && !isQuiet(inst.name);
}

}

void dropLines(IrFunction& function) {
    const Graph graph(function);
    const int count = static_cast<int>(function.blocks.size());

    // Whether something may ask for the line before it is told again: as each block begins.
    std::vector<bool> asked(count, false);
    for (bool changed = true; changed;) {
        changed = false;
        for (std::vector<int>::size_type i = graph.order.size(); i-- > 0;) {
            const int b = graph.order[i];
            bool wanted = false;
            for (int to : graph.after[b]) wanted = wanted || asked[to];
            for (std::vector<IrInst>::size_type k = function.blocks[b].size(); k-- > 0;) {
                const IrInst& inst = function.blocks[b][k];
                if (inst.op == IrInst::Line) wanted = false;
                else if (asks(inst)) wanted = true;
            }
            if (wanted && !asked[b]) { asked[b] = true; changed = true; }
        }
    }

    for (int b = 0; b < count; ++b) {
        bool wanted = false;
        for (int to : graph.after[b]) wanted = wanted || asked[to];
        IrBlock kept;
        IrBlock& block = function.blocks[b];
        for (std::vector<IrInst>::size_type k = block.size(); k-- > 0;) {
            const IrInst& inst = block[k];
            if (inst.op == IrInst::Line && !wanted) continue;
            if (inst.op == IrInst::Line) wanted = false;
            else if (asks(inst)) wanted = true;
            kept.push_back(inst);
        }
        block.assign(kept.rbegin(), kept.rend());
    }
}

}
