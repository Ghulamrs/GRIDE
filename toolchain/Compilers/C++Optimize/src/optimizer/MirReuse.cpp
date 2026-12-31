// **An expression computed once** (value numbering over the pseudos, before the allocator): where an instruction makes
// a value an earlier one on the only way here has made, the first is kept in a pseudo of its own and the second copies
// it. The kept value has a frame slot, as a promoted local has, so where registers run short it is stored and loaded.

#include "MirReuse.h"

#include "OptPasses.h"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

namespace mir {

using namespace opt;

namespace {

// Longer functions than this are left alone: the tables are copied down the blocks.
const std::size_t kLongest = 30000;
// What a value must have cost to be worth keeping, in instructions; more where a call lies between.
const int kWorth = 3, kWorthOverCall = 5;

bool whole(const Operand &o) { return o.kind == Operand::Register && o.reg.width >= 4 && (o.reg.id < kGprs || isPseudo(o.reg.id)); }

class Reuse {
public:
    explicit Reuse(Function &fn) : fn_(fn), s_(fn.stream), f_(fn.flow) {}

    bool run() {
        if (s_.size() > kLongest) return false;
        findFlagsDead();
        const int nb = static_cast<int>(f_.blocks.size());
        std::vector<State> out(nb);
        std::vector<bool> walked(nb, false);
        // A block entered one way starts where that way ended; the walk goes down those chains.
        for (int b = 0; b < nb; ++b) {
            if (onlyWay(b) >= 0) continue;
            std::vector<int> work(1, b);
            while (!work.empty()) {
                const int at = work.back();
                work.pop_back();
                const int from = onlyWay(at);
                State st;
                if (from >= 0) st = out[from];
                walk(at, st);
                walked[at] = true;
                for (int e : f_.blocks[at].succs) {
                    const int to = f_.edges[e].to;
                    if (to != Edge::kExit && !walked[to] && onlyWay(to) == at) work.push_back(to);
                }
                if (!work.empty()) out[at] = st;
            }
        }
        dropUnread();
        return keep();
    }

private:
    typedef std::tuple<std::string, int, long long, long long, std::string> Key;
    struct Made { int entry; int reg; int calls; };
    struct State {
        std::map<int, int> holds;       // register or pseudo -> the number of its value
        std::map<int, Made> made;       // a value's number -> where this path made it
        int calls = 0;
    };
    struct Again { int entry; int value; int first; bool wanted; };

    Function &fn_;
    Stream &s_;
    Flow &f_;
    std::map<Key, int> numbers_;
    std::vector<int> cost_ = std::vector<int>(1, 0);
    std::vector<bool> flagsDead_;
    std::vector<Again> again_;
    std::map<int, int> againAt_;        // entry -> its place in again_

    int onlyWay(int b) const {
        const Block &blk = f_.blocks[b];
        if (b == 0 || blk.preds.size() != 1 || f_.edges[blk.preds[0]].kind == Edge::Eh) return -1;
        const int from = f_.edges[blk.preds[0]].from;
        return from == b ? -1 : from;
    }

    void findFlagsDead() {
        f_.live(s_);
        flagsDead_.assign(s_.size(), false);
        for (int b = 0; b < static_cast<int>(f_.blocks.size()); ++b) {
            Live live = f_.blocks[b].out;
            for (int k = f_.blocks[b].end - 1; k >= f_.blocks[b].begin; --k) {
                if (s_[k].kind != Entry::Ins || s_[k].dead) continue;
                f_.joinPads(b, k, live);
                flagsDead_[k] = !live.flags;
                live.step(f_.effects[k]);
            }
        }
    }

    int fresh() { cost_.push_back(0); return static_cast<int>(cost_.size()) - 1; }
    int number(const Key &key, int cost) {
        const auto it = numbers_.find(key);
        if (it != numbers_.end()) return it->second;
        const int v = fresh();
        cost_[v] = cost;
        numbers_[key] = v;
        return v;
    }
    int constant(long long v) { return number(Key("$", 8, v, 0, ""), 0); }
    int valueOf(State &st, int reg) {
        const auto it = st.holds.find(reg);
        if (it != st.holds.end()) return it->second;
        return st.holds[reg] = fresh();
    }

