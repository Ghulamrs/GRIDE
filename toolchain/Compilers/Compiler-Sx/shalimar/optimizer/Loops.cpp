// Loops.cpp - 2026-12-27 - G. R. Akhtar
// Loops. A loop that tests before each turn is turned round to test after it, behind one test before the
// first; what gives the same answer each turn is then worked out once, in a block reached only when the
// loop runs: values, and a check of an index that the first turn would make before anything can be seen
// of the program. A check of the loop's own counter against the array the loop was counted by is not made.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"
#include "Known.h"

#include <map>
#include <set>

namespace shalimar {

namespace {

const std::vector<IrInst>::size_type kHeadMost = 24;   // the instructions of a test that is written twice

void redirect(IrBlock& block, int from, int to) {
    for (IrInst& inst : block) {
        if (inst.op == IrInst::Call) continue;
        if (inst.target == from) inst.target = to;
        if (inst.otherwise == from) inst.otherwise = to;
    }
}

std::vector<int> assignments(const IrFunction& function) { return Counts(function).assigned; }

int elementOf(const IrInst& inst) { return inst.kind == IrF64 ? 1 : inst.kind == IrPtr ? 3 : inst.scale == 1 ? 2 : 0; }

bool stops(const IrFunction& fn, int block) { return fn.blocks[block].back().op == IrInst::Stop; }

// The blocks from a loop's first to the one that may leave it for the rest of the program: that one alone, or behind
// the checks that lead to it, as of the index in "while v[i] < x". Where no such block comes, the first alone.
std::vector<int> testOf(const IrFunction& fn, const Graph& graph, const Loop& loop) {
    std::vector<int> test;
    std::vector<IrInst>::size_type size = 0;
    for (int at = loop.head;;) {
        const IrBlock& block = fn.blocks[at];
        const IrInst& last = block.back();
        size += block.size();
        if (size > kHeadMost || last.op != IrInst::CondBr || loop.holds[last.target] == loop.holds[last.otherwise]) break;
        test.push_back(at);
        const int in = loop.holds[last.target] ? last.target : last.otherwise;
        if (!stops(fn, in == last.target ? last.otherwise : last.target)) return test;
        if (in == loop.head || graph.before[in].size() != 1) break;
        at = in;
    }
    if (test.size() > 1) test.resize(1);
    return test;
}

// The loop's test is written again before the loop; the loop then begins with what the test led to, and comes
// to the test at the end of each turn. Answers the new first block and the block before it, which only a loop
// that runs reaches; or nothing.
bool turn(IrFunction& fn, const Graph& graph, const Loop& loop, int& inside, int& before) {
    const std::vector<int> test = testOf(fn, graph, loop);
    if (loop.head == 0 || test.empty()) return false;
    const IrInst last = fn.blocks[test.back()].back();
    inside = loop.holds[last.target] ? last.target : last.otherwise;
    if (inside == loop.head) return false;
    std::vector<bool> tests(fn.blocks.size(), false);
    for (int b : test) {
        tests[b] = true;
        for (const IrInst& inst : fn.blocks[b])
            if (inst.op == IrInst::Call && !onlyAnswers(inst.name)) return false;
    }

    const std::vector<int> assigned = assignments(fn);
    std::vector<bool> readElsewhere(fn.temps.size(), false);
    for (std::vector<IrBlock>::size_type b = 0; b < fn.blocks.size(); ++b)
        for (const IrInst& inst : fn.blocks[b])
            for (int arg : inst.args)
                if (!tests[b]) readElsewhere[arg] = true;

    std::vector<bool> changes(fn.temps.size(), false);   // assigned in the loop
    for (int b : loop.blocks)
        for (const IrInst& inst : fn.blocks[b])
            if (inst.dst >= 0) changes[inst.dst] = true;

    // What the test works out anew each turn gets a name of its own in each copy; what is the same each turn
    // is worked out in the first copy alone.
    std::vector<int> copies;
    for (std::vector<int>::size_type i = 0; i < test.size(); ++i) copies.push_back(newBlock(fn));
    before = newBlock(fn);
    std::map<int, int> renamed;
    for (std::vector<int>::size_type i = 0; i < test.size(); ++i) {
        IrBlock copy, again;
        for (const IrInst& written : fn.blocks[test[i]]) {
            IrInst inst = written;
            bool isSame = inst.dst >= 0 && assigned[inst.dst] == 1 && isPure(inst) && inst.op != IrInst::Div && inst.op != IrInst::Rem;
            for (int arg : inst.args)
                if (changes[arg]) isSame = false;
            if (isSame) changes[inst.dst] = false;
            else again.push_back(inst);
            for (int& arg : inst.args)
                if (renamed.count(arg)) arg = renamed[arg];
            if (!isSame && inst.dst >= 0 && assigned[inst.dst] == 1 && !readElsewhere[inst.dst]) {
                const int fresh = newTemp(fn, fn.temps[inst.dst]);
                renamed[inst.dst] = fresh;
                inst.dst = fresh;
            }
            copy.push_back(inst);
        }
        fn.blocks[test[i]] = again;
        if (i + 1 < test.size()) redirect(copy, test[i + 1], copies[i + 1]);
        else redirect(copy, inside, before);
        fn.blocks[copies[i]] = copy;
    }
    IrInst enter(IrInst::Br, IrNone);
    enter.target = inside;
    enter.file = last.file;
    enter.line = last.line;
    fn.blocks[before].push_back(enter);
    for (int from : graph.before[loop.head])
        if (!loop.holds[from]) redirect(fn.blocks[from], loop.head, copies.front());
    return true;
}

// One loop: what it holds, and the block before it that takes what is moved out.
class Work {
public:
    Work(IrFunction& function, const Graph& graph, const Loop& loop, std::map<int, int>& entered)
        : fn_(function), graph_(graph), loop_(loop), entered_(entered), assigned_(assignments(function)),
          inLoop_(function.temps.size(), 0) {}

