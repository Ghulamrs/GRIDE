// CodeView.cpp - 2026-12-26 - G. R. Akhtar
// CodeView for Visual Studio, cdb and GRIDE's debugger, as segments for masm to carry: the symbols, with their
// numbers from cvinfo.h, and the types that have no number of their own. An array is as Dwarf.cpp has it.
// ISO C++14.
#include "Debug.h"
#include "Text.h"
#include "Tools.h"

#include <algorithm>
#include <cstdint>
#include <map>

namespace shalimar {

namespace {

enum Symbol { End = 0x0006, FrameOf = 0x1012, ObjectName = 0x1101, Alias = 0x1108, GlobalData = 0x110d, Procedure = 0x1110,
              RegisterRelative = 0x1111, Compiler = 0x113c };
enum Leaf { PointerTo = 0x1002, ProcedureType = 0x1008, Arguments = 0x1201, Fields = 0x1203, StructureType = 0x1505, MemberOf = 0x150d };

const int kSymbols = 0xf1;
const int kSignature = 4;
const int kAmd64 = 0xd0;
const int kRbp = 334;
const int kFromRbp = 2 << 14 | 2 << 16;   // where the frame's record says that variables and parameters are found
const int kFirstType = 0x1000;
const int kPointer64 = 0x0c | 8 << 13;    // the kind and the size, as a pointer's record gives them
const int kReference = 1 << 5;

std::string bytesOf(const std::vector<int>& bytes) {
    std::string out;
    for (std::vector<int>::size_type i = 0; i < bytes.size(); ++i) out += (i % 16 == 0 ? (i ? "\n\tDB\t" : "\tDB\t") : ", ") + decimal(bytes[i]);
    return out + "\n";
}

// The type records, numbered in the order made.
class Types {
public:
    int of(const IrType& type) {
        if (type.rank == 0) return type.scalar == IrType::Int ? 0x74 : type.scalar == IrType::Real ? 0x41 : type.scalar == IrType::Char ? 0x20 : 0x03;
        const std::string name = type.spelling();
        const std::map<std::string, int>::const_iterator known = arrays_.find(name);
        if (known != arrays_.end()) return known->second;

        const int data = pointer(of({type.scalar, type.rank - 1}), 0);
        std::vector<int> fields;
        field(fields, "count", 0x74, 0);
        field(fields, "element", 0x74, 4);
        field(fields, "data", data, 8);
        const int list = record(Fields, fields);
        std::vector<int> body;
        append(body, 3, 2);
        append(body, 0, 2);
        append(body, list, 4);
        append(body, 0, 8);
        append(body, 16, 2);
        append(body, name);
        const int structure = record(StructureType, body);
        named_.emplace_back(name, structure);
        return arrays_[name] = pointer(structure, 0);
    }

    int reference(const IrType& type) { return pointer(of(type), kReference); }

    int procedure(const IrFunction& function) {
        std::vector<int> taken;
        int count = 0;
        for (const IrVariable& variable : function.variables) {
            if (variable.slot >= function.paramCount) continue;
            append(taken, variable.isReference ? reference(variable.type) : of(variable.type), 4);
            ++count;
        }
        const int answer = of(function.returns);
        std::vector<int> list;
        append(list, count, 4);
        list.insert(list.end(), taken.begin(), taken.end());
        const int arguments = record(Arguments, list);
        std::vector<int> body;
        append(body, answer, 4);
        append(body, 0, 2);
        append(body, count, 2);
        append(body, arguments, 4);
        return record(ProcedureType, body);
    }

    const std::vector<std::pair<std::string, int>>& named() const { return named_; }

    std::string text() const {
        std::string out = "\n.debug$T\tSEGMENT\n\tALIGN\t4\n\tDD\t" + decimal(kSignature) + "\n";
        for (const std::vector<int>& each : records_) out += bytesOf(each);
        return out + ".debug$T\tENDS\n";
    }

private:
    std::vector<std::vector<int>>            records_;
    std::map<std::string, int>               arrays_;
    std::map<std::pair<int, int>, int>       pointers_;
    std::vector<std::pair<std::string, int>> named_;

    static void append(std::vector<int>& bytes, std::int64_t value, int size) {
        for (int i = 0; i < size; ++i) bytes.push_back(static_cast<int>(value >> (8 * i) & 0xff));
    }
    static void append(std::vector<int>& bytes, const std::string& text) {
        for (char c : text) bytes.push_back(static_cast<unsigned char>(c));
        bytes.push_back(0);
    }
    // Each byte of padding says how many are left.
    static void pad(std::vector<int>& bytes) {
        while (bytes.size() % 4) bytes.push_back(0xf0 + 4 - static_cast<int>(bytes.size() % 4));
    }

    static void field(std::vector<int>& bytes, const char* name, int type, int offset) {
        append(bytes, MemberOf, 2);
        append(bytes, 3, 2);
        append(bytes, type, 4);
        append(bytes, offset, 2);
        append(bytes, name);
        pad(bytes);
    }

