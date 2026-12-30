// vm6747 - run C6000 assembly as c90 and cpp11 emit it for -arch tms6747:
//   vm6747 [-t] [-m megabytes] file.s|directory [more ...] [-- args]
// The files are assembled together, the C library is provided natively, and the exit status is main's return or exit's argument; -t traces every instruction.

#include "Asm.h"
#include "Cpu.h"
#include "DebugVm.h"
#include "Runtime.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

// A directory named on the command line stands for every .s file in it, in
// name order - how RStudio hands over a program of several sources: one
// directory, one .s per source, nothing linked.
static bool isDirectory(const std::string &path) {
#ifdef _WIN32
    DWORD a = GetFileAttributesA(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
#else
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
#endif
}
// The assembly in a directory: .s as the compilers write it, .asm as cl6x does.
static bool isAssembly(const std::string &n) {
    return (n.size() > 2 && n.compare(n.size() - 2, 2, ".s") == 0) ||
           (n.size() > 4 && n.compare(n.size() - 4, 4, ".asm") == 0);
}
static std::vector<std::string> assemblyIn(const std::string &dir) {
    std::vector<std::string> names;
#ifdef _WIN32
    WIN32_FIND_DATAA f;
    HANDLE h = FindFirstFileA((dir + "\\*").c_str(), &f);
    if (h != INVALID_HANDLE_VALUE) {
        do { if (isAssembly(f.cFileName)) names.push_back(f.cFileName); } while (FindNextFileA(h, &f));
        FindClose(h);
    }
#else
    if (DIR *d = opendir(dir.c_str())) {
        while (struct dirent *e = readdir(d)) if (isAssembly(e->d_name)) names.push_back(e->d_name);
        closedir(d);
    }
#endif
    std::sort(names.begin(), names.end());
    std::vector<std::string> out;
    for (const std::string &n : names) {
        if (n.find(' ') != std::string::npos) continue;      // macOS "name 2.s" duplicates
        out.push_back(dir + (dir.empty() || dir.back() == '/' || dir.back() == '\\' ? "" : "/") + n);
    }
    return out;
}

int main(int argc, char **argv) {
#ifdef _WIN32
    // The program's output byte for byte, as on Linux and TI's simulator: text mode wrote CRLF on Windows (T6).
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);
#endif
    std::vector<std::string> files, args;
    bool trace = false;
    bool counts = false;
    bool profile = false;
    bool debug = false;
    Layout layout;
    bool rest = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (rest) { args.push_back(a); continue; }
        if (a == "--") { rest = true; continue; }
        if (a == "-t") { trace = true; continue; }
        if (a == "-c") { counts = true; continue; }
        if (a == "-p") { profile = true; continue; }
        if (a == "--debug") { debug = true; continue; }
        if (a == "-m" && i + 1 < argc) { layout.memoryBytes = static_cast<uint32_t>(std::atoi(argv[++i])) << 20; continue; }
        if (a == "-h" || a == "--help") {
            std::printf("usage: vm6747 [-t] [-c] [-p] [--debug] [-m megabytes] file.s ... [-- args]\n"
                        "  -c  on exit, a line on stderr: the cycles from main, as TI's simulator\n"
                        "      counts them (cycle.CPU: no memory stalls), and the packets and\n"
                        "      native library calls among them\n"
                        "  -p  on exit, the cycles from main charged to each function, and\n"
                        "      native library calls by name: PROFILE lines on stderr\n"
                        "  --debug  a debugger session on stdin and stdout, in gdb's words: break FILE:LINE,\n"
                        "      run, next, step, finish, continue, backtrace, print $A4, quit (src/Debug.h)\n");
            return 0;
        }
        if (a == "--version") {
            // as every program of the toolchain answers it: its name, its number and what it is, then the copyright.
            // 1.14 (2026-12-24): cl6x's MPY2 and ROTL, to run its SPLOOP listings (tests/sploop.ps1).
            // 1.15 (2026-12-28, Setup 1.10.49; GRIDE1's work, made there on 1.13 without a number, joined to 1.14): the
            // stack's size is given to the program as __TI_STACK_SIZE, the name a linker gives it (Shalimar 2.0's runtime
            // asks for it), from one heap end; std::set_terminate and get_terminate, the program's handler run first.
            // And errno is 0 when first asked for, where its word was a freed block's (tests\shalimar\all\input.shl).
            // 1.16 (2026-12-30): a stack that runs under its floor is said to be a stack overflow (tests\stack.ps1); strtof,
            // strtold, strtoll, strtoull, strtoimax and strtoumax (tests\strto.ps1); main's argc and argv are set after the
            // static constructors (tests\args.ps1).
            std::printf("vm6747 1.16 - TMS320C6000 emulator, runs assembly\n\xc2\xa9" "2026 G. R. Akhtar\n");
            return 0;
        }
        if (isDirectory(a)) {
            std::vector<std::string> inside = assemblyIn(a);
            if (inside.empty()) { std::fprintf(stderr, "vm6747: no .s or .asm files in %s\n", a.c_str()); return 2; }
            for (const std::string &f : inside) files.push_back(f);
            continue;
        }
        files.push_back(a);
    }
    if (files.empty()) { std::fprintf(stderr, "vm6747: no input\n"); return 2; }

    // the heap ends before the interrupt controller's registers where a large -m would run it into them
    const uint32_t heapEnd = layout.memoryBytes / 2 < C6747Devices::IntcBase ? layout.memoryBytes / 2 : C6747Devices::IntcBase;
    // the stack is what lies above the heap: its size under the name a linker gives it, which a run-time may ask for
    layout.prelude = Runtime::prelude() + "\t.global __TI_STACK_SIZE\n__TI_STACK_SIZE\t.set " + std::to_string(layout.memoryBytes - heapEnd) + "\n";

    Program prog;
    std::string error;
    if (!assemble(files, layout, Runtime::names(), prog, error)) {
        std::fprintf(stderr, "vm6747: %s\n", error.c_str());
        return 1;
    }
    std::map<std::string, uint32_t>::const_iterator m = prog.symbols.find("main");
    if (m == prog.symbols.end()) { std::fprintf(stderr, "vm6747: no main\n"); return 1; }

    Runtime rt;
    Cpu cpu(prog, rt);

    // The stack at the top of memory, argv just below it, the heap above the
    // program. B3 is where main returns to: the exit stub.
    uint32_t top = layout.memoryBytes - 16;
    std::vector<uint32_t> argPtrs;
    std::vector<std::string> all;
    all.push_back(files[0]);
    for (const std::string &a : args) all.push_back(a);
    for (const std::string &s : all) {
        top -= static_cast<uint32_t>(s.size()) + 1;
        cpu.writeBytes(top, s.c_str(), static_cast<uint32_t>(s.size()) + 1);
        argPtrs.push_back(top);
    }
    top &= ~7u;
    top -= 4 * (static_cast<uint32_t>(argPtrs.size()) + 1);
    top &= ~7u;
    uint32_t argvAt = top;
    for (size_t i = 0; i < argPtrs.size(); i++) cpu.store32(argvAt + 4 * static_cast<uint32_t>(i), argPtrs[i]);
    cpu.store32(argvAt + 4 * static_cast<uint32_t>(argPtrs.size()), 0);
    top -= 16;
    cpu.setReg(Cpu::B15, top);
    cpu.setReg(Cpu::A15, 0);
    cpu.setReg(Cpu::B3, 0xFC);
    rt.setHeap(prog.dataEnd, heapEnd);
    // the stack's floor: above Timer0's registers where they lie inside it (the default 32 MB: 0x01C20080, 3.9 MB under
    // the top), else the heap's end - a stack that runs under it is a stack overflow (the gate of 1.10.50)
    const uint32_t devicesEnd = C6747Devices::Timer0Base + C6747Devices::TimerSize;
    cpu.setStack(heapEnd, devicesEnd > heapEnd && devicesEnd < layout.memoryBytes ? devicesEnd : heapEnd);

    // Dynamic initialisation before main: every .init_array entry, in order.
    for (size_t i = 0; i < prog.initArray.size(); i++)
        for (uint32_t a = prog.initArray[i].first; a < prog.initArray[i].first + prog.initArray[i].second; a += 4) {
            uint32_t fn = cpu.load32(a);
            if (fn != 0) cpu.callback(fn, 0, 0);
        }
    // main's argc and argv: after the static constructors, whose calls set A4 and B4 and leave them as they end (the
    // gate of 1.10.50: a C++ program with a global object read its arguments from what its last constructor left)
    cpu.setReg(Cpu::A4, static_cast<uint32_t>(argPtrs.size()));
    cpu.setReg(Cpu::B4, argvAt);
    // From main, as TI's simulator counts once the load has run to main; through the atexit
    // handlers, which run before its C$$EXIT.
    const uint64_t cycle0 = cpu.cycle(), packets0 = cpu.packets(), natives0 = cpu.nativeCalls();
    if (profile) cpu.startProfile();
    int status = debug ? debugRun(cpu, prog, rt, m->second, files[0]) : cpu.run(m->second, trace);
    if (debug) return status & 0xff;
    rt.runAtExit(cpu);
    status = cpu.exitCode();
    if (profile) {
        std::fflush(stdout);
        const uint64_t total = cpu.cycle() - cycle0;
        std::fprintf(stderr, "PROFILE %14s %6s %12s %10s  %s\n", "cycles", "%", "packets", "entries", "function");
        for (const Cpu::ProfileRow &r : cpu.profile())
            std::fprintf(stderr, "PROFILE %14llu %6.2f %12llu %10llu  %s%s\n",
                         static_cast<unsigned long long>(r.cycles), total ? 100.0 * r.cycles / total : 0.0,
                         static_cast<unsigned long long>(r.packets), static_cast<unsigned long long>(r.entries),
                         r.native ? "[native] " : "", r.name.c_str());
    }
    if (counts) {
        std::fflush(stdout);
        std::fprintf(stderr, "CYCLES count=%llu packets=%llu natives=%llu\n",
                     static_cast<unsigned long long>(cpu.cycle() - cycle0),
                     static_cast<unsigned long long>(cpu.packets() - packets0),
                     static_cast<unsigned long long>(cpu.nativeCalls() - natives0));
    }
    std::fflush(stdout);
    return status & 0xff;
}
