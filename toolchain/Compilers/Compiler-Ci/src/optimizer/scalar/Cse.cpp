// **EarlyCSE** (the design's pass 5) and **GVN** (-O2): a walk of the dominator tree with a scoped table of the
// values already computed - an instruction that computes one again is replaced by it - and of the loads whose value
// is known (one read before, or a store's value) while nothing may have written memory since. On the way into a
// block that only a branch's one arm reaches, the branch's condition is known there (true or false), and so is an
// integer compared equal to a constant. The scheme is the classic dominator-scoped value numbering (as LLVM's
// EarlyCSE and GCC's FRE do it in their own ways); GVN at -O2 is the same walk that also keeps loads across a join
// whose predecessors all come after the load's block in the tree and wrote nothing.

#include "Passes.h"
#include "../FlatMap.h"
#include "../analysis/Alias.h"
#include "../analysis/Dom.h"

namespace ir {

namespace {

struct Key {
    Op op;
    Pred pred;
    Type type;
    std::int64_t imm;
    Value *ops[3];          // the operands (the instructions numbered here have 3 at most), null past the last
    bool operator==(const Key &o) const {
        return op == o.op && pred == o.pred && type == o.type && imm == o.imm && ops[0] == o.ops[0] &&
               ops[1] == o.ops[1] && ops[2] == o.ops[2];
    }
    template <class Ops>
    static Key of(Op op, Pred pred, Type type, std::int64_t imm, const Ops &v) {
        Key k{ op, pred, type, imm, { nullptr, nullptr, nullptr } };
        for (std::size_t n = 0; n < v.size() && n < 3; n++) k.ops[n] = v[n];
        return k;
    }
    static Key of(Op op, Pred pred, Type type, std::int64_t imm, Value *a) {
        Key k{ op, pred, type, imm, { a, nullptr, nullptr } };
        return k;
    }
};

std::uint64_t hashOf(const Key &k) {
    std::uint64_t h = static_cast<std::uint64_t>(k.op) * 1000003u ^ static_cast<std::uint64_t>(k.pred) * 7919u ^
                      static_cast<std::uint64_t>(k.type.kind) * 131u ^ static_cast<std::uint64_t>(k.type.lanes) ^
                      static_cast<std::uint64_t>(k.imm) * 2654435761u;
    for (Value *v : k.ops) h = h * 31u + reinterpret_cast<std::uintptr_t>(v);     // null hashes too
    return mixBits(h);
}

std::uint64_t hashOf(const Value *v) { return mixBits(reinterpret_cast<std::uintptr_t>(v)); }

class Cse {
public:
    Cse(Function &f, PassContext &cx, bool global)
        : f_(f), cx_(cx), global_(global), dom_(f), exprs_(f.instCount()), loads_(f.instCount() / 2), known_(16) {}
    bool run();

private:
    struct Avail {
        Value *value;
        unsigned gen;
    };

    Function &f_;
    PassContext &cx_;
    bool global_;
    DomTree dom_;
    // scoped by the dominator tree: what a block defines is taken back when the walk leaves it
    ScopedTable<Key, Value *> exprs_;
    ScopedTable<Key, Avail> loads_;
    ScopedTable<Value *, Value *> known_;
    unsigned gen_ = 0;
    bool changed_ = false;

