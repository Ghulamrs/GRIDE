#pragma once

#include "../Ast.h"
#include "../Type.h"

#include <iosfwd>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Source;

namespace ir {
struct DataLayout;
struct LoweredUnit;
class TargetInfo;
}

class CodeGen : public Visitor {
public:
    ~CodeGen() override = default;
    virtual void run(const Program &program) = 0;

    virtual void setLineSource(const Source *, const std::string &) {}
    // -O0, -O1 or -O2. A backend with no optimizer ignores it.
    virtual void setOptimize(int) {}
    // The optimizer group's IR for the unit, out of SSA and allocated (optimizer/lower/Lowering.h, the contract),
    // given before run() when the IR is on at -O1/-O2. A generator that lowers the IR emits each function the unit
    // holds from it and every other function with its walker; one that does not ignores it. Null: the walker for all.
    virtual void setIr(const ir::LoweredUnit *unit) { (void)unit; }
};

enum class Segment { Code, Const, ConstRelocated, Data, Bss };

Segment segmentFor(const Global &g);

struct Abi {
    const char *const *intRegs;
    int intCount;
    const char *const *sseRegs;
    int sseCount;

    bool positional;

    int shadowBytes;

    int structReturnLimit;

    bool aggregatesByReference;

    bool variadicSseCountInAl;

    const char *scratch;
    const char *scratch32;

    bool homogeneousFloatAggregates;

    bool elfSymbolAttributes;
};

class Backend {
public:
    virtual ~Backend() = default;

    virtual const char *name() const = 0;
    virtual const Target &target() const = 0;
    virtual const Abi &abi() const = 0;

    virtual std::unique_ptr<CodeGen> codegen(std::ostream &sink) const = 0;
    virtual bool emits() const = 0;

    virtual bool emitsLineTable() const { return false; }

    // The generator's description for the optimizer group (registers, costs, legal operations: optimizer/Target.h);
    // null: the default the group keeps from the ABI (defaultTargetInfo).
    virtual std::unique_ptr<ir::TargetInfo> irTarget(const ir::DataLayout &layout) const;     // Backend.cpp

    virtual const char *const *identityMacros() const = 0;
};

std::vector<std::pair<std::string, std::string> > predefinedMacros(const Backend &b);

const Backend *findBackend(const std::string &name);
const Backend &defaultBackend();
std::string backendNames();