    void run() {
        const auto entered = entered_.find(loop_.head);
        isEntered_ = entered != entered_.end();
        if (isEntered_) {
            before_ = entered->second;
        } else {
            if (loop_.head == 0) return;
            before_ = newBlock(fn_);
            IrInst enter(IrInst::Br, IrNone);
            enter.target = loop_.head;
            fn_.blocks[before_].push_back(enter);
            for (int from : graph_.before[loop_.head])
                if (!loop_.holds[from]) redirect(fn_.blocks[from], loop_.head, before_);
        }
        survey();
        for (int round = 0; round < 6; ++round) {
            bool moved = hoistValues();
            if (isEntered_ && hoistLeading()) moved = true;
            if (isEntered_ && hoistMade()) moved = true;
            if (!moved) break;
        }
        if (isEntered_) proveCounter();
        if (isEntered_) narrowCounter();
    }

private:
    IrFunction&            fn_;
    const Graph&           graph_;
    const Loop&            loop_;
    std::map<int, int>&    entered_;
    std::vector<int>       assigned_;   // in the whole function
    std::vector<int>       inLoop_;     // how often each temporary is assigned in the loop
    std::set<std::int64_t> storedGlobals_, storedLocals_;
    bool                   calls_ = false, storesAnywhere_ = false, storesElements_[4] = {false, false, false, false};
    bool                   isEntered_ = false;
    int                    before_ = -1;

    void survey() {
        inLoop_.assign(fn_.temps.size(), 0);
        storedGlobals_.clear();
        storedLocals_.clear();
        calls_ = storesAnywhere_ = false;
        for (bool& stores : storesElements_) stores = false;
        for (int b : loop_.blocks) {
            for (const IrInst& inst : fn_.blocks[b]) {
                if (inst.dst >= 0) ++inLoop_[inst.dst];
                if (inst.op == IrInst::Call && !onlyAnswers(inst.name)) calls_ = true;
                else if (inst.op == IrInst::StoreGlobal) storedGlobals_.insert(inst.value);
                else if (inst.op == IrInst::StoreLocal) storedLocals_.insert(inst.value);
                else if (inst.op == IrInst::StoreMem && inst.region == IrInst::Element) storesElements_[elementOf(inst)] = true;
                else if (inst.op == IrInst::StoreMem && inst.region == IrInst::Anywhere) storesAnywhere_ = true;
            }
        }
    }

