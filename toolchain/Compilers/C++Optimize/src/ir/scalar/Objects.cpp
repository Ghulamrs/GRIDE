// **Objects**: a local object whose address goes nowhere - read, written, copied and cleared at known places - is
// taken apart, each part of it a value of its own in a register: a struct by its members, a parameter handed by
// reference to a function since put in place, an iterator, the two names of `c ? a : b`. The scheme is scalar
// replacement of aggregates followed by the textbook placing of phis where the value is live.

#include "Passes.h"
#include "../analysis/Dom.h"

#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace ir {

namespace {

const std::int64_t kMostBytes = 256;
const std::size_t kMostParts = 32;

// v as an object of the frame and a distance into it; null where it is not one.
Slot *slotOf(Value *v, std::int64_t &at) {
    at = 0;
    for (;;) {
        if (v->isSlot()) return static_cast<Slot *>(v);
        Inst *i = asInst(v, Op::PtrAdd);
        ConstInt *by = i != nullptr ? asInt(i->op(1)) : nullptr;
        if (by == nullptr) return nullptr;
        at += by->value();
        v = i->op(0);
    }
}

// Whether v may be read through wherever it is known: an object of the frame, or one of two.
bool readable(Value *v, int depth = 0) {
    std::int64_t at;
    if (slotOf(v, at) != nullptr) return true;
    Inst *i = asInst(v);
    if (i == nullptr || depth > 3) return false;
    if (i->op() == Op::Select) return readable(i->op(1), depth + 1) && readable(i->op(2), depth + 1);
    return false;
}

Inst *loadBefore(Function &f, Inst *like, Value *from, Inst *where) {
    Inst *l = f.newInst(Op::Load, like->type());
    l->memType = like->memType;
    l->imm = like->imm;
    l->addOp(from);
    where->parent()->insertBefore(l, where);
    return l;
}

// **A read through an address that is one of several objects'** becomes a choice among reads of each, so that no
// object's address is needed for it.
class Choices {
public:
    Choices(Function &f, const TargetInfo &t) : f_(f), target_(t) {}
    bool run() {
        bool any = false;
        for (int round = 0; round < 6; round++) {
            bool more = false;
            for (Block *b : f_.blockList()) {
                for (Inst *phi : b->phis()) if (phi->type().isPtr() && throughPhi(phi)) more = true;
                for (Inst *i = b->first(); i != nullptr;) {
                    Inst *next = i->next();
                    if (i->op() == Op::Select && i->type().isPtr()) {
                        const int did = throughSelect(i);
                        if (did != 0) more = true;
                        if (did == 2) break;           // the block was divided
                        if (did == 1) next = b->first();
                    }
                    i = next;
                }
            }
            if (!more) break;
            any = true;
        }
        return any;
    }

private:
    Function &f_;
    const TargetInfo &target_;

    static bool onlyRead(Inst *p) {
        if (!p->hasUses()) return false;
        for (const Use &u : p->uses()) if (u.user->op() != Op::Load) return false;
        return true;
    }

    bool throughPhi(Inst *p) {
        Block *b = p->parent();
        if (!onlyRead(p) || b->numPreds() > 6) return false;
        for (Value *v : p->ops()) if (!readable(v)) return false;
        std::vector<Inst *> loads;
        for (const Use &u : p->uses()) {
            if (u.user->parent() != b) return false;
            for (Inst *i = u.user->prev(); i != nullptr; i = i->prev()) if (i->writesMemory()) return false;
            loads.push_back(u.user);
        }
        for (Block *q : b->preds()) if (q->terminator() == nullptr) return false;
        for (Inst *l : loads) {
            Inst *joined = f_.newInst(Op::Phi, l->type());
            b->insertBefore(joined, b->first());
            for (unsigned k = 0; k < p->numOps(); k++) joined->addOp(loadBefore(f_, l, p->op(k), b->preds()[k]->terminator()));
            l->replaceAllUsesWith(joined);
            f_.erase(l);
        }
        f_.erase(p);
        return true;
    }

