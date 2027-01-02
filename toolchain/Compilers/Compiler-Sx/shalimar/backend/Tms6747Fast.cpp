// Tms6747Fast.cpp - 2026-12-27 - G. R. Akhtar
// TMS320C6747 assembly for an optimized module. Temporaries are in registers of side A; an int or an address
// has one, a count or a real a pair. The machine does one instruction a cycle here, and a result may come
// cycles after its instruction: the emitter keeps the cycle at which each register has its value, and puts an
// instruction in the earliest cycle, of those written and still idle, where its operands are ready and nothing
// before it in the program is disturbed. A branch takes effect five cycles after it is issued: it is issued
// as early in its block as its condition lets it, beside the instruction of that cycle, and what follows a
// conditional one runs before the machine knows whether to go - so there an instruction that the other way
// must not see done is made conditional itself.
// ISO C++14.
#include "BackEnd.h"
#include "Flow.h"
#include "Registers.h"
#include "Text.h"

#include <algorithm>
#include <bitset>
#include <set>

namespace shalimar {

namespace {

// Registers by number: A0 to A31, then B0 to B31. A pair is named by its even, lower half.
enum { A0, A1, A2, A3, A4, A5, A10 = 10, A11, A12, A13, A14, A15, A30 = 30, A31, B3 = 35, B4 = 36, B15 = 47, Registers = 64 };

const int kArgs[] = {A4, B4, 6, 38, 8, 40, 10, 42, 12, 44};   // the first ten arguments; a pair takes the register above too
const int kRegisterArgs = 10;
const int kSavedBytes = 40;      // below the frame pointer: the registers a caller expects to find as they were
const int kReach = 0x7fff * 4 - 4;
const int kDelay = 5;            // the cycles between a branch and its effect
const int kLoad = 4;             // between a load and its value

// The conditions of instructions are in A0, A1 and A2. What an instruction needs for a moment is in A3, A4,
// A5, A30 and A31, of which A5:A4 and A31:A30 serve as pairs.
const int kSpare = A3, kSpareOne = A4, kSpareTwo = A5, kSpareIndex = A30, kSpareOffset = A31;
const int kPairOne = A4, kPairTwo = A30;

bool isWide(IrKind kind) { return kind == IrI64 || kind == IrF64; }
std::string nameOf(int reg) { return std::string(reg < 32 ? "A" : "B") + decimal(reg % 32); }
std::string pairOf(int reg) { return nameOf(reg + 1) + ":" + nameOf(reg); }

class C6xMachine : public Machine {
public:
    C6xMachine(const std::set<const IrInst*>& joined, const std::set<const IrInst*>& spelled) : joined_(joined), spelled_(spelled) {
        changed[0] = {6, 7, 8, 9, 16, 17, 18, 19, 20, 21, 22, 23};
        kept[0] = {A10, A11, A14};
        changed[1] = {24, 26, 28, 22, 20, 18, 16, 8, 6};   // all but the first three are pairs of registers an int may have instead
        kept[1] = {A12};
    }

    int classOf(IrKind kind) const override { return isWide(kind) ? 1 : 0; }
    int widthOf(int kind) const override { return kind == 1 ? 2 : 1; }

    // A number or a name is written where it is read, unless a loop reads what was made before it: there
    // it has a register like any value, and is made once.
    bool needsNone(const IrFunction&, const IrInst& inst) const override {
        return inst.op == IrInst::StackPtr || joined_.count(&inst) > 0 || spelled_.count(&inst) > 0;
    }

    // The machine divides by a function of TI's library.
    bool changesRegisters(const IrInst& inst) const override {
        return inst.op == IrInst::Call || inst.op == IrInst::Div || inst.op == IrInst::Rem || inst.op == IrInst::FDiv;
    }

    // The seventh argument and those after it travel in registers that are otherwise kept.
    std::vector<int> spoils(const IrInst& inst) const override {
        if (inst.op != IrInst::Call || inst.args.size() <= 6) return {};
        return inst.args.size() > 8 ? std::vector<int>{A10, A11, A12} : std::vector<int>{A10, A11};
    }

    bool keepsApart(const IrInst&, int) const override { return false; }

private:
    const std::set<const IrInst*>& joined_;
    const std::set<const IrInst*>& spelled_;
};

// What an instruction is conditional on: a register, and whether it is done when the register is not zero.
struct Condition {
    int  reg;
    bool whenSet;
};

class C6xEmitter {
public:
    explicit C6xEmitter(const IrModule& module) : module_(module) {}

    std::string run() {
        std::string out = "; " + module_.source + "\n\t.text\n";
        for (std::vector<IrFunction>::size_type i = 0; i < module_.functions.size(); ++i) {
            index_ = static_cast<int>(i);
            out += function(module_.functions[i]);
        }
        if (module_.globalCount > 0) out += "\n\t.global\tshm_globals\n\t.bss\tshm_globals, " + decimal(8L * module_.globalCount) + ", 8\n";
        out += "\n\t.sect\t\".const\"\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            const std::string text = module_.bytes[i] + std::string(1, '\0');
            out += "L$shmb" + decimal(static_cast<long>(i)) + ":";
            for (std::string::size_type k = 0; k < text.size(); ++k) {
                out += k % 16 == 0 ? "\n\t.byte\t" : ", ";
                out += decimal(static_cast<unsigned char>(text[k]));
            }
            out += "\n";
        }
        for (const std::string& name : named_) {
            bool own = false;
            for (const IrFunction& each : module_.functions)
                if (each.name == name) own = true;
            if (!own) out += "\t.ref\t" + name + "\n";
        }
        return out;
    }

private:
    struct Def {
        int reg;
        int delay;
    };
    struct Move {
        int to, from;
    };
    // An instruction reads or writes memory; a pair's lower half comes a cycle early; an operand comes from
    // side B, and the assembler picks the unit - so none of side A's may be held.
    enum { Memory = 1, Early = 2, Crossed = 4, Placed = 8, Apart = 16 };   // Placed: not before what is written; Apart: memory no store reaches

    const IrModule&            module_;
    const IrFunction*          fn_ = nullptr;
    const Placing*             placing_ = nullptr;
    const Liveness*            liveness_ = nullptr;
    const Graph*               graph_ = nullptr;
    std::vector<const IrInst*> written_;   // for a temporary made once from nothing that changes, the instruction
    std::set<const IrInst*>    joined_;
    std::set<const IrInst*>    spelled_;   // numbers and names written where they are read
    std::vector<int>           slotAt_;
    int                        homesAt_ = 0, size_ = 0, index_ = 0;
    bool                       framed_ = false, calls_ = false;
    int                        filled_ = 0;   // the most arguments of one call
    std::set<std::string>      named_;

    // The cycles of the function so far, and the labels that stand before some of them.
    std::vector<std::string>                 cycles_;
    std::vector<std::pair<int, std::string>> labels_;
    int  ready_[Registers], landed_[Registers], heldTo_[Registers], lastRead_[Registers];
    std::vector<unsigned char> holds_;   // for each cycle, the units of side A that a double issued before it holds
    std::vector<std::uint64_t> touched_; // for each cycle, the registers its instruction reads or writes
    std::vector<int>           starts_;  // for each block, the cycle it begins at, once it has begun
    int  lastStore_ = -1;
    int  floor_ = 0;               // no branch is issued before this cycle: its block begins here, or a call ended
    int  shadowEnd_ = -1;          // to this cycle, what is issued runs whether or not the last conditional branch goes
    Condition guard_ = {A0, true}; // what says it does not go
    bool predicable_ = false;      // whether every way to here has set the guard
    std::bitset<Registers> shadowLive_;
    int  nextCondition_ = 0;