    bool isSame(int temp) const { return inLoop_[temp] == 0; }
    bool areSame(const IrInst& inst) const {
        for (int arg : inst.args)
            if (!isSame(arg)) return false;
        return true;
    }

    // Whether an instruction gives each turn what it gave the first, and may be done where it is not reached.
    bool isMovable(const IrInst& inst) const {
        if (inst.dst < 0 || assigned_[inst.dst] != 1 || !areSame(inst)) return false;
        const bool changing = calls_ || storesAnywhere_;
        switch (inst.op) {
        case IrInst::Div: case IrInst::Rem: return false;   // only behind the tests that guard them
        case IrInst::LoadMem:    return inst.region == IrInst::Header;
        case IrInst::LoadGlobal: return !changing && !storedGlobals_.count(inst.value);
        case IrInst::LoadLocal:  return !changing && !storedLocals_.count(inst.value);
        case IrInst::Bytes:      return true;
        default:                 return isPure(inst);
        }
    }

    void moveOut(const IrInst& inst) {
        IrBlock& before = fn_.blocks[before_];
        before.insert(before.end() - 1, inst);
        --inLoop_[inst.dst];
    }

    bool hoistValues() {
        bool moved = false;
        for (int b : graph_.order) {
            if (!loop_.holds[b]) continue;
            IrBlock kept;
            for (const IrInst& inst : fn_.blocks[b]) {
                if (isMovable(inst)) { moveOut(inst); moved = true; }
                else kept.push_back(inst);
            }
            fn_.blocks[b].swap(kept);
        }
        return moved;
    }

    // An element that no turn of the loop changes, read at a place the same each turn.
    bool isFixedElement(const IrInst& inst) const {
        return inst.op == IrInst::LoadMem && inst.region == IrInst::Element && inst.dst >= 0 && assigned_[inst.dst] == 1 &&
               areSame(inst) && !calls_ && !storesAnywhere_ && !storesElements_[elementOf(inst)];
    }

    bool endsProgram(int block) const { return !loop_.holds[block] && stops(fn_, block); }

    bool definedIn(int block, int temp) const {
        for (const IrInst& inst : fn_.blocks[block])
            if (inst.dst == temp) return true;
        return false;
    }

    // From the loop's first block, as far as nothing could be seen of the program had it been stopped before
    // the loop: a check that does not depend on the turn is made before the loop, once, and an element
    // behind such a check is read there.
    bool hoistLeading() {
        bool moved = false;
        std::set<int> walked;
        for (int at = loop_.head; walked.insert(at).second;) {
            IrBlock kept;
            bool clear = true;
            const IrBlock block = fn_.blocks[at];
            for (std::vector<IrInst>::size_type i = 0; i + 1 < block.size(); ++i) {
                const IrInst& inst = block[i];
                if (clear && isFixedElement(inst)) { moveOut(inst); moved = true; continue; }
                kept.push_back(inst);
                if ((inst.op == IrInst::Call && !onlyAnswers(inst.name)) || inst.target >= 0) clear = false;
            }
            IrInst last = block.back();
            int next = -1;
            if (clear && last.op == IrInst::Br) {
                next = last.target;
            } else if (clear && last.op == IrInst::CondBr && isSame(last.args[0]) && endsProgram(last.target) != endsProgram(last.otherwise)) {
                const int stop = endsProgram(last.target) ? last.target : last.otherwise;
                bool known = true;
                for (const IrInst& inst : fn_.blocks[stop])
                    for (int arg : inst.args)
                        if (!isSame(arg) && !definedIn(stop, arg)) known = false;
                if (known) {
                    next = stop == last.target ? last.otherwise : last.target;
                    const int after = newBlock(fn_);
                    IrBlock& before = fn_.blocks[before_];
                    IrInst check = last;
                    (stop == last.target ? check.otherwise : check.target) = after;
                    const IrInst enter = before.back();
                    before.back() = check;
                    fn_.blocks[after].push_back(enter);
                    before_ = after;
                    entered_[loop_.head] = after;
                    last.op = IrInst::Br;
                    last.args.clear();
                    last.target = next;
                    last.otherwise = -1;
                    moved = true;
                }
            }
            kept.push_back(last);
            fn_.blocks[at].swap(kept);
            if (next < 0 || !loop_.holds[next]) break;
            at = next;
        }
        return moved;
    }

