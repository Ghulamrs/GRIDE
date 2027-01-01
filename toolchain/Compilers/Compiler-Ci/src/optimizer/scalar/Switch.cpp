// **Switch lowering** (the design's pass 10): the cases that go where the default goes are dropped first. A switch
// whose cases lie within a word's width of each other and go to at most three places becomes bit tests: one range
// check, then `1 << (x - low)` against a mask of each place's cases (TargetInfo::bitTestBits; at least 3 cases for
// one place, 5 for two, 6 for three, as fewer are as quick tested one by one). Otherwise a switch stays a switch - a
// jump table for the generator - when its cases are dense (at least 4, filling 40 % of their range), and else becomes
// a balanced tree of compares, a chain of equality tests at the leaves (TargetInfo::switchChainLimit: x86 8, the
// C6747 3). The scheme is the common one (LLVM's SwitchLowering, GCC's switch conversion and bit tests); the numbers
// are c90's.

#include "Passes.h"

#include <algorithm>

namespace ir {

namespace {

struct Case {
    std::int64_t value;
    Block *to;
};

class Lower {
public:
    Lower(Function &f, Block *b, Inst *sw, int chain)
        : f_(f), b_(b), sw_(sw), v_(sw->op(0)), t_(sw->op(0)->type()), chain_(chain < 1 ? 1 : chain) {}
    void run(std::vector<Case> &cases, Block *def);

private:
    Function &f_;
    Block *b_;
    Inst *sw_;
    Value *v_;
    Type t_;
    int chain_;             // the most cases tested in a row (TargetInfo::switchChainLimit)

public:
    int bitsWanted_ = 0;    // set: run makes bit tests in a word of these many bits

private:
    std::vector<std::pair<Block *, Block *> > edges_;     // (from, to) made, for the phis

