// gride-plan.exe - the block's command-line front end, and the first user of compile.dll. It prints the plan
// of a build as the build log lays it out before anything runs; -steps prints every step for a script; -build
// then runs the steps, one after another, as an outlook would. The block plans; this program, like an outlook,
// runs.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../gride_compile.h"

using namespace gride::compile;

namespace {

std::wstring wide(const std::string &s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), 0, 0);
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], n);
    return w;
}

std::string narrow(const std::wstring &w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), 0, 0, 0, 0);
    std::string s(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), &s[0], n, 0, 0);
    return s;
}

// Text for the console in its own letters, whatever its code page - the log's "c90 \u2192 masm" (compile 1.24), a
// file's Urdu name; into a file or a pipe as UTF-8, as the kept log is written
void put(const std::string &text) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && h != 0 && GetConsoleMode(h, &mode)) {
        fflush(stdout);
        const std::wstring w = wide(text);
        DWORD written = 0;
        WriteConsoleW(h, w.data(), static_cast<DWORD>(w.size()), &written, 0);
        return;
    }
    fwrite(text.data(), 1, text.size(), stdout);
}

void out(const std::string &line) { put(line + "\n"); }

bool commandLines = false;      // -commands: each step's command line under its line on the screen (compile 1.24)

std::string fullPath(const std::string &path) {
    wchar_t buffer[4096];
    DWORD n = GetFullPathNameW(wide(path).c_str(), 4096, buffer, 0);
    return n ? narrow(std::wstring(buffer, n)) : path;
}

std::string now() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    char b[64];
    std::snprintf(b, sizeof b, "%02d-%02d-%04d %02d:%02d:%02d", t.wDay, t.wMonth, t.wYear, t.wHour, t.wMinute, t.wSecond);
    return b;
}

void emptyFolder(const std::string &folder) {
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW(wide(folder + "\\*").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring name = f.cFileName;
        if (name == L"." || name == L"..") continue;
        std::string path = folder + "\\" + narrow(name);
        if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { emptyFolder(path); RemoveDirectoryW(wide(path).c_str()); }
        else DeleteFileW(wide(path).c_str());
    } while (FindNextFileW(h, &f));
    FindClose(h);
}

// one step run as an outlook runs it: its own folder, the environment of this process with the step's
// additions, everything it writes read back; -1 when it could not be started
int runStep(const Step &step, std::string &output, double &seconds) {
    std::wstring environment;
    {
        std::vector<std::wstring> lines;
        wchar_t *block = GetEnvironmentStringsW();
        for (wchar_t *p = block; p && *p; p += wcslen(p) + 1) lines.push_back(p);
        FreeEnvironmentStringsW(block);
        for (size_t i = 0; i < step.environment.size(); ++i) {
            std::wstring name = wide(step.environment[i].first) + L"=";
            for (size_t k = 0; k < lines.size();)
                if (_wcsnicmp(lines[k].c_str(), name.c_str(), name.size()) == 0) lines.erase(lines.begin() + k); else ++k;
            lines.push_back(name + wide(step.environment[i].second));
        }
        for (size_t i = 0; i < lines.size(); ++i) { environment += lines[i]; environment += L'\0'; }
        environment += L'\0';
    }
    SECURITY_ATTRIBUTES sa = { sizeof sa, 0, TRUE };
    HANDLE readEnd, writeEnd;
    if (!CreatePipe(&readEnd, &writeEnd, &sa, 0)) return -1;
    SetHandleInformation(readEnd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, 0);
    STARTUPINFOW si;
    ZeroMemory(&si, sizeof si);
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = nul;
    si.hStdOutput = writeEnd;
    si.hStdError = writeEnd;
    PROCESS_INFORMATION pi;
    std::wstring line = wide(windowsCommandLine(step.program, step.argv));
    std::vector<wchar_t> buffer(line.begin(), line.end());
    buffer.push_back(L'\0');
    DWORD start = GetTickCount();
    BOOL ok = CreateProcessW(wide(step.program).c_str(), &buffer[0], 0, 0, TRUE, CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW,
                             &environment[0], wide(step.directory).c_str(), &si, &pi);
    CloseHandle(writeEnd);
    CloseHandle(nul);
    if (!ok) { CloseHandle(readEnd); output = "cannot start " + step.program; return -1; }
    char chunk[4096];
    DWORD got;
    while (ReadFile(readEnd, chunk, sizeof chunk, &got, 0) && got > 0) output.append(chunk, got);
    CloseHandle(readEnd);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    seconds = (GetTickCount() - start) / 1000.0;
    return static_cast<int>(code);
}

