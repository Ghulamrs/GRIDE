// Registers.cpp - 2026-12-27 - G. R. Akhtar
// Registers for the temporaries of an optimized function. Two temporaries alive together get two registers;
// the ones most used get theirs first, and what is left without one has a place in the frame.
// ISO C++14.
#include "Registers.h"
#include "Flow.h"

#include <algorithm>
#include <set>

namespace shalimar {

namespace {

const double kLoopWeight = 8.0;

}

Placing::Placing(const IrFunction& function, const Machine& machine)
    : reg(function.temps.size(), -1), home(function.temps.size(), -1) {
    const int count = static_cast<int>(function.temps.size());
    const Graph graph(function);
    const Liveness liveness(function, graph);
    const Counts counts(function);

    std::vector<bool> wanted(count, false);
    for (int t = 0; t < count; ++t) wanted[t] = counts.read[t] > 0;
    for (const IrBlock& block : function.blocks)
        for (const IrInst& inst : block)
            if (inst.dst >= 0 && counts.assigned[inst.dst] == 1 && machine.needsNone(function, inst)) wanted[inst.dst] = false;

    std::vector<double> depth(function.blocks.size(), 1.0);
    for (const Loop& loop : loopsOf(function, graph))
        for (int b : loop.blocks) depth[b] *= kLoopWeight;

    // Which are alive together, which stay alive over a call, how much each is used, and which copy which.
    std::vector<std::set<int>> clashes(count), likes(count), barred(count);
    std::vector<bool> crosses(count, false);
    std::vector<double> weight(count, 0.0);
    for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
        const IrBlock& block = function.blocks[b];
        const bool isCold = block.back().op == IrInst::Stop;
        std::set<int> alive;
        for (int t = 0; t < count; ++t)
            if (liveness.out[b][t] && wanted[t]) alive.insert(t);
        for (std::vector<IrInst>::size_type i = block.size(); i-- > 0;) {
            const IrInst& inst = block[i];
            const int dst = inst.dst >= 0 && wanted[inst.dst] ? inst.dst : -1;
            if (dst >= 0) {
                alive.erase(dst);
                const int copied = inst.op == IrInst::Copy ? inst.args[0] : -1;
                for (int other : alive) {
                    if (other == copied) continue;
                    clashes[dst].insert(other);
                    clashes[other].insert(dst);
                }
                if (!isCold) weight[dst] += depth[b];
                if (!inst.args.empty() && wanted[inst.args[0]]) {
                    likes[dst].insert(inst.args[0]);
                    likes[inst.args[0]].insert(dst);
                }
                for (std::vector<int>::size_type a = 0; a < inst.args.size(); ++a) {
                    const int arg = inst.args[a];
                    if (!wanted[arg] || arg == dst || !machine.keepsApart(inst, static_cast<int>(a))) continue;
                    clashes[dst].insert(arg);
                    clashes[arg].insert(dst);
                }
            }
            if (machine.changesRegisters(inst)) {
                const std::vector<int> spoiled = machine.spoils(inst);
                for (int other : alive) {
                    crosses[other] = true;
                    barred[other].insert(spoiled.begin(), spoiled.end());
                }
            }
            for (int arg : inst.args) {
                if (!wanted[arg]) continue;
                alive.insert(arg);
                if (!isCold) weight[arg] += depth[b];
            }
        }
        if (b != 0) continue;
        for (int one : alive)   // the parameters arrive together
            for (int other : alive)
                if (one != other) clashes[one].insert(other);
    }

    std::vector<int> order;
    for (int t = 0; t < count; ++t)
        if (wanted[t]) order.push_back(t);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return weight[a] > weight[b]; });

    int highest = 0;
    for (int kind = 0; kind < 2; ++kind)
        for (const std::vector<int>* list : {&machine.changed[kind], &machine.kept[kind]})
            for (int each : *list) highest = std::max(highest, each + machine.widthOf(kind) - 1);
    isUsed.assign(highest + 1, false);

    for (int t : order) {
        const int kind = machine.classOf(function.temps[t]);
        const int width = machine.widthOf(kind);
        std::vector<bool> taken(highest + 1, false);
        for (int each : barred[t])
            if (each <= highest) taken[each] = true;
        for (int other : clashes[t])
            for (int part = 0; reg[other] >= 0 && part < machine.widthOf(machine.classOf(function.temps[other])); ++part) taken[reg[other] + part] = true;
        const std::vector<bool> held = taken;
        for (int each = 0; each <= highest; ++each)
            for (int part = 1; part < width && each + part <= highest; ++part)
                if (held[each + part]) taken[each] = true;
        std::vector<int> choices;
        for (int liked : likes[t])
            if (reg[liked] >= 0 && machine.classOf(function.temps[liked]) == kind) choices.push_back(reg[liked]);
        if (!crosses[t]) choices.insert(choices.end(), machine.changed[kind].begin(), machine.changed[kind].end());
        choices.insert(choices.end(), machine.kept[kind].begin(), machine.kept[kind].end());
        const std::vector<int>& kept = machine.kept[kind];
        for (int choice : choices) {
            if (taken[choice]) continue;
            if (crosses[t] && std::find(kept.begin(), kept.end(), choice) == kept.end()) continue;
            reg[t] = choice;
            isUsed[choice] = true;
            break;
        }
        if (reg[t] < 0) home[t] = homes++;
    }
}

void sinkCompares(IrFunction& function) {
    const Counts counts(function);
    for (IrBlock& block : function.blocks) {
        const IrInst& last = block.back();
        if (last.op != IrInst::CondBr || block.size() < 3) continue;
        const int condition = last.args[0];
        if (counts.assigned[condition] != 1 || counts.read[condition] != 1) continue;
        const std::vector<IrInst>::size_type end = block.size() - 1;
        for (std::vector<IrInst>::size_type i = 0; i + 1 < end; ++i) {
            if (block[i].dst != condition) continue;
            if (block[i].op < IrInst::Eq || block[i].op > IrInst::Below) break;
            bool stays = false;
            for (std::vector<IrInst>::size_type k = i + 1; k < end; ++k)
                for (int arg : block[i].args)
                    if (block[k].dst == arg) stays = true;
            if (!stays) std::rotate(block.begin() + i, block.begin() + i + 1, block.begin() + end);
            break;
        }
    }
}

}
