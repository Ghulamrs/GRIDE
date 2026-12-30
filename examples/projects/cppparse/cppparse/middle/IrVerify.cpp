// IrVerify.cpp - the IR verifier of a checked run, see IrVerify.hpp.
#include "IrVerify.hpp"
#include "PathUtil.hpp"
#include "Types.hpp"

#include <set>
#include <utility>

namespace cppparse {

namespace {

// where the faults go: the first one ends the check, or (with a tally) every one is counted by its check's text
struct Sink {
    std::string                  first;
    std::map<std::string, long>* tally;
    explicit Sink(std::map<std::string, long>* t) : tally(t) {}
    bool done() const { return !tally && !first.empty(); }
    void fault(const std::string& check, const std::string& where)
    {
        if (tally) { ++(*tally)[check]; return; }
        if (first.empty()) first = check + ": " + where;
    }
};

// the control flow as the instructions say it, in arrays of the verifier's own
struct Graph {
    std::vector<std::vector<int> > succ, pred;
    std::vector<bool>              reached;   // from the entry, through branches and into handlers
    std::vector<int>               idom;      // the immediate dominator of a reached block (the entry: itself); -1
};

bool inRange(const IrFunction& f, const IrOperand& o)
{
    return o.kind == IrOperand::Block && o.id >= 0 && static_cast<size_t>(o.id) < f.blocks.size();
}

void addOnce(std::vector<int>& v, int x)
{
    for (size_t i = 0; i < v.size(); ++i) if (v[i] == x) return;
    v.push_back(x);
}

bool holds(const std::vector<int>& v, int x)
{
    for (size_t i = 0; i < v.size(); ++i) if (v[i] == x) return true;
    return false;
}

std::string at(const IrFunction& f, size_t b, size_t i)
{
    return "B" + intToString(static_cast<int>(b)) + ": " + f.blocks[b].insts[i].str();
}

void buildGraph(const IrFunction& f, Graph& g)
{
    const size_t n = f.blocks.size();
    g.succ.assign(n, std::vector<int>());
    g.pred.assign(n, std::vector<int>());
    g.reached.assign(n, false);
    g.idom.assign(n, -1);
    for (size_t b = 0; b < n; ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            if (in.op != IrInst::Br && in.op != IrInst::CondBr && in.op != IrInst::TryBegin) continue;
            for (size_t a = 0; a < in.args.size(); ++a) if (inRange(f, in.args[a])) addOnce(g.succ[b], in.args[a].id);
        }
    for (size_t b = 0; b < n; ++b)
        for (size_t s = 0; s < g.succ[b].size(); ++s) addOnce(g.pred[static_cast<size_t>(g.succ[b][s])], static_cast<int>(b));
    if (n == 0) return;
    // the reached blocks in reverse postorder, then the dominators by intersection until nothing changes
    std::vector<int> order;
    std::vector<std::pair<int, size_t> > stack;
    stack.push_back(std::make_pair(0, static_cast<size_t>(0)));
    g.reached[0] = true;
    while (!stack.empty()) {
        const int b = stack.back().first;
        const size_t k = stack.back().second;
        const std::vector<int>& succs = g.succ[static_cast<size_t>(b)];
        if (k < succs.size()) {
            stack.back().second = k + 1;
            const int s = succs[k];
            if (!g.reached[static_cast<size_t>(s)]) { g.reached[static_cast<size_t>(s)] = true; stack.push_back(std::make_pair(s, static_cast<size_t>(0))); }
        } else { order.push_back(b); stack.pop_back(); }
    }
    std::vector<int> rpo(n, -1);
    for (size_t i = 0; i < order.size(); ++i) rpo[static_cast<size_t>(order[order.size() - 1 - i])] = static_cast<int>(i);
    g.idom[0] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t k = order.size(); k-- > 0;) {
            const int b = order[k];
            if (b == 0) continue;
            int best = -1;
            const std::vector<int>& preds = g.pred[static_cast<size_t>(b)];
            for (size_t p = 0; p < preds.size(); ++p) {
                int x = preds[p];
                if (g.idom[static_cast<size_t>(x)] < 0) continue;
                if (best < 0) { best = x; continue; }
                int y = best;
                while (x != y) {
                    while (rpo[static_cast<size_t>(x)] > rpo[static_cast<size_t>(y)]) x = g.idom[static_cast<size_t>(x)];
                    while (rpo[static_cast<size_t>(y)] > rpo[static_cast<size_t>(x)]) y = g.idom[static_cast<size_t>(y)];
                }
                best = x;
            }
            if (best >= 0 && g.idom[static_cast<size_t>(b)] != best) { g.idom[static_cast<size_t>(b)] = best; changed = true; }
        }
    }
}

