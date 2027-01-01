// Linear-scan register allocation: RegAlloc.h says what it does. The scheme is Poletto and Sarkar's linear scan
// (1999); the code is c90's.

#include "RegAlloc.h"

#include <algorithm>
#include <cstdint>
#include <numeric>

#include "../analysis/Dom.h"

namespace ir {

namespace {

typedef std::vector<std::uint64_t> Bits;

bool test(const Bits &b, int i) { return (b[static_cast<std::size_t>(i) >> 6] >> (i & 63)) & 1u; }
void setBit(Bits &b, int i) { b[static_cast<std::size_t>(i) >> 6] |= std::uint64_t(1) << (i & 63); }
void clearBit(Bits &b, int i) { b[static_cast<std::size_t>(i) >> 6] &= ~(std::uint64_t(1) << (i & 63)); }

bool isRegValue(const Value *v) {
    if (v->isArg()) return true;
    return v->isInst() && !v->type().isVoid();
}

// Live-in and live-out sets of each block, by value id (f renumbered).
struct Liveness {
    std::vector<Bits> in, out;      // by block position in f's layout
    std::vector<int> pos;           // by block id: its position
};

Liveness liveness(const Function &f) {
    Liveness l;
    const std::size_t n = f.numBlocks(), words = (static_cast<std::size_t>(f.maxId()) + 64) / 64;
    l.in.assign(n, Bits(words, 0));
    l.out.assign(n, Bits(words, 0));
    l.pos.assign(static_cast<std::size_t>(f.maxBlockId()) + 1, -1);
    for (std::size_t k = 0; k < n; k++) l.pos[static_cast<std::size_t>(f.block(k)->id())] = static_cast<int>(k);
    // what each block uses before defining (phis' uses are the predecessors'), and defines
    std::vector<Bits> use(n, Bits(words, 0)), def(n, Bits(words, 0));
    for (std::size_t k = 0; k < n; k++) {
        Block *b = f.block(k);
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (!i->isPhi())
                for (Value *v : i->ops())
                    if (isRegValue(v) && !test(def[k], v->id())) setBit(use[k], v->id());
            if (isRegValue(i)) setBit(def[k], i->id());
        }
    }
    for (bool again = true; again;) {
        again = false;
        for (std::size_t k = n; k-- > 0;) {
            Block *b = f.block(k);
            Bits out(words, 0);
            if (Inst *t = b->terminator())
                for (Block *s : t->targets()) {
                    const std::size_t si = static_cast<std::size_t>(l.pos[static_cast<std::size_t>(s->id())]);
                    for (std::size_t w = 0; w < words; w++) out[w] |= l.in[si][w];
                    const int pi = s->predIndex(b);
                    for (Inst *phi = s->first(); phi != nullptr && phi->isPhi(); phi = phi->next()) {
                        Value *v = phi->op(static_cast<unsigned>(pi));
                        if (isRegValue(v)) setBit(out, v->id());
                    }
                }
            Bits in(words, 0);
            for (std::size_t w = 0; w < words; w++) in[w] = use[k][w] | (out[w] & ~def[k][w]);
            if (in != l.in[k] || out != l.out[k]) {
                l.in[k].swap(in);
                l.out[k].swap(out);
                again = true;
            }
        }
    }
    return l;
}

// A live range: the positions [from, to] (to the last use, or past a block's end for a value live out of it).
// Two ranges overlap when each begins before the other ends: a value whose last use is at p and one defined at p
// do not, and may share a register.
struct Range {
    int from, to;
};

typedef SmallVec<Range, 2> Ranges;

struct Interval {
    Ranges ranges;                  // sorted, disjoint: the value's life with its holes
    int value = -1;                 // the value id (one of the group's)
    RegClass cls = RegClass::Int;
    bool pair = false;
    std::uint64_t forbidden = 0;    // registers it may not have (clobbered while it is live)
    int reg = -1;
    double weight = 0;              // uses and definitions, each 10^(loop depth, at most 8): the lightest is spilled
    SmallVec<int, 2> hints;         // groups whose register it would like: a copy's source's, a copy's target's
    int preferred = -1;             // the generator's wish (TargetInfo::preferredRegister) for a result
    int start() const { return ranges.front().from; }
    int end() const { return ranges.back().to; }
    bool covers(int p) const {
        for (const Range &r : ranges)
            if (r.from <= p && p <= r.to) return true;
        return false;
    }
    bool across(int p) const {      // live before p and after it
        for (const Range &r : ranges)
            if (r.from < p && p < r.to) return true;
        return false;
    }
};

void addRange(Ranges &rs, int from, int to) {
    rs.push_back(Range{ from, to });
}

// sorted and merged: ranges that overlap or touch become one
void normalizeRanges(Ranges &rs) {
    std::sort(rs.begin(), rs.end(), [](const Range &a, const Range &b) { return a.from < b.from; });
    Ranges out;
    for (const Range &r : rs) {
        if (!out.empty() && r.from <= out.back().to) out.back().to = std::max(out.back().to, r.to);
        else out.push_back(r);
    }
    rs.swap(out);
}

bool overlap(const Interval &a, const Interval &b) {
    std::size_t i = 0, j = 0;
    while (i < a.ranges.size() && j < b.ranges.size()) {
        const Range &x = a.ranges[i], &y = b.ranges[j];
        if (x.from < y.to && y.from < x.to) return true;
        // a range of one position (a value defined and never used) inside the other's
        if (x.from == x.to && y.from < x.from && x.from < y.to) return true;
        if (y.from == y.to && x.from < y.from && y.from < x.to) return true;
        if (x.to < y.to) i++; else j++;
    }
    return false;
}

int findSet(std::vector<int> &parent, int x) {
    while (parent[static_cast<std::size_t>(x)] != x) {
        parent[static_cast<std::size_t>(x)] = parent[static_cast<std::size_t>(parent[static_cast<std::size_t>(x)])];
        x = parent[static_cast<std::size_t>(x)];
    }
    return x;
}

} // namespace

