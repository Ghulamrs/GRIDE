// Simplify.cpp - 2026-12-27 - G. R. Akhtar
// The same program in fewer instructions: copies followed to what they copy, constants worked out, what
// is reached through the address of a slot read and written as the slot, what was computed before on every
// way here taken from there, a test already made not made again, and what nobody reads removed.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"
#include "Known.h"

#include <cstring>
#include <map>
#include <tuple>

namespace shalimar {

namespace {

bool fits(std::int64_t value) { return value >= -2147483647 - 1 && value <= 2147483647; }

class Simplifier {
public:
    Simplifier(IrFunction& function, bool matrices) : fn_(function), matrices_(matrices) {}

    bool run() {
        count();
        follow();
        count();
        for (std::vector<IrBlock>::size_type b = 0; b < fn_.blocks.size(); ++b) within(static_cast<int>(b));
        count();
        fold();
        number();
        sweep();
        if (changed_) tidy(fn_);
        return changed_;
    }

private:
    IrFunction&       fn_;
    const bool        matrices_;   // the function holds a matrix: see Optimizer.cpp
    bool              changed_ = false;
    std::vector<int>  assigned_, read_;
    std::vector<int>  readIn_;   // the one block a temporary is read in; -1 for several, -2 for none

    // ---- what is known of each temporary ----

    struct Made {
        IrInst::Op   op;
        std::int64_t value = 0;
        int          a = -1, b = -1;

        Made() : op(IrInst::Stop) {}
    };
    std::vector<Made> made_;   // of a steady temporary: the instruction that assigns it

    void count() {
        const Counts counts(fn_);
        assigned_ = counts.assigned;
        read_ = counts.read;
        readIn_.assign(fn_.temps.size(), -2);
        made_.assign(fn_.temps.size(), Made());
        for (std::vector<IrBlock>::size_type b = 0; b < fn_.blocks.size(); ++b) {
            for (const IrInst& inst : fn_.blocks[b]) {
                for (int arg : inst.args) readIn_[arg] = readIn_[arg] == -2 || readIn_[arg] == static_cast<int>(b) ? static_cast<int>(b) : -1;
                if (inst.dst < 0 || assigned_[inst.dst] != 1) continue;
                Made& made = made_[inst.dst];
                made.op = inst.op;
                made.value = inst.value;
                made.a = inst.args.size() > 0 ? inst.args[0] : -1;
                made.b = inst.args.size() > 1 ? inst.args[1] : -1;
            }
        }
    }

    // A temporary with one value wherever it is read: assigned once, or a parameter left as it came.
    bool isSteady(int temp) const { return assigned_[temp] <= 1; }
    bool isConstant(int temp) const { return temp >= 0 && assigned_[temp] == 1 && made_[temp].op == IrInst::Const; }
    std::int64_t valueOf(int temp) const { return made_[temp].value; }
    bool isTruth(int temp) const {
        return assigned_[temp] == 1 && ((made_[temp].op >= IrInst::Eq && made_[temp].op <= IrInst::Below) ||
                                        (isConstant(temp) && (valueOf(temp) == 0 || valueOf(temp) == 1)));
    }

    void erase(const std::vector<bool>& dead, IrBlock& block) {
        IrBlock kept;
        for (std::vector<IrInst>::size_type i = 0; i < block.size(); ++i)
            if (!dead[i]) kept.push_back(block[i]);
        block.swap(kept);
        changed_ = true;
    }

    // ---- copies ----

    // A steady copy of a steady temporary is that temporary, everywhere.
    void follow() {
        std::vector<int> stands(fn_.temps.size(), -1);
        for (const IrBlock& block : fn_.blocks)
            for (const IrInst& inst : block)
                if (inst.op == IrInst::Copy && assigned_[inst.dst] == 1 && isSteady(inst.args[0]) && inst.dst != inst.args[0])
                    stands[inst.dst] = inst.args[0];
        for (IrBlock& block : fn_.blocks) {
            for (IrInst& inst : block) {
                for (int& arg : inst.args) {
                    int steps = 0;
                    while (stands[arg] >= 0 && steps++ < 64) { arg = stands[arg]; changed_ = true; }
                }
            }
        }
    }

