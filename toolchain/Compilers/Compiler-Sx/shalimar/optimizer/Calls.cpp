// Calls.cpp - 2026-12-27 - G. R. Akhtar
// Which functions call which: what each owes the runtime's count of the calls in progress.
// ISO C++14.
#include "Optimizer.h"

#include <set>
#include <vector>

namespace shalimar {

namespace {

// Too many functions to say that those called one from another, without recursion, are few.
const std::vector<IrFunction>::size_type kManyFunctions = 900;

}

std::map<std::string, Counting> countingOf(const IrModule& module) {
    std::map<std::string, int> index;
    for (std::vector<IrFunction>::size_type i = 0; i < module.functions.size(); ++i) index[module.functions[i].name] = static_cast<int>(i);
    const int count = static_cast<int>(module.functions.size());

    // reaches[f]: the functions f calls, or that those call.
    std::vector<std::set<int>> reaches(count);
    for (int f = 0; f < count; ++f)
        for (const IrBlock& block : module.functions[f].blocks)
            for (const IrInst& inst : block)
                if (inst.op == IrInst::Call && index.count(inst.name)) reaches[f].insert(index[inst.name]);
    for (bool changed = true; changed;) {
        changed = false;
        for (int f = 0; f < count; ++f) {
            const std::set<int>::size_type before = reaches[f].size();
            for (int called : std::set<int>(reaches[f])) reaches[f].insert(reaches[called].begin(), reaches[called].end());
            if (reaches[f].size() != before) changed = true;
        }
    }

    std::vector<bool> recurs(count), under(count, false), over(count, false);
    for (int f = 0; f < count; ++f) recurs[f] = reaches[f].count(f) > 0;
    for (int f = 0; f < count; ++f) {
        for (int called : reaches[f]) {
            if (recurs[f]) under[called] = true;
            if (recurs[called]) over[f] = true;
        }
    }
    std::map<std::string, Counting> counting;
    const bool many = module.functions.size() > kManyFunctions;
    for (int f = 0; f < count; ++f)
        counting[module.functions[f].name] = recurs[f] ? Counting::Recurs : under[f] || many ? Counting::Asks
                                           : over[f] ? Counting::Counts : Counting::None;
    return counting;
}

}