// does block a dominate block b (both reached)?
bool dominates(const Graph& g, int a, int b)
{
    for (;;) {
        if (a == b) return true;
        const int up = g.idom[static_cast<size_t>(b)];
        if (up < 0 || up == b) return false;
        b = up;
    }
}

bool oneOf(const std::string& s, const char* const* names)
{
    for (int i = 0; names[i]; ++i) if (s == names[i]) return true;
    return false;
}

const Type* typeOfOperand(const IrFunction& f, const IrOperand& o)
{
    if (o.type) return o.type;
    return o.kind == IrOperand::Temp ? f.typeOf(o.id) : 0;
}

bool isFloating(const Type* t) { return t && t->isFloating(); }
// a type the checks of kind can speak of: an arithmetic or pointer type (not a class, an array, an unknown one)
bool isPlain(const Type* t) { return t && (t->isArithmetic() || t->isPointer()); }

// ---- check 1: the shape of the blocks ----
void checkBlocks(const IrFunction& f, const Graph& g, Sink& sink)
{
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b) {
        const std::vector<IrInst>& insts = f.blocks[b].insts;
        for (size_t i = 0; i < insts.size(); ++i) {
            const IrInst& in = insts[i];
            int targets = 0;
            for (size_t a = 0; a < in.args.size(); ++a) {
                if (in.args[a].kind != IrOperand::Block) continue;
                ++targets;
                if (!inRange(f, in.args[a])) sink.fault("check 1: a block operand names no block", at(f, b, i));
            }
            if (in.op == IrInst::Br && (in.args.size() != 1 || targets != 1)) sink.fault("check 1: a br without its one target", at(f, b, i));
            if (in.op == IrInst::CondBr && (in.args.size() != 3 || targets != 2 || in.args[0].kind == IrOperand::Block)) sink.fault("check 1: a condbr without a condition and two targets", at(f, b, i));
            if (in.isTerminator() && i + 1 != insts.size()) sink.fault("check 1: an instruction behind a terminator", at(f, b, i));
        }
        if (insts.empty() || !insts.back().isTerminator()) sink.fault("check 1: a block without a terminator", "B" + intToString(static_cast<int>(b)));
    }
    if (!g.pred.empty() && !g.pred[0].empty()) sink.fault("check 1: the entry block has a predecessor", "B" + intToString(g.pred[0][0]));
}

