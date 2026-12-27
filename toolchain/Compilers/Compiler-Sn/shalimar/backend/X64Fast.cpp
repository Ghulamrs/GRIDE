// X64Fast.cpp - 2026-12-27 - G. R. Akhtar
// x86-64 assembly for an optimized module, for Windows in MASM's syntax and for Linux in the GNU assembler's
// Intel syntax: one emitter, which differs for the two in the calling convention and in the lines that are
// not instructions. Temporaries are in registers; the frame is reached from the stack pointer.
// ISO C++14.
#include "BackEnd.h"
#include "Registers.h"
#include "Flow.h"
#include "Text.h"

#include <algorithm>
#include <set>

namespace shalimar {

namespace {

enum { RAX, RCX, RDX, RBX, RSP, RBP, RSI, RDI, R8, R9, R10, R11, R12, R13, R14, R15, XMM = 16 };

const char* const k64[] = {"rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"};
const char* const k32[] = {"eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi", "r8d", "r9d", "r10d", "r11d", "r12d", "r13d", "r14d", "r15d"};
const char* const k8[] = {"al", "cl", "dl", "bl", "spl", "bpl", "sil", "dil", "r8b", "r9b", "r10b", "r11b", "r12b", "r13b", "r14b", "r15b"};
const int kPage = 4096;

bool isReal(int reg) { return reg >= XMM; }

std::string nameOf(int reg, IrKind kind) {
    if (isReal(reg)) return "xmm" + decimal(reg - XMM);
    return kind == IrI32 ? k32[reg] : k64[reg];
}

// A compare, and whether it is one of reals where neither is less nor equal: 1 for equal, 2 for not equal.
struct Tested {
    std::string code;
    int         unordered;
};

std::string opposite(const std::string& code) {
    static const char* const pairs[][2] = {{"e", "ne"}, {"l", "ge"}, {"g", "le"}, {"b", "ae"}, {"a", "be"}};
    for (const auto& pair : pairs) {
        if (code == pair[0]) return pair[1];
        if (code == pair[1]) return pair[0];
    }
    return code;
}

class X64Machine : public Machine {
public:
    X64Machine(bool isWindows, const std::set<const IrInst*>& joined) : joined_(joined) {
        if (isWindows) {
            changed[0] = {RCX, R8, R9, R10};
            kept[0] = {RBX, RSI, RDI, RBP, R12, R13, R14, R15};
            for (int i = 0; i < 4; ++i) changed[1].push_back(XMM + i);
            for (int i = 6; i < 16; ++i) kept[1].push_back(XMM + i);
        } else {
            changed[0] = {RCX, RSI, RDI, R8, R9, R10};
            kept[0] = {RBX, RBP, R12, R13, R14, R15};
            for (int i = 0; i < 14; ++i) changed[1].push_back(XMM + i);
        }
    }

    int classOf(IrKind kind) const override { return kind == IrF64 ? 1 : 0; }

    bool needsNone(const IrFunction&, const IrInst& inst) const override {
        switch (inst.op) {
        case IrInst::Const: case IrInst::FConst: case IrInst::Bytes: case IrInst::Symbol: case IrInst::AddrLocal:
        case IrInst::AddrGlobal: case IrInst::StackPtr:
            return true;
        default:
            return joined_.count(&inst) > 0;
        }
    }

    bool keepsApart(const IrInst& inst, int argument) const override {
        switch (inst.op) {
        case IrInst::Sub: case IrInst::FSub: case IrInst::FDiv: case IrInst::FMax: case IrInst::FMin:
            return argument == 1;
        default:
            return false;
        }
    }

private:
    const std::set<const IrInst*>& joined_;
};

class FastEmitter {
public:
    FastEmitter(const IrModule& module, bool isWindows) : module_(module), isWindows_(isWindows) {
        if (isWindows) {
            intArgs_ = {RCX, RDX, R8, R9};
            for (int i = 0; i < 4; ++i) realArgs_.push_back(XMM + i);
            spare_[0] = XMM + 4, spare_[1] = XMM + 5;
        } else {
            intArgs_ = {RDI, RSI, RDX, RCX, R8, R9};
            for (int i = 0; i < 8; ++i) realArgs_.push_back(XMM + i);
            spare_[0] = XMM + 14, spare_[1] = XMM + 15;
        }
    }

    std::string run() {
        for (std::vector<IrFunction>::size_type i = 0; i < module_.functions.size(); ++i) {
            index_ = static_cast<int>(i);
            function(module_.functions[i]);
        }
        return isWindows_ ? windows() : linux();
    }

private:
    struct Move {
        int    to, from;
        IrKind kind;
    };