    // ---- what a call makes ----

    struct Span {
        std::int64_t first, count;
        bool holds(std::int64_t slot) const { return slot >= first && slot < first + count; }
        bool meets(const Span& other) const { return first < other.first + other.count && other.first < first + count; }
    };

    // The slots a maker fills, then those it reads: each the variable whose address the argument is.
    bool spansOf(const IrInst& call, std::vector<Span>& spans) const {
        const Maker* maker = makerOf(call.name);
        if (!maker) return false;
        for (std::vector<int>::size_type i = 0; i < call.args.size(); ++i) {
            const int count = i == 0 ? maker->fills : maker->reads[i - 1];
            if (count == 0) continue;
            const IrInst* made = madeBy(call.args[i]);
            if (!made || made->op != IrInst::AddrLocal) return false;
            spans.push_back({made->value, count});
        }
        for (std::vector<Span>::size_type i = 1; i < spans.size(); ++i)
            if (spans[0].meets(spans[i])) return false;
        return true;
    }

    // Whether the call at a place in the loop's first block fills each turn what it filled the first: nothing in
    // the loop changes what it reads but stores before it, of values the same each turn, and nothing else
    // writes what it fills, or reads either before the call.
    bool fillsSame(std::vector<IrInst>::size_type at, const std::vector<Span>& spans, std::set<std::int64_t>& set) const {
        const auto named = [&spans](std::int64_t slot) {
            for (const Span& span : spans)
                if (span.holds(slot)) return true;
            return false;
        };
        for (int b : loop_.blocks) {
            const IrBlock& block = fn_.blocks[b];
            for (std::vector<IrInst>::size_type i = 0; i < block.size(); ++i) {
                const IrInst& inst = block[i];
                const bool leads = b == loop_.head && i < at;
                if (b == loop_.head && i == at) continue;
                if (inst.op == IrInst::StoreMem && inst.region != IrInst::Element && inst.region != IrInst::Header) return false;
                if (inst.op == IrInst::LoadMem && leads && inst.region != IrInst::Element && inst.region != IrInst::Header) return false;
                if (inst.op == IrInst::LoadLocal && leads && named(inst.value)) return false;
                if (inst.op == IrInst::StoreLocal && named(inst.value)) {
                    if (!leads || spans[0].holds(inst.value) || !isSame(inst.args[0]) || !set.insert(inst.value).second) return false;
                }
                if (inst.op == IrInst::Call && !isQuiet(inst.name)) {
                    std::vector<Span> others;
                    if (!spansOf(inst, others)) return false;
                    for (const Span& span : spans)
                        if (others[0].meets(span)) return false;
                }
            }
        }
        return true;
    }

    // A call in the loop's first block that fills the same reals each turn is made before the loop, once, behind
    // the stores that set what it reads.
    bool hoistMade() {
        const IrBlock block = fn_.blocks[loop_.head];
        for (std::vector<IrInst>::size_type at = 0; at + 1 < block.size(); ++at) {
            const IrInst& call = block[at];
            std::vector<Span> spans;
            std::set<std::int64_t> set;
            if (call.op != IrInst::Call || !areSame(call) || !spansOf(call, spans) || !fillsSame(at, spans, set)) continue;
            IrBlock kept;
            IrBlock& before = fn_.blocks[before_];
            for (std::vector<IrInst>::size_type i = 0; i < block.size(); ++i) {
                const bool moves = i == at || (i < at && block[i].op == IrInst::StoreLocal && set.count(block[i].value));
                if (moves) before.insert(before.end() - 1, block[i]);
                else kept.push_back(block[i]);
            }
            fn_.blocks[loop_.head].swap(kept);
            survey();
            return true;
        }
        return false;
    }

    // ---- the loop's own counter ----

    const IrInst* madeBy(int temp) const {
        if (temp < 0 || assigned_[temp] != 1) return nullptr;
        for (const IrBlock& block : fn_.blocks)
            for (const IrInst& inst : block)
                if (inst.dst == temp) return &inst;
        return nullptr;
    }

