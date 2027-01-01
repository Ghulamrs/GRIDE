// **A global a loop keeps reading and writing stays in a register while the loop runs** (-O2): read once before it, written
// once on each way out. Only where nothing else in the loop may touch its bytes - no call, no access that may meet it -
// and where every turn that leaves has written it, so that no store is made the program does not make. The scheme is
// GCC's store motion and LLVM's scalar promotion in LICM; the code is the project's own. Where a turn may leave before
// it writes, the stores stay and what the loop reads back is the register.

#include "Loops.h"

#include "../Pipeline.h"
#include "../analysis/Alias.h"
#include "../analysis/Dom.h"
#include "../scalar/Passes.h"

#include <algorithm>
#include <unordered_map>

namespace ir {

namespace {

bool ofCell(const Inst *i, const Inst *cell) {
    return (i->op() == Op::Load || i->op() == Op::Store) && i->op(0) == cell->op(0) && i->imm == cell->imm && i->memType == cell->memType;
}

// Whether each way out of the loop comes after a store to the cell, whatever way the turn took.
bool writtenOnTheWayOut(const Loop &l, const Inst *cell) {
    std::unordered_map<const Block *, char> out;
    for (Block *b : l.blocks()) out[b] = 1;
    for (bool again = true; again;) {
        again = false;
        for (Block *b : l.blocks()) {
            char done = b == l.header() ? 0 : 1;
            for (Block *p : b->preds()) if (b != l.header() && l.contains(p) && out[p] == 0) done = 0;
            for (Inst *i = b->first(); i != nullptr && !done; i = i->next()) if (i->op() == Op::Store && ofCell(i, cell)) done = 1;
            if (done != out[b]) { out[b] = done; again = true; }
        }
    }
    for (const std::pair<Block *, unsigned> &e : l.exitEdges()) if (out[e.first] == 0) return false;
    return true;
}

bool promoteOne(Function &f, const Loop &l) {
    Block *ph = l.preheader();
    if (ph == nullptr) return false;
    const std::vector<std::pair<Block *, unsigned> > exits = l.exitEdges();
    if (exits.empty() || exits.size() > 6) return false;
    std::vector<Inst *> memory;
    std::vector<const Inst *> cells;
    for (Block *b : l.blocks())
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->op() == Op::Call) return false;
            if (!i->readsMemory() && !i->writesMemory()) continue;
            memory.push_back(i);
            if (i->op() != Op::Store || !i->op(0)->isGlobal() || i->memType.isVector()) continue;
            bool have = false;
            for (const Inst *c : cells) have = have || ofCell(i, c);
            if (!have) cells.push_back(i);
        }
    if (cells.empty()) return false;
    const AliasInfo ai(f);
    for (const Inst *c : cells) {
        const MemRef at = ai.access(c);
        bool alone = true;
        for (Inst *i : memory) {
            if (ofCell(i, c)) continue;
            if (i->op() == Op::Load || i->op() == Op::Store) alone = !ai.mayAlias(ai.access(i), at);
            else if (i->op() == Op::MemSet) alone = !ai.mayWrite(i, at);
            else alone = false;
            if (!alone) break;
        }
        if (!alone) continue;
        std::vector<Inst *> own;
        for (Inst *i : memory) if (ofCell(i, c)) own.push_back(i);
        const bool stays = !writtenOnTheWayOut(l, c);
        if (stays && std::find_if(own.begin(), own.end(), [](const Inst *i) { return i->op() == Op::Load; }) == own.end()) continue;
        Value *const global = c->op(0);
        const std::int64_t imm = c->imm;
        const Type t = c->memType;
        const int size = t.bytes(f.module()->ptrBits());
        Slot *s = f.newSlot(size, size);
        auto load = [&](Value *from, std::int64_t off, Inst *before) {
            Inst *i = f.newInst(Op::Load, t);
            i->addOp(from);
            i->imm = off;
            i->memType = t;
            before->parent()->insertBefore(i, before);
            return i;
        };
        auto store = [&](Value *v, Value *to, std::int64_t off, Inst *before) {
            Inst *i = f.newInst(Op::Store, voidTy());
            i->addOp(to);
            i->addOp(v);
            i->imm = off;
            i->memType = t;
            before->parent()->insertBefore(i, before);
        };
        store(load(global, imm, ph->terminator()), s, 0, ph->terminator());
        for (Inst *i : own) {
            if (stays && i->op() == Op::Store) { store(i->op(1), s, 0, i); continue; }
            i->setOp(0, s);
            i->imm = 0;
        }
        if (stays) return true;
        std::vector<Block *> ways;
        for (const std::pair<Block *, unsigned> &e : exits) {
            Block *to = e.first->terminator()->target(e.second);
            if (std::find(ways.begin(), ways.end(), to) == ways.end()) ways.push_back(to);
        }
        for (Block *to : ways) {
            std::vector<unsigned> which;
            for (unsigned k = 0; k < to->numPreds(); k++) if (l.contains(to->preds()[k])) which.push_back(k);
            Block *n = splitPredecessors(f, to, which, l.blocks().back());
            store(load(s, 0, n->terminator()), global, imm, n->terminator());
        }
        return true;
    }
    return false;
}

bool promote(Function &f, PassContext &cx) {
    bool changed = formLoops(f), any = false;
    for (int round = 0; round < 64; round++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        bool did = false;
        for (Loop *l : li.postOrder())
            if (promoteOne(f, *l)) { did = true; break; }
        if (!did) break;
        any = true;
        formLoops(f);
    }
    if (any) {
        splitObjects(f, cx);
        formLoops(f);
    }
    return changed || any;
}

RegisterPass regPromote("promote", Stage::Loop, 2, promote, 28);

} // namespace

} // namespace ir
