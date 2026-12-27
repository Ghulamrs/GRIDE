// Expand.cpp - 2026-12-27 - G. R. Akhtar
// The runtime's work done in place: arithmetic, comparison, conversion and an array's elements become
// instructions. Where the runtime would stop the program, a block apart calls it, with the line the program
// has reached, and it stops the program in its own words.
// ISO C++14.
#include "Optimizer.h"
#include "Flow.h"
#include "Known.h"
#include "Text.h"

namespace shalimar {

namespace {

const std::int64_t kLowest = -2147483647 - 1;
const std::int64_t kHighest = 2147483647;
const int kData = 8;         // where an array keeps the address of its elements
const int kDeepest = 1024;   // the runtime's limits
const int kCounted = 1024;

// The line the runtime holds as an instruction is reached: the caller's still, a known one, or any.
struct Reached {
    enum Kind { Unseen, Callers, Known, Mixed } kind = Unseen;
    std::int64_t value = 0;

    bool meets(const Reached& other) {
        if (other.kind == Unseen || kind == Mixed || (kind == other.kind && value == other.value)) return false;
        if (kind == Unseen) *this = other;
        else kind = Mixed;
        return true;
    }
};

struct InPlace {
    const char* name;
    IrInst::Op  op;
};

const InPlace kChecked[] = {{"shm_int_add", IrInst::Add}, {"shm_int_sub", IrInst::Sub}, {"shm_int_mul", IrInst::Mul}};
const std::int64_t kFailing[][2] = {{kHighest, 1}, {kLowest, 1}, {kHighest, 2}};

const InPlace kPlain[] = {
    {"shm_int_eq", IrInst::Eq}, {"shm_int_ne", IrInst::Ne}, {"shm_int_lt", IrInst::Lt}, {"shm_int_gt", IrInst::Gt},
    {"shm_int_le", IrInst::Le}, {"shm_int_ge", IrInst::Ge}, {"shm_real_eq", IrInst::Eq}, {"shm_real_ne", IrInst::Ne},
    {"shm_real_lt", IrInst::Lt}, {"shm_real_gt", IrInst::Gt}, {"shm_real_le", IrInst::Le}, {"shm_real_ge", IrInst::Ge},
    {"shm_real_add", IrInst::FAdd}, {"shm_real_sub", IrInst::FSub}, {"shm_real_mul", IrInst::FMul},
    {"shm_real_div", IrInst::FDiv}, {"shm_int_to_real", IrInst::ToReal}};

// What only some machines do in an instruction.
const InPlace kOnX64[] = {{"shm_fn_max_real", IrInst::FMax}, {"shm_fn_min_real", IrInst::FMin}, {"fabs", IrInst::FAbs}, {"sqrt", IrInst::FSqrt}};

struct Element {
    const char* suffix;
    IrKind      kind;
    int         bytes;   // 0: an address's
};
const Element kElements[] = {{"int", IrI32, 4}, {"real", IrF64, 8}, {"char", IrI32, 1}, {"ref", IrPtr, 0}};

class Expander {
public:
    Expander(IrFunction& function, const Target& target, Counting counting)
        : fn_(function), counting_(counting),
          wide_(target.machine != Target::Tms6747), isX64_(target.machine == Target::X64Windows || target.machine == Target::X64Linux) {}

    void run() {
        const std::vector<Reached> reached = linesReached();

        const int count = static_cast<int>(fn_.blocks.size());
        for (int b = 0; b < count; ++b) {
            IrBlock old;
            old.swap(fn_.blocks[b]);
            cur_ = b;
            line_ = reached[b];
            if (line_.kind == Reached::Unseen) line_.kind = Reached::Mixed;
            for (const IrInst& inst : old) {
                from_ = &inst;
                if (inst.op != IrInst::Call) {
                    fn_.blocks[cur_].push_back(inst);
                } else if (tellsLine(inst, line_)) {
                    put(IrInst::Line, IrNone).value = line_.value;
                } else if (!expand(inst)) {
                    fn_.blocks[cur_].push_back(inst);
                    if (isOwn(inst.name)) line_.kind = Reached::Mixed;
                }
            }
        }
    }

private:
    IrFunction&                 fn_;
    const Counting              counting_;
    const bool                  wide_;
    const bool                  isX64_;
    std::map<int, std::int64_t> ints_;      // the temporaries that are constants
    std::vector<bool>           truths_;    // those that are 0 or 1
    std::vector<int>            once_;      // how often each temporary was assigned as the pass began
    std::map<std::string, int>  stops_;
    int                         cur_ = 0;
    Reached                     line_;
    const IrInst*               from_ = nullptr;