    // Within a block: a temporary that copies a variable is the variable until that is assigned again, and a
    // value made only to be put in a variable is made in it.
    void within(int b) {
        IrBlock& block = fn_.blocks[b];
        std::map<int, int> copies;    // the temporary, and the variable it still equals
        std::map<int, int> madeAt;    // a steady temporary, and where in the block it is assigned
        std::map<int, int> touched;   // a variable, and where it was last read or assigned
        std::vector<bool> dead(block.size(), false);
        bool any = false;

        for (std::vector<IrInst>::size_type i = 0; i < block.size(); ++i) {
            IrInst& inst = block[i];
            const int at = static_cast<int>(i);
            for (int& arg : inst.args) {
                const auto found = copies.find(arg);
                if (found != copies.end()) { arg = found->second; changed_ = true; }
                if (!isSteady(arg)) touched[arg] = at;
            }
            if (inst.dst < 0) continue;
            const int dst = inst.dst;

            if (inst.op == IrInst::Copy && !isSteady(dst) && isSteady(inst.args[0])) {
                const int source = inst.args[0];
                const auto from = madeAt.find(source);
                const auto last = touched.find(dst);
                if (from != madeAt.end() && read_[source] == 1 && fn_.temps[source] == fn_.temps[dst] &&
                    (last == touched.end() || last->second <= from->second)) {
                    block[from->second].dst = dst;
                    dead[i] = any = true;
                    madeAt.erase(from);
                }
            }
            if (isSteady(dst)) {
                madeAt[dst] = at;
                if (inst.op == IrInst::Copy && !isSteady(inst.args[0]) && readIn_[dst] == b) copies[dst] = inst.args[0];
                continue;
            }
            touched[dst] = at;
            for (auto each = copies.begin(); each != copies.end();) {
                if (each->second == dst) each = copies.erase(each);
                else ++each;
            }
        }
        if (any) erase(dead, block);
    }

    // ---- constants ----

    void constant(IrInst& inst, std::int64_t value) {
        inst.op = IrInst::Const;
        inst.value = value;
        inst.args.clear();
        inst.target = -1;
        changed_ = true;
    }

    void copy(IrInst& inst, int source) {
        inst.op = IrInst::Copy;
        inst.args.assign(1, source);
        inst.target = -1;
        inst.value = 0;
        changed_ = true;
    }

    void fold() {
        for (IrBlock& block : fn_.blocks)
            for (IrInst& inst : block) fold(inst);
    }

