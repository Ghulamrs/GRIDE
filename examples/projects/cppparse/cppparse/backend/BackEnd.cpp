// BackEnd.cpp - IR to assembly, see BackEnd.hpp.
#include "BackEnd.hpp"
#include "Optimizer.hpp"
#include "Parallel.hpp"
#include "PathUtil.hpp"

#include <sstream>

namespace cppparse {

namespace {

struct OptJob : public ParallelJob {
    Optimizer*                              opt;
    int                                     phase;      // 0 local, 1 interprocedural, 2 SSA
    std::vector<IrFunction*>*               functions;
    std::vector<std::vector<std::string> >* logs;
    std::vector<std::string>*               ssaTexts;   // 0: the SSA form is not dumped
    virtual void run(size_t i)
    {
        IrFunction& f = *(*functions)[i];
        if (opt->stopped()) return;   // (a checked run that has a report: no pass on a unit that is not compiled)
        if (phase == 0) opt->runLocal(f, (*logs)[i]);
        else if (phase == 1) opt->runInterprocedural(f, (*logs)[i]);
        else opt->runSsa(f, (*logs)[i], ssaTexts ? &(*ssaTexts)[i] : 0);
    }
};

struct LowerJob : public ParallelJob {
    std::vector<IrFunction*>* functions;
    X86Module*                x86;
    std::vector<std::string>  vmText, x86Text, afterText;
    std::vector<LowerStats>   vmStats;
    bool                      irText, vmLowering;   // the dump after the passes; the VM64 lowering
    std::vector<double>       listingMs;            // what the two took for each function (--times)
    virtual void run(size_t i)
    {
        IrFunction& f = *(*functions)[i];
        if (irText || vmLowering) {
            const double t = millisecondsPrecise();
            if (irText) afterText[i] = printIr(f);
            if (vmLowering) vmText[i] = lowerFunction(f, vmStats[i]);
            listingMs[i] = millisecondsPrecise() - t;
        }
        if (x86) { LowerStats xs; x86Text[i] = x86->codeFor(f, xs); }
    }
};

} // namespace

void runBackEnd(std::vector<IrFunction*>& functions, X86Module* x86, const BackEndOptions& opt, BackEndResult& out)
{
    size_t n = functions.size();
    int threads = opt.threads < 1 ? 1 : opt.threads;
    if (opt.passes != Optimizer::allPasses()) threads = 1;   // (--opt-off, --opt-only: one order of work, whatever -j says)
    if (opt.verify) threads = 1;                              // (--verify-ir: the verifier holds one function at a time)
    if (opt.limit >= 0) threads = 1;                          // (--opt-limit: the applications are counted in one order)
    std::map<std::string, IrFunction*> byName;
    for (size_t i = 0; i < n; ++i) byName[functions[i]->name] = functions[i];
    std::vector<int> before(n, 0);
    std::vector<std::string> beforeText(n), ssaTexts(n);
    std::vector<std::vector<std::string> > logs(n);
    const double pBefore = millisecondsPrecise();
    for (size_t i = 0; i < n; ++i) { before[i] = functions[i]->instCount(); out.irBefore += before[i]; if (opt.irText) beforeText[i] = printIr(*functions[i]); }
    out.msListings = millisecondsPrecise() - pBefore;
    Optimizer optimizer(opt.optLevel, byName, opt.passes);
    if (opt.limit >= 0) optimizer.setLimit(opt.limit);
    if (opt.verify) {
        optimizer.setVerify(opt.verifyCount, opt.verifyBreak);
        for (size_t i = 0; i < n; ++i) optimizer.checkGenerated(*functions[i]);
    }
    if (opt.optLevel > 0 && !optimizer.stopped()) {
        OptJob oj;
        oj.opt = &optimizer; oj.functions = &functions; oj.logs = &logs; oj.ssaTexts = opt.irText ? &ssaTexts : 0;
        long t0 = millisecondsNow(); double p0 = millisecondsPrecise();
        oj.phase = 0; runParallel(oj, n, threads);
        long t1 = millisecondsNow(); double p1 = millisecondsPrecise();
        oj.phase = 1; runParallel(oj, n, 1);          // inlining reads other functions: one thread
        long t2 = millisecondsNow(); double p2 = millisecondsPrecise();
        oj.phase = 2; runParallel(oj, n, threads);
        long t3 = millisecondsNow(); double p3 = millisecondsPrecise();
        out.tLocal = t1 - t0; out.tInter = t2 - t1; out.tSsa = t3 - t2;
        out.msLocal = p1 - p0; out.msInter = p2 - p1; out.msSsa = p3 - p2;
    }
    if (opt.limit >= 0) { out.limitApplied = optimizer.applied(); out.limitCut = optimizer.cut(); out.limitLast = optimizer.lastApplied(); }
    if (opt.verify) {
        out.verifyReports = optimizer.reports();
        if (!out.verifyReports.empty()) return;   // an error of the compiler: the unit is not compiled
        const IrVerifyCounts& c = optimizer.counts();
        std::ostringstream v;
        v << c.functions << " function(s), " << c.checks << " check(s)";
        if (c.staleLists) v << "; " << c.staleLists << " time(s) a block's succs or preds were not what its instructions say";
        if (c.immediates) v << "; " << c.immediates << " immediate(s) beyond the size of their type";
        if (c.stalePhiValues) v << "; " << c.stalePhiValues << " time(s) a phi had a value for a block that no longer branches to it (simplifyCfg takes it out)";
        if (c.deadLoads) v << "; " << c.deadLoads << " time(s) a promoted local was loaded where no code that is reached needs the value";
        if (c.ssaSkipped) v << "; the SSA phase skipped in " << c.ssaSkipped << " function(s)";
        if (c.ssaUndone) v << "; the SSA phase undone in " << c.ssaUndone << " function(s)";
        const std::map<std::string, long>& tally = optimizer.tally();
        for (std::map<std::string, long>::const_iterator t = tally.begin(); t != tally.end(); ++t) v << "\n    counted " << t->second << ": " << t->first;
        out.verifyNote = v.str();
    }
    // -g: what the optimiser did decides which variables have a place (docs/design-codeview.md 5.3)
    for (size_t i = 0; i < n; ++i) functions[i]->debugOptimized = opt.optLevel > 0;
    LowerJob lj;
    lj.functions = &functions; lj.x86 = opt.x86 ? x86 : 0;
    if (lj.x86) lj.x86->setRegisterCheck(opt.verify, opt.verifyBreak == 11);   // a checked run holds the code against the register lists (item 1.4)
    lj.vmText.resize(n); lj.x86Text.resize(n); lj.afterText.resize(n); lj.vmStats.resize(n);
    lj.irText = opt.irText; lj.vmLowering = opt.vmText; lj.listingMs.resize(n, 0.0);
    long tLower = millisecondsNow(); double pLower = millisecondsPrecise();
    runParallel(lj, n, threads);
    out.tLower = millisecondsNow() - tLower; out.msCode = millisecondsPrecise() - pLower;
    // (the listings' share of that, by function; with one thread, as the version 6 path runs, the rest is the code's)
    for (size_t i = 0; i < n; ++i) { out.msListings += lj.listingMs[i]; out.msCode -= lj.listingMs[i]; }
    if (out.msCode < 0) out.msCode = 0;

    std::ostringstream irOut, logOut, asmOut;
    const double pTexts = millisecondsPrecise();
    if (opt.optLevel > 0 && !opt.passNote.empty()) logOut << opt.passNote << "\n";
    // (--opt-limit: a line only where the limit kept a pass from its work, so that a limit above the unit's count
    // leaves the log as it is without the option)
    if (out.limitCut) {
        logOut << "  passes limited (--opt-limit=" << opt.limit << "): ";
        if (out.limitApplied == 0) logOut << "no pass is applied\n";
        else logOut << "no pass is applied behind application " << out.limitApplied << ", " << out.limitLast << "\n";
    }
    for (size_t i = 0; i < n; ++i) {
        IrFunction& f = *functions[i];
        for (size_t l = 0; l < logs[i].size(); ++l) logOut << logs[i][l] << "\n";
        out.irAfter += f.instCount();
        if (opt.irText) {
            irOut << "================================================================================\n";
            if (opt.optLevel > 0) {
                irOut << "--- before optimisation (" << before[i] << " instructions) ---\n" << beforeText[i];
                if (!ssaTexts[i].empty()) irOut << "--- SSA form after the SSA passes ---\n" << ssaTexts[i];
                irOut << "--- after -O" << opt.optLevel << " (" << f.instCount() << " instructions) ---\n" << lj.afterText[i] << "\n";
            } else {
                irOut << beforeText[i] << "\n";
            }
        }
        asmOut << lj.vmText[i];
        out.asmInstructions += lj.vmStats[i].instructions;
        out.spills += lj.vmStats[i].spills;
    }
    out.irText = irOut.str();
    out.log = logOut.str();
    const double pFinish = millisecondsPrecise();
    out.msListings += pFinish - pTexts;
    if (opt.x86 && x86 && opt.verify) {
        // the register check (X86Module::setRegisterCheck): a register written that the lists do not claim is an
        // error of cppparse, as the verifier's reports; the unit is not compiled
        const std::vector<std::string>& r = x86->registerReports();
        for (size_t k = 0; k < r.size(); ++k) {
            std::vector<std::string> f;
            for (size_t p = 0; p <= r[k].size();) { size_t e = r[k].find('\t', p); if (e == std::string::npos || f.size() == 3) e = r[k].size(); f.push_back(r[k].substr(p, e - p)); p = e + 1; }
            while (f.size() < 4) f.push_back(std::string());
            IrVerifyReport v;
            v.function = f[0]; v.pass = "code generation (the register check)";
            v.message = "the code of `" + f[1] + "` writes " + f[2] + ", which writesArgReg and the clobbers do not claim";
            v.after = f[1] + "\n" + f[3];
            out.verifyReports.push_back(v);
        }
        if (!out.verifyReports.empty()) {
            if (x86->registerReportCount() > r.size()) out.verifyReports.back().message += " (" + intToString(static_cast<int>(x86->registerReportCount())) + " reports in all, the first 50 shown)";
            return;
        }
        out.verifyNote += "; the code of " + intToString(static_cast<int>(x86->registerChecks())) + " instruction(s) held against the register lists";
    }
    if (opt.x86 && x86) {
        for (size_t i = 0; i < n; ++i) x86->appendCode(lj.x86Text[i]);
        out.x86Text = x86->finish(); x86->describeSymbols(functions, out.symbolNames);
    }
    out.msCode += millisecondsPrecise() - pFinish;
    if (opt.vmText)
        out.asmText = "; cppparse lowering - target VM64 (R0-R7 integer, F0-F7 float, FP, SP)\n"
                      "; calling convention: R0-R3 / F0-F3 then stack, result R0 / F0, all registers caller-saved\n\n" + asmOut.str();
}

} // namespace cppparse