    // 0 nothing, 1 done, 2 done and the block divided
    int throughSelect(Inst *s) {
        if (!onlyRead(s) || !readable(s->op(1)) || !readable(s->op(2))) return 0;
        bool cheap = true;
        for (const Use &u : s->uses()) cheap = cheap && target_.cheapSelect(u.user->type());
        if (!cheap) { divide(s); return 2; }
        std::vector<Inst *> loads;
        for (const Use &u : s->uses()) loads.push_back(u.user);
        for (Inst *l : loads) {
            Inst *a = loadBefore(f_, l, s->op(1), l), *b = loadBefore(f_, l, s->op(2), l);
            Inst *c = f_.newInst(Op::Select, l->type());
            c->addOp(s->op(0));
            c->addOp(a);
            c->addOp(b);
            l->parent()->insertBefore(c, l);
            l->replaceAllUsesWith(c);
            f_.erase(l);
        }
        f_.erase(s);
        return 1;
    }

    // The select as a branch and a phi.
    void divide(Inst *s) {
        Block *a = s->parent();
        Block *yes = f_.newBlock(), *no = f_.newBlock(), *join = f_.newBlock();
        yes->sealed = no->sealed = join->sealed = true;
        f_.moveBlockAfter(yes, a);
        f_.moveBlockAfter(no, yes);
        f_.moveBlockAfter(join, no);
        while (Inst *i = s->next()) { a->unlink(i); join->append(i); }
        if (Inst *t = join->terminator())
            for (Block *q : t->targets())
                for (unsigned k = 0; k < q->numPreds(); k++) if (q->preds()[k] == a) q->replacePred(k, join);
        Inst *test = f_.newInst(Op::CondBr, voidTy());
        test->addOp(s->op(0));
        test->addTarget(yes);
        test->addTarget(no);
        a->append(test);
        yes->addPred(a);
        no->addPred(a);
        for (Block *q : { yes, no }) {
            Inst *go = f_.newInst(Op::Br, voidTy());
            go->addTarget(join);
            q->append(go);
            join->addPred(q);
        }
        Inst *phi = f_.newInst(Op::Phi, ptrTy());
        join->insertBefore(phi, join->first());
        phi->addOp(s->op(1));
        phi->addOp(s->op(2));
        s->replaceAllUsesWith(phi);
        f_.erase(s);
    }
};

struct Part { int size = 0; Type type; };
typedef std::map<std::int64_t, Part> Parts;

struct Object {
    bool ok = true;
    Parts parts;
    std::vector<Inst *> blocks;          // the copies and clearings it takes part in
};

bool constantSize(const Inst *i, std::int64_t &n) {
    const Value *v = i->op(2);
    if (!v->isConstInt()) return false;
    n = static_cast<const ConstInt *>(v)->value();
    return n > 0 && n <= kMostBytes;
}

class Apart {
public:
    explicit Apart(Function &f) : f_(f), ptr_(f.module()->ptrBits()) {}

    bool run() {
        for (Slot *s : f_.slots()) if (s->hasUses() && !s->pinned) look(s);
        if (objects_.empty()) return false;
        for (bool again = true; again;) {
            again = false;
            share();
            for (std::pair<Slot *const, Object> &o : objects_)
                if (o.second.ok && !sound(o.first, o.second)) { o.second.ok = false; again = true; }
            if (again) for (std::pair<Slot *const, Object> &o : objects_) if (o.second.ok) o.second.parts = read_[o.first];
        }
        bool any = false;
        for (const std::pair<Slot *const, Object> &o : objects_) any = any || o.second.ok;
        if (!any) return false;
        for (Inst *i : foldedTests_) {
            i->replaceAllUsesWith(f_.boolConst(i->pred() == Pred::Ne));
            f_.erase(i);
        }
        spell();
        values();
        return true;
    }

private:
    Function &f_;
    const int ptr_;
    std::map<Slot *, Object, InOrder> objects_;
    std::map<Slot *, Parts, InOrder> read_;           // the parts its own reads and writes name
    std::vector<Inst *> foldedTests_;

