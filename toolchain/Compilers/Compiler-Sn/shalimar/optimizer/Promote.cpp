// Promote.cpp - 2026-12-27 - G. R. Akhtar
// Variables out of the frame: a slot whose address nobody takes is kept in a temporary, which is then
// assigned as often as the variable is. The back end gives such a temporary a register where it can.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"

namespace shalimar {

void promote(IrFunction& function) {
    std::vector<bool> stays(function.slots.size(), false);
    for (const IrBlock& block : function.blocks) {
        for (const IrInst& inst : block) {
            if (inst.op == IrInst::AddrLocal)
                for (int i = 0; i < function.spans[inst.value]; ++i) stays[inst.value + i] = true;
            const bool reads = inst.op == IrInst::LoadLocal, writes = inst.op == IrInst::StoreLocal;
            if ((reads || writes) && inst.kind != function.slots[inst.value]) stays[inst.value] = true;
        }
    }

    function.holders.resize(function.slots.size(), -1);   // a later pass may have made more slots
    for (std::vector<IrKind>::size_type slot = 0; slot < function.slots.size(); ++slot)
        if (!stays[slot] && function.holders[slot] < 0) function.holders[slot] = newTemp(function, function.slots[slot]);

    for (IrBlock& block : function.blocks) {
        for (IrInst& inst : block) {
            if (inst.op != IrInst::LoadLocal && inst.op != IrInst::StoreLocal) continue;
            const int holder = function.holders[inst.value];
            if (holder < 0) continue;
            if (inst.op == IrInst::LoadLocal) inst.args.push_back(holder);
            else inst.dst = holder;
            inst.op = IrInst::Copy;
            inst.value = 0;
        }
    }
}

}