namespace {
Allocation allocate(Function &f, const TargetInfo &t, const std::vector<std::pair<Inst *, Value *> > *shared);
}

Allocation allocateRegisters(Function &f, const TargetInfo &t) { return allocate(f, t, nullptr); }

int splitSpilled(Function &f, const TargetInfo &t, Allocation &a) {
    std::vector<std::pair<Inst *, Value *> > made;       // (copy, the spilled value it reads)
    struct Seen {
        Value *v;
        Inst *first;
        SmallVec<Use, 4> uses;
    };
    std::vector<Seen> seen;
    std::vector<int> at(a.reg.size(), -1);               // by value id: its entry in seen, this stretch
    auto spilled = [&](const Value *v) {
        if (!isRegValue(v)) return false;
        const std::size_t id = static_cast<std::size_t>(v->id());
        return id < a.reg.size() && a.reg[id] == -1;
    };
    auto close = [&]() {
        for (Seen &s : seen) {
            at[static_cast<std::size_t>(s.v->id())] = -1;
            if (s.uses.size() < 2) continue;
            Inst *c = f.newInst(Op::Copy, s.v->type());
            c->addOp(s.v);
            s.first->parent()->insertBefore(c, s.first);
            for (const Use &u : s.uses) u.user->setOp(u.index, c);
            made.push_back(std::make_pair(c, s.v));
        }
        seen.clear();
    };
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        for (Inst *i = f.block(k)->first(); i != nullptr; i = i->next()) {
            if (i->isPhi()) continue;
            const Op op = i->op();
            if (op == Op::Call || op == Op::MemCpy || op == Op::MemSet) close();     // a stretch ends at a call
            for (unsigned n = 0; n < i->numOps(); n++) {
                Value *v = i->op(n);
                if (!spilled(v)) continue;
                int &e = at[static_cast<std::size_t>(v->id())];
                if (e < 0) {
                    e = static_cast<int>(seen.size());
                    seen.push_back(Seen{ v, i, SmallVec<Use, 4>() });
                }
                seen[static_cast<std::size_t>(e)].uses.push_back(Use{ i, n });
            }
        }
        close();
    }
    if (made.empty()) return 0;
    a = allocate(f, t, &made);
    return static_cast<int>(made.size());
}