// **One project** - planned, printed, or built - as gride-plan has always done it; the graph's modes call it once a
// project. 0 when it planned (and built) cleanly, 1 when it did not; `ran` says whether a step ran.
int one(Workspace &workspace, const Request &request, const std::string &outlook, const std::string &mode, bool &ran) {
    ran = false;
    Plan plan = workspace.plan(request);
    if (mode == "-steps") {
        for (size_t i = 0; i < plan.problems.size(); ++i) out(plan.problems[i].severity + "\t" + plan.problems[i].text);
        for (size_t i = 0; i < plan.steps.size(); ++i) {
            const Step &s = plan.steps[i];
            char wave[16];
            std::snprintf(wave, sizeof wave, "%d", s.wave);
            out("step\t" + s.kind + "\t" + s.tool + "\t" + wave + "\t" + s.stamp + "\t" + s.directory);
            out("cmd\t" + windowsCommandLine(s.program, s.argv));
            for (size_t k = 0; k < s.environment.size(); ++k) out("env\t" + s.environment[k].first + "=" + s.environment[k].second);
            out("why\t" + s.why);
        }
        for (size_t i = 0; i < plan.files.size(); ++i) out("file\t" + plan.files[i].first);
        for (size_t i = 0; i < plan.cleans.size(); ++i) out("clean\t" + plan.cleans[i]);
        for (size_t i = 0; i < plan.cleanFiles.size(); ++i) out("cleanfile\t" + plan.cleanFiles[i]);
        if (!plan.program.empty()) out("program\t" + plan.program);
        return plan.runnable() ? 0 : 1;
    }

    BuildLog log(workspace, request, plan, outlook, now());
    if (mode != "-build") {
        std::string text = mode == "-dry" ? log.dryRun() : log.planned();
        put(text);
        return plan.runnable() ? 0 : 1;
    }

    for (size_t i = 0; i < plan.cleans.size(); ++i) emptyFolder(plan.cleans[i]);
    for (size_t i = 0; i < plan.cleanFiles.size(); ++i) DeleteFileW(wide(plan.cleanFiles[i]).c_str());
    log.showCommands(commandLines);
    std::vector<std::string> lines = log.begin();
    for (size_t i = 0; i < lines.size(); ++i) out(lines[i]);
    bool failed = !plan.runnable();
    if (!failed) {
        CreateDirectoryW(wide(plan.outputFolder).c_str(), 0);
        for (size_t i = 0; i < plan.files.size(); ++i) systemFileSystem().write(plan.files[i].first, plan.files[i].second);
        // the folders of what the steps write
        for (size_t i = 0; i < plan.steps.size(); ++i)
            for (size_t k = 0; k < plan.steps[i].outputs.size(); ++k) {
                std::string placeholder = plan.steps[i].outputs[k] + ".gride-plan";
                if (systemFileSystem().write(placeholder, "")) DeleteFileW(wide(placeholder).c_str());
            }
    }
    // a step is asked whether it is up to date just before it would run: an earlier step that ran has by then
    // rewritten what it reads
    Stamps stamps(workspace, request, plan);
    for (size_t i = 0; i < plan.steps.size() && !failed; ++i) {
        int step = static_cast<int>(i);
        if (request.action != Rebuild && stamps.upToDate(step)) {
            lines = log.upToDate(step);
            for (size_t k = 0; k < lines.size(); ++k) out(lines[k]);
            continue;
        }
        std::string output;
        double seconds = 0;
        int code = runStep(plan.steps[i], output, seconds);
        ran = true;
        stamps.ran(step, code == 0);
        lines = log.finished(step, code, output, seconds, 1);       // one step at a time: worker 1
        for (size_t k = 0; k < lines.size(); ++k) out(lines[k]);
        if (code != 0) failed = true;
    }
    stamps.save();
    lines = log.end();
    for (size_t i = 0; i < lines.size(); ++i) out(lines[i]);
    return failed ? 1 : 0;
}

// a path from the folder the projects are shown from; itself when it is not below it
std::string shownFrom(const std::string &folder, const std::string &path) {
    if (folder.empty() || path.size() <= folder.size() + 1 || _strnicmp(path.c_str(), folder.c_str(), folder.size()) != 0 ||
        (path[folder.size()] != '\\' && path[folder.size()] != '/'))
        return path;
    return path.substr(folder.size() + 1);
}

std::string folderOf(const std::string &path) {
    const size_t cut = path.find_last_of("\\/");
    return cut == std::string::npos ? std::string() : path.substr(0, cut);
}