// ---- check 2: phis ----
void checkPhis(const IrFunction& f, const Graph& g, IrForm form, bool strict, IrVerifyCounts* counts, Sink& sink)
{
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b) {
        const std::vector<IrInst>& insts = f.blocks[b].insts;
        bool other = false;   // an instruction that is no phi stood before
        for (size_t i = 0; i < insts.size(); ++i) {
            const IrInst& in = insts[i];
            if (in.op != IrInst::Phi) { if (in.op != IrInst::Nop) other = true; continue; }
            if (form != IrFormSsa) { sink.fault("check 2: a phi outside SSA form", at(f, b, i)); continue; }
            if (other) sink.fault("check 2: a phi behind another instruction", at(f, b, i));
            if (in.args.size() % 2 != 0 || in.dst < 0) { sink.fault("check 2: a phi that is not pairs of a value and a block", at(f, b, i)); continue; }
            std::vector<int> from;
            bool paired = true;
            for (size_t a = 0; a + 1 < in.args.size(); a += 2) {
                if (!inRange(f, in.args[a + 1])) { paired = false; break; }
                if (holds(from, in.args[a + 1].id)) sink.fault("check 2: a phi with two values for one predecessor", at(f, b, i));
                from.push_back(in.args[a + 1].id);
            }
            if (!paired) { sink.fault("check 2: a phi that is not pairs of a value and a block", at(f, b, i)); continue; }
            for (size_t k = 0; k < from.size(); ++k) {
                if (holds(g.pred[b], from[k])) continue;
                if (strict) sink.fault("check 2: a phi with a value for a block that is no predecessor", at(f, b, i));
                else if (counts) ++counts->stalePhiValues;
            }
            for (size_t p = 0; p < g.pred[b].size(); ++p)
                if (g.reached[static_cast<size_t>(g.pred[b][p])] && !holds(from, g.pred[b][p])) sink.fault("check 2: a phi without a value for a predecessor", at(f, b, i));
        }
    }
}

// ---- checks 3 and 4: definitions and uses ----
void checkDefinitions(const IrFunction& f, const Graph& g, IrForm form, Sink& sink)
{
    std::map<int, int> count;
    std::map<int, std::pair<int, int> > where;   // a temporary's first definition: block, index
    for (size_t b = 0; b < f.blocks.size(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const int d = f.blocks[b].insts[i].dst;
            if (d < 0) continue;
            if (++count[d] == 1) where[d] = std::make_pair(static_cast<int>(b), static_cast<int>(i));
            else if (form != IrFormAfterSsa) sink.fault("check 3: a temporary with two definitions", at(f, b, i));
        }
    if (sink.done()) return;
    if (form == IrFormAfterSsa) {
        for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b) {
            const std::vector<IrInst>& insts = f.blocks[b].insts;
            std::set<int> redefined;   // phi results the block's copies have set so far
            for (size_t i = 0; i < insts.size(); ++i) {
                const IrInst& in = insts[i];
                for (size_t a = 0; a < in.args.size(); ++a)
                    if (in.args[a].kind == IrOperand::Temp && redefined.count(in.args[a].id)) sink.fault("check 3b: a phi result is read behind the copy that redefines it in the block", at(f, b, i));
                if (in.dst < 0 || count[in.dst] < 2) continue;
                redefined.insert(in.dst);
                if (in.op != IrInst::Copy && in.op != IrInst::Const && in.op != IrInst::FConst) { sink.fault("check 3: a temporary with several definitions, one of them no copy or constant", at(f, b, i)); continue; }
                // only copies, constants and the terminator stand behind it
                for (size_t k = i + 1; k < insts.size(); ++k) {
                    const IrInst& x = insts[k];
                    if (x.op == IrInst::Copy || x.op == IrInst::Const || x.op == IrInst::FConst || x.op == IrInst::Nop || x.isTerminator()) continue;
                    sink.fault("check 3: a copy into a phi result that does not stand at the end of its block", at(f, b, i));
                    break;
                }
            }
        }
    }
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b) {
        if (!g.reached[b]) continue;
        const std::vector<IrInst>& insts = f.blocks[b].insts;
        for (size_t i = 0; i < insts.size(); ++i) {
            const IrInst& in = insts[i];
            for (size_t a = 0; a < in.args.size(); ++a) {
                if (in.args[a].kind != IrOperand::Temp) continue;
                const std::map<int, std::pair<int, int> >::const_iterator d = where.find(in.args[a].id);
                if (d == where.end()) { sink.fault("check 4: a temporary without a definition", at(f, b, i)); continue; }
                if (form == IrFormAfterSsa) continue;
                const int db = d->second.first, di = d->second.second;
                if (in.op == IrInst::Phi) {
                    // used at the end of the predecessor the value comes from
                    if (a + 1 >= in.args.size() || !inRange(f, in.args[a + 1])) continue;
                    const int p = in.args[a + 1].id;
                    if (!g.reached[static_cast<size_t>(p)]) continue;
                    if (!g.reached[static_cast<size_t>(db)] || !dominates(g, db, p)) sink.fault("check 4: a phi's value is not defined on the way from its predecessor", at(f, b, i));
                    continue;
                }
                if (db == static_cast<int>(b)) { if (di >= static_cast<int>(i)) sink.fault("check 4: a temporary is used before its definition", at(f, b, i)); }
                else if (!g.reached[static_cast<size_t>(db)] || !dominates(g, db, static_cast<int>(b))) sink.fault("check 4: a definition does not dominate its use", at(f, b, i));
            }
        }
    }
}