namespace {

Allocation allocate(Function &f, const TargetInfo &t, const std::vector<std::pair<Inst *, Value *> > *shared) {
    f.renumber();
    const std::size_t nv = static_cast<std::size_t>(f.maxId());
    Allocation a;
    a.reg.assign(nv, -2);
    a.spill.assign(nv, -1);
    Liveness l = liveness(f);
    const std::vector<PhysReg> &regs = t.registers();

    // positions: two per instruction, from 2; a block from just before its first to just past its last
    std::vector<int> at(nv, -1);
    std::vector<int> bStart(f.numBlocks()), bEnd(f.numBlocks());
    std::vector<std::pair<int, std::uint64_t> > clobbers;    // (position, registers)
    std::vector<const Value *> byId(nv, nullptr);
    int p = 2;
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        bStart[k] = p - 1;
        for (Inst *i = f.block(k)->first(); i != nullptr; i = i->next()) {
            at[static_cast<std::size_t>(i->id())] = p;
            byId[static_cast<std::size_t>(i->id())] = i;
            std::vector<int> c;
            t.clobbers(*i, c);
            if (!c.empty()) {
                std::uint64_t m = 0;
                for (int r : c) if (r >= 0 && r < 64) m |= std::uint64_t(1) << r;
                clobbers.push_back(std::make_pair(p, m));
            }
            p += 2;
        }
        bEnd[k] = p - 1;
    }
    for (Arg *x : f.args()) { at[static_cast<std::size_t>(x->id())] = 0; byId[static_cast<std::size_t>(x->id())] = x; }

