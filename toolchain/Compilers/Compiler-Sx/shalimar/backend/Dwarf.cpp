// Dwarf.cpp - 2026-12-26 - G. R. Akhtar
// DWARF 4 for gdb and lldb. A scalar is a base type; an array is a pointer to the structure that the runtime
// keeps it in, named as the program names the type.
// ISO C++14.
#include "Debug.h"
#include "Text.h"

#include <algorithm>
#include <cstdint>

namespace shalimar {

const DwarfForm kElfDwarf = {".debug_abbrev,\"\",@progbits", ".debug_info,\"\",@progbits", ".debug_line,\"\",@progbits", ".L", "", 6};
const DwarfForm kMachODwarf = {"__DWARF,__debug_abbrev,regular,debug", "__DWARF,__debug_info,regular,debug", nullptr, "L", "_", 29};

namespace {

enum Tag { Parameter = 0x05, Member = 0x0d, Pointer = 0x0f, Unit = 0x11, Structure = 0x13, Base = 0x24, Subprogram = 0x2e, Variable = 0x34 };
enum Attribute { Location = 0x02, Name = 0x03, ByteSize = 0x0b, StatementList = 0x10, LowPc = 0x11, HighPc = 0x12, Language = 0x13,
                 Folder = 0x1b, Producer = 0x25, MemberLocation = 0x38, DeclaredFile = 0x3a, DeclaredLine = 0x3b, Encoding = 0x3e,
                 External = 0x3f, FrameBase = 0x40, TypeOf = 0x49 };
enum Form { Address = 0x01, Data4 = 0x06, String = 0x08, Data1 = 0x0b, Reference = 0x13, Offset = 0x17, Expression = 0x18, Present = 0x19 };
enum Operation { Deref = 0x06, OpAddress = 0x03, PlusConstant = 0x23, Breg0 = 0x70, FrameOffset = 0x91 };

const int kC99 = 0x0c;   // no debugger knows Shalimar, and C's expressions read an array through its structure

struct Row {
    Tag tag;
    bool hasChildren;
    int parts[18];   // attributes, each with its form, and then zeros
};

enum Abbreviation { UnitOf = 1, Answering, Silent, ParameterOf, VariableOf, GlobalOf, BaseOf, PointerOf, StructureOf, MemberOf };

const Row kRows[] = {
    {Unit, true, {Producer, String, Language, Data1, Name, String, Folder, String, LowPc, Address, HighPc, Address, StatementList, Offset}},
    {Subprogram, true, {Name, String, DeclaredFile, Data4, DeclaredLine, Data4, LowPc, Address, HighPc, Address, FrameBase, Expression, External, Present, TypeOf, Reference}},
    {Subprogram, true, {Name, String, DeclaredFile, Data4, DeclaredLine, Data4, LowPc, Address, HighPc, Address, FrameBase, Expression, External, Present}},
    {Parameter, false, {Name, String, TypeOf, Reference, Location, Expression}},
    {Variable, false, {Name, String, TypeOf, Reference, Location, Expression}},
    {Variable, false, {Name, String, TypeOf, Reference, Location, Expression, External, Present}},
    {Base, false, {Name, String, Encoding, Data1, ByteSize, Data1}},
    {Pointer, false, {ByteSize, Data1, TypeOf, Reference}},
    {Structure, true, {Name, String, ByteSize, Data1}},
    {Member, false, {Name, String, TypeOf, Reference, MemberLocation, Data1}}
};

struct Scalar {
    IrType::Scalar type;
    int            encoding;
    int            size;
};
const Scalar kScalars[] = {{IrType::Int, 0x05, 4}, {IrType::Real, 0x04, 8}, {IrType::Char, 0x08, 1}};

class Writer {
public:
    Writer(const IrModule& module, const std::vector<Placed>& functions, const DwarfForm& form)
        : module_(module), functions_(functions), form_(form) {}

    std::string run() {
        abbreviations();
        if (form_.lines) out_ += std::string("\t.section\t") + form_.lines + "\n" + local("lines") + ":\n";
        out_ += std::string("\t.section\t") + form_.information + "\n" + local("unit") + ":\n";
        line("\t.long\t" + local("unit_end") + " - " + local("unit_begin"));
        line(local("unit_begin") + ":");
        line("\t.short\t4");
        line("\t.long\t" + (form_.lines ? local("abbreviations") : "0"));
        byte(8);
        unit();
        for (const Placed& placed : functions_)
            if (!placed.function->sourceName.empty()) function(placed);
        for (const IrVariable& global : module_.globals) globalVariable(global);
        for (const Scalar& scalar : kScalars) types(scalar);
        byte(0);
        line(local("unit_end") + ":");
        return out_;
    }

private:
    const IrModule&            module_;
    const std::vector<Placed>& functions_;
    const DwarfForm&           form_;
    std::string                out_;

    void line(const std::string& text) { out_ += text + "\n"; }
    void byte(int value) { line("\t.byte\t" + decimal(value)); }
    void number(int value) { line("\t.long\t" + decimal(value)); }
    void address(const std::string& symbol) { line("\t.quad\t" + symbol); }
    std::string local(const std::string& name) const { return std::string(form_.local) + "shmd_" + name; }
    std::string begin(const Placed& placed) const { return form_.global + placed.function->name; }

    void text(const std::string& value) {
        std::string bytes;
        for (char c : value) bytes += decimal(static_cast<unsigned char>(c)) + ", ";
        line("\t.byte\t" + bytes + "0");
    }

    void expression(const std::vector<unsigned char>& bytes) {
        byte(static_cast<int>(bytes.size()));
        for (unsigned char each : bytes) byte(each);
    }