// ---- check 5: operations and the kinds of their operands ----
const char* const kBin[] = { "add", "sub", "mul", "sdiv", "udiv", "srem", "urem", "shl", "ashr", "lshr", "and", "or", "xor", "fadd", "fsub", "fmul", "fdiv", 0 };
const char* const kUn[] = { "neg", "fneg", "not", 0 };
const char* const kCmp[] = { "eq", "ne", "slt", "sle", "sgt", "sge", "ult", "ule", "ugt", "uge", "feq", "fne", "flt", "fle", "fgt", "fge", 0 };
const char* const kConv[] = { "sext", "zext", "trunc", "sitofp", "uitofp", "fptosi", "fpext", "fptrunc", "ptrtoint", "inttoptr", "bitcast", 0 };

void checkOperations(const IrFunction& f, Sink& sink)
{
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            const char* const* names = 0;
            size_t operands = 0;
            if (in.op == IrInst::Bin) { names = kBin; operands = 2; }
            else if (in.op == IrInst::Un) { names = kUn; operands = 1; }
            else if (in.op == IrInst::Cmp) { names = kCmp; operands = 2; }
            else if (in.op == IrInst::Conv) { names = kConv; operands = 1; }
            else continue;
            if (!oneOf(in.sub, names)) { sink.fault("check 5: a sub-operation the instruction does not know", at(f, b, i)); continue; }
            if (in.args.size() != operands || in.dst < 0) { sink.fault("check 5: an operation without its operands or its result", at(f, b, i)); continue; }
            const Type* const a0 = typeOfOperand(f, in.args[0]);
            const Type* const a1 = operands == 2 ? typeOfOperand(f, in.args[1]) : 0;
            const bool floating = in.sub[0] == 'f' && in.op != IrInst::Conv;   // fadd, fneg, feq, ...
            if (in.op != IrInst::Conv) {
                if (floating) {
                    if ((isPlain(a0) && !isFloating(a0)) || (isPlain(a1) && !isFloating(a1))) sink.fault("check 5: a floating operation on an operand that is not floating", at(f, b, i));
                } else if (isFloating(a0) || isFloating(a1)) sink.fault("check 5: an integer operation on a floating operand", at(f, b, i));
                if (in.op == IrInst::Cmp) { if (in.type && in.type->kind != Type::Bool) sink.fault("check 5: a comparison whose result is not bool", at(f, b, i)); }
                else if (isPlain(in.type) && isFloating(in.type) != floating) sink.fault("check 5: an operation whose result is not of its kind", at(f, b, i));
                continue;
            }
            // a conversion: from the kind and to the kind its name says
            const Type* const to = in.type;
            if (!isPlain(a0) || !isPlain(to)) continue;
            const bool ff = isFloating(a0), tf = isFloating(to);
            bool ok = true;
            if (in.sub == "sext" || in.sub == "zext" || in.sub == "trunc") ok = !ff && !tf;
            else if (in.sub == "sitofp" || in.sub == "uitofp") ok = !ff && tf;
            else if (in.sub == "fptosi") ok = ff && !tf;
            else if (in.sub == "fpext" || in.sub == "fptrunc") ok = ff && tf;
            if (!ok) sink.fault("check 5: a conversion from or to a kind its name does not say", at(f, b, i));
        }
}

