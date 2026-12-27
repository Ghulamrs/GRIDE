// Arm64Darwin.cpp - 2026-12-26 - G. R. Akhtar
// arm64 assembly for macOS, in clang's syntax and Apple's calling convention.
// Each instruction works from the frame and back to it.
// ISO C++14.
#include "BackEnd.h"
#include "Debug.h"
#include "Lower.h"
#include "Text.h"

#include <algorithm>

namespace shalimar {

namespace {

const int kRegisterArgs = 8;   // of whole numbers and addresses, and as many of reals

int sizeOf(IrKind kind) { return kind == IrI32 ? 4 : 8; }

// Where the calling convention puts each of a list of values. On the stack each takes its own size, no more.
struct DarwinPlaces {
    std::vector<int> reg;     // the register's number among its kind, or -1 for the stack
    std::vector<int> stack;   // the offset from the stack pointer at the call
    int              end = 0;

    explicit DarwinPlaces(const std::vector<IrKind>& kinds) {
        int ints = 0;
        int reals = 0;
        for (IrKind kind : kinds) {
            int& used = kind == IrF64 ? reals : ints;
            const int size = sizeOf(kind);
            const bool fits = used < kRegisterArgs;
            if (!fits) end = (end + size - 1) / size * size;
            reg.push_back(fits ? used++ : -1);
            stack.push_back(end);
            if (!fits) end += size;
        }
    }
};

class DarwinEmitter {
public:
    DarwinEmitter(const IrModule& module, bool isDescribed) : module_(module), isDescribed_(isDescribed) {}

    std::string run() {
        out_ = "// " + module_.source + "\n" + (isDescribed_ ? gnuFiles(module_) : "") + "\t.section\t__TEXT,__text,regular,pure_instructions\n";
        for (std::vector<IrFunction>::size_type i = 0; i < module_.functions.size(); ++i) {
            index_ = static_cast<int>(i);
            function(module_.functions[i]);
        }
        if (module_.globalCount > 0)
            out_ += "\n\t.globl\t_shm_globals\n\t.zerofill\t__DATA,__common,_shm_globals," + decimal(8 * module_.globalCount) + ",3\n";
        if (isDescribed_) out_ += dwarf(module_, placed_, kMachODwarf);
        data();
        return out_ + "\t.subsections_via_symbols\n";
    }

private:
    const IrModule&   module_;
    const bool        isDescribed_;
    Position            position_;
    std::vector<Placed> placed_;
    const IrFunction* function_ = nullptr;
    const Frame*      frame_ = nullptr;
    int               index_ = 0;
    int               outgoing_ = 0;   // bytes at the stack pointer for the arguments of calls
    int               skips_ = 0;
    std::string       out_;

    // Tells the assembler of the line that the next instructions are for, where it is another one.
    void place(int file, int number) {
        if (isDescribed_ && position_.moves(file, number)) out_ += gnuLine(file, number);
    }

    void line(const std::string& text) { out_ += "\t" + text + "\n"; }
    std::string label(int block) const { return "Lshm" + decimal(index_) + "_" + decimal(block); }

    static std::string reg(IrKind kind, int number) {
        return (kind == IrI32 ? "w" : kind == IrF64 ? "d" : "x") + decimal(number);
    }

    void constant(const std::string& to, std::uint64_t value) {
        line("movz\t" + to + ", #" + decimal(static_cast<std::int64_t>(value & 0xFFFF)));
        for (int shift = 16; shift < 64; shift += 16) {
            const std::uint64_t part = value >> shift & 0xFFFF;
            if (part) line("movk\t" + to + ", #" + decimal(static_cast<std::int64_t>(part)) + ", lsl #" + decimal(shift));
        }
    }

    // An operand 'offset' bytes above a base register; x16 holds the address where the offset is too large for one.
    std::string at(const std::string& base, int offset, int size) {
        if (offset <= 4095 * size) return "[" + base + ", #" + decimal(offset) + "]";
        constant("x16", static_cast<std::uint64_t>(offset));
        line("add\tx16, " + base + ", x16");
        return "[x16]";
    }

