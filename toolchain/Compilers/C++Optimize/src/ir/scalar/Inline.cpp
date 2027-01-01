// **Inline** (the design's pass 4, and the larger threshold at -O2): the unit's functions bottom-up over the call
// graph (a callee is finished before its callers look at it), each direct call to a function of the unit the IR has
// put in place when its cost is under the threshold: the callee's instructions, less 2 for each constant argument
// and less the call's own 3; the only call of a static function up to 200; else -O1 12, -O2 50. Never a call within
// a cycle of the call graph (inlineItself, a pass of its own, takes a small function's calls of itself), never past 30 % growth of the unit, never a call whose arguments are not of
// the parameters' types (an unprototyped call). The scheme is GCC's early inliner and LLVM's CGSCC inliner; the
// numbers are c90's (section 3.3).

#include "Passes.h"

#include <algorithm>
#include <functional>
#include <memory>
#include <unordered_map>

namespace ir {

namespace {

std::size_t bodyCost(const Function &f) {
    std::size_t n = 0;
    for (Block *b : f.blockList())
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (!i->isPhi() && i->op() != Op::Br && i->op() != Op::Copy) n++;
    return n;
}

// The callee's blocks copied into the caller in place of call; returns false (nothing changed) when it cannot.
bool inlineOne(Function &caller, Inst *call, Function &callee) {
    const unsigned first = call->firstArg();
    if (call->numOps() - first != callee.args().size()) return false;
    for (std::size_t k = 0; k < callee.args().size(); k++)
        if (call->op(first + static_cast<unsigned>(k))->type() != callee.args()[k]->type()) return false;
    if (call->type() != callee.returnType()) return false;

    std::unordered_map<const Value *, Value *> map;
    std::unordered_map<const Block *, Block *> bmap;
    for (std::size_t k = 0; k < callee.args().size(); k++) map[callee.args()[k]] = call->op(first + static_cast<unsigned>(k));
    for (Slot *s : callee.slots()) {
        Slot *n = caller.newSlot(s->size(), s->align());
        n->name = s->name;
        // no frame place of the caller's AST: the callee's offset is some other object's place in the caller's
        // frame (a lowering that placed slots by it would lay two objects on one another)
        n->astOffset = 0;
        map[s] = n;
    }
    auto value = [&](Value *v) -> Value * {
        auto it = map.find(v);
        if (it != map.end()) return it->second;
        switch (v->kind()) {
        case Value::Kind::ConstInt: return caller.constInt(v->type(), static_cast<ConstInt *>(v)->value());
        case Value::Kind::ConstFP: return caller.constFP(v->type(), static_cast<ConstFP *>(v)->value());
        case Value::Kind::Global: {
            Global *g = static_cast<Global *>(v);
            return caller.global(g->name(), g->isFunction());
        }
        case Value::Kind::Undef: return caller.undef(v->type());
        default: return nullptr;
        }
    };

    // the caller's block split after the call
    Block *a = call->parent();
    Block *after = caller.newBlock();
    after->sealed = true;
    caller.moveBlockAfter(after, a);
    while (Inst *i = call->next()) {
        a->unlink(i);
        after->append(i);
    }
    if (Inst *t = after->terminator())
        for (Block *s : t->targets())
            for (unsigned k = 0; k < s->numPreds(); k++)
                if (s->preds()[k] == a) s->replacePred(k, after);

    // the callee's blocks and instructions, operands after all are made
    std::vector<Block *> src = callee.blockList();
    Block *prev = a;
    for (Block *b : src) {
        Block *n = caller.newBlock();
        n->sealed = true;
        caller.moveBlockAfter(n, prev);
        prev = n;
        bmap[b] = n;
    }
    std::vector<std::pair<Inst *, Inst *> > made;
    std::vector<std::pair<Block *, Value *> > rets;
    for (Block *b : src) {
        Block *n = bmap[b];
        for (Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->op() == Op::Ret) {
                Inst *br = caller.newInst(Op::Br, voidTy());
                n->append(br);
                made.push_back(std::make_pair(i, br));
                rets.push_back(std::make_pair(n, nullptr));
                continue;
            }
            Inst *c = caller.newInst(i->op(), i->type());
            c->setPred(i->pred());
            c->imm = i->imm;
            c->memType = i->memType;
            c->sym = i->sym;
            c->caseValues = i->caseValues;
            c->astCall = i->astCall;
            c->region = call->region;
            n->append(c);
            map[i] = c;
            made.push_back(std::make_pair(i, c));
        }
    }
    std::size_t r = 0;
    for (const std::pair<Inst *, Inst *> &m : made) {
        Inst *i = m.first, *c = m.second;
        Block *cb = c->parent();
        if (i->op() == Op::Ret) {
            rets[r].second = i->numOps() > 0 ? value(i->op(0)) : nullptr;
            r++;
            c->addTarget(after);
            after->addPred(cb);
            continue;
        }
        for (Value *v : i->ops()) {
            Value *nv = value(v);
            if (nv == nullptr) return false;     // cannot happen for a verified callee
            c->addOp(nv);
        }
        for (Block *t : i->targets()) c->addTarget(bmap[t]);
        (void)cb;
    }
    // predecessor lists as the callee's, mapped
    for (Block *b : src)
        for (Block *p : b->preds()) bmap[b]->addPred(bmap[p]);

