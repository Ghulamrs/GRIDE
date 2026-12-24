// White builds and runs a project under a folder named in Urdu, without a window (Setup 1.10.48, item 1). 1.10.47
// let White open a CCS project under <...>\آغاز\Proj ü with space; building and running one still went through
// CreateProcessA, whose command line the ANSI code page cannot hold, and GetModuleFileNameA, which cannot name
// GRIDE installed under such a folder. Two small projects are made there - a Windows C program (one of its sources
// itself named with a u-umlaut) and a C6747 one - and each is built as White builds a .pro, through compile.dll's
// plan run by White's own process runner (block::build), and run as White's Run runs it: the Windows program on a
// pseudo-console, captured, on pipes and on a console of its own; the C6747 one on sim6747, and Verify beside vm6747.
// Then the whole installation - this program, compile.dll and the tools beside it - is copied under the Urdu folder
// and run again from there, with TEMP, APPDATA and USERPROFILE named in Urdu too, and builds both again.
// run.cmd builds this against White's sources and runs it in a folder under %TEMP%, the tools beside it.
//   unicode-build.exe <the work folder> [keep]          the first run
//   unicode-build.exe <the work folder> installed       the run from the copy under the Urdu folder
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <windows.h>
#include "block.h"
#include "compile.h"
#include "path.h"
#include "process.h"
#include "project.h"
#include "settings.h"
#include "toolchain.h"
using namespace editor;

static int checks = 0, failed = 0;
static void check(bool ok, const std::string& what) { ++checks; if (!ok) ++failed; std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str()); std::fflush(stdout); }
static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

static std::string utf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), 0, 0, 0, 0);
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), &out[0], n, 0, 0);
    return out;
}
static void makeDirs(const std::wstring& dir) {
    for (size_t at = dir.find(L'\\', 3); ; at = dir.find(L'\\', at + 1)) {
        CreateDirectoryW(dir.substr(0, at).c_str(), 0);
        if (at == std::wstring::npos) break;
    }
}
static void put(const std::wstring& file, const std::string& bytes) {
    makeDirs(file.substr(0, file.find_last_of(L'\\')));
    FILE* out = _wfopen(file.c_str(), L"wb");
    if (!out) { std::printf("cannot write %s\n", utf8(file).c_str()); return; }
    std::fwrite(bytes.data(), 1, bytes.size(), out);
    std::fclose(out);
}
static void removeTree(const std::wstring& dir) {
    WIN32_FIND_DATAW found;
    HANDLE all = FindFirstFileW((dir + L"\\*").c_str(), &found);
    if (all != INVALID_HANDLE_VALUE) {
        do {
            const std::wstring name = found.cFileName, full = dir + L"\\" + name;
            if (name == L"." || name == L"..") continue;
            if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) removeTree(full);
            else { SetFileAttributesW(full.c_str(), FILE_ATTRIBUTE_NORMAL); DeleteFileW(full.c_str()); }
        } while (FindNextFileW(all, &found));
        FindClose(all);
    }
    RemoveDirectoryW(dir.c_str());
}
// a folder copied whole, but for the names in `leave`
static bool copyTree(const std::wstring& from, const std::wstring& to, const std::vector<std::wstring>& leave) {
    makeDirs(to);
    bool ok = true;
    WIN32_FIND_DATAW found;
    HANDLE all = FindFirstFileW((from + L"\\*").c_str(), &found);
    if (all == INVALID_HANDLE_VALUE) return false;
    do {
        const std::wstring name = found.cFileName;
        if (name == L"." || name == L"..") continue;
        bool left = false;
        for (size_t i = 0; i < leave.size(); ++i) left = left || _wcsicmp(name.c_str(), leave[i].c_str()) == 0;
        if (left) continue;
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ok = copyTree(from + L"\\" + name, to + L"\\" + name, leave) && ok;
        else ok = CopyFileW((from + L"\\" + name).c_str(), (to + L"\\" + name).c_str(), FALSE) != 0 && ok;
    } while (FindNextFileW(all, &found));
    FindClose(all);
    return ok;
}