    bool tellsLine(const IrInst& call, Reached& told) const {
        if (call.name != "shm_line" && call.name != "shm_line_back") return false;
        const auto unit = ints_.find(call.args[0]);
        const auto line = ints_.find(call.args[1]);
        if (unit == ints_.end() || line == ints_.end()) return false;
        told.kind = Reached::Known;
        told.value = (unit->second << 32) | line->second;
        return true;
    }

    std::vector<Reached> linesReached() {
        Counts counts(fn_);
        for (int i = 0; i < fn_.paramCount && !fn_.holders.empty(); ++i)
            if (fn_.holders[i] >= 0) ++counts.assigned[fn_.holders[i]];
        once_ = counts.assigned;
        for (const IrBlock& block : fn_.blocks)
            for (const IrInst& inst : block)
                if (inst.op == IrInst::Const && once_[inst.dst] == 1) ints_[inst.dst] = inst.value;
        const Graph graph(fn_);
        std::vector<Reached> in(fn_.blocks.size());
        in[0].kind = Reached::Callers;
        for (bool changed = true; changed;) {
            changed = false;
            for (int b : graph.order) {
                Reached now = in[b];
                for (const IrInst& inst : fn_.blocks[b]) {
                    if (inst.op != IrInst::Call || tellsLine(inst, now)) continue;
                    if (isOwn(inst.name) || inst.name == "shm_line" || inst.name == "shm_line_back") now.kind = Reached::Mixed;
                }
                for (int to : graph.after[b])
                    if (in[to].meets(now)) changed = true;
            }
        }
        return in;
    }

    // ---- builders ----

    IrInst& put(IrInst::Op op, IrKind kind) {
        fn_.blocks[cur_].emplace_back(op, kind);
        IrInst& inst = fn_.blocks[cur_].back();
        inst.file = from_->file;
        inst.line = from_->line;
        return inst;
    }

    IrInst& assign(int dst, IrInst::Op op, IrKind kind, int a = -1, int b = -1) {
        IrInst& inst = put(op, kind);
        inst.dst = dst;
        if (a >= 0) inst.args.push_back(a);
        if (b >= 0) inst.args.push_back(b);
        if (op >= IrInst::Eq && op <= IrInst::Below) truth(dst);
        return inst;
    }

    int make(IrInst::Op op, IrKind kind, int a = -1, int b = -1) {
        const int made = newTemp(fn_, kind);
        assign(made, op, kind, a, b);
        return made;
    }

    int constant(std::int64_t value) {
        const int made = make(IrInst::Const, IrI32);
        fn_.blocks[cur_].back().value = value;
        ints_[made] = value;
        return made;
    }

    int real(double value) {
        const int made = make(IrInst::FConst, IrF64);
        fn_.blocks[cur_].back().real = value;
        return made;
    }

    // Only of a temporary that is assigned once: a variable may be given another value elsewhere.
    void truth(int temp) {
        if (static_cast<std::vector<int>::size_type>(temp) < once_.size() && once_[temp] != 1) return;
        if (truths_.size() <= static_cast<std::vector<bool>::size_type>(temp)) truths_.resize(temp + 1, false);
        truths_[temp] = true;
    }

    // 1 where a value is not zero.
    int isTrue(int value) {
        if (static_cast<std::vector<bool>::size_type>(value) < truths_.size() && truths_[value]) return value;
        const int zero = fn_.temps[value] == IrF64 ? real(0.0) : constant(0);
        return make(IrInst::Ne, IrI32, value, zero);
    }

    int slot(IrKind kind) {
        fn_.slots.push_back(kind);
        fn_.spans.push_back(1);
        return static_cast<int>(fn_.slots.size()) - 1;
    }

    void store(int slot, int value) {
        IrInst& inst = put(IrInst::StoreLocal, fn_.slots[slot]);
        inst.value = slot;
        inst.args.push_back(value);
    }