// ---- check 6: locals ----
// the temporaries reachable code needs: the operands of what has an effect (a store, a branch, a call, a volatile
// load: all that is not a mere computation or load), and of what computes a needed temporary
void neededTemps(const IrFunction& f, const Graph& g, std::set<int>& needed)
{
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t b = f.blocks.size(); b-- > 0;) {
            if (!g.reached[b]) continue;
            for (size_t i = f.blocks[b].insts.size(); i-- > 0;) {
                const IrInst& in = f.blocks[b].insts[i];
                const bool effect = in.dst < 0 || in.isVolatile || !(in.pure() || in.readsMemory());
                if (!effect && !needed.count(in.dst)) continue;
                for (size_t a = 0; a < in.args.size(); ++a)
                    if (in.args[a].kind == IrOperand::Temp && needed.insert(in.args[a].id).second) changed = true;
            }
        }
    }
}

void checkLocals(const IrFunction& f, const Graph& g, IrVerifyCounts* counts, Sink& sink)
{
    // the temporaries that hold a constant and nothing else: what a constructed flag is stored
    std::set<int> constant, other, needed;
    bool haveNeeded = false;
    for (size_t b = 0; b < f.blocks.size(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            if (in.dst < 0) continue;
            if (in.op == IrInst::Const) constant.insert(in.dst); else other.insert(in.dst);
        }
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            if (in.op != IrInst::AddrLocal && in.op != IrInst::LoadLocal && in.op != IrInst::StoreLocal) continue;
            if (in.args.empty() || in.args[0].kind != IrOperand::Local || in.args[0].id < 0 || static_cast<size_t>(in.args[0].id) >= f.locals.size()) { sink.fault("check 6: an instruction on a local that names none", at(f, b, i)); continue; }
            const IrLocal& l = f.locals[static_cast<size_t>(in.args[0].id)];
            if (in.op == IrInst::AddrLocal) { if (!l.addressTaken) sink.fault("check 6: the address of a local that is not marked address-taken", at(f, b, i)); continue; }
            // (a promoted parameter's value on entry is the load toSsa puts into the entry block; toSsa renames what
            // the entry reaches, so a block nothing reaches keeps its loads and stores, which never run)
            if (l.promoted && g.reached[b] && in.op == IrInst::StoreLocal) sink.fault("check 6: a store to a promoted local", at(f, b, i));
            if (l.promoted && g.reached[b] && in.op == IrInst::LoadLocal && !(l.isParam && b == 0)) {
                if (!haveNeeded) { neededTemps(f, g, needed); haveNeeded = true; }
                if (needed.count(in.dst)) sink.fault("check 6: a load of a promoted local that is not a parameter's value on entry", at(f, b, i));
                else if (counts) ++counts->deadLoads;
            }
            // (check 5: the value loaded or stored is of the local's kind and size)
            const Type* const value = in.op == IrInst::LoadLocal ? in.type : (in.args.size() == 2 ? typeOfOperand(f, in.args[1]) : 0);
            if (isPlain(value) && isPlain(l.type) && (isFloating(value) != isFloating(l.type) || value->builtinSize() != l.type->builtinSize())) sink.fault("check 5: a local is loaded or stored as a value of another kind or size", at(f, b, i));
            if (in.op == IrInst::StoreLocal && l.ehFlag) {
                const bool isConstant = in.args.size() == 2 && (in.args[1].kind == IrOperand::Imm ||
                                        (in.args[1].kind == IrOperand::Temp && constant.count(in.args[1].id) && !other.count(in.args[1].id)));
                if (!isConstant) sink.fault("check 6: a constructed flag is stored something that is no constant", at(f, b, i));
            }
        }
}