    static bool same(Type a, Type b) { return a.isFloat() == b.isFloat(); }

    // the use of every address inside s; not ok where one of them leaves
    void look(Slot *s) {
        Object o;
        std::vector<Inst *> tests;
        std::vector<std::pair<Value *, std::int64_t> > work(1, std::make_pair(static_cast<Value *>(s), std::int64_t(0)));
        while (!work.empty() && o.ok) {
            Value *v = work.back().first;
            const std::int64_t at = work.back().second;
            work.pop_back();
            for (const Use &u : v->uses()) {
                Inst *i = u.user;
                std::int64_t n;
                if (i->op() == Op::PtrAdd && u.index == 0 && asInt(i->op(1)) != nullptr) {
                    work.push_back(std::make_pair(static_cast<Value *>(i), at + asInt(i->op(1))->value()));
                } else if ((i->op() == Op::Load || i->op() == Op::Store) && u.index == 0) {
                    if (i->memType.isVector() || !name(o.parts, at + i->imm, i->memType, s->size())) o.ok = false;
                } else if ((i->op() == Op::MemCpy && u.index <= 1) || (i->op() == Op::MemSet && u.index == 0)) {
                    if (!constantSize(i, n) || at < 0 || at + n > s->size()) o.ok = false;
                    else if (i->op() == Op::MemSet && asInt(i->op(1)) == nullptr) o.ok = false;
                    else o.blocks.push_back(i);
                } else if (i->op() == Op::ICmp && (i->pred() == Pred::Eq || i->pred() == Pred::Ne) &&
                           asInt(i->op(1 - u.index)) != nullptr && asInt(i->op(1 - u.index))->value() == 0) {
                    tests.push_back(i);
                } else {
                    o.ok = false;
                }
                if (!o.ok) break;
            }
        }
        if (!o.ok) return;
        foldedTests_.insert(foldedTests_.end(), tests.begin(), tests.end());
        read_[s] = o.parts;
        objects_[s] = o;
    }

    bool name(Parts &p, std::int64_t at, Type t, int size) {
        const int n = t.bytes(ptr_);
        if (at < 0 || at + n > size || at % n != 0) return false;
        const Parts::iterator k = p.find(at);
        if (k != p.end()) return k->second.size == n && same(k->second.type, t);
        if (p.size() >= kMostParts) return false;
        Part made;
        made.size = n;
        made.type = t;
        p[at] = made;
        return true;
    }

    Object *object(Value *v, std::int64_t &at) {
        Slot *s = slotOf(v, at);
        if (s == nullptr) return nullptr;
        const std::map<Slot *, Object, InOrder>::iterator o = objects_.find(s);
        return o != objects_.end() && o->second.ok ? &o->second : nullptr;
    }

