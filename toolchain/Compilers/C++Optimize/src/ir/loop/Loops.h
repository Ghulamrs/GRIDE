#pragma once

// **Loops** (the design's sections 3.1 and 3.2, passes 6-8): the natural loops of a function and their nesting, the
// loop form every loop pass expects - one preheader (the one block outside that jumps to the header and nowhere
// else) and one latch (the one block inside that jumps back) - and what the loop passes share: copying instructions,
// splitting a block's predecessors, and a base-and-offset test of whether two memory accesses may meet.
//
// The scheme is the textbook one (a back edge is an edge to a block that dominates its source; the loop is the
// header and every block that reaches the back edge's source without passing the header), with the preheader and
// single-latch form of LLVM's LoopSimplify and GCC's loop_optimizer_init. The code is the project's own.
//
// A LoopInfo is valid until the CFG changes: a block made after it is in no loop as far as it knows, so a pass that
// edits the CFG computes it again (formLoops and the passes in this folder do so after each change to a loop).

#include "../Ir.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ir {

class DomTree;
class LoopInfo;
class TargetInfo;

class Loop {
public:
    Block *header() const { return header_; }
    Loop *parent() const { return parent_; }
    const std::vector<Loop *> &children() const { return children_; }
    // the loop's blocks, the header first and the rest in reverse post-order
    const std::vector<Block *> &blocks() const { return blocks_; }
    int depth() const { return depth_; }
    bool innermost() const { return children_.empty(); }

    bool contains(const Block *b) const;
    bool contains(const Loop *l) const;
    // v is an instruction of one of the loop's blocks
    bool defines(const Value *v) const;
    bool invariant(const Value *v) const { return !defines(v); }

    // The one predecessor of the header outside the loop when it jumps to the header alone; null otherwise.
    Block *preheader() const;
    // The predecessors of the header inside the loop, once per edge; latch() the one of them, or null.
    std::vector<Block *> latches() const;
    Block *latch() const;
    // The edges that leave the loop: (block, index of its terminator's target).
    std::vector<std::pair<Block *, unsigned> > exitEdges() const;
    // The one edge leaving the loop, from its latch: the loop form rotation gives. The exit block, or null.
    Block *latchExit() const;
    // Instructions in the loop's blocks, phis and terminators included.
    std::size_t instCount() const;

private:
    friend class LoopInfo;
    const LoopInfo *info_ = nullptr;
    Block *header_ = nullptr;
    Loop *parent_ = nullptr;
    std::vector<Loop *> children_;
    std::vector<Block *> blocks_;
    int depth_ = 1;
};

class LoopInfo {
public:
    LoopInfo(const Function &f, const DomTree &dom);
    LoopInfo(const LoopInfo &) = delete;
    LoopInfo &operator=(const LoopInfo &) = delete;

    // The innermost loop holding b; null when none (or b is newer than this LoopInfo).
    Loop *loopOf(const Block *b) const {
        return b != nullptr && b->id() < static_cast<int>(innermost_.size()) ? innermost_[b->id()] : nullptr;
    }
    const std::vector<Loop *> &topLevel() const { return top_; }
    // Every loop, inner loops before the loops holding them.
    const std::vector<Loop *> &postOrder() const { return post_; }
    bool empty() const { return loops_.empty(); }
    const DomTree &dom() const { return dom_; }

private:
    const DomTree &dom_;
    std::vector<std::unique_ptr<Loop> > loops_;
    std::vector<Loop *> innermost_;      // by block id
    std::vector<Loop *> top_, post_;
};

// ---- the loop form ---------------------------------------------------------------------------------------------
// Every natural loop given a preheader and a single latch. Whether anything changed.
bool formLoops(Function &f);

// A new block n placed after `after` in the layout: the predecessors of b at the indexes given (ascending) jump to n
// instead, n jumps to b. Each phi of b takes, for n, the one value those predecessors gave, or a new phi in n of
// them. Returns n.
Block *splitPredecessors(Function &f, Block *b, const std::vector<unsigned> &which, Block *after);

