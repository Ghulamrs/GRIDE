// Tms6747.cpp - 2026-12-23 - G. R. Akhtar
// TMS320C6747 assembly, in TI's syntax and the C6000 EABI's calling
// convention. Each instruction works from the frame and back to it.
// ISO C++14.
#include "BackEnd.h"
#include "Debug.h"
#include "Lower.h"
#include "Text.h"
#include "Tools.h"

#include <set>

namespace shalimar {

namespace {

// The first ten arguments travel in these registers, a 64-bit one in the pair
// with the register above; the rest go on the stack, each aligned to its size.
const char* const kArgLow[]  = {"A4", "B4", "A6", "B6", "A8", "B8", "A10", "B10", "A12", "B12"};
const char* const kArgHigh[] = {"A5", "B5", "A7", "B7", "A9", "B9", "A11", "B11", "A13", "B13"};
const int kRegisterArgs = 10;

// The callee's registers among those: a function that fills them for a call saves them first.
const char* const kSaved[] = {"B3", "A10", "A11", "A12", "A13", "B10", "B11", "B12", "B13"};
const int kSavedCount = 9;
const int kSavedBytes = 40;
const int kOwnArgs = 6;
const int kReach = 0x7fff * 4 - 4;

bool isWide(IrKind kind) { return kind == IrI64 || kind == IrF64; }

struct Tms6747Places {
    std::vector<int> stack;   // the offset from the stack pointer at the call, or -1 for a register
    int              end = 0;

    explicit Tms6747Places(const std::vector<IrKind>& kinds)  {
        int offset = 4;
        for (std::vector<IrKind>::size_type i = 0; i < kinds.size(); ++i) {
            if (static_cast<int>(i) < kRegisterArgs) { stack.push_back(-1); continue; }
            const int size = isWide(kinds[i]) ? 8 : 4;
            offset = (offset + size - 1) / size * size;
            stack.push_back(offset);
            offset += size;
            end = offset;
        }
    }
};

class Tms6747Emitter {
public:
    Tms6747Emitter(const IrModule& module, bool isDescribed) : module_(module), isDescribed_(isDescribed) {}

    std::string run() {
        out_ = "; " + module_.source + "\n\t.text\n";
        for (std::vector<IrFunction>::size_type i = 0; i < module_.functions.size(); ++i) {
            index_ = static_cast<int>(i);
            function(module_.functions[i]);
        }
        if (module_.globalCount > 0) globals();

        out_ += "\n\t.sect\t\".const\"\n";
        for (std::vector<std::string>::size_type i = 0; i < module_.bytes.size(); ++i) {
            const std::string text = module_.bytes[i] + std::string(1, '\0');
            out_ += "L$shmb" + decimal(static_cast<long>(i)) + ":";
            for (std::string::size_type k = 0; k < text.size(); ++k) {
                out_ += k % 16 == 0 ? "\n\t.byte\t" : ", ";
                out_ += decimal(static_cast<unsigned char>(text[k]));
            }
            out_ += "\n";
        }
        for (const std::string& name : called_) {
            bool own = false;
            for (const IrFunction& function : module_.functions)
                if (function.name == name) own = true;
            if (!own) out_ += "\t.ref\t" + name + "\n";
        }
        return out_;
    }

private:
    const IrModule&       module_;
    const bool            isDescribed_;
    Position              position_;
    std::vector<IrType>   types_;   // told to the debugger so far
    const IrFunction*     function_ = nullptr;
    const Frame*          frame_ = nullptr;
    int                   index_ = 0;
    int                   returns_ = 0;
    int                   outgoing_ = 0;   // bytes at the stack pointer for the arguments of calls
    bool                  savesArgs_ = false;
    std::set<std::string> called_;
    std::string           out_;

    // Tells the assembler of the line that the next instructions are for, where it is another one.
    void place(int file, int number) {
        if (isDescribed_ && position_.moves(file, number)) line(".dwpsn\tfile \"" + quotable(nameIn(module_.files[file])) + "\",line " + decimal(number) + ",column 0,is_stmt,isa 0");
    }

