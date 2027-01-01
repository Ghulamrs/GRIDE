#include "Dom.h"

namespace ir {

DomTree::DomTree(const Function &f) {
    const int n = f.maxBlockId();
    rpoIndex_.assign(n, -1);
    idom_.assign(n, nullptr);
    children_.assign(n, std::vector<Block *>());
    pre_.assign(n, -1);
    post_.assign(n, -1);
    rpo_ = reversePostOrder(f);
    for (std::size_t i = 0; i < rpo_.size(); i++) rpoIndex_[rpo_[i]->id()] = static_cast<int>(i);
    if (rpo_.empty()) return;
    Block *entry = rpo_[0];
    idom_[entry->id()] = entry;
    // Cooper-Harvey-Kennedy: intersect the dominators of the processed predecessors until nothing changes
    for (bool changed = true; changed;) {
        changed = false;
        for (std::size_t i = 1; i < rpo_.size(); i++) {
            Block *b = rpo_[i];
            Block *nidom = nullptr;
            for (Block *p : b->preds()) {
                if (rpoIndex_[p->id()] < 0 || idom_[p->id()] == nullptr) continue;
                if (nidom == nullptr) { nidom = p; continue; }
                Block *x = p, *y = nidom;
                while (x != y) {
                    while (rpoIndex_[x->id()] > rpoIndex_[y->id()]) x = idom_[x->id()];
                    while (rpoIndex_[y->id()] > rpoIndex_[x->id()]) y = idom_[y->id()];
                }
                nidom = x;
            }
            if (idom_[b->id()] != nidom) { idom_[b->id()] = nidom; changed = true; }
        }
    }
    idom_[entry->id()] = nullptr;
    for (std::size_t i = 1; i < rpo_.size(); i++) children_[idom_[rpo_[i]->id()]->id()].push_back(rpo_[i]);
    // numbers on the tree, without recursion
    int clock = 0;
    std::vector<std::pair<Block *, std::size_t> > stack;
    stack.push_back(std::make_pair(entry, std::size_t(0)));
    pre_[entry->id()] = clock++;
    while (!stack.empty()) {
        Block *b = stack.back().first;
        const std::vector<Block *> &kids = children_[b->id()];
        if (stack.back().second < kids.size()) {
            Block *k = kids[stack.back().second++];
            pre_[k->id()] = clock++;
            stack.push_back(std::make_pair(k, std::size_t(0)));
        } else {
            post_[b->id()] = clock++;
            stack.pop_back();
        }
    }
}

bool DomTree::dominates(const Block *a, const Block *b) const {
    if (!reachable(a) || !reachable(b)) return false;
    return pre_[a->id()] <= pre_[b->id()] && post_[b->id()] <= post_[a->id()];
}

bool DomTree::dominates(const Inst *def, const Inst *use) const {
    const Block *db = def->parent(), *ub = use->parent();
    if (db != ub) return dominates(db, ub);
    for (const Inst *i = def->next(); i != nullptr; i = i->next())
        if (i == use) return true;
    return false;
}

Block *DomTree::common(Block *a, Block *b) const {
    while (a != nullptr && b != nullptr && a != b) {
        if (rpoIndex_[a->id()] > rpoIndex_[b->id()]) a = idom_[a->id()];
        else b = idom_[b->id()];
    }
    return a == b ? a : nullptr;
}

std::vector<std::vector<Block *> > DomTree::frontiers(const Function &f) const {
    std::vector<std::vector<Block *> > df(f.maxBlockId());
    for (Block *b : rpo_) {
        if (b->numPreds() < 2) continue;
        for (Block *p : b->preds()) {
            if (!reachable(p)) continue;
            for (Block *r = p; r != nullptr && r != idom_[b->id()]; r = idom_[r->id()]) {
                std::vector<Block *> &v = df[r->id()];
                if (v.empty() || v.back() != b) v.push_back(b);
            }
        }
    }
    return df;
}

} // namespace ir