    int memory(IrKind kind, IrInst::Region region, int base, std::int64_t offset = 0) {
        const int made = make(IrInst::LoadMem, kind, base);
        IrInst& inst = fn_.blocks[cur_].back();
        inst.value = offset;
        inst.region = region;
        return made;
    }

    void write(IrKind kind, IrInst::Region region, int base, int value) {
        IrInst& inst = put(IrInst::StoreMem, kind);
        inst.args = {base, value};
        inst.region = region;
    }

    int symbol(const char* name, std::int64_t offset = 0) {
        const int made = make(IrInst::Symbol, IrPtr);
        IrInst& inst = fn_.blocks[cur_].back();
        inst.name = name;
        inst.value = offset;
        return made;
    }

    // A block apart that says the line and calls the runtime, which stops the program.
    int stops(const std::string& name, IrKind result, const std::vector<int>& args, const std::vector<std::int64_t>& constants = {}) {
        const int back = cur_;
        cur_ = newBlock(fn_);
        if (line_.kind == Reached::Known) put(IrInst::Line, IrNone).value = line_.value;
        std::vector<int> given = args;
        for (std::int64_t value : constants) given.push_back(constant(value));
        IrInst& call = put(IrInst::Call, result);
        call.name = name;
        call.args = given;
        put(IrInst::Stop, IrNone);
        const int made = cur_;
        cur_ = back;
        return made;
    }

    // The same for every instruction of a line that would stop for the same reason.
    int stopsWith(const std::string& name, const std::vector<std::int64_t>& constants) {
        std::string key = name + "/" + decimal(line_.kind == Reached::Known ? line_.value : -1);
        for (std::int64_t value : constants) key += "/" + decimal(value);
        const auto found = stops_.find(key);
        if (found != stops_.end()) return found->second;
        return stops_[key] = stops(name, IrI32, {}, constants);
    }

    // The program goes on where 'holds' is 1 ('otherwise': where it is 0), and to the other block where not.
    void goOn(int holds, int other, bool otherwise = false) {
        const int next = newBlock(fn_);
        IrInst& branch = put(IrInst::CondBr, IrNone);
        branch.args.push_back(holds);
        branch.target = otherwise ? other : next;
        branch.otherwise = otherwise ? next : other;
        cur_ = next;
    }

    void jump(int block) { put(IrInst::Br, IrNone).target = block; }

    // ---- what each call becomes ----

    bool expand(const IrInst& call) {
        const std::string& name = call.name;
        const std::vector<int>& args = call.args;
        const int dst = call.dst;
        if (name == "shm_enter_frame") return enters(call);
        if (name == "shm_leave") return leaves(call);
        if (name == "shm_loop_int_check") return ints_.count(args[0]) && ints_[args[0]] != 0;
        if (name == "shm_loop_int_run") return loopRuns(call);
        if (name == "shm_loop_int_advance") {
            assign(dst, IrInst::Add, IrI64, args[0], make(IrInst::Sext, IrI64, args[1]));
            return true;
        }
        if (name == "shm_loop_real_value") {
            assign(dst, IrInst::FAdd, IrF64, args[0], make(IrInst::FMul, IrF64, args[2], args[1]));
            return true;
        }
        if (name == "shm_loop_real_run") {
            const int over = make(IrInst::FDiv, IrF64, make(IrInst::FSub, IrF64, args[0], args[1]), args[2]);
            assign(dst, IrInst::Le, IrI32, over, real(1e-9));
            return true;
        }
        if (name == "shm_real_truth") {
            assign(dst, IrInst::Ne, IrI32, args[0], real(0.0));
            return true;
        }
        if (name == "shm_int_and" || name == "shm_int_or" || name == "shm_real_and" || name == "shm_real_or") {
            const int left = isTrue(args[0]);
            assign(dst, name[name.size() - 1] == 'd' ? IrInst::And : IrInst::Or, IrI32, left, isTrue(args[1]));
            truth(dst);
            return true;
        }
        for (const InPlace& plain : kPlain) {
            if (name != plain.name) continue;
            assign(dst, plain.op, call.kind, args[0], args.size() > 1 ? args[1] : -1);
            return true;
        }
        for (const InPlace& quick : kOnX64) {
            if (!isX64_ || name != quick.name) continue;
            assign(dst, quick.op, IrF64, args[0], args.size() > 1 ? args[1] : -1);
            return true;
        }
        if (name == "shm_array_dim" && ints_.count(args[1]) && ints_[args[1]] == 0) {
            assign(dst, IrInst::LoadMem, IrI32, args[0]).region = IrInst::Header;
            return true;
        }

        // From here on the runtime might stop the program, and must then name the right line.
        if (line_.kind == Reached::Mixed) return false;
        for (int i = 0; i < 3; ++i) {
            if (name != kChecked[i].name) continue;
            const int stop = stopsWith(name, {kFailing[i][0], kFailing[i][1]});
            assign(dst, kChecked[i].op, IrI32, args[0], args[1]).target = stop;
            return true;
        }
        if (name == "shm_int_neg") {
            const int stop = stopsWith(name, {kLowest});
            const int zero = constant(0);
            assign(dst, IrInst::Sub, IrI32, zero, args[0]).target = stop;
            return true;
        }
        if (name == "shm_int_div" || name == "shm_int_mod") return divides(call);
        if (name == "shm_real_to_int" && isX64_) return cuts(call);
        if (name == "shm_int_to_char") {
            const int stop = stops(name, IrI32, args);
            goOn(make(IrInst::Below, IrI32, args[0], constant(256)), stop);
            assign(dst, IrInst::Copy, IrI32, args[0]);
            return true;
        }
        if (name.compare(0, 8, "shm_get_") == 0 || name.compare(0, 8, "shm_set_") == 0 || name.compare(0, 8, "shm_ref_") == 0)
            return reaches(call);
        return false;
    }

