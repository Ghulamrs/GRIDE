#include "Loops.h"

#include "../Target.h"
#include "../analysis/Dom.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <unordered_set>

namespace ir {

// ---- one loop ----------------------------------------------------------------------------------------------------
bool Loop::contains(const Block *b) const {
    for (Loop *l = info_->loopOf(b); l != nullptr; l = l->parent_)
        if (l == this) return true;
    return false;
}

bool Loop::contains(const Loop *l) const {
    for (; l != nullptr; l = l->parent_)
        if (l == this) return true;
    return false;
}

bool Loop::defines(const Value *v) const {
    if (v == nullptr || !v->isInst()) return false;
    const Inst *i = static_cast<const Inst *>(v);
    return i->parent() != nullptr && contains(i->parent());
}

Block *Loop::preheader() const {
    Block *out = nullptr;
    for (Block *p : header_->preds()) {
        if (contains(p)) continue;
        if (out != nullptr) return nullptr;          // two ways in (or one block's two edges)
        out = p;
    }
    if (out == nullptr) return nullptr;
    Inst *t = out->terminator();
    return t != nullptr && t->op() == Op::Br ? out : nullptr;
}

std::vector<Block *> Loop::latches() const {
    std::vector<Block *> out;
    for (Block *p : header_->preds())
        if (contains(p)) out.push_back(p);
    return out;
}

Block *Loop::latch() const {
    std::vector<Block *> l = latches();
    return l.size() == 1 ? l[0] : nullptr;
}

std::vector<std::pair<Block *, unsigned> > Loop::exitEdges() const {
    std::vector<std::pair<Block *, unsigned> > out;
    for (Block *b : blocks_) {
        Inst *t = b->terminator();
        if (t == nullptr) continue;
        for (unsigned k = 0; k < t->numTargets(); k++)
            if (!contains(t->target(k))) out.push_back(std::make_pair(b, k));
    }
    return out;
}

Block *Loop::latchExit() const {
    Block *l = latch();
    if (l == nullptr) return nullptr;
    std::vector<std::pair<Block *, unsigned> > e = exitEdges();
    if (e.size() != 1 || e[0].first != l) return nullptr;
    Inst *t = l->terminator();
    if (t->op() != Op::CondBr) return nullptr;
    return t->target(e[0].second);
}

std::size_t Loop::instCount() const {
    std::size_t n = 0;
    for (Block *b : blocks_) n += b->size();
    return n;
}

// ---- the loops of a function -------------------------------------------------------------------------------------
LoopInfo::LoopInfo(const Function &f, const DomTree &dom) : dom_(dom) {
    const int nb = f.maxBlockId();
    innermost_.assign(static_cast<std::size_t>(nb), nullptr);
    const std::vector<Block *> &rpo = dom.rpo();
    std::vector<int> stamp(static_cast<std::size_t>(nb), 0);
    int now = 0;
    for (Block *h : rpo) {
        std::vector<Block *> work;
        for (Block *p : h->preds())
            if (dom.reachable(p) && dom.dominates(h, p)) work.push_back(p);
        if (work.empty()) continue;
        // the header and every block that reaches a back edge's source without passing the header
        ++now;
        stamp[h->id()] = now;
        while (!work.empty()) {
            Block *b = work.back();
            work.pop_back();
            if (stamp[b->id()] == now) continue;
            stamp[b->id()] = now;
            for (Block *p : b->preds())
                if (dom.reachable(p) && stamp[p->id()] != now) work.push_back(p);
        }
        std::unique_ptr<Loop> l(new Loop());
        l->info_ = this;
        l->header_ = h;
        for (Block *b : rpo)
            if (stamp[b->id()] == now) l->blocks_.push_back(b);
        loops_.push_back(std::move(l));
    }
    // nesting: the larger loops first; a loop's parent is the innermost loop already holding its header
    std::vector<Loop *> bySize;
    for (std::unique_ptr<Loop> &l : loops_) bySize.push_back(l.get());
    std::stable_sort(bySize.begin(), bySize.end(),
                     [](const Loop *a, const Loop *b) { return a->blocks_.size() > b->blocks_.size(); });
    for (Loop *l : bySize) {
        l->parent_ = innermost_[l->header_->id()];
        l->depth_ = l->parent_ != nullptr ? l->parent_->depth_ + 1 : 1;
        if (l->parent_ != nullptr) l->parent_->children_.push_back(l);
        else top_.push_back(l);
        for (Block *b : l->blocks_) innermost_[b->id()] = l;
    }
    // inner loops first
    std::vector<std::pair<Loop *, std::size_t> > stack;
    for (Loop *t : top_) {
        stack.push_back(std::make_pair(t, std::size_t(0)));
        while (!stack.empty()) {
            Loop *l = stack.back().first;
            if (stack.back().second < l->children_.size()) {
                Loop *c = l->children_[stack.back().second++];
                stack.push_back(std::make_pair(c, std::size_t(0)));
                continue;
            }
            post_.push_back(l);
            stack.pop_back();
        }
    }
}

// ---- editing -----------------------------------------------------------------------------------------------------
Block *splitPredecessors(Function &f, Block *b, const std::vector<unsigned> &which, Block *after) {
    Block *n = f.newBlock();
    n->sealed = true;
    if (after != nullptr) f.moveBlockAfter(n, after);
    std::vector<Inst *> phis = b->phis();
    std::vector<Value *> vals;
    for (Inst *phi : phis) {
        Value *same = phi->op(which[0]);
        bool one = true;
        for (unsigned k : which)
            if (phi->op(k) != same) one = false;
        if (one) { vals.push_back(same); continue; }
        Inst *np = f.newInst(Op::Phi, phi->type());
        for (unsigned k : which) np->addOp(phi->op(k));
        n->append(np);
        vals.push_back(np);
    }
    std::vector<Block *> from;
    for (unsigned k : which) from.push_back(b->preds()[k]);
    for (Block *p : from) {
        Inst *t = p->terminator();
        for (unsigned j = 0; j < t->numTargets(); j++)
            if (t->target(j) == b) { t->setTarget(j, n); break; }
        n->addPred(p);
    }
    for (std::size_t k = which.size(); k-- > 0;) b->removePred(which[k]);
    Inst *br = f.newInst(Op::Br, voidTy());
    br->addTarget(b);
    n->append(br);
    b->addPred(n);
    for (std::size_t j = 0; j < phis.size(); j++) phis[j]->addOp(vals[j]);
    return n;
}

bool foldSinglePhis(Function &f, Block *b) {
    if (b->numPreds() != 1) return false;
    bool any = false;
    for (Inst *phi : b->phis()) {
        Value *v = phi->op(0);
        phi->replaceAllUsesWith(v != phi ? v : f.undef(phi->type()));
        f.erase(phi);
        any = true;
    }
    return any;
}

bool mergeIntoPredecessor(Function &f, Block *b) {
    if (b == f.entry() || b->numPreds() != 1) return false;
    Block *p = b->preds()[0];
    if (p == b) return false;
    Inst *pt = p->terminator();
    if (pt == nullptr || pt->op() != Op::Br) return false;
    foldSinglePhis(f, b);
    f.erase(pt);
    while (Inst *i = b->first()) {
        b->unlink(i);
        p->append(i);
    }
    if (Inst *t = p->terminator())
        for (Block *s : t->targets())
            for (unsigned k = 0; k < s->numPreds(); k++)
                if (s->preds()[k] == b) s->replacePred(k, p);
    b->removePred(0);
    f.eraseBlock(b);
    return true;
}

bool formLoops(Function &f) {
    bool any = false;
    // each round fixes every loop at most once and the loops are found again: a block made in a round is in no loop
    // of that round's LoopInfo
    for (int round = 0; round < 16; round++) {
        DomTree dom(f);
        LoopInfo li(f, dom);
        bool changed = false;
        for (Loop *l : li.postOrder()) {
            Block *h = l->header();
            if (l->preheader() == nullptr) {
                std::vector<unsigned> outside;
                for (unsigned k = 0; k < h->numPreds(); k++)
                    if (!l->contains(h->preds()[k])) outside.push_back(k);
                if (outside.empty()) continue;           // not entered from outside: nothing reaches it
                // placed just before the header
                Block *before = nullptr;
                for (std::size_t k = 0; k < f.numBlocks(); k++) {
                    if (f.block(k) == h) break;
                    before = f.block(k);
                }
                splitPredecessors(f, h, outside, before);
                changed = true;
                continue;
            }
            std::vector<unsigned> inside;
            for (unsigned k = 0; k < h->numPreds(); k++)
                if (l->contains(h->preds()[k])) inside.push_back(k);
            if (inside.size() > 1) {
                // after the last of them in the layout
                Block *last = nullptr;
                for (std::size_t k = 0; k < f.numBlocks(); k++)
                    for (unsigned j : inside)
                        if (f.block(k) == h->preds()[j]) last = f.block(k);
                splitPredecessors(f, h, inside, last);
                changed = true;
            }
        }
        if (!changed) break;
        any = true;
    }
    return any;
}

// ---- copying -----------------------------------------------------------------------------------------------------
Inst *cloneInst(Function &f, const Inst *i, const ValueMap &m) {
    Inst *c = f.newInst(i->op(), i->type());
    c->setPred(i->pred());
    c->imm = i->imm;
    c->memType = i->memType;
    c->sym = i->sym;
    c->caseValues = i->caseValues;
    c->astCall = i->astCall;
    c->tail = i->tail;
    c->region = i->region;
    for (Value *v : i->ops()) c->addOp(mapped(m, v));
    for (Block *t : i->targets()) c->addTarget(t);
    return c;
}

std::vector<Block *> cloneBlocks(Function &f, const std::vector<Block *> &blocks, Block *after, ValueMap &m,
                                 std::unordered_map<const Block *, Block *> &bm) {
    std::vector<Block *> out;
    Block *place = after;
    for (Block *b : blocks) {
        Block *n = f.newBlock();
        n->sealed = true;
        if (place != nullptr) f.moveBlockAfter(n, place);
        place = n;
        bm[b] = n;
        out.push_back(n);
    }
    const std::unordered_set<const Block *> set(blocks.begin(), blocks.end());
    auto inSet = [&](const Block *b) { return set.count(b) != 0; };
    // the instructions, operands as they are for now (a later one's copy may not exist yet)
    std::vector<Inst *> made;
    for (Block *b : blocks) {
        Block *n = bm[b];
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->isPhi() && m.count(i) != 0) continue;       // the caller says what it stands for in the copy
            Inst *c;
            if (i->isPhi()) {
                c = f.newInst(Op::Phi, i->type());
                for (unsigned k = 0; k < b->numPreds(); k++)
                    if (inSet(b->preds()[k])) c->addOp(i->op(k));
            } else {
                c = cloneInst(f, i, ValueMap());
            }
            n->append(c);
            m[i] = c;
            made.push_back(c);
        }
    }
    for (Inst *c : made)
        for (unsigned k = 0; k < c->numOps(); k++) {
            Value *v = mapped(m, c->op(k));
            if (v != c->op(k)) c->setOp(k, v);
        }
    // edges: inside to the copies; outside kept, the target gaining the copy as a predecessor
    for (Block *b : blocks) {
        Block *n = bm[b];
        for (unsigned k = 0; k < b->numPreds(); k++)
            if (inSet(b->preds()[k])) n->addPred(bm[b->preds()[k]]);
        Inst *t = n->terminator();
        if (t == nullptr) continue;
        for (unsigned k = 0; k < t->numTargets(); k++) {
            Block *to = t->target(k);
            if (inSet(to)) { t->setTarget(k, bm[to]); continue; }
            const int pi = to->predIndex(b);
            to->addPred(n);
            for (Inst *phi : to->phis()) phi->addOp(mapped(m, pi >= 0 ? phi->op(static_cast<unsigned>(pi)) : f.undef(phi->type())));
        }
    }
    return out;
}