    struct Mark {
        std::size_t exprs, loads, known;
    };
    Mark mark() const { return Mark{ exprs_.mark(), loads_.mark(), known_.mark() }; }
    void undoTo(const Mark &m) {
        exprs_.undo(m.exprs);
        loads_.undo(m.loads);
        known_.undo(m.known);
    }
    void setExpr(const Key &k, Value *v) { exprs_.define(k, hashOf(k), v); }
    void setLoad(const Key &k, Value *v) { loads_.define(k, hashOf(k), Avail{ v, gen_ }); }
    void setKnown(Value *from, Value *to) { known_.define(from, hashOf(from), to); }
    Value *knownOf(Value *v) {
        Value **k = known_.find(v, hashOf(v));
        return k != nullptr ? *k : nullptr;
    }
    Key keyOf(const Inst *i) const {
        Key k = Key::of(i->op(), i->pred(), i->type(), i->imm, i->ops());
        if (isCommutative(i->op()) && i->numOps() == 2 && k.ops[0]->id() > k.ops[1]->id() && !k.ops[1]->isConst())
            std::swap(k.ops[0], k.ops[1]);
        return k;
    }
    void enter(Block *b, unsigned parentGen);
    void learn(Block *b);
    void block(Block *b);
};

// What a branch into b tells: when b's only predecessor ends in a condbr whose other arm is not b, the condition's
// value in b; an equality of an integer with a constant gives the integer too.
void Cse::learn(Block *b) {
    if (b->numPreds() != 1) return;
    Block *p = b->preds()[0];
    Inst *t = p->terminator();
    if (t->op() != Op::CondBr || t->target(0) == t->target(1)) return;
    const bool value = t->target(0) == b;
    Value *c = t->op(0);
    if (c->isConst()) return;
    setKnown(c, f_.boolConst(value));
    Inst *cmp = asInst(c, Op::ICmp);
    if (cmp != nullptr && asInt(cmp->op(1)) != nullptr && !cmp->op(0)->isConst()) {
        if ((cmp->pred() == Pred::Eq && value) || (cmp->pred() == Pred::Ne && !value)) setKnown(cmp->op(0), cmp->op(1));
    }
    // the same compare the other way round (a != b where a == b was tested) is known too
    if (cmp != nullptr) {
        const Pred inv = invertPred(cmp->pred());
        if (inv != Pred::None) {
            Key k = Key::of(Op::ICmp, inv, i1(), 0, cmp->ops());
            setExpr(k, f_.boolConst(!value));
        }
        Key same = Key::of(Op::ICmp, cmp->pred(), i1(), 0, cmp->ops());
        setExpr(same, f_.boolConst(value));
    }
}

void Cse::block(Block *b) {
    for (Inst *i = b->first(); i != nullptr;) {
        Inst *next = i->next();
        // operands known on this path (not a phi's: those are the predecessors')
        if (!i->isPhi())
            for (unsigned k = 0; k < i->numOps(); k++) {
                Value *to = knownOf(i->op(k));
                if (to != nullptr && to != i->op(k)) {
                    i->setOp(k, to);
                    changed_ = true;
                }
            }
        const Op op = i->op();
        if (op == Op::Load) {
            Key k = Key::of(Op::Load, Pred::None, i->type(), i->imm, i->op(0));
            Avail *av = loads_.find(k, hashOf(k));
            if (av != nullptr && av->gen == gen_ && av->value->type() == i->type()) {
                i->replaceAllUsesWith(av->value);
                f_.erase(i);
                changed_ = true;
            } else {
                setLoad(k, i);
            }
        } else if (op == Op::Store) {
            gen_++;
            Key k = Key::of(Op::Load, Pred::None, i->memType, i->imm, i->op(0));
            setLoad(k, i->op(1));
        } else if (i->writesMemory()) {
            gen_++;
        } else if (!i->isPhi() && !i->isTerminator() && !i->readsMemory() && !i->hasSideEffects() && !i->type().isVoid() &&
                   i->numOps() <= 3) {
            const Key k = keyOf(i);
            Value **e = exprs_.find(k, hashOf(k));
            if (e != nullptr) {
                i->replaceAllUsesWith(*e);
                f_.erase(i);
                changed_ = true;
            } else {
                setExpr(k, i);
            }
        }
        i = next;
    }
}

void Cse::enter(Block *b, unsigned parentGen) {
    const Mark here = mark();
    // memory is as the parent left it when the parent is the only way in; else anything may have written it
    if (b->numPreds() == 1 && b->preds()[0] == dom_.idom(b)) gen_ = parentGen;
    else if (global_ && b->numPreds() > 0) {
        // GVN: a join where each way in is the parent itself or an arm only the parent reaches that writes nothing
        // (an if's or a diamond's join) - memory is as the parent left it
        Block *d = dom_.idom(b);
        bool clean = d != nullptr;
        for (Block *p : b->preds()) {
            if (!clean) break;
            if (p == d) continue;
            if (p->numPreds() != 1 || p->preds()[0] != d) { clean = false; break; }
            for (Inst *i = p->first(); i != nullptr && clean; i = i->next())
                if (i->writesMemory()) clean = false;
        }
        gen_ = clean ? parentGen : gen_ + 1;
    } else {
        gen_++;
    }
    learn(b);
    block(b);
    const unsigned mine = gen_;
    for (Block *c : dom_.children(b)) enter(c, mine);
    undoTo(here);
}

bool Cse::run() {
    Block *e = f_.entry();
    if (e == nullptr) return false;
    // iterative to spare the stack on deep trees: a recursion limited by depth, else a flat walk
    if (dom_.rpo().size() > 4000) {
        // flat: each block alone, nothing carried between blocks
        for (Block *b : dom_.rpo()) {
            const Mark here = mark();
            gen_++;
            block(b);
            undoTo(here);
        }
        return changed_;
    }
    enter(e, gen_);
    return changed_;
}

// ---- GVN's load forwarding across blocks -------------------------------------------------------------------------
// A load takes the value of an earlier load of the same address, or of an earlier store's value, found by walking
// back through its own block and then up the dominator tree, when nothing that may write those bytes (alias analysis:
// analysis/Alias.h) lies on any path between: in the part of each dominator after the match, and in every block a
// path from the dominator reaches before the load's side of the tree (found by walking predecessors back to the
// dominator, a loop's whole body among them). The scheme of GVN's non-local load analysis (LLVM) and FRE's (GCC),
// reduced to values that need no new phi; bounded per load so a large function stays linear.
class LoadForward {
public:
    explicit LoadForward(Function &f) : f_(f), dom_(f), aa_(f), seen_(static_cast<std::size_t>(f.maxBlockId()) + 1, 0),
                                        writes_(static_cast<std::size_t>(f.maxBlockId()) + 1) {
        for (std::size_t k = 0; k < f.numBlocks(); k++)
            for (Inst *i = f.block(k)->first(); i != nullptr; i = i->next())
                if (i->writesMemory()) writes_[static_cast<std::size_t>(f.block(k)->id())].push_back(i);
    }
    bool run();

private:
    Function &f_;
    DomTree dom_;
    AliasInfo aa_;
    std::vector<unsigned> seen_;                     // by block id: the stamp of the walk that met it
    unsigned stamp_ = 0;
    std::vector<SmallVec<Inst *, 2> > writes_;       // by block id: what in it writes memory
    std::vector<Block *> work_;