    // The number of what an instruction leaves in its destination; -1 for what this does not follow.
    int result(const Instr &i, State &st) {
        if (i.operands != 2 || !whole(i.b)) return -1;
        const int w = i.b.reg.width;
        const Opcode &op = opcodeOf(i.m);
        if (i.m == "lea") {
            if (i.a.kind == Operand::RipSymbol) return number(Key("lea", 8, 0, 0, i.a.text), 1);
            if (!i.a.isMem() || i.a.reg.id < 0) return -1;
            const long long base = i.a.reg.id == RBP ? -1 : valueOf(st, i.a.reg.id);
            const long long index = i.a.indexed() ? valueOf(st, i.a.index.id) * 16LL + i.a.scale : 0;
            return number(Key("lea" + std::to_string(w), static_cast<int>(i.a.disp), base, index, ""), 1 + costOf(base) + costOf(index / 16));
        }
        const bool imm = i.a.kind == Operand::Immediate && i.a.numeric;
        if (!imm && !whole(i.a)) return -1;
        const int a = imm ? constant(i.a.value) : valueOf(st, i.a.reg.id);
        if (isMovQL(i.m) || i.m == "movabs") {
            if (imm) return w == 8 ? a : constant(i.a.value & 0xffffffffLL);
            return w == 8 && i.a.reg.width == 8 ? a : number(Key("mov4", 4, a, 0, ""), cost_[a]);
        }
        if (i.m == "movslq") return number(Key("movslq", 8, a, 0, ""), 1 + cost_[a]);
        if (op.kind != Opcode::Rmw || !op.has(Opcode::kExplicit | Opcode::kShift) || i.b.reg.width != w) return -1;
        if (!imm && i.a.reg.id == i.b.reg.id && op.has(Opcode::kZeroIdiom)) return constant(0);
        int x = a, y = valueOf(st, i.b.reg.id);
        const int cost = 1 + cost_[x] + cost_[y] + (i.m == "imul" ? 1 : 0);
        if (i.m == "add" || i.m == "imul" || i.m == "and" || i.m == "or" || i.m == "xor") if (x > y) std::swap(x, y);
        return number(Key(i.m, w, x, y, ""), cost);
    }
    int costOf(long long v) const { return v > 0 && v < static_cast<long long>(cost_.size()) ? cost_[static_cast<std::size_t>(v)] : 0; }

    void walk(int b, State &st) {
        for (int k = f_.blocks[b].begin; k < f_.blocks[b].end; ++k) {
            if (s_[k].kind != Entry::Ins || s_[k].dead) continue;
            const Instr &i = s_[k].ins;
            const Effects &e = f_.effects[k];
            if (opcodeOf(i.m).kind == Opcode::Call) ++st.calls;
            const int v = e.opaque || e.control || e.memoryWritten || e.memoryRead ? -1 : result(i, st);
            for (int r = 0; r < kGprs; ++r) if ((e.writes | e.partial) & bit(r)) st.holds.erase(r);
            const Roles roles = rolesOf(i);
            for (int n = 0; n < 2; ++n) {
                const Operand &o = n == 0 ? i.a : i.b;
                if (((n == 0 ? roles.a : roles.b) & kWrite) && o.kind == Operand::Register) st.holds.erase(o.reg.id);
            }
            if (v < 0) continue;
            st.holds[i.b.reg.id] = v;
            if (cost_[v] == 0 || isMovAny(i.m)) continue;
            const auto had = st.made.find(v);
            if (had == st.made.end()) { st.made[v] = Made{k, i.b.reg.id, st.calls}; continue; }
            if (e.flagsWritten && !flagsDead_[k]) continue;
            if (cost_[v] < (had->second.calls == st.calls ? kWorth : kWorthOverCall)) {
                // not worth keeping itself, but a part of what is: dropped where that is
                againAt_[k] = static_cast<int>(again_.size());
                again_.push_back(Again{k, v, -1, false});
                continue;
            }
            againAt_[k] = static_cast<int>(again_.size());
            again_.push_back(Again{k, v, had->second.entry, true});
        }
    }

