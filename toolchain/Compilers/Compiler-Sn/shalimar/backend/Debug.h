// Debug.h - 2026-12-26 - G. R. Akhtar
// What a debugger is told of a program: the lines, which each emitter writes among its instructions, and the
// functions and variables, which are written after them in the form that the target's debuggers read.
// ISO C++14.
#pragma once

#include "Ir.h"

#include <string>
#include <vector>

namespace shalimar {

// Whether an instruction begins another line of the source than the one before it.
class Position {
public:
    bool moves(int file, int line) {
        if (line == 0 || (file == file_ && line == line_)) return false;
        file_ = file;
        line_ = line;
        return true;
    }

private:
    int file_ = 0;
    int line_ = 0;
};

// A function as its emitter placed it. An array is the address of the runtime's ShmArray: count, element, data.
struct Placed {
    const IrFunction* function;
    std::string       end;     // a label after its last instruction
    int               slots;   // where slot 0 is, from the frame register; the others follow, eight bytes each
    int               frame;   // bytes below that register
    std::string       body;    // a label after the prologue, for CodeView
};

// The files' names and a change of line, as gas and clang take them.
std::string gnuFiles(const IrModule& module);
std::string gnuLine(int file, int line);

// How the two name the same sections and symbols, and the frame register's number.
struct DwarfForm {
    const char* abbreviations;
    const char* information;
    const char* lines;   // the line table's own start, or null where an offset of 0 is known to mean it
    const char* local;
    const char* global;
    int         frameRegister;
};
extern const DwarfForm kElfDwarf;
extern const DwarfForm kMachODwarf;

std::string dwarf(const IrModule& module, const std::vector<Placed>& functions, const DwarfForm& form);

// A file's name for masm and asm6x, whose strings cannot hold a double quote: an apostrophe stands for it.
std::string quotable(std::string name);

// A file's whole path, quotable, with Windows's own slashes.
std::string windowsPath(const IrModule& module, const std::string& file);

// For GRIDE's masm, which adds the lines from its own .FILE and .LINE.
std::string codeView(const IrModule& module, const std::vector<Placed>& functions);

}