    // Copies carry the parts of one object to the other, and what lies between the parts is parts too.
    void share() {
        for (bool again = true; again;) {
            again = false;
            for (std::pair<Slot *const, Object> &o : objects_)
                if (o.second.ok) for (Inst *i : o.second.blocks) if (i->op() == Op::MemCpy && across(i)) again = true;
            if (!again)
                for (std::pair<Slot *const, Object> &o : objects_)
                    if (o.second.ok) for (Inst *i : o.second.blocks) if (i->op() == Op::MemCpy && between(o.first, o.second, i)) again = true;
        }
    }
    bool across(Inst *i) {
        std::int64_t to, from, n;
        Object *d = object(i->op(0), to), *s = object(i->op(1), from);
        if (d == nullptr || s == nullptr || d == s || !constantSize(i, n)) return false;
        return give(*d, to, *s, from, n) | give(*s, from, *d, to, n);
    }
    static bool give(Object &a, std::int64_t at, Object &b, std::int64_t to, std::int64_t n) {
        bool any = false;
        for (Parts::iterator p = a.parts.lower_bound(at); p != a.parts.end() && p->first < at + n; ++p) {
            Parts::iterator there = b.parts.find(p->first - at + to);
            if (there != b.parts.end()) continue;
            b.parts[p->first - at + to] = p->second;
            any = true;
        }
        return any;
    }
    bool between(Slot *s, Object &o, Inst *i) {
        bool any = false;
        for (unsigned side = 0; side < 2; side++) {
            std::int64_t at, n;
            if (slotOf(i->op(side), at) != s || !constantSize(i, n)) continue;
            const std::int64_t end = at + n;
            while (at < end) {
                Parts::iterator p = o.parts.upper_bound(at);
                if (p != o.parts.begin()) {
                    Parts::iterator before = p;
                    --before;
                    if (before->first + before->second.size > at) { at = before->first + before->second.size; continue; }
                }
                const std::int64_t room = (p != o.parts.end() && p->first < end ? p->first : end) - at;
                int size = static_cast<int>(std::max<std::int64_t>(1, std::min<std::int64_t>(i->imm, ptr_ / 8)));
                while (size > room || at % size != 0) size /= 2;
                Part gap;
                gap.size = size;
                gap.type = intOfBits(size * 8);
                o.parts[at] = gap;
                any = true;
                at += size;
            }
        }
        return any;
    }

    // No two parts overlap, and each copy or clearing covers every part it meets whole.
    bool sound(Slot *s, const Object &o) {
        if (o.parts.size() > kMostParts) return false;
        std::int64_t end = 0;
        for (const std::pair<const std::int64_t, Part> &p : o.parts) {
            if (p.first < end || p.first % p.second.size != 0) return false;
            end = p.first + p.second.size;
        }
        for (Inst *i : o.blocks)
            for (unsigned side = 0; side < (i->op() == Op::MemCpy ? 2u : 1u); side++) {
                std::int64_t at, n;
                if (slotOf(i->op(side), at) != s || !constantSize(i, n)) continue;
                for (const std::pair<const std::int64_t, Part> &p : o.parts) {
                    const std::int64_t a = p.first, z = p.first + p.second.size;
                    if (z <= at || a >= at + n) continue;
                    if (a < at || z > at + n) return false;
                    if (i->op() == Op::MemCpy && p.second.size > i->imm) return false;
                    if (i->op() == Op::MemSet && p.second.type.isFloat() && asInt(i->op(1))->value() != 0) return false;
                }
                std::int64_t other = 0;
                Slot *x = i->op() == Op::MemCpy ? slotOf(i->op(1 - side), other) : nullptr;
                if (x == s && std::max(at, other) < std::min(at, other) + n) return false;     // onto itself
                Object *with = x != nullptr ? object(i->op(1 - side), other) : nullptr;
                if (with != nullptr)
                    for (const std::pair<const std::int64_t, Part> &p : o.parts) {
                        if (p.first < at || p.first >= at + n) continue;
                        const Parts::const_iterator q = with->parts.find(p.first - at + other);
                        if (q == with->parts.end() || q->second.size != p.second.size || !same(q->second.type, p.second.type)) return false;
                    }
            }
        return true;
    }

