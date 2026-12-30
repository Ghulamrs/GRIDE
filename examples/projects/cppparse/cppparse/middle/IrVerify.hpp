// IrVerify.hpp - the IR verifier of a checked run (--verify-ir, or CPPPARSE_VERIFY=1 in the environment).
//
// verifyIr reads one function's IR and changes nothing. It is asked after IrGen for every function, after every
// application of an optimiser pass that changed something (Optimizer::apply), on entering and leaving SSA form, and
// after the last pass. It knows three forms of the IR:
//   plain      IrGen's output and what the passes before the SSA phase make of it: every temporary is defined once
//   SSA        between toSsa and fromSsa: phis at the start of blocks
//   after SSA  behind fromSsa: a phi's result is a temporary that copies at the end of the predecessors define, so
//              it has several definitions and no single one dominates its uses
// What it checks (the numbers are those of a report):
//    1  every block ends in one terminator and holds none before it; a branch has its targets; a block operand names
//       a block; the entry block has no predecessor
//    2  a phi stands only in SSA form, at the start of its block, with one value for each predecessor that can be
//       reached (toSsa renames what the entry reaches: a block nothing reaches, which stays while simplifyCfg is
//       switched off, gives a phi no value); and, where
//       the caller says so (strictPhis), with a value for no other block. constantFold turns a condbr with a
//       constant condition into a br and leaves the phi its value for the edge that went; simplifyCfg takes such
//       values out later in the same round (row G85). So a value for a block that no longer branches to the phi's
//       block is counted, not reported, except behind simplifyCfg and, while that pass is switched on, before
//       the function leaves SSA form, where there must be none. (With simplifyCfg switched off they stay to the
//       end; fromSsa drops them, where up to release 6.1.63 it copied them in front of that block's branch
//       elsewhere: row G322)
//    3  a temporary has one definition; after SSA one with several is defined only by copies and constants in the
//       run of them that ends its blocks, and (3b) nothing in a block reads it behind the copy that redefines it there
//    4  a temporary that is used has a definition, and (plain, SSA) the definition dominates the use; a phi's value
//       is used at the end of its predecessor
//    5  the sub-operation is one the instruction knows, with its number of operands; floating operations have
//       floating operands and integer ones have none; a comparison gives bool; a conversion goes from the kind and
//       to the kind its name says; a local is loaded and stored as a value of its own kind and size
//    6  the address of a local is taken only of one marked address-taken; a promoted local is neither loaded nor
//       stored in a block that can be reached, but for a parameter's value on entry (the load toSsa puts into
//       the entry block) and for a load whose value no reachable code needs (counted: with simplifyCfg switched
//       off, licm moves such a load, and what is computed from it, out of a block nothing reaches that branches
//       into a loop; deadCode takes it away); a constructed flag is stored constants only
//    7  a function with a try region says so (hasTry); a tryend closes the innermost open region, and every block
//       is reached with the same regions open on every way (on the way into a handler: those open before its
//       trybegin); a handler's entry is reached through a trybegin only; after SSA a handler reads only temporaries
//       it computes itself or the entry computes before the first trybegin
//    8  a call of a function of the unit passes as many arguments as it has parameters, unless one of the two is
//       variadic; a virtual call is not marked nothrow
//    9  the volatile mark stands on loads and stores, and on a call or a constant whose type is volatile (IrGen
//       marks every instruction by its type), on nothing else (that a pass leaves the number of volatile loads and
//       stores alone is asked by Optimizer::apply, which knows the pass)
//   10  after the last pass: an entry of debugTemps names a local of the function (one Ssa.cpp promoted, or one
//       whose only store deadStores removed) and a temporary that is defined (the function's own verifyDebugTemps,
//       which runs just before, erases every entry whose temporary is not: that half guards it)
// Counted, not reported (they are no fault of form today, and a checked run prints the counts): a block whose
// succs or preds lists are not what its instructions say (a pass computes them when it needs them), and an
// immediate that does not fit the size of its type.
// The verifier takes the control flow from the instructions into arrays of its own and never calls computeCfg: a
// pass that reads lists another pass left would behave differently in a checked run.
//
// breakIr damages a function in the way check n must report: the hidden option --verify-break=<n>, for the suite.
//
// Strict C++98.
#ifndef CPPPARSE_IRVERIFY_HPP
#define CPPPARSE_IRVERIFY_HPP

#include "Ir.hpp"

#include <map>
#include <string>
#include <vector>

namespace cppparse {

enum IrForm { IrFormPlain, IrFormSsa, IrFormAfterSsa };

// what a checked run counts beside its reports
struct IrVerifyCounts {
    long functions;     // functions checked after IrGen
    long checks;        // calls of verifyIr
    long staleLists;    // blocks whose succs or preds were not what the instructions say when the verifier looked
    long immediates;    // immediates that do not fit the size of their type
    long stalePhiValues; // phi values for a block that no longer branches to the phi's block, where that is allowed
    long deadLoads;      // loads of a promoted local in a reachable block whose value no reachable code needs
    long ssaSkipped;    // functions whose SSA phase was skipped: a catch handler resumes the normal code
    long ssaUndone;     // functions whose SSA phase was undone: a handler would read a value computed after its setjmp
    IrVerifyCounts() : functions(0), checks(0), staleLists(0), immediates(0), stalePhiValues(0), deadLoads(0), ssaSkipped(0), ssaUndone(0) {}
};

// one report of a checked run: the pass after which the function was found broken, what is wrong, and the
// function's IR as it was when last found whole and as it is now
struct IrVerifyReport {
    std::string function, pass, message, before, after;
};

// "" when the function is well formed in the form given; else "check <n>: <what is wrong>: <where>" for the first
// fault found. unit: the functions of the unit by name, for check 8 (0: not asked). last: the check behind the last
// pass, which also asks check 10. strictPhis: a phi may have no value for a block that is no predecessor (check
// 2). tally: when given, every fault is counted there by its check's text and none ends the check (the hidden
// option --verify-count, for seeing what a new check would say of today's IR)
std::string verifyIr(const IrFunction& f, IrForm form, const std::map<std::string, IrFunction*>* unit, bool last, bool strictPhis,
                     IrVerifyCounts* counts, std::map<std::string, long>* tally = 0);

// the loads and stores of volatile objects in the function
int countVolatile(const IrFunction& f);

// damages f so that check n (1 to 9) reports it; false where f holds nothing to damage that way. unit: as verifyIr's
bool breakIr(IrFunction& f, int check, const std::map<std::string, IrFunction*>* unit);

} // namespace cppparse

#endif