    const IrModule&            module_;
    const bool                 isWindows_;
    std::vector<int>           intArgs_, realArgs_;
    int                        spare_[2];
    const IrFunction*          fn_ = nullptr;
    const Placing*             placing_ = nullptr;
    std::vector<const IrInst*> written_;   // for a temporary that needs no register, the instruction that makes it
    std::set<const IrInst*>    joined_;    // the compares that their branches write
    std::vector<int>           slotAt_;    // the frame's bytes: where each slot is that stayed in it
    int                        homesAt_ = 0, size_ = 0, pushed_ = 0;
    std::vector<int>           saved_;
    int                        index_ = 0;
    std::vector<double>        reals_;
    std::vector<std::string>   called_, read_;
    std::set<std::string>      seen_;
    std::string                out_;

    // ---- the text ----

    void line(const std::string& text) { out_ += "\t" + text + "\n"; }
    void two(const std::string& op, const std::string& a, const std::string& b) { line(op + "\t" + a + ", " + b); }
    std::string local(const std::string& name) const { return (isWindows_ ? "L" : ".L") + name; }
    std::string label(int block) const { return local("shm" + decimal(index_) + "_" + decimal(block)); }

    static std::string sized(int bytes, const std::string& address) {
        return std::string(bytes == 1 ? "BYTE" : bytes == 4 ? "DWORD" : bytes == 16 ? "XMMWORD" : "QWORD") + " PTR " + address;
    }
    static int bytesOf(IrKind kind) { return kind == IrI32 ? 4 : 8; }

    // A symbol's place: MASM reaches it from the instruction by itself, the GNU assembler when told.
    std::string symbol(const std::string& name, std::int64_t offset = 0) const {
        const std::string plus = offset ? "+" + decimal(offset) : "";
        return isWindows_ ? name + plus : "[rip+" + name + plus + "]";
    }
    std::string data(const std::string& name, std::int64_t offset = 0) {
        if (seen_.insert("data " + name).second) read_.push_back(name);
        return symbol(name, offset);
    }
    static std::string frame(int offset) { return "[rsp+" + decimal(offset) + "]"; }

    std::string realAt(double value) {
        reals_.push_back(value);
        return sized(8, symbol(local("shmr" + decimal(static_cast<std::int64_t>(reals_.size()) - 1))));
    }

    // ---- where a temporary is ----

    IrKind kindOf(int temp) const { return fn_->temps[temp]; }
    int regOf(int temp) const { return placing_->reg[temp]; }
    std::string home(int temp) const { return sized(bytesOf(kindOf(temp)), frame(homesAt_ + 8 * placing_->home[temp])); }
    const IrInst* writtenBy(int temp) const { return written_[temp]; }

    bool isSmall(int temp) const {
        const IrInst* inst = writtenBy(temp);
        return inst && inst->op == IrInst::Const && inst->value >= -2147483647 - 1 && inst->value <= 2147483647;
    }

    // The value of a temporary into a register of the emitter's choosing.
    void take(int reg, int temp) {
        const IrKind kind = kindOf(temp);
        const std::string to = nameOf(reg, kind);
        if (regOf(temp) >= 0) {
            if (regOf(temp) != reg) two(isReal(reg) ? "movapd" : "mov", to, nameOf(regOf(temp), kind));
        } else if (const IrInst* inst = writtenBy(temp)) {
            write(reg, *inst);
        } else {
            two(isReal(reg) ? "movsd" : "mov", to, home(temp));
        }
    }

    // What needs no register of its own, into one.
    void write(int reg, const IrInst& inst) {
        const std::string to = nameOf(reg, inst.kind);
        switch (inst.op) {
        case IrInst::Const:
            if (inst.value == 0) two("xor", k32[reg], k32[reg]);
            else if (inst.kind != IrI32 && inst.value >= 0 && inst.value <= 0xffffffffLL) two("mov", k32[reg], decimal(inst.value));
            else two("mov", to, decimal(inst.value));
            break;
        case IrInst::FConst:   two("movsd", to, realAt(inst.real)); break;
        case IrInst::Bytes:    two("lea", to, symbol(local("shmb" + decimal(inst.value)))); break;
        case IrInst::Symbol:   two("lea", to, data(inst.name, inst.value)); break;
        case IrInst::AddrLocal: two("lea", to, frame(slotAt_[inst.value])); break;
        case IrInst::AddrGlobal: two("lea", to, symbol("shm_globals", 8 * inst.value)); break;
        case IrInst::StackPtr: two("mov", to, "rsp"); break;
        default: break;
        }
    }

    // A register that holds the temporary: its own, or the spare one, filled.
    int value(int temp, int spare) {
        if (regOf(temp) >= 0) return regOf(temp);
        const IrInst* inst = writtenBy(temp);
        if (inst && inst->op == IrInst::StackPtr) return RSP;
        take(spare, temp);
        return spare;
    }
    std::string valueName(int temp, int spare) { return nameOf(value(temp, spare), kindOf(temp)); }