    // Each copy and clearing of an object taken apart, as reads and writes of its parts.
    void spell() {
        std::unordered_set<Inst *> done;
        for (std::pair<Slot *const, Object> &o : objects_) {
            if (!o.second.ok) continue;
            for (Inst *i : o.second.blocks) {
                if (!done.insert(i).second) continue;
                std::int64_t to = 0, from = 0, n = 0;
                constantSize(i, n);
                Object *d = object(i->op(0), to);
                Object *s = i->op() == Op::MemCpy ? object(i->op(1), from) : nullptr;
                Object &by = d != nullptr ? *d : *s;
                const std::int64_t base = d != nullptr ? to : from;
                std::vector<std::pair<std::int64_t, Value *> > held;
                for (Parts::iterator p = by.parts.lower_bound(base); p != by.parts.end() && p->first < base + n; ++p) {
                    const Type t = p->second.type;
                    Value *v;
                    if (i->op() == Op::MemSet) {
                        std::uint64_t byte = static_cast<std::uint64_t>(asInt(i->op(1))->value()) & 255, all = 0;
                        for (int k = 0; k < p->second.size; k++) all = (all << 8) | byte;
                        v = t.isFloat() ? f_.constFP(t, 0.0) : f_.constInt(t, signedOf(all, t.bits(ptr_)));
                    } else {
                        Inst *l = f_.newInst(Op::Load, t);
                        l->memType = t;
                        l->imm = p->first - base;
                        l->addOp(i->op(1));
                        i->parent()->insertBefore(l, i);
                        v = l;
                    }
                    held.push_back(std::make_pair(p->first - base, v));
                }
                for (const std::pair<std::int64_t, Value *> &h : held) {
                    Inst *w = f_.newInst(Op::Store, voidTy());
                    w->memType = h.second->type();
                    w->imm = h.first;
                    w->addOp(i->op(0));
                    w->addOp(h.second);
                    i->parent()->insertBefore(w, i);
                }
                f_.erase(i);
            }
        }
    }
    static std::int64_t signedOf(std::uint64_t v, int bits) {
        if (bits >= 64) return static_cast<std::int64_t>(v);
        const std::uint64_t top = std::uint64_t(1) << (bits - 1);
        v &= (std::uint64_t(1) << bits) - 1;
        return static_cast<std::int64_t>(v ^ top) - static_cast<std::int64_t>(top);
    }

    // ---- each part a value -------------------------------------------------------------------------------------
    std::unordered_map<Value *, Value *> stands_;        // a read taken away -> what stands for it
    Value *now(Value *v) {
        for (std::unordered_map<Value *, Value *>::iterator k = stands_.find(v); k != stands_.end(); k = stands_.find(v)) v = k->second;
        return v;
    }
    Value *as(Value *v, Type t, Inst *before) {
        const Type from = v->type();
        if (from == t) return v;
        if (v->isUndef()) return f_.undef(t);
        Op op = Op::IntToPtr;
        if (from.isPtr()) op = Op::PtrToInt;
        else if (t.kind == Ty::I1) op = Op::Trunc;
        else if (from.kind == Ty::I1) op = Op::ZExt;
        Inst *c = f_.newInst(op, t);
        c->addOp(v);
        before->parent()->insertBefore(c, before);
        return c;
    }

    void values() {
        DomTree dom(f_);
        std::map<std::pair<Slot *, std::int64_t>, std::vector<Inst *>, InOrder> access;
        std::vector<Inst *> lost;
        for (Block *b : dom.rpo())
            for (Inst *i = b->first(); i != nullptr; i = i->next()) {
                if (i->op() != Op::Load && i->op() != Op::Store) continue;
                std::int64_t at;
                Slot *s = slotOf(i->op(0), at);
                if (s == nullptr || !objects_.count(s) || !objects_[s].ok) continue;
                access[std::make_pair(s, at + i->imm)].push_back(i);
            }
        std::vector<Value *> in(static_cast<std::size_t>(f_.maxBlockId()) + 1), out(in);
        std::vector<char> live(in.size()), sets(in.size());
        for (const std::pair<const std::pair<Slot *, std::int64_t>, std::vector<Inst *> > &a : access) {
            const Type t = objects_[a.first.first].parts[a.first.second].type;
            variable(dom, t, a.second, in, out, live, sets);
            lost.insert(lost.end(), a.second.begin(), a.second.end());
        }
        for (Inst *i : lost)
            if (i->op() == Op::Load) i->replaceAllUsesWith(now(i));
        // with every read replaced, a phi's operand that was a read is what stands for it
        for (Inst *i : lost) {
            Value *addr = i->op(0);
            f_.erase(i);
            if (Inst *p = asInst(addr)) eraseDead(f_, p);
        }
        tidy();
    }