// the deepest folder that holds every project of the graph
std::string commonFolder(const Graph &g) {
    if (g.order.empty()) return std::string();
    std::string common = folderOf(g.order[0].project);
    for (size_t i = 1; i < g.order.size(); ++i)
        while (!common.empty() && shownFrom(common, g.order[i].project) == g.order[i].project) common = folderOf(common);
    return common;
}

// **Many projects** (compile 1.22): a project and all it reaches (-references), or every project a .grws lists, in the
// graph's order - dependencies first. -order prints the order; -build builds project after project, and a project
// that failed skips every project that reaches it; the other modes print each project's text as it is alone. Each
// project is planned as a caller that builds the graph plans it (withReferences): a library that one of them writes
// is not yet there in a dry run.
int many(Workspace &workspace, const std::vector<std::string> &roots, const Request &common, bool references, const std::string &shownIn,
         const std::string &outlook, const std::string &mode) {
    const Graph g = roots.size() == 1 && references ? workspace.graph(common) : workspace.graph(roots, common);
    const std::string folder = shownIn.empty() ? commonFolder(g) : shownIn;
    bool problems = false;
    if (mode == "-order") {
        for (size_t i = 0; i < g.order.size(); ++i) {
            const GraphProject &p = g.order[i];
            char head[64];
            std::snprintf(head, sizeof head, "%d  level %d  ", static_cast<int>(i + 1), p.level);
            out(head + p.kind + "  " + p.name + "  " +
                (!p.output.empty() ? shownFrom(folder, p.output) : p.builds ? std::string("(writes nothing)") : "(not built for " + common.target + ")"));
        }
    }
    for (size_t i = 0; i < g.problems.size(); ++i) {
        out(g.problems[i].severity + "\t" + g.problems[i].text);
        if (g.problems[i].severity == "error") problems = true;
    }
    if (mode == "-order" || !g.usable()) return problems || !g.usable() ? 1 : 0;

    const int n = static_cast<int>(g.order.size());
    std::vector<int> state(g.order.size(), 0);           // 1 built, 2 failed, 3 skipped
    std::vector<std::string> blame(g.order.size());
    int succeeded = 0, failed = 0, upToDate = 0, skipped = 0, code = 0;
    for (int i = 0; i < n; ++i) {
        const GraphProject &p = g.order[i];
        char head[128];
        std::snprintf(head, sizeof head, "==== %d of %d: ", i + 1, n);
        out(head + p.name + " ====");
        // a project that reaches one that failed is not started
        for (size_t k = 0; k < p.references.size() && blame[i].empty(); ++k)
            for (int j = 0; j < i; ++j)
                if (_stricmp(g.order[j].project.c_str(), p.references[k].project.c_str()) == 0) {
                    if (state[j] == 2) blame[i] = g.order[j].name;
                    else if (state[j] == 3) blame[i] = blame[j];
                    break;
                }
        if (mode == "-build" && !blame[i].empty()) {
            out("------ Skipped: Project " + p.name + " - " + blame[i] + " failed ------");
            state[i] = 3;
            ++skipped;
            continue;
        }
        Request r = common;
        r.project = p.project;
        r.withReferences = true;
        // -references: Rebuild rebuilds the project itself and brings its references up to date
        if (references && r.action == Rebuild && _stricmp(p.project.c_str(), common.project.c_str()) != 0) r.action = Build;
        bool ran = false;
        const int one_ = one(workspace, r, outlook, mode, ran);
        state[i] = one_ == 0 ? 1 : 2;
        if (one_ != 0) { ++failed; code = 1; }
        else if (ran) ++succeeded;
        else ++upToDate;
        out("");
    }
    if (mode == "-build") {
        char line[160];
        std::snprintf(line, sizeof line, "========== Build: %d succeeded, %d failed, %d up-to-date, %d skipped ==========", succeeded, failed, upToDate, skipped);
        out(line);
    }
    return code;
}