// ---- memory ------------------------------------------------------------------------------------------------------
Address addressOf(Value *addr, std::int64_t disp) {
    Address a;
    a.offset = disp;
    Value *v = addr;
    for (int guard = 0; guard < 64; guard++) {
        Inst *p = v != nullptr && v->isInst() ? static_cast<Inst *>(v) : nullptr;
        if (p == nullptr || p->op() != Op::PtrAdd) break;
        if (p->op(1)->isConstInt()) a.offset += static_cast<ConstInt *>(p->op(1))->value();
        else a.constOffset = false;
        v = p->op(0);
    }
    a.root = v;
    // a stepped pointer (a phi whose every way in is one root's address, or the phi itself stepped) is that root's,
    // at an offset not known (C's pointer arithmetic stays inside its object)
    Inst *phi = v != nullptr && v->isInst() && static_cast<Inst *>(v)->isPhi() ? static_cast<Inst *>(v) : nullptr;
    if (phi != nullptr) {
        Value *common = nullptr;
        for (Value *x : phi->ops()) {
            Value *r = x;
            for (int guard = 0; guard < 64; guard++) {
                Inst *p = r != nullptr && r->isInst() ? static_cast<Inst *>(r) : nullptr;
                if (p == nullptr || p->op() != Op::PtrAdd) break;
                r = p->op(0);
            }
            if (r == phi) continue;
            if (common != nullptr && r != common) { common = nullptr; break; }
            common = r;
        }
        if (common != nullptr && (common->isGlobal() || common->isSlot() || common->isArg())) {
            a.root = common;
            a.constOffset = false;
        }
    }
    return a;
}

