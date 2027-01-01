// **Loop-invariant code motion** (the design's pass 6, after rotation): an instruction whose operands all come from
// outside the loop moves to the preheader - an arithmetic one always (it cannot trap or touch memory, so computing
// it once before the loop is as good as computing it on each turn, or on none), a load when, besides, its block runs
// on every turn that ends (it dominates the latch and every block that leaves the loop) and nothing in the loop may
// write the bytes it reads (MemInfo's base-and-offset test; a call writes all but the private slots). Inner loops
// first, so that what leaves an inner loop can leave the outer one too. The scheme of LLVM's LICM and GCC's
// -fmove-loop-invariants (hoisting only; no sinking or scalar promotion yet); the code is the project's own.

#include "Loops.h"

#include "../Pipeline.h"
#include "../analysis/Dom.h"

namespace ir {

namespace {

bool hoistLoop(Loop *l, const DomTree &dom, const MemInfo &mi) {
    Block *ph = l->preheader();
    Block *latch = l->latch();
    if (ph == nullptr || latch == nullptr) return false;
    std::vector<Inst *> writes;
    for (Block *b : l->blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->writesMemory()) writes.push_back(i);
    const std::vector<std::pair<Block *, unsigned> > exits = l->exitEdges();
    auto everyTurn = [&](Block *b) {
        if (!dom.dominates(b, latch)) return false;
        for (const std::pair<Block *, unsigned> &e : exits)
            if (!dom.dominates(b, e.first)) return false;
        return true;
    };
    bool changed = false;
    for (Block *b : l->blocks()) {
        bool every = false, asked = false;
        for (Inst *i = b->firstNonPhi(); i != nullptr && !i->isTerminator();) {
            Inst *next = i->next();
            bool invariant = i->numOps() > 0;
            for (Value *v : i->ops())
                if (l->defines(v)) { invariant = false; break; }
            bool move = false;
            if (invariant && i->isPure()) {
                move = true;
            } else if (invariant && i->op() == Op::Load) {
                if (!asked) { every = everyTurn(b); asked = true; }
                if (every) {
                    move = true;
                    for (Inst *w : writes)
                        if (mi.mayClobber(w, i)) { move = false; break; }
                }
            }
            if (move) {
                b->unlink(i);
                ph->insertBefore(i, ph->terminator());
                changed = true;
            }
            i = next;
        }
    }
    return changed;
}

bool licm(Function &f, PassContext &cx) {
    (void)cx;
    bool changed = formLoops(f);
    DomTree dom(f);
    LoopInfo li(f, dom);
    if (li.empty()) return changed;
    MemInfo mi(f);
    for (Loop *l : li.postOrder())
        if (hoistLoop(l, dom, mi)) changed = true;
    return changed;
}

RegisterPass regLicm("licm", Stage::Loop, 1, licm, 30);

} // namespace

} // namespace ir