int usage() {
    out("gride-plan " GRIDE_COMPILE_NUMBER " - prints GRIDE's build plan");
    out("");
    out("  gride-plan <project.pro> [-config Debug|Release] [-target <arch>] [-rebuild | -clean | -compile <file>]");
    out("             [-tools <folder>] [-settings <file> | -no-settings] [-outlook <name>] [-native]");
    out("             [-edits <file.json>]");
    out("             [-steps | -files | -build | -dry | -patterns]");
    out("  gride-plan <project.pro> -references | <workspace.grws>  [-config ..] [-target ..] [-rebuild | -clean]");
    out("             [-tools ..] [-settings .. | -no-settings] [-order | -steps | -build | -dry]");
    out("  -build takes -commands: each step's command line under its line, as the kept log has it");
    out("  gride-plan -compat [-tools <folder>]");
    out("");
    out("  (nothing)  the build log as it is planned before anything runs");
    out("  -steps     every step for a script: kind, tool, folder, command line, environment, files to write");
    out("  -files     the project's groups, entry by entry, with the files each pattern gave");
    out("  -build     runs the steps in order and prints the log as it is released");
    out("  -dry       the dry run: every command of a full build, each written whole, and nothing run");
    out("  -patterns  rewrites the .pro: a list of file names becomes a pattern (*.cpp, backend/*.cpp) where the");
    out("             names are every file of their kind in their folder, so the same files are given; else it stays");
    out("  -compat    no project: the tools in -tools and their libraries, held to each other by compatibility.json's");
    out("             \"interfaces\" - every interface with the level each part needs and has, then the parts that do");
    out("             not go together, each a line NOT COMPATIBLE:. Exit code 1 when a pair does not (compile 1.19),");
    out("             and when it could not be checked, each reason a line NOT CHECKED: - toolchain.json or");
    out("             compatibility.json there is not read, or the folder has no tool that says its version (1.20)");
    out("  -references  the project and every project it reaches by its \"references\", dependencies first (compile");
    out("             1.22); without it a .pro is planned alone. -rebuild rebuilds the project and brings the others");
    out("             up to date; -clean cleans it alone");
    out("  <x.grws>   a workspace: every project it lists (.pro, .pjt) and all they reach; imported ones are named");
    out("             and left out. Its folder is $(WorkspaceDir). The configuration and target are -config and -target");
    out("  -order     the order alone: one line a project - place, level, kind, name, the file it writes - and the");
    out("             graph's problems; exit code 1 for a ring or any other error. -build builds project after project,");
    out("             a failed one skipping every project that reaches it; the other modes print each project's text");
    out("             under a line ==== 3 of 6: filters ====");
    out("  -tools     where toolchain.json, compatibility.json and the tools are; default: the folder of this program.");
    out("             A file of the two that is not there or does not read is said, with its line and column, and the");
    out("             copy built into compile.dll is used in its place (1.20)");
    out("  -settings  another settings.json in place of yours: its folders, shared includes and libraries, its");
    out("             compiler and runtime choices. Its \"compilerOptions\" are what an outlook gives a project it");
    out("             makes; a build takes the .pro's own options. A file that is not there is said, and GRIDE's");
    out("             defaults stand");
    out("  -no-settings  none: GRIDE's defaults");
    out("  -edits     a CCS 3.x project (.pjt): GRIDE's own changes to it - the JSON of an \"edits\" - laid over what the");
    out("             .pjt says, in place of those the outlooks keep in .gride\\<name>.edits.json beside it (compile 1.17)");
    return 2;
}

}