    int slotAt(std::int64_t id) const { return outgoing_ + frame_->size + frame_->slot(static_cast<int>(id)); }
    int tempAt(int id) const { return outgoing_ + frame_->size + frame_->temp(id); }

    void load(const std::string& to, IrKind kind, int offset) {
        const std::string from = at("sp", offset, sizeOf(kind));
        line("ldr\t" + to + ", " + from);
    }
    void store(const std::string& from, IrKind kind, int offset) {
        const std::string to = at("sp", offset, sizeOf(kind));
        line("str\t" + from + ", " + to);
    }

    // Values pass through w0 or x0, a real's bits too; x9 holds an address.
    void take(int id) { load(accumulator(function_->temps[id]), function_->temps[id], tempAt(id)); }
    void keep(int id) { store(accumulator(function_->temps[id]), function_->temps[id], tempAt(id)); }
    static const char* accumulator(IrKind kind) { return kind == IrI32 ? "w0" : "x0"; }

    void addressOf(const std::string& to, const std::string& symbol) {
        line("adrp\t" + to + ", " + symbol + "@PAGE");
        line("add\t" + to + ", " + to + ", " + symbol + "@PAGEOFF");
    }
    std::string global(std::int64_t id, IrKind kind) {
        addressOf("x9", "_shm_globals");
        return at("x9", static_cast<int>(8 * id), sizeOf(kind));
    }

    void moveStack(const char* op, int bytes) {
        if (bytes <= 4095) { line(std::string(op) + "\tsp, sp, #" + decimal(bytes)); return; }
        constant("x16", static_cast<std::uint64_t>(bytes));
        line(std::string(op) + "\tsp, sp, x16");
    }

    std::vector<IrKind> kindsOf(const std::vector<int>& temps) const {
        std::vector<IrKind> kinds;
        for (int id : temps) kinds.push_back(function_->temps[id]);
        return kinds;
    }

    void function(const IrFunction& function) {
        const Frame frame(function);
        function_ = &function;
        frame_ = &frame;
        outgoing_ = 0;
        for (const IrBlock& block : function.blocks)
            for (const IrInst& inst : block)
                if (inst.op == IrInst::Call) outgoing_ = std::max(outgoing_, (DarwinPlaces(kindsOf(inst.args)).end + 15) / 16 * 16);

        out_ += "\n\t.globl\t_" + function.name + "\n\t.p2align\t2\n_" + function.name + ":\n";
        place(function.file, function.line);
        out_ += "\t.cfi_startproc\n";
        line("stp\tx29, x30, [sp, #-16]!");
        line("mov\tx29, sp");
        out_ += "\t.cfi_def_cfa\tw29, 16\n\t.cfi_offset\tw30, -8\n\t.cfi_offset\tw29, -16\n";
        moveStack("sub", outgoing_ + frame.size);

        const std::vector<IrKind> params(function.slots.begin(), function.slots.begin() + function.paramCount);
        const DarwinPlaces places(params);
        for (int i = 0; i < function.paramCount; ++i)
            if (places.reg[i] >= 0) store(reg(params[i], places.reg[i]), params[i], slotAt(i));
        for (int i = 0; i < function.paramCount; ++i) {
            if (places.reg[i] >= 0) continue;
            const std::string from = at("x29", 16 + places.stack[i], sizeOf(params[i]));
            line(std::string("ldr\t") + accumulator(params[i]) + ", " + from);
            store(accumulator(params[i]), params[i], slotAt(i));
        }

        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            out_ += label(static_cast<int>(b)) + ":\n";
            for (const IrInst& inst : function.blocks[b]) {
                place(inst.file, inst.line);
                instruction(inst);
            }
        }
        const std::string end = "Lshme" + decimal(index_);
        out_ += "\t.cfi_endproc\n" + end + ":\n";
        placed_.push_back({&function, end, frame.slot(0), outgoing_ + frame.size, ""});
    }