    // each value's ranges, block by block from the end: live out to the end, a use back to the block's start or
    // the definition
    std::vector<Ranges> ranges(nv);
    std::vector<int> open(nv, -1);          // while walking a block backwards: where the value's range ends
    std::vector<int> touched;
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        Block *b = f.block(k);
        touched.clear();
        for (std::size_t w = 0; w < l.out[k].size(); w++)
            for (std::uint64_t m = l.out[k][w]; m != 0; m &= m - 1) {
                int bit = 0;
                while (((m >> bit) & 1u) == 0) bit++;
                const int v = static_cast<int>(w * 64 + static_cast<std::size_t>(bit));
                open[static_cast<std::size_t>(v)] = bEnd[k];
                touched.push_back(v);
            }
        for (Inst *i = b->last(); i != nullptr; i = i->prev()) {
            const int q = at[static_cast<std::size_t>(i->id())];
            if (isRegValue(i)) {
                const std::size_t v = static_cast<std::size_t>(i->id());
                const int from = i->isPhi() ? bStart[k] + 1 : q;
                addRange(ranges[v], from, open[v] >= 0 ? open[v] : from);
                open[v] = -1;
            }
            if (i->isPhi()) continue;
            for (Value *v : i->ops())
                if (isRegValue(v) && open[static_cast<std::size_t>(v->id())] < 0) {
                    open[static_cast<std::size_t>(v->id())] = q;
                    touched.push_back(v->id());
                }
        }
        // what is still open was live into the block (or is an argument, from 0)
        for (int v : touched)
            if (open[static_cast<std::size_t>(v)] >= 0) {
                const bool arg = byId[static_cast<std::size_t>(v)] != nullptr && byId[static_cast<std::size_t>(v)]->isArg();
                addRange(ranges[static_cast<std::size_t>(v)], arg && k == 0 ? 0 : bStart[k], open[static_cast<std::size_t>(v)]);
                open[static_cast<std::size_t>(v)] = -1;
            }
    }
    for (Arg *x : f.args())
        if (ranges[static_cast<std::size_t>(x->id())].empty()) addRange(ranges[static_cast<std::size_t>(x->id())], 0, 0);
        else addRange(ranges[static_cast<std::size_t>(x->id())], 0, 1);      // from the entry, where it arrives

    // a phi with its operands: one group, its ranges the members' together
    std::vector<int> parent(nv);
    std::iota(parent.begin(), parent.end(), 0);
    for (std::size_t k = 0; k < f.numBlocks(); k++)
        for (Inst *phi = f.block(k)->first(); phi != nullptr && phi->isPhi(); phi = phi->next())
            for (Value *v : phi->ops())
                if (isRegValue(v)) parent[static_cast<std::size_t>(findSet(parent, v->id()))] = findSet(parent, phi->id());
    std::vector<int> group(nv, -1);
    std::vector<Interval> iv;
    for (std::size_t v = 0; v < nv; v++) {
        if (byId[v] == nullptr || !isRegValue(byId[v]) || ranges[v].empty()) continue;
        const int r = findSet(parent, static_cast<int>(v));
        if (group[static_cast<std::size_t>(r)] < 0) {
            group[static_cast<std::size_t>(r)] = static_cast<int>(iv.size());
            Interval n;
            n.value = static_cast<int>(v);
            n.cls = t.regClass(byId[v]->type());
            n.pair = t.needsPair(byId[v]->type());
            iv.push_back(n);
        }
        Interval &g = iv[static_cast<std::size_t>(group[static_cast<std::size_t>(r)])];
        for (const Range &r : ranges[v]) g.ranges.push_back(r);
        group[v] = group[static_cast<std::size_t>(r)];
    }
    for (Interval &g : iv) normalizeRanges(g.ranges);

    // the weights: each block's loop depth from the natural loops of its back edges
    std::vector<int> depth(f.numBlocks(), 0);
    // a loop has a back edge, which goes to a block laid out no later than its source: without one, no dominators
    bool backward = false;
    for (std::size_t k = 0; k < f.numBlocks() && !backward; k++)
        if (Inst *term = f.block(k)->terminator())
            for (Block *h : term->targets())
                if (l.pos[static_cast<std::size_t>(h->id())] <= static_cast<int>(k)) backward = true;
    if (backward) {
        DomTree dom(f);
        for (std::size_t k = 0; k < f.numBlocks(); k++) {
            Block *b = f.block(k);
            Inst *term = b->terminator();
            if (term == nullptr) continue;
            for (Block *h : term->targets()) {
                if (!dom.dominates(h, b)) continue;
                std::vector<char> in(f.numBlocks(), 0);
                std::vector<Block *> work(1, b);
                in[static_cast<std::size_t>(l.pos[static_cast<std::size_t>(h->id())])] = 1;
                while (!work.empty()) {
                    Block *x = work.back();
                    work.pop_back();
                    const std::size_t xi = static_cast<std::size_t>(l.pos[static_cast<std::size_t>(x->id())]);
                    if (in[xi]) continue;
                    in[xi] = 1;
                    for (Block *q : x->preds()) work.push_back(q);
                }
                for (std::size_t j = 0; j < in.size(); j++) depth[j] += in[j];
            }
        }
    }
    auto scale = [&](std::size_t blockPos) {
        double w = 1.0;
        for (int d = std::min(depth[blockPos], 8); d > 0; d--) w *= 10.0;
        return w;
    };
    for (std::size_t k = 0; k < f.numBlocks(); k++)
        for (Inst *i = f.block(k)->first(); i != nullptr; i = i->next()) {
            const double w = scale(k);
            if (isRegValue(i) && group[static_cast<std::size_t>(i->id())] >= 0) {
                const int gi = group[static_cast<std::size_t>(i->id())];
                Interval &g = iv[static_cast<std::size_t>(gi)];
                g.weight += w;
                if (i->op() == Op::Copy && isRegValue(i->op(0)) && group[static_cast<std::size_t>(i->op(0)->id())] >= 0) {
                    const int si = group[static_cast<std::size_t>(i->op(0)->id())];
                    g.hints.push_back(si);
                    iv[static_cast<std::size_t>(si)].hints.push_back(gi);
                }
                int pr = t.preferredRegister(*i, -1);
                if (pr < 0 && i->op() == Op::Call) pr = t.returnRegister(i->type());
                if (pr >= 0 && g.preferred < 0) g.preferred = pr;
            }
            for (Value *v : i->ops())
                if (isRegValue(v) && group[static_cast<std::size_t>(v->id())] >= 0)
                    iv[static_cast<std::size_t>(group[static_cast<std::size_t>(v->id())])].weight += w;
            // the calling convention's places, as hints: a call's arguments where the call wants them, a returned
            // value in the return register (the generator's own wish for an operand first)
            auto wish = [&](Value *v, int r) {
                if (r < 0 || !isRegValue(v) || group[static_cast<std::size_t>(v->id())] < 0) return;
                Interval &g = iv[static_cast<std::size_t>(group[static_cast<std::size_t>(v->id())])];
                if (g.preferred < 0) g.preferred = r;
            };
            if (i->op() == Op::Call) {
                for (unsigned k = i->firstArg(); k < i->numOps(); k++) {
                    const int pr = t.preferredRegister(*i, static_cast<int>(k));
                    wish(i->op(k), pr >= 0 ? pr : t.callArgumentRegister(*i, k - i->firstArg()));
                }
            } else if (i->op() == Op::Ret && i->numOps() == 1) {
                const int pr = t.preferredRegister(*i, 0);
                wish(i->op(0), pr >= 0 ? pr : t.returnRegister(i->op(0)->type()));
            }
        }
    // an argument where it arrives
    for (std::size_t k = 0; k < f.args().size(); k++) {
        Arg *x = f.args()[k];
        const int gi = group[static_cast<std::size_t>(x->id())];
        if (gi < 0) continue;
        const int r = t.argumentRegister(f, static_cast<unsigned>(k));
        if (r >= 0) iv[static_cast<std::size_t>(gi)].preferred = r;
    }
    // registers clobbered while an interval is live across them
    for (Interval &g : iv)
        for (const std::pair<int, std::uint64_t> &c : clobbers)
            if (c.first > g.start() && c.first < g.end() && g.across(c.first)) g.forbidden |= c.second;

    // the scan (linear scan over ranges with holes, without splitting): an interval takes a register no interval
    // holding it overlaps; when none is left, the lightest of those in the way and itself is spilled
    std::vector<std::size_t> order(iv.size());
    std::iota(order.begin(), order.end(), std::size_t(0));
    std::stable_sort(order.begin(), order.end(), [&](std::size_t x, std::size_t y) { return iv[x].start() < iv[y].start(); });
    std::vector<std::vector<std::size_t> > holders(regs.size());     // the intervals given each register, not ended
    auto fits = [&](const Interval &g, int r) {
        const PhysReg &pr = regs[static_cast<std::size_t>(r)];
        if (!pr.allocatable || pr.cls != g.cls || (r < 64 && ((g.forbidden >> r) & 1u))) return false;
        if (g.pair) {
            const int h = pr.pairHigh;
            if (h < 0 || !regs[static_cast<std::size_t>(h)].allocatable || (h < 64 && ((g.forbidden >> h) & 1u))) return false;
        }
        return true;
    };
    // the registers g would occupy with r
    auto parts = [&](const Interval &g, int r, int out[2]) {
        out[0] = r;
        out[1] = g.pair ? regs[static_cast<std::size_t>(r)].pairHigh : -1;
    };
    // the intervals in g's way on r, and their weight
    auto blockers = [&](const Interval &g, int r, std::vector<std::size_t> &in, double &w) {
        in.clear();
        w = 0;
        int ps[2];
        parts(g, r, ps);
        for (int h : ps) {
            if (h < 0) continue;
            for (std::size_t o : holders[static_cast<std::size_t>(h)])
                if (overlap(iv[o], g) && std::find(in.begin(), in.end(), o) == in.end()) {
                    in.push_back(o);
                    w += iv[o].weight;
                }
        }
    };
    auto give = [&](std::size_t gi, int r) {
        int ps[2];
        parts(iv[gi], r, ps);
        for (int h : ps) if (h >= 0) holders[static_cast<std::size_t>(h)].push_back(gi);
        iv[gi].reg = r;
    };
    auto takeBack = [&](std::size_t gi) {
        for (std::vector<std::size_t> &hs : holders) hs.erase(std::remove(hs.begin(), hs.end(), gi), hs.end());
        iv[gi].reg = -1;
    };
    std::vector<std::size_t> in;
    for (std::size_t gi : order) {
        Interval &g = iv[gi];
        // intervals that ended before g begins are let go
        for (std::vector<std::size_t> &hs : holders)
            hs.erase(std::remove_if(hs.begin(), hs.end(), [&](std::size_t o) { return iv[o].end() <= g.start(); }), hs.end());
        int pick = -1;
        double w;
        auto freeFor = [&](int r) { blockers(g, r, in, w); return in.empty(); };
        // a copy's partner's register, then the generator's wish, then the caller-saved, then the callee-saved
        for (int h : g.hints) {
            const int r = iv[static_cast<std::size_t>(h)].reg;
            if (r >= 0 && fits(g, r) && freeFor(r)) { pick = r; break; }
        }
        if (pick < 0 && g.preferred >= 0 && g.preferred < static_cast<int>(regs.size()) && fits(g, g.preferred) &&
            freeFor(g.preferred))
            pick = g.preferred;
        // a copy's partner still to come that lives across a call g does not (a loop's phi and the copy of it that
        // lives across the call in the body, the increment back in the phi's group): a register the partner may have
        // too, so the partner's hint finds it and the whole web keeps one callee-saved register - not a caller-saved
        // one copied into a callee-saved one every turn
        for (std::size_t k = 0; k < g.hints.size() && pick < 0; k++) {
            const Interval &h = iv[static_cast<std::size_t>(g.hints[k])];
            if (h.reg >= 0 || h.start() < g.start() || (h.forbidden & ~g.forbidden) == 0) continue;
            for (std::size_t r = 0; r < regs.size(); r++)
                if (regs[r].calleeSaved && fits(g, static_cast<int>(r)) && fits(h, static_cast<int>(r)) &&
                    freeFor(static_cast<int>(r))) {
                    pick = static_cast<int>(r);
                    break;
                }
        }
        for (int pass = 0; pass < 2 && pick < 0; pass++)
            for (std::size_t r = 0; r < regs.size(); r++)
                if (regs[r].calleeSaved == (pass == 1) && fits(g, static_cast<int>(r)) && freeFor(static_cast<int>(r))) {
                    pick = static_cast<int>(r);
                    break;
                }
        if (pick < 0) {
            // the register whose intervals in the way weigh least, if they weigh less than g
            int best = -1;
            double bestW = 0;
            for (std::size_t r = 0; r < regs.size(); r++) {
                if (!fits(g, static_cast<int>(r))) continue;
                blockers(g, static_cast<int>(r), in, w);
                bool movable = true;
                for (std::size_t o : in) movable = movable && iv[o].pair == g.pair;
                if (movable && (best < 0 || w < bestW)) { best = static_cast<int>(r); bestW = w; }
            }
            if (best >= 0 && bestW < g.weight) {
                blockers(g, best, in, w);
                std::vector<std::size_t> out = in;
                for (std::size_t o : out) takeBack(o);
                pick = best;
            }
        }
        if (pick >= 0) give(gi, pick);
    }
    // the results by value
    std::vector<int> slotOf(iv.size(), -1);
    for (std::size_t v = 0; v < nv; v++) {
        if (group[v] < 0) continue;
        const std::size_t gi = static_cast<std::size_t>(group[v]);
        a.reg[v] = iv[gi].reg;
        if (iv[gi].reg < 0) {
            if (slotOf[gi] < 0) slotOf[gi] = a.spillSlots++;
            a.spill[v] = slotOf[gi];
        } else {
            int ps[2];
            parts(iv[gi], iv[gi].reg, ps);
            for (int h : ps)
                if (h >= 0 && regs[static_cast<std::size_t>(h)].calleeSaved &&
                    std::find(a.calleeSaved.begin(), a.calleeSaved.end(), h) == a.calleeSaved.end())
                    a.calleeSaved.push_back(h);
        }
    }
    // a split's copy spilled in turn: its source's slot (it holds the same value, and no other member of the
    // source's group is defined while the copy lives, as none was while the source did)
    if (shared != nullptr)
        for (const std::pair<Inst *, Value *> &s : *shared) {
            const std::size_t c = static_cast<std::size_t>(s.first->id()), v = static_cast<std::size_t>(s.second->id());
            if (a.reg[c] == -1 && a.reg[v] == -1) a.spill[c] = a.spill[v];
        }
    return a;
}

} // namespace