    // the call's block jumps into the copy of the entry; the result is the returns' value
    Block *entry = bmap[callee.entry()];
    Inst *br = caller.newInst(Op::Br, voidTy());
    br->addTarget(entry);
    entry->addPred(a);
    Value *result = nullptr;
    if (!call->type().isVoid()) {
        if (rets.size() == 1) {
            result = rets[0].second;
        } else if (rets.empty()) {
            result = caller.undef(call->type());
        } else {
            Inst *phi = caller.newInst(Op::Phi, call->type());
            after->insertBefore(phi, after->first());
            for (const std::pair<Block *, Value *> &rv : rets) phi->addOp(rv.second);
            result = phi;
        }
        call->replaceAllUsesWith(result);
    }
    caller.erase(call);
    a->append(br);
    // the callee's entry was its own entry, with no predecessor; a in the caller can now be one, which is all
    return true;
}

struct Graph {
    std::vector<Function *> order;                       // callees before callers (Tarjan's SCCs in reverse order)
    std::unordered_map<Function *, int> scc;
    std::unordered_map<std::string, int> calls;          // direct calls of each function in the unit
};

Graph callGraph(Module &m) {
    Graph g;
    std::unordered_map<Function *, std::vector<Function *> > out;
    for (std::unique_ptr<Function> &f : m.functions)
        for (Block *b : f->blockList())
            for (Inst *i = b->first(); i != nullptr; i = i->next())
                if (i->op() == Op::Call && !i->sym.empty())
                    if (Function *c = m.find(i->sym)) {
                        out[f.get()].push_back(c);
                        g.calls[i->sym]++;
                    }
    // Tarjan, with an explicit stack
    std::unordered_map<Function *, int> index, low;
    std::vector<Function *> stack;
    std::unordered_map<Function *, bool> on;
    int next = 0, sccs = 0;
    for (std::unique_ptr<Function> &root : m.functions) {
        if (index.count(root.get())) continue;
        std::vector<std::pair<Function *, std::size_t> > work(1, std::make_pair(root.get(), std::size_t(0)));
        index[root.get()] = low[root.get()] = next++;
        stack.push_back(root.get());
        on[root.get()] = true;
        while (!work.empty()) {
            Function *f = work.back().first;
            std::vector<Function *> &succ = out[f];
            if (work.back().second < succ.size()) {
                Function *c = succ[work.back().second++];
                if (!index.count(c)) {
                    index[c] = low[c] = next++;
                    stack.push_back(c);
                    on[c] = true;
                    work.push_back(std::make_pair(c, std::size_t(0)));
                } else if (on[c]) {
                    low[f] = std::min(low[f], index[c]);
                }
                continue;
            }
            if (low[f] == index[f]) {
                Function *w;
                do {
                    w = stack.back();
                    stack.pop_back();
                    on[w] = false;
                    g.scc[w] = sccs;
                    g.order.push_back(w);
                } while (w != f);
                sccs++;
            }
            work.pop_back();
            if (!work.empty()) low[work.back().first] = std::min(low[work.back().first], low[f]);
        }
    }
    return g;
}

// A copy of f outside the unit, to be put in place of f's own calls of itself while f changes.
std::unique_ptr<Function> copyOf(Function &f) {
    std::unique_ptr<Function> c(new Function(f.module(), f.name(), f.returnType()));
    for (Arg *a : f.args()) c->addArg(a->type());
    Block *b = c->newBlock();
    b->sealed = true;
    Inst *call = c->newInst(Op::Call, f.returnType());
    call->sym = f.name();
    for (Arg *a : c->args()) call->addOp(a);
    b->append(call);
    Inst *ret = c->newInst(Op::Ret, voidTy());
    if (!f.returnType().isVoid()) ret->addOp(call);
    b->append(ret);
    return inlineOne(*c, call, f) ? std::move(c) : nullptr;
}

} // namespace

