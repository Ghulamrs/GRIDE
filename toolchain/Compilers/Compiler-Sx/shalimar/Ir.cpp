// Ir.cpp - 2026-12-23 - G. R. Akhtar
// The listing of a module's intermediate representation, as --ir prints it:
// one line an instruction, blocks and functions under their names.
// ISO C++14.
#include "Ir.h"
#include "Text.h"

#include <cstdio>

namespace shalimar {

namespace {

const char* const kOps[] = {"const", "fconst", "bytes", "loadlocal", "storelocal", "addrlocal", "loadglobal",
                            "storeglobal", "addrglobal", "loadmem", "storemem", "stack", "sext", "trunc", "call", "br", "condbr", "ret",
                            "copy", "add", "sub", "mul", "div", "rem", "and", "or", "eq", "ne", "lt", "gt", "le", "ge", "below",
                            "fadd", "fsub", "fmul", "fdiv", "fabs", "fsqrt", "fmax", "fmin", "toreal", "toint",
                            "address", "symbol", "stackptr", "line", "stop"};
const char* const kNeeds[] = {" called", " start", " given"};
const char* const kKinds[] = {"", "i32", "i64", "f64", "ptr"};

std::string temp(int id) { return "t" + decimal(id); }

std::string named(const IrVariable& variable) {
    return variable.name + ": " + (variable.isReference ? "&" : "") + variable.type.spelling() + " in " + decimal(variable.slot);
}

std::string line(const IrInst& inst) {
    std::string out = "    ";
    if (inst.dst >= 0) out += temp(inst.dst) + " = ";
    out += kOps[inst.op];
    if (inst.kind != IrNone) out += std::string(" ") + kKinds[inst.kind];

    switch (inst.op) {
    case IrInst::FConst: {
        char number[40];
        std::snprintf(number, sizeof number, " %.17g", inst.real);
        out += number;
        break;
    }
    case IrInst::Const:
    case IrInst::Bytes:
    case IrInst::LoadLocal:
    case IrInst::StoreLocal:
    case IrInst::AddrLocal:
    case IrInst::LoadGlobal:
    case IrInst::StoreGlobal:
    case IrInst::AddrGlobal:
        out += " " + decimal(inst.value);
        break;
    case IrInst::Stack:
        out += kNeeds[inst.value];
        break;
    case IrInst::Call:
    case IrInst::Symbol:
        out += " " + inst.name;
        break;
    case IrInst::Line:
        out += " " + decimal(inst.value >> 32) + ":" + decimal(inst.value & 0xffffffff);
        break;
    case IrInst::LoadMem:
    case IrInst::StoreMem:
    case IrInst::Address:
        if (inst.scale) out += " *" + decimal(inst.scale);
        if (inst.value) out += " +" + decimal(inst.value);
        break;
    case IrInst::Add:
    case IrInst::Sub:
    case IrInst::Mul:
        if (inst.target >= 0) out += " or b" + decimal(inst.target);
        break;
    case IrInst::Br:
        out += " b" + decimal(inst.target);
        break;
    case IrInst::CondBr:
        out += " b" + decimal(inst.target) + " b" + decimal(inst.otherwise);
        break;
    default:
        break;
    }
    for (int argument : inst.args) out += " " + temp(argument);
    return out + "\n";
}

}

std::string IrType::spelling() const {
    std::string text = scalar == Int ? "int" : scalar == Real ? "real" : scalar == Char ? "char" : "";
    for (int i = 0; i < rank; ++i) text += "[]";
    return text;
}

std::string IrModule::text() const {
    std::string out = "module " + source + ": " + decimal(globalCount) + " globals, " +
                      decimal(static_cast<std::int64_t>(bytes.size())) + " byte strings\n";
    for (const IrVariable& global : globals) out += "  global " + named(global) + "\n";
    for (const IrFunction& function : functions) {
        out += "\nfunction " + function.name + ": " + decimal(function.paramCount) + " parameters, " +
               decimal(static_cast<std::int64_t>(function.slots.size())) + " slots\n";
        for (const IrVariable& variable : function.variables) out += "  slot " + named(variable) + "\n";
        int file = 0;
        int number = 0;
        for (std::vector<IrBlock>::size_type b = 0; b < function.blocks.size(); ++b) {
            out += "  b" + decimal(static_cast<long>(b)) + ":\n";
            for (const IrInst& inst : function.blocks[b]) {
                if (inst.line != number || inst.file != file) out += "    ; line " + decimal(inst.line) + " of file " + decimal(inst.file) + "\n";
                file = inst.file;
                number = inst.line;
                out += line(inst);
            }
        }
    }
    return out;
}

}