// the two projects, in <base>\win and <base>\c6747
static void makeProjects(const std::wstring& base) {
    put(base + L"\\win\\hello.pro",
        "{\n  \"name\": \"hello\",\n  \"groups\": {\n    \"Sources\": [\"*.c\"]\n  },\n"
        "  \"build\": {\n    \"target\": \"hello\",\n    \"groups\": [\"Sources\"]\n  },\n  \"toolchain\": \"auto\"\n}\n");
    put(base + L"\\win\\main.c",
        "#include <stdio.h>\n#include \"greet.h\"\n"
        "int main(void) {\n    printf(\"hello from the Urdu folder: %d\\n\", greet(41));\n    return 0;\n}\n");
    put(base + L"\\win\\greet.h", "int greet(int n);\n");
    put(base + L"\\win\\greet \u00FC.c", "#include \"greet.h\"\nint greet(int n) { return n + 1; }\n");
    put(base + L"\\c6747\\c6747-hello.pro",
        "{\n  \"name\": \"c6747-hello\",\n  \"groups\": {\n    \"Sources\": [\"main.c\"]\n  },\n"
        "  \"build\": {\n    \"target\": \"c6747-hello\",\n    \"groups\": [\"Sources\"]\n  },\n  \"toolchain\": \"auto\",\n  \"arch\": \"tms6747\"\n}\n");
    put(base + L"\\c6747\\main.c",
        "#include <stdio.h>\nint main(void) {\n    int i, sum = 0;\n    for (i = 1; i <= 6; ++i) sum += i;\n"
        "    printf(\"c6747 says %d\\n\", sum * 2);\n    return 0;\n}\n");
}

// what a Run shows: the program on a Process, read until its output closes (compile.h's pumpProgram)
static void collect(void* into, const char* bytes, size_t size, bool) { static_cast<std::string*>(into)->append(bytes, size); }
static int pumped(Process& process, std::string& out) {
    pumpProgram(process, collect, &out);
    return process.finish();
}

// One project built as White builds a .pro (bridge.cpp's gride_build_target, the block's plan) and its program run.
static Built built(const std::string& pro, const char* arch, Configuration config, bool rebuild, const std::string& where) {
    Project project;
    std::string error;
    const bool loaded = project.load(pro, error);
    check(loaded, where + ": " + path::filename(pro) + " opens: " + error);
    std::vector<Part> parts;
    std::string why;
    check(loaded && project.targetParts(parts, why) && !parts.empty(), where + ": its parts are read: " + why);
    block::Asked asked;
    asked.project = project.file();
    asked.config = config;
    asked.arch = arch;
    asked.rebuild = rebuild;
    Built made;
    {
        BuildScope scope;
        made = block::build(asked);
    }
    const bool there = made.ok && !made.program.empty() && path::exists(made.program);
    check(there, where + ": " + arch + (config == ConfigDebug ? " Debug" : " Release") + " builds " + made.program +
                     (there ? std::string() : "\n---- what the build said:\n" + made.output + "----"));
    return made;
}