    // ---- cycles ----

    int now() const { return static_cast<int>(cycles_.size()); }
    void pad(int cycle) { while (now() < cycle) cycles_.push_back("NOP"); }
    static int unitOf(char letter) { return letter == 'L' ? 0 : letter == 'S' ? 1 : letter == 'M' ? 2 : 3; }

    bool isShadowed(int cycle) const { return cycle <= shadowEnd_; }

    bool isHeld(char unit, int cycle) const {
        return cycle < static_cast<int>(holds_.size()) && (holds_[cycle] >> unitOf(unit) & 1) != 0;
    }
    void touch(int cycle, std::uint64_t registers) {
        if (touched_.size() <= static_cast<std::vector<std::uint64_t>::size_type>(cycle)) touched_.resize(cycle + 1, 0);
        touched_[cycle] |= registers;
    }

    // A branch issued at a cycle takes effect while some results are still on their way. Whether the code at
    // `from`, where it goes, leaves each of those registers alone until its result is there.
    bool landsClear(int cycle, int from) const {
        for (int reg = 0; reg < Registers; ++reg) {
            int at = from;
            for (int time = cycle + kDelay + 1; time <= landed_[reg]; ++time, ++at) {
                if (at >= now()) return false;
                if (static_cast<std::vector<std::uint64_t>::size_type>(at) < touched_.size() && (touched_[at] >> reg & 1)) return false;
            }
        }
        return true;
    }

    bool isUnsafe(int cycle, std::initializer_list<Def> defs, int flags) const {
        if (!isShadowed(cycle)) return false;
        bool unsafe = (flags & Memory) != 0;
        for (const Def& def : defs)
            if (shadowLive_[def.reg] || def.delay > 0) unsafe = true;
        return unsafe;
    }

    // One instruction, at the first cycle that suits it: an idle one among those issued, where nothing that
    // comes before it in the program is disturbed, or a new one. The units are the letters it has a form on;
    // held is how many cycles more a double keeps its unit and reads its operands.
    int issue(const std::string& mnemonic, const char* units, const std::string& operands, std::initializer_list<int> reads,
              std::initializer_list<Def> defs, int flags = 0, int held = 0) {
        const bool isStore = (flags & Memory) && defs.size() == 0;
        int cycle = isStore || held > 0 || (flags & Placed) ? now() : floor_;   // a store keeps its place; so does what holds a unit
        for (int reg : reads) cycle = std::max(cycle, ready_[reg]);
        bool first = true;
        for (const Def& def : defs) {
            const int lands = def.delay - (first && (flags & Early) ? 1 : 0);
            cycle = std::max(cycle, std::max(landed_[def.reg] + 1, std::max(heldTo_[def.reg], lastRead_[def.reg])) - lands);
            first = false;
        }
        if ((flags & Memory) && !(flags & Apart)) cycle = std::max(cycle, lastStore_ + 1);
        const bool sideA = defs.size() == 0 || defs.begin()->reg < 32;   // side B's units are never held
        char unit = 0;
        for (;; ++cycle) {
            if (cycle < now() && cycles_[cycle] != "NOP") continue;
            if (isUnsafe(cycle, defs, flags) && !predicable_) continue;
            if ((flags & Crossed) && (isHeld('L', cycle) || isHeld('S', cycle))) continue;
            for (const char* each = units; *each && !unit; ++each)
                if (!sideA || !isHeld(*each, cycle)) unit = *each;
            if (unit || !*units) break;
        }
        pad(cycle);
        std::string text;
        if (isUnsafe(cycle, defs, flags)) {
            text = conditional(guard_);
            lastRead_[guard_.reg] = std::max(lastRead_[guard_.reg], cycle);
            touch(cycle, std::uint64_t(1) << guard_.reg);
        }
        text += "\t" + mnemonic;
        if (unit) text += std::string("\t.") + unit + (sideA ? "1" : "2");
        text += "\t" + operands;
        if (cycle == now()) cycles_.push_back(text);
        else cycles_[cycle] = text;
        for (const Def& def : defs) {
            ready_[def.reg] = cycle + def.delay + 1;
            landed_[def.reg] = cycle + def.delay;
        }
        for (int reg : reads) lastRead_[reg] = std::max(lastRead_[reg], cycle + held);
        std::uint64_t registers = 0;
        for (int reg : reads) registers |= std::uint64_t(1) << reg;
        for (const Def& def : defs) registers |= std::uint64_t(1) << def.reg;
        touch(cycle, registers);
        if (isStore) lastStore_ = cycle;
        if (held > 0) {
            for (int reg : reads) heldTo_[reg] = std::max(heldTo_[reg], cycle + held);
            if (holds_.size() < static_cast<std::vector<unsigned char>::size_type>(cycle + held + 1)) holds_.resize(cycle + held + 1, 0);
            for (int at = cycle + 1; unit && sideA && at <= cycle + held; ++at) holds_[at] |= static_cast<unsigned char>(1 << unitOf(unit));
        }
        return cycle;
    }

    static std::string conditional(const Condition& condition) {
        return std::string("[") + (condition.whenSet ? "" : "!") + nameOf(condition.reg) + "]";
    }

    // A register for a condition: not the one that guards what is being issued.
    int condition() {
        for (;;) {
            nextCondition_ = (nextCondition_ + 1) % 3;
            if (!(isShadowed(now()) && nextCondition_ == guard_.reg)) return nextCondition_;
        }
    }

    void settle() {   // after a call, every register has what it will have
        for (int reg = 0; reg < Registers; ++reg) ready_[reg] = landed_[reg] = heldTo_[reg] = lastRead_[reg] = 0;
        holds_.clear();
        lastStore_ = -1;
        floor_ = now();
    }

    int lastLanding() const {
        int last = 0;
        for (int reg = 0; reg < Registers; ++reg) last = std::max(last, landed_[reg]);
        return last;
    }

    // ---- small instructions ----

    void move(int to, int from) {
        if (to == from) return;
        const bool sameSide = to < 32 && from < 32;
        issue("MV", sameSide ? "LS" : "", nameOf(from) + ", " + nameOf(to), {from}, {{to, 0}}, sameSide ? 0 : Crossed);
    }
    void movePair(int to, int from) {
        move(to, from);
        move(to + 1, from + 1);
    }

    void constant(const std::string& value, int reg) {
        issue("MVKL", "S", value + ", " + nameOf(reg), {}, {{reg, 0}});
        issue("MVKH", "S", value + ", " + nameOf(reg), {reg}, {{reg, 0}});
    }
    void constant(std::int64_t value, int reg) {
        if (value >= -32768 && value <= 32767) issue("MVK", "S", decimal(value) + ", " + nameOf(reg), {}, {{reg, 0}});
        else constant(decimal(static_cast<std::int32_t>(value)), reg);
    }

    std::string symbol(const std::string& name, std::int64_t offset = 0) {
        named_.insert(name);
        return offset ? name + "+" + decimal(offset) : name;
    }

    // ---- the frame ----

    static std::string near(int offset) { return "*+B15(" + decimal(offset) + ")"; }

