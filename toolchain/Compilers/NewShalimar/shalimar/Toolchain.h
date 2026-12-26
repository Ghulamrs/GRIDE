// Toolchain.h - 2026-12-26 - G. R. Akhtar
// The programs that finish what the compiler begins, for one target: GRIDE's for Windows and the C6747,
// the system's own C and C++ compilers elsewhere.
// ISO C++14.
#pragma once

#include "Target.h"
#include "Tools.h"
#include "WorkFolder.h"

#include <string>
#include <vector>

namespace shalimar {

struct ToolPlaces {
    std::string compiler;   // the folder of shalimar itself
    std::string named;      // GRIDE's programs and lib/<target>/, when not beside the compiler
    std::string runtime;    // the runtime library for a system target, when not in lib/ beside the compiler
};

// What a program is given for a debugger.
struct Debugging {
    bool information = false;   // the lines, functions and variables of its sources
    bool runtime = false;       // the runtime library that stops at a line when it is told to
};

class Toolchain {
public:
    Toolchain(const Target& target, const ToolPlaces& places, const Debugging& debugging);

    const Target& target() const { return target_; }

    // C++11, or C90, to assembly; 'folder' is where the source's headers are looked for first.
    bool compile(bool isCpp, const std::string& source, const std::string& folder, const std::string& assembly) const;

    // The same, only to see whether the source can be compiled; the compiler's words are shown on demand.
    bool accepts(bool isCpp, const std::string& source, const std::string& folder, const std::string& answer, bool isShown) const;

    bool assemble(const std::string& assembly, const std::string& object) const;

    // Objects and libraries, in the order given, and the runtime after them.
    bool link(const std::vector<std::string>& objects, const std::string& output, WorkFolder& work) const;

private:
    bool isHere() const;   // a system target's tools are those of that system alone

    const Target& target_;
    ToolPlaces    places_;
    Debugging     debugging_;
    std::string   gride_;   // where GRIDE's programs are looked for

    // GRIDE's program: in its folder or its bin/, with or without .exe. Only when no folder was named may it
    // come from the PATH, where another program can have its name.
    std::string gride(const std::string& name) const;

    // The same for the assembler and the linker, each of which a variable may name by its path.
    std::string grideOr(const char* variable, const std::string& name) const;
    Command compiling(bool isCpp, const std::string& source, const std::string& folder, const std::string& assembly) const;
    Command linkingSystem(const std::vector<std::string>& objects, const std::string& output) const;
    bool gathered(const std::string& program) const;
    Command linkingWindows(const std::vector<std::string>& objects, const std::string& output) const;
    Command linkingTms6747(const std::vector<std::string>& objects, const std::string& output, const std::string& commands, const std::string& map) const;
};

}
