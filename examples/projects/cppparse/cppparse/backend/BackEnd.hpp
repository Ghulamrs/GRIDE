// BackEnd.hpp - the phases from IR to assembly, shared by the version 3 and version 6 front ends:
// local optimisation, inlining/unrolling, SSA, VM64 lowering and x86-64 code generation, each
// per function on the worker pool except inlining.
//
// Strict C++98.
#ifndef CPPPARSE_BACKEND_HPP
#define CPPPARSE_BACKEND_HPP

#include "Ir.hpp"
#include "Optimizer.hpp"
#include "X86.hpp"

#include <map>
#include <string>
#include <vector>

namespace cppparse {

struct BackEndOptions {
    int  optLevel;
    int  threads;
    bool x86;
    bool irText;    // the IR dumps (before, SSA form, after) for BackEndResult::irText; they are text only
    bool vmText;    // the VM64 lowering, which is BackEndResult::asmText and its two counts and nothing else
    // --opt-off, --opt-only: the passes that may be applied, a bit for each Optimizer::Pass (all of them without
    // a switch), and the line that says in the optimiser's log what was switched ("" without a switch). With a
    // pass switched off the back end runs on one thread, so that a run can be repeated to the letter
    unsigned    passes;
    std::string passNote;
    // --verify-ir: a checked run (Optimizer::setVerify; IrVerify.hpp), on one thread. verifyCount: faults are
    // counted, not reported (--verify-count); verifyBreak: the IR is damaged for check n (--verify-break=<n>; 11: the register check of the code
    // claims rdx for no instruction, X86Module::setRegisterCheck)
    bool        verify, verifyCount;
    int         verifyBreak;
    // --opt-limit=N: only the first N applications of passes that change something are made (Optimizer::setLimit);
    // -1: no limit. On one thread
    long        limit;
    BackEndOptions() : optLevel(0), threads(1), x86(true), irText(true), vmText(true), passes(Optimizer::allPasses()),
                       verify(false), verifyCount(false), verifyBreak(0), limit(-1) {}
};

struct BackEndResult {
    std::string irText;         // before/SSA/after dumps of every function (empty without BackEndOptions::irText)
    std::string log;            // optimisation log lines
    std::string asmText;        // VM64 listing (empty without BackEndOptions::vmText, and asmInstructions and spills 0)
    std::string x86Text;        // MASM, when x86 was requested
    std::map<std::string, std::string> symbolNames;   // x86 symbol -> readable name, for the map file
    int  irBefore, irAfter, asmInstructions, spills;
    long tLocal, tInter, tSsa, tLower;
    // --times, by millisecondsPrecise: the three optimiser phases (the SSA phase with the dump of the SSA form where
    // the IR is listed), code generation (x86-64 alone), and the listings' share of the back end: the IR's other
    // dumps, the VM64 lowering, the texts put together
    double msLocal, msInter, msSsa, msCode, msListings;
    // a checked run: its reports (when there is one the unit is not compiled: no code, no listing text) and one
    // line of what it checked and counted
    std::vector<IrVerifyReport> verifyReports;
    std::string                 verifyNote;
    // --opt-limit: the applications made that changed something, whether the limit kept one from being tried, and
    // the last one made ("<pass> in <function>: <its line of the log>")
    long        limitApplied;
    bool        limitCut;
    std::string limitLast;
    BackEndResult() : irBefore(0), irAfter(0), asmInstructions(0), spills(0), tLocal(0), tInter(0), tSsa(0), tLower(0),
                      msLocal(0), msInter(0), msSsa(0), msCode(0), msListings(0), limitApplied(0), limitCut(false) {}
};

// x86 may be 0 when no x86-64 output is wanted; its vtables, globals and names must be registered before
void runBackEnd(std::vector<IrFunction*>& functions, X86Module* x86, const BackEndOptions& opt, BackEndResult& out);

} // namespace cppparse

#endif
