// Foreign.h - 2026-12-25 - G. R. Akhtar
// Compiles the bridges, and the C and C++ sources that --with names, with the target's own compilers.
// ISO C++14.
#pragma once

#include "Bridge.h"
#include "Toolchain.h"
#include "WorkFolder.h"

#include <string>
#include <vector>

namespace shalimar {

// Whether each function is what the program says it is; nothing is assembled. The reason goes to standard error.
bool checkForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges);

// The same, and 'assemblies' gets the file that holds each bridge's assembly, in 'work'.
bool translateForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges, std::vector<std::string>& assemblies);

// Adds to 'objects' one for each bridge, and each of 'libraries': a source as the object made of it.
// What is made is written in 'work', and lasts as long as it does.
bool compileForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges,
                    const std::vector<std::string>& libraries, std::vector<std::string>& objects);

}