static void buildAndRun(const std::wstring& base, Configuration config, bool rebuild, const std::string& where) {
    const std::string wanted = "hello from the Urdu folder: 42";
    // ---- Windows ---------------------------------------------------------------------------------------------
    const Built win = built(utf8(base + L"\\win\\hello.pro"), "x86_64-windows", config, rebuild, where);
    if (win.ok) {
        check(has(win.program, utf8(L"\u0622\u063A\u0627\u0632")), where + ": the program is under the Urdu folder");
        {   // Run: on a pseudo-console (startProgram, Process::startInteractive)
            Process run;
            std::string out;
            const bool started = startProgram(run, win.program);
            const int status = started ? pumped(run, out) : -1;
            check(started && status == 0 && has(out, wanted), where + ": Run runs it: status " + std::to_string(status) + ", " + out);
        }
        {   // captured, as a build's steps are (runBuilt, Process::startCaptured)
            Ran ran = runBuilt(win.program);
            check(ran.ran && ran.status == 0 && has(ran.output, wanted), where + ": run captured: status " + std::to_string(ran.status) + ", " + ran.output);
        }
        const std::string line = "\"" + path::withSlashes(win.program) + "\"";
        {   // on pipes, as a debugger is started (Process::start)
            Process child;
            bool found = false;
            const bool started = child.start(line);
            const std::string before = started ? child.readUntil("42", &found, 20000) : std::string();
            child.stop();
            check(started && found && has(before, "hello from the Urdu folder"), where + ": started on pipes: " + before);
        }
        {   // on a console of its own, as cdb is started (Process::startOnConsole)
            Process child;
            bool found = false;
            const bool started = child.startOnConsole(line);
            const std::string before = started ? child.readUntil("42", &found, 20000) : std::string();
            child.stop();
            check(started && found && has(before, "hello from the Urdu folder"), where + ": started on a console of its own: " + before);
        }
    }
    // ---- the C6747 -------------------------------------------------------------------------------------------
    const Built dsp = built(utf8(base + L"\\c6747\\c6747-hello.pro"), "tms6747", config, rebuild, where);
    if (dsp.ok) {
        check(simulationMissing(dsp.program).empty() && path::exists(tiProgramOf(dsp.program)),
              where + ": the .out is beside the assembly: " + simulationMissing(dsp.program));
        Process run;
        std::string out;
        const bool started = startSimulated(run, dsp.program);
        const int status = started ? pumped(run, out) : -1;
        check(started && status == 0 && has(out, "c6747 says 42"), where + ": Run runs it on sim6747: status " + std::to_string(status) + ", " + out);
        Ran both = verifyBuilt(dsp.program, dsp.shalimar, std::vector<std::string>());
        check(both.status == 0, where + ": Verify - vm6747 and sim6747 agree: status " + std::to_string(both.status) + ", " + both.output);
    }
}

static std::wstring programDirectoryW() {
    wchar_t file[32768];
    const DWORD n = GetModuleFileNameW(0, file, 32768);
    std::wstring dir(file, n);
    return dir.substr(0, dir.find_last_of(L'\\'));
}

