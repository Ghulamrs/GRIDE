// Flow.h - 2026-12-27 - G. R. Akhtar
// What the passes of the optimizer ask of a function: where its blocks lead, which block is always passed
// on the way to another, what is alive where, and how often each temporary is assigned and read.
// ISO C++14.
#pragma once

#include "Ir.h"

#include <vector>

namespace shalimar {

// The blocks an instruction may go to: a jump's, a branch's two, and that of an int too large.
std::vector<int> exitsOf(const IrBlock& block);

struct Graph {
    std::vector<std::vector<int>> after, before;
    std::vector<int> above;   // the nearest block that every way to a block passes; -1 for the entry and the unreachable
    std::vector<int> order;   // the reachable blocks, each after those above it

    explicit Graph(const IrFunction& function);
    bool isAbove(int upper, int lower) const;
};

// For each block, the temporaries whose values are wanted as it begins and as it ends.
struct Liveness {
    std::vector<std::vector<bool>> in, out;
    Liveness(const IrFunction& function, const Graph& graph);
};

// How often each temporary is assigned and read. One that holds a parameter is assigned as the function is entered.
struct Counts {
    std::vector<int> assigned, read;
    explicit Counts(const IrFunction& function);
};

// A loop: its first block, to which a block of its own jumps back, and all its blocks.
struct Loop {
    int head;
    std::vector<int> blocks;
    std::vector<bool> holds;
};
std::vector<Loop> loopsOf(const IrFunction& function, const Graph& graph);   // the inner before the outer

// Whether an instruction only makes a value of its arguments: it reads no memory, changes nothing, and never stops.
bool isPure(const IrInst& inst);

// Without the blocks that nothing reaches and those that only jump on; what follows a block alone is joined to
// it; the blocks that end the program stand last.
void tidy(IrFunction& function);

int newTemp(IrFunction& function, IrKind kind);
int newBlock(IrFunction& function);

}