    std::vector<Inst *> phis_;

    void variable(const DomTree &dom, Type t, const std::vector<Inst *> &use, std::vector<Value *> &in, std::vector<Value *> &out,
                  std::vector<char> &live, std::vector<char> &sets) {
        std::vector<Block *> touched, need;
        for (std::size_t k = 0; k < use.size(); k++) {
            Block *b = use[k]->parent();
            const std::size_t id = static_cast<std::size_t>(b->id());
            if (k == 0 || use[k - 1]->parent() != b) {
                touched.push_back(b);
                if (use[k]->op() == Op::Load) { live[id] = 1; need.push_back(b); }
            }
            if (use[k]->op() == Op::Store) sets[id] = 1;
        }
        for (std::size_t k = 0; k < need.size(); k++)
            for (Block *p : need[k]->preds()) {
                const std::size_t id = static_cast<std::size_t>(p->id());
                if (sets[id] || live[id] || !dom.reachable(p)) continue;
                live[id] = 1;
                need.push_back(p);
            }
        std::sort(need.begin(), need.end(), [&](Block *x, Block *y) { return dom.rpoIndex(x) < dom.rpoIndex(y); });
        std::vector<Inst *> made;
        for (Block *b : need)
            if (b != f_.entry() && b->numPreds() > 1) {
                Inst *phi = f_.newInst(Op::Phi, t);
                b->insertBefore(phi, b->first());
                in[static_cast<std::size_t>(b->id())] = phi;
                made.push_back(phi);
            }
        // what each block that writes leaves; a block that reads first reads what comes in, known by then
        std::size_t at = 0;
        std::vector<Block *> order = need;
        for (Block *b : touched) if (!live[static_cast<std::size_t>(b->id())]) order.push_back(b);
        std::sort(order.begin(), order.end(), [&](Block *x, Block *y) { return dom.rpoIndex(x) < dom.rpoIndex(y); });
        for (Block *b : order) {
            const std::size_t id = static_cast<std::size_t>(b->id());
            if (live[id] && in[id] == nullptr)
                in[id] = b == f_.entry() || b->numPreds() == 0 ? f_.undef(t) : out[static_cast<std::size_t>(b->preds()[0]->id())];
            Value *cur = live[id] ? in[id] : nullptr;
            for (; at < use.size() && use[at]->parent() == b; at++) {
                Inst *i = use[at];
                if (i->op() == Op::Store) cur = as(now(i->op(1)), t, i);
                else stands_[i] = as(cur, i->type(), i);
            }
            out[id] = cur;
        }
        for (Inst *phi : made)
            for (Block *p : phi->parent()->preds()) {
                Value *v = dom.reachable(p) ? out[static_cast<std::size_t>(p->id())] : nullptr;
                phi->addOp(v != nullptr ? v : f_.undef(t));
            }
        phis_.insert(phis_.end(), made.begin(), made.end());
        for (Block *b : order) {
            const std::size_t id = static_cast<std::size_t>(b->id());
            in[id] = out[id] = nullptr;
            live[id] = sets[id] = 0;
        }
    }

    // A phi of one value and itself is that value.
    void tidy() {
        for (bool again = true; again;) {
            again = false;
            for (Inst *&phi : phis_) {
                if (phi == nullptr) continue;
                Value *one = nullptr;
                bool alike = true;
                for (Value *v : phi->ops())
                    if (v != phi) { alike = alike && (one == nullptr || one == v); one = v; }
                if (!alike || one == nullptr) continue;
                phi->replaceAllUsesWith(one);
                f_.erase(phi);
                phi = nullptr;
                again = true;
            }
        }
    }
};

} // namespace

bool splitObjects(Function &f, PassContext &cx) {
    if (f.slots().empty() || f.entry() == nullptr || f.entry()->numPreds() != 0) return false;
    bool any = removeUnreachable(f);
    any = Choices(f, cx.target).run() || any;
    any = Apart(f).run() || any;
    return any;
}

} // namespace ir
