// Lower.cpp - 2026-12-23 - G. R. Akhtar
// A function's frame: every slot has eight bytes of its own below the frame pointer, at rising addresses,
// and above the slots the temporaries share as few places as they can.
// ISO C++14.
#include "Lower.h"

#include <algorithm>
#include <map>
#include <string>

namespace shalimar {

namespace {

// Gives each temporary a place. One used only in the block that makes it holds its place from there to its last
// use; one that another block uses holds its own throughout, since blocks may run again.
class Sharing {
public:
    explicit Sharing(const IrFunction& function) : places(function.temps.size(), 0), uses_(function.temps.size(), 0) {
        std::vector<int> madeIn(function.temps.size(), -1);
        std::vector<bool> isShared(function.temps.size(), true);
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            for (const IrInst& inst : function.blocks[b]) {
                for (int temp : inst.args) {
                    ++uses_[temp];
                    if (madeIn[temp] != static_cast<int>(b)) isShared[temp] = false;
                }
                if (inst.dst >= 0) madeIn[inst.dst] = static_cast<int>(b);
            }
        }
        for (std::vector<int>::size_type temp = 0; temp < places.size(); ++temp)
            if (!isShared[temp]) places[temp] = count++;
        const int own = count;
        for (const IrBlock& block : function.blocks) {
            free_.clear();
            next_ = own;
            for (const IrInst& inst : block) step(inst, isShared);
        }
    }

    std::vector<int> places;
    int              count = 0;

private:
    std::vector<int> uses_;   // still to come
    std::vector<int> free_;
    int              next_ = 0;

    // An instruction has read all its arguments before it writes its result.
    void step(const IrInst& inst, const std::vector<bool>& isShared) {
        for (int temp : inst.args)
            if (--uses_[temp] == 0 && isShared[temp]) free_.push_back(places[temp]);
        if (inst.dst < 0 || !isShared[inst.dst]) return;
        if (free_.empty()) free_.push_back(next_++);
        places[inst.dst] = free_.back();
        if (uses_[inst.dst] > 0) free_.pop_back();
        count = std::max(count, next_);
    }
};

}

Frame::Frame(const IrFunction& function) : slotCount(static_cast<int>(function.slots.size())) {
    Sharing sharing(function);
    places.swap(sharing.places);
    size = 16 * ((slotCount + sharing.count + 1) / 2);
}

namespace {

// What a call takes beyond the frame: the return address, saved registers, arguments passed in memory.
const std::int64_t kLinkage = 256;

class Needs {
public:
    explicit Needs(const IrModule& module) {
        for (const IrFunction& function : module.functions) frames_[function.name] = Frame(function).size + kLinkage;
    }

    std::int64_t of(const std::string& name) const {
        const std::map<std::string, std::int64_t>::const_iterator found = frames_.find(name);
        return found == frames_.end() ? 0 : found->second;
    }

    // The largest frame among the module's functions that this one calls.
    std::int64_t called(const IrFunction& function) const {
        std::int64_t largest = 0;
        for (const IrBlock& block : function.blocks)
            for (const IrInst& inst : block)
                if (inst.op == IrInst::Call) largest = std::max(largest, of(inst.name));
        return largest;
    }

    // The runtime calls the initializer, which says nothing as it is entered, and then main.
    std::int64_t start(const IrModule& module) const {
        std::int64_t largest = of("shm_user_main");
        for (const IrFunction& function : module.functions)
            if (function.name == "shm_init_globals") largest = std::max(largest, of(function.name) + called(function));
        return largest;
    }

private:
    std::map<std::string, std::int64_t> frames_;
};

}

IrModule withStack(IrModule module, std::int64_t stack) {
    const Needs needs(module);
    const std::int64_t start = needs.start(module);
    for (IrFunction& function : module.functions) {
        const std::int64_t called = needs.called(function);
        for (IrBlock& block : function.blocks) {
            for (IrInst& inst : block) {
                if (inst.op != IrInst::Stack) continue;
                inst.op = IrInst::Const;
                inst.value = inst.value == IrInst::Called ? called : inst.value == IrInst::Start ? start : stack;
            }
        }
    }
    return module;
}

}
