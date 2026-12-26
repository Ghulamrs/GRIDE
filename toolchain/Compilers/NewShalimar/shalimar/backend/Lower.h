// Lower.h - 2026-12-23 - G. R. Akhtar
// A function's frame: every slot has eight bytes of its own below the frame pointer, at rising addresses,
// and above the slots the temporaries share as few places as they can.
// ISO C++14.
#pragma once

#include "Ir.h"

namespace shalimar {

struct Frame {
    int size = 0;   // bytes, a multiple of 16
    int slotCount;
    std::vector<int> places;   // for each temporary, its place among theirs

    explicit Frame(const IrFunction& function);

    // Offsets from the frame pointer; consecutive slots are consecutive in memory.
    int slot(int index) const { return 8 * index - size; }
    int temp(int index) const { return 8 * (slotCount + places[index]) - size; }
};

// The module with a constant for each Stack instruction, now that the frames are known; 'stack' is what the
// target gives. With these numbers the runtime stops a program before its stack ends.
IrModule withStack(IrModule module, std::int64_t stack);

}
