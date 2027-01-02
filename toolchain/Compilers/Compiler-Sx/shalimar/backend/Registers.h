// Registers.h - 2026-12-27 - G. R. Akhtar
// Registers for the temporaries of an optimized function. Two temporaries alive together get two registers;
// the ones most used get theirs first, and what is left without one has a place in the frame.
// ISO C++14.
#pragma once

#include "Ir.h"

#include <vector>

namespace shalimar {

// What an emitter says of its machine. A register is a number of the emitter's own. Values are of two classes,
// each with its own registers: those a call may change, and those it keeps. Where a value of a class takes
// several registers in a row, the classes may share them: no two values alive together are given the same one.
struct Machine {
    std::vector<int> changed[2], kept[2];

    virtual ~Machine() {}
    virtual int  classOf(IrKind kind) const = 0;
    virtual int  widthOf(int) const { return 1; }   // the registers in a row a value of a class takes
    virtual bool needsNone(const IrFunction& function, const IrInst& inst) const = 0;   // its value is written where it is read
    virtual bool changesRegisters(const IrInst& inst) const { return inst.op == IrInst::Call; }
    virtual std::vector<int> spoils(const IrInst&) const { return {}; }   // the kept registers it changes all the same
    virtual bool keepsApart(const IrInst& inst, int argument) const = 0;   // the result may not have this argument's register
};

struct Placing {
    std::vector<int>  reg;    // for each temporary its register, or -1
    std::vector<int>  home;   // for one without, its place in the frame, or -1 where it needs none
    int               homes = 0;
    std::vector<bool> isUsed;   // by register number

    Placing(const IrFunction& function, const Machine& machine);
};

// A compare read only by the branch that ends its block is moved to stand before it, where it can.
void sinkCompares(IrFunction& function);

}