int accessBytes(const Inst *i, int ptrBits) {
    const int n = i->memType.bytes(ptrBits);
    return n > 0 ? n : 1;
}

MemInfo::MemInfo(const Function &f) : ptrBits_(f.module() != nullptr ? f.module()->ptrBits() : 64) {
    module_ = f.module();
    // a slot is private when each use of its address (through ptradds) is the address of a load, a store, or
    // memcpy/memset
    for (Slot *s : f.slots()) {
        bool ok = true;
        std::vector<const Value *> work(1, s);
        for (std::size_t guard = 0; !work.empty() && ok && guard < 100000; guard++) {
            const Value *v = work.back();
            work.pop_back();
            for (const Use &u : v->uses()) {
                const Inst *i = u.user;
                if (i->op() == Op::Load && u.index == 0) continue;
                if (i->op() == Op::Store && u.index == 0) continue;
                if ((i->op() == Op::MemCpy && u.index <= 1) || (i->op() == Op::MemSet && u.index == 0)) continue;
                if (i->op() == Op::PtrAdd && u.index == 0) { work.push_back(i); continue; }
                ok = false;
                break;
            }
        }
        private_[s] = ok;
    }
}

bool MemInfo::privateSlot(const Value *root) const {
    std::unordered_map<const Value *, bool>::const_iterator it = private_.find(root);
    return it != private_.end() && it->second;
}