    void fold(IrInst& inst) {
        const int a = inst.args.size() > 0 ? inst.args[0] : -1;
        const int b = inst.args.size() > 1 ? inst.args[1] : -1;
        const bool both = isConstant(a) && isConstant(b);
        const std::int64_t x = isConstant(a) ? valueOf(a) : 0, y = isConstant(b) ? valueOf(b) : 0;
        switch (inst.op) {
        case IrInst::Add: case IrInst::Sub: case IrInst::Mul: {
            const std::int64_t result = inst.op == IrInst::Add ? x + y : inst.op == IrInst::Sub ? x - y : x * y;
            if (both && (inst.kind != IrI32 || fits(result))) constant(inst, result);
            else if (isConstant(b) && y == (inst.op == IrInst::Mul ? 1 : 0)) copy(inst, a);
            else if (isConstant(a) && inst.op != IrInst::Sub && x == (inst.op == IrInst::Mul ? 1 : 0)) copy(inst, b);
            break;
        }
        case IrInst::Div: case IrInst::Rem:
            if (both && y != 0 && y != -1) constant(inst, inst.op == IrInst::Div ? x / y : x % y);
            else if (isConstant(b) && y == 1 && inst.op == IrInst::Div) copy(inst, a);
            break;
        case IrInst::Eq: if (both) constant(inst, x == y); break;
        case IrInst::Ne:
            if (both) constant(inst, x != y);
            else if (isConstant(b) && y == 0 && isTruth(a)) copy(inst, a);
            break;
        case IrInst::Lt: if (both) constant(inst, x < y); break;
        case IrInst::Gt: if (both) constant(inst, x > y); break;
        case IrInst::Le: if (both) constant(inst, x <= y); break;
        case IrInst::Ge: if (both) constant(inst, x >= y); break;
        case IrInst::Below:
            if (both && fn_.temps[a] == IrI32) constant(inst, static_cast<std::uint32_t>(x) < static_cast<std::uint32_t>(y));
            break;
        case IrInst::And: if (both) constant(inst, x & y); break;
        case IrInst::Or:  if (both) constant(inst, x | y); break;
        case IrInst::Sext: if (isConstant(a)) constant(inst, x); break;
        case IrInst::Trunc: if (isConstant(a)) constant(inst, static_cast<std::int32_t>(x)); break;
        case IrInst::Address:
            if (inst.args.size() == 1 && inst.value == 0) copy(inst, a);
            else if (matrices_) reach(inst);
            break;
        case IrInst::LoadMem: case IrInst::StoreMem:
            if (matrices_) {
                reach(inst);
                own(inst);
            }
            break;
        case IrInst::CondBr:
            if (isConstant(a)) {
                inst.op = IrInst::Br;
                if (x == 0) inst.target = inst.otherwise;
                inst.otherwise = -1;
                inst.args.clear();
                changed_ = true;
            } else if (assigned_[a] == 1 && (made_[a].op == IrInst::Ne || made_[a].op == IrInst::Eq) && isConstant(made_[a].b) &&
                       valueOf(made_[a].b) == 0 && isSteady(made_[a].a) && fn_.temps[made_[a].a] == IrI32) {
                if (made_[a].op == IrInst::Eq) std::swap(inst.target, inst.otherwise);
                inst.args[0] = made_[a].a;
                changed_ = true;
            }
            break;
        default:
            break;
        }
    }

    // ---- addresses ----

    // An address a fixed way past another address is that one, so much further on; and an index that is a
    // number is so many bytes. A scale of 1 is left: with an int it says that one byte is moved.
    void reach(IrInst& inst) {
        if (inst.scale > 1 && isConstant(inst.args[1])) {
            inst.value += inst.scale * valueOf(inst.args[1]);
            inst.args.erase(inst.args.begin() + 1);
            inst.scale = 0;
            changed_ = true;
        }
        const int base = inst.args[0];
        if (assigned_[base] != 1 || made_[base].op != IrInst::Address || made_[base].b >= 0 || !isSteady(made_[base].a)) return;
        inst.args[0] = made_[base].a;
        inst.value += made_[base].value;
        changed_ = true;
    }

    // What is read or written at the address of one of the function's own slots is that slot.
    void own(IrInst& inst) {
        const int base = inst.args[0];
        if (inst.scale != 0 || assigned_[base] != 1 || made_[base].op != IrInst::AddrLocal || inst.value % 8 != 0) return;
        const std::int64_t first = made_[base].value, slot = first + inst.value / 8;
        if (slot < first || slot >= first + fn_.spans[first] || fn_.slots[slot] != inst.kind) return;
        if (inst.op == IrInst::StoreMem) inst.args.erase(inst.args.begin());
        else inst.args.clear();
        inst.op = inst.op == IrInst::StoreMem ? IrInst::StoreLocal : IrInst::LoadLocal;
        inst.value = slot;
        inst.region = IrInst::Anywhere;
        changed_ = true;
    }

    // ---- what was computed before ----

    typedef std::tuple<int, int, std::vector<int>, std::int64_t, std::int64_t, int, int, int, std::string> Key;

    struct Numbering {
        std::map<Key, int>  made;      // an instruction, and the steady temporary that holds its result
        std::map<int, int>  settled;   // a condition, and what it is known to be
        std::map<int, int>  versions;  // of the variables, in the block at hand
        std::map<std::int64_t, int> stored;   // how often each slot was stored to
        int                 next = 0;
        int                 anywhere = 0, globals = 0, locals = 0, elements[4] = {0, 0, 0, 0};
    };

    static int elementOf(const IrInst& inst) { return inst.kind == IrF64 ? 1 : inst.kind == IrPtr ? 3 : inst.scale == 1 ? 2 : 0; }