// ---- check 7: try regions ----
void checkRegions(const IrFunction& f, const Graph& g, IrForm form, Sink& sink)
{
    const size_t n = f.blocks.size();
    std::vector<bool> entry(n, false);   // a handler's entry
    bool any = false;
    for (size_t b = 0; b < n; ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            if (in.op != IrInst::TryBegin) continue;
            any = true;
            for (size_t a = 0; a < in.args.size(); ++a) if (inRange(f, in.args[a])) entry[static_cast<size_t>(in.args[a].id)] = true;
        }
    if (any && !f.hasTry) sink.fault("check 7: a try region in a function that says it has none", f.name);
    if (!any || sink.done()) return;
    // a handler's entry is reached through a trybegin only
    for (size_t b = 0; b < n; ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            if (in.op != IrInst::Br && in.op != IrInst::CondBr) continue;
            for (size_t a = 0; a < in.args.size(); ++a)
                if (inRange(f, in.args[a]) && entry[static_cast<size_t>(in.args[a].id)]) sink.fault("check 7: a branch into a handler's entry", at(f, b, i));
        }
    // the regions open on entering each block, the same on every way
    std::vector<bool> known(n, false);
    std::vector<std::vector<long> > open(n);
    std::vector<int> work;
    if (n) { known[0] = true; work.push_back(0); }
    while (!work.empty() && !sink.done()) {
        const size_t b = static_cast<size_t>(work.back());
        work.pop_back();
        std::vector<long> now = open[b];
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            const bool branch = in.op == IrInst::Br || in.op == IrInst::CondBr;
            if (in.op == IrInst::TryEnd) {
                if (now.empty() || now.back() != in.extra) sink.fault("check 7: a tryend that does not close the innermost open region", at(f, b, i));
                else now.pop_back();
                continue;
            }
            if (!branch && in.op != IrInst::TryBegin) continue;
            // (into a handler: the regions open before its trybegin)
            for (size_t a = 0; a < in.args.size(); ++a) {
                if (!inRange(f, in.args[a])) continue;
                const size_t t = static_cast<size_t>(in.args[a].id);
                if (!known[t]) { known[t] = true; open[t] = now; work.push_back(static_cast<int>(t)); }
                else if (open[t] != now) sink.fault("check 7: a block is reached with other regions open than on another way", at(f, b, i));
            }
            if (in.op == IrInst::TryBegin) now.push_back(in.extra);
        }
    }
    if (form != IrFormAfterSsa || sink.done()) return;
    // after SSA: a handler reads only temporaries it computes itself or the entry computes before the first trybegin
    std::vector<bool> handler(n, false);
    for (size_t b = 0; b < n; ++b) if (entry[b] && !handler[b]) { handler[b] = true; work.push_back(static_cast<int>(b)); }
    while (!work.empty()) {
        const size_t b = static_cast<size_t>(work.back());
        work.pop_back();
        for (size_t s = 0; s < g.succ[b].size(); ++s) {
            const size_t t = static_cast<size_t>(g.succ[b][s]);
            if (!handler[t]) { handler[t] = true; work.push_back(static_cast<int>(t)); }
        }
    }
    size_t firstTry = 0;
    while (firstTry < f.blocks[0].insts.size() && f.blocks[0].insts[firstTry].op != IrInst::TryBegin) ++firstTry;
    std::set<int> allowed, forbidden;
    for (size_t b = 0; b < n; ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const int d = f.blocks[b].insts[i].dst;
            if (d < 0) continue;
            if (handler[b] || (b == 0 && i < firstTry)) allowed.insert(d); else forbidden.insert(d);
        }
    for (size_t b = 0; b < n && !sink.done(); ++b) {
        if (!handler[b]) continue;
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            for (size_t a = 0; a < in.args.size(); ++a)
                if (in.args[a].kind == IrOperand::Temp && (forbidden.count(in.args[a].id) || !allowed.count(in.args[a].id))) sink.fault("check 7: a handler reads a temporary computed after a trybegin outside it", at(f, b, i));
        }
    }
}

bool isAccess(const IrInst& in)
{
    return in.op == IrInst::LoadLocal || in.op == IrInst::LoadGlobal || in.op == IrInst::LoadMem ||
           in.op == IrInst::StoreLocal || in.op == IrInst::StoreGlobal || in.op == IrInst::StoreMem;
}

