// BackEnd.h - 2026-12-23 - G. R. Akhtar
// From a module's intermediate representation to a target's assembly text, by one emitter for each target.
// ISO C++14.
#pragma once

#include "Ir.h"
#include "Target.h"

#include <string>

namespace shalimar {

// With 'isDescribed', the lines, functions and variables of the source are told to a debugger too. A module
// that the optimizer has been over is 'isOptimized': it goes to the emitter of optimized code, and is not described.
std::string emitAssembly(const IrModule& module, const Target& target, bool isDescribed, bool isOptimized);

// Whether a target has an emitter of optimized code; a module for another is not to be optimized.
bool hasFastEmitter(const Target& target);

std::string emitX64Linux(const IrModule& module, bool isDescribed);
std::string emitX64Windows(const IrModule& module, bool isDescribed);
std::string emitArm64Darwin(const IrModule& module, bool isDescribed);
std::string emitTms6747(const IrModule& module, bool isDescribed);

// Of modules the optimizer has been over.
std::string emitX64Fast(const IrModule& module, bool isWindows);
std::string emitTms6747Fast(const IrModule& module);

}