    void frameLoad(IrKind kind, int offset, int reg) {
        if (offset + 4 > kReach) {
            constant(offset, kSpareOffset);
            issue("ADD", "", nameOf(kSpareOffset) + ", B15, " + nameOf(kSpareOffset), {kSpareOffset, B15}, {{kSpareOffset, 0}}, Crossed);
            if (isWide(kind)) issue("LDDW", "", "*" + nameOf(kSpareOffset) + ", " + pairOf(reg), {kSpareOffset}, {{reg, kLoad}, {reg + 1, kLoad}}, Memory);
            else issue("LDW", "", "*" + nameOf(kSpareOffset) + ", " + nameOf(reg), {kSpareOffset}, {{reg, kLoad}}, Memory);
            return;
        }
        issue("LDW", "", near(offset) + ", " + nameOf(reg), {B15}, {{reg, kLoad}}, Memory);
        if (isWide(kind)) issue("LDW", "", near(offset + 4) + ", " + nameOf(reg + 1), {B15}, {{reg + 1, kLoad}}, Memory);
    }

    void frameStore(IrKind kind, int offset, int reg) {
        if (offset + 4 > kReach) {
            constant(offset, kSpareOffset);
            issue("ADD", "", nameOf(kSpareOffset) + ", B15, " + nameOf(kSpareOffset), {kSpareOffset, B15}, {{kSpareOffset, 0}}, Crossed);
            if (isWide(kind)) issue("STDW", "", pairOf(reg) + ", *" + nameOf(kSpareOffset), {kSpareOffset, reg, reg + 1}, {}, Memory);
            else issue("STW", "", nameOf(reg) + ", *" + nameOf(kSpareOffset), {kSpareOffset, reg}, {}, Memory);
            return;
        }
        issue("STW", "", nameOf(reg) + ", " + near(offset), {B15, reg}, {}, Memory);
        if (isWide(kind)) issue("STW", "", nameOf(reg + 1) + ", " + near(offset + 4), {B15, reg + 1}, {}, Memory);
    }

    // ---- where a temporary is ----

    IrKind kindOf(int temp) const { return fn_->temps[temp]; }
    int regOf(int temp) const { return placing_->reg[temp]; }
    int homeOf(int temp) const { return homesAt_ + 8 * placing_->home[temp]; }
    const IrInst* writtenBy(int temp) const { return written_[temp]; }
    bool isWanted(int temp) const { return regOf(temp) >= 0 || (placing_->home[temp] >= 0 && !writtenBy(temp)); }

    bool isSmall(int temp, std::int64_t low, std::int64_t high) const {
        const IrInst* inst = writtenBy(temp);
        return inst && inst->op == IrInst::Const && regOf(temp) < 0 && inst->value >= low && inst->value <= high;
    }
    std::int64_t valueOf(int temp) const { return writtenBy(temp)->value; }

    // What is made from nothing that changes, into a register; a pair for a count or a real.
    void write(int reg, const IrInst& inst) {
        switch (inst.op) {
        case IrInst::Const:
            constant(static_cast<std::int64_t>(static_cast<std::int32_t>(inst.value)), reg);
            if (isWide(inst.kind)) constant(inst.value >> 32, reg + 1);
            break;
        case IrInst::FConst: {
            const std::string bits = bitsOf(inst.real);
            const bool zero = bits == "0000000000000000";
            if (zero) constant(0, reg), constant(0, reg + 1);
            else constant("0x" + bits.substr(8), reg), constant("0x" + bits.substr(0, 8), reg + 1);
            break;
        }
        case IrInst::Bytes:      constant("L$shmb" + decimal(inst.value), reg); break;
        case IrInst::Symbol:     constant(symbol(inst.name, inst.value), reg); break;
        case IrInst::AddrGlobal: constant(symbol("shm_globals", 8 * inst.value), reg); break;
        case IrInst::AddrLocal:
            constant(slotAt_[inst.value], reg);
            issue("ADD", "", nameOf(reg) + ", B15, " + nameOf(reg), {reg, B15}, {{reg, 0}}, Crossed);
            break;
        case IrInst::StackPtr:   move(reg, B15); break;
        default: break;
        }
    }

    // A register that holds the temporary: its own, or the spare one, filled.
    int value(int temp, int spare) {
        if (regOf(temp) >= 0) return regOf(temp);
        if (const IrInst* inst = writtenBy(temp)) write(spare, *inst);
        else frameLoad(kindOf(temp), homeOf(temp), spare);
        return spare;
    }

    int target(int temp, int spare) const { return regOf(temp) >= 0 ? regOf(temp) : spare; }
    void keep(int temp, int reg) {
        if (regOf(temp) < 0 && isWanted(temp)) frameStore(kindOf(temp), homeOf(temp), reg);
    }

    std::bitset<Registers> registersOf(const std::vector<bool>& temps) const {
        std::bitset<Registers> set;
        set[B15] = set[A15] = set[B3] = true;
        for (std::vector<bool>::size_type t = 0; t < temps.size(); ++t) {
            if (!temps[t] || regOf(static_cast<int>(t)) < 0) continue;
            set[regOf(static_cast<int>(t))] = true;
            if (isWide(kindOf(static_cast<int>(t)))) set[regOf(static_cast<int>(t)) + 1] = true;
        }
        return set;
    }

    // ---- a function ----