// Phis of b with one operand replaced by it (b has one predecessor). Whether any was.
bool foldSinglePhis(Function &f, Block *b);

// b's one predecessor jumps to b alone: b's instructions moved to its end and b erased. Whether it was done.
bool mergeIntoPredecessor(Function &f, Block *b);

// ---- copying -----------------------------------------------------------------------------------------------------
using ValueMap = std::unordered_map<const Value *, Value *>;

// The value v stands for under m (v itself when m has none).
inline Value *mapped(const ValueMap &m, Value *v) {
    ValueMap::const_iterator it = m.find(v);
    return it != m.end() ? it->second : v;
}

// A copy of i, not placed: the same operation, type and fields, operands through m, the same targets (the caller
// maps them and keeps the predecessor lists).
Inst *cloneInst(Function &f, const Inst *i, const ValueMap &m);

// The blocks given copied after `after` in the layout, in their order: instructions through m (m gains each copy),
// targets among the blocks to their copies, targets outside kept. Phis of a copied block take the operands of its
// copied predecessors; a predecessor outside the blocks is left out of the copy (the caller adds what it needs). The
// predecessor lists of the copies are kept; a target outside gains the copy as a predecessor, and its phis the
// operand the original edge gave (through m). Returns the copies, in order; bm gains block to copy.
std::vector<Block *> cloneBlocks(Function &f, const std::vector<Block *> &blocks, Block *after, ValueMap &m,
                                 std::unordered_map<const Block *, Block *> &bm);

// ---- memory ------------------------------------------------------------------------------------------------------
// Where an access goes: a root (a global, a frame slot, or another value: an argument, a loaded pointer) plus an
// offset, constant when every step from the root is.
struct Address {
    Value *root = nullptr;
    std::int64_t offset = 0;
    bool constOffset = true;
};
Address addressOf(Value *addr, std::int64_t disp);

// Base-and-offset disambiguation (the design's Alias.cpp scheme, here for the loop passes): two distinct globals or
// slots never meet; a slot whose address goes nowhere but into loads, stores and memcpy/memset is met by no other
// pointer and no call; the same root at constant offsets meets only where the bytes overlap. No type-based rule.
class MemInfo {
public:
    explicit MemInfo(const Function &f);
    // a slot no pointer outside the function can reach
    bool privateSlot(const Value *root) const;
    // one no pointer at all reaches: such a slot, or a global whose address nothing takes
    bool unreached(const Value *root) const { return privateSlot(root) || (module_ != nullptr && module_->isEnclosed(root)); }
    // the bytes of access a (a load, a store) and the instruction w (a store, a call, memcpy, memset) may meet
    bool mayClobber(const Inst *w, const Inst *a) const;
    // the accesses a and b may meet (each a load or a store)
    bool mayAlias(const Inst *a, const Inst *b) const;

private:
    std::unordered_map<const Value *, bool> private_;
    int ptrBits_;
    const Module *module_ = nullptr;
};

// The size in bytes a load or store touches.
int accessBytes(const Inst *i, int ptrBits);

// ---- what the target asks of the loop passes ----------------------------------------------------------------------
// The C6747's loop shaping - addresses as stepped pointers (post-increment), unrolling by the target's factor for the
// pipeliner, unroll-and-jam - is the target's to ask (TargetInfo::hasPostIncrement, unrollForPipeliner). A test hook:
// CPP11_IR_LOOP_SHAPE=tms6747 (or tms6747:4, unrolling by 4) in the environment asks for it on any target, so that
// --ir-exec can run those shapes on Windows; nothing else reads it.
bool stepPointers(const TargetInfo &t);
bool shapeForPipeliner(const TargetInfo &t, int level);
int pipelinerUnrollFactor(const TargetInfo &t);

} // namespace ir
