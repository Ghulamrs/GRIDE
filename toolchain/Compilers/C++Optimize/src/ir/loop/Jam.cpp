// **Unroll-and-jam** ("jam", -O2, when the target unrolls for a pipeliner - the C6747): an outer loop around one
// inner one-block loop - matmul's j loop around its k loop - is unrolled by U and its U inner loops fused into one,
// so that the inner loop carries U independent sums instead of one: s0 += a*b0, s1 += a*b1, each in its own source
// order (the floating-point results are the same bit for bit; nothing is reassociated). The pipeliner then overlaps
// U recurrences where it had one (the design's matmul on the C6747: the ADDDP latency per sum is shared by U sums).
// The scheme of LLVM's LoopUnrollAndJam (Callahan, Cocke and Kennedy's unroll-and-jam), much reduced; the code is
// the project's own.
//
// Taken: the outer loop is three blocks - a header that runs pure work or loads and jumps to the inner loop, the
// inner loop of one block that exits only at its end, the outer latch after it; the outer trip count is a constant
// that U divides; the inner loop's count does not depend on the outer one (its counter's start, step and bound come
// from outside both); nothing in the outer loop is a call; its stores are in the latch alone and no load in it may
// meet one of them (MemInfo); the outer counters step by pure arithmetic of their own.

#include "Scev.h"

#include "../Pipeline.h"
#include "../Target.h"
#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <unordered_set>

namespace ir {

namespace {

const int kJamBody = 48;            // the inner loop's instructions, before jamming

// v's computation from the outer loop's header phis by pure instructions of the loop (outside the inner loop)
bool pureChain(const Loop &o, const Loop &in, Value *v, int depth) {
    if (!o.defines(v)) return true;
    Inst *i = static_cast<Inst *>(v);
    if (i->isPhi()) return i->parent() == o.header();
    if (depth > 16 || in.contains(i->parent()) || !i->isPure()) return false;
    for (Value *x : i->ops())
        if (!pureChain(o, in, x, depth + 1)) return false;
    return true;
}

// the instructions of v's chain (down to the header's phis) copied to the end of at under m (m gains each copy)
Value *copyChain(Function &f, const Loop &o, Value *v, ValueMap &m, Block *at) {
    if (!o.defines(v)) return v;
    ValueMap::iterator it = m.find(v);
    if (it != m.end()) return it->second;
    Inst *i = static_cast<Inst *>(v);
    if (i->isPhi()) return v;               // a header phi the map does not name: copy 0's own
    for (Value *x : i->ops()) copyChain(f, o, x, m, at);
    Inst *c = cloneInst(f, i, m);
    at->insertBefore(c, at->terminator());
    m[i] = c;
    return c;
}

bool jamOne(Function &f, const LoopInfo &li, Loop &o, int u, const MemInfo &mi) {
    if (o.children().size() != 1 || o.blocks().size() != 3) return false;
    Loop &in = *o.children()[0];
    Block *oh = o.header(), *ib = in.header(), *ol = o.latch();
    if (ol == nullptr || o.preheader() == nullptr || o.latchExit() == nullptr) return false;
    if (in.blocks().size() != 1 || in.latch() != ib || in.preheader() != oh || in.latchExit() != ol) return false;
    if (ol->numPreds() != 1 || !ol->phis().empty() || ib->size() > static_cast<std::size_t>(kJamBody)) return false;
    // the outer count: a constant U divides
    const std::int64_t outer = constantTripCount(f, o, 4096);
    if (outer < u || outer % u != 0) return false;
    // the inner count the same on every outer turn
    ExitTest it;
    if (!findExitTest(in, &it) || o.defines(it.iv.init) || o.defines(it.iv.step) || o.defines(it.bound)) return false;
    // memory: no call; stores in the latch only; no load meets a store
    std::vector<Inst *> loads, stores;
    for (Block *b : o.blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->op() == Op::Call || i->op() == Op::MemCpy || i->op() == Op::MemSet) return false;
            if (i->op() == Op::Store) {
                if (b != ol) return false;
                stores.push_back(i);
            } else if (i->op() == Op::Load) {
                loads.push_back(i);
            } else if (i->hasSideEffects() && !i->isTerminator()) {
                return false;
            } else if (i->mayTrap()) {
                return false;
            }
        }
    for (Inst *l : loads)
        for (Inst *s : stores)
            if (mi.mayAlias(l, s)) return false;
    // the outer counters' next values computed from themselves alone
    const unsigned oli = static_cast<unsigned>(oh->predIndex(ol));
    std::vector<Inst *> ophis = oh->phis();
    for (Inst *phi : ophis)
        if (!pureChain(o, in, phi->op(oli), 0)) return false;
    (void)li;

