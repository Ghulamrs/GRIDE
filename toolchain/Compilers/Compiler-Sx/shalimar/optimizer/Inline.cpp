// Inline.cpp - 2026-12-27 - G. R. Akhtar
// The small functions of a module, written into the functions that call them. A function is written as it
// stands after the passes before this one: what it owes the runtime's count of calls, and each place where
// the runtime would stop it, come with it, so a program is stopped where and as it was.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"
#include "Known.h"

#include <map>
#include <set>

namespace shalimar {

namespace {

const std::size_t kSmall = 48;      // the instructions of a function that is written wherever it is called
const std::size_t kOnce = 240;      // of one that is called in a single place
const std::size_t kSlots = 48;      // the frame it may bring: the room for it was counted for the caller alone
const std::size_t kGrown = 4000;    // a caller this long takes no more

// The instructions a function runs when nothing stops it.
std::size_t lengthOf(const IrFunction& function) {
    std::size_t length = 0;
    for (const IrBlock& block : function.blocks)
        if (block.back().op != IrInst::Stop) length += block.size();
    return length;
}

class Inliner {
public:
    explicit Inliner(IrModule& module) : module_(module) {
        for (std::vector<IrFunction>::size_type i = 0; i < module.functions.size(); ++i) index_[module.functions[i].name] = static_cast<int>(i);
        calls_.resize(module.functions.size());
        sites_.assign(module.functions.size(), 0);
        for (std::vector<IrFunction>::size_type f = 0; f < module.functions.size(); ++f) {
            for (const IrBlock& block : module.functions[f].blocks) {
                for (const IrInst& inst : block) {
                    if (inst.op != IrInst::Call || !index_.count(inst.name)) continue;
                    calls_[f].insert(index_[inst.name]);
                    ++sites_[index_[inst.name]];
                }
            }
        }
    }

    // Each function after those it calls, so that what is written into it has its own calls written already.
    void run() {
        std::vector<int> state(module_.functions.size(), 0);
        for (std::vector<IrFunction>::size_type f = 0; f < module_.functions.size(); ++f) visit(static_cast<int>(f), state);
    }

private:
    IrModule&                  module_;
    std::map<std::string, int> index_;
    std::vector<std::set<int>> calls_;
    std::vector<int>           sites_;      // the places each function is called from
    std::set<int>              circular_;   // those found calling themselves, through others or not

    void visit(int f, std::vector<int>& state) {
        if (state[f] == 2) return;
        if (state[f] == 1) { circular_.insert(f); return; }
        state[f] = 1;
        for (int called : calls_[f]) visit(called, state);
        state[f] = 2;
        fill(module_.functions[f], f);
    }

    bool isWritten(int callee, int caller) const {
        const IrFunction& function = module_.functions[callee];
        if (callee == caller || circular_.count(callee) || !isOwn(function.name) || function.slots.size() > kSlots) return false;
        return lengthOf(function) <= (sites_[callee] == 1 ? kOnce : kSmall);
    }

    void fill(IrFunction& caller, int self) {
        for (std::vector<IrBlock>::size_type b = 0; b < caller.blocks.size(); ++b) {
            for (std::vector<IrInst>::size_type i = 0; i < caller.blocks[b].size(); ++i) {
                const IrInst& inst = caller.blocks[b][i];
                if (inst.op != IrInst::Call || !index_.count(inst.name) || !isWritten(index_[inst.name], self)) continue;
                if (lengthOf(caller) > kGrown) return;
                write(caller, static_cast<int>(b), i, module_.functions[index_[inst.name]]);
                break;   // what followed the call is in a later block now
            }
        }
    }

    // The call at blocks[at][where] becomes the callee's blocks, between what came before it and what came after.
    static void write(IrFunction& caller, int at, std::vector<IrInst>::size_type where, const IrFunction& callee) {
        const IrInst call = caller.blocks[at][where];
        const int slots = static_cast<int>(caller.slots.size()), temps = static_cast<int>(caller.temps.size());
        const int blocks = static_cast<int>(caller.blocks.size()) + 1;
        caller.holders.resize(slots, -1);
        caller.slots.insert(caller.slots.end(), callee.slots.begin(), callee.slots.end());
        caller.spans.insert(caller.spans.end(), callee.spans.begin(), callee.spans.end());
        caller.holdsMatrix = caller.holdsMatrix || callee.holdsMatrix;
        caller.temps.insert(caller.temps.end(), callee.temps.begin(), callee.temps.end());
        for (int holder : callee.holders) caller.holders.push_back(holder < 0 ? -1 : holder + temps);
        caller.holders.resize(caller.slots.size(), -1);

        const int after = newBlock(caller);
        IrBlock& first = caller.blocks[at];
        caller.blocks[after].assign(first.begin() + where + 1, first.end());
        first.resize(where, call);
        for (int p = 0; p < callee.paramCount; ++p) {
            const int holder = caller.holders[slots + p];
            IrInst given(holder < 0 ? IrInst::StoreLocal : IrInst::Copy, callee.slots[p]);
            given.args.push_back(call.args[p]);
            if (holder < 0) given.value = slots + p;
            else given.dst = holder;
            given.file = call.file;
            given.line = call.line;
            first.push_back(given);
        }
        IrInst enter(IrInst::Br, IrNone);
        enter.target = blocks;
        first.push_back(enter);

        for (const IrBlock& block : callee.blocks) {
            IrBlock copy;
            for (const IrInst& written : block) {
                IrInst inst = written;
                if (inst.dst >= 0) inst.dst += temps;
                for (int& arg : inst.args) arg += temps;
                if (inst.op != IrInst::Call && inst.target >= 0) inst.target += blocks;
                if (inst.otherwise >= 0) inst.otherwise += blocks;
                if (inst.op == IrInst::LoadLocal || inst.op == IrInst::StoreLocal || inst.op == IrInst::AddrLocal) inst.value += slots;
                if (inst.op == IrInst::Ret) {
                    if (call.dst >= 0 && !inst.args.empty()) {
                        IrInst result(IrInst::Copy, caller.temps[call.dst]);
                        result.dst = call.dst;
                        result.args = inst.args;
                        copy.push_back(result);
                    }
                    inst = IrInst(IrInst::Br, IrNone);
                    inst.target = after;
                }
                copy.push_back(inst);
            }
            caller.blocks.push_back(copy);
        }
    }
};

}

void inlineCalls(IrModule& module) {
    Inliner(module).run();
}

}