    void instruction(const IrInst& inst) {
        const IrKind kind = inst.kind;
        const std::string value = accumulator(kind);
        switch (inst.op) {
        case IrInst::Stack:   // withStack has made a constant of it
        case IrInst::Const:
            constant("w0", static_cast<std::uint32_t>(inst.value));
            keep(inst.dst);
            break;
        case IrInst::FConst: {
            constant("x0", std::stoull(bitsOf(inst.real), nullptr, 16));
            keep(inst.dst);
            break;
        }
        case IrInst::Bytes:
            addressOf("x0", "Lshmb" + decimal(inst.value));
            keep(inst.dst);
            break;
        case IrInst::LoadLocal:
            load(value, kind, slotAt(inst.value));
            keep(inst.dst);
            break;
        case IrInst::StoreLocal:
            take(inst.args[0]);
            store(value, kind, slotAt(inst.value));
            break;
        case IrInst::AddrLocal:
            constant("x0", static_cast<std::uint64_t>(slotAt(inst.value)));
            line("add\tx0, sp, x0");
            keep(inst.dst);
            break;
        case IrInst::LoadGlobal: {
            const std::string from = global(inst.value, kind);
            line("ldr\t" + value + ", " + from);
            keep(inst.dst);
            break;
        }
        case IrInst::StoreGlobal: {
            take(inst.args[0]);
            const std::string to = global(inst.value, kind);
            line("str\t" + value + ", " + to);
            break;
        }
        case IrInst::AddrGlobal:
            addressOf("x9", "_shm_globals");
            constant("x0", static_cast<std::uint64_t>(8 * inst.value));
            line("add\tx0, x9, x0");
            keep(inst.dst);
            break;
        case IrInst::LoadMem:
            load("x9", IrPtr, tempAt(inst.args[0]));
            line("ldr\t" + value + ", [x9]");
            keep(inst.dst);
            break;
        case IrInst::StoreMem:
            load("x9", IrPtr, tempAt(inst.args[0]));
            take(inst.args[1]);
            line("str\t" + value + ", [x9]");
            break;
        case IrInst::Sext:
            load("w0", IrI32, tempAt(inst.args[0]));
            line("sxtw\tx0, w0");
            keep(inst.dst);
            break;
        case IrInst::Trunc:
            load("w0", IrI32, tempAt(inst.args[0]));
            keep(inst.dst);
            break;
        case IrInst::Call:
            call(inst);
            break;
        case IrInst::Br:
            line("b\t" + label(inst.target));
            break;
        case IrInst::CondBr: {
            const std::string skip = "Lshms" + decimal(skips_++);   // cbz reaches a megabyte, b far more
            load("w0", IrI32, tempAt(inst.args[0]));
            line("cbz\tw0, " + skip);
            line("b\t" + label(inst.target));
            out_ += skip + ":\n";
            line("b\t" + label(inst.otherwise));
            break;
        }
        case IrInst::Ret:
            if (kind != IrNone) load(reg(kind, 0), kind, tempAt(inst.args[0]));
            line("mov\tsp, x29");
            line("ldp\tx29, x30, [sp], #16");
            line("ret");
            break;
        default:   // what the optimizer writes goes to the emitters of optimized code
            break;
        }
    }

    void call(const IrInst& inst) {
        const std::vector<IrKind> kinds = kindsOf(inst.args);
        const DarwinPlaces places(kinds);
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            if (places.reg[i] >= 0) continue;
            take(inst.args[i]);
            store(accumulator(kinds[i]), kinds[i], places.stack[i]);
        }
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i)
            if (places.reg[i] >= 0) load(reg(kinds[i], places.reg[i]), kinds[i], tempAt(inst.args[i]));
        line("bl\t_" + inst.name);
        if (inst.dst >= 0) store(reg(inst.kind, 0), inst.kind, tempAt(inst.dst));
    }

    void data() {
        out_ += "\n\t.section\t__TEXT,__const\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            std::string bytes;
            for (char c : module_.bytes[i]) bytes += decimal(static_cast<unsigned char>(c)) + ", ";
            out_ += "Lshmb" + decimal(static_cast<std::int64_t>(i)) + ":\n\t.byte\t" + bytes + "0\n";
        }
    }
};

}

std::string emitArm64Darwin(const IrModule& module, bool isDescribed) {
    return DarwinEmitter(module, isDescribed).run();
}

}