    Block *newBlock() {
        Block *n = f_.newBlock();
        n->sealed = true;
        return n;
    }
    void branch(Block *from, Value *c, Block *yes, Block *no) {
        Inst *br = f_.newInst(Op::CondBr, voidTy());
        br->addOp(c);
        br->addTarget(yes);
        br->addTarget(no);
        from->append(br);
        edges_.push_back(std::make_pair(from, yes));
        edges_.push_back(std::make_pair(from, no));
    }
    Value *cmp(Block *at, Pred p, std::int64_t k) {
        Inst *c = f_.newInst(Op::ICmp, i1());
        c->setPred(p);
        c->addOp(v_);
        c->addOp(f_.constInt(t_, k));
        at->append(c);
        return c;
    }
    void tree(Block *at, const Case *lo, const Case *hi, Block *def);

public:
    // the cases as bit tests in a word of bits bits (Switch.cpp's header); whether it could
    bool bitTests(const std::vector<Case> &cases, Block *def, int bits, int ptrBits);
};

bool Lower::bitTests(const std::vector<Case> &cases, Block *def, int bits, int ptrBits) {
    // the places and each one's mask
    std::vector<std::pair<Block *, std::uint64_t> > places;
    const std::int64_t low = cases.front().value;
    for (const Case &c : cases) {
        const std::uint64_t bit = std::uint64_t(1) << static_cast<unsigned>(static_cast<std::uint64_t>(c.value) - static_cast<std::uint64_t>(low));
        std::size_t k = 0;
        while (k < places.size() && places[k].first != c.to) k++;
        if (k == places.size()) places.push_back(std::make_pair(c.to, std::uint64_t(0)));
        places[k].second |= bit;
    }
    // the place of most cases tested first
    std::stable_sort(places.begin(), places.end(), [](const std::pair<Block *, std::uint64_t> &a, const std::pair<Block *, std::uint64_t> &b) {
        int na = 0, nb = 0;
        for (std::uint64_t m = a.second; m != 0; m &= m - 1) na++;
        for (std::uint64_t m = b.second; m != 0; m &= m - 1) nb++;
        return na > nb;
    });
    const std::int64_t span = static_cast<std::int64_t>(static_cast<std::uint64_t>(cases.back().value) - static_cast<std::uint64_t>(low));
    const Type wt = bits > 32 ? i64() : i32();
    const int vb = t_.bits(ptrBits);
    // the range check on x - low, in x's own type, unsigned: below low wraps round past span
    Block *at = b_;
    Value *off = v_;
    if (low != 0) {
        Inst *s = f_.newInst(Op::Add, t_);
        s->addOp(v_);
        s->addOp(f_.constInt(t_, -low));
        at->append(s);
        off = s;
    }
    Inst *in = f_.newInst(Op::ICmp, i1());
    in->setPred(Pred::Ule);
    in->addOp(off);
    in->addOp(f_.constInt(t_, span));
    at->append(in);
    Block *test = newBlock();
    branch(at, in, test, def);
    test->addPred(at);
    at = test;
    // the offset in the word's type (it is at most span, so it fits)
    Value *x = off;
    if (vb != wt.bits(ptrBits)) {
        Inst *cv = f_.newInst(vb > wt.bits(ptrBits) ? Op::Trunc : Op::ZExt, wt);
        cv->addOp(off);
        at->append(cv);
        x = cv;
    }
    Inst *one = f_.newInst(Op::Shl, wt);
    one->addOp(f_.constInt(wt, 1));
    one->addOp(x);
    at->append(one);
    for (std::size_t k = 0; k < places.size(); k++) {
        Inst *mask = f_.newInst(Op::And, wt);
        mask->addOp(one);
        mask->addOp(f_.constInt(wt, static_cast<std::int64_t>(places[k].second)));
        at->append(mask);
        Inst *hit = f_.newInst(Op::ICmp, i1());
        hit->setPred(Pred::Ne);
        hit->addOp(mask);
        hit->addOp(f_.constInt(wt, 0));
        at->append(hit);
        Block *next = k + 1 == places.size() ? def : newBlock();
        branch(at, hit, places[k].first, next);
        if (k + 1 != places.size()) {
            next->addPred(at);
            at = next;
        }
    }
    return true;
}

void Lower::tree(Block *at, const Case *lo, const Case *hi, Block *def) {
    const std::ptrdiff_t n = hi - lo;
    if (n <= chain_) {
        for (const Case *c = lo; c != hi; c++) {
            Block *next = c + 1 == hi ? def : newBlock();
            branch(at, cmp(at, Pred::Eq, c->value), c->to, next);
            if (c + 1 != hi) {
                // a new block between the tests: it is reached from at alone
                next->addPred(at);
                at = next;
            }
        }
        return;
    }
    const Case *mid = lo + n / 2;
    Block *left = newBlock(), *right = newBlock();
    branch(at, cmp(at, Pred::Slt, mid->value), left, right);
    left->addPred(at);
    right->addPred(at);
    tree(left, lo, mid, def);
    tree(right, mid, hi, def);
}

void Lower::run(std::vector<Case> &cases, Block *def) {
    // the phis' values on the edges from the switch's block, by target
    std::vector<Block *> targets = sw_->targets();
    std::sort(targets.begin(), targets.end(), InOrder());
    targets.erase(std::unique(targets.begin(), targets.end()), targets.end());
    std::vector<std::vector<std::pair<Inst *, Value *> > > values(targets.size());
    for (std::size_t k = 0; k < targets.size(); k++) {
        const int pi = targets[k]->predIndex(b_);
        for (Inst *phi : targets[k]->phis()) values[k].push_back(std::make_pair(phi, phi->op(static_cast<unsigned>(pi))));
        // every edge from b_ removed
        for (int p; (p = targets[k]->predIndex(b_)) >= 0;) targets[k]->removePred(static_cast<unsigned>(p));
    }
    f_.erase(sw_);
    if (bitsWanted_ > 0) {
        bitTests(cases, def, bitsWanted_, f_.module()->ptrBits());
    } else if (cases.empty()) {
        Inst *br = f_.newInst(Op::Br, voidTy());
        br->addTarget(def);
        b_->append(br);
        edges_.push_back(std::make_pair(b_, def));
    } else {
        tree(b_, cases.data(), cases.data() + cases.size(), def);
    }
    // the new edges into the old targets: the predecessor and each phi's value
    for (const std::pair<Block *, Block *> &e : edges_) {
        const std::vector<Block *>::iterator it = std::lower_bound(targets.begin(), targets.end(), e.second, InOrder());
        if (it == targets.end() || *it != e.second) continue;      // a block made here: its predecessor is set
        const std::size_t k = static_cast<std::size_t>(it - targets.begin());
        e.second->addPred(e.first);
        for (const std::pair<Inst *, Value *> &pv : values[k]) pv.first->addOp(pv.second);
    }
}

} // namespace

bool lowerSwitches(Function &f, PassContext &cx) {
    bool changed = false;
    const int pb = f.module()->ptrBits();
    for (Block *b : f.blockList()) {
        Inst *sw = b->terminator();
        if (sw == nullptr || sw->op() != Op::Switch || sw->op(0)->isConst()) continue;
        Block *def = sw->target(0);
        const int bits = sw->op(0)->type().bits(pb);
        std::vector<Case> cases;
        for (std::size_t k = 0; k < sw->caseValues.size(); k++)
            if (sw->target(static_cast<unsigned>(k + 1)) != def)
                cases.push_back(Case{ normalize(sw->caseValues[k], bits), sw->target(static_cast<unsigned>(k + 1)) });
        std::sort(cases.begin(), cases.end(), [](const Case &a, const Case &c) { return a.value < c.value; });
        // bit tests: a span within the word, at most three places, enough cases to be worth it
        const int word = cx.target.bitTestBits();
        const std::uint64_t span = static_cast<std::uint64_t>(cases.empty() ? 0 : cases.back().value) -
                                   static_cast<std::uint64_t>(cases.empty() ? 0 : cases.front().value);
        if (word > 0 && cases.size() >= 3 && span < static_cast<std::uint64_t>(word)) {
            std::vector<Block *> to;
            for (const Case &c : cases)
                if (std::find(to.begin(), to.end(), c.to) == to.end()) to.push_back(c.to);
            const std::size_t need = to.size() == 1 ? 3 : to.size() == 2 ? 5 : 6;
            if (to.size() <= 3 && cases.size() >= need) {
                Lower l(f, b, sw, cx.target.switchChainLimit());
                l.bitsWanted_ = span < 32 ? 32 : 64;
                l.run(cases, def);
                changed = true;
                continue;
            }
        }
        if (cases.size() >= 4) {
            const double range = static_cast<double>(cases.back().value) - static_cast<double>(cases.front().value) + 1.0;
            if (static_cast<double>(cases.size()) >= 0.4 * range) continue;        // dense: a table
        }
        Lower l(f, b, sw, cx.target.switchChainLimit());
        l.run(cases, def);
        changed = true;
    }
    if (changed) f.reorderBlocks(reversePostOrder(f));
    return changed;
}

} // namespace ir