int wmain(int argc, wchar_t **argv) {
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) args.push_back(narrow(argv[i]));
    if (args.size() == 1 && args[0] == "--version") {
        // GRIDE's one shape: the program's own line, the owner's; then the block's line, whose plans these are
        out("gride-plan " GRIDE_COMPILE_NUMBER " - prints GRIDE's build plan");
        out("\xC2\xA9" "2026 G. R. Akhtar");
        out(version());
        return 0;
    }
    if (std::strcmp(version(), GRIDE_COMPILE_VERSION) != 0) {
        out(std::string("compile.dll is not the one this program was built with: it says \"") + version() + "\"");
        return 3;
    }
    Request request;
    request.configuration = "Debug";
    request.target = "x86_64-windows";
    std::string tools, settings, outlook = "gride-plan", mode;
    bool noSettings = false, references = false;
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string &a = args[i];
        bool more = i + 1 < args.size();
        if (a == "-config" && more) request.configuration = args[++i];
        else if (a == "-target" && more) request.target = args[++i];
        else if (a == "-rebuild") request.action = Rebuild;
        else if (a == "-clean") request.action = Clean;
        else if (a == "-compile" && more) { request.action = CompileFile; request.file = fullPath(args[++i]); }
        else if (a == "-tools" && more) tools = fullPath(args[++i]);
        else if (a == "-settings" && more) settings = fullPath(args[++i]);
        else if (a == "-no-settings") noSettings = true;
        else if (a == "-outlook" && more) outlook = args[++i];
        else if (a == "-native") request.native = true;
        else if (a == "-references") references = true;
        else if (a == "-commands") commandLines = true;
        else if (a == "-edits" && more) {
            const std::string file = fullPath(args[++i]);
            if (!systemFileSystem().read(file, request.edits)) { out("gride-plan: cannot read " + file); return 2; }
            if (request.edits.find_first_not_of(" \t\r\n") == std::string::npos) request.edits = "{}";   // none, not the file's
        }
        else if (a == "-steps" || a == "-files" || a == "-build" || a == "-dry" || a == "-patterns" || a == "-compat" || a == "-order") mode = a;
        else if (!a.empty() && a[0] != '-' && request.project.empty()) request.project = fullPath(a);
        else return usage();
    }
    if (mode == "-compat") {
        // the installation alone: no project, no settings of the user's
        Paths installed = defaultPaths(tools, outlook);
        installed.settings.clear();
        installed.userToolchain.clear();
        Workspace beside = Workspace::load(installed, systemFileSystem(), systemEnvironment());
        std::vector<std::string> table, unchecked, apart = beside.compatibility(tools, table, unchecked);
        out(beside.describe());
        if (table.empty() && unchecked.empty()) out("no part here names an interface: nothing to hold to anything");
        for (size_t i = 0; i < table.size(); ++i) out(table[i]);
        out("");
        for (size_t i = 0; i < apart.size(); ++i) out("NOT COMPATIBLE: " + apart[i]);
        // 1.20: "compatible" is said only of what was checked - by the folder's own files, of tools that are there
        for (size_t i = 0; i < unchecked.size(); ++i) out("NOT CHECKED: " + unchecked[i]);
        if (apart.empty() && unchecked.empty()) out("compatible: every part has the level of each interface that the others need");
        return apart.empty() && unchecked.empty() ? 0 : 1;
    }
    if (request.project.empty()) return usage();
    // 1.22: a workspace, or a project with all it reaches - the graph's modes
    const size_t dot = request.project.find_last_of(".\\/");
    const bool grws = dot != std::string::npos && _stricmp(request.project.c_str() + dot, ".grws") == 0;
    if (mode == "-order" && !grws) references = true;          // the order of a project: what it reaches
    if (references && request.action == Clean && !grws) references = false;    // Clean Project: that project alone
    const bool graph = grws || references;
    if (graph && (mode == "-files" || mode == "-patterns" || request.action == CompileFile)) return usage();
    std::vector<std::string> roots(1, request.project);
    std::string shownIn;
    if (grws) {
        std::string active, problem;
        std::vector<std::string> skipped;
        if (!workspaceProjects(request.project, roots, active, skipped, problem)) { out("error\t" + problem); return 1; }
        for (size_t i = 0; i < skipped.size(); ++i) out("note\t" + skipped[i] + " is left out: an imported project - Black builds it; the block plans .pro and .pjt projects");
        shownIn = folderOf(request.project);
        if (request.workspaceFolder.empty()) request.workspaceFolder = shownIn;
        if (mode == "-order" && !active.empty()) out("note\tthe active project is " + shownFrom(shownIn, active));
        if (roots.empty()) { out("note\t" + shownFrom(folderOf(shownIn), request.project) + " lists no project the block plans"); return 0; }
    }

    Paths paths = defaultPaths(tools, outlook);
    if (!settings.empty()) paths.settings = settings;
    // a name mistyped looked like one that worked: the plan was made with the defaults and nothing said (1.16)
    if (!settings.empty() && !noSettings && !systemFileSystem().isFile(settings))
        std::fprintf(stderr, "gride-plan: -settings %s: there is no such file - GRIDE's defaults stand\n", settings.c_str());
    if (noSettings) { paths.settings.clear(); paths.userToolchain.clear(); }
    Workspace workspace = Workspace::load(paths, systemFileSystem(), systemEnvironment());

    if (mode == "-patterns") {
        // the design's 3.4, "an existing .pro that lists names": what an outlook does on a save, asked for here
        EntriesChange done = workspace.writeAsPatterns(request.project);
        out(done.note);
        return 0;
    }

    if (mode == "-files") {
        std::vector<Listed> listed = workspace.files(request.project);
        for (size_t i = 0; i < listed.size(); ++i) {
            std::string line = listed[i].group + "\t" + listed[i].entry + "\t";
            for (size_t k = 0; k < listed[i].files.size(); ++k) line += (k ? " " : "") + listed[i].files[k];
            out(line);
        }
        return 0;
    }

    if (graph) return many(workspace, roots, request, references, shownIn, outlook, mode);
    bool ran = false;
    return one(workspace, request, outlook, mode, ran);
}