    const unsigned ipi = static_cast<unsigned>(ib->predIndex(oh)), ili = static_cast<unsigned>(ib->predIndex(ib));
    std::vector<Inst *> iphis = ib->phis();
    std::vector<Inst *> pre, body, post;
    for (Inst *i = oh->firstNonPhi(); i != oh->terminator(); i = i->next()) pre.push_back(i);
    for (Inst *i = ib->firstNonPhi(); i != ib->terminator(); i = i->next()) body.push_back(i);
    for (Inst *i = ol->first(); i != ol->terminator(); i = i->next()) post.push_back(i);
    // the values outside the loop that the loop's instructions give, found before anything is copied
    std::unordered_set<const Block *> inside(o.blocks().begin(), o.blocks().end());
    struct Out { Inst *user; unsigned index; Inst *def; };
    std::vector<Out> outs;
    for (Block *b : o.blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            for (const Use &us : i->uses())
                if (inside.count(us.user->parent()) == 0) outs.push_back(Out{ us.user, us.index, i });

    // copy c of the outer turn: its counters from copy c-1's next values, its header work, its inner phis
    std::vector<ValueMap> maps(1);
    for (int c = 1; c < u; c++) {
        ValueMap step;            // copy c-1's next values, computed in the header
        const ValueMap &prev = maps[c - 1];
        ValueMap m;
        for (Inst *phi : ophis) {
            step = prev;
            m[phi] = copyChain(f, o, phi->op(oli), step, oh);
        }
        for (Inst *i : pre) {
            Inst *x = cloneInst(f, i, m);
            oh->insertBefore(x, oh->terminator());
            m[i] = x;
        }
        for (Inst *phi : iphis) {
            Inst *x = f.newInst(Op::Phi, phi->type());
            ib->insertBefore(x, ib->firstNonPhi());
            m[phi] = x;
        }
        maps.push_back(m);
    }
    // the inner bodies one after the other in the inner block; copy 0's test decides (all copies turn as often)
    Inst *iterm = ib->terminator();
    for (int c = 1; c < u; c++) {
        ValueMap &m = maps[c];
        for (Inst *i : body) {
            Inst *x = cloneInst(f, i, m);
            ib->insertBefore(x, iterm);
            m[i] = x;
        }
        for (Inst *phi : iphis) {
            Inst *x = static_cast<Inst *>(m[phi]);
            for (Block *p : ib->preds()) {
                x->addOp(p == oh ? mapped(m, phi->op(ipi)) : mapped(m, phi->op(ili)));
            }
        }
    }
    // the latch's work for each copy, then the last copy's next values and test
    Inst *oterm = ol->terminator();
    for (int c = 1; c < u; c++) {
        ValueMap &m = maps[c];
        for (Inst *i : post) {
            Inst *x = cloneInst(f, i, m);
            ol->insertBefore(x, oterm);
            m[i] = x;
        }
    }
    const ValueMap &last = maps[u - 1];
    // copy U-1's next values are the counters' values on the next outer turn
    for (Inst *phi : ophis) phi->setOp(oli, mapped(last, phi->op(oli)));
    oterm->setOp(0, mapped(last, oterm->op(0)));
    for (const Out &x : outs) x.user->setOp(x.index, mapped(last, x.def));
    return true;
}

bool jamPass(Function &f, PassContext &cx) {
    if (!shapeForPipeliner(cx.target, cx.level)) return false;
    const int u = pipelinerUnrollFactor(cx.target);
    bool changed = formLoops(f);
    std::unordered_set<const Block *> done;
    for (int guard = 0; guard < 64; guard++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        MemInfo mi(f);
        bool did = false;
        for (Loop *l : li.postOrder()) {
            if (l->children().size() != 1 || done.count(l->header()) != 0) continue;
            done.insert(l->header());
            if (jamOne(f, li, *l, u, mi)) { did = true; break; }
        }
        if (!did) break;
        changed = true;
        formLoops(f);
    }
    return changed;
}

RegisterPass regJam("jam", Stage::Loop, 2, jamPass, 55);

} // namespace

} // namespace ir
