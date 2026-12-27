// BackEnd.cpp - 2026-12-23 - G. R. Akhtar
// From a module's intermediate representation to a target's assembly text, by one emitter for each target.
// ISO C++14.
#include "BackEnd.h"
#include "Lower.h"

namespace shalimar {

bool hasFastEmitter(const Target& target) {
    return target.machine != Target::Arm64Darwin;
}

std::string emitAssembly(const IrModule& written, const Target& target, bool isDescribed, bool isOptimized) {
    const IrModule module = withStack(written, target.stack);
    if (isOptimized && target.machine == Target::Tms6747) return emitTms6747Fast(module);
    if (isOptimized) return emitX64Fast(module, target.machine == Target::X64Windows);
    switch (target.machine) {
    case Target::X64Windows:  return emitX64Windows(module, isDescribed);
    case Target::X64Linux:    return emitX64Linux(module, isDescribed);
    case Target::Arm64Darwin: return emitArm64Darwin(module, isDescribed);
    case Target::Tms6747:     return emitTms6747(module, isDescribed);
    }
    return std::string();
}

}
