// Optimizer.hpp - version 3: IR optimisation passes, selected by -O level.
//
//   -O0  nothing
//   -O1  constant propagation and folding, store-to-load forwarding and copy
//        propagation, algebraic simplification and strength reduction, local
//        common-subexpression elimination, dead code and dead store
//        elimination, branch folding, unreachable block removal, block merging
//   -O2  -O1 plus loop-invariant code motion and inlining of small functions
//   -O3  -O2 plus inlining of larger functions and full unrolling of small
//        constant-trip loops
//
// Strict C++98.
#ifndef CPPPARSE_OPTIMIZER_HPP
#define CPPPARSE_OPTIMIZER_HPP

#include "Ir.hpp"
#include "IrVerify.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace cppparse {

struct LoopInfo {
    int              header;
    int              latch;      // block with the back edge to the header
    std::vector<int> blocks;     // including the header
    int              preheader;  // -1 until created
    LoopInfo() : header(-1), latch(-1), preheader(-1) {}
};

class Optimizer {
public:
    // The passes by name, for finding a faulty one (--opt-off, --opt-only): a name is the function's. Every
    // application of a pass goes through apply(), which asks whether the pass is switched on; the places where a
    // level applies a pass, and their order, are the same with and without a switch. PassSsa is the SSA phase as a
    // whole (toSsa, the passes in SSA form, fromSsa); PassSimplifyPhis and PassGvn work only inside it. IrGen's
    // own removeDeadRegions, at every level, is not a pass of the optimiser and is not switched.
    enum Pass {
        PassConstantFold, PassCopyPropagation, PassAlgebraic, PassLocalCse, PassDeadCode, PassDeadStores, PassSimplifyCfg,
        PassLicm, PassInlineCalls, PassRemoveDeadRegions, PassUnrollLoops, PassSsa, PassSimplifyPhis, PassGvn,
        PassCount
    };
    static const char* passName(int pass);                 // "constantFold", ...; "" for a number that is none
    static int         passNamed(const std::string& name); // -1: no such pass
    static unsigned    allPasses() { return (1u << PassCount) - 1u; }

    // passes: a bit for each Pass that may be applied (all of them: the compiler as it is without a switch)
    Optimizer(int level, const std::map<std::string, IrFunction*>& functions, unsigned passes = (1u << PassCount) - 1u);

    // A checked run (--verify-ir; IrVerify.hpp): the IR is verified after IrGen (checkGenerated, at every level),
    // behind every application of a pass that changed the function, on entering and leaving SSA form, at the end
    // of each phase and behind the last pass. A function that is found broken gets a report, with its IR as it was
    // when last found whole and as it is now, and no further pass is applied to it; once there is a report the
    // caller stops (stopped()) and writes no code. The verifier reads the IR and changes nothing, so a unit that
    // passes is compiled to the bytes it has without the check. A checked run works on one function at a time.
    // count: no report is made; every fault is counted by its check's text (tally()), to see what a check says of
    // today's IR. breakCheck: the first function that can be damaged in the way check n reports is, on purpose
    // (1 to 9: before the check behind IrGen; 10: before the check behind the last pass)
    void setVerify(bool count, int breakCheck) { m_verify = true; m_count = count; m_break = breakCheck; }

    // --opt-limit=N, for finding the application of a pass that makes a program go wrong (scripts\bisect.ps1). The
    // applications that change something are counted over the unit, in the order of the work (the three phases one
    // after the other, each over the functions in their order; one thread). The first N of them are made as they
    // are without the option; behind them no pass is applied to any function. Entering SSA form is an application,
    // named ssa; a function that is in the form when the limit is reached is still led out of it, which is none.
    // What an application does that it does not count (simplifyPhis moves phis to the front of their block) goes
    // with the next that is counted. With N above the unit's count the unit is compiled as without the option
    void setLimit(long limit) { m_limit = limit; }
    long applied() const { return m_applied; }             // the applications made that changed something
    bool cut() const { return m_withheld > 0; }            // the limit kept at least one application from being tried
    const std::string& lastApplied() const { return m_last; }   // "<pass> in <function>: <its line of the log>"
    void checkGenerated(IrFunction& f);
    bool stopped() const { return !m_reports.empty(); }
    const std::vector<IrVerifyReport>& reports() const { return m_reports; }
    const IrVerifyCounts& counts() const { return m_counts; }
    const std::map<std::string, long>& tally() const { return m_tally; }
    // ssaForm, when given, receives the IR in SSA form after the SSA passes (before phi removal)
    void run(IrFunction& f, std::vector<std::string>& log, std::string* ssaForm = 0);