    void line(const std::string& text) { out_ += "\t" + text + "\n"; }
    void op(const char* name, const std::string& a, const std::string& b) { line(std::string(name) + "\t" + a + ", " + b); }

    std::string label(int block) const { return "L$shm" + decimal(index_) + "_" + decimal(block); }

    void constant(const std::string& value, const char* reg) {
        op("MVKL", value, reg);
        op("MVKH", value, reg);
    }
    void constant(std::int64_t value, const char* reg) {
        if (value >= -32768 && value <= 32767) op("MVK", decimal(value), reg);
        else constant(decimal(value), reg);
    }

    // The frame is reached from the stack pointer, which stays where the prologue puts it: slots and temporaries
    // lie above the arguments of calls. A15 is where the pointer was, and above it are this function's own arguments.
    int slotAt(std::int64_t index) const { return outgoing_ + frame_->size + frame_->slot(static_cast<int>(index)); }
    int tempAt(int id) const { return outgoing_ + frame_->size + frame_->temp(id); }

    void address(const char* base, int offset, const char* reg) {
        constant(offset, reg);
        line(std::string("ADD\t") + base + ", " + reg + ", " + reg);
    }

    // Values pass through A0, or A1:A0 when they are 64 bits wide. An instruction holds an offset from the stack
    // pointer of up to kReach, a word at a time; for more, A3 holds the address.
    void load(IrKind kind, int offset) {
        if (offset > kReach) {
            address("B15", offset, "A3");
            loadFrom(kind, "A3");
            return;
        }
        op("LDW", near(offset), "A0");
        if (isWide(kind)) op("LDW", near(offset + 4), "A1");
        line("NOP\t4");
    }

    void store(IrKind kind, int offset) {
        if (offset > kReach) {
            address("B15", offset, "A3");
            storeTo(kind, "A3");
            return;
        }
        op("STW", "A0", near(offset));
        if (isWide(kind)) op("STW", "A1", near(offset + 4));
    }

    static std::string near(int offset) { return "*+B15(" + decimal(offset) + ")"; }

    void loadFrom(IrKind kind, const std::string& reg) {
        if (isWide(kind)) op("LDDW", "*" + reg, "A1:A0");
        else op("LDW", "*" + reg, "A0");
        line("NOP\t4");
    }

    void storeTo(IrKind kind, const std::string& reg) {
        if (isWide(kind)) op("STDW", "A1:A0", "*" + reg);
        else op("STW", "A0", "*" + reg);
    }

    void loadTemp(int id) { load(function_->temps[id], tempAt(id)); }
    void storeTemp(int id) { store(function_->temps[id], tempAt(id)); }

    void globalAddress(std::int64_t index) {
        constant("shm_globals", "A3");
        constant(8 * index, "A2");
        line("ADD\tA3, A2, A3");
    }

    // The debugger is told of a variable by a symbol, so that each has one, in the order of the places.
    void globals() {
        out_ += "\n\t.global\tshm_globals\n\t.bss\tshm_globals, " + decimal(isDescribed_ ? 0 : 8L * module_.globalCount) + ", 8\n";
        for (int i = 0; isDescribed_ && i < module_.globalCount; ++i) out_ += "\t.bss\tshmg" + decimal(i) + ", 8, 8\n";
        if (!isDescribed_) return;
        for (const IrVariable& global : module_.globals) variable("variable", global, "DW_OP_addr shmg" + decimal(global.slot));
        for (const IrVariable& global : module_.globals) describe(global.type);
    }

    void variable(const char* kind, const IrVariable& variable, const std::string& where) {
        line(std::string(".dwtag\tDW_TAG_") + kind + ", DW_AT_name(\"" + variable.name + "\"), DW_AT_type(\"" + variable.type.spelling() +
             "\"), DW_AT_location[" + where + "]");
    }

    void describe(const IrFunction& function) {
        line(".dwtag\tDW_TAG_subprogram, DW_AT_name(\"" + function.sourceName + "\"), DW_AT_low_pc(" + function.name + ")");
        for (const IrVariable& each : function.variables)
            variable(each.slot < function.paramCount ? "formal_parameter" : "variable", each,
                     "DW_OP_breg15 " + decimal(frame_->slot(each.slot) - kSavedBytes) + (each.isReference ? ", DW_OP_deref" : ""));
        line(".dwendtag");
        for (const IrVariable& each : function.variables) describe(each.type);
    }