    bool taken(int k) const { const auto it = againAt_.find(k); return it != againAt_.end() && again_[it->second].wanted; }

    // **What only a reused instruction read is not made again either**: walked from the last back, one whose result every
    // reader up to its next write no longer reads goes.
    void dropUnread() {
        for (std::size_t n = again_.size(); n-- > 0;) {
            Again &a = again_[n];
            const int reg = s_[a.entry].ins.b.reg.id;
            bool read = true;
            const int stop = std::min(static_cast<int>(s_.size()), a.entry + 400);
            for (int k = a.entry + 1; k < stop; ++k) {
                if (s_[k].kind == Entry::Label) break;
                if (s_[k].kind != Entry::Ins || s_[k].dead) continue;
                const Instr &i = s_[k].ins;
                const Effects &e = f_.effects[k];
                if (e.control || e.opaque) break;
                const bool gone = drop_.count(k) != 0, copied = taken(k);
                const Roles roles = rolesOf(i);
                bool reads = reg < kPhysical && (e.reads & bit(reg)), writes = false;
                for (int o = 0; o < 2; ++o) {
                    const Operand &op = o == 0 ? i.a : i.b;
                    const unsigned role = o == 0 ? roles.a : roles.b;
                    if (op.indexed() && op.index.id == reg) reads = true;
                    if (op.reg.id != reg) continue;
                    if (op.kind != Operand::Register) { if (op.basedOnReg() || op.kind == Operand::Indirect) reads = true; continue; }
                    if ((role & kRead) || (role & kKeep) || op.reg.width < 4) reads = true;
                    if ((role & kWrite) && op.reg.width >= 4) writes = true;
                }
                if (reads && !gone && !copied) break;
                if (writes && !gone) { read = false; break; }
            }
            if (!read) { drop_.insert(a.entry); a.wanted = false; }
        }
    }
    std::set<int> drop_;

    bool keep() {
        std::map<int, int> pseudoFor;           // the entry that made a value first -> the pseudo that keeps it
        std::map<int, int> valueAt;
        for (const Again &a : again_) if (a.wanted && !pseudoFor.count(a.first)) pseudoFor[a.first] = 0;
        if (pseudoFor.empty()) return false;
        const int base = fn_.frameBase();
        int n = 0;
        for (std::pair<const int, int> &p : pseudoFor) {
            p.second = kFirstPseudo + static_cast<int>(fn_.homes.size() + fn_.slots.size());
            fn_.slots.push_back(Local{-(static_cast<long long>(base) + 8 * ++n), 8});
        }
        fn_.keptFrom = -(static_cast<long long>(base) + 8);
        fn_.inlineTop = (base + 8 * n + 15) & ~15;
        for (const Again &a : again_) {
            if (!a.wanted) continue;
            Instr &i = s_[a.entry].ins;
            i = Instr{"mov", Operand::ofReg(pseudoFor[a.first], 8), Operand::ofReg(i.b.reg.id, 8), 2};
        }
        for (int k : drop_) s_[k].dead = true;
        Stream out;
        out.reserve(s_.size() + pseudoFor.size());
        int prologueAt = fn_.prologueAt;
        for (int k = 0; k < static_cast<int>(s_.size()); ++k) {
            if (k == fn_.prologueAt) prologueAt = static_cast<int>(out.size());
            const auto it = pseudoFor.find(k);
            const int reg = it == pseudoFor.end() ? 0 : s_[k].ins.b.reg.id;
            out.push_back(std::move(s_[k]));
            if (it == pseudoFor.end()) continue;
            Entry e;
            e.ins = Instr{"mov", Operand::ofReg(reg, 8), Operand::ofReg(it->second, 8), 2};
            out.push_back(e);
        }
        s_.swap(out);
        fn_.prologueAt = prologueAt;
        fn_.buildFlow();
        return true;
    }
};

}

bool reuseValues(Function &fn) { return Reuse(fn).run(); }

}