    // The temporary as an instruction's second operand: a register, a place in memory or a number.
    std::string operand(int temp, int spare) {
        if (regOf(temp) >= 0) return nameOf(regOf(temp), kindOf(temp));
        const IrInst* inst = writtenBy(temp);
        if (!inst) return home(temp);
        if (isSmall(temp)) return decimal(inst->value);
        if (inst->op == IrInst::FConst) return realAt(inst->real);
        return valueName(temp, spare);
    }

    // The register an instruction's result is made in, and the result put where it belongs.
    int target(int temp, int spare) const { return regOf(temp) >= 0 ? regOf(temp) : spare; }
    void keep(int temp, int reg) {
        if (regOf(temp) < 0 && placing_->home[temp] >= 0) two(isReal(reg) ? "movsd" : "mov", home(temp), nameOf(reg, kindOf(temp)));
    }
    bool isWanted(int temp) const { return regOf(temp) >= 0 || placing_->home[temp] >= 0; }

    // ---- a function ----

    void function(const IrFunction& given) {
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
        const X64Machine machine(isWindows_, joined_);
        const Placing placing(function, machine);
        placing_ = &placing;
        written_.assign(function.temps.size(), nullptr);
        for (const IrBlock& block : function.blocks)
            for (const IrInst& inst : block)
                if (inst.dst >= 0 && counts.assigned[inst.dst] == 1 && machine.needsNone(function, inst)) written_[inst.dst] = &inst;

        layOut(machine);
        prologue();
        arrive();
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            out_ += label(static_cast<int>(b)) + ":\n";
            for (const IrInst& inst : function.blocks[b]) instruction(inst, static_cast<int>(b) + 1);
        }
        out_ += isWindows_ ? function.name + "\tENDP\n" : "\t.cfi_endproc\n";
    }

    // The frame, from the stack pointer up: the arguments of calls, the slots that stayed, the temporaries
    // without a register, and on Windows the real registers a caller expects to find as they were.
    void layOut(const X64Machine& machine) {
        std::vector<int>::size_type most = 0;
        bool calls = false;
        for (const IrBlock& block : fn_->blocks) {
            for (const IrInst& inst : block) {
                if (inst.op != IrInst::Call) continue;
                calls = true;
                most = std::max(most, isWindows_ ? inst.args.size() : static_cast<std::vector<int>::size_type>(onStack(inst)));
            }
        }
        int at = isWindows_ ? (calls ? 8 * static_cast<int>(std::max<std::vector<int>::size_type>(most, 4)) : 0) : 8 * static_cast<int>(most);
        slotAt_.assign(fn_->slots.size(), -1);
        for (std::vector<IrKind>::size_type slot = 0; slot < fn_->slots.size(); ++slot) {
            if (!fn_->holders.empty() && fn_->holders[slot] >= 0) continue;
            slotAt_[slot] = at;
            at += 8;
        }
        homesAt_ = at;
        at += 8 * placing_->homes;

        saved_.clear();
        pushed_ = 0;
        int reals = 0;
        for (int kind = 0; kind < 2; ++kind) {
            for (int reg : machine.kept[kind]) {
                if (!placing_->isUsed[reg]) continue;
                saved_.push_back(reg);
                if (isReal(reg)) ++reals; else ++pushed_;
            }
        }
        at = (at + 15) / 16 * 16 + 16 * reals;
        size_ = at;
        if ((8 + 8 * pushed_ + size_) % 16 != 0) size_ += 8;
        if (!calls && size_ == 8 && pushed_ % 2 == 0 && at == 0) size_ = 0;   // nothing to keep the stack even for
    }

    int realSave(int ordinal) const { return (homesAt_ + 8 * placing_->homes + 15) / 16 * 16 + 16 * ordinal; }

    void prologue() {
        const std::string& name = fn_->name;
        const bool framed = size_ > 0 || pushed_ > 0;
        if (isWindows_) out_ += "\nPUBLIC\t" + name + "\n" + name + (framed ? "\tPROC FRAME\n" : "\tPROC\n");
        else out_ += "\n\t.globl\t" + name + "\n\t.type\t" + name + ", @function\n" + name + ":\n\t.cfi_startproc\n";

        int depth = 8;
        for (int reg : saved_) {
            if (isReal(reg)) continue;
            line(std::string("push\t") + k64[reg]);
            depth += 8;
            if (isWindows_) line(std::string(".PUSHREG\t") + k64[reg]);
            else out_ += "\t.cfi_def_cfa_offset\t" + decimal(depth) + "\n\t.cfi_offset\t" + decimal(dwarf(reg)) + ", -" + decimal(depth) + "\n";
        }
        if (size_ > 0) {
            if (isWindows_ && size_ >= kPage) {   // Windows adds to the stack only the page below the last one touched
                const std::string probe = "Lshmp" + decimal(index_);
                two("mov", "eax", decimal(size_ / kPage));
                out_ += probe + ":\n";
                two("sub", "rsp", decimal(kPage));
                two("mov", "QWORD PTR [rsp]", "0");
                two("sub", "eax", "1");
                line("jne\t" + probe);
                if (size_ % kPage) two("sub", "rsp", decimal(size_ % kPage));
            } else {
                two("sub", "rsp", decimal(size_));
            }
            if (isWindows_) line(".ALLOCSTACK\t" + decimal(size_));
            else out_ += "\t.cfi_def_cfa_offset\t" + decimal(depth + size_) + "\n";
        }
        int ordinal = 0;
        for (int reg : saved_) {
            if (!isReal(reg)) continue;
            two("movaps", sized(16, frame(realSave(ordinal))), nameOf(reg, IrF64));
            line(".SAVEXMM128\t" + nameOf(reg, IrF64) + ", " + decimal(realSave(ordinal++)));
        }
        if (isWindows_ && framed) line(".ENDPROLOG");
    }