    void number() {
        const Graph graph(fn_);
        std::vector<std::vector<int>> below(fn_.blocks.size());
        for (int b : graph.order)
            if (graph.above[b] >= 0) below[graph.above[b]].push_back(b);
        Numbering numbering;
        number(0, graph, below, numbering);
    }

    static bool isLeft(const IrInst& inst) { return inst.target >= 0 && inst.op != IrInst::Br && inst.op != IrInst::CondBr; }

    // The blocks reached from where a block is left before its end, without passing its end.
    std::vector<bool> leftEarly(int b, const Graph& graph) const {
        std::vector<bool> reached(fn_.blocks.size(), false);
        std::vector<int> open;
        for (const IrInst& inst : fn_.blocks[b])
            if (isLeft(inst)) open.push_back(inst.target);
        while (!open.empty()) {
            const int at = open.back();
            open.pop_back();
            if (at == b || reached[at]) continue;
            reached[at] = true;
            open.insert(open.end(), graph.after[at].begin(), graph.after[at].end());
        }
        return reached;
    }

    void number(int b, const Graph& graph, const std::vector<std::vector<int>>& below, Numbering& numbering) {
        std::vector<Key> added;
        std::vector<std::pair<Key, int>> late;   // made after the block may have been left
        bool mayHaveLeft = false;
        std::vector<int> settled;
        numbering.versions.clear();
        ++numbering.anywhere, ++numbering.globals, ++numbering.locals;
        for (int& element : numbering.elements) ++element;

        // The one way into this block says what its condition was.
        if (graph.before[b].size() == 1) {
            const IrInst& last = fn_.blocks[graph.before[b][0]].back();
            if (last.op == IrInst::CondBr && last.target != last.otherwise && (last.target == b || last.otherwise == b) &&
                isSteady(last.args[0]) && !numbering.settled.count(last.args[0])) {
                numbering.settled[last.args[0]] = last.target == b;
                settled.push_back(last.args[0]);
            }
        }

        for (IrInst& inst : fn_.blocks[b]) {
            if (inst.op == IrInst::CondBr && numbering.settled.count(inst.args[0])) {
                if (!numbering.settled[inst.args[0]]) inst.target = inst.otherwise;
                inst.op = IrInst::Br;
                inst.otherwise = -1;
                inst.args.clear();
                changed_ = true;
                continue;
            }
            Key key;
            const bool known = keyOf(inst, numbering, key);
            changes(inst, numbering);
            if (inst.dst >= 0 && !isSteady(inst.dst)) numbering.versions[inst.dst] = --numbering.next;
            if (matrices_ && keeps(inst)) {   // what was stored is what a load from there gives, until the place may change
                IrInst load = inst;
                load.op = inst.op == IrInst::StoreLocal ? IrInst::LoadLocal : IrInst::LoadMem;
                load.dst = inst.args.back();
                load.args.pop_back();
                if (keyOf(load, numbering, key)) {
                    numbering.made[key] = load.dst;
                    added.push_back(key);
                }
            }
            if (!known) continue;
            const auto found = numbering.made.find(key);
            if (found != numbering.made.end()) {
                copy(inst, found->second);
                inst.scale = 0;
                inst.region = IrInst::Anywhere;
                inst.name.clear();
            } else if (assigned_[inst.dst] == 1) {
                numbering.made[key] = inst.dst;
                added.push_back(key);
                if (mayHaveLeft) late.push_back({key, inst.dst});
            }
            mayHaveLeft = mayHaveLeft || isLeft(inst);
        }
        const std::vector<bool> early = late.empty() ? std::vector<bool>() : leftEarly(b, graph);
        for (int lower : below[b]) {
            const bool isEarly = !early.empty() && early[lower];
            if (isEarly) for (const auto& each : late) numbering.made.erase(each.first);
            number(lower, graph, below, numbering);
            if (isEarly) for (const auto& each : late) numbering.made[each.first] = each.second;
        }
        for (const Key& key : added) numbering.made.erase(key);
        for (int condition : settled) numbering.settled.erase(condition);
    }

