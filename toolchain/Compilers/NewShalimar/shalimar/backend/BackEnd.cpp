// BackEnd.cpp - 2026-12-23 - G. R. Akhtar
// From a module's intermediate representation to a target's assembly text, by one emitter for each target.
// ISO C++14.
#include "BackEnd.h"
#include "Lower.h"

namespace shalimar {

std::string emitAssembly(const IrModule& written, const Target& target, bool isDescribed) {
    const IrModule module = withStack(written, target.stack);
    switch (target.machine) {
    case Target::X64Windows:  return emitX64Windows(module, isDescribed);
    case Target::X64Linux:    return emitX64Linux(module, isDescribed);
    case Target::Arm64Darwin: return emitArm64Darwin(module, isDescribed);
    case Target::Tms6747:     return emitTms6747(module, isDescribed);
    }
    return std::string();
}

}