// ---- checks 8 and 9: calls, the volatile mark ----
void checkCalls(const IrFunction& f, const std::map<std::string, IrFunction*>* unit, Sink& sink)
{
    for (size_t b = 0; b < f.blocks.size() && !sink.done(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
            const IrInst& in = f.blocks[b].insts[i];
            // (IrGen marks an instruction by its type: a call that returns a volatile type, a constant of one)
            if (in.isVolatile && !isAccess(in) && in.op != IrInst::Call && in.op != IrInst::VCall && in.op != IrInst::Const && in.op != IrInst::FConst)
                sink.fault("check 9: the volatile mark on an instruction that is no load, store, call or constant", at(f, b, i));
            if (in.op == IrInst::VCall && in.nothrow) sink.fault("check 8: a virtual call marked nothrow", at(f, b, i));
            if (in.op != IrInst::Call || !unit || in.variadic) continue;
            const std::map<std::string, IrFunction*>::const_iterator c = unit->find(in.sub);
            if (c == unit->end() || !c->second || c->second->variadic) continue;
            if (static_cast<int>(in.args.size()) != c->second->paramCount) sink.fault("check 8: a call with another number of arguments than its callee has parameters", at(f, b, i));
        }
}

// ---- check 10: -g's one definitions, behind the last pass ----
void checkDebugTemps(const IrFunction& f, Sink& sink)
{
    if (f.debugTemps.empty()) return;
    std::set<int> defined;
    for (size_t b = 0; b < f.blocks.size(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) if (f.blocks[b].insts[i].dst >= 0) defined.insert(f.blocks[b].insts[i].dst);
    for (std::map<int, IrDebugTemp>::const_iterator d = f.debugTemps.begin(); d != f.debugTemps.end() && !sink.done(); ++d) {
        const std::string what = "local" + intToString(d->first) + " = t" + intToString(d->second.temp);
        if (d->first < 0 || static_cast<size_t>(d->first) >= f.locals.size()) sink.fault("check 10: debugTemps names a local the function has not", what);
        else if (!defined.count(d->second.temp)) sink.fault("check 10: debugTemps names a temporary without a definition", what);
    }
}

// ---- counted only ----
void countOnly(const IrFunction& f, const Graph& g, IrVerifyCounts& counts)
{
    for (size_t b = 0; b < f.blocks.size(); ++b) {
        const IrBlock& blk = f.blocks[b];
        bool same = blk.succs.size() == g.succ[b].size() && blk.preds.size() == g.pred[b].size();
        for (size_t s = 0; same && s < blk.succs.size(); ++s) same = holds(g.succ[b], blk.succs[s]);
        for (size_t p = 0; same && p < blk.preds.size(); ++p) same = holds(g.pred[b], blk.preds[p]);
        if (!same) ++counts.staleLists;
        for (size_t i = 0; i < blk.insts.size(); ++i)
            for (size_t a = 0; a < blk.insts[i].args.size(); ++a) {
                const IrOperand& o = blk.insts[i].args[a];
                if (o.kind != IrOperand::Imm || !o.type || !o.type->isIntegral()) continue;
                const int size = o.type->builtinSize();
                if (size != 1 && size != 2) continue;   // (an immediate is a long: every one fits four bytes)
                const long low = -(1L << (8 * size - 1)), high = (1L << (8 * size)) - 1;
                if (o.ival < low || o.ival > high) ++counts.immediates;
            }
    }
}

} // namespace

std::string verifyIr(const IrFunction& f, IrForm form, const std::map<std::string, IrFunction*>* unit, bool last, bool strictPhis,
                     IrVerifyCounts* counts, std::map<std::string, long>* tally)
{
    Sink sink(tally);
    Graph g;
    buildGraph(f, g);
    if (counts) { ++counts->checks; countOnly(f, g, *counts); }
    checkBlocks(f, g, sink);
    if (!sink.done()) checkPhis(f, g, form, strictPhis, counts, sink);
    if (!sink.done()) checkDefinitions(f, g, form, sink);
    if (!sink.done()) checkOperations(f, sink);
    if (!sink.done()) checkLocals(f, g, counts, sink);
    if (!sink.done()) checkRegions(f, g, form, sink);
    if (!sink.done()) checkCalls(f, unit, sink);
    if (!sink.done() && last) checkDebugTemps(f, sink);
    return sink.first;
}

int countVolatile(const IrFunction& f)
{
    int n = 0;
    for (size_t b = 0; b < f.blocks.size(); ++b)
        for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) if (f.blocks[b].insts[i].isVolatile && isAccess(f.blocks[b].insts[i])) ++n;
    return n;
}

