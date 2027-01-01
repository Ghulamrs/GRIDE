#include "Pipeline.h"

#include "Build.h"
#include "Target.h"
#include "scalar/Passes.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ostream>

namespace ir {

namespace {

struct Registered {
    const char *name;
    Stage stage;
    int minLevel;
    FunctionPassFn fn;
    int order;
};

std::vector<Registered> &registry() {
    static std::vector<Registered> r;
    return r;
}

} // namespace

RegisterPass::RegisterPass(const char *name, Stage stage, int minLevel, FunctionPassFn fn, int order) {
    registry().push_back(Registered{ name, stage, minLevel, fn, order });
}

struct Pipeline::Entry {
    std::string name;
    int minLevel;
    FunctionPassFn fn;          // one of fn and mod
    ModulePassFn mod;
    bool linear;                // runs on a function over the caps too
};

struct Pipeline::Stat {
    double ms = 0;
    long runs = 0;
    long changed = 0;
};

Pipeline::Pipeline(const PipelineOptions &options, const TargetInfo &target) : opts_(options), target_(target) {
    auto fn = [this](const char *name, int minLevel, FunctionPassFn f, bool linear) {
        if (opts_.level >= minLevel) list_.push_back(Entry{ name, minLevel, f, nullptr, linear });
    };
    auto mod = [this](const char *name, int minLevel, ModulePassFn m) {
        if (opts_.level >= minLevel) list_.push_back(Entry{ name, minLevel, nullptr, m, false });
    };
    auto stage = [this](Stage s) {
        std::vector<Registered> here;
        for (const Registered &r : registry())
            if (r.stage == s && opts_.level >= r.minLevel) here.push_back(r);
        std::stable_sort(here.begin(), here.end(), [](const Registered &a, const Registered &b) { return a.order < b.order; });
        for (const Registered &r : here) list_.push_back(Entry{ r.name, r.minLevel, r.fn, nullptr, false });
    };
    // section 3.2: the -O1 list in order (1, the build, comes before); 3.3: what -O2 adds
    fn("objects", 1, splitObjects, true);
    fn("simplify", 1, simplify, true);                   // 2
    fn("sccp", 1, sccp, true);
    fn("cfg", 1, simplifyCfg, true);                     // 3
    mod("inline", 1, inlineCalls);                       // 4 (-O2: the larger threshold)
    fn("objects", 1, splitObjects, true);
    fn("tailrec", 2, tailRecursion, true);
    fn("recurse", 2, inlineItself, false);
    // (2-3 again on a caller that took a call: the inliner runs them on it itself)
    fn("cse", 1, earlyCse, true);                        // 5
    stage(Stage::Scalar);                                // what other threads add to the scalar passes
    fn("gvn", 2, gvn, true);                             // loads known at joins, before a loop carries its own round
    stage(Stage::Loop);                                  // 6-8
    fn("objects", 2, splitObjects, true);                // what an unrolled loop reads at known places
    fn("gvn", 2, gvn, true);
    fn("jumps", 2, jumpThreading, true);
    stage(Stage::Vector);                                // 9
    fn("simplify", 1, simplify, true);                   // 10
    fn("switch", 1, lowerSwitches, true);
    fn("dce", 1, dce, true);
    fn("cfg", 1, simplifyCfg, true);
    stage(Stage::Late);                                  // 11
    stats_.resize(list_.size());
}

Pipeline::~Pipeline() {}

std::vector<std::string> Pipeline::names() const {
    std::vector<std::string> out;
    for (const Entry &e : list_) out.push_back(e.name);
    return out;
}

void Pipeline::dumpIf(const char *after, const Function &f) {
    if (opts_.dump == nullptr || opts_.dumpAfter.empty()) return;
    if (opts_.dumpAfter != "all" && opts_.dumpAfter != after) return;
    *opts_.dump << "; after " << after << "\n";
    print(*opts_.dump, f);
}

bool Pipeline::check(Function &f, const char *after, std::string *why) {
    std::string fault;
    if (verify(f, &fault)) return true;
    *why = std::string("the IR is wrong after ") + after + ": " + fault;
    return false;
}

bool Pipeline::runFunctionPass(std::size_t k, Function &f, PassContext &cx, std::string *why) {
    const Entry &e = list_[k];
    if (cx.linearOnly && !e.linear) return true;
    Stat &s = stats_[k];
    bool changed;
    if (opts_.time) {
        const auto t0 = std::chrono::steady_clock::now();
        changed = e.fn(f, cx);
        s.ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    } else {
        changed = e.fn(f, cx);
    }
    s.runs++;
    if (changed) s.changed++;
    if (opts_.dumpAfter.empty() && !opts_.verifyEach) return true;
    const bool dumping = !opts_.dumpAfter.empty() && (opts_.dumpAfter == "all" || opts_.dumpAfter == e.name);
    if (dumping) f.renumber();
    if (opts_.verifyEach && !check(f, e.name.c_str(), why)) {
        if (opts_.dump != nullptr) { f.renumber(); print(*opts_.dump, f); }
        return false;
    }
    dumpIf(e.name.c_str(), f);
    return true;
}

bool Pipeline::run(Module &m, std::string *why) {
    // the passes run one function after another, a module pass where it stands in the list for all of them
    std::size_t k = 0;
    while (k < list_.size()) {
        if (list_[k].mod != nullptr) {
            PassContext cx{ m, target_, opts_.level, false };
            const auto t0 = std::chrono::steady_clock::now();
            const bool changed = list_[k].mod(m, cx);
            stats_[k].ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            stats_[k].runs++;
            if (changed) stats_[k].changed++;
            for (std::unique_ptr<Function> &f : m.functions) {
                if (opts_.verifyEach && !check(*f, list_[k].name.c_str(), why)) return false;
                if (!opts_.dumpAfter.empty() && (opts_.dumpAfter == "all" || opts_.dumpAfter == list_[k].name)) {
                    f->renumber();
                    dumpIf(list_[k].name.c_str(), *f);
                }
            }
            k++;
            continue;
        }
        std::size_t end = k;
        while (end < list_.size() && list_[end].mod == nullptr) end++;
        for (std::unique_ptr<Function> &f : m.functions) {
            PassContext cx{ m, target_, opts_.level, false };
            cx.linearOnly = f->instCount() > opts_.capInsts || f->numBlocks() > opts_.capBlocks;
            for (std::size_t j = k; j < end; j++)
                if (!runFunctionPass(j, *f, cx, why)) return false;
        }
        k = end;
    }
    return true;
}

void Pipeline::report(std::ostream &os) const {
    double all = 0;
    for (const Stat &s : stats_) all += s.ms;
    char line[160];
    for (std::size_t k = 0; k < list_.size(); k++) {
        std::snprintf(line, sizeof line, "  %-14s %9.3f ms  %5ld runs  %5ld changed\n", list_[k].name.c_str(), stats_[k].ms,
                      stats_[k].runs, stats_[k].changed);
        os << line;
    }
    std::snprintf(line, sizeof line, "  %-14s %9.3f ms\n", "passes", all);
    os << line;
}

// ---- the driver's step -------------------------------------------------------------------------------------------
std::unique_ptr<Module> optimizeUnit(const ::Program &program, const ::Target &target, const std::string &backend,
                                     const OptimizerOptions &options, std::ostream &diag) {
    const auto t0 = std::chrono::steady_clock::now();
    BuildOptions bo;
    bo.debug = options.debug;
    std::unique_ptr<Module> m = buildModule(program, target, bo);
    const auto t1 = std::chrono::steady_clock::now();
    std::unique_ptr<TargetInfo> own = options.target == nullptr ? defaultTargetInfo(backend, m->layout) : nullptr;
    const TargetInfo *ti = options.target != nullptr ? options.target : own.get();
    const bool dumpBuild = options.dumpAfter == "build" || options.dumpAfter == "all";
    for (std::unique_ptr<Function> &f : m->functions) {
        f->renumber();
        std::string fault;
        // the build checked in test builds (--ir-verify) and when it is printed; not on every compile
        if ((options.verifyEach || dumpBuild) && !verify(*f, &fault)) {
            diag << "cpp11: the IR is wrong after build: " << fault << "\n";
            print(diag, *f);
            return nullptr;
        }
        if (dumpBuild) { diag << "; after build\n"; print(diag, *f); }
    }
    if (dumpBuild)
        for (std::map<std::string, std::string>::const_iterator it = m->declined.begin(); it != m->declined.end(); ++it)
            diag << "; " << it->first << ": declined, " << it->second << "\n";
    const auto t2 = std::chrono::steady_clock::now();
    PipelineOptions po;
    po.level = options.level;
    po.verifyEach = options.verifyEach;
    po.dumpAfter = options.dumpAfter == "build" ? std::string() : options.dumpAfter;
    po.dump = &diag;
    po.time = options.time;
    Pipeline p(po, *ti);
    std::string why;
    const bool ok = p.run(*m, &why);
    const auto t3 = std::chrono::steady_clock::now();
    if (options.time) {
        auto ms = [](std::chrono::steady_clock::time_point a, std::chrono::steady_clock::time_point b) {
            return std::chrono::duration<double, std::milli>(b - a).count();
        };
        std::size_t insts = 0;
        for (const std::unique_ptr<Function> &f : m->functions) insts += f->instCount();
        char line[200];
        std::snprintf(line, sizeof line, "cpp11 --opt-time: %zu functions in the IR (%zu instructions), %zu declined; "
                      "build %.3f ms, verify %.3f ms, passes %.3f ms\n", m->functions.size(), insts, m->declined.size(),
                      ms(t0, t1), ms(t1, t2), ms(t2, t3));
        diag << line;
        p.report(diag);
    }
    if (!ok) {
        diag << "cpp11: " << why << "\n";
        return nullptr;
    }
    return m;
}

} // namespace ir