    bool loopRuns(const IrInst& call) {
        const auto step = ints_.find(call.args[2]);
        if (step == ints_.end() || step->second == 0) return false;
        const int end = make(IrInst::Sext, IrI64, call.args[1]);
        assign(call.dst, step->second > 0 ? IrInst::Le : IrInst::Ge, IrI32, call.args[0], end);
        return true;
    }

    // 0 divides nothing, and the lowest int divided by -1 is no int; the machine's own division stops at both
    // without a word, so neither reaches it.
    bool divides(const IrInst& call) {
        const bool isDivision = call.name == "shm_int_div";
        const int left = call.args[0];
        const int right = call.args[1];
        const auto known = ints_.find(right);
        if (known != ints_.end() && known->second == 0) return false;
        if (known != ints_.end() && known->second != -1) {
            assign(call.dst, isDivision ? IrInst::Div : IrInst::Rem, IrI32, left, right);
            return true;
        }

        const int result = slot(IrI32);
        const int byZero = stopsWith(call.name, {1, 0});
        const int tooLarge = isDivision ? stopsWith(call.name, {kLowest, -1}) : -1;
        const int minus = newBlock(fn_);
        const int joined = newBlock(fn_);
        if (known == ints_.end()) {
            goOn(isTrue(right), byZero);
            goOn(make(IrInst::Eq, IrI32, right, constant(-1)), minus, true);
            store(result, make(isDivision ? IrInst::Div : IrInst::Rem, IrI32, left, right));
        }
        jump(known == ints_.end() ? joined : minus);

        cur_ = minus;
        const int zero = constant(0);
        if (isDivision) {
            const int negated = make(IrInst::Sub, IrI32, zero, left);
            fn_.blocks[cur_].back().target = tooLarge;
            store(result, negated);
        } else {
            store(result, zero);
        }
        jump(joined);

        cur_ = joined;
        assign(call.dst, IrInst::LoadLocal, IrI32).value = result;
        return true;
    }

    // The machine's own conversion answers the lowest int for what is none; the runtime then says which it was.
    bool cuts(const IrInst& call) {
        const int result = slot(IrI32);
        const int cut = make(IrInst::ToInt, IrI32, call.args[0]);
        store(result, cut);
        const int isInt = make(IrInst::Ne, IrI32, cut, constant(kLowest));
        const int rare = newBlock(fn_);
        const int joined = newBlock(fn_);
        IrInst& branch = put(IrInst::CondBr, IrNone);
        branch.args.push_back(isInt);
        branch.target = joined;
        branch.otherwise = rare;

        cur_ = rare;
        if (line_.kind == Reached::Known) put(IrInst::Line, IrNone).value = line_.value;
        const int asked = newTemp(fn_, IrI32);
        IrInst& again = put(IrInst::Call, IrI32);
        again.dst = asked;
        again.name = call.name;
        again.args = call.args;
        store(result, asked);
        jump(joined);

        cur_ = joined;
        assign(call.dst, IrInst::LoadLocal, IrI32).value = result;
        return true;
    }