bool inlineCalls(Module &m, PassContext &cx) {
    Graph g = callGraph(m);
    std::size_t unit = 0;
    for (std::unique_ptr<Function> &f : m.functions) unit += bodyCost(*f);
    const std::size_t budget = unit + unit * (cx.level >= 2 ? 10 : 3) / 10 + 32;
    std::unordered_map<Function *, std::size_t> cost;
    bool any = false;
    const std::size_t small = cx.level >= 2 ? 50 : 12;
    for (Function *caller : g.order) {
        if (caller->instCount() > 20000) continue;
        bool changed = false;
        for (int pass = 0; pass < 4; pass++) {
            std::vector<Inst *> calls;
            for (Block *b : caller->blockList())
                for (Inst *i = b->first(); i != nullptr; i = i->next())
                    if (i->op() == Op::Call && !i->sym.empty()) calls.push_back(i);
            bool more = false;
            for (Inst *call : calls) {
                Function *callee = m.find(call->sym);
                if (callee == nullptr || callee == caller || g.scc[callee] == g.scc[caller]) continue;
                if (callee->isVariadic || callee->entry() == nullptr || callee->hasPads()) continue;
                std::size_t c = bodyCost(*callee);
                std::size_t bonus = 3;
                for (unsigned k = call->firstArg(); k < call->numOps(); k++)
                    if (call->op(k)->isConst()) bonus += 2;
                c = c > bonus ? c - bonus : 0;
                const bool once = callee->isStatic && g.calls[callee->name()] == 1;
                const std::size_t limit = once ? 200 : small;
                if (c > limit) continue;
                // a body no larger than what calling it takes makes nothing grow
                if (!once && c > 8 && unit + c > budget) continue;
                if (!inlineOne(*caller, call, *callee)) continue;
                unit += c;
                g.calls[callee->name()]--;
                changed = more = true;
            }
            if (!more) break;
            splitObjects(*caller, cx);
            simplify(*caller, cx);
            simplifyCfg(*caller, cx);
        }
        if (changed) {
            caller->reorderBlocks(reversePostOrder(*caller));
            any = true;
        }
    }
    return any;
}

// **A small function that calls itself takes its own body in place of the calls**, level after level while it stays
// small: most of the calls are then never made. The scheme is GCC's recursive inlining.
bool inlineItself(Function &f, PassContext &cx) {
    for (Slot *s : f.slots()) if (s->hasUses()) return false;
    const std::size_t most = 300;
    if (f.isVariadic || f.entry() == nullptr || f.hasPads() || bodyCost(f) > 40) return false;
    auto own = [&f]() {
        std::vector<Inst *> calls;
        for (Block *b : f.blockList())
            for (Inst *i = b->first(); i != nullptr; i = i->next())
                if (i->op() == Op::Call && i->sym == f.name()) calls.push_back(i);
        return calls;
    };
    if (own().empty()) return false;
    std::unique_ptr<Function> once = copyOf(f);
    if (once == nullptr) return false;
    const std::size_t each = bodyCost(*once);
    bool any = false;
    for (int level = 0; level < 12; level++) {
        const std::vector<Inst *> calls = own();
        if (calls.empty() || bodyCost(f) + calls.size() * each > most) break;
        for (Inst *call : calls) any |= inlineOne(f, call, *once);
        simplify(f, cx);
        simplifyCfg(f, cx);
    }
    if (any) f.reorderBlocks(reversePostOrder(f));
    return any;
}

} // namespace ir