    // A signed number in groups of seven bits, the last one's sign carried on.
    static void append(std::vector<unsigned char>& bytes, std::int64_t value) {
        for (bool isMore = true; isMore;) {
            const int group = static_cast<int>(value & 0x7f);
            value >>= 7;
            isMore = !(value == 0 && !(group & 0x40)) && !(value == -1 && (group & 0x40));
            bytes.push_back(static_cast<unsigned char>(group | (isMore ? 0x80 : 0)));
        }
    }

    void abbreviations() {
        out_ += std::string("\t.section\t") + form_.abbreviations + "\n" + local("abbreviations") + ":\n";
        int code = 0;
        for (const Row& row : kRows) {
            out_ += "\t.byte\t" + decimal(++code) + ", " + decimal(row.tag) + ", " + decimal(row.hasChildren);
            for (const int* part = row.parts; *part; ++part) out_ += ", " + decimal(*part);
            out_ += ", 0, 0\n";
        }
        byte(0);
    }

    void unit() {
        byte(UnitOf);
        text("shalimar");
        byte(kC99);
        text(module_.files[0]);
        text(module_.folder);
        address(begin(functions_.front()));
        address(functions_.back().end);
        line("\t.long\t" + (form_.lines ? local("lines") : "0"));
    }

    // int is type_int0, an array of n dimensions type_int<n>, and what that points to array_int<n>.
    std::string nameOf(const char* what, const IrType& type) const {
        const IrType scalar = {type.scalar, 0};
        return local(what + scalar.spelling() + decimal(type.rank));
    }
    void typeOf(const IrType& type) { line("\t.long\t" + nameOf("type_", type) + " - " + local("unit")); }

    void function(const Placed& placed) {
        const IrFunction& function = *placed.function;
        const bool isAnswering = function.returns.scalar != IrType::None;
        byte(isAnswering ? Answering : Silent);
        text(function.sourceName);
        number(function.file + 1);
        number(function.line);
        address(begin(placed));
        address(placed.end);
        expression({static_cast<unsigned char>(Breg0 + form_.frameRegister), 0});
        if (isAnswering) typeOf(function.returns);
        for (const IrVariable& variable : function.variables) {
            byte(variable.slot < function.paramCount ? ParameterOf : VariableOf);
            text(variable.name);
            typeOf(variable.type);
            std::vector<unsigned char> where(1, FrameOffset);
            append(where, placed.slots + 8 * variable.slot);
            if (variable.isReference) where.push_back(Deref);
            expression(where);
        }
        byte(0);
    }

    // The block's own address and then the slot's offset: dsymutil drops a variable at a sum of the two.
    void globalVariable(const IrVariable& global) {
        byte(GlobalOf);
        text(global.name);
        typeOf(global.type);
        std::vector<unsigned char> offset(1, PlusConstant);
        for (int value = 8 * global.slot; ; value >>= 7) {
            offset.push_back(static_cast<unsigned char>((value & 0x7f) | (value > 0x7f ? 0x80 : 0)));
            if (value <= 0x7f) break;
        }
        byte(9 + static_cast<int>(offset.size()));
        byte(OpAddress);
        address(std::string(form_.global) + "shm_globals");
        for (unsigned char each : offset) byte(each);
    }

    int largestRank(IrType::Scalar scalar) const {
        int rank = 0;
        const auto look = [&](const IrType& type) { if (type.scalar == scalar) rank = std::max(rank, type.rank); };
        for (const IrVariable& global : module_.globals) look(global.type);
        for (const Placed& placed : functions_) {
            look(placed.function->returns);
            for (const IrVariable& variable : placed.function->variables) look(variable.type);
        }
        return rank;
    }

    void pointer(const std::string& to) {
        byte(PointerOf);
        byte(8);
        line("\t.long\t" + to + " - " + local("unit"));
    }

    void types(const Scalar& scalar) {
        const IrType single = {scalar.type, 0};
        line(nameOf("type_", single) + ":");
        byte(BaseOf);
        text(single.spelling());
        byte(scalar.encoding);
        byte(scalar.size);
        const int largest = largestRank(scalar.type);
        for (int rank = 1; rank <= largest; ++rank) {
            const IrType array = {scalar.type, rank};
            const IrType element = {scalar.type, rank - 1};
            line(nameOf("elements_", array) + ":");
            pointer(nameOf("type_", element));
            line(nameOf("array_", array) + ":");
            byte(StructureOf);
            text(array.spelling());
            byte(16);
            member("count", nameOf("type_", {IrType::Int, 0}), 0);
            member("element", nameOf("type_", {IrType::Int, 0}), 4);
            member("data", nameOf("elements_", array), 8);
            byte(0);
            line(nameOf("type_", array) + ":");
            pointer(nameOf("array_", array));
        }
    }

    void member(const char* name, const std::string& type, int offset) {
        byte(MemberOf);
        text(name);
        line("\t.long\t" + type + " - " + local("unit"));
        byte(offset);
    }
};

}

std::string gnuFiles(const IrModule& module) {
    std::string out;
    for (std::vector<std::string>::size_type i = 0; i < module.files.size(); ++i) {
        out += "\t.file\t" + decimal(static_cast<std::int64_t>(i) + 1) + " \"";
        for (char c : module.files[i]) out += (c == '"' || c == '\\' ? "\\" : "") + std::string(1, c);
        out += "\"\n";
    }
    return out;
}

std::string gnuLine(int file, int line) { return "\t.loc\t" + decimal(file + 1) + " " + decimal(line) + " 0\n"; }

std::string dwarf(const IrModule& module, const std::vector<Placed>& functions, const DwarfForm& form) {
    return Writer(module, functions, form).run();
}

}