    static int dwarf(int reg) {
        static const int numbers[] = {0, 2, 1, 3, 7, 6, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15};
        return numbers[reg];
    }

    void epilogue() {
        if (!isWindows_) out_ += "\t.cfi_remember_state\n";
        int ordinal = 0;
        for (int reg : saved_)
            if (isReal(reg)) two("movaps", nameOf(reg, IrF64), sized(16, frame(realSave(ordinal++))));
        int depth = 8 + 8 * pushed_;
        if (size_ > 0) {
            two("add", "rsp", decimal(size_));
            if (!isWindows_) out_ += "\t.cfi_def_cfa_offset\t" + decimal(depth) + "\n";
        }
        for (std::vector<int>::size_type i = saved_.size(); i-- > 0;) {
            if (isReal(saved_[i])) continue;
            line(std::string("pop\t") + k64[saved_[i]]);
            depth -= 8;
            if (!isWindows_) out_ += "\t.cfi_def_cfa_offset\t" + decimal(depth) + "\n";
        }
        line("ret");
        if (!isWindows_) out_ += "\t.cfi_restore_state\n";
    }

    // ---- arguments ----

    // For each of a list of values, the register the convention gives it, or -1 - n for the nth place on the stack.
    std::vector<int> convention(const std::vector<IrKind>& kinds) const {
        std::vector<int> places;
        int ints = 0, reals = 0, stacked = 0;
        for (std::vector<IrKind>::size_type i = 0; i < kinds.size(); ++i) {
            const bool real = kinds[i] == IrF64;
            const std::vector<int>& registers = real ? realArgs_ : intArgs_;
            int& used = isWindows_ ? ints : real ? reals : ints;
            if (isWindows_) used = static_cast<int>(i);
            if (used < static_cast<int>(registers.size())) places.push_back(registers[used++]);
            else places.push_back(-1 - (isWindows_ ? static_cast<int>(i) : stacked++));
        }
        return places;
    }

    int onStack(const IrInst& call) const {
        int count = 0;
        for (int place : convention(kindsOf(call.args)))
            if (place < 0) ++count;
        return count;
    }

    std::vector<IrKind> kindsOf(const std::vector<int>& temps) const {
        std::vector<IrKind> kinds;
        for (int temp : temps) kinds.push_back(kindOf(temp));
        return kinds;
    }

    void copy(int to, int from, IrKind kind) {
        if (to != from) two(isReal(to) ? "movapd" : "mov", nameOf(to, kind), nameOf(from, kind));
    }

    // Moves between registers that happen as if at once: one whose target another still reads waits, and a
    // ring of them goes round through a spare register.
    void shuffle(std::vector<Move> moves) {
        moves.erase(std::remove_if(moves.begin(), moves.end(), [](const Move& move) { return move.to == move.from; }), moves.end());
        while (!moves.empty()) {
            std::vector<Move>::size_type ready = moves.size();
            for (std::vector<Move>::size_type i = 0; i < moves.size() && ready == moves.size(); ++i) {
                bool isRead = false;
                for (const Move& other : moves)
                    if (&other != &moves[i] && other.from == moves[i].to) isRead = true;
                if (!isRead) ready = i;
            }
            if (ready < moves.size()) {
                copy(moves[ready].to, moves[ready].from, moves[ready].kind);
                moves.erase(moves.begin() + ready);
                continue;
            }
            const int from = moves[0].from;
            const int spare = isReal(from) ? spare_[0] : RAX;
            copy(spare, from, isReal(from) ? IrF64 : IrI64);
            for (Move& move : moves)
                if (move.from == from) move.from = spare;
        }
    }

