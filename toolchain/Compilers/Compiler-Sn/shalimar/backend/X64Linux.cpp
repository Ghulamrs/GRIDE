// X64Linux.cpp - 2026-12-23 - G. R. Akhtar
// x86-64 assembly for Linux, in the GNU assembler's syntax and the System V
// calling convention. Each instruction works from the frame and back to it.
// ISO C++14.
#include "BackEnd.h"
#include "Debug.h"
#include "Lower.h"
#include "Text.h"

namespace shalimar {

namespace {

const char* const kIntArgs64[] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
const char* const kIntArgs32[] = {"%edi", "%esi", "%edx", "%ecx", "%r8d", "%r9d"};
const int kIntArgCount = 6;
const int kRealArgCount = 8;

// Where the calling convention puts each of a list of values.
struct LinuxPlaces {
    std::vector<int> reg;   // the register's number among its kind, or -1 for the stack
    int              onStack = 0;

    explicit LinuxPlaces(const std::vector<IrKind>& kinds)  {
        int ints = 0;
        int reals = 0;
        for (IrKind kind : kinds) {
            int& used = kind == IrF64 ? reals : ints;
            const bool fits = used < (kind == IrF64 ? kRealArgCount : kIntArgCount);
            reg.push_back(fits ? used++ : -1);
            if (!fits) ++onStack;
        }
    }
};

class LinuxEmitter {
public:
    LinuxEmitter(const IrModule& module, bool isDescribed) : module_(module), isDescribed_(isDescribed) {}

    std::string run() {
        out_ = "# " + module_.source + "\n" + (isDescribed_ ? gnuFiles(module_) : "") + "\t.text\n";
        if (module_.globalCount > 0) {
            out_ += "\t.bss\n\t.globl\tshm_globals\n\t.align\t8\nshm_globals:\n\t.zero\t" +
                    decimal(8L * module_.globalCount) + "\n\t.text\n";
        }
        for (std::vector<IrFunction>::size_type i = 0; i < module_.functions.size(); ++i) {
            index_ = static_cast<int>(i);
            function(module_.functions[i]);
        }
        if (isDescribed_) out_ += dwarf(module_, placed_, kElfDwarf);
        data();
        return out_ + "\t.section\t.note.GNU-stack,\"\",@progbits\n";
    }

private:
    const IrModule&     module_;
    const bool          isDescribed_;
    Position            position_;
    std::vector<Placed> placed_;
    const IrFunction*   function_ = nullptr;
    const Frame*        frame_ = nullptr;
    int                 index_ = 0;
    std::vector<double> reals_;
    std::string         out_;

    // Tells the assembler of the line that the next instructions are for, where it is another one.
    void place(int file, int number) {
        if (isDescribed_ && position_.moves(file, number)) out_ += gnuLine(file, number);
    }

    void line(const std::string& text) { out_ += "\t" + text + "\n"; }
    void move(const char* op, const std::string& from, const std::string& to) { line(std::string(op) + "\t" + from + ", " + to); }

    std::string at(int offset) const { return decimal(offset) + "(%rbp)"; }
    std::string temp(int id) const { return at(frame_->temp(id)); }
    std::string slot(std::int64_t id) const { return at(frame_->slot(static_cast<int>(id))); }
    std::string label(int block) const { return ".Lshm" + decimal(index_) + "_" + decimal(block); }

    // Through the accumulator: %eax for 32 bits, %rax for 64 and for a real's bits.
    static const char* mov(IrKind kind) { return kind == IrI32 ? "movl" : "movq"; }
    static const char* acc(IrKind kind) { return kind == IrI32 ? "%eax" : "%rax"; }

    void copy(IrKind kind, const std::string& from, const std::string& to) {
        move(mov(kind), from, acc(kind));
        move(mov(kind), acc(kind), to);
    }

    void function(const IrFunction& function) {
        const Frame frame(function);
        function_ = &function;
        frame_ = &frame;

        out_ += "\n\t.globl\t" + function.name + "\n\t.type\t" + function.name + ", @function\n" + function.name + ":\n";
        place(function.file, function.line);
        out_ += "\t.cfi_startproc\n";
        line("pushq\t%rbp");
        out_ += "\t.cfi_def_cfa_offset\t16\n\t.cfi_offset\t%rbp, -16\n";
        move("movq", "%rsp", "%rbp");
        out_ += "\t.cfi_def_cfa_register\t%rbp\n";
        if (frame.size > 0) move("subq", "$" + decimal(frame.size), "%rsp");

        const std::vector<IrKind> params(function.slots.begin(), function.slots.begin() + function.paramCount);
        const LinuxPlaces places(params);
        int stacked = 0;
        for (int i = 0; i < function.paramCount; ++i) {
            const int reg = places.reg[i];
            if (reg < 0) copy(IrI64, at(16 + 8 * stacked++), slot(i));
            else if (params[i] == IrF64) move("movsd", "%xmm" + decimal(reg), slot(i));
            else if (params[i] == IrI32) move("movl", kIntArgs32[reg], slot(i));
            else move("movq", kIntArgs64[reg], slot(i));
        }

        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            out_ += label(static_cast<int>(b)) + ":\n";
            for (const IrInst& inst : function.blocks[b]) {
                place(inst.file, inst.line);
                instruction(inst);
            }
        }
        const std::string end = ".Lshme" + decimal(index_);
        out_ += "\t.cfi_endproc\n" + end + ":\n";
        placed_.push_back({&function, end, frame.slot(0), frame.size, ""});
    }

