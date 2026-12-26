// Bridge.h - 2026-12-25 - G. R. Akhtar
// The C++ that stands between a program and the functions it declares with
// uses <...> = name(...): one source for each function, whose header is name.h.
// ISO C++14.
#pragma once

#include "Declarations.h"
#include "Source.h"

#include <string>
#include <vector>

namespace shalimar {

// A C function declared to take nothing. In C90 'int f();' leaves unsaid what f takes, and C++ cannot tell
// it from 'int f(void);'. C90 can: 'wrong' is a source that gives f an argument, and must not compile.
struct Probe {
    std::string name, place;
    std::string right, wrong;
};

struct Bridge {
    std::string folder;   // where the header is looked for
    std::string function;
    std::string text;
    std::vector<Probe> probes;
};

// What the program calls in place of a function that has a bridge.
std::string bridgeSymbol(const std::string& name);

std::vector<Bridge> writeBridges(const std::vector<ForeignFunction>& functions, const Source& source);

}
