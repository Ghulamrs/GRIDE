#pragma once

// **The pass manager** (the design's sections 3.2 and 3.3): the -O1 and -O2 lists in order, the gates (a function over
// the size caps gets the linear passes only, as GCC's param limits do), the verifier after each pass on request,
// --dump-ir after a pass or all, --opt-time's per-pass times. The scheme of GCC's passes.def and LLVM's PassBuilder,
// much reduced.
//
// A pass of another folder (loop\, the generators) joins without editing this file: a static RegisterPass in its own
// .cpp names the stage it runs in and the lowest level.

#include "Ir.h"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

struct Program;
class Target;

namespace ir {

class TargetInfo;

struct PassContext {
    Module &module;
    const TargetInfo &target;
    int level;                 // 1 or 2
    bool linearOnly = false;   // the function is over the size caps: only passes linear in its size run
};

using FunctionPassFn = bool (*)(Function &, PassContext &);     // whether it changed anything
using ModulePassFn = bool (*)(Module &, PassContext &);

// Where a registered pass runs (section 3.2's order):
//   Scalar  after the first simplification (2-5)
//   Loop    after loop form, LICM and induction variables (6-7): full unroll, runtime unroll
//   Vector  after the loop passes (9): the vectoriser, widening
//   Late    after switch lowering and the last clean-up (10), before out of SSA
enum class Stage : std::uint8_t { Scalar, Loop, Vector, Late };

struct RegisterPass {
    RegisterPass(const char *name, Stage stage, int minLevel, FunctionPassFn fn, int order = 0);
};

struct PipelineOptions {
    int level = 1;
    bool verifyEach = false;           // the verifier after every pass (test builds; --ir-verify)
    std::string dumpAfter;             // --dump-ir=<pass>, "build" or "all"
    std::ostream *dump = nullptr;      // where dumps and reports go
    bool time = false;                 // --opt-time
    bool lowerOutOfSsa = false;        // finish with out of SSA (a lowering asks for it)
    std::size_t capInsts = 20000;      // over either cap a function gets the linear passes only
    std::size_t capBlocks = 5000;
};

class Pipeline {
public:
    Pipeline(const PipelineOptions &options, const TargetInfo &target);
    ~Pipeline();
    // The level's passes over every function of m. False, with the fault in *why, when the verifier finds one.
    bool run(Module &m, std::string *why);
    // --opt-time: each pass's total time and how often it changed something.
    void report(std::ostream &os) const;
    // The passes in the order they run (for --dump-ir's names).
    std::vector<std::string> names() const;

private:
    struct Entry;
    struct Stat;
    PipelineOptions opts_;
    const TargetInfo &target_;
    std::vector<Entry> list_;
    std::vector<Stat> stats_;
    bool runFunctionPass(std::size_t k, Function &f, PassContext &cx, std::string *why);
    bool check(Function &f, const char *after, std::string *why);
    void dumpIf(const char *after, const Function &f);
};

// ---- the whole step, as the driver takes it ----------------------------------------------------------------------
struct OptimizerOptions {
    int level = 1;
    bool debug = false;                // -g: every function declined at first
    bool verifyEach = false;
    std::string dumpAfter;
    bool time = false;
    // the generator's description (Backend::irTarget); null: defaultTargetInfo
    const TargetInfo *target = nullptr;
};

// Builds the unit's IR, verifies it and runs the level's pipeline; diag gets dumps, timings and any fault. The
// module is returned for a lowering (null on a fault the verifier found, which is said on diag).
std::unique_ptr<Module> optimizeUnit(const ::Program &program, const ::Target &target, const std::string &backend,
                                     const OptimizerOptions &options, std::ostream &diag);

} // namespace ir