bool breakIr(IrFunction& f, int check, const std::map<std::string, IrFunction*>* unit)
{
    if (f.blocks.empty() || f.blocks[0].insts.empty()) return false;
    std::vector<IrInst>& entry = f.blocks[0].insts;
    switch (check) {
    case 1:   // the entry block loses its terminator
        if (!entry.back().isTerminator()) return false;
        entry.pop_back();
        return true;
    case 2: { // a phi in plain form
        IrInst p; p.op = IrInst::Phi; p.dst = f.newTemp(0);
        entry.insert(entry.begin(), p);
        return true;
    }
    case 3:   // a temporary defined twice
        for (size_t b = 0; b < f.blocks.size(); ++b)
            for (size_t i = 0; i < f.blocks[b].insts.size(); ++i)
                if (f.blocks[b].insts[i].dst >= 0) { const IrInst twice = f.blocks[b].insts[i]; f.blocks[b].insts.insert(f.blocks[b].insts.begin() + static_cast<long>(i), twice); return true; }
        return false;
    case 4: { // a temporary that nothing defines
        IrInst c; c.op = IrInst::Copy; c.dst = f.newTemp(0); c.args.push_back(IrOperand::temp(f.nextTemp + 1000, 0));
        entry.insert(entry.begin(), c);
        return true;
    }
    case 5:   // an operation no table knows
        for (size_t b = 0; b < f.blocks.size(); ++b)
            for (size_t i = 0; i < f.blocks[b].insts.size(); ++i)
                if (f.blocks[b].insts[i].op == IrInst::Bin) { f.blocks[b].insts[i].sub = "bogus"; return true; }
        return false;
    case 6:   // the address of a local that is not address-taken
        for (size_t l = 0; l < f.locals.size(); ++l) {
            if (f.locals[l].addressTaken) continue;
            IrInst a; a.op = IrInst::AddrLocal; a.dst = f.newTemp(0); a.args.push_back(IrOperand::local(static_cast<int>(l), f.locals[l].type));
            entry.insert(entry.begin(), a);
            return true;
        }
        return false;
    case 7: { // a region the function does not own up to; where it has regions, a tryend that closes none
        IrInst t; t.op = f.hasTry ? IrInst::TryEnd : IrInst::TryBegin; t.extra = 9999;
        entry.insert(entry.begin(), t);
        return true;
    }
    case 8:   // a call of a function of the unit with an argument too few
        if (!unit) return false;
        for (size_t b = 0; b < f.blocks.size(); ++b)
            for (size_t i = 0; i < f.blocks[b].insts.size(); ++i) {
                IrInst& in = f.blocks[b].insts[i];
                if (in.op != IrInst::Call || in.variadic || in.args.empty()) continue;
                const std::map<std::string, IrFunction*>::const_iterator c = unit->find(in.sub);
                if (c == unit->end() || !c->second || c->second->variadic) continue;
                in.args.pop_back();
                return true;
            }
        return false;
    case 9:   // the volatile mark on a branch
        if (!entry.back().isTerminator()) return false;
        entry.back().isVolatile = true;
        return true;
    default:
        return false;
    }
}

} // namespace cppparse