    // the same work split into phases so that the local phases run in parallel across functions:
    //   runLocal          -O1 passes and loop-invariant code motion (reads only this function)
    //   runInterprocedural inlining and unrolling (reads other functions' IR: run sequentially)
    //   runSsa            SSA construction, value numbering, SSA destruction, final clean-up
    void runLocal(IrFunction& f, std::vector<std::string>& log);
    void runInterprocedural(IrFunction& f, std::vector<std::string>& log);
    void runSsa(IrFunction& f, std::vector<std::string>& log, std::string* ssaForm);

    // analyses (also used by lowering)
    static void dominators(const IrFunction& f, std::vector<int>& idom);
    static void naturalLoops(const IrFunction& f, std::vector<LoopInfo>& loops);
    static bool dominates(const std::vector<int>& idom, int a, int b);
    // the try regions no exception can enter go, with their handlers: a region without an instruction that may throw
    // inside it (an object's cleanup region, a try block around code that cannot throw), and the function's unwind
    // region (IrGen's trybegin "unwind", whose handler destroys the objects whose flag is set and rethrows) when no
    // instruction that may throw can run while a flag is set, since its handler would only rethrow; with it go the
    // flag stores nothing reads any more. Run by IrGen on every function and by the optimiser after inlining
    static int  removeDeadRegions(IrFunction& f);

private:
    int  constantFold(IrFunction& f);
    int  copyPropagation(IrFunction& f);
    int  algebraic(IrFunction& f);
    int  localCse(IrFunction& f);
    int  deadCode(IrFunction& f);
    int  deadStores(IrFunction& f);
    int  simplifyCfg(IrFunction& f);
    int  licm(IrFunction& f);
    int  inlineCalls(IrFunction& f, int maxInsts, int maxInstsInLoop);   // the second limit for calls inside a loop
    int  unrollLoops(IrFunction& f, int maxTrip, int maxBody);
    int  level1(IrFunction& f, std::vector<std::string>& log);
    bool on(Pass pass) const { return ((m_passes >> pass) & 1u) != 0; }
    // applies a pass where it is switched on: runs it and, when it changed something, adds "<line><count>" to the
    // log; returns the count (0 for a pass switched off). a, b: the two limits of inlineCalls and unrollLoops
    int  apply(Pass pass, IrFunction& f, std::vector<std::string>& log, const char* line, int a = 0, int b = 0);

    // a checked run: the form the function is in, verifyIr on it (found: a fault the caller has found itself),
    // the state a report is held against
    void enter(IrFunction& f);
    // keep: the function as it is now is what the next report is held against (not where the phase ends there)
    bool check(IrFunction& f, const std::string& pass, bool last, const std::string& found, bool strictPhis = false, bool keep = true);
    bool failed(const IrFunction& f) const { return m_failed.count(&f) != 0; }
    // --opt-limit: is the limit reached; one more application that changed something
    bool limited() const { return m_limit >= 0 && m_applied >= m_limit; }
    void countApplied(const char* pass, const IrFunction& f, const std::string& line);

    int                                        m_level;
    unsigned                                   m_passes;
    const std::map<std::string, IrFunction*>&  m_functions;
    int                                        m_inlined;
    bool                                       m_verify, m_count;
    int                                        m_break;
    bool                                       m_broken;      // the damage of m_break is done
    IrForm                                     m_form;
    IrFunction                                 m_before;      // the function a phase works on, as it was when last found whole
    bool                                       m_haveBefore;
    std::vector<IrVerifyReport>                m_reports;
    IrVerifyCounts                             m_counts;
    std::map<std::string, long>                m_tally;
    std::set<const IrFunction*>                m_failed;
    long                                       m_limit;       // --opt-limit (-1: none)
    long                                       m_applied, m_withheld;
    std::string                                m_last;
};

} // namespace cppparse

#endif