    int record(Leaf leaf, const std::vector<int>& body) {
        std::vector<int> bytes;
        append(bytes, 0, 2);
        append(bytes, leaf, 2);
        bytes.insert(bytes.end(), body.begin(), body.end());
        pad(bytes);
        const int length = static_cast<int>(bytes.size()) - 2;
        bytes[0] = length & 0xff;
        bytes[1] = length >> 8;
        records_.push_back(bytes);
        return kFirstType + static_cast<int>(records_.size()) - 1;
    }

    int pointer(int to, int mode) {
        if (to < kFirstType && mode == 0) return 0x600 | to;
        const std::pair<int, int> key(to, mode);
        const std::map<std::pair<int, int>, int>::const_iterator known = pointers_.find(key);
        if (known != pointers_.end()) return known->second;
        std::vector<int> body;
        append(body, to, 4);
        append(body, kPointer64 | mode, 4);
        return pointers_[key] = record(PointerTo, body);
    }
};

// One group of symbol records. Each is measured as it is made; the addresses in it are masm's to fill in.
class Records {
public:
    void begin(Symbol kind) {
        body_.clear();
        size_ = 0;
        number(kind, 2);
    }
    void number(std::int64_t value, int size) { field(size == 1 ? "DB" : size == 2 ? "DW" : "DD", decimal(value), size); }
    void difference(const std::string& to, const std::string& from) { field("DD", to + "-" + from, 4); }
    void place(const std::string& symbol, int offset) {
        field("DD", "SECTIONREL " + symbol + "+" + decimal(offset), 4);
        field("DW", "SECTION " + symbol, 2);
    }
    void text(const std::string& value) {
        std::vector<int> bytes;
        for (char c : value) bytes.push_back(static_cast<unsigned char>(c));
        bytes.push_back(0);
        body_ += bytesOf(bytes);
        size_ += static_cast<int>(bytes.size());
    }
    void end() {
        while ((size_ + 2) % 4) number(0, 1);
        out_ += "\tDW\t" + decimal(size_) + "\n" + body_;
        total_ += size_ + 2;
    }

    // Empty for a group of none: a linker loses what follows one.
    std::string group() const {
        return total_ == 0 ? "" : "\tDD\t" + decimal(kSymbols) + ", " + decimal(total_) + "\n" + out_;
    }

private:
    std::string out_;
    std::string body_;
    int         size_ = 0;
    int         total_ = 0;

    void field(const char* directive, const std::string& value, int size) {
        body_ += std::string("\t") + directive + "\t" + value + "\n";
        size_ += size;
    }
};

std::string compiler(const std::string& source) {
    Records records;
    records.begin(ObjectName);
    records.number(0, 4);
    records.text(source + ".obj");
    records.end();
    records.begin(Compiler);
    records.number(0, 4);   // the language, C: its expressions read an array through its structure
    records.number(kAmd64, 2);
    for (int part = 0; part < 8; ++part) records.number(part % 4 == 0 ? 1 : 0, 2);
    records.text("shalimar");
    records.end();
    return records.group();
}

std::string procedure(const Placed& placed, Types& types) {
    const IrFunction& function = *placed.function;
    Records records;
    records.begin(Procedure);
    for (int link = 0; link < 3; ++link) records.number(0, 4);
    records.difference(placed.end, function.name);
    records.difference(placed.body, function.name);
    records.difference(placed.end, function.name);
    records.number(types.procedure(function), 4);
    records.place(function.name, 0);
    records.number(0, 1);
    records.text(function.sourceName.empty() ? function.name : function.sourceName);
    records.end();

    records.begin(FrameOf);
    records.number(placed.frame, 4);
    for (int unused = 0; unused < 4; ++unused) records.number(0, 4);
    records.number(0, 2);
    records.number(kFromRbp, 4);
    records.end();

    for (const IrVariable& variable : function.variables) {
        records.begin(RegisterRelative);
        records.number(placed.slots + 8 * variable.slot, 4);
        records.number(variable.isReference ? types.reference(variable.type) : types.of(variable.type), 4);
        records.number(kRbp, 2);
        records.text(variable.name);
        records.end();
    }
    records.begin(End);
    records.end();
    return records.group();
}

std::string globals(const IrModule& module, Types& types) {
    Records records;
    for (const IrVariable& global : module.globals) {
        records.begin(GlobalData);
        records.number(types.of(global.type), 4);
        records.place("shm_globals", 8 * global.slot);
        records.text(global.name);
        records.end();
    }
    for (const std::pair<std::string, int>& each : types.named()) {
        records.begin(Alias);
        records.number(each.second, 4);
        records.text(each.first);
        records.end();
    }
    return records.group();
}

}

std::string quotable(std::string name) {
    std::replace(name.begin(), name.end(), '"', '\'');
    return name;
}

std::string windowsPath(const IrModule& module, const std::string& file) {
    std::string path = quotable(isRooted(file) ? file : module.folder + "\\" + file);
    std::replace(path.begin(), path.end(), '/', '\\');
    return path;
}

std::string codeView(const IrModule& module, const std::vector<Placed>& functions) {
    Types types;
    std::string out = "\n.debug$S\tSEGMENT\n\tALIGN\t4\n\tDD\t" + decimal(kSignature) + "\n" + compiler(module.source);
    for (const Placed& placed : functions) out += procedure(placed, types);
    out += globals(module, types);   // before text(): the globals name types too
    return out + ".debug$S\tENDS\n" + types.text();
}

}