    void instruction(const IrInst& inst) {
        const IrKind kind = inst.kind;
        switch (inst.op) {
        case IrInst::Stack:   // withStack has made a constant of it
        case IrInst::Const:
            move(kind == IrPtr ? "movq" : "movl", "$" + decimal(inst.value), temp(inst.dst));
            break;
        case IrInst::FConst:
            reals_.push_back(inst.real);
            move("movsd", ".Lshmr" + decimal(static_cast<long>(reals_.size()) - 1) + "(%rip)", "%xmm0");
            move("movsd", "%xmm0", temp(inst.dst));
            break;
        case IrInst::Bytes:
            move("leaq", ".Lshmb" + decimal(inst.value) + "(%rip)", "%rax");
            move("movq", "%rax", temp(inst.dst));
            break;
        case IrInst::LoadLocal:
            copy(kind, slot(inst.value), temp(inst.dst));
            break;
        case IrInst::StoreLocal:
            copy(kind, temp(inst.args[0]), slot(inst.value));
            break;
        case IrInst::AddrLocal:
            move("leaq", slot(inst.value), "%rax");
            move("movq", "%rax", temp(inst.dst));
            break;
        case IrInst::LoadGlobal:
            move("leaq", "shm_globals(%rip)", "%r11");
            copy(kind, decimal(8 * inst.value) + "(%r11)", temp(inst.dst));
            break;
        case IrInst::StoreGlobal:
            move("leaq", "shm_globals(%rip)", "%r11");
            copy(kind, temp(inst.args[0]), decimal(8 * inst.value) + "(%r11)");
            break;
        case IrInst::AddrGlobal:
            move("leaq", "shm_globals(%rip)", "%r11");
            move("leaq", decimal(8 * inst.value) + "(%r11)", "%rax");
            move("movq", "%rax", temp(inst.dst));
            break;
        case IrInst::LoadMem:
            move("movq", temp(inst.args[0]), "%r11");
            copy(kind, "(%r11)", temp(inst.dst));
            break;
        case IrInst::StoreMem:
            move("movq", temp(inst.args[0]), "%r11");
            copy(kind, temp(inst.args[1]), "(%r11)");
            break;
        case IrInst::Sext:
            move("movslq", temp(inst.args[0]), "%rax");
            move("movq", "%rax", temp(inst.dst));
            break;
        case IrInst::Trunc:
            copy(IrI32, temp(inst.args[0]), temp(inst.dst));
            break;
        case IrInst::Call:
            call(inst);
            break;
        case IrInst::Br:
            line("jmp\t" + label(inst.target));
            break;
        case IrInst::CondBr:
            move("cmpl", "$0", temp(inst.args[0]));
            line("jne\t" + label(inst.target));
            line("jmp\t" + label(inst.otherwise));
            break;
        case IrInst::Ret:
            if (kind == IrF64) move("movsd", temp(inst.args[0]), "%xmm0");
            else if (kind != IrNone) move(mov(kind), temp(inst.args[0]), acc(kind));
            line("leave");
            out_ += "\t.cfi_def_cfa\t%rsp, 8\n";
            line("ret");
            out_ += "\t.cfi_def_cfa\t%rbp, 16\n";   // what is written after it still has the frame
            break;
        default:   // what the optimizer writes goes to the emitters of optimized code
            break;
        }
    }

    // Arguments beyond the registers go on the stack, last first, with the stack kept at a multiple of 16.
    void call(const IrInst& inst) {
        std::vector<IrKind> kinds;
        for (int argument : inst.args) kinds.push_back(function_->temps[argument]);
        const LinuxPlaces places(kinds);

        const int padding = places.onStack % 2;
        if (padding) move("subq", "$8", "%rsp");
        for (std::vector<int>::size_type i = inst.args.size(); i-- > 0;)
            if (places.reg[i] < 0) line("pushq\t" + temp(inst.args[i]));

        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            const int reg = places.reg[i];
            if (reg < 0) continue;
            if (kinds[i] == IrF64) move("movsd", temp(inst.args[i]), "%xmm" + decimal(reg));
            else if (kinds[i] == IrI32) move("movl", temp(inst.args[i]), kIntArgs32[reg]);
            else move("movq", temp(inst.args[i]), kIntArgs64[reg]);
        }
        line("call\t" + inst.name);
        if (places.onStack + padding > 0) move("addq", "$" + decimal(8 * (places.onStack + padding)), "%rsp");

        if (inst.dst < 0) return;
        if (inst.kind == IrF64) move("movsd", "%xmm0", temp(inst.dst));
        else move(mov(inst.kind), acc(inst.kind), temp(inst.dst));
    }

    void data() {
        out_ += "\n\t.section\t.rodata\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            const std::string& text = module_.bytes[i];
            std::string bytes;
            for (char c : text)
                bytes += decimal(static_cast<unsigned char>(c)) + ", ";
            out_ += ".Lshmb" + decimal(static_cast<long>(i)) + ":\n\t.byte\t" + bytes + "0\n";
        }
        if (!reals_.empty()) out_ += "\t.align\t8\n";
        for (std::vector<double>::size_type i = 0; i < reals_.size(); ++i) {
            out_ += ".Lshmr" + decimal(static_cast<long>(i)) + ":\n\t.quad\t0x" + bitsOf(reals_[i]) + "\n";
        }
    }
};

}

std::string emitX64Linux(const IrModule& module, bool isDescribed) {
    return LinuxEmitter(module, isDescribed).run();
}

}