    bool writesTo(const Block *b, const MemRef &r) const {
        for (Inst *w : writes_[static_cast<std::size_t>(b->id())])
            if (aa_.mayWrite(w, r)) return true;
        return false;
    }
    // Whether no block between d and b (each a path from d reaches before b, not through d) may write r.
    bool clean(Block *b, Block *d, const MemRef &r, int &budget) {
        stamp_++;
        work_.clear();
        for (Block *p : b->preds()) work_.push_back(p);
        while (!work_.empty()) {
            Block *x = work_.back();
            work_.pop_back();
            if (x == d || seen_[static_cast<std::size_t>(x->id())] == stamp_) continue;
            seen_[static_cast<std::size_t>(x->id())] = stamp_;
            if (--budget < 0 || writesTo(x, r)) return false;
            if (x == b) continue;                    // b itself on a cycle: all of it counted, its predecessors are
            for (Block *p : x->preds()) work_.push_back(p);
        }
        return true;
    }
    static bool sameAddress(const Inst *a, const Inst *l) {
        return a->op(0) == l->op(0) && a->imm == l->imm && a->memType == l->memType;
    }
    Value *joined(Inst *l);
    Value *search(Inst *l) {
        const MemRef r = aa_.access(l);
        Block *b = l->parent();
        Inst *at = l->prev();
        int budget = 64;
        for (int levels = 0;; levels++) {
            for (Inst *i = at; i != nullptr; i = i->prev()) {
                if (i->op() == Op::Load && sameAddress(i, l) && i->type() == l->type()) return i;
                if (i->op() == Op::Store && sameAddress(i, l) && i->op(1)->type() == l->type()) return i->op(1);
                if (i->writesMemory() && aa_.mayWrite(i, r)) return nullptr;
            }
            Block *d = dom_.idom(b);
            if (d == nullptr || levels >= 8 || !clean(b, d, r, budget)) return nullptr;
            b = d;
            at = d->last();
        }
    }
};

// What each way into l's block leaves at l's address, when every one of them has just stored or read it: a phi of
// those values, made at the head of the block. Nothing before l in its own block may write there.
Value *LoadForward::joined(Inst *l) {
    Block *b = l->parent();
    if (b->numPreds() < 2 || b->numPreds() > 4 || b == f_.entry()) return nullptr;
    const Inst *address = asInst(l->op(0));
    if (address != nullptr && address->parent() == b) return nullptr;
    const MemRef r = aa_.access(l);
    for (Inst *i = l->prev(); i != nullptr; i = i->prev())
        if (i->writesMemory() && aa_.mayWrite(i, r)) return nullptr;
    SmallVec<Value *, 4> from;
    for (Block *p : b->preds()) {
        Value *v = nullptr;
        for (int depth = 0; v == nullptr && depth < 4; depth++) {
            if (p == b) return nullptr;
            for (Inst *i = p->last(); i != nullptr && v == nullptr; i = i->prev()) {
                if (i->op() == Op::Load && sameAddress(i, l) && i->type() == l->type()) v = i;
                else if (i->op() == Op::Store && sameAddress(i, l) && i->op(1)->type() == l->type()) v = i->op(1);
                else if (i->writesMemory() && aa_.mayWrite(i, r)) return nullptr;
            }
            if (v == nullptr && p->numPreds() != 1) return nullptr;
            if (v == nullptr) p = p->preds()[0];
        }
        if (v == nullptr) return nullptr;
        from.push_back(v);
    }
    Inst *phi = f_.newInst(Op::Phi, l->type());
    b->insertBefore(phi, b->first());
    for (Value *v : from) phi->addOp(v);
    return phi;
}

bool LoadForward::run() {
    bool changed = false;
    for (Block *b : dom_.rpo())
        for (Inst *i = b->first(); i != nullptr;) {
            Inst *next = i->next();
            if (i->op() == Op::Load) {
                Value *v = search(i);
                if (v == nullptr) v = joined(i);
                if (v != nullptr && v != i) {
                    i->replaceAllUsesWith(v);
                    f_.erase(i);
                    changed = true;
                }
            }
            i = next;
        }
    return changed;
}

} // namespace

bool earlyCse(Function &f, PassContext &cx) {
    Cse c(f, cx, false);
    return c.run();
}

bool gvn(Function &f, PassContext &cx) {
    // what the walk adds over EarlyCSE is at joins: a function with none was done by EarlyCSE
    bool join = false, loads = false;
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        join = join || f.block(k)->numPreds() > 1;
        for (Inst *i = f.block(k)->first(); i != nullptr && !loads; i = i->next()) loads = i->op() == Op::Load;
    }
    bool changed = false;
    if (join) {
        Cse c(f, cx, true);
        changed = c.run();
    }
    // loads across blocks and past stores that cannot touch them
    if (loads && !cx.linearOnly) {
        LoadForward lf(f);
        changed |= lf.run();
    }
    return changed;
}

} // namespace ir