    // An element read, written, or its address taken: the index is within the array's count, or the runtime says so.
    bool reaches(const IrInst& call) {
        const Element* element = nullptr;
        for (const Element& each : kElements)
            if (call.name.compare(8, std::string::npos, each.suffix) == 0) element = &each;
        if (!element) return false;
        const int array = call.args[0];
        const int index = call.args[1];
        const int bytes = element->bytes ? element->bytes : wide_ ? 8 : 4;
        const char verb = call.name[4];

        const int stop = stops(call.name, call.kind, call.args);
        goOn(make(IrInst::Below, IrI32, index, memory(IrI32, IrInst::Header, array)), stop);
        const int data = memory(IrPtr, IrInst::Header, array, kData);
        IrInst& inst = verb == 'g' ? assign(call.dst, IrInst::LoadMem, element->kind, data, index)
                     : verb == 'r' ? assign(call.dst, IrInst::Address, IrPtr, data, index)
                     : put(IrInst::StoreMem, element->kind);
        if (verb == 's') inst.args = {data, index, call.args[2]};
        inst.scale = bytes;
        inst.region = IrInst::Element;
        return true;
    }

    // ---- the calls in progress ----

    // As the runtime's Depth::enter and Stack::holds, in the same order; the runtime is called only to stop the program.
    bool enters(const IrInst& call) {
        const std::int64_t id = ints_.at(call.args[0]);
        const std::int64_t need = ints_.at(call.args[3]);
        const Counting counting = counting_ == Counting::Recurs && id >= kCounted ? Counting::Asks : counting_;
        if (counting == Counting::None && need == 0) return true;

        // What is read of the runtime is read first, all of it: the tests then wait for nothing.
        const int stop = stops(call.name, IrNone, call.args);
        int total = -1, own = -1, depth = -1, calls = -1, low = -1;
        if (counting != Counting::None) {
            depth = symbol("shm_depth");
            total = memory(IrI32, IrInst::Runtime, depth);
        }
        if (counting == Counting::Recurs) {
            calls = symbol("shm_calls", 4 * id);
            own = memory(IrI32, IrInst::Runtime, calls);
        }
        if (need > 0) low = memory(IrPtr, IrInst::Runtime, symbol("shm_stack_low"));
        if (counting == Counting::Asks || counting == Counting::Recurs) goOn(make(IrInst::Lt, IrI32, total, constant(kDeepest)), stop);
        if (counting == Counting::Recurs) goOn(make(IrInst::Lt, IrI32, own, call.args[1]), stop);
        if (need > 0) {
            const int limit = make(IrInst::Address, IrPtr, low);
            fn_.blocks[cur_].back().value = need;
            goOn(make(IrInst::Below, IrI32, make(IrInst::StackPtr, IrPtr), limit), stop, true);
        }
        if (own >= 0) write(IrI32, IrInst::Runtime, calls, make(IrInst::Add, IrI32, own, constant(1)));
        if (total >= 0) write(IrI32, IrInst::Runtime, depth, make(IrInst::Add, IrI32, total, constant(1)));
        return true;
    }

    bool leaves(const IrInst& call) {
        const std::int64_t id = ints_.at(call.args[0]);
        if (counting_ == Counting::None) return true;
        if (counting_ == Counting::Recurs && id < kCounted) less(symbol("shm_calls", 4 * id));
        less(symbol("shm_depth"));
        return true;
    }

    void less(int counter) {
        write(IrI32, IrInst::Runtime, counter, make(IrInst::Add, IrI32, memory(IrI32, IrInst::Runtime, counter), constant(-1)));
    }
};

}

void expand(IrFunction& function, const Target& target, Counting counting) {
    Expander(function, target, counting).run();
}

}
