// **SCCP** (the design's pass 2): sparse conditional constant propagation - each value starts unknown (top), edges
// start not executable; from the entry the executable blocks are evaluated, a value lowered to a constant or to
// overdefined (bottom), a branch on a constant marking only its one edge. A phi meets only the operands of the
// executable edges, so a constant that survives a loop, or a branch never taken, is found where folding one
// instruction at a time does not. Then the constants replace their values and the branches on them are left to
// SimplifyCfg. The scheme is Wegman and Zadeck's (GCC's ccp, LLVM's SCCP).

#include "Passes.h"


namespace ir {

namespace {

enum Level : std::uint8_t { Top, Const, Bottom };

struct Cell {
    Level level = Top;
    Value *value = nullptr;     // the constant, for Const
};

class Sccp {
public:
    explicit Sccp(Function &f) : f_(f), cells_(static_cast<std::size_t>(f.maxId()) + 1),
                                 blockLive_(static_cast<std::size_t>(f.maxBlockId()) + 1, 0),
                                 edgesInto_(static_cast<std::size_t>(f.maxBlockId()) + 1) {}
    bool run();

private:
    Function &f_;
    std::vector<Cell> cells_;
    std::vector<char> blockLive_;
    std::vector<SmallVec<Block *, 2> > edgesInto_;      // by block id: the predecessors whose edge is executable
    std::vector<Block *> blockWork_;
    std::vector<Inst *> work_;