namespace {

bool identified(const Value *root) { return root->isGlobal() || root->isSlot(); }

// two ranges from one root: [a, a + na) and [b, b + nb)
bool overlap(const Address &a, std::int64_t na, const Address &b, std::int64_t nb) {
    if (!a.constOffset || !b.constOffset) return true;
    return a.offset < b.offset + nb && b.offset < a.offset + na;
}

bool rootsMayMeet(const MemInfo &mi, const Value *a, const Value *b) {
    if (a == b) return true;
    if (identified(a) && identified(b)) return false;        // two objects
    if (mi.unreached(a) || mi.unreached(b)) return false; // no other pointer reaches a private slot
    return true;
}

} // namespace

bool MemInfo::mayAlias(const Inst *a, const Inst *b) const {
    const Address x = addressOf(a->op(0), a->imm), y = addressOf(b->op(0), b->imm);
    if (!rootsMayMeet(*this, x.root, y.root)) return false;
    if (x.root != y.root) return true;
    return overlap(x, accessBytes(a, ptrBits_), y, accessBytes(b, ptrBits_));
}

bool MemInfo::mayClobber(const Inst *w, const Inst *a) const {
    const Address x = addressOf(a->op(0), a->imm);
    switch (w->op()) {
    case Op::Store:
        return mayAlias(w, a);
    case Op::MemSet: case Op::MemCpy: {
        const Address d = addressOf(w->op(0), 0);
        if (!rootsMayMeet(*this, d.root, x.root)) return false;
        if (d.root != x.root) return true;
        const Value *n = w->op(2);
        if (!n->isConstInt()) return true;
        return overlap(d, static_cast<const ConstInt *>(n)->value(), x, accessBytes(a, ptrBits_));
    }
    case Op::Call:
        return !privateSlot(x.root);
    default:
        return w->writesMemory();
    }
}

// ---- the target's asks ---------------------------------------------------------------------------------------------
namespace {

// 0: no hook; otherwise the unrolling factor it asks (CPP11_IR_LOOP_SHAPE=tms6747 2, tms6747:4 4)
int shapeHook() {
    static const int known = []() {
        std::string s;
#ifdef _MSC_VER
        char *v = nullptr;
        std::size_t n = 0;
        if (_dupenv_s(&v, &n, "CPP11_IR_LOOP_SHAPE") == 0 && v != nullptr) { s = v; std::free(v); }
#else
        if (const char *v = std::getenv("CPP11_IR_LOOP_SHAPE")) s = v;
#endif
        return s == "tms6747" ? 2 : s == "tms6747:4" ? 4 : 0;
    }();
    return known;
}

} // namespace

bool stepPointers(const TargetInfo &t) { return t.hasPostIncrement() || !t.hasScaledIndex() || shapeHook() != 0; }

bool shapeForPipeliner(const TargetInfo &t, int level) { return level >= 2 && (t.unrollForPipeliner() || shapeHook() != 0); }

int pipelinerUnrollFactor(const TargetInfo &t) {
    const int u = shapeHook() != 0 ? shapeHook() : t.unrollFactor();
    return u == 4 ? 4 : 2;
}

} // namespace ir