    // A store of a steady value of the place's own kind, and not of one byte.
    bool keeps(const IrInst& inst) const {
        if (inst.op != IrInst::StoreLocal && inst.op != IrInst::StoreMem) return false;
        const int value = inst.args.back();
        return assigned_[value] == 1 && fn_.temps[value] == inst.kind && inst.scale != 1;
    }

    // What of memory an instruction may change, for the loads that come after it.
    void changes(const IrInst& inst, Numbering& numbering) const {
        if (inst.op == IrInst::Call && !onlyAnswers(inst.name)) {
            ++numbering.anywhere, ++numbering.globals, ++numbering.locals;
            for (int& element : numbering.elements) ++element;
        } else if (inst.op == IrInst::StoreMem && inst.region == IrInst::Element) {
            ++numbering.elements[elementOf(inst)], ++numbering.anywhere;
        } else if (inst.op == IrInst::StoreMem && inst.region == IrInst::Anywhere) {
            ++numbering.anywhere, ++numbering.globals, ++numbering.locals;
            for (int& element : numbering.elements) ++element;
        } else if (inst.op == IrInst::StoreMem) {
            ++numbering.anywhere;
        } else if (inst.op == IrInst::StoreGlobal) {
            ++numbering.globals, ++numbering.anywhere;
        } else if (inst.op == IrInst::StoreLocal) {   // a slot is reached by its number alone, or by an address: see 'anywhere'
            ++(matrices_ ? numbering.stored[inst.value] : numbering.locals), ++numbering.anywhere;
        }
    }

    bool keyOf(const IrInst& inst, Numbering& numbering, Key& key) const {
        if (inst.dst < 0) return false;
        int memory = 0, own = 0;
        switch (inst.op) {
        case IrInst::LoadMem:
            memory = inst.region == IrInst::Header ? 0 : inst.region == IrInst::Element ? numbering.elements[elementOf(inst)]
                   : numbering.anywhere;
            break;
        case IrInst::LoadGlobal: memory = numbering.globals; break;
        case IrInst::LoadLocal:  memory = numbering.locals; own = numbering.stored[inst.value]; break;
        case IrInst::Bytes: case IrInst::Add: case IrInst::Sub: case IrInst::Mul: break;
        default:
            if (!isPure(inst) || inst.op == IrInst::Copy) return false;
        }
        std::vector<int> args;
        for (int arg : inst.args) {
            if (isSteady(arg)) { args.push_back(arg); continue; }
            int& version = numbering.versions[arg];
            if (version == 0) version = --numbering.next;
            args.push_back(version);
        }
        std::int64_t bits = 0;
        std::memcpy(&bits, &inst.real, sizeof bits);
        key = Key(inst.op, inst.kind, args, inst.value, bits, inst.scale * 8 + inst.region, memory, own, inst.name);
        return true;
    }

    // ---- what nobody reads ----

    bool isMissed(const IrInst& inst) const {
        switch (inst.op) {
        case IrInst::LoadMem: case IrInst::LoadLocal: case IrInst::LoadGlobal: case IrInst::Bytes: return false;
        case IrInst::Call: return !onlyAnswers(inst.name);
        default: return !isPure(inst);
        }
    }

    void sweep() {
        const Graph graph(fn_);
        const Liveness liveness(fn_, graph);
        for (std::vector<IrBlock>::size_type b = 0; b < fn_.blocks.size(); ++b) {
            IrBlock& block = fn_.blocks[b];
            std::vector<bool> alive = liveness.out[b];
            std::vector<bool> dead(block.size(), false);
            bool any = false;
            for (std::vector<IrInst>::size_type i = block.size(); i-- > 0;) {
                const IrInst& inst = block[i];
                if (inst.dst >= 0 && !alive[inst.dst] && !isMissed(inst)) { dead[i] = any = true; continue; }
                if (inst.op == IrInst::Copy && inst.dst == inst.args[0]) { dead[i] = any = true; continue; }
                if (inst.dst >= 0) alive[inst.dst] = false;
                for (int arg : inst.args) alive[arg] = true;
            }
            if (any) erase(dead, block);
        }
    }
};

}

bool simplify(IrFunction& function, bool matrices) {
    return Simplifier(function, matrices).run();
}

}