    bool isConstant(int temp, std::int64_t& value) const {
        const IrInst* made = madeBy(temp);
        if (!made || made->op != IrInst::Const) return false;
        value = made->value;
        return true;
    }

    // A for loop counts in 64 bits from a start that is known, by a step that is known, while the count is
    // not past an end worked out before the loop; each turn begins by making an int of the count. Where the
    // end is an array's count less something, that int is an index into that array, and into no other.
    void proveCounter() {
        int count = -1;
        std::int64_t step = 0, lowest = 0, value = 0;
        for (int b : loop_.blocks)
            for (const IrInst& inst : fn_.blocks[b])
                if (inst.op == IrInst::Add && inst.kind == IrI64 && inst.dst == inst.args[0] && inLoop_[inst.dst] == 1 &&
                    isConstant(inst.args[1], step) && step > 0) count = inst.dst;
        if (count < 0) return;

        int starts = 0;
        for (std::vector<IrBlock>::size_type b = 0; b < fn_.blocks.size(); ++b) {
            if (loop_.holds[b]) continue;
            for (const IrInst& inst : fn_.blocks[b]) {
                if (inst.dst != count) continue;
                ++starts;
                if (inst.op == IrInst::Const) lowest = inst.value;
                else if (inst.op == IrInst::Copy && isConstant(inst.args[0], value)) lowest = value;
                else return;
            }
        }
        // The test written before the loop and the one at the end of each turn are the same; both must be found.
        int end = -1, tests = 0;
        for (const IrBlock& block : fn_.blocks) {
            const IrInst& last = block.back();
            if (last.op != IrInst::CondBr) continue;
            const IrInst* test = nullptr;
            for (const IrInst& inst : block)
                if (inst.dst == last.args[0]) test = &inst;
            if (!test || test->op != IrInst::Le || test->args[0] != count) continue;
            const IrInst* wide = madeBy(test->args[1]);
            if (!wide || wide->op != IrInst::Sext || !isSame(wide->args[0])) return;
            if (end >= 0 && end != wide->args[0]) return;
            end = wide->args[0];
            ++tests;
        }
        if (starts != 1 || tests != 2 || lowest < 0) return;
        const IrInst* ended = madeBy(end);
        std::int64_t shorter = 0;
        if (!ended || ended->op != IrInst::Sub || !isConstant(ended->args[1], shorter)) return;
        const int length = ended->args[0];

        // The ints made of the count as a turn begins.
        std::set<int> indexes;
        for (const IrInst& inst : fn_.blocks[loop_.head])
            if (inst.op == IrInst::Trunc && inst.args[0] == count && inLoop_[inst.dst] == 1) indexes.insert(inst.dst);
        for (int b : loop_.blocks)
            for (const IrInst& inst : fn_.blocks[b])
                if (inst.op == IrInst::Copy && indexes.count(inst.args[0]) && assigned_[inst.dst] == 1) indexes.insert(inst.dst);

        for (int b : loop_.blocks) {
            IrInst& last = fn_.blocks[b].back();
            if (last.op != IrInst::CondBr || endsProgram(last.target) == endsProgram(last.otherwise)) continue;
            const IrInst* check = madeBy(last.args[0]);
            if (!check || check->op != IrInst::Below || check->args[1] != length) continue;
            std::int64_t ahead = 0;
            int index = check->args[0];
            const IrInst* sum = madeBy(index);
            if (sum && (sum->op == IrInst::Add || sum->op == IrInst::Sub) && sum->kind == IrI32 && isConstant(sum->args[1], ahead)) {
                index = sum->args[0];
                if (sum->op == IrInst::Sub) ahead = -ahead;
            }
            if (!indexes.count(index) || lowest + ahead < 0 || shorter - ahead < 1) continue;
            last.op = IrInst::Br;
            if (endsProgram(last.target)) last.target = last.otherwise;
            last.otherwise = -1;
            last.args.clear();
        }
    }
    // The count of a for loop is kept in 64 bits so that it can pass the end of int without wrapping. In a
    // loop turned round it need not pass anything: the turn's end asks whether the end is less than a step
    // away, in the 32 bits a difference of two ints always fits unsigned, and steps only where it is not.
    void narrowCounter() {
        int count = -1, stepsIn = -1;
        std::int64_t step = 0;
        for (int b : loop_.blocks)
            for (const IrInst& inst : fn_.blocks[b])
                if (inst.op == IrInst::Add && inst.kind == IrI64 && inst.dst == inst.args[0] && inLoop_[inst.dst] == 1 &&
                    isConstant(inst.args[1], step) && step != 0 && step > -65536 && step < 65536) { count = inst.dst; stepsIn = b; }
        if (count < 0) return;

        // The end of the turn: the step, then the test and the branch, in one block or in two that follow.
        int testsIn = stepsIn;
        if (fn_.blocks[stepsIn].back().op == IrInst::Br) {
            testsIn = fn_.blocks[stepsIn].back().target;
            if (graph_.before[testsIn].size() != 1 || fn_.blocks[testsIn].size() != 2) return;
        } else if (fn_.blocks[stepsIn].size() < 3) {
            return;
        }
        IrBlock& stepped = fn_.blocks[stepsIn];
        IrBlock& tested = fn_.blocks[testsIn];
        const std::vector<IrInst>::size_type addAt = stepped.size() - (testsIn == stepsIn ? 3 : 2);
        const IrInst add = stepped[addAt], test = tested[tested.size() - 2], branch = tested.back();
        const IrInst::Op wanted = step > 0 ? IrInst::Le : IrInst::Ge;
        if (add.dst != count || add.op != IrInst::Add || test.op != wanted || test.args[0] != count || branch.op != IrInst::CondBr ||
            branch.args[0] != test.dst || branch.target != loop_.head || loop_.holds[branch.otherwise]) return;
        const int end = narrowEnd(test.args[1]);
        if (end < 0) return;

        // Every other mention of the count must be one that an int serves as well: where it starts, the int
        // each turn makes of it, and the test before the loop.
        int starts = 0, guards = 0;
        for (std::vector<IrBlock>::size_type b = 0; b < fn_.blocks.size(); ++b) {
            for (const IrInst& inst : fn_.blocks[b]) {
                if (&inst == &stepped[addAt] || &inst == &tested[tested.size() - 2]) continue;
                if (inst.dst == count) {
                    ++starts;
                    if (inst.op != IrInst::Sext && !(inst.op == IrInst::Const && inst.value >= -2147483647 && inst.value <= 2147483647)) return;
                }
                for (int arg : inst.args) {
                    if (arg != count) continue;
                    if (inst.op == IrInst::Trunc && loop_.holds[b]) continue;
                    if (inst.op != wanted || loop_.holds[b] || inst.args[0] != count || narrowEnd(inst.args[1]) != end) return;
                    ++guards;
                }
            }
        }
        if (starts != 1 || guards != 1) return;

        fn_.temps[count] = IrI32;
        for (IrBlock& block : fn_.blocks) {
            for (IrInst& inst : block) {
                if (inst.dst == count) {
                    inst.kind = IrI32;
                    if (inst.op == IrInst::Sext) inst.op = IrInst::Copy;
                } else if (inst.op == IrInst::Trunc && inst.args[0] == count) {
                    inst.op = IrInst::Copy;
                } else if (inst.op == wanted && inst.args[0] == count) {
                    inst.args[1] = end;
                }
            }
        }

        auto put = [&](IrBlock& block, IrInst::Op op, int a, int b, std::int64_t value) {
            IrInst inst(op, IrI32);
            inst.dst = newTemp(fn_, IrI32);
            inst.file = add.file;
            inst.line = add.line;
            inst.value = value;
            if (a >= 0) inst.args.push_back(a);
            if (b >= 0) inst.args.push_back(b);
            block.push_back(inst);
            return inst.dst;
        };
        // By one, the turn is the last where the count is at the end: the step is taken first, and the count
        // compared with one past the end, both wrapping alike. By more, whether the end is less than a step
        // away is asked of the count before the step; the step after the last turn is seen by nobody.
        IrBlock& latch = fn_.blocks[stepsIn];
        latch.resize(addAt, add);
        IrInst advance = add;
        advance.kind = IrI32;
        IrInst leave = branch;
        if (step == 1 || step == -1) {
            IrBlock& before = fn_.blocks[before_];
            IrBlock made;
            const int one = put(made, IrInst::Const, -1, -1, step);
            const int past = put(made, IrInst::Add, end, one, 0);
            before.insert(before.end() - 1, made.begin(), made.end());
            advance.args[1] = put(latch, IrInst::Const, -1, -1, step);
            latch.push_back(advance);
            leave.args[0] = put(latch, IrInst::Ne, count, past, 0);
        } else {
            const int left = put(latch, IrInst::Sub, step > 0 ? end : count, step > 0 ? count : end, 0);
            advance.args[1] = put(latch, IrInst::Const, -1, -1, step);
            latch.push_back(advance);
            const int size = put(latch, IrInst::Const, -1, -1, step > 0 ? step : -step);
            leave.args[0] = put(latch, IrInst::Below, left, size, 0);
            leave.target = branch.otherwise;
            leave.otherwise = branch.target;
        }
        latch.push_back(leave);
    }