    // A type and those it is made of, each once.
    void describe(const IrType& type) {
        for (const IrType& known : types_)
            if (known.scalar == type.scalar && known.rank == type.rank) return;
        types_.push_back(type);
        const std::string name = "\"" + type.spelling() + "\"";
        if (type.rank > 0) {
            const IrType element = {type.scalar, type.rank - 1};
            line(".dwtag\tDW_TAG_array_type, DW_AT_name(" + name + "), DW_AT_type(\"" + element.spelling() + "\"), DW_AT_GRIDE_runtime_array, DW_AT_byte_size(4)");
            line(".dwendtag");
            describe(element);
            return;
        }
        const char* const size = type.scalar == IrType::Int ? "4" : type.scalar == IrType::Real ? "8" : "1";
        const char* const encoding = type.scalar == IrType::Int ? "signed" : type.scalar == IrType::Real ? "float" : "unsigned_char";
        line(".dwtag\tDW_TAG_base_type, DW_AT_name(" + name + "), DW_AT_byte_size(" + size + "), DW_AT_encoding(DW_ATE_" + encoding + ")");
        line(".dwendtag");
    }

    void function(const IrFunction& function) {
        const Frame frame(function);
        function_ = &function;
        frame_ = &frame;

        int stackEnd = 0;
        savesArgs_ = false;
        for (const IrBlock& block : function.blocks) {
            for (const IrInst& inst : block) {
                if (inst.op != IrInst::Call) continue;
                if (static_cast<int>(inst.args.size()) > kOwnArgs) savesArgs_ = true;
                const int end = Tms6747Places(kindsOf(inst.args)).end;
                if (end > stackEnd) stackEnd = end;
            }
        }

        out_ += "\n\t.global\t" + function.name + "\n" + function.name + ":\n";
        place(function.file, function.line);
        if (isDescribed_ && !function.sourceName.empty()) describe(function);
        op("STW", "A15", "*B15");
        op("MV", "B15", "A15");
        for (int i = 0; i < (savesArgs_ ? kSavedCount : 1); ++i)
            op("STW", kSaved[i], "*-A15(" + decimal(4 * (i + 1)) + ")");
        outgoing_ = 8 + (stackEnd + 7) / 8 * 8;
        constant(kSavedBytes + frame.size + outgoing_, "A3");
        line("SUB\tB15, A3, B15");

        const std::vector<IrKind> params(function.slots.begin(), function.slots.begin() + function.paramCount);
        const Tms6747Places places(params);
        for (int i = 0; i < function.paramCount; ++i) {
            if (places.stack[i] >= 0) continue;
            op("MV", kArgLow[i], "A0");
            if (isWide(params[i])) op("MV", kArgHigh[i], "A1");
            store(params[i], slotAt(i));
        }
        for (int i = 0; i < function.paramCount; ++i) {
            if (places.stack[i] < 0) continue;
            address("A15", places.stack[i], "A3");
            loadFrom(params[i], "A3");
            store(params[i], slotAt(i));
        }

        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            out_ += label(static_cast<int>(b)) + ":\n";
            for (const IrInst& inst : function.blocks[b]) {
                place(inst.file, inst.line);
                instruction(inst);
            }
        }

        out_ += "\t.sect\t\".c6xabi.exidx:.text\"\n\t.align\t4\n\t.ulong\t$EXIDX_FUNC(" + function.name +
                ")\n\t.ulong\t0x83ff0207\n\t.text\n";
    }

    std::vector<IrKind> kindsOf(const std::vector<int>& temps) const {
        std::vector<IrKind> kinds;
        for (int id : temps) kinds.push_back(function_->temps[id]);
        return kinds;
    }