bool checkAllocation(const Function &f, const TargetInfo &t, const Allocation &a, std::string *why) {
    const std::vector<PhysReg> &regs = t.registers();
    Liveness l = liveness(f);
    auto fault = [&](const std::string &s) { if (why != nullptr) *why = f.name() + ": " + s; return false; };
    auto regsOf = [&](const Value *v, int out[2]) {
        out[0] = out[1] = -1;
        const int r = a.reg[static_cast<std::size_t>(v->id())];
        if (r < 0) return;
        out[0] = r;
        if (t.needsPair(v->type())) out[1] = regs[static_cast<std::size_t>(r)].pairHigh;
    };
    // every value in a register of its class; a phi's operands with it
    for (std::size_t k = 0; k < f.numBlocks(); k++)
        for (Inst *i = f.block(k)->first(); i != nullptr; i = i->next()) {
            if (!isRegValue(i)) continue;
            const int r = a.reg[static_cast<std::size_t>(i->id())];
            if (r >= 0 && regs[static_cast<std::size_t>(r)].cls != t.regClass(i->type()))
                return fault(valueName(i) + " in " + regs[static_cast<std::size_t>(r)].name + ", of the other class");
            if (i->isPhi())
                for (Value *v : i->ops())
                    if (isRegValue(v) && (a.reg[static_cast<std::size_t>(v->id())] != r ||
                                          (r < 0 && a.spill[static_cast<std::size_t>(v->id())] != a.spill[static_cast<std::size_t>(i->id())])))
                        return fault("phi " + valueName(i) + " and its operand " + valueName(v) + " in different places");
        }
    // walking each block backwards: the live values in distinct registers, none across a clobber of its own
    std::vector<int> holder(regs.size(), -1);
    std::vector<const Value *> byId(static_cast<std::size_t>(f.maxId()) + 1, nullptr);
    for (Arg *x : f.args()) byId[static_cast<std::size_t>(x->id())] = x;
    for (std::size_t j = 0; j < f.numBlocks(); j++)
        for (Inst *i = f.block(j)->first(); i != nullptr; i = i->next()) byId[static_cast<std::size_t>(i->id())] = i;
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        Block *b = f.block(k);
        std::vector<const Value *> live;
        for (std::size_t w = 0; w < l.out[k].size(); w++)
            for (std::uint64_t m = l.out[k][w]; m != 0; m &= m - 1) {
                int bit = 0;
                while (((m >> bit) & 1u) == 0) bit++;
                live.push_back(byId[w * 64 + static_cast<std::size_t>(bit)]);
            }
        auto distinct = [&](const char *where) {
            std::fill(holder.begin(), holder.end(), -1);
            for (const Value *v : live) {
                int r[2];
                regsOf(v, r);
                for (int h : r) {
                    if (h < 0) continue;
                    if (holder[static_cast<std::size_t>(h)] >= 0 && holder[static_cast<std::size_t>(h)] != v->id())
                        return fault(std::string("two live values in ") + regs[static_cast<std::size_t>(h)].name + " " + where +
                                     " in b" + std::to_string(b->id()) + ": " + valueName(v) + " and %" +
                                     std::to_string(holder[static_cast<std::size_t>(h)]));
                    holder[static_cast<std::size_t>(h)] = v->id();
                }
            }
            return true;
        };
        if (!distinct("at the end")) return false;
        for (Inst *i = b->last(); i != nullptr; i = i->prev()) {
            live.erase(std::remove(live.begin(), live.end(), static_cast<const Value *>(i)), live.end());
            std::vector<int> c;
            t.clobbers(*i, c);
            for (const Value *v : live) {
                int r[2];
                regsOf(v, r);
                for (int h : r)
                    if (h >= 0 && std::find(c.begin(), c.end(), h) != c.end())
                        return fault(valueName(v) + " in " + regs[static_cast<std::size_t>(h)].name + " across " + opName(i->op()) +
                                     ", which clobbers it");
            }
            if (!i->isPhi())
                for (Value *v : i->ops())
                    if (isRegValue(v) && std::find(live.begin(), live.end(), v) == live.end()) live.push_back(v);
            if (!distinct("before an instruction")) return false;
        }
    }
    return true;
}

} // namespace ir