    // The parameters, from where the caller put them to where the function keeps them.
    void arrive() {
        const std::vector<IrKind> kinds(fn_->slots.begin(), fn_->slots.begin() + fn_->paramCount);
        const std::vector<int> places = convention(kinds);
        const int above = size_ + 8 * pushed_ + 8;
        std::vector<Move> moves;
        for (int i = 0; i < fn_->paramCount; ++i) {
            const int holder = fn_->holders.empty() ? -1 : fn_->holders[i];
            if (places[i] < 0 || (holder >= 0 && !isWanted(holder))) continue;
            if (holder >= 0 && regOf(holder) >= 0) moves.push_back({regOf(holder), places[i], kinds[i]});
            else two(isReal(places[i]) ? "movsd" : "mov", holder >= 0 ? home(holder) : sized(bytesOf(kinds[i]), frame(slotAt_[i])), nameOf(places[i], kinds[i]));
        }
        shuffle(moves);
        for (int i = 0; i < fn_->paramCount; ++i) {
            const int holder = fn_->holders.empty() ? -1 : fn_->holders[i];
            if (places[i] >= 0 || (holder >= 0 && !isWanted(holder))) continue;
            const std::string from = sized(bytesOf(kinds[i]), frame(above + 8 * (-1 - places[i])));
            const bool real = kinds[i] == IrF64;
            const int reg = holder >= 0 && regOf(holder) >= 0 ? regOf(holder) : real ? spare_[0] : RAX;
            two(real ? "movsd" : "mov", nameOf(reg, kinds[i]), from);
            if (holder < 0) two(real ? "movsd" : "mov", sized(bytesOf(kinds[i]), frame(slotAt_[i])), nameOf(reg, kinds[i]));
            else keep(holder, reg);
        }
    }