    void instruction(const IrInst& inst) {
        const IrKind kind = inst.kind;
        switch (inst.op) {
        case IrInst::Stack:   // withStack has made a constant of it
        case IrInst::Const:
            constant(inst.value, "A0");
            storeTemp(inst.dst);
            break;
        case IrInst::FConst: {
            const std::string bits = bitsOf(inst.real);
            constant("0x" + bits.substr(8), "A0");
            constant("0x" + bits.substr(0, 8), "A1");
            storeTemp(inst.dst);
            break;
        }
        case IrInst::Bytes:
            constant("L$shmb" + decimal(inst.value), "A0");
            storeTemp(inst.dst);
            break;
        case IrInst::LoadLocal:
            load(kind, slotAt(inst.value));
            storeTemp(inst.dst);
            break;
        case IrInst::StoreLocal:
            loadTemp(inst.args[0]);
            store(kind, slotAt(inst.value));
            break;
        case IrInst::AddrLocal:
            address("B15", slotAt(inst.value), "A0");
            storeTemp(inst.dst);
            break;
        case IrInst::LoadGlobal:
            globalAddress(inst.value);
            loadFrom(kind, "A3");
            storeTemp(inst.dst);
            break;
        case IrInst::StoreGlobal:
            loadTemp(inst.args[0]);
            globalAddress(inst.value);
            storeTo(kind, "A3");
            break;
        case IrInst::AddrGlobal:
            globalAddress(inst.value);
            op("MV", "A3", "A0");
            storeTemp(inst.dst);
            break;
        case IrInst::LoadMem:
            loadTemp(inst.args[0]);
            loadFrom(kind, "A0");
            storeTemp(inst.dst);
            break;
        case IrInst::StoreMem:
            loadTemp(inst.args[0]);
            op("MV", "A0", "A2");
            loadTemp(inst.args[1]);
            storeTo(kind, "A2");
            break;
        case IrInst::Sext:
            loadTemp(inst.args[0]);
            line("SHR\tA0, 31, A1");
            storeTemp(inst.dst);
            break;
        case IrInst::Trunc:
            load(IrI32, tempAt(inst.args[0]));
            storeTemp(inst.dst);
            break;
        case IrInst::Call:
            call(inst);
            break;
        case IrInst::Br:
            line("B\t" + label(inst.target));
            line("NOP\t5");
            break;
        case IrInst::CondBr:
            loadTemp(inst.args[0]);
            op("MV", "A0", "A1");
            line("[A1]\tB\t" + label(inst.target));
            line("NOP\t5");
            line("B\t" + label(inst.otherwise));
            line("NOP\t5");
            break;
        case IrInst::Ret:
            if (kind != IrNone) {
                loadTemp(inst.args[0]);
                op("MV", "A0", "A4");
                if (isWide(kind)) op("MV", "A1", "A5");
            }
            for (int i = 0; i < (savesArgs_ ? kSavedCount : 1); ++i)
                op("LDW", "*-A15(" + decimal(4 * (i + 1)) + ")", kSaved[i]);
            op("MV", "A15", "B15");
            op("LDW", "*A15", "A15");
            line("NOP\t4");
            line("B\tB3");
            line("NOP\t5");
            break;
        default:   // what the optimizer writes goes to the emitters of optimized code
            break;
        }
    }

    void call(const IrInst& inst) {
        called_.insert(inst.name);
        const std::vector<IrKind> kinds = kindsOf(inst.args);
        const Tms6747Places places(kinds);

        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            if (places.stack[i] < 0) continue;
            loadTemp(inst.args[i]);
            store(kinds[i], places.stack[i]);
        }
        for (std::vector<int>::size_type i = 0; i < inst.args.size(); ++i) {
            if (places.stack[i] >= 0) continue;
            loadTemp(inst.args[i]);
            op("MV", "A0", kArgLow[i]);
            if (isWide(kinds[i])) op("MV", "A1", kArgHigh[i]);
        }

        const std::string back = "L$shmr" + decimal(returns_++);
        constant(back, "B3");
        line("B\t" + inst.name);
        line("NOP\t5");
        out_ += back + ":\n";

        if (inst.dst < 0) return;
        op("MV", "A4", "A0");
        if (isWide(inst.kind)) op("MV", "A5", "A1");
        storeTemp(inst.dst);
    }
};

}

std::string emitTms6747(const IrModule& module, bool isDescribed) {
    return Tms6747Emitter(module, isDescribed).run();
}

}
