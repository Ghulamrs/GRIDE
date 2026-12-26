// Build.h - 2026-12-23 - G. R. Akhtar
// From assembly text to a program, with the target's tools.
// ISO C++14.
#pragma once

#include "Bridge.h"
#include "Toolchain.h"

#include <string>
#include <vector>

namespace shalimar {

struct BuildRequest {
    std::string input;                    // the source file, which names the outputs that are not named
    std::string output;                   // may be empty
    enum Result { Assembly, Object, Program } result = Program;
    std::vector<std::string> libraries;   // objects and libraries holding the functions declared with 'uses <...> = name(...)',
                                          // or their C and C++ sources, compiled here
    std::vector<Bridge> bridges;
};

// Whether the functions of C and C++ are what the program says they are: 0, or 2 with the reason on standard error.
int check(const std::vector<Bridge>& bridges, const Toolchain& toolchain);

// 0 when what was asked for was written; 2 otherwise, the reason on standard error.
int build(const BuildRequest& request, const Toolchain& toolchain, const std::string& assembly);

}
