#pragma once

// **The dominator tree** of a function's reachable blocks, by Cooper, Harvey and Kennedy's iteration over the reverse
// post-order ("A Simple, Fast Dominance Algorithm", 2001), with pre- and post-order numbers on the tree so that
// "a dominates b" is two compares. Valid until the CFG changes.

#include "../Ir.h"

#include <vector>

namespace ir {

class DomTree {
public:
    explicit DomTree(const Function &f);

    bool reachable(const Block *b) const { return index(b) >= 0 && rpoIndex_[b->id()] >= 0; }
    // The immediate dominator; null for the entry and for a block nothing reaches.
    Block *idom(const Block *b) const { return reachable(b) ? idom_[b->id()] : nullptr; }
    // a dominates b (each block dominates itself); false when either is unreachable.
    bool dominates(const Block *a, const Block *b) const;
    bool strictlyDominates(const Block *a, const Block *b) const { return a != b && dominates(a, b); }
    // The definition dominates the use: an earlier instruction of the same block, or one of a dominating block. (A
    // phi's use is at the end of the predecessor it comes through: ask dominates(def->parent(), pred).)
    bool dominates(const Inst *def, const Inst *use) const;
    const std::vector<Block *> &rpo() const { return rpo_; }
    int rpoIndex(const Block *b) const { return index(b) >= 0 ? rpoIndex_[b->id()] : -1; }
    const std::vector<Block *> &children(const Block *b) const { return children_[b->id()]; }
    // The nearest block dominating both.
    Block *common(Block *a, Block *b) const;
    // Dominance frontiers on request (for passes that place phis themselves).
    std::vector<std::vector<Block *> > frontiers(const Function &f) const;

private:
    int index(const Block *b) const { return b != nullptr && b->id() < static_cast<int>(rpoIndex_.size()) ? b->id() : -1; }
    std::vector<Block *> rpo_;
    std::vector<int> rpoIndex_;          // by block id; -1 unreachable
    std::vector<Block *> idom_;          // by block id
    std::vector<std::vector<Block *> > children_;
    std::vector<int> pre_, post_;        // by block id: numbers on the tree
};

} // namespace ir