    bool edgeLive(Block *from, Block *to) const {
        for (Block *p : edgesInto_[static_cast<std::size_t>(to->id())])
            if (p == from) return true;
        return false;
    }
    Cell get(Value *v) {
        if (v->isConst()) return Cell{ Const, v };
        if (v->isInst()) return cells_[static_cast<std::size_t>(v->id())];
        if (v->isUndef()) return Cell{ Top, nullptr };
        return Cell{ Bottom, nullptr };     // arguments, globals, slots
    }
    void set(Inst *i, Cell c) {
        Cell &old = cells_[static_cast<std::size_t>(i->id())];
        if (old.level == Bottom || (old.level == c.level && old.value == c.value)) return;
        if (old.level == Const && c.level == Const && old.value != c.value) c = Cell{ Bottom, nullptr };
        if (c.level < old.level) return;
        old = c;
        for (const Use &u : i->uses()) work_.push_back(u.user);
    }
    void markEdge(Block *from, Block *to) {
        if (edgeLive(from, to)) return;
        edgesInto_[static_cast<std::size_t>(to->id())].push_back(from);
        if (!blockLive_[static_cast<std::size_t>(to->id())]) {
            blockLive_[static_cast<std::size_t>(to->id())] = 1;
            blockWork_.push_back(to);
        } else {
            for (Inst *p = to->first(); p != nullptr && p->isPhi(); p = p->next()) work_.push_back(p);
        }
    }
    void visit(Inst *i);
};

void Sccp::visit(Inst *i) {
    if (i->parent() == nullptr || !blockLive_[static_cast<std::size_t>(i->parent()->id())]) return;
    Block *b = i->parent();
    const Op op = i->op();
    if (op == Op::Phi) {
        Cell c;
        for (unsigned k = 0; k < i->numOps(); k++) {
            if (!edgeLive(b->preds()[k], b)) continue;
            Cell o = get(i->op(k));
            if (o.level == Top) continue;
            if (o.level == Bottom || (c.level == Const && c.value != o.value)) { c = Cell{ Bottom, nullptr }; break; }
            c = o;
        }
        set(i, c);
        return;
    }
    if (op == Op::Br) { markEdge(b, i->target(0)); return; }
    if (op == Op::CondBr) {
        Cell c = get(i->op(0));
        if (c.level == Top) return;
        if (c.level == Const) markEdge(b, i->target(static_cast<ConstInt *>(c.value)->value() != 0 ? 0 : 1));
        else { markEdge(b, i->target(0)); markEdge(b, i->target(1)); }
        return;
    }
    if (op == Op::Enter) { for (Block *t : i->targets()) markEdge(b, t); return; }
    if (op == Op::Switch) {
        Cell c = get(i->op(0));
        if (c.level == Top) return;
        if (c.level == Const) {
            const int bits = i->op(0)->type().bits(f_.module()->ptrBits());
            Block *to = i->target(0);
            for (std::size_t k = 0; k < i->caseValues.size(); k++)
                if (normalize(i->caseValues[k], bits) == static_cast<ConstInt *>(c.value)->value()) { to = i->target(static_cast<unsigned>(k + 1)); break; }
            markEdge(b, to);
        } else {
            for (Block *t : i->targets()) markEdge(b, t);
        }
        return;
    }
    if (i->isTerminator() || i->type().isVoid()) return;
    if (op == Op::Load || op == Op::Call || i->readsMemory() || i->hasSideEffects() || i->type().isVector()) {
        set(i, Cell{ Bottom, nullptr });
        return;
    }
    SmallVec<Value *, 3> ops;
    bool top = false;
    for (Value *v : i->ops()) {
        Cell c = get(v);
        if (c.level == Bottom) {
            // a select on a known condition, or an and/mul with a known zero, is still constant
            ops.push_back(nullptr);
            continue;
        }
        if (c.level == Top) { top = true; ops.push_back(nullptr); continue; }
        ops.push_back(c.value);
    }
    if (op == Op::Select && ops[0] != nullptr) {
        Cell c = get(i->op(static_cast<ConstInt *>(ops[0])->value() != 0 ? 1 : 2));
        if (c.level != Top) set(i, c);
        return;
    }
    for (Value *v : ops)
        if (v == nullptr) { if (!top) set(i, Cell{ Bottom, nullptr }); return; }
    if (top) return;
    Value *k = foldConstant(f_, op, i->type(), i->pred(), ops);
    set(i, k != nullptr && k->isConst() ? Cell{ Const, k } : Cell{ Bottom, nullptr });
}

bool Sccp::run() {
    Block *e = f_.entry();
    if (e == nullptr) return false;
    blockLive_[static_cast<std::size_t>(e->id())] = 1;
    blockWork_.push_back(e);
    while (!blockWork_.empty() || !work_.empty()) {
        while (!work_.empty()) {
            Inst *i = work_.back();
            work_.pop_back();
            visit(i);
        }
        if (!blockWork_.empty()) {
            Block *b = blockWork_.back();
            blockWork_.pop_back();
            for (Inst *i = b->first(); i != nullptr; i = i->next()) visit(i);
        }
    }
    bool changed = false;
    for (std::size_t bk = 0; bk < f_.numBlocks(); bk++) {
        Block *b = f_.block(bk);
        if (!blockLive_[static_cast<std::size_t>(b->id())]) continue;
        for (Inst *i = b->first(); i != nullptr;) {
            Inst *n = i->next();
            const Cell &c = cells_[static_cast<std::size_t>(i->id())];
            if (c.level == Const && i->hasUses() && !i->hasSideEffects()) {
                i->replaceAllUsesWith(c.value);
                changed = true;
            }
            i = n;
        }
        // a branch whose condition is constant here but not foldable alone (a value of a phi): the constant put in
        Inst *t = b->terminator();
        if (t != nullptr && (t->op() == Op::CondBr || t->op() == Op::Switch) && !t->op(0)->isConst()) {
            Cell c = get(t->op(0));
            if (c.level == Const) { t->setOp(0, c.value); changed = true; }
        }
    }
    return changed;
}

} // namespace

bool sccp(Function &f, PassContext &cx) {
    (void)cx;
    // without a phi there is nothing Simplify has not folded already (a branch on a constant is CFG's)
    bool phis = false;
    for (std::size_t k = 0; k < f.numBlocks() && !phis; k++) phis = f.block(k)->first() != nullptr && f.block(k)->first()->isPhi();
    if (!phis) return false;
    Sccp s(f);
    return s.run();
}

} // namespace ir
