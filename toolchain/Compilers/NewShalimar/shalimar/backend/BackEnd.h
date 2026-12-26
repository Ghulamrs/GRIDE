// BackEnd.h - 2026-12-23 - G. R. Akhtar
// From a module's intermediate representation to a target's assembly text, by one emitter for each target.
// ISO C++14.
#pragma once

#include "Ir.h"
#include "Target.h"

#include <string>

namespace shalimar {

// With 'isDescribed', the lines, functions and variables of the source are told to a debugger too.
std::string emitAssembly(const IrModule& module, const Target& target, bool isDescribed);

std::string emitX64Linux(const IrModule& module, bool isDescribed);
std::string emitX64Windows(const IrModule& module, bool isDescribed);
std::string emitArm64Darwin(const IrModule& module, bool isDescribed);
std::string emitTms6747(const IrModule& module, bool isDescribed);

}