// This program, from the copy under the Urdu folder, with the environment's folders named in Urdu too.
static int runInstalled(const std::wstring& install, const std::wstring& work, const std::wstring& home, const std::wstring& temp) {
    std::wstring block;
    wchar_t* own = GetEnvironmentStringsW();
    static const wchar_t* const replaced[] = {L"TEMP=", L"TMP=", L"APPDATA=", L"USERPROFILE=", L"HOME=", L"HOMEDRIVE=", L"HOMEPATH="};
    for (const wchar_t* at = own; at && *at; at += wcslen(at) + 1) {
        bool out = false;
        for (size_t i = 0; i < sizeof replaced / sizeof replaced[0]; ++i) out = out || _wcsnicmp(at, replaced[i], wcslen(replaced[i])) == 0;
        if (!out) block.append(at).push_back(L'\0');
    }
    FreeEnvironmentStringsW(own);
    const std::wstring set[] = {L"TEMP=" + temp, L"TMP=" + temp, L"APPDATA=" + home + L"\\AppData\\Roaming", L"USERPROFILE=" + home,
                                L"HOME=" + home, L"HOMEDRIVE=" + home.substr(0, 2), L"HOMEPATH=" + home.substr(2)};
    for (size_t i = 0; i < sizeof set / sizeof set[0]; ++i) block.append(set[i]).push_back(L'\0');
    block.push_back(L'\0');

    const std::wstring program = install + L"\\unicode-build.exe";
    std::wstring line = L"\"" + program + L"\" \"" + work + L"\" installed";
    STARTUPINFOW startup;
    ZeroMemory(&startup, sizeof startup);
    startup.cb = sizeof startup;
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    SetHandleInformation(startup.hStdOutput, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    SetHandleInformation(startup.hStdError, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    PROCESS_INFORMATION made;
    ZeroMemory(&made, sizeof made);
    std::fflush(stdout);
    if (!CreateProcessW(program.c_str(), &line[0], 0, 0, TRUE, CREATE_UNICODE_ENVIRONMENT, &block[0], install.c_str(), &startup, &made))
        return -1;
    WaitForSingleObject(made.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(made.hProcess, &code);
    CloseHandle(made.hProcess);
    CloseHandle(made.hThread);
    return static_cast<int>(code);
}

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) { std::printf("unicode-build.exe <work folder> [keep | installed]\n"); return 2; }
    const std::wstring work = argv[1];
    const bool installed = argc >= 3 && std::wstring(argv[2]) == L"installed";
    const std::wstring urdu = work + L"\\\u0622\u063A\u0627\u0632";            // آغاز
    const std::wstring base = urdu + L"\\Proj \u00FC with space";
    const std::wstring install = urdu + L"\\GRIDE \u00FC";
    const std::wstring home = urdu + L"\\home \u00FC", temp = urdu + L"\\temp \u00FC";

    if (installed) {
        // ---- GRIDE installed under the Urdu folder: it finds itself, its tools, its block and its TEMP ---------
        const std::string where = "installed under Urdu";
        check(path::programDirectory() == path::withSlashes(utf8(programDirectoryW())) && has(path::programDirectory(), utf8(L"\u0622\u063A\u0627\u0632")),
              where + ": the program's folder is read as it is named: " + path::programDirectory());
        check(path::programFile() == path::withSlashes(utf8(programDirectoryW() + L"\\unicode-build.exe")), where + ": and the program itself: " + path::programFile());
        check(!path::besideProgram("c90.exe").empty() && !path::besideProgram("sim6747.exe").empty() && !simulatorProgram().empty(),
              where + ": the tools beside it are found: " + path::besideProgram("c90.exe"));
        check(block::problem().empty(), where + ": compile.dll is found and answers: " + block::problem());
        check(settings::installFile() == path::withSlashes(utf8(home + L"\\AppData\\Roaming\\GRIDE\\settings.json")),
              where + ": the user's settings.json is looked for under APPDATA as it is named: " + settings::installFile());
        check(settings::ccsEnabled(), where + ": the settings.json beside the program is read (\"ccs\" on, as GRIDE 1.0 ships it)");
        check(path::tempDir() == path::withSlashes(utf8(temp)) && path::isDirectory(path::tempDir()), where + ": TEMP is read as it is named: " + path::tempDir());
        check(path::homeDir() == path::withSlashes(utf8(home)), where + ": the home folder is read as it is named: " + path::homeDir());
        check(path::environment("APPDATA") == utf8(home + L"\\AppData\\Roaming"), where + ": APPDATA is read as it is named");
        buildAndRun(base, ConfigRelease, true, where);
        std::printf("%d checks, %d failed (installed under Urdu)\n", checks, failed);
        return failed ? 1 : 0;
    }

    removeTree(urdu);
    makeProjects(base);
    check(path::isDirectory(utf8(base)), "the projects' folder is there: " + utf8(base));
    buildAndRun(base, ConfigDebug, false, "from an ASCII folder");

    // ---- the installation copied under the Urdu folder, and run from there ----------------------------------------
    const std::vector<std::wstring> leave = {L"obj", L"work", L"build.log"};
    const bool copied = copyTree(programDirectoryW(), install, leave);
    check(copied, "the installation is copied under the Urdu folder: " + utf8(install));
    makeDirs(temp);
    makeDirs(home + L"\\AppData\\Roaming");
    const int child = copied ? runInstalled(install, work, home, temp) : -1;
    check(child == 0, "run from under the Urdu folder: every check of it passed (" + std::to_string(child) + ")");

    if (argc < 3 || std::wstring(argv[2]) != L"keep") removeTree(urdu);
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