    void call(const IrInst& inst) {
        if (seen_.insert(inst.name).second) called_.push_back(inst.name);
        const std::vector<IrKind> kinds = kindsOf(inst.args);
        const std::vector<int> places = convention(kinds);
        std::vector<Move> moves;
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            const int arg = inst.args[i];
            if (places[i] >= 0) {
                if (regOf(arg) >= 0) moves.push_back({places[i], regOf(arg), kinds[i]});
                continue;
            }
            const std::string to = sized(bytesOf(kinds[i]), frame(8 * (-1 - places[i])));
            if (kinds[i] == IrF64) two("movsd", to, valueName(arg, spare_[0]));
            else if (isSmall(arg)) two("mov", to, decimal(writtenBy(arg)->value));
            else two("mov", to, valueName(arg, RAX));
        }
        shuffle(moves);
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i)
            if (places[i] >= 0 && regOf(inst.args[i]) < 0) take(places[i], inst.args[i]);
        line("call\t" + inst.name);
        if (inst.dst < 0 || !isWanted(inst.dst)) return;
        const int answer = inst.kind == IrF64 ? XMM : RAX;
        if (regOf(inst.dst) >= 0) copy(regOf(inst.dst), answer, inst.kind);
        else keep(inst.dst, answer);
    }

    // ---- instructions ----

    // The place in memory that an instruction's address parts name; the spare registers r11 and rdx may hold them.
    std::string address(const IrInst& inst) {
        const int base = inst.args[0];
        std::int64_t offset = inst.value;
        int index = inst.scale ? inst.args[1] : -1;
        if (index >= 0 && isSmall(index)) {
            const std::int64_t whole = offset + writtenBy(index)->value * inst.scale;
            if (whole >= -0x7fffffffLL && whole <= 0x7fffffffLL) {   // what an instruction can hold
                offset = whole;
                index = -1;
            }
        }
        const IrInst* named = writtenBy(base);
        if (named && named->op == IrInst::Symbol && index < 0) return data(named->name, named->value + offset);
        std::string text = std::string("[") + k64[value(base, R11)];
        if (index >= 0) text += std::string("+") + k64[value(index, RDX)] + "*" + decimal(inst.scale);
        if (offset) text += (offset < 0 ? "-" : "+") + decimal(offset < 0 ? -offset : offset);
        return text + "]";
    }
    static int width(const IrInst& inst) { return inst.kind == IrI32 ? (inst.scale == 1 ? 1 : 4) : 8; }

    // result = a op b, for an instruction that works on its first operand in place.
    void inPlace(const IrInst& inst, const char* op, bool commutes) {
        const bool real = inst.kind == IrF64;
        int a = inst.args[0], b = inst.args[1];
        const int kept = target(inst.dst, real ? spare_[0] : RAX);
        if (commutes && regOf(b) == kept && regOf(a) != kept) std::swap(a, b);
        // x : y - x, which is not x - y: worked out beside x and then moved to it.
        const int to = regOf(b) == kept && regOf(a) != kept ? (real ? spare_[0] : RAX) : kept;
        take(to, a);
        two(op, nameOf(to, inst.kind), operand(b, real ? spare_[1] : R11));
        if (inst.target >= 0) line("jo\t" + label(inst.target));
        copy(kept, to, inst.kind);
        keep(inst.dst, kept);
    }

    void multiply(const IrInst& inst) {
        int a = inst.args[0], b = inst.args[1];
        if (isSmall(a)) std::swap(a, b);
        if (!isSmall(b)) return inPlace(inst, "imul", true);
        const int to = target(inst.dst, RAX);
        const std::string from = isSmall(a) ? valueName(a, R11) : operand(a, R11);
        line("imul\t" + nameOf(to, inst.kind) + ", " + from + ", " + decimal(writtenBy(b)->value));
        if (inst.target >= 0) line("jo\t" + label(inst.target));
        keep(inst.dst, to);
    }

    void divide(const IrInst& inst) {
        take(RAX, inst.args[0]);
        const std::string by = isSmall(inst.args[1]) ? valueName(inst.args[1], R11) : operand(inst.args[1], R11);
        line("cdq");
        line("idiv\t" + by);
        const int answer = inst.op == IrInst::Div ? RAX : RDX;
        if (regOf(inst.dst) >= 0) copy(regOf(inst.dst), answer, IrI32);
        else keep(inst.dst, answer);
    }

    Tested compare(const IrInst& inst) {
        int a = inst.args[0], b = inst.args[1];
        IrInst::Op op = inst.op;
        const IrKind kind = kindOf(a);
        if (kind == IrF64) {
            if (op == IrInst::Lt || op == IrInst::Le) std::swap(a, b);
            const std::string left = valueName(a, spare_[0]);
            two("ucomisd", left, operand(b, spare_[1]));
            if (op == IrInst::Eq) return {"e", 1};
            if (op == IrInst::Ne) return {"ne", 2};
            return {op == IrInst::Lt || op == IrInst::Gt ? "a" : "ae", 0};
        }
        if (isSmall(a) && !isSmall(b)) {
            std::swap(a, b);
            op = op == IrInst::Lt ? IrInst::Gt : op == IrInst::Gt ? IrInst::Lt : op == IrInst::Le ? IrInst::Ge : op == IrInst::Ge ? IrInst::Le : op;
        }
        const bool flipped = op == IrInst::Below && a != inst.args[0];
        const std::string left = regOf(a) < 0 && !writtenBy(a) && (regOf(b) >= 0 || isSmall(b)) ? home(a) : valueName(a, RAX);
        two("cmp", left, operand(b, R11));
        switch (op) {
        case IrInst::Eq: return {"e", 0};
        case IrInst::Ne: return {"ne", 0};
        case IrInst::Lt: return {"l", 0};
        case IrInst::Gt: return {"g", 0};
        case IrInst::Le: return {"le", 0};
        case IrInst::Ge: return {"ge", 0};
        default:         return {flipped ? "a" : "b", 0};
        }
    }

    void truth(const IrInst& inst) {
        const Tested tested = compare(inst);
        line("set" + tested.code + "\tal");
        if (tested.unordered) {
            line(tested.unordered == 1 ? "setnp\tdl" : "setp\tdl");
            two(tested.unordered == 1 ? "and" : "or", "al", "dl");
        }
        const int to = target(inst.dst, RAX);
        two("movzx", k32[to], "al");
        keep(inst.dst, to);
    }

    void jump(const std::string& code, int block) { line("j" + code + "\t" + label(block)); }

    void branch(const IrInst& inst, const IrInst* compared, int next) {
        Tested tested = {"ne", 0};
        if (compared) {
            tested = compare(*compared);
        } else {
            const int condition = inst.args[0];
            if (regOf(condition) < 0 && !writtenBy(condition)) two("cmp", home(condition), "0");
            else two("test", k32[value(condition, RAX)], k32[value(condition, RAX)]);
        }
        const int yes = inst.target, no = inst.otherwise;
        if (tested.unordered == 1) {
            jump("p", no);
            if (yes == next) jump("ne", no);
            else jump("e", yes);
            if (yes != next && no != next) line("jmp\t" + label(no));
        } else if (tested.unordered == 2) {
            jump("p", yes);
            if (yes == next) jump("e", no);
            else jump("ne", yes);
            if (yes != next && no != next) line("jmp\t" + label(no));
        } else if (yes == next) {
            jump(opposite(tested.code), no);
        } else {
            jump(tested.code, yes);
            if (no != next) line("jmp\t" + label(no));
        }
    }

    void instruction(const IrInst& inst, int next) {
        if (inst.dst >= 0 && (written_[inst.dst] == &inst || !isWanted(inst.dst)) && inst.op != IrInst::Call &&
            !(inst.target >= 0 && inst.op != IrInst::Call)) return;
        const IrKind kind = inst.kind;
        const bool real = kind == IrF64;
        switch (inst.op) {
        case IrInst::Const: case IrInst::FConst: case IrInst::Bytes: case IrInst::Symbol: case IrInst::AddrLocal:
        case IrInst::AddrGlobal: case IrInst::StackPtr: {
            const int to = target(inst.dst, real ? spare_[0] : RAX);
            write(to, inst);
            keep(inst.dst, to);
            break;
        }
        case IrInst::Copy: case IrInst::Trunc: {
            const int from = inst.args[0];
            if (regOf(inst.dst) >= 0) {
                if (inst.op == IrInst::Trunc && regOf(from) >= 0) two("mov", k32[regOf(inst.dst)], k32[regOf(from)]);
                else if (inst.op == IrInst::Trunc && !writtenBy(from)) two("mov", k32[regOf(inst.dst)], sized(4, frame(homesAt_ + 8 * placing_->home[from])));
                else take(regOf(inst.dst), from);
            } else if (isSmall(from) && !real) {
                two("mov", home(inst.dst), decimal(writtenBy(from)->value));
            } else {
                const int reg = value(from, real ? spare_[0] : RAX);
                two(real ? "movsd" : "mov", home(inst.dst), nameOf(reg, kind));
            }
            break;
        }
        case IrInst::LoadLocal: {
            const int to = target(inst.dst, real ? spare_[0] : RAX);
            two(real ? "movsd" : "mov", nameOf(to, kind), sized(bytesOf(kind), frame(slotAt_[inst.value])));
            keep(inst.dst, to);
            break;
        }
        case IrInst::StoreLocal:
            store(sized(bytesOf(kind), frame(slotAt_[inst.value])), inst.args[0]);
            break;
        case IrInst::LoadGlobal: {
            const int to = target(inst.dst, real ? spare_[0] : RAX);
            two(real ? "movsd" : "mov", nameOf(to, kind), sized(bytesOf(kind), symbol("shm_globals", 8 * inst.value)));
            keep(inst.dst, to);
            break;
        }
        case IrInst::StoreGlobal:
            store(sized(bytesOf(kind), symbol("shm_globals", 8 * inst.value)), inst.args[0]);
            break;
        case IrInst::LoadMem: {
            const int to = target(inst.dst, real ? spare_[0] : RAX);
            const std::string from = sized(width(inst), address(inst));
            two(real ? "movsd" : width(inst) == 1 ? "movzx" : "mov", nameOf(to, kind), from);
            keep(inst.dst, to);
            break;
        }
        case IrInst::StoreMem: {
            const std::string to = sized(width(inst), address(inst));
            const int given = inst.args.back();
            if (width(inst) != 1) store(to, given);
            else if (isSmall(given)) two("mov", to, decimal(writtenBy(given)->value & 255));
            else two("mov", to, k8[value(given, RAX)]);
            break;
        }
        case IrInst::Address: {
            const int to = target(inst.dst, RAX);
            two("lea", k64[to], address(inst));
            keep(inst.dst, to);
            break;
        }
        case IrInst::Sext: {
            const int to = target(inst.dst, RAX);
            two("movsxd", k64[to], operandOf32(inst.args[0]));
            keep(inst.dst, to);
            break;
        }
        case IrInst::Add: inPlace(inst, "add", true); break;
        case IrInst::Sub: inPlace(inst, "sub", false); break;
        case IrInst::And: inPlace(inst, "and", true); break;
        case IrInst::Or:  inPlace(inst, "or", true); break;
        case IrInst::Mul: multiply(inst); break;
        case IrInst::Div: case IrInst::Rem: divide(inst); break;
        case IrInst::Eq: case IrInst::Ne: case IrInst::Lt: case IrInst::Gt: case IrInst::Le: case IrInst::Ge: case IrInst::Below:
            truth(inst);
            break;
        case IrInst::FAdd: inPlace(inst, "addsd", true); break;
        case IrInst::FSub: inPlace(inst, "subsd", false); break;
        case IrInst::FMul: inPlace(inst, "mulsd", true); break;
        case IrInst::FDiv: inPlace(inst, "divsd", false); break;
        case IrInst::FMax: inPlace(inst, "maxsd", false); break;
        case IrInst::FMin: inPlace(inst, "minsd", false); break;
        case IrInst::FSqrt: {
            const int to = target(inst.dst, spare_[0]);
            two("sqrtsd", nameOf(to, kind), operand(inst.args[0], spare_[1]));
            keep(inst.dst, to);
            break;
        }
        case IrInst::FAbs: {   // the sign is the highest bit
            const int to = target(inst.dst, spare_[0]);
            two("movq", "rax", valueName(inst.args[0], spare_[1]));
            two("shl", "rax", "1");
            two("shr", "rax", "1");
            two("movq", nameOf(to, kind), "rax");
            keep(inst.dst, to);
            break;
        }
        case IrInst::ToReal: {
            const int to = target(inst.dst, spare_[0]);
            two("xorps", nameOf(to, kind), nameOf(to, kind));
            two("cvtsi2sd", nameOf(to, kind), isSmall(inst.args[0]) ? valueName(inst.args[0], RAX) : operand(inst.args[0], RAX));
            keep(inst.dst, to);
            break;
        }
        case IrInst::ToInt: {
            const int to = target(inst.dst, RAX);
            two("cvttsd2si", k32[to], operand(inst.args[0], spare_[0]));
            keep(inst.dst, to);
            break;
        }
        case IrInst::Line:
            two("mov", sized(4, data("shm_at")), decimal(inst.value >> 32));
            two("mov", sized(4, data("shm_at", 4)), decimal(inst.value & 0xffffffff));
            break;
        case IrInst::Call: call(inst); break;
        case IrInst::Br:
            if (inst.target != next) line("jmp\t" + label(inst.target));
            break;
        case IrInst::CondBr: {
            const IrInst* before = &inst - 1;
            branch(inst, joined_.count(before) ? before : nullptr, next);
            break;
        }
        case IrInst::Ret:
            if (kind != IrNone) take(real ? XMM : RAX, inst.args[0]);
            epilogue();
            break;
        default:   // stop: the runtime does not come back
            break;
        }
    }

    // The low half of a wider temporary, or an int, as an operand.
    std::string operandOf32(int temp) {
        if (regOf(temp) >= 0) return k32[regOf(temp)];
        if (!writtenBy(temp)) return sized(4, frame(homesAt_ + 8 * placing_->home[temp]));
        return k32[value(temp, R11)];
    }

    void store(const std::string& to, int temp) {
        const bool real = kindOf(temp) == IrF64;
        if (!real && isSmall(temp)) two("mov", to, decimal(writtenBy(temp)->value));
        else two(real ? "movsd" : "mov", to, nameOf(value(temp, real ? spare_[0] : RAX), kindOf(temp)));
    }

    // ---- the file ----

    bool isOwn(const std::string& name) const {
        for (const IrFunction& function : module_.functions)
            if (function.name == name) return true;
        return false;
    }

    std::string windows() const {
        std::string out = "; " + module_.source + "\nOPTION\tCASEMAP:NONE\n";
        for (const std::string& name : called_)
            if (!isOwn(name)) out += "EXTRN\t" + name + ":PROC\n";
        for (const std::string& name : read_) out += "EXTRN\t" + name + (name == "shm_stack_low" ? ":QWORD\n" : ":DWORD\n");
        out += "\n_TEXT\tSEGMENT\n" + out_ + "_TEXT\tENDS\n";
        if (module_.globalCount > 0)
            out += "\n_BSS\tSEGMENT\nshm_globals\tQWORD\t" + decimal(module_.globalCount) + " DUP (0)\n_BSS\tENDS\n";
        out += "\nCONST\tSEGMENT\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            const std::string text = module_.bytes[i] + std::string(1, '\0');
            out += "Lshmb" + decimal(static_cast<std::int64_t>(i));
            for (std::string::size_type k = 0; k < text.size(); ++k) {
                out += k % 16 == 0 ? std::string(k ? "\n" : "") + "\tDB\t" : ", ";
                out += decimal(static_cast<unsigned char>(text[k]));
            }
            out += "\n";
        }
        for (std::vector<double>::size_type i = 0; i < reals_.size(); ++i)
            out += "Lshmr" + decimal(static_cast<std::int64_t>(i)) + "\tQWORD\t0" + bitsOf(reals_[i]) + "h\n";
        return out + "CONST\tENDS\nEND\n";
    }

    std::string linux() const {
        std::string out = "# " + module_.source + "\n\t.intel_syntax noprefix\n\t.text\n";
        if (module_.globalCount > 0)
            out += "\t.bss\n\t.globl\tshm_globals\n\t.align\t8\nshm_globals:\n\t.zero\t" + decimal(8L * module_.globalCount) + "\n\t.text\n";
        out += out_ + "\n\t.section\t.rodata\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            std::string bytes;
            for (char c : module_.bytes[i]) bytes += decimal(static_cast<unsigned char>(c)) + ", ";
            out += ".Lshmb" + decimal(static_cast<std::int64_t>(i)) + ":\n\t.byte\t" + bytes + "0\n";
        }
        if (!reals_.empty()) out += "\t.align\t8\n";
        for (std::vector<double>::size_type i = 0; i < reals_.size(); ++i)
            out += ".Lshmr" + decimal(static_cast<std::int64_t>(i)) + ":\n\t.quad\t0x" + bitsOf(reals_[i]) + "\n";
        return out + "\t.section\t.note.GNU-stack,\"\",@progbits\n";
    }
};

}

std::string emitX64Fast(const IrModule& module, bool isWindows) {
    return FastEmitter(module, isWindows).run();
}

}