    // The int that a count is compared with, widened: the int itself; -1 where the end is something else.
    int narrowEnd(int wide) const {
        const IrInst* made = madeBy(wide);
        return made && made->op == IrInst::Sext && isSame(made->args[0]) ? made->args[0] : -1;
    }
};

// What a temporary holds as a block ends, where the block itself puts a constant there or it is one throughout.
bool endsWith(const IrFunction& fn, const std::vector<int>& assigned, int block, int temp, std::int64_t& value) {
    for (int steps = 0; steps < 8; ++steps) {
        const IrInst* made = nullptr;
        for (const IrInst& inst : fn.blocks[block])
            if (inst.dst == temp) made = &inst;
        if (!made && assigned[temp] == 1)
            for (const IrBlock& each : fn.blocks)
                for (const IrInst& inst : each)
                    if (inst.dst == temp) made = &inst;
        if (!made) return false;
        value = made->value;
        if (made->op == IrInst::Const) return true;
        if (made->op != IrInst::Copy || assigned[made->args[0]] != 1) return false;
        temp = made->args[0];
    }
    return false;
}

}

void quicken(IrFunction& function) {
    std::map<int, int> entered;   // a turned loop's first block, and the block before it
    std::set<int> seen;
    for (bool again = true; again;) {
        again = false;
        const Graph graph(function);
        for (const Loop& loop : loopsOf(function, graph)) {
            if (!seen.insert(loop.head).second) continue;
            int inside = -1, before = -1;
            if (turn(function, graph, loop, inside, before)) {
                seen.insert(inside);
                entered[inside] = before;
            }
            again = true;
            break;
        }
    }
    seen.clear();
    for (bool again = true; again;) {
        again = false;
        const Graph graph(function);
        for (const Loop& loop : loopsOf(function, graph)) {
            if (!seen.insert(loop.head).second) continue;
            Work(function, graph, loop, entered).run();
            again = true;
            break;
        }
    }
}

// A block that jumps to a test whose answer it has settled, as "going : 0" settles "while going = 1", goes where
// the test would send it.
void skipTests(IrFunction& fn) {
    const std::vector<int> assigned = assignments(fn);
    const Counts counts(fn);
    for (std::vector<IrBlock>::size_type b = 0; b < fn.blocks.size(); ++b) {
        IrInst& leave = fn.blocks[b].back();
        if (leave.op != IrInst::Br || leave.target == static_cast<int>(b)) continue;
        const IrBlock& test = fn.blocks[leave.target];
        if (test.size() != 2 || test[1].op != IrInst::CondBr) continue;
        const IrInst& compared = test[0];
        if (compared.dst != test[1].args[0] || assigned[compared.dst] != 1 || counts.read[compared.dst] != 1 ||
            (compared.op != IrInst::Eq && compared.op != IrInst::Ne)) continue;
        std::int64_t left = 0, right = 0;
        if (!endsWith(fn, assigned, static_cast<int>(b), compared.args[0], left) ||
            !endsWith(fn, assigned, static_cast<int>(b), compared.args[1], right)) continue;
        leave.target = (left == right) == (compared.op == IrInst::Eq) ? test[1].target : test[1].otherwise;
    }
}

}