    // The numbers and names that no loop reads from outside it need no register.
    void writeWhereRead(const IrFunction& function, const Graph& graph, const Counts& counts) {
        const std::vector<Loop> loops = loopsOf(function, graph);
        spelled_.clear();
        std::vector<int> madeIn(function.temps.size(), -1);
        std::vector<const IrInst*> made(function.temps.size(), nullptr);
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b)
            for (const IrInst& inst : function.blocks[b])
                if ((inst.op == IrInst::Const || inst.op == IrInst::Symbol) && counts.assigned[inst.dst] == 1)
                    madeIn[inst.dst] = static_cast<int>(b), made[inst.dst] = &inst;
        std::vector<bool> spared(function.temps.size(), false);
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b)
            for (const IrInst& inst : function.blocks[b])
                for (int arg : inst.args)
                    for (const Loop& loop : loops)
                        if (madeIn[arg] >= 0 && loop.holds[b] && !loop.holds[madeIn[arg]]) spared[arg] = true;
        for (std::vector<const IrInst*>::size_type temp = 0; temp < made.size(); ++temp)
            if (made[temp] && !spared[temp]) spelled_.insert(made[temp]);
    }

    std::string function(const IrFunction& given) {
        IrFunction function = given;
        sinkCompares(function);
        fn_ = &function;
        joined_.clear();
        const Counts counts(function);
        for (const IrBlock& block : function.blocks) {
            if (block.size() < 2 || block.back().op != IrInst::CondBr) continue;
            const IrInst& before = block[block.size() - 2];
            if (before.dst == block.back().args[0] && before.op >= IrInst::Eq && before.op <= IrInst::Below &&
                counts.assigned[before.dst] == 1 && counts.read[before.dst] == 1) joined_.insert(&before);
        }
        const Graph graph(function);
        writeWhereRead(function, graph, counts);
        const C6xMachine machine(joined_, spelled_);
        const Placing placing(function, machine);
        const Liveness liveness(function, graph);
        placing_ = &placing;
        graph_ = &graph;
        liveness_ = &liveness;
        written_.assign(function.temps.size(), nullptr);
        for (const IrBlock& block : function.blocks) {
            for (const IrInst& inst : block) {
                if (inst.dst < 0 || counts.assigned[inst.dst] != 1) continue;
                switch (inst.op) {
                case IrInst::Const: case IrInst::FConst: case IrInst::Bytes: case IrInst::Symbol: case IrInst::AddrLocal:
                case IrInst::AddrGlobal: case IrInst::StackPtr:
                    written_[inst.dst] = &inst;
                    break;
                default: break;
                }
            }
        }

        cycles_.clear();
        labels_.clear();
        touched_.clear();
        starts_.assign(function.blocks.size(), -1);
        settle();
        shadowEnd_ = -1;
        layOut();
        prologue();
        arrive();
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            const int block = static_cast<int>(b);
            // What is still on its way when a loop begins would be waited for on every turn: it is waited for here.
            bool isLoop = false;
            for (int from : graph.before[b]) isLoop = isLoop || from >= block;
            if (isLoop) {
                pad(std::max(std::max(shadowEnd_, lastLanding()) + 1, static_cast<int>(holds_.size())));
            }
            labels_.push_back({now(), label(block)});
            starts_[block] = now();
            floor_ = now();
            if (graph.before[b].size() != 1) predicable_ = false;
            for (const IrInst& inst : function.blocks[b]) instruction(inst, block + 1);
        }

        std::string out = "\n\t.global\t" + function.name + "\n" + function.name + ":\n";
        std::vector<std::pair<int, std::string>>::size_type nextLabel = 0;
        int idle = 0;
        const auto flush = [&]() {
            for (; idle > 0; idle -= std::min(idle, 9)) out += "\tNOP\t" + decimal(std::min(idle, 9)) + "\n";
        };
        for (int cycle = 0; cycle <= now(); ++cycle) {
            for (; nextLabel < labels_.size() && labels_[nextLabel].first == cycle; ++nextLabel) {
                flush();
                out += labels_[nextLabel].second + ":\n";
            }
            if (cycle == now()) break;
            if (cycles_[cycle] == "NOP") { ++idle; continue; }
            flush();
            out += cycles_[cycle] + "\n";
        }
        flush();
        return out + "\t.sect\t\".c6xabi.exidx:.text\"\n\t.align\t4\n\t.ulong\t$EXIDX_FUNC(" + function.name + ")\n\t.ulong\t0x83ff0207\n\t.text\n";
    }

    std::string label(int block) const { return "L$shm" + decimal(index_) + "_" + decimal(block); }

    static bool isCall(const IrInst& inst) {
        return inst.op == IrInst::Call || inst.op == IrInst::Div || inst.op == IrInst::Rem || inst.op == IrInst::FDiv;
    }

    // Where the arguments past the tenth lie, from the stack pointer at the call; the end of them.
    std::vector<int> stacked(const std::vector<IrKind>& kinds, int& end) const {
        std::vector<int> places;
        int offset = 4;
        end = 0;
        for (std::vector<IrKind>::size_type i = 0; i < kinds.size(); ++i) {
            if (static_cast<int>(i) < kRegisterArgs) { places.push_back(-1); continue; }
            const int size = isWide(kinds[i]) ? 8 : 4;
            offset = (offset + size - 1) / size * size;
            places.push_back(offset);
            offset += size;
            end = offset;
        }
        return places;
    }

    std::vector<IrKind> kindsOf(const std::vector<int>& temps) const {
        std::vector<IrKind> kinds;
        for (int temp : temps) kinds.push_back(kindOf(temp));
        return kinds;
    }

    // The frame, from the stack pointer up: the word a called function writes and the arguments past the tenth,
    // the slots that stayed, the temporaries without a register, and the registers kept for the caller.
    void layOut() {
        int most = 0;
        calls_ = false;
        filled_ = 0;
        for (const IrBlock& block : fn_->blocks) {
            for (const IrInst& inst : block) {
                if (!isCall(inst)) continue;
                calls_ = true;
                int end = 0;
                if (inst.op == IrInst::Call) stacked(kindsOf(inst.args), end);
                if (inst.op == IrInst::Call) filled_ = std::max(filled_, static_cast<int>(inst.args.size()));
                most = std::max(most, end);
            }
        }
        int at = calls_ ? 8 + (most + 7) / 8 * 8 : 0;
        slotAt_.assign(fn_->slots.size(), -1);
        for (std::vector<IrKind>::size_type slot = 0; slot < fn_->slots.size(); ++slot) {
            if (!fn_->holders.empty() && fn_->holders[slot] >= 0) continue;
            slotAt_[slot] = at;
            at += 8;
        }
        homesAt_ = at;
        at += 8 * placing_->homes;
        bool keeps = false;
        for (int reg : {A10, A11, A12, A14}) keeps = keeps || placing_->isUsed[reg];
        framed_ = calls_ || at > 0 || keeps || fn_->paramCount > kRegisterArgs;
        size_ = kSavedBytes + (at + 7) / 8 * 8;
    }

    // The registers kept, each with its place below the frame pointer: those that hold temporaries, and
    // those that the arguments of a call past the sixth are put in.
    std::vector<std::pair<int, int>> saved() const {
        static const int order[] = {A10, A11, A12, A13, 42, 43, 44, 45};   // then B10 to B13
        std::vector<std::pair<int, int>> list;
        if (calls_) list.push_back({B3, 4});
        for (int i = 0; i < 8; ++i) {
            const int reg = order[i];
            const int argument = reg >= 32 ? (reg < 44 ? 7 : 9) : reg < A12 ? 6 : 8;
            const bool holds = reg < 32 && placing_->isUsed[reg == A13 ? A12 : reg];
            if (holds || filled_ > argument) list.push_back({reg, 8 + 4 * i});
        }
        if (placing_->isUsed[A14]) list.push_back({A14, 40});
        return list;
    }

    void prologue() {
        if (!framed_) return;
        issue("STW", "", "A15, *B15", {A15, B15}, {}, Memory);
        issue("MV", "", "B15, A15", {B15}, {{A15, 0}}, Crossed);
        for (const std::pair<int, int>& each : saved())
            issue("STW", "", nameOf(each.first) + ", *-A15(" + decimal(each.second) + ")", {each.first, A15}, {}, Memory);
        if (size_ <= 32767) {
            issue("ADDK", "", decimal(-size_) + ", B15", {B15}, {{B15, 0}});
        } else {
            constant(size_, kSpare);
            issue("SUB", "", "B15, " + nameOf(kSpare) + ", B15", {B15, kSpare}, {{B15, 0}});
        }
    }

    void epilogue() {
        if (framed_) {
            for (const std::pair<int, int>& each : saved())
                issue("LDW", "", "*-A15(" + decimal(each.second) + "), " + nameOf(each.first), {A15}, {{each.first, kLoad}}, Memory | Apart);
            issue("MV", "", "A15, B15", {A15}, {{B15, 0}}, Placed);   // the stack is given back after what was read from it
            issue("LDW", "", "*A15, A15", {A15}, {{A15, kLoad}}, Memory);
        }
        leave({B3, true}, "B3", false);
    }

    // ---- moves that happen as if at once ----

    void shuffle(std::vector<Move> moves) {
        moves.erase(std::remove_if(moves.begin(), moves.end(), [](const Move& each) { return each.to == each.from; }), moves.end());
        while (!moves.empty()) {
            std::vector<Move>::size_type free = moves.size();
            for (std::vector<Move>::size_type i = 0; i < moves.size() && free == moves.size(); ++i) {
                bool isRead = false;
                for (const Move& other : moves)
                    if (&other != &moves[i] && other.from == moves[i].to) isRead = true;
                if (!isRead) free = i;
            }
            if (free < moves.size()) {
                move(moves[free].to, moves[free].from);
                moves.erase(moves.begin() + free);
                continue;
            }
            const int from = moves[0].from;
            move(kSpare, from);
            for (Move& each : moves)
                if (each.from == from) each.from = kSpare;
        }
    }

    static void both(std::vector<Move>& moves, int to, int from, IrKind kind) {
        moves.push_back({to, from});
        if (isWide(kind)) moves.push_back({to + 1, from + 1});
    }

    void arrive() {
        const std::vector<IrKind> kinds(fn_->slots.begin(), fn_->slots.begin() + fn_->paramCount);
        int end = 0;
        const std::vector<int> places = stacked(kinds, end);
        std::vector<Move> moves;
        for (int i = 0; i < fn_->paramCount; ++i) {
            const int holder = fn_->holders.empty() ? -1 : fn_->holders[i];
            if (places[i] >= 0 || (holder >= 0 && !isWanted(holder))) continue;
            if (holder >= 0 && regOf(holder) >= 0) both(moves, regOf(holder), kArgs[i], kinds[i]);
            else frameStore(kinds[i], holder >= 0 ? homeOf(holder) : slotAt_[i], kArgs[i]);
        }
        shuffle(moves);
        for (int i = 0; i < fn_->paramCount; ++i) {
            const int holder = fn_->holders.empty() ? -1 : fn_->holders[i];
            if (places[i] < 0 || (holder >= 0 && !isWanted(holder))) continue;
            const int reg = holder >= 0 && regOf(holder) >= 0 ? regOf(holder) : kPairOne;
            const std::string from = "*+A15(" + decimal(places[i]) + ")";
            if (isWide(kinds[i])) issue("LDDW", "", from + ", " + pairOf(reg), {A15}, {{reg, kLoad}, {reg + 1, kLoad}}, Memory);
            else issue("LDW", "", from + ", " + nameOf(reg), {A15}, {{reg, kLoad}}, Memory);
            if (holder < 0) frameStore(kinds[i], slotAt_[i], reg);
            else keep(holder, reg);
        }
    }

    // ---- calls ----

    void callTo(const std::string& name) {
        pad(std::max(std::max(now(), static_cast<int>(holds_.size())), std::max(shadowEnd_ + 1, lastLanding() - kDelay)));
        touch(now(), ~std::uint64_t(0));
        cycles_.push_back("\tCALLP\t" + symbol(name) + ", B3");
        settle();
    }

    void answer(const IrInst& inst) {
        if (inst.dst < 0 || !isWanted(inst.dst)) return;
        if (regOf(inst.dst) < 0) keep(inst.dst, kPairOne);
        else if (isWide(inst.kind)) movePair(regOf(inst.dst), A4);
        else move(regOf(inst.dst), A4);
    }

    void call(const IrInst& inst, const std::string& name) {
        const std::vector<IrKind> kinds = kindsOf(inst.args);
        int end = 0;
        const std::vector<int> places = stacked(kinds, end);
        std::vector<Move> moves;
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            const int arg = inst.args[i];
            if (places[i] < 0) {
                if (regOf(arg) >= 0) both(moves, kArgs[i], regOf(arg), kinds[i]);
                continue;
            }
            const int reg = value(arg, kPairOne);
            if (isWide(kinds[i])) issue("STDW", "", pairOf(reg) + ", " + near(places[i]), {B15, reg, reg + 1}, {}, Memory);
            else issue("STW", "", nameOf(reg) + ", " + near(places[i]), {B15, reg}, {}, Memory);
        }
        shuffle(moves);
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i)
            if (places[i] < 0 && regOf(inst.args[i]) < 0) value(inst.args[i], kArgs[i]);
        callTo(name);
        answer(inst);
    }

    // ---- branches ----

    // The branch that ends a block, or leaves it for a place where the runtime stops the program. It is issued
    // as early as the block and its condition allow, beside the instruction of that cycle; where it need not
    // be taken, what is issued after it and before its effect is in its shadow.
    void leave(Condition taken, const std::string& to, bool isConditional, int target = -1, bool mayHoist = true) {
        const bool always = !isConditional;
        int cycle = mayHoist ? std::max(floor_, now() - kDelay) : now();
        if (always && to == "B3") cycle = std::max(cycle, ready_[B3]);
        if (isConditional) cycle = std::max(cycle, ready_[taken.reg]);
        // Where it goes, every register must have what was sent to it, or be left alone until it has: which
        // can be seen of a place already written, and not of one still to come.
        const int from = target >= 0 ? starts_[target] : -1;
        const int landed = lastLanding() - kDelay;
        while (cycle < landed && (from < 0 || !landsClear(cycle, from))) ++cycle;
        std::string text;
        bool isChained = false;
        if (isShadowed(cycle)) {
            if (always && predicable_) {
                text = conditional(guard_);
            } else if (always || !predicable_ || shadowEnd_ + 1 - now() <= 2) {
                cycle = shadowEnd_ + 1;
            } else {
                taken = chained(taken);   // two instructions, then the branch
                cycle = std::max(now(), ready_[taken.reg]);
                isChained = true;
            }
        }
        if (isConditional) text = conditional(taken);
        else if (!text.empty()) lastRead_[guard_.reg] = std::max(lastRead_[guard_.reg], cycle);
        if (isConditional) lastRead_[taken.reg] = std::max(lastRead_[taken.reg], cycle);
        if (to == "B3") lastRead_[B3] = std::max(lastRead_[B3], cycle);
        text += "\tB\t.S2\t" + to;
        pad(cycle);
        touch(cycle, std::uint64_t(1) << (isConditional ? taken.reg : to == "B3" ? B3 : guard_.reg));
        if (cycle == now()) cycles_.push_back(text);
        else if (cycles_[cycle] == "NOP") cycles_[cycle] = text;
        else cycles_[cycle] += "\n||" + text;
        floor_ = cycle + 1;
        if (always) {
            pad(cycle + 1 + kDelay);
            shadowEnd_ = -1;
            return;
        }
        // Not taken, the machine goes on: to the end of the shadow an instruction is done only if it may be.
        const std::bitset<Registers> live = registersOf(liveness_->in[target]);
        if (isChained) {
            shadowLive_ |= live;   // chained() has made the guard of both
        } else {
            shadowLive_ = live;
            predicable_ = true;
            guard_ = {taken.reg, !taken.whenSet};
        }
        shadowEnd_ = cycle + kDelay;
    }

    // In the shadow of a branch a second one must not be taken where the first is. From the first one's guard
    // and the second one's condition: the condition to take the second, and - in the guard's register - the
    // guard of what follows both. Every flag is 0 or 1.
    Condition chained(const Condition& taken) {
        const std::string g = nameOf(guard_.reg), c = nameOf(taken.reg);
        int spare = 0;
        while (spare == guard_.reg || spare == taken.reg) ++spare;
        const std::string x = nameOf(spare);
        const auto two = [&](const char* first, const std::string& a, const char* second, const std::string& b) {
            issue(first, "L", a + ", " + x, {guard_.reg, taken.reg}, {{spare, 0}});
            issue(second, "L", b + ", " + g, {guard_.reg, taken.reg}, {{guard_.reg, 0}});
        };
        Condition result = {spare, true};
        if (guard_.whenSet && taken.whenSet) {
            two("AND", g + ", " + c, "ANDN", g + ", " + c);
        } else if (guard_.whenSet) {
            two("ANDN", g + ", " + c, "AND", g + ", " + c);
        } else if (taken.whenSet) {
            two("ANDN", c + ", " + g, "OR", g + ", " + c);
            guard_.whenSet = false;
            return result;
        } else {
            two("OR", c + ", " + g, "ANDN", c + ", " + g);
            result.whenSet = false;
        }
        guard_.whenSet = true;
        return result;
    }

    void branchTo(const Condition& taken, int target) { leave(taken, label(target), true, target); }

    void jump(int target, int next) {
        if (target != next) leave({A0, true}, label(target), false, target);
    }

    // ---- compares ----

    // A compare into a register; whether the answer is the register's or its opposite.
    bool compare(const IrInst& inst, int to) {
        int a = inst.args[0], b = inst.args[1];
        const IrKind kind = kindOf(a);
        const std::string dst = nameOf(to);
        IrInst::Op op = inst.op;
        if (kind == IrF64) {
            const int x = value(a, kPairOne), y = value(b, kPairTwo);
            const std::string operands = pairOf(x) + ", " + pairOf(y) + ", ";
            const auto test = [&](const char* name, int reg) {
                issue(name, "S", operands + nameOf(reg), {x, x + 1, y, y + 1}, {{reg, 1}}, 0, 1);
            };
            if (op == IrInst::Eq || op == IrInst::Ne) {
                test("CMPEQDP", to);
                return op == IrInst::Eq;
            }
            const bool less = op == IrInst::Lt || op == IrInst::Le;
            test(less ? "CMPLTDP" : "CMPGTDP", to);
            if (op == IrInst::Le || op == IrInst::Ge) {
                test("CMPEQDP", kSpare);
                issue("OR", "L", dst + ", " + nameOf(kSpare) + ", " + dst, {to, kSpare}, {{to, 0}});
            }
            return true;
        }
        if (kind == IrI64) return compareCounts(inst, to);

        bool answer = true;
        if (op == IrInst::Ne) op = IrInst::Eq, answer = false;
        if (op == IrInst::Le) op = IrInst::Gt, answer = false;
        if (op == IrInst::Ge) op = IrInst::Lt, answer = false;
        const bool isUnsigned = op == IrInst::Below;
        // A small number may stand first; then the compare is read the other way round.
        if (isSmall(b, isUnsigned ? 0 : -16, 15) && !isSmall(a, isUnsigned ? 0 : -16, 15)) {
            std::swap(a, b);
            op = op == IrInst::Lt ? IrInst::Gt : op == IrInst::Gt ? IrInst::Lt : op == IrInst::Below ? IrInst::Ge : op;
        }
        const char* const name = op == IrInst::Eq ? "CMPEQ" : op == IrInst::Lt ? "CMPLT" : op == IrInst::Gt ? "CMPGT"
                               : op == IrInst::Below ? "CMPLTU" : "CMPGTU";   // Ge stands for above, here only
        const int y = value(b, kSpareOne);
        if (isSmall(a, isUnsigned || op == IrInst::Ge ? 0 : -16, 15)) {
            issue(name, "L", decimal(valueOf(a)) + ", " + nameOf(y) + ", " + dst, {y}, {{to, 0}});
        } else {
            const int x = value(a, kSpare);
            issue(name, "L", nameOf(x) + ", " + nameOf(y) + ", " + dst, {x, y}, {{to, 0}});
        }
        return answer;
    }

    // Two counts of 64 bits: by their upper halves, and where those are equal by the lower ones, unsigned.
    bool compareCounts(const IrInst& inst, int to) {
        int a = inst.args[0], b = inst.args[1];
        IrInst::Op op = inst.op;
        if (op == IrInst::Gt || op == IrInst::Ge) std::swap(a, b), op = op == IrInst::Gt ? IrInst::Lt : IrInst::Le;
        const int x = value(a, kPairOne), y = value(b, kPairTwo);
        const std::string dst = nameOf(to), low = nameOf(x) + ", " + nameOf(y) + ", ", high = nameOf(x + 1) + ", " + nameOf(y + 1) + ", ";
        const std::string spare = nameOf(kSpare);
        issue("CMPEQ", "L", high + spare, {x + 1, y + 1}, {{kSpare, 0}});
        if (op == IrInst::Eq || op == IrInst::Ne) {
            issue("CMPEQ", "L", low + dst, {x, y}, {{to, 0}});
            issue("AND", "L", dst + ", " + spare + ", " + dst, {to, kSpare}, {{to, 0}});
            return op == IrInst::Eq;
        }
        issue(op == IrInst::Lt ? "CMPLTU" : "CMPGTU", "L", low + dst, {x, y}, {{to, 0}});
        issue(op == IrInst::Lt ? "AND" : "ANDN", "L", spare + ", " + dst + ", " + spare, {to, kSpare}, {{kSpare, 0}});
        issue("CMPLT", "L", high + dst, {x + 1, y + 1}, {{to, 0}});
        issue("OR", "L", dst + ", " + spare + ", " + dst, {to, kSpare}, {{to, 0}});
        return true;
    }

    void truth(const IrInst& inst) {
        const int to = regOf(inst.dst) >= 0 ? regOf(inst.dst) : condition();
        if (!compare(inst, to)) issue("XOR", "L", "1, " + nameOf(to) + ", " + nameOf(to), {to}, {{to, 0}});
        keep(inst.dst, to);
    }

    void branch(const IrInst& inst, const IrInst* compared, int next) {
        Condition taken = {condition(), true};
        if (compared) {
            taken.whenSet = compare(*compared, taken.reg);
        } else {   // any number but zero goes: the flag is 1 where it is zero
            const int reg = value(inst.args[0], kSpare);
            issue("CMPEQ", "L", "0, " + nameOf(reg) + ", " + nameOf(taken.reg), {reg}, {{taken.reg, 0}});
            taken.whenSet = false;
        }
        const int yes = inst.target, no = inst.otherwise;
        if (yes == next) {
            branchTo({taken.reg, !taken.whenSet}, no);
        } else if (no == next) {
            branchTo(taken, yes);
        } else {   // one of the two is taken: the second is no shadow of the first
            pad(std::max(now(), shadowEnd_ + 1));
            pad(ready_[taken.reg]);
            lastRead_[taken.reg] = now() + 1;
            cycles_.push_back(conditional(taken) + "\tB\t.S2\t" + label(yes));
            cycles_.push_back(conditional({taken.reg, !taken.whenSet}) + "\tB\t.S2\t" + label(no));
            pad(std::max(now() + kDelay, lastLanding() + 1));
            shadowEnd_ = -1;
        }
    }

    // ---- memory ----

    // The place that an instruction's address parts name, for an access of the given width; the registers read.
    std::string place(const IrInst& inst, int width, std::vector<int>& reads) {
        std::int64_t offset = inst.value;
        int index = inst.scale ? inst.args[1] : -1;
        if (index >= 0 && isSmall(index, -32768, 32767)) {
            offset += valueOf(index) * inst.scale;
            index = -1;
        }
        int base = -1;
        const IrInst* named = writtenBy(inst.args[0]);
        if (named && regOf(inst.args[0]) < 0 && index < 0 && (named->op == IrInst::Symbol || named->op == IrInst::AddrGlobal)) {
            const bool isGlobal = named->op == IrInst::AddrGlobal;
            constant(symbol(isGlobal ? "shm_globals" : named->name, (isGlobal ? 8 * named->value : named->value) + offset), kSpare);
            reads.push_back(kSpare);
            return "*" + nameOf(kSpare);
        }
        base = value(inst.args[0], kSpare);
        if (index >= 0) {
            const int by = value(index, kSpareIndex);
            if (inst.scale == width && offset == 0) {
                reads.push_back(base);
                reads.push_back(by);
                return "*+" + nameOf(base) + "[" + nameOf(by) + "]";
            }
            scaled(base, by, inst.scale, kSpare);
            base = kSpare;
        }
        reads.push_back(base);
        if (offset == 0) return "*" + nameOf(base);
        if (offset % width == 0 && offset / width >= -31 && offset / width <= 31)
            return std::string(offset < 0 ? "*-" : "*+") + nameOf(base) + "[" + decimal(offset < 0 ? -offset / width : offset / width) + "]";
        constant(offset, kSpareOffset);
        issue("ADD", "LS", nameOf(base) + ", " + nameOf(kSpareOffset) + ", " + nameOf(kSpare), {base, kSpareOffset}, {{kSpare, 0}});
        reads.back() = kSpare;
        return "*" + nameOf(kSpare);
    }

    // to = base + index * scale
    void scaled(int base, int index, int scale, int to) {
        const char* const name = scale == 1 ? "ADDAB" : scale == 4 ? "ADDAW" : "ADDAD";
        issue(name, "D", nameOf(base) + ", " + nameOf(index) + ", " + nameOf(to), {base, index}, {{to, 0}});
    }

    static int width(const IrInst& inst) { return isWide(inst.kind) ? 8 : inst.kind == IrI32 && inst.scale == 1 ? 1 : 4; }

    void load(const IrInst& inst) {
        const int to = target(inst.dst, kPairOne);
        std::vector<int> reads;
        const std::string from = place(inst, width(inst), reads);
        const int a = reads[0], b = reads.size() > 1 ? reads[1] : reads[0];
        if (isWide(inst.kind)) issue("LDDW", "", from + ", " + pairOf(to), {a, b}, {{to, kLoad}, {to + 1, kLoad}}, Memory);
        else issue(width(inst) == 1 ? "LDBU" : "LDW", "", from + ", " + nameOf(to), {a, b}, {{to, kLoad}}, Memory);
        keep(inst.dst, to);
    }

    void store(const IrInst& inst) {
        const int given = inst.args.back();
        const int from = value(given, kPairOne);
        std::vector<int> reads;
        const std::string to = place(inst, width(inst), reads);
        const int a = reads[0], b = reads.size() > 1 ? reads[1] : reads[0];
        if (isWide(inst.kind)) issue("STDW", "", pairOf(from) + ", " + to, {a, b, from, from + 1}, {}, Memory);
        else issue(width(inst) == 1 ? "STB" : "STW", "", nameOf(from) + ", " + to, {a, b, from}, {}, Memory);
    }

    void global(const IrInst& inst, bool isLoad) {
        constant(symbol("shm_globals", 8 * inst.value), kSpare);
        const std::string at = "*" + nameOf(kSpare);
        if (isLoad) {
            const int to = target(inst.dst, kPairOne);
            if (isWide(inst.kind)) issue("LDDW", "", at + ", " + pairOf(to), {kSpare}, {{to, kLoad}, {to + 1, kLoad}}, Memory);
            else issue("LDW", "", at + ", " + nameOf(to), {kSpare}, {{to, kLoad}}, Memory);
            keep(inst.dst, to);
        } else {
            const int from = value(inst.args[0], kPairOne);
            if (isWide(inst.kind)) issue("STDW", "", pairOf(from) + ", " + at, {kSpare, from, from + 1}, {}, Memory);
            else issue("STW", "", nameOf(from) + ", " + at, {kSpare, from}, {}, Memory);
        }
    }

    // ---- arithmetic ----

    // An int's sum, difference or product; where it is no int, to the block that has the runtime say so.
    void arithmetic(const IrInst& inst) {
        const int a = inst.args[0], b = inst.args[1];
        const int to = target(inst.dst, kSpareTwo);
        const std::string dst = nameOf(to);
        const bool traps = inst.target >= 0;
        if (inst.op == IrInst::Mul) {
            const int x = value(a, kSpare), y = value(b, kSpareOne);
            const std::string operands = nameOf(x) + ", " + nameOf(y) + ", ";
            if (!traps) {
                issue("MPY32", "M", operands + dst, {x, y}, {{to, 3}});
            } else {   // the whole product: an int where the upper half is the lower one's sign
                issue("MPY32", "M", operands + pairOf(kPairOne), {x, y}, {{kPairOne, 3}, {kPairOne + 1, 3}});
                issue("SHR", "S", nameOf(kPairOne) + ", 31, " + nameOf(kSpare), {kPairOne}, {{kSpare, 0}});
                trap(kSpare, kPairOne + 1, inst.target);
                move(to, kPairOne);
            }
            keep(inst.dst, to);
            return;
        }
        const bool adds = inst.op == IrInst::Add;
        if (!traps && isSmall(b, -16, 15) && (adds || valueOf(b) != -16)) {
            const int x = value(a, kSpare);
            issue("ADD", "LS", decimal(adds ? valueOf(b) : -valueOf(b)) + ", " + nameOf(x) + ", " + dst, {x}, {{to, 0}});
        } else if (!traps && adds && isSmall(a, -16, 15)) {
            const int y = value(b, kSpare);
            issue("ADD", "LS", decimal(valueOf(a)) + ", " + nameOf(y) + ", " + dst, {y}, {{to, 0}});
        } else {
            const int x = value(a, kSpare), y = value(b, kSpareOne);
            const std::string operands = nameOf(x) + ", " + nameOf(y) + ", ";
            if (traps) issue(adds ? "SADD" : "SSUB", "L", operands + nameOf(kSpareOffset), {x, y}, {{kSpareOffset, 0}});
            issue(adds ? "ADD" : "SUB", "LS", operands + dst, {x, y}, {{to, 0}});
            if (traps) trap(kSpareOffset, to, inst.target);   // the sum that stops at an int's ends is another
        }
        keep(inst.dst, to);
    }

    // To the block unless the two registers are equal.
    void trap(int one, int other, int block) {
        const int flag = condition();
        issue("CMPEQ", "L", nameOf(one) + ", " + nameOf(other) + ", " + nameOf(flag), {one, other}, {{flag, 0}});
        leave({flag, false}, label(block), true, block, false);
    }

    void bits(const IrInst& inst, const char* name) {
        const int x = value(inst.args[0], kSpare), y = value(inst.args[1], kSpareOne);
        const int to = target(inst.dst, kSpareTwo);
        issue(name, "LS", nameOf(x) + ", " + nameOf(y) + ", " + nameOf(to), {x, y}, {{to, 0}});
        keep(inst.dst, to);
    }

    // A count's sum: the lower halves, the upper halves, and what the lower ones carry - which is there
    // where their sum is below either of them. The result's own lower half holds the carry for a moment.
    void addCounts(const IrInst& inst) {
        const int x = value(inst.args[0], kPairOne), y = value(inst.args[1], kPairTwo);
        const int to = target(inst.dst, kPairOne);
        const std::string low = nameOf(kSpare), high = nameOf(to + 1);
        issue("ADD", "LS", nameOf(x) + ", " + nameOf(y) + ", " + low, {x, y}, {{kSpare, 0}});
        issue("ADD", "LS", nameOf(x + 1) + ", " + nameOf(y + 1) + ", " + high, {x + 1, y + 1}, {{to + 1, 0}});
        issue("CMPLTU", "L", low + ", " + nameOf(y) + ", " + nameOf(to), {kSpare, y}, {{to, 0}});
        issue("ADD", "LS", high + ", " + nameOf(to) + ", " + high, {to + 1, to}, {{to + 1, 0}});
        move(to, kSpare);
        keep(inst.dst, to);
    }

    void real(const IrInst& inst, const char* name, const char* units, int delay, int held) {
        const int x = value(inst.args[0], kPairOne), y = value(inst.args[1], kPairTwo);
        const int to = target(inst.dst, kPairOne);
        issue(name, units, pairOf(x) + ", " + pairOf(y) + ", " + pairOf(to), {x, x + 1, y, y + 1}, {{to, delay}, {to + 1, delay}}, Early, held);
        keep(inst.dst, to);
    }

    // TI's library divides: two arguments, of which the second goes to side B.
    void divide(const IrInst& inst, const char* name) {
        const IrKind kind = kindOf(inst.args[0]);
        std::vector<Move> moves;
        for (int i = 0; i < 2; ++i)
            if (regOf(inst.args[i]) >= 0) both(moves, kArgs[i], regOf(inst.args[i]), kind);
        shuffle(moves);
        for (int i = 0; i < 2; ++i)
            if (regOf(inst.args[i]) < 0) value(inst.args[i], kArgs[i]);
        callTo(name);
        answer(inst);
    }

    void instruction(const IrInst& inst, int next) {
        const bool isMade = inst.dst >= 0 && written_[inst.dst] == &inst;
        if (inst.dst >= 0 && !isCall(inst) && inst.target < 0 && (isMade ? regOf(inst.dst) < 0 : !isWanted(inst.dst))) return;
        const IrKind kind = inst.kind;
        switch (inst.op) {
        case IrInst::Const: case IrInst::FConst: case IrInst::Bytes: case IrInst::Symbol: case IrInst::AddrLocal:
        case IrInst::AddrGlobal: case IrInst::StackPtr: {
            const int to = target(inst.dst, kPairOne);
            write(to, inst);
            keep(inst.dst, to);
            break;
        }
        case IrInst::Copy: case IrInst::Trunc: {   // of a pair, the lower half is the int
            const int from = inst.args[0], to = regOf(inst.dst);
            if (to < 0) frameStore(kind, homeOf(inst.dst), value(from, kPairOne));
            else if (regOf(from) >= 0) isWide(kind) ? movePair(to, regOf(from)) : move(to, regOf(from));
            else if (!writtenBy(from)) frameLoad(kind, homeOf(from), to);
            else if (inst.op == IrInst::Trunc) constant(static_cast<std::int64_t>(static_cast<std::int32_t>(valueOf(from))), to);
            else write(to, *writtenBy(from));
            break;
        }
        case IrInst::LoadLocal: {
            const int to = target(inst.dst, kPairOne);
            frameLoad(kind, slotAt_[inst.value], to);
            keep(inst.dst, to);
            break;
        }
        case IrInst::StoreLocal: frameStore(kind, slotAt_[inst.value], value(inst.args[0], kPairOne)); break;
        case IrInst::LoadGlobal: global(inst, true); break;
        case IrInst::StoreGlobal: global(inst, false); break;
        case IrInst::LoadMem: load(inst); break;
        case IrInst::StoreMem: store(inst); break;
        case IrInst::Address: {
            const int to = target(inst.dst, kSpareTwo);
            int base = value(inst.args[0], kSpare);
            std::int64_t offset = inst.value;
            if (inst.scale && isSmall(inst.args[1], -32768, 32767)) {
                offset += valueOf(inst.args[1]) * inst.scale;
            } else if (inst.scale) {
                scaled(base, value(inst.args[1], kSpareIndex), inst.scale, to);
                base = to;
            }
            if (offset != 0) {
                constant(offset, kSpareOffset);
                issue("ADD", "LS", nameOf(base) + ", " + nameOf(kSpareOffset) + ", " + nameOf(to), {base, kSpareOffset}, {{to, 0}});
            } else {
                move(to, base);
            }
            keep(inst.dst, to);
            break;
        }
        case IrInst::Sext: {
            const int to = target(inst.dst, kPairOne);
            const int from = value(inst.args[0], kSpare);
            issue("SHR", "S", nameOf(from) + ", 31, " + nameOf(to + 1), {from}, {{to + 1, 0}});
            move(to, from);
            keep(inst.dst, to);
            break;
        }
        case IrInst::Add: case IrInst::Sub: case IrInst::Mul:
            if (isWide(kind)) addCounts(inst);
            else arithmetic(inst);
            break;
        case IrInst::And: bits(inst, "AND"); break;
        case IrInst::Or:  bits(inst, "OR"); break;
        case IrInst::Div: divide(inst, "__c6xabi_divi"); break;
        case IrInst::Rem: divide(inst, "__c6xabi_remi"); break;
        case IrInst::Eq: case IrInst::Ne: case IrInst::Lt: case IrInst::Gt: case IrInst::Le: case IrInst::Ge: case IrInst::Below:
            truth(inst);
            break;
        case IrInst::FAdd: real(inst, "ADDDP", "LS", 6, 1); break;
        case IrInst::FSub: real(inst, "SUBDP", "LS", 6, 1); break;
        case IrInst::FMul: real(inst, "MPYDP", "M", 9, 3); break;
        case IrInst::FDiv: divide(inst, "__c6xabi_divd"); break;
        case IrInst::ToReal: {
            const int to = target(inst.dst, kPairOne);
            const int from = value(inst.args[0], kSpare);
            issue("INTDP", "L", nameOf(from) + ", " + pairOf(to), {from}, {{to, 4}, {to + 1, 4}}, Early);
            keep(inst.dst, to);
            break;
        }
        case IrInst::Line:
            constant(symbol("shm_at"), kSpare);
            constant(inst.value >> 32, kSpareOne);
            issue("STW", "", nameOf(kSpareOne) + ", *" + nameOf(kSpare), {kSpare, kSpareOne}, {}, Memory);
            constant(inst.value & 0xffffffff, kSpareOne);
            issue("STW", "", nameOf(kSpareOne) + ", *+" + nameOf(kSpare) + "[1]", {kSpare, kSpareOne}, {}, Memory);
            break;
        case IrInst::Call: call(inst, inst.name); break;
        case IrInst::Br: jump(inst.target, next); break;
        case IrInst::CondBr: {
            const IrInst* before = &inst - 1;
            branch(inst, joined_.count(before) ? before : nullptr, next);
            break;
        }
        case IrInst::Ret:
            if (kind != IrNone && regOf(inst.args[0]) >= 0) isWide(kind) ? movePair(A4, regOf(inst.args[0])) : move(A4, regOf(inst.args[0]));
            else if (kind != IrNone) value(inst.args[0], A4);
            epilogue();
            break;
        default:   // stop: the runtime does not come back
            break;
        }
    }
};

}

std::string emitTms6747Fast(const IrModule& module) {
    return C6xEmitter(module).run();
}

}
