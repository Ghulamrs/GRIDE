// block.cpp - White's way to the block, compile.dll: see block.h. The one file of White that includes the DLL's
// header, gride_compile.h; everything it hands on is White's own - a Built, a line, a path.

#include "block.h"

#include "about.h"
#include "path.h"
#include "product.h"
#include "settings.h"
#include "toolchain.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <mutex>
#include <thread>

#ifdef _WIN32

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "../../common/compile/gride_compile.h"

namespace editor {
namespace block {

namespace bc = gride::compile;

namespace {

// The DLL's own word for itself. In a function of its own, with nothing to unwind, so that a DLL that cannot be
// loaded - the delay-load helper raises a structured exception then - is caught here and nowhere else.
const char* dllVersion() {
    __try { return bc::version(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

// White keeps a path with '/' between its folders; the block's are Windows' own.
std::string native(const std::string& path) {
    std::string p = path;
    std::replace(p.begin(), p.end(), '/', '\\');
    return p;
}

bool endsWith(const std::string& s, const char* end) {
    const size_t n = std::strlen(end);
    return s.size() >= n && path::endsIn(s, end);   // in either case
}

// what a tool wrote in the machine's OEM code page, as the UTF-8 the rest of White keeps its text in
std::string fromOem(const std::string& text) {
    if (text.empty()) return text;
    const int wide = MultiByteToWideChar(CP_OEMCP, 0, text.data(), static_cast<int>(text.size()), NULL, 0);
    if (wide <= 0) return text;
    std::vector<wchar_t> w(static_cast<size_t>(wide));
    MultiByteToWideChar(CP_OEMCP, 0, text.data(), static_cast<int>(text.size()), &w[0], wide);
    const int narrow = WideCharToMultiByte(CP_UTF8, 0, &w[0], wide, NULL, 0, NULL, NULL);
    if (narrow <= 0) return text;
    std::string out(static_cast<size_t>(narrow), '\0');
    WideCharToMultiByte(CP_UTF8, 0, &w[0], wide, &out[0], narrow, NULL, NULL);
    return out;
}

std::string now() {
    std::time_t t = std::time(0);
    std::tm local;
    localtime_s(&local, &t);
    char text[32];
    std::strftime(text, sizeof text, "%d-%m-%Y %H:%M:%S", &local);
    return text;
}

// The files the block reads: toolchain.json beside GRIDE.exe, and the settings file White itself reads and
// writes - on Windows GRIDE's one settings.json in %APPDATA%\GRIDE, whose White keys the block reads first.
bc::Paths pathsNow() {
    bc::Paths paths = bc::defaultPaths(native(path::programDirectory()), "White");
    const std::string mine = settings::installFile();
    if (!mine.empty()) paths.settings = native(mine);
    return paths;
}

bc::Request requestOf(const Asked& asked, bc::Action action, bool nativeTools) {
    bc::Request request;
    request.project = native(asked.project);
    request.configuration = asked.config == ConfigRelease ? "Release" : "Debug";
    request.target = asked.arch;
    request.action = action;
    request.native = nativeTools;
    if (action == bc::CompileFile) request.file = native(asked.file);
    return request;
}

std::string outlook() { return std::string("White ") + about::version(); }

bool copyFile(const std::string& from, const std::string& to) {
    std::FILE* in = path::open(from, "rb");
    if (!in) return false;
    std::FILE* out = path::open(to, "wb");
    if (!out) { std::fclose(in); return false; }
    char bytes[65536];
    bool ok = true;
    for (size_t n; (n = std::fread(bytes, 1, sizeof bytes, in)) > 0;)
        if (std::fwrite(bytes, 1, n, out) != n) { ok = false; break; }
    std::fclose(in);
    return std::fclose(out) == 0 && ok;
}

// **What White runs on the C6747 is the build's assembly** (R5): vm6747 takes a folder of .s files, <name>.vm,
// and sim6747 the <name>.out beside it - that pair is what Run, Emulate, Verify and Debug are handed, and
// toolchain.h's tiProgramOf finds the one from the other. The block writes its assembly among the objects, in
// obj\<Config>\C6747, and the .out in out\<Config>\C6747; so the assembly a build made is gathered, as copies,
// in <name>.vm beside the .out. Empty when a file could not be copied.
std::string gatherAssembly(const bc::Plan& plan, const std::string& project) {
    std::string stem = plan.program;
    const size_t dot = stem.find_last_of('.'), slash = stem.find_last_of("\\/");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) stem.resize(dot);
    if (stem.empty()) {
        std::string name = path::filename(project);
        const size_t end = name.find_last_of('.');
        if (end != std::string::npos) name.resize(end);
        stem = plan.outputFolder + "\\" + name;
    }
    const std::string folder = stem + ".vm";
    path::removeTree(folder);
    if (!path::makeDirectories(folder)) return std::string();
    for (size_t i = 0; i < plan.steps.size(); ++i) {
        if (plan.steps[i].kind != "compile") continue;
        for (size_t o = 0; o < plan.steps[i].outputs.size(); ++o) {
            const std::string& made = plan.steps[i].outputs[o];
            if (!endsWith(made, ".s") && !endsWith(made, ".asm")) continue;
            if (!copyFile(made, folder + "\\" + path::filename(path::withSlashes(made)))) return std::string();
        }
    }
    return folder;
}

struct Said {
    Built* result;
    LineSink sink;
    void* context;
    void line(const std::string& text) const {
        result->output += text + "\n";
        if (sink) sink(context, text);
    }
    void lines(const std::vector<std::string>& all) const {
        for (size_t i = 0; i < all.size(); ++i) line(all[i]);
    }
};

struct Failure {
    int step;
    std::string output;
    Failure() : step(-1) {}
};

// The steps wave by wave: within a wave, buildJobs() at a time; each asked whether it is up to date when its
// wave begins - the wave before has by then rewritten what it reads - and read back in the plan's order, so the
// console and the log are what one tool after another gave. The first step to fail stops the rest: those
// running end, no more start.
bool runSteps(const bc::Plan& plan, bc::BuildLog& log, bc::Stamps& stamps, const Said& said, Failure& failure) {
    const unsigned epoch = buildEpoch();
    const size_t n = plan.steps.size();
    for (size_t at = 0; at < n;) {
        size_t end = at;
        while (end < n && plan.steps[end].wave == plan.steps[at].wave) ++end;
        const size_t count = end - at;

        std::vector<char> needed(count), done(count, 0), started(count, 0);
        std::vector<std::string> wrote(count);
        std::vector<int> code(count, 0);
        std::vector<double> seconds(count, 0.0);
        std::vector<int> lane(count, 0);           // which thread of the pool ran it: 1, 2, 3 ... ("1> " in the console)
        size_t toRun = 0;
        for (size_t k = 0; k < count; ++k) {
            needed[k] = stamps.upToDate(static_cast<int>(at + k)) ? 0 : 1;
            if (needed[k]) ++toRun;
        }

        std::atomic<size_t> next(0);
        std::atomic<bool> stop(false);
        std::mutex held;
        std::condition_variable ended;
        auto work = [&](int worker) {
            for (size_t k; (k = next.fetch_add(1)) < count;) {
                std::string out;
                int rc = 0;
                double took = 0.0;
                const bool run = needed[k] && !stop.load();
                if (run) {
                    const bc::Step& step = plan.steps[at + k];
                    const std::chrono::steady_clock::time_point began = std::chrono::steady_clock::now();
                    rc = runStep(bc::windowsCommandLine(step.program, step.argv), step.directory, step.environment,
                                 epoch, out);
                    took = std::chrono::duration<double>(std::chrono::steady_clock::now() - began).count();
                }
                std::lock_guard<std::mutex> lock(held);
                wrote[k] = out; code[k] = rc; seconds[k] = took; lane[k] = worker; started[k] = run ? 1 : 0; done[k] = 1;
                ended.notify_all();
            }
        };
        std::vector<std::thread> pool;
        for (size_t t = 0; t < (std::min<size_t>)(toRun, buildJobs()); ++t) pool.emplace_back(work, static_cast<int>(t + 1));
        if (pool.empty()) work(1);      // nothing to run: every step of the wave marked as it stands

        bool failed = false;
        for (size_t k = 0; k < count && !failed; ++k) {
            {
                std::unique_lock<std::mutex> lock(held);
                ended.wait(lock, [&] { return done[k] != 0; });
            }
            const int index = static_cast<int>(at + k);
            const bc::Step& step = plan.steps[at + k];
            if (!needed[k]) { said.lines(log.upToDate(index)); continue; }
            if (!started[k]) { failed = true; break; }
            if (code[k] == kStoppedStatus) { failed = true; stop.store(true); break; }
            std::string text = step.encoding == "utf-8" ? wrote[k] : fromOem(wrote[k]);
            if (code[k] < 0) text += step.tool + " could not be run: " + step.program + "\n";
            stamps.ran(index, code[k] == 0);
            said.lines(log.finished(index, code[k], text, seconds[k], lane[k]));
            if (code[k] != 0) {
                failed = true;
                stop.store(true);
                failure.step = index;
                failure.output = text;
                // half an object would look up to date
                for (size_t o = 0; o < step.outputs.size(); ++o) path::remove(step.outputs[o]);
            }
        }
        for (size_t t = 0; t < pool.size(); ++t) pool[t].join();
        if (failed || buildCancelled()) return false;
        at = end;
    }
    return true;
}

// What White's question of the native tools looks for in a failed build's text (compile.cpp, ownToolFailed):
// the words its own planner says when one of the project's own tools, and not a compiler, refused.
std::string ownToolWords(const bc::Step& step, bool emulated) {
    if (step.kind == "assemble") return "the assembler failed\n";
    if (step.kind == "link") return emulated ? "lnk6x did not link it\n" : "the link failed\n";
    return std::string();
}

Built buildOnce(const Asked& asked, bool nativeTools, LineSink sink, void* context, bool& asksNative,
                bool& ownTool, std::string& failedText) {
    Built result;
    const Said said = {&result, sink, context};
    asksNative = false;
    ownTool = false;

    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const bc::Request request = requestOf(asked, !asked.file.empty() ? bc::CompileFile : asked.rebuild ? bc::Rebuild : bc::Build,
                                          nativeTools);
    const bc::Plan plan = workspace.plan(request);
    bc::BuildLog log(workspace, request, plan, outlook(), now());
    // The console shows each step's line and what its tool wrote; a step that fails shows its command, and the
    // kept log (Build > Show build log) holds every command whole.
    log.showCommands(false);
    asksNative = plan.asksNative;

    if (!plan.runnable()) {
        said.lines(log.begin());
        said.lines(log.end(0));
        for (size_t i = 0; i < plan.problems.size(); ++i) {
            if (plan.problems[i].severity != "error") continue;
            result.diag.present = !plan.problems[i].file.empty();
            result.diag.file = path::withSlashes(plan.problems[i].file);
            result.diag.message = plan.problems[i].text;
            break;
        }
        return result;
    }
    if (plan.steps.empty()) {
        said.lines(log.begin());
        said.line("nothing to build");
        return result;
    }

    for (size_t i = 0; i < plan.cleans.size(); ++i) {
        if (!path::isDirectory(plan.cleans[i])) continue;
        path::removeTree(plan.cleans[i]);
        said.line("Deleted " + plan.cleans[i]);
    }
    // the project's own files in a folder another project shares (compile 1.27): the folder stays
    for (size_t i = 0; i < plan.cleanFiles.size(); ++i) {
        if (!path::exists(plan.cleanFiles[i]) || path::isDirectory(plan.cleanFiles[i])) continue;
        if (path::remove(plan.cleanFiles[i])) said.line("Deleted " + plan.cleanFiles[i]);
    }

    const std::chrono::steady_clock::time_point began = std::chrono::steady_clock::now();
    // a folder that cannot be made: the first tool to write there says so
    if (!plan.outputFolder.empty()) path::makeDirectories(plan.outputFolder);
    if (!plan.objectFolder.empty()) path::makeDirectories(plan.objectFolder);
    for (size_t i = 0; i < plan.files.size(); ++i) bc::systemFileSystem().write(plan.files[i].first, plan.files[i].second);

    said.lines(log.begin());
    bc::Stamps stamps(workspace, request, plan);
    Failure failure;
    bool ok = runSteps(plan, log, stamps, said, failure);
    stamps.save();
    if (buildCancelled()) return result;
    said.lines(log.end(std::chrono::duration<double>(std::chrono::steady_clock::now() - began).count()));

    const bool emulated = isEmulated(asked.arch);
    for (size_t i = 0; i < plan.steps.size(); ++i)
        if (plan.steps[i].tool == "shalimar" || plan.steps[i].tool == "sx") result.shalimar = true;

    if (!ok && failure.step >= 0) {
        const bc::Step& step = plan.steps[static_cast<size_t>(failure.step)];
        // **An Emulate stands on the assembly** (R5): asked for before this build, it runs the .s files on vm6747
        // and needs no .out, so a refusal of asm6x or lnk6x does not stand in its way - as before the block.
        if (emulated && asked.emulating && step.kind != "compile") {
            said.line("[no .out: " + step.tool + " did not make it - Emulate on vm6747 runs the assembly]");
            ok = true;
        } else {
            result.diag = parseDiagnostic(failure.output, step.inputs.empty() ? std::string() : path::withSlashes(step.inputs[0]));
            ownTool = !ownToolWords(step, emulated).empty();
            failedText = ownToolWords(step, emulated) + failure.output;
        }
    }
    if (!ok) return result;

    if (emulated) {
        const std::string folder = gatherAssembly(plan, asked.project);
        if (folder.empty()) {
            said.line("the build's assembly could not be gathered beside " + plan.program + " - Run and Emulate need it there");
            return result;
        }
        result.program = path::withSlashes(folder);
    } else {
        result.program = path::withSlashes(plan.program);
    }
    result.ok = true;
    return result;
}

}

const std::string& problem() {
    // found once; a pointer, never freed: this image is built without the guards of function-local statics
    static std::string* found = 0;
    if (found) return *found;
    std::string why;
    const std::string dll = native(path::join(path::programDirectory(), "compile.dll"));
    if (!path::exists(dll)) {
        why = "compile.dll is not beside GRIDE.exe (" + dll + ")";
    } else {
        const char* theirs = dllVersion();
        if (!theirs)
            why = "compile.dll could not be loaded";
        else if (std::string(theirs) != GRIDE_COMPILE_VERSION)
            why = "compile.dll is not the one this GRIDE.exe was built with: it says \"" + std::string(theirs) +
                  "\", and \"" GRIDE_COMPILE_VERSION "\" is wanted";
    }
    found = new std::string(why);
    return *found;
}

const char* expected() { return GRIDE_COMPILE_VERSION; }

// The build, and - when one of the project's own tools refused it, the plan says the native tools could stand in
// and the user says yes - the build again with them: White's question, asked as its own planner asks it.
Built build(const Asked& asked, LineSink sink, void* context) {
    bool asksNative = false, ownTool = false;
    std::string failedText;
    Built first = buildOnce(asked, false, sink, context, asksNative, ownTool, failedText);
    if (first.ok || buildCancelled() || !asksNative || !ownTool) return first;

    const Said said = {&first, sink, context};
    std::string question;
    if (!nativeFallbackWanted(false, first.diag.present, asked.arch, failedText, question)) {
        if (!question.empty()) said.line(question);
        return first;
    }
    std::string unasked;
    if (!askNativeQuestion(question, unasked)) {
        if (!unasked.empty()) said.line(unasked);
        return first;
    }
    std::string ours, theirs;
    nativeNames(asked.arch, ours, theirs);
    said.line("building again with " + theirs + " in place of the project's " + ours + ", as asked");
    Built second = buildOnce(asked, true, sink, context, asksNative, ownTool, failedText);
    second.output = first.output + second.output;
    const std::string mark = second.ok ? "[built with " + theirs + ", not " + std::string(product::kName) + "'s " + ours + "]"
                                       : "[not built: " + theirs + " failed as well]";
    second.output += mark + "\n";
    if (sink) sink(context, mark);
    return second;
}

bool compilerOptions(std::vector<OptionRow>& rows, std::vector<std::string>& tabs, std::map<std::string, std::string>& aliases) {
    if (!problem().empty()) return false;
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const std::vector<bc::CompilerOption> given = workspace.compilerOptions(tabs, aliases);
    for (size_t i = 0; i < given.size(); ++i) {
        OptionRow r;
        r.id = given[i].id; r.tab = given[i].tab; r.label = given[i].label; r.hint = given[i].hint; r.control = given[i].control;
        r.choices = given[i].choices;
        r.debugDefault = given[i].debugDefault;
        r.releaseDefault = given[i].releaseDefault;
        rows.push_back(r);
    }
    return true;
}

std::map<std::string, std::string> userNames() {
    if (!problem().empty()) return std::map<std::string, std::string>();
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    return workspace.userNames();
}

std::string ccsEditsFile(const std::string& folder) {
    if (!problem().empty()) return native(path::join(folder, ".gride/edits.json"));
    return bc::ccsEditsFile(native(folder));
}

bool readCcsEdits(const std::string& folder, const std::string& name, const std::string& kind, std::string& edits, std::string& problem_) {
    edits.clear();
    problem_.clear();
    if (!problem().empty()) { problem_ = problem() + " - GRIDE's changes to the CCS project cannot be read, CCS's own values stand"; return false; }
    return bc::readCcsEdits(native(folder), name, kind, edits, problem_);
}

bool writeCcsEdits(const std::string& folder, const std::string& name, const std::string& kind, const std::string& edits,
                   std::string& said, std::string& problem_) {
    said.clear();
    problem_.clear();
    if (!problem().empty()) { problem_ = problem() + " - GRIDE's changes to the CCS project cannot be written"; return false; }
    return bc::writeCcsEdits(native(folder), name, kind, edits, said, problem_);
}

std::string cppFileOf(const std::vector<std::string>& files) {
    if (!problem().empty()) return std::string();
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    return workspace.cppFileOf(files);
}

std::string dryRun(const Asked& asked) {
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const bc::Request request = requestOf(asked, bc::Build, false);
    const bc::Plan plan = workspace.plan(request);
    bc::BuildLog log(workspace, request, plan, outlook(), now());
    return log.dryRun();
}

std::string logFile(const Asked& asked) {
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const bc::Request request = requestOf(asked, bc::Build, false);
    const bc::Plan plan = workspace.plan(request);
    bc::BuildLog log(workspace, request, plan, outlook(), now());
    return log.file();
}

bool outputs(const Asked& asked, std::string& program, std::string& objectFolder) {
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const bc::Plan plan = workspace.plan(requestOf(asked, bc::Build, false));
    program = plan.program;
    objectFolder = plan.objectFolder;
    return !program.empty() || !objectFolder.empty();
}

std::vector<std::string> clean(const Asked& asked) {
    std::vector<std::string> removed;
    bc::Workspace workspace = bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment());
    const bc::Plan plan = workspace.plan(requestOf(asked, bc::Clean, false));
    for (size_t i = 0; i < plan.cleans.size(); ++i) {
        if (!path::isDirectory(plan.cleans[i])) continue;
        path::removeTree(plan.cleans[i]);
        removed.push_back(plan.cleans[i]);
    }
    for (size_t i = 0; i < plan.cleanFiles.size(); ++i) {
        if (!path::exists(plan.cleanFiles[i]) || path::isDirectory(plan.cleanFiles[i])) continue;
        if (path::remove(plan.cleanFiles[i])) removed.push_back(plan.cleanFiles[i]);
    }
    return removed;
}

// ---- a project's files by pattern ----

namespace {

bc::ProjectEntries heldOf(const Entries& held) {
    bc::ProjectEntries e;
    for (size_t g = 0; g < held.groups.size(); ++g) {
        bc::FileGroup made;
        made.name = held.groups[g];
        if (g < held.entries.size()) made.entries = held.entries[g];
        e.groups.push_back(made);
    }
    e.exclude = held.exclude;
    return e;
}

void answerOf(const bc::EntriesChange& c, Entries& answer) {
    answer = Entries();
    for (size_t g = 0; g < c.entries.groups.size(); ++g) {
        answer.groups.push_back(c.entries.groups[g].name);
        answer.entries.push_back(c.entries.groups[g].entries);
    }
    answer.exclude = c.entries.exclude;
    answer.changed = c.changed;
    answer.note = c.note;
}

bc::Workspace loaded() { return bc::Workspace::load(pathsNow(), bc::systemFileSystem(), bc::systemEnvironment()); }

}

bool files(const std::string& project, const Entries& held, std::vector<std::vector<std::string> >& ofGroups) {
    ofGroups.clear();
    if (!problem().empty()) return false;
    const std::vector<bc::Listed> listed = loaded().files(native(project), heldOf(held));
    ofGroups.resize(held.groups.size());
    for (size_t i = 0; i < listed.size(); ++i)
        for (size_t g = 0; g < held.groups.size(); ++g)
            if (held.groups[g] == listed[i].group) {
                ofGroups[g].insert(ofGroups[g].end(), listed[i].files.begin(), listed[i].files.end());
                break;
            }
    return true;
}

bool withFile(const std::string& project, const Entries& held, const std::string& group, const std::string& file, Entries& answer) {
    if (!problem().empty()) return false;
    answerOf(loaded().withFile(native(project), heldOf(held), group, native(file)), answer);
    return true;
}

bool withoutFile(const std::string& project, const Entries& held, const std::string& file, Entries& answer) {
    if (!problem().empty()) return false;
    answerOf(loaded().withoutFile(native(project), heldOf(held), native(file)), answer);
    return true;
}

bool renamed(const std::string& project, const Entries& held, const std::string& from, const std::string& to, Entries& answer) {
    if (!problem().empty()) return false;
    answerOf(loaded().renamed(native(project), heldOf(held), native(from), native(to)), answer);
    return true;
}

bool asPatterns(const std::string& project, const Entries& held, Entries& answer) {
    if (!problem().empty()) return false;
    answerOf(loaded().asPatterns(native(project), heldOf(held)), answer);
    return true;
}

}
}

#else   // compile.dll is Windows': elsewhere White plans every build itself

namespace editor {
namespace block {

const std::string& problem() {
    static const std::string* said = new std::string("compile.dll is for Windows");
    return *said;
}
const char* expected() { return ""; }
Built build(const Asked&, LineSink, void*) { return Built(); }
std::string dryRun(const Asked&) { return std::string(); }
std::string logFile(const Asked&) { return std::string(); }
bool outputs(const Asked&, std::string&, std::string&) { return false; }
std::vector<std::string> clean(const Asked&) { return std::vector<std::string>(); }
bool files(const std::string&, const Entries&, std::vector<std::vector<std::string> >&) { return false; }
bool withFile(const std::string&, const Entries&, const std::string&, const std::string&, Entries&) { return false; }
bool withoutFile(const std::string&, const Entries&, const std::string&, Entries&) { return false; }
bool renamed(const std::string&, const Entries&, const std::string&, const std::string&, Entries&) { return false; }
bool asPatterns(const std::string&, const Entries&, Entries&) { return false; }
std::string ccsEditsFile(const std::string& folder) { return path::join(folder, ".gride/edits.json"); }
bool readCcsEdits(const std::string&, const std::string&, const std::string&, std::string& edits, std::string& problem) {
    edits.clear(); problem = "compile.dll is for Windows - GRIDE's changes to the CCS project cannot be read"; return false;
}
bool writeCcsEdits(const std::string&, const std::string&, const std::string&, const std::string&, std::string& said, std::string& problem) {
    said.clear(); problem = "compile.dll is for Windows - GRIDE's changes to the CCS project cannot be written"; return false;
}

}
}

#endif
