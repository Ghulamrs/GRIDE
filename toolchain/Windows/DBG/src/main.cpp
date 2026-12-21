// =============================================================================
//  gride-dbg - GRIDE's own console debugger for x86_64-windows programs
//
//    gride-dbg [-y <symbol dir>] [--] <program> [arguments...]      (--help: the commands)
//
//  The program runs under the Win32 debug API; its PDB (GRIDE's link /DEBUG, or
//  link.exe's) is read through dbghelp. Commands come one per line on stdin and
//  are answered on stdout in cdb's words, so GRIDE's engine drives it as it
//  drives cdb (toolchain.json's session, dialect "cdb"):
//
//    bp [/1] `file:line` [if cond]   a breakpoint at every address of the line (/1: once), stopping
//                          only where cond is true (1.8); file is a name alone - the program's own sources
//                          of that name, the runtime's only where it has none (1.8) - or a path: the one
//                          source it names
//    bl                    the breakpoints, each with its condition
//    bc *                  every breakpoint cleared
//    g                     run to a breakpoint or the end
//    p  t  gu              step over a line, into a call, out of the function
//    .lastevent  ln        what stopped it, and where (file(line), module!function)
//    k  .frame N           the call stack, a frame chosen for dv and ??
//    dv [/t /V]            the frame's locals and parameters with types and values
//    ?? expr  ?? a = v     a C expression's value, an assignment (1.8: common\debug\Expr.cpp)
//    r  db <addr> L<n>     registers, memory (the address an expression too: db @rsp, db &x)
//    .step_filter "pat"    functions a step into does not stop in (module!name, *), or, for a
//                          pattern with a \ or /, code whose source file's path it matches
//    .input text           a line for the program's own input, taken at once, even
//                          while the program runs (answered with nothing)
//    .break                Break All: taken at once while g, p, t or gu runs the program
//                          on (answered by the move's stop), nothing while it is stopped
//    .printf  .echo  q
//
//  A step into stops only in a function whose source is on this machine; a
//  step out of the program's own code into code with no source runs on. The
//  program has a console of its own (a pseudo-console); what it prints is read
//  from that console's screen at every stop, and while it runs, so it comes in
//  order with the stops. A line it has not finished is told as far as it goes;
//  the rest of it comes later after the mark <<more>>, never the same text twice.
//  Values are shown as their language shows them: a Shalimar array's elements,
//  not its runtime descriptor; cpp11's vector, string and initializer_list by
//  what they hold. GRIDE_DBG_TRACE=1 traces every instruction a step takes on stderr.
//
//  An exception the program does not handle stops it at its second chance, as
//  cdb stops it; for a C++ exception the stop's line names what was thrown, and
//  its what() where that can be read - the text the object stores, read and not
//  called (a class that overrides what() shows the text its base stores). The
//  program is never made to go on past it: g, p, t or gu from there end it, its
//  exit code the exception's. gride-dbg ends it itself, so that Windows files no
//  crash report (Windows Error Reporting) for a program that is being debugged.
//
//  An optimised program (cpp11 -O1/-O2, 1.5): a local the compiler keeps in a
//  register is read from it and shown by its type; one with no place where the
//  program stopped is <optimised away>; a bp on a line whose code was all walked
//  in place of its calls says so ("line N has no code of its own") and sets none.
//
//  A step (p, t) or a step out (gu) past a throw that a frame it began in, or a
//  caller, catches stops on the first line of the catch block (1.6); a step
//  over the catch block's end goes on to where the catch continues. A step of
//  a line that loops on itself ("for (...) g++;") runs the loop and stops where
//  it leaves the line; a step that still finds no other line gives up after
//  5,000,000 instructions and says so.
//
//  Break All (1.7, the full-scale audit's D8): a ".break" line while a move runs
//  the program free - g, or the run over a call, out of a function or round a
//  one-line loop - calls DebugBreakProcess. The move stops as cdb's break-in does,
//    (pid.tid): Break instruction exception - code 80000003 (first chance) - paused
//  but shown in the program's first thread, not the thread Windows made for the
//  break, and at its first frame with source here (the step filter's rules): ln,
//  dv and ?? answer for that frame. A .break heard while the program is stopped,
//  or after the move it was meant for ended, is dropped.
//
//  Expressions and conditions (1.8, the full-scale audit's D17 and D22): ?? reads
//  C's expressions through the one evaluator the sim6747/vm6747 shell reads its
//  own with, common\debug\Expr.cpp - arithmetic, comparisons, logic, casts to
//  the basic types and to pointers, sizeof, . -> [] * & - over the frame's
//  variables, the globals, this's members, @rax ... @r15, @rip, @rsp, @rbp, @efl
//  and memory: alice.balance + 1, a == 25, sizeof(struct account), (char)x. An
//  object of the program's own type is shown as dv shows it, any other value as
//  "type value" ("int 1", "char 65('A')"); what cannot be evaluated is "Couldn't
//  resolve error: " and gdb's words for why. bp ... if cond sets a breakpoint
//  that stops only where cond, evaluated in the frame it is reached in, is true -
//  its syntax checked when it is set (a breakpoint whose condition does not parse
//  is not set), and a condition that cannot be evaluated where it is reached
//  stops the program, saying why first. db takes an expression for its address.
//  A bare bp main.c:11 binds the program's own main.c, not the runtime's
//  start\main.c too: the runtime's sources (under toolchain\Windows\RT\ or
//  TI\RTS6x\src\, installed under src\runtime\, or a path the step filter
//  names) are taken only when no other source has that name. Hit counts and data
//  breakpoints are not part of it (the mending plan's section 5).
// =============================================================================
#include <windows.h>
#include <dbghelp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <vector>
#pragma comment(lib, "dbghelp.lib")

#include "../../../../common/debug/Expr.h"

#define GRIDE_DBG_VERSION "1.8"

// the mark before the rest of a line whose start was told unfinished: GRIDE joins it to that start
#define CONTINUED "<<more>>"

// ---- the conversation with GRIDE ---------------------------------------------------------------
static HANDLE out = INVALID_HANDLE_VALUE, in = INVALID_HANDLE_VALUE;

static void say(const char* format, ...)
{
    char buffer[8192];
    va_list a;
    va_start(a, format);
    int n = vsnprintf(buffer, sizeof buffer, format, a);
    va_end(a);
    if (n < 0) return;
    if (n >= static_cast<int>(sizeof buffer)) n = static_cast<int>(sizeof buffer) - 1;
    DWORD written = 0;
    WriteFile(out, buffer, static_cast<DWORD>(n), &written, NULL);
}

static void sayLine(const std::string& s) { say("%s\n", s.c_str()); }

// GRIDE's lines, heard on a thread of their own (hearGride, below): the commands wait here for the loop
static CRITICAL_SECTION heardLock;
static HANDLE heardEvent = NULL;
static std::vector<std::string> heard;
static bool heardAll = false;

// Break All (1.7): the lines are counted as heard and as taken, so that a .break is matched with the move it came
// after - the move's line is taken before or after the .break is heard, but always queued before it; a .break heard
// with no move under way, or after the move it came after ended, finds a later move's line and is dropped
static volatile LONG heardLines = 0;    // the lines queued (under heardLock)
static volatile LONG breakAfter = -1;   // the lines queued before the last .break, or -1
static LONG takenLines = 0;             // the lines the loop has taken
static LONG moveLine = -1;              // the number of the line of the move under way (0 the first line)

static bool readLine(std::string& line)
{
    for (;;) {
        EnterCriticalSection(&heardLock);
        bool any = !heard.empty(), end = heardAll;
        if (any) { line = heard.front(); heard.erase(heard.begin()); takenLines++; }
        LeaveCriticalSection(&heardLock);
        if (any) return true;
        if (end) return false;
        WaitForSingleObject(heardEvent, INFINITE);
    }
}

static std::string trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) return std::string();
    size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

static std::string hex64(DWORD64 v)
{
    char b[32];
    snprintf(b, sizeof b, "%08lx`%08lx", static_cast<unsigned long>(v >> 32), static_cast<unsigned long>(v & 0xffffffffu));
    return b;
}

// ---- the program ---------------------------------------------------------------------------------
static HANDLE process = NULL, thread = NULL;
static DWORD pid = 0, tid = 0;
// the thread whose debug event the program waits on (ContinueDebugEvent's), which is tid's but after a Break All:
// that event is the break thread's, and tid the program's first thread, mainTid (1.7)
static DWORD eventTid = 0, mainTid = 0;
static std::map<DWORD, HANDLE> threads;
static std::string moduleName = "program";
static DWORD64 exeBase = 0;
static bool exited = false;
static DWORD exitCode = 0;
static std::string lastEvent;

// the program's console: a pseudo-console whose screen is read while attached to it
static HPCON pcon = NULL;
static HANDLE pcIn = NULL, pcOut = NULL, screen = INVALID_HANDLE_VALUE;
static bool attached = false;

static DWORD WINAPI drainConsole(LPVOID)
{
    char buffer[4096];
    DWORD got = 0;
    while (ReadFile(pcOut, buffer, sizeof buffer, &got, NULL) && got > 0) { }
    return 0;
}

static std::string utf8(const std::wstring& w)
{
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), NULL, 0, NULL, NULL);
    std::string s(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), &s[0], n, NULL, NULL);
    return s;
}

// a row of the screen from column `from` to `upTo` (-1: its end), trailing blanks dropped unless `keepBlanks`
// (an unfinished line's "Enter n: " keeps its space, which the answer is typed after)
static std::wstring screenRow(SHORT y, SHORT width, SHORT upTo, SHORT from = 0, bool keepBlanks = false)
{
    std::wstring row(static_cast<size_t>(width), L' ');
    DWORD got = 0;
    COORD at = { 0, y };
    ReadConsoleOutputCharacterW(screen, &row[0], static_cast<DWORD>(width), at, &got);
    row.resize(upTo >= 0 && upTo < width ? static_cast<size_t>(upTo) : static_cast<size_t>(got));
    row = from > 0 ? (static_cast<size_t>(from) < row.size() ? row.substr(static_cast<size_t>(from)) : std::wstring()) : row;
    if (keepBlanks) return row;
    size_t end = row.find_last_not_of(L' ');
    return end == std::wstring::npos ? std::wstring() : row.substr(0, end + 1);
}

// how far the program's output has been told: a row of its screen and a column in it (the part of an
// unfinished line already told), and where its cursor stood when last looked at while it ran
static SHORT toldRow = 0, toldColumn = 0;
static COORD lastSeen = { -1, -1 };

// the program's threads held (or let go) while its screen is emptied as it runs
static void suspendProgram(bool suspend)
{
    for (const auto& t : threads) { if (suspend) SuspendThread(t.second); else ResumeThread(t.second); }
}

// what the program printed since it was last told: the lines it finished (one whose start was told
// unfinished, by its rest after CONTINUED), then the line it has not finished - at a stop, at the end
// (told as finished), and while it runs once its cursor has stood still since the last look (a prompt
// waiting for its input). At a stop the screen is emptied, the unfinished line moved to its top; while
// it runs the screen is left as it is until half of it is used, then the program is held while it is emptied.
static void programOutput(bool end, bool running = false)
{
    if (!attached) return;
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(screen, &info)) return;
    SHORT width = info.dwSize.X, cy = info.dwCursorPosition.Y, cx = info.dwCursorPosition.X;
    if (running && cy > info.dwSize.Y / 2) {
        suspendProgram(true);
        programOutput(false, false);
        suspendProgram(false);
        return;
    }
    if (cy < toldRow || (cy == toldRow && cx < toldColumn)) { toldRow = cy; toldColumn = 0; }     // the program cleared its screen
    for (SHORT y = toldRow; y < cy; y++) {
        if (y == toldRow && toldColumn > 0) {
            std::wstring rest = screenRow(y, width, -1, toldColumn);
            if (!rest.empty()) say("%s%s\n", CONTINUED, utf8(rest).c_str());
        }
        else sayLine(utf8(screenRow(y, width, -1)));
        toldColumn = 0;
    }
    toldRow = cy;
    bool still = cx == lastSeen.X && cy == lastSeen.Y;
    lastSeen = info.dwCursorPosition;
    if (cx > toldColumn && (!running || still)) {
        std::wstring piece = screenRow(cy, width, cx, toldColumn, !end);
        if (!piece.empty()) say("%s%s\n", toldColumn > 0 ? CONTINUED : "", utf8(piece).c_str());
        toldColumn = cx;
    }
    if (end || running || cy == 0) return;
    std::wstring partial = screenRow(cy, width, cx);
    COORD top = { 0, 0 };
    DWORD n = 0;
    FillConsoleOutputCharacterW(screen, L' ', static_cast<DWORD>(width) * static_cast<DWORD>(cy + 1), top, &n);
    if (!partial.empty()) WriteConsoleOutputCharacterW(screen, partial.c_str(), static_cast<DWORD>(partial.size()), top, &n);
    COORD cursor = { cx, 0 };
    SetConsoleCursorPosition(screen, cursor);
    toldRow = 0;
    lastSeen = cursor;
}

// a line typed for the program, given to its console as typed there: the console echoes it on the
// screen, and the program reads it when it reads its input
static void feedProgram(const std::string& text)
{
    if (!pcIn) return;
    std::string keys = text + "\r";
    DWORD put = 0;
    WriteFile(pcIn, keys.data(), static_cast<DWORD>(keys.size()), &put, NULL);
}

// GRIDE's lines as they come: ".input text" goes to the program at once, even while it runs (a program
// waiting on its input is not stopped to be given it); every other line waits for the loop (readLine)
// The commands' text as it comes: UTF-8 or the console's code page; a byte-order mark at the start is the text's
// encoding, not a command (the user trial: a command file written by PowerShell gave "Syntax error" on its first
// line) - UTF-8's is dropped, and text in UTF-16 (PowerShell 5.1's ">" and Out-File) is read as UTF-16
enum class Coding { Unknown, Bytes, Utf16le, Utf16be };

// the whole UTF-16 units of `raw` as UTF-8; an odd byte waits in `raw` for the next read
static std::string fromUtf16(std::string& raw, bool bigEndian)
{
    size_t whole = raw.size() & ~static_cast<size_t>(1);
    std::wstring w;
    for (size_t i = 0; i < whole; i += 2) {
        unsigned a = static_cast<unsigned char>(raw[i]), b = static_cast<unsigned char>(raw[i + 1]);
        w += static_cast<wchar_t>(bigEndian ? (a << 8) | b : (b << 8) | a);
    }
    raw.erase(0, whole);
    return utf8(w);
}

// whether the bytes so far can still be the start of a byte-order mark (then the next read decides)
static bool maybeMark(const std::string& raw)
{
    static const unsigned char marks[3][3] = { { 0xEF, 0xBB, 0xBF }, { 0xFF, 0xFE, 0 }, { 0xFE, 0xFF, 0 } };
    static const size_t lengths[3] = { 3, 2, 2 };
    for (int m = 0; m < 3; m++) {
        bool prefix = raw.size() < lengths[m];
        for (size_t i = 0; prefix && i < raw.size(); i++) prefix = static_cast<unsigned char>(raw[i]) == marks[m][i];
        if (prefix) return true;
    }
    return false;
}

static DWORD WINAPI hearGride(LPVOID)
{
    std::string pending, raw;
    Coding coding = Coding::Unknown;
    for (;;) {
        char buffer[4096];
        DWORD got = 0;
        bool more = ReadFile(in, buffer, sizeof buffer, &got, NULL) && got > 0;
        if (more) raw.append(buffer, got);
        if (coding == Coding::Unknown && (!more || !maybeMark(raw))) {
            const unsigned char* u = reinterpret_cast<const unsigned char*>(raw.data());
            if (raw.size() >= 3 && u[0] == 0xEF && u[1] == 0xBB && u[2] == 0xBF) { raw.erase(0, 3); coding = Coding::Bytes; }
            else if (raw.size() >= 2 && u[0] == 0xFF && u[1] == 0xFE) { raw.erase(0, 2); coding = Coding::Utf16le; }
            else if (raw.size() >= 2 && u[0] == 0xFE && u[1] == 0xFF) { raw.erase(0, 2); coding = Coding::Utf16be; }
            else coding = Coding::Bytes;
        }
        if (coding == Coding::Bytes) { pending += raw; raw.clear(); }
        else if (coding != Coding::Unknown) pending += fromUtf16(raw, coding == Coding::Utf16be);
        for (;;) {
            size_t nl = pending.find('\n');
            if (nl == std::string::npos && (more || pending.empty())) break;
            std::string line = nl == std::string::npos ? pending : pending.substr(0, nl);
            pending.erase(0, nl == std::string::npos ? std::string::npos : nl + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.compare(0, 6, ".input") == 0 && (line.size() == 6 || line[6] == ' ')) { feedProgram(line.size() > 7 ? line.substr(7) : std::string()); continue; }
            EnterCriticalSection(&heardLock);
            if (trim(line) == ".break") breakAfter = heardLines;      // Break All (1.7): for the move, not queued
            else { heard.push_back(line); heardLines++; }
            LeaveCriticalSection(&heardLock);
            SetEvent(heardEvent);
        }
        if (!more) break;
    }
    EnterCriticalSection(&heardLock);
    heardAll = true;
    LeaveCriticalSection(&heardLock);
    SetEvent(heardEvent);
    return 0;
}

// ---- symbols and lines ----------------------------------------------------------------------------
struct Sym { std::string name; DWORD64 start = 0, size = 0; bool ok = false; };

static Sym symbolAt(DWORD64 a)
{
    Sym s;
    char buffer[sizeof(SYMBOL_INFO) + 1024];
    SYMBOL_INFO* info = reinterpret_cast<SYMBOL_INFO*>(buffer);
    memset(buffer, 0, sizeof buffer);
    info->SizeOfStruct = sizeof(SYMBOL_INFO);
    info->MaxNameLen = 1023;
    DWORD64 off = 0;
    if (!SymFromAddr(process, a, &off, info)) return s;
    s.name = info->Name;
    s.start = info->Address;
    s.size = info->Size;
    s.ok = true;
    return s;
}

static std::string moduleOf(DWORD64 a)
{
    IMAGEHLP_MODULE64 m;
    memset(&m, 0, sizeof m);
    m.SizeOfStruct = sizeof m;
    if (!SymGetModuleInfo64(process, a, &m)) return "?";
    return m.ModuleName;
}

// "module!function+0x1a", or "module!function" at its first instruction
static std::string where(DWORD64 a)
{
    Sym s = symbolAt(a);
    if (!s.ok) return moduleOf(a) + "+" + hex64(a);
    char b[64] = "";
    if (a > s.start) snprintf(b, sizeof b, "+0x%llx", static_cast<unsigned long long>(a - s.start));
    return moduleOf(a) + "!" + s.name + b;
}

struct Line { std::string file; DWORD number = 0; DWORD disp = 0; DWORD64 address = 0; bool ok = false; };

static bool fileThere(const std::string& f) { return !f.empty() && GetFileAttributesA(f.c_str()) != INVALID_FILE_ATTRIBUTES; }

// The source-path map (docs\Runtime_Design.md 9.3): GRIDE's runtime's PDB names the build machine's sources, under
// ...\toolchain\Windows\RT\ and ...\toolchain\TI\RTS6x\src\. The copy Setup installs under src\runtime\RT\ or
// src\runtime\RTS6x\ beside gride-dbg is taken, when it is there (since 1.2 even where the build's file is here too).
static std::string installedSource(const std::string& file)
{
    static const char* const built[] = { "\\toolchain\\Windows\\RT\\", "\\toolchain\\TI\\RTS6x\\src\\" };
    static const char* const installed[] = { "src\\runtime\\RT\\", "src\\runtime\\RTS6x\\" };
    std::string lower = file;
    for (char& c : lower) c = c == '/' ? '\\' : static_cast<char>(tolower(static_cast<unsigned char>(c)));
    for (int i = 0; i < 2; i++) {
        std::string b = built[i];
        for (char& c : b) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        size_t at = lower.find(b);
        if (at == std::string::npos) continue;
        char self[MAX_PATH];
        DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
        if (n == 0 || n >= MAX_PATH) return file;
        std::string dir(self, n);
        dir = dir.substr(0, dir.find_last_of('\\') + 1);
        std::string there = dir + installed[i] + file.substr(at + b.size());
        for (char& c : there) if (c == '/') c = '\\';
        return fileThere(there) ? there : file;
    }
    return file;
}

static Line lineAt(DWORD64 a)
{
    Line l;
    IMAGEHLP_LINE64 line;
    memset(&line, 0, sizeof line);
    line.SizeOfStruct = sizeof line;
    if (!SymGetLineFromAddr64(process, a, &l.disp, &line)) return l;
    // the runtime's sources installed beside gride-dbg first, wherever its build's own are: they are the sources of the
    // runtime that was installed with it, and a stack never names the maker's folders (the user trial, run on the machine
    // that built GRIDE, saw D:\...\GRIDE3\toolchain\Windows\RT\start\main.c); a gride-dbg with none beside it (a build
    // tree's) keeps the build's own paths
    l.file = installedSource(line.FileName);
    l.number = line.LineNumber;
    l.address = line.Address;
    l.ok = l.number != 0 && l.number < 0xf00000;      // 0xfeefee and friends: hidden lines
    return l;
}

// ---- the step filter (cdb's .step_filter): module!name patterns with *, and source-path patterns -------
// A pattern with a \ or / is matched against the path of the code's source file instead: GRIDE's runtime is
// linked into the program's own module, so only where its sources lie tells it apart (the session's preamble
// in toolchain.json names them, and GRIDE leaves them out when "Step into GRIDE's runtime" is set).
static std::vector<std::string> stepFilter;

static bool wildMatch(const char* p, const char* s)
{
    if (*p == '\0') return *s == '\0';
    if (*p == '*') return wildMatch(p + 1, s) || (*s != '\0' && wildMatch(p, s + 1));
    return *s != '\0' && (tolower(static_cast<unsigned char>(*p)) == tolower(static_cast<unsigned char>(*s))) && wildMatch(p + 1, s + 1);
}

static bool filtered(DWORD64 a, const std::string& file)
{
    Sym s = symbolAt(a);
    std::string full = moduleOf(a) + "!" + (s.ok ? s.name : std::string());
    std::string path = file;
    for (char& c : path) if (c == '/') c = '\\';
    for (std::string f : stepFilter) {
        if (f.find_first_of("\\/") != std::string::npos) {
            for (char& c : f) if (c == '/') c = '\\';
            if (wildMatch(f.c_str(), path.c_str())) return true;
        } else if (wildMatch(f.c_str(), full.c_str())) {
            return true;
        }
    }
    return false;
}

// GRIDE's runtime's own sources: its build's (...\toolchain\Windows\RT\, ...\toolchain\TI\RTS6x\src\), the copies
// Setup installs beside gride-dbg (src\runtime\RT\, src\runtime\RTS6x\), and what the step filter's path patterns name
static bool runtimeSource(const std::string& file)
{
    std::string path = file;
    for (char& c : path) c = c == '/' ? '\\' : static_cast<char>(tolower(static_cast<unsigned char>(c)));
    static const char* const places[] = { "\\toolchain\\windows\\rt\\", "\\toolchain\\ti\\rts6x\\src\\", "\\src\\runtime\\rt\\", "\\src\\runtime\\rts6x\\" };
    for (const char* p : places) if (path.find(p) != std::string::npos) return true;
    for (std::string f : stepFilter) {
        if (f.find_first_of("\\/") == std::string::npos) continue;
        for (char& c : f) if (c == '/') c = '\\';
        if (wildMatch(f.c_str(), path.c_str())) return true;
    }
    return false;
}

// a place a step may stop in: a function of the program whose source is here, not filtered out
static bool hasSource(DWORD64 a)
{
    Line l = lineAt(a);
    return l.ok && fileThere(l.file) && !filtered(a, l.file);
}

// ---- registers and memory --------------------------------------------------------------------------
static CONTEXT context()
{
    CONTEXT c;
    memset(&c, 0, sizeof c);
    c.ContextFlags = CONTEXT_FULL;
    GetThreadContext(thread, &c);
    return c;
}

static void setContext(CONTEXT& c) { SetThreadContext(thread, &c); }

// **A value held in a register** (1.5, the full-scale audit's D7) is read through an address of its own, which no
// user-mode program has, so that formatValue shows it by its type as it shows a value in memory: a pointer and what
// it points at, a double, a bool - before, a register variable was printed as a signed integer, whatever its type
static const DWORD64 kHeldBase = 0xFFFF800000000000ull;
static std::vector<DWORD64> held;

static DWORD64 holdRegister(DWORD64 value)
{
    if (held.size() >= 4096) held.clear();
    held.push_back(value);
    return kHeldBase + 8 * static_cast<DWORD64>(held.size() - 1);
}

static bool readMemory(DWORD64 a, void* to, size_t n)
{
    if (a >= kHeldBase && a - kHeldBase < 8 * held.size()) {
        size_t i = static_cast<size_t>((a - kHeldBase) / 8), at = static_cast<size_t>((a - kHeldBase) % 8);
        if (at + n > 8) return false;
        memcpy(to, reinterpret_cast<const BYTE*>(&held[i]) + at, n);
        return true;
    }
    SIZE_T got = 0;
    return ReadProcessMemory(process, reinterpret_cast<LPCVOID>(a), to, n, &got) && got == n;
}

static bool writeMemory(DWORD64 a, const void* from, size_t n)
{
    SIZE_T put = 0;
    bool ok = WriteProcessMemory(process, reinterpret_cast<LPVOID>(a), from, n, &put) && put == n;
    FlushInstructionCache(process, reinterpret_cast<LPCVOID>(a), n);
    return ok;
}

static DWORD64 peek64(DWORD64 a)
{
    DWORD64 v = 0;
    readMemory(a, &v, 8);
    return v;
}

// CodeView's AMD64 register numbers
static DWORD64 cvRegister(const CONTEXT& c, ULONG r)
{
    switch (r) {
    case 328: return c.Rax; case 329: return c.Rbx; case 330: return c.Rcx; case 331: return c.Rdx;
    case 332: return c.Rsi; case 333: return c.Rdi; case 334: return c.Rbp; case 335: return c.Rsp;
    case 336: return c.R8;  case 337: return c.R9;  case 338: return c.R10; case 339: return c.R11;
    case 340: return c.R12; case 341: return c.R13; case 342: return c.R14; case 343: return c.R15;
    case 33: return c.Rip;
    default: return 0;
    }
}

static const char* cvRegisterName(ULONG r)
{
    static const char* names[] = { "rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15" };
    return r >= 328 && r <= 343 ? names[r - 328] : "reg";
}

// ---- breakpoints -----------------------------------------------------------------------------------
struct Patch { BYTE saved = 0; int users = 0; };
static std::map<DWORD64, Patch> patched;

struct Breakpoint { int id = 0; std::string spec; std::vector<DWORD64> at; bool once = false; std::string condition; };
static std::vector<Breakpoint> breakpoints;
static int nextBreakpoint = 0;

static void patch(DWORD64 a)
{
    Patch& p = patched[a];
    if (p.users++ == 0) {
        readMemory(a, &p.saved, 1);
        BYTE cc = 0xCC;
        writeMemory(a, &cc, 1);
    }
}

static void unpatch(DWORD64 a)
{
    auto i = patched.find(a);
    if (i == patched.end()) return;
    if (--i->second.users <= 0) {
        writeMemory(a, &i->second.saved, 1);
        patched.erase(i);
    }
}

static int breakpointAt(DWORD64 a)
{
    for (size_t i = 0; i < breakpoints.size(); i++)
        for (DWORD64 x : breakpoints[i].at) if (x == a) return static_cast<int>(i);
    return -1;
}

// ---- which of the program's sources a breakpoint's file names -----------------------------------------
// A name alone is the program's own sources of that name; GRIDE's runtime's sources of it (start\main.c is the
// runtime's) only when the program has none (1.8, the full-scale audit's D22: until then a bare main.c:11 bound the
// user's main.c and the runtime's start\main.c both, and stopped in the start-up). A path is the source whose own path, as
// the program's lines record it, shares the most names with it counted from the file's back through its
// folders: a\util.c and b\util.c are two files, and a path the program was not built under (a tree since
// moved, the runtime's sources installed elsewhere) still finds its file by what is left of it.
static std::vector<std::string> pathParts(const std::string& path)
{
    std::vector<std::string> parts;
    std::string part;
    for (size_t i = 0; i <= path.size(); i++) {
        char ch = i < path.size() ? path[i] : '\\';
        if (ch != '\\' && ch != '/') { part += static_cast<char>(tolower(static_cast<unsigned char>(ch))); continue; }
        if (part == "..") { if (!parts.empty()) parts.pop_back(); }
        else if (!part.empty() && part != ".") parts.push_back(part);
        part.clear();
    }
    return parts;
}

// how many names two paths share from their ends: 0 where the files' own names differ
static int sharedTail(const std::string& a, const std::string& b)
{
    std::vector<std::string> x = pathParts(a), y = pathParts(b);
    size_t n = 0;
    while (n < x.size() && n < y.size() && x[x.size() - 1 - n] == y[y.size() - 1 - n]) n++;
    return static_cast<int>(n);
}

// the sources dbghelp gave for a file's name, each with how much of the wanted path it shares
struct SourceScores { std::string wanted; std::map<std::string, int> score; int best = 0; };

static BOOL CALLBACK onSourceName(PSRCCODEINFO info, PVOID context)
{
    SourceScores* s = static_cast<SourceScores*>(context);
    if (s->score.count(info->FileName)) return TRUE;
    int n = sharedTail(info->FileName, s->wanted);
    s->score[info->FileName] = n;
    if (n > s->best) s->best = n;
    return TRUE;
}

struct LineHits {
    std::vector<DWORD64>* to; DWORD line;
    const SourceScores* only = nullptr;     // a path was given: the lines of the sources that share most of it
    DWORD next = 0, prev = 0;               // the nearest lines after and before it that have code
    DWORD64 nextAt = 0, prevAt = 0;
    std::string source;                     // the file as the program's lines name it
};

// the addresses of the line; and the nearest lines around it that have code, for a line that has none
static BOOL CALLBACK onSourceLine(PSRCCODEINFO info, PVOID context)
{
    LineHits* h = static_cast<LineHits*>(context);
    if (h->only) {
        std::map<std::string, int>::const_iterator f = h->only->score.find(info->FileName);
        if (f == h->only->score.end() || f->second == 0 || f->second != h->only->best) return TRUE;
    }
    DWORD n = info->LineNumber;
    if (n == 0 || n >= 0xf00000) return TRUE;
    if (n == h->line) {
        bool known = false;
        for (DWORD64 a : *h->to) if (a == info->Address) known = true;
        if (!known) h->to->push_back(info->Address);
    }
    else if (n > h->line && (h->next == 0 || n < h->next)) { h->next = n; h->nextAt = info->Address; }
    else if (n < h->line && n > h->prev) { h->prev = n; h->prevAt = info->Address; }
    if (h->source.empty()) h->source = info->FileName;
    return TRUE;
}

// whether a line of a source holds code that is no statement of its own: the rest of one begun above
// ("? ... :" on two lines), not a blank line or a comment
static bool continuesCode(const std::string& source, DWORD line)
{
    FILE* f = fopen(source.c_str(), "rb");
    if (!f) return false;
    std::string text;
    DWORD n = 1;
    for (int ch; (ch = fgetc(f)) != EOF && n <= line;) {
        if (ch == '\n') { n++; continue; }
        if (n == line) text += static_cast<char>(ch);
    }
    fclose(f);
    std::string t = trim(text);
    if (!t.empty() && t.back() == '\r') t = trim(t.substr(0, t.size() - 1));
    return !t.empty() && t.compare(0, 2, "//") != 0 && t.compare(0, 2, "/*") != 0 && t[0] != '*';
}

static DWORD64 bodyStart(DWORD64 at, DWORD64 end);

// every address the line has (a for-statement's line has two or three). A line with no code: the line
// above's, when it goes on a statement begun there in the same function; else the next line's that
// has code (as Visual Studio moves a breakpoint off a blank line, and "int main(void)" is main's "{").
// A one-line function's line has its entry and, where the compiler wrote it, its body's start: the
// body's is kept, where the parameters are stored, so a stop there reads them
static bool resolve(const std::string& file, DWORD line, std::vector<DWORD64>& at)
{
    // dbghelp takes a path for its file's name alone (a\util.c:5 gave b\util.c's line 5 too): it is asked by
    // the name, and the lines of any source but the one the path names are left out here
    size_t slash = file.find_last_of("\\/");
    bool byPath = slash != std::string::npos;
    std::string leaf = byPath ? file.substr(slash + 1) : file;
    SourceScores scores;
    scores.wanted = file;
    SymEnumSourceLines(process, exeBase, NULL, leaf.c_str(), 0, 0, onSourceName, &scores);
    // a name alone: the runtime's sources of it are left out where the program has one of its own (1.8, D22)
    bool ownOnly = false;
    if (!byPath) {
        for (const auto& s : scores.score) if (s.second > 0 && !runtimeSource(s.first)) ownOnly = true;
        if (ownOnly) for (auto& s : scores.score) if (runtimeSource(s.first)) s.second = 0;
    }
    LineHits h;
    h.to = &at; h.line = line;
    if (byPath || ownOnly) h.only = &scores;
    SymEnumSourceLines(process, exeBase, NULL, leaf.c_str(), 0, 0, onSourceLine, &h);
    if (at.empty() && (h.next != 0 || h.prev != 0)) {
        bool sameFunction = h.next != 0 && h.prev != 0 && symbolAt(h.prevAt).start == symbolAt(h.nextAt).start;
        LineHits n;
        n.to = &at;
        n.only = h.only;
        n.line = h.prev != 0 && (h.next == 0 || (sameFunction && continuesCode(h.source, line))) ? h.prev : h.next;
        SymEnumSourceLines(process, exeBase, NULL, leaf.c_str(), 0, 0, onSourceLine, &n);
    }
    for (size_t i = 0; i < at.size(); i++) {
        Sym fn = symbolAt(at[i]);
        if (!fn.ok || fn.start != at[i]) continue;
        DWORD64 body = bodyStart(at[i], fn.start + (fn.size ? fn.size : 1));
        bool bodyToo = false;
        for (DWORD64 a : at) if (body && a == body) bodyToo = true;
        if (bodyToo) { at.erase(at.begin() + static_cast<std::ptrdiff_t>(i)); i--; }
        else if (body) at[i] = body;        // the entry's line, at its DbgStart: past the parameters' stores (1.5, D6)
    }
    if (!at.empty()) return true;
    if ((byPath || ownOnly) && scores.best > 0) return false;      // its source is known and has no such line
    LONG disp = 0;
    IMAGEHLP_LINE64 l;
    memset(&l, 0, sizeof l);
    l.SizeOfStruct = sizeof l;
    if (!SymGetLineFromName64(process, NULL, leaf.c_str(), line, &disp, &l)) return false;
    at.push_back(l.Address);
    return true;
}

// ---- the debug events ------------------------------------------------------------------------------
enum class Event { Breakpoint, Step, Exit, Crash, Pause };
static DWORD64 eventAddress = 0;

// **Break All** (1.7, the full-scale audit's D8): a move that runs the program free (freeRun: g, and runToAny's runs)
// waits for its events a tenth of a second at a time; a .break heard after the move's line (breakAfter, moveLine)
// has DebugBreakProcess make a thread in the program that runs into a breakpoint (ntdll!DbgUiRemoteBreakin). That
// breakpoint is the Pause. One that comes when no move asked for it - the move stopped at a breakpoint of its own
// first, or a step is under way - is continued and is no stop.
static bool freeRun = false;
static bool breakAsked = false;                 // DebugBreakProcess called, its thread's breakpoint not yet seen
static std::set<DWORD> breakThreads;            // the threads DebugBreakProcess made
static DWORD64 breakinStart = 0;                // where they start: ntdll!DbgUiRemoteBreakin

static bool breakWanted() { return breakAfter > moveLine; }

static void askBreak()
{
    if (breakAsked || !breakWanted()) return;
    if (!breakinStart) breakinStart = reinterpret_cast<DWORD64>(GetProcAddress(GetModuleHandleA("ntdll.dll"), "DbgUiRemoteBreakin"));
    if (DebugBreakProcess(process)) breakAsked = true;
    else breakAfter = -1;
}

// the thread a Break All shows: the program's first, or, when that has ended, the first of the program's own
static DWORD pausedThread(DWORD fallback)
{
    if (threads.count(mainTid)) return mainTid;
    for (const auto& t : threads) if (!breakThreads.count(t.first)) return t.first;
    return fallback;
}
static DWORD crashCode = 0;
static std::string crashThrown;     // a C++ exception's " - thrown: <type>[, what(): "..."]" (thrownText, below)
// the event the program waits on is an exception's second chance: the program is ended from it, never run on
// (resume, below; before 1.4 it was continued as handled - RaiseException returned and the program ran on past its
// throw, the full-scale audit of 2026-12-16, D4)
static bool unhandled = false;

// **The catch a step's throw goes to** (1.6, the full-scale audit's D13). A C++ exception thrown while a step or a
// step out runs (its first chance, 0xE06D7363) puts temporary breakpoints on the program's catch funclets - the
// procedures cpp11 writes for its catch blocks, "`main'::`1'::catch$0" - before the program's own handlers see it.
// The runtime calls the funclet that catches with rdx the frame of the function it belongs to (RT\cxx\ehcall.asm,
// __grt_call_catch): a funclet entered with rdx at or above the RSP the step began with belongs to that frame or to
// a caller, and the step stops in it (runTo's Stop::Caught); one of a deeper frame - a call the step runs over that
// catches its own exception - is passed over. Before, the step's temporary breakpoint after the throw was never
// reached: the program ran on past the catch to its next breakpoint or its end.
static bool catchWatch = false;                 // a step or a step out is running
static DWORD64 catchFrame = 0;                  // the RSP it began with
static std::vector<DWORD64> catchFunclets;      // the program's catch funclets, read at the first throw
static bool catchFuncletsRead = false;
static std::vector<DWORD64> catchPlanted;       // the temporary breakpoints on them, while the step runs

static BOOL CALLBACK onCatchFunclet(PSYMBOL_INFO s, ULONG, PVOID to)
{
    std::vector<DWORD64>* all = static_cast<std::vector<DWORD64>*>(to);
    if (s->Address && strstr(s->Name, "catch$") && std::find(all->begin(), all->end(), s->Address) == all->end()) all->push_back(s->Address);
    return TRUE;
}

static void plantCatches()
{
    if (!catchFuncletsRead) { catchFuncletsRead = true; SymEnumSymbols(process, exeBase, NULL, onCatchFunclet, &catchFunclets); }
    for (DWORD64 a : catchFunclets) { patch(a); catchPlanted.push_back(a); }
    if (getenv("GRIDE_DBG_TRACE")) fprintf(stderr, "[throw: %zu catch funclets watched, frame %llx]\n", catchFunclets.size(), catchFrame);
}

static void endCatchWatch()
{
    if (!exited) for (DWORD64 a : catchPlanted) unpatch(a);
    catchPlanted.clear();
    catchWatch = false;
}

// a step's or a step out's watch, from its start to its end, however it ends
struct CatchWatch {
    explicit CatchWatch(DWORD64 frame) { catchWatch = true; catchFrame = frame; }
    ~CatchWatch() { endCatchWatch(); }
};

// a breakpoint hit at a watched funclet's entry, entered for the step's frame or a caller's
static bool caughtAt(DWORD64 a, const CONTEXT& c)
{
    return std::find(catchPlanted.begin(), catchPlanted.end(), a) != catchPlanted.end() && c.Rdx >= catchFrame;
}

static std::string exceptionName(DWORD code)
{
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION: return "Access violation";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "Integer divide-by-zero";
    case EXCEPTION_STACK_OVERFLOW: return "Stack overflow";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "Illegal instruction";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "Array bounds exceeded";
    case 0xE06D7363: return "C++ EH exception";
    case 0xC0000409: return "Security check failure or stack buffer overrun";
    default: return "Unknown exception";
    }
}

static std::string programPath;

// a module by its image's path, so it is named as cdb names it ("shapes!main", "KERNEL32!...")
static void loadModule(HANDLE file, const char* name, DWORD64 base)
{
    char path[MAX_PATH] = "";
    if (!name && file && GetFinalPathNameByHandleA(file, path, MAX_PATH, FILE_NAME_NORMALIZED) > 0) name = strncmp(path, "\\\\?\\", 4) == 0 ? path + 4 : path;
    SymLoadModuleEx(process, file, name, NULL, base, 0, NULL, 0);
}

static std::string thrownText(const EXCEPTION_RECORD& x);

static Event waitEvent()
{
    for (;;) {
        DEBUG_EVENT e;
        // the program running free: what it prints is told as it prints it, a tenth of a second at a time; and a
        // Break All asked for is passed on (1.7)
        if (!WaitForDebugEvent(&e, attached || freeRun ? 100 : INFINITE)) {
            DWORD why = GetLastError();
            if ((attached || freeRun) && (why == ERROR_SEM_TIMEOUT || why == WAIT_TIMEOUT)) {
                if (attached) programOutput(false, true);
                if (freeRun) askBreak();
                continue;
            }
            exited = true;
            return Event::Exit;
        }
        DWORD status = DBG_CONTINUE;
        switch (e.dwDebugEventCode) {
        case CREATE_PROCESS_DEBUG_EVENT:
            threads[e.dwThreadId] = e.u.CreateProcessInfo.hThread;
            mainTid = e.dwThreadId;
            exeBase = reinterpret_cast<DWORD64>(e.u.CreateProcessInfo.lpBaseOfImage);
            loadModule(e.u.CreateProcessInfo.hFile, programPath.c_str(), exeBase);
            if (e.u.CreateProcessInfo.hFile) CloseHandle(e.u.CreateProcessInfo.hFile);
            break;
        case CREATE_THREAD_DEBUG_EVENT:
            threads[e.dwThreadId] = e.u.CreateThread.hThread;
            if (breakinStart && reinterpret_cast<DWORD64>(e.u.CreateThread.lpStartAddress) == breakinStart) breakThreads.insert(e.dwThreadId);
            break;
        case EXIT_THREAD_DEBUG_EVENT:
            threads.erase(e.dwThreadId);
            breakThreads.erase(e.dwThreadId);
            break;
        case LOAD_DLL_DEBUG_EVENT:
            loadModule(e.u.LoadDll.hFile, NULL, reinterpret_cast<DWORD64>(e.u.LoadDll.lpBaseOfDll));
            if (e.u.LoadDll.hFile) CloseHandle(e.u.LoadDll.hFile);
            break;
        case EXIT_PROCESS_DEBUG_EVENT: {
            exited = true;
            exitCode = e.u.ExitProcess.dwExitCode;
            eventTid = e.dwThreadId;
            char b[160];
            snprintf(b, sizeof b, "%lx.%lx: Exit process 0:%lx, code %lx", pid, e.dwThreadId, pid, exitCode);
            lastEvent = b;
            return Event::Exit;     // left uncontinued: the console is read first, then q ends it
        }
        case EXCEPTION_DEBUG_EVENT: {
            const EXCEPTION_RECORD& x = e.u.Exception.ExceptionRecord;
            DWORD code = x.ExceptionCode;
            // Break All's breakpoint (1.7): the Pause, in the program's own thread, when the move under way asked for it
            if ((code == EXCEPTION_BREAKPOINT || code == 0x4000001F) && breakThreads.count(e.dwThreadId)) {
                breakAsked = false;
                if (!freeRun || !breakWanted()) break;          // no move asks for it now: continued, no stop
                breakAfter = -1;
                eventTid = e.dwThreadId;
                tid = pausedThread(e.dwThreadId);
                thread = threads[tid];
                eventAddress = reinterpret_cast<DWORD64>(x.ExceptionAddress);
                char b[160];
                snprintf(b, sizeof b, "%lx.%lx: Break instruction exception - code %08lx (first chance) - paused", pid, tid,
                         static_cast<unsigned long>(EXCEPTION_BREAKPOINT));
                lastEvent = b;
                return Event::Pause;
            }
            if (code == EXCEPTION_BREAKPOINT || code == EXCEPTION_SINGLE_STEP || code == 0x4000001F || code == 0x4000001E) {
                tid = eventTid = e.dwThreadId;
                thread = threads[tid];
                eventAddress = reinterpret_cast<DWORD64>(x.ExceptionAddress);
                bool isBreak = code == EXCEPTION_BREAKPOINT || code == 0x4000001F;
                char b[160];
                snprintf(b, sizeof b, "%lx.%lx: %s - code %08lx (first chance)", pid, tid, isBreak ? "Break instruction exception" : "Single step exception",
                         static_cast<unsigned long>(isBreak ? EXCEPTION_BREAKPOINT : EXCEPTION_SINGLE_STEP));
                lastEvent = b;
                return isBreak ? Event::Breakpoint : Event::Step;
            }
            if (!e.u.Exception.dwFirstChance) {
                tid = eventTid = e.dwThreadId;
                thread = threads[tid];
                eventAddress = reinterpret_cast<DWORD64>(x.ExceptionAddress);
                crashCode = code;
                crashThrown = thrownText(x);
                unhandled = true;
                char b[200];
                snprintf(b, sizeof b, "%lx.%lx: %s - code %08lx (!!! second chance !!!)", pid, tid, exceptionName(code).c_str(), code);
                lastEvent = b + crashThrown;
                return Event::Crash;
            }
            if (code == 0xE06D7363 && catchWatch && catchPlanted.empty()) plantCatches();
            status = DBG_EXCEPTION_NOT_HANDLED;     // the program's own handlers see it first
            break;
        }
        default:
            break;
        }
        ContinueDebugEvent(e.dwProcessId, e.dwThreadId, status);
    }
}

// the program on from the event it waits on. After a second chance it is ended here, with the exception's code as
// its exit code, and the event continued as not handled (a step's trap flag or a breakpoint set there is never
// reached). Ended here, not left to Windows: an event continued as not handled alone goes to Windows Error
// Reporting before the program ends - some five seconds a move, and an "Application Error" event and a crash
// report filed for a program that is only being debugged (the review of WP1.4, 2026-12-16)
static void resume()
{
    if (unhandled) TerminateProcess(process, crashCode);
    ContinueDebugEvent(pid, eventTid, unhandled ? DBG_EXCEPTION_NOT_HANDLED : DBG_CONTINUE);
    unhandled = false;
}

// one instruction with the trap flag, a breakpoint under RIP lifted for it
static Event singleStep()
{
    CONTEXT c = context();
    DWORD64 at = c.Rip;
    bool lifted = patched.count(at) != 0;
    BYTE cc = 0xCC;
    if (lifted) writeMemory(at, &patched[at].saved, 1);
    c.EFlags |= 0x100;
    setContext(c);
    resume();
    Event e = waitEvent();
    if (lifted && !exited) writeMemory(at, &cc, 1);
    if (e == Event::Breakpoint && patched.count(eventAddress)) {       // a breakpoint byte stepped onto: back to it
        CONTEXT k = context();
        k.Rip = eventAddress;
        setContext(k);
        return Event::Step;
    }
    return e;
}

// a breakpoint hit: RIP back on its byte; a once-breakpoint is gone
static int arrivedAtBreakpoint()
{
    CONTEXT c = context();
    c.Rip = eventAddress;
    setContext(c);
    int b = breakpointAt(eventAddress);
    return b;
}

static void dropOnce(int b)
{
    if (b < 0 || !breakpoints[static_cast<size_t>(b)].once) return;
    for (DWORD64 a : breakpoints[static_cast<size_t>(b)].at) unpatch(a);
    breakpoints.erase(breakpoints.begin() + b);
}

// ---- the moves -------------------------------------------------------------------------------------
enum class Stop { Line, Breakpoint, Entry, Exit, Crash, NoSource, Caught, Paused };      // Caught: the moves' own (runToAny); Paused: Break All's (1.7)
static int hitBreakpoint = -1;
static bool conditionHolds(int b);

// on from where it stands until a breakpoint, the end or a crash; a breakpoint whose condition is false is stepped
// over and the run goes on (1.8)
static Stop runOn()
{
    for (;;) {
        if (patched.count(context().Rip)) {
            Event e = singleStep();
            if (e == Event::Exit) return Stop::Exit;
            if (e == Event::Crash) return Stop::Crash;
            int b = patched.count(context().Rip) ? breakpointAt(context().Rip) : -1;
            if (b >= 0) {
                if (conditionHolds(b)) { hitBreakpoint = b; return Stop::Breakpoint; }
                continue;
            }
        }
        resume();
        freeRun = true;
        Event e = waitEvent();
        freeRun = false;
        if (e == Event::Pause) return Stop::Paused;
        if (e == Event::Exit) return Stop::Exit;
        if (e == Event::Crash) return Stop::Crash;
        if (e == Event::Breakpoint && patched.count(eventAddress)) {
            int b = arrivedAtBreakpoint();
            if (b >= 0 && conditionHolds(b)) { hitBreakpoint = b; return Stop::Breakpoint; }
            continue;
        }
        if (e == Event::Breakpoint) return Stop::NoSource;      // a DebugBreak of the program's own
    }
}

// a place to run to, reached once RSP is at least `rspFrom` (a recursive call passes it lower)
struct Target { DWORD64 at; DWORD64 rspFrom; };

// to the first of `targets` reached, with temporary breakpoints; a breakpoint of the user's on the way stops there,
// and a catch funclet a step's throw goes to (catchWatch, above) stops in it: Stop::Caught, which the step turns into
// a stop on the handler's first line
static Stop runToAny(const std::vector<Target>& targets)
{
    auto isTarget = [&](DWORD64 a) { for (const Target& t : targets) if (t.at == a) return true; return false; };
    for (const Target& t : targets) patch(t.at);
    Stop result = Stop::Line;
    bool first = true;
    for (;;) {
        Event e;
        if (first && patched.count(context().Rip) && !isTarget(context().Rip)) { e = singleStep(); first = false; if (e == Event::Step) continue; }
        else { first = false; resume(); freeRun = true; e = waitEvent(); freeRun = false; }
        if (e == Event::Pause) { result = Stop::Paused; break; }
        if (e == Event::Exit) { result = Stop::Exit; break; }
        if (e == Event::Crash) { result = Stop::Crash; break; }
        if (e != Event::Breakpoint || !patched.count(eventAddress)) { if (e == Event::Breakpoint) { result = Stop::NoSource; break; } continue; }
        CONTEXT c = context();
        c.Rip = eventAddress;
        setContext(c);
        int b = breakpointAt(eventAddress);
        bool reached = false;
        for (const Target& t : targets) if (t.at == eventAddress && c.Rsp >= t.rspFrom) reached = true;
        if (reached) { result = Stop::Line; break; }
        if (b >= 0 && conditionHolds(b)) { hitBreakpoint = b; result = Stop::Breakpoint; break; }
        if (caughtAt(eventAddress, c)) { result = Stop::Caught; break; }
        // a target in a deeper call, or another temporary: over it and on
        Event s = singleStep();
        if (s == Event::Exit) { result = Stop::Exit; break; }
        if (s == Event::Crash) { result = Stop::Crash; break; }
    }
    if (!exited) for (const Target& t : targets) unpatch(t.at);
    return result;
}

// to `target` once RSP is above `rsp`
static Stop runTo(DWORD64 target, DWORD64 rsp)
{
    return runToAny({ { target, rsp + 1 } });
}

// whether the instruction just stepped was a call: RSP down by 8 with a return address just after the old RIP
static bool wasCall(const CONTEXT& before, const CONTEXT& after)
{
    if (after.Rsp != before.Rsp - 8) return false;
    DWORD64 ret = peek64(after.Rsp);
    return ret > before.Rip && ret <= before.Rip + 16 && after.Rip != ret;
}

// the frame above: its return address and the RSP it returns with
static bool callerOf(DWORD64& ret, DWORD64& rsp)
{
    CONTEXT c = context();
    STACKFRAME64 f;
    memset(&f, 0, sizeof f);
    f.AddrPC.Offset = c.Rip; f.AddrPC.Mode = AddrModeFlat;
    f.AddrFrame.Offset = c.Rbp; f.AddrFrame.Mode = AddrModeFlat;
    f.AddrStack.Offset = c.Rsp; f.AddrStack.Mode = AddrModeFlat;
    if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, thread, &f, &c, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL)) return false;
    if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, thread, &f, &c, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL)) return false;
    ret = f.AddrPC.Offset;
    rsp = c.Rsp;
    return ret != 0;
}

static Stop stepOut();

// whether the function from `at` to `end` has a line other than the one at `at` (a one-line function has not)
static bool otherLine(DWORD64 at, DWORD64 end)
{
    IMAGEHLP_LINE64 l;
    memset(&l, 0, sizeof l);
    l.SizeOfStruct = sizeof l;
    DWORD disp = 0;
    if (!SymGetLineFromAddr64(process, at, &disp, &l)) return false;
    DWORD first = l.LineNumber;
    for (int n = 0; n < 4096 && SymGetLineNext64(process, &l); n++) {
        if (l.Address >= end) return false;
        if (l.LineNumber != first && l.LineNumber < 0xf00000) return true;
    }
    return false;
}

// a function's body past its prologue: the second line record from its entry, when the compiler wrote one for the
// entry's own line (a one-line function: "{ return new Circle(r); }"), so its parameters are read where they are
// stored. The line's records are enumerated: SymGetLineNext64 passes over a record that repeats the line before it.
//
// **Else the procedure's DbgStart** (1.5, the full-scale audit's D6), where cpp11 2.7 and c90 1.23 say the parameters
// are stored - its S_GPROC32's debug start, a FuncDebugStart child of the function in dbghelp - when it is on the
// entry's line, past the entry. Before, a stop at a one-line function's entry read its parameters before they were
// stored (`v = 609` for twice(9)).
static DWORD64 debugStart(DWORD64 at, DWORD64 end)
{
    char buffer[sizeof(SYMBOL_INFO) + 1024];
    SYMBOL_INFO* info = reinterpret_cast<SYMBOL_INFO*>(buffer);
    memset(buffer, 0, sizeof buffer);
    info->SizeOfStruct = sizeof(SYMBOL_INFO);
    info->MaxNameLen = 1023;
    DWORD64 off = 0;
    if (!SymFromAddr(process, at, &off, info) || off != 0) return 0;
    DWORD count = 0;
    if (!SymGetTypeInfo(process, info->ModBase, info->Index, TI_GET_CHILDRENCOUNT, &count) || count == 0 || count > 4096) return 0;
    std::vector<BYTE> kids(sizeof(TI_FINDCHILDREN_PARAMS) + count * sizeof(ULONG));
    TI_FINDCHILDREN_PARAMS* p = reinterpret_cast<TI_FINDCHILDREN_PARAMS*>(kids.data());
    p->Count = count;
    if (!SymGetTypeInfo(process, info->ModBase, info->Index, TI_FINDCHILDREN, p)) return 0;
    for (DWORD i = 0; i < count; i++) {
        DWORD tag = 0;
        ULONG64 a = 0;
        if (!SymGetTypeInfo(process, info->ModBase, p->ChildId[i], TI_GET_SYMTAG, &tag) || tag != 21) continue;      // SymTagFuncDebugStart (cvconst.h)
        if (!SymGetTypeInfo(process, info->ModBase, p->ChildId[i], TI_GET_ADDRESS, &a)) return 0;
        return a > at && a < end ? a : 0;
    }
    return 0;
}

static DWORD64 bodyStart(DWORD64 at, DWORD64 end)
{
    Line entry = lineAt(at);
    if (!entry.ok || entry.disp != 0) return 0;
    std::vector<DWORD64> all;
    LineHits h;
    h.to = &all; h.line = entry.number;
    SymEnumSourceLines(process, SymGetModuleBase64(process, at), NULL, entry.file.c_str(), 0, 0, onSourceLine, &h);
    DWORD64 body = 0;
    for (DWORD64 a : all) if (a > at && a < end && (body == 0 || a < body) && lineAt(a).file == entry.file) body = a;
    if (body) return body;
    DWORD64 start = debugStart(at, end);
    if (!start) return 0;
    Line there = lineAt(start);
    return there.ok && there.number == entry.number && there.file == entry.file ? start : 0;
}

// the line records from `start` to `end`, every one (SymGetLineNext64 passes over a record that repeats the line
// before it)
struct LineRecord { DWORD64 address; DWORD number; };
struct RecordsIn { DWORD64 start, end; std::vector<LineRecord> found; };

static BOOL CALLBACK onLineRecord(PSRCCODEINFO info, PVOID context)
{
    RecordsIn* r = static_cast<RecordsIn*>(context);
    if (info->Address >= r->start && info->Address < r->end && info->LineNumber != 0 && info->LineNumber < 0xf00000)
        r->found.push_back({ info->Address, info->LineNumber });
    return TRUE;
}

static std::vector<LineRecord> recordsIn(DWORD64 start, DWORD64 end)
{
    RecordsIn r;
    r.start = start; r.end = end;
    SymEnumLines(process, SymGetModuleBase64(process, start), NULL, NULL, onLineRecord, &r);
    std::sort(r.found.begin(), r.found.end(), [](const LineRecord& a, const LineRecord& b) { return a.address < b.address; });
    return r.found;
}

// a catch funclet's entry, where a step's exception is caught (Stop::Caught): on to the handler's first line - the
// funclet's first line record past the catch's own line, or its body's start where all is on that line
static Stop intoHandler()
{
    endCatchWatch();
    CONTEXT c = context();
    Sym f = symbolAt(c.Rip);
    if (!f.ok) return Stop::Line;
    DWORD64 end = f.start + (f.size ? f.size : 1);
    Line entry = lineAt(c.Rip);
    DWORD64 first = 0;
    for (const LineRecord& r : recordsIn(c.Rip, end)) if (r.address > c.Rip && (!entry.ok || r.number != entry.number)) { first = r.address; break; }
    if (!first) first = bodyStart(c.Rip, end);
    if (getenv("GRIDE_DBG_TRACE")) fprintf(stderr, "[caught in %s, rdx %llx; on to %llx]\n", where(c.Rip).c_str(), c.Rdx, first);
    if (!first || first == c.Rip) return Stop::Line;
    Stop s = runTo(first, 0);       // the funclet's prologue: its own RSP is below the entry's
    return s;
}

// out of a catch funclet into the runtime that called it (__grt_call_catch): on to where the catch continues, the
// address the funclet answers in rax, in the function it belongs to (1.6; before, the step ran on to the program's
// next breakpoint or its end). Where that is part way into a line - a return in the catch goes on to the code the
// function's other return shares, inside that return's line - the step goes on from there to another line. A step
// out (`leave`) goes on out of that function, as out of the function the catch block is part of
static Stop step(bool into);

static bool isCatchFunclet(DWORD64 a) { Sym s = symbolAt(a); return s.ok && s.name.find("catch$") != std::string::npos; }

static Stop pastCatch(bool leave)
{
    CONTEXT k = context();
    Stop s = runTo(k.Rax, k.Rsp);
    if (getenv("GRIDE_DBG_TRACE")) { Line l = lineAt(context().Rip); fprintf(stderr, "[past the catch: %s line %lu disp %lu]\n", where(context().Rip).c_str(), l.number, l.disp); }
    if (s == Stop::Caught) return intoHandler();
    if (s == Stop::Line && !hasSource(context().Rip)) { endCatchWatch(); return runOn(); }
    if (s == Stop::Line && leave) return stepOut();
    if (s == Stop::Line && lineAt(context().Rip).disp != 0) return step(false);
    return s;
}

// **A line that loops on itself** (1.6, the full-scale audit's D14): a trap step that lands at a lower address of the
// line it steps (a jump back inside it: "for (i = 0; i < 3000000L; i++) g++;") runs the loop instead of stepping
// it, to the first place it leaves the line - a temporary breakpoint at every line record of the function's other
// lines, reached in this frame, and at the return address, reached in the caller's. Before, each of the loop's
// instructions was a trap step: 5,000,000 of them took 4 min 35 s and stopped part way through the loop.
static Stop runOffLine(const Line& line, DWORD64 start, DWORD64 end, DWORD64 frame)
{
    std::vector<Target> exits;
    for (const LineRecord& r : recordsIn(start, end))
        if (r.number != line.number) exits.push_back({ r.address, frame });
    DWORD64 ret = 0, rsp = 0;
    if (callerOf(ret, rsp)) exits.push_back({ ret, frame + 1 });
    if (getenv("GRIDE_DBG_TRACE")) fprintf(stderr, "[line %lu loops: run to %zu exits]\n", line.number, exits.size());
    return runToAny(exits);
}

// cdb's p and t: on to the start of another line of this function; a call is run through (p), or stopped in
// at its entry when its source is here (t); a return stops in the caller. A throw caught by this frame or a caller
// stops on the handler's first line; a line that loops on itself is run to where it leaves the line (1.6)
static Stop step(bool into)
{
    CONTEXT c = context();
    Line line = lineAt(c.Rip);
    Sym fn = symbolAt(c.Rip);
    if (!line.ok || !fn.ok) return stepOut();
    DWORD64 start = fn.start, end = fn.start + (fn.size ? fn.size : 1);
    DWORD64 frame = c.Rsp;
    CatchWatch watch(frame);
    DWORD64 body = 0;       // a function stepped into: where its body starts, past the prologue
    DWORD64 backFrom = 0, backTo = 0;       // a step into's first jump back inside the line
    // returned to the caller: a stop there, or, out of the program's own code, on to the next stop - from a catch
    // funclet, on to where its catch continues
    auto returned = [&](const CONTEXT& k) -> Stop {
        if (hasSource(k.Rip)) return Stop::Line;
        if (isCatchFunclet(start)) return pastCatch(false);
        endCatchWatch();
        return runOn();
    };
    int n = 0;
    for (; n < 5000000; n++) {
        CONTEXT before = context();
        Event e = singleStep();
        if (e == Event::Exit) return Stop::Exit;
        if (e == Event::Crash) return Stop::Crash;
        CONTEXT k = context();
        if (getenv("GRIDE_DBG_TRACE")) fprintf(stderr, "[step %s rip %llx rsp %llx -> rip %llx rsp %llx call %d]\n", into ? "t" : "p", before.Rip, before.Rsp, k.Rip, k.Rsp, wasCall(before, k) ? 1 : 0);
        if (wasCall(before, k)) {
            if (getenv("GRIDE_DBG_TRACE")) fprintf(stderr, "[call %s source %d line %d]\n", where(k.Rip).c_str(), hasSource(k.Rip) ? 1 : 0, lineAt(k.Rip).ok ? 1 : 0);
            if (breakpointAt(k.Rip) >= 0 && conditionHolds(breakpointAt(k.Rip))) { hitBreakpoint = breakpointAt(k.Rip); return Stop::Breakpoint; }
            if (into && hasSource(k.Rip)) {
                // into the function: on through its prologue to its first statement, as an IDE shows a step into;
                // a function all on one line stays on that line
                Sym callee = symbolAt(k.Rip);
                DWORD64 calleeEnd = callee.start + (callee.size ? callee.size : 1);
                body = callee.ok ? bodyStart(k.Rip, calleeEnd) : 0;
                if (!callee.ok || (!body && !otherLine(k.Rip, calleeEnd))) return Stop::Entry;
                start = callee.start; end = calleeEnd;
                line = lineAt(k.Rip);
                frame = k.Rsp;
                catchFrame = frame;
                backFrom = backTo = 0;
                into = false;
                continue;
            }
            Stop s = runTo(peek64(k.Rsp), k.Rsp);
            if (s == Stop::Caught) return intoHandler();
            if (s != Stop::Line) return s;
            k = context();
        }
        // returned: out of the function, or by a ret into it again - a recursive call's caller (1.6; before, a step off a
        // recursive call's last line went on through its callers while they were on a line of that number)
        bool ret = k.Rsp >= before.Rsp + 8 && k.Rip == peek64(before.Rsp);
        if (k.Rsp > frame && (k.Rip < start || k.Rip >= end || ret)) return returned(k);
        if (k.Rip >= start && k.Rip < end) {
            // another line, wherever in it (a loop's condition sits part way into the for-statement's line)
            Line l = lineAt(k.Rip);
            if (l.ok && (l.number != line.number || (body && k.Rip == body))) return Stop::Line;
            // a jump back inside the line: a loop on it, run to where it leaves the line - by a step into once it
            // has gone round once with no call stopped in
            if (l.ok && k.Rip < before.Rip && k.Rsp == frame && before.Rip >= start && before.Rip < end) {
                if (!into || (before.Rip == backFrom && k.Rip == backTo)) {
                    Stop s = runOffLine(line, start, end, frame);
                    if (s == Stop::Caught) return intoHandler();
                    if (s != Stop::Line) return s;
                    k = context();
                    if (k.Rsp > frame && (k.Rip < start || k.Rip >= end)) return returned(k);
                    return Stop::Line;
                }
                if (!backFrom) { backFrom = before.Rip; backTo = k.Rip; }
            }
        }
        else if (k.Rsp == frame) {                                  // a jump into another function (a tail call)
            Sym other = symbolAt(k.Rip);
            if (!other.ok) continue;
            start = other.start; end = other.start + (other.size ? other.size : 1);
            backFrom = backTo = 0;
            if (into && hasSource(k.Rip)) return Stop::Entry;
        }
    }
    say("the step gave up after %d instructions\n", n);
    return Stop::Line;
}

// cdb's gu: on to the caller, just after the call; out of a catch funclet, on out of the function it is part of; a
// throw that the function or a caller catches stops on the handler's first line (1.6)
static Stop stepOut()
{
    DWORD64 ret = 0, rsp = 0;
    if (!callerOf(ret, rsp)) return runOn();
    bool fromCatch = isCatchFunclet(context().Rip);
    CatchWatch watch(context().Rsp);
    Stop s = runTo(ret, context().Rsp);
    if (s == Stop::Caught) return intoHandler();
    if (s == Stop::Line && !hasSource(context().Rip)) {
        if (fromCatch) return pastCatch(true);
        endCatchWatch();
        return runOn();
    }
    return s;
}

// ---- types and values (dbghelp's type information) --------------------------------------------------
enum { TagUDT = 11, TagEnum = 12, TagFunctionType = 13, TagPointer = 14, TagArray = 15, TagBase = 16, TagTypedef = 17, TagBaseClass = 18, TagData = 7 };
static DWORD64 typeModule = 0;

static DWORD tagOf(ULONG t) { DWORD tag = 0; SymGetTypeInfo(process, typeModule, t, TI_GET_SYMTAG, &tag); return tag; }
static ULONG64 lengthOf(ULONG t) { ULONG64 n = 0; SymGetTypeInfo(process, typeModule, t, TI_GET_LENGTH, &n); return n; }
static ULONG targetOf(ULONG t) { DWORD to = 0; SymGetTypeInfo(process, typeModule, t, TI_GET_TYPEID, &to); return to; }

static std::string symName(ULONG t)
{
    WCHAR* name = NULL;
    if (!SymGetTypeInfo(process, typeModule, t, TI_GET_SYMNAME, &name) || !name) return std::string();
    std::string s = utf8(name);
    LocalFree(name);
    return s;
}

static ULONG plain(ULONG t)
{
    for (int i = 0; i < 16 && tagOf(t) == TagTypedef; i++) t = targetOf(t);
    return t;
}

static std::string baseName(ULONG t)
{
    DWORD bt = 0;
    SymGetTypeInfo(process, typeModule, t, TI_GET_BASETYPE, &bt);
    ULONG64 n = lengthOf(t);
    switch (bt) {
    case 1: return "void";
    case 2: return n == 1 ? "char" : "char" + std::to_string(n * 8);
    case 3: return "wchar_t";
    case 6: return n == 1 ? "signed char" : n == 2 ? "short" : n == 4 ? "int" : "int64";
    case 7: return n == 1 ? "unsigned char" : n == 2 ? "unsigned short" : n == 4 ? "unsigned int" : "unsigned int64";
    case 8: return n == 4 ? "float" : n == 8 ? "double" : "long double";
    case 10: return "bool";
    case 13: return n == 8 ? "int64" : "long";
    case 14: return n == 8 ? "unsigned int64" : "unsigned long";
    case 31: return "HRESULT";
    case 32: return "char16_t";
    case 33: return "char32_t";
    case 34: return "char8_t";
    default: return "base" + std::to_string(n * 8);
    }
}

static bool memberOf(ULONG udt, const std::string& name, ULONG& type, DWORD& offset);
static bool shalimarArray(ULONG t, ULONG& element, DWORD& countAt, DWORD& dataAt);

// a C++ reference, or a Shalimar parameter passed by reference: shown and used as what it refers to
static bool isReference(ULONG t) { BOOL r = FALSE; return tagOf(t) == TagPointer && SymGetTypeInfo(process, typeModule, t, TI_GET_IS_REFERENCE, &r) && r; }

static std::string typeName(ULONG t)
{
    switch (tagOf(t)) {
    case TagPointer: {
        // a Shalimar array variable holds a pointer to the runtime's descriptor: its type is the array's ("int[]")
        ULONG el; DWORD countAt, dataAt;
        if (shalimarArray(targetOf(t), el, countAt, dataAt)) return symName(plain(targetOf(t)));
        return typeName(targetOf(t)) + (isReference(t) ? " &" : " *");
    }
    case TagArray: {
        DWORD count = 0;
        SymGetTypeInfo(process, typeModule, t, TI_GET_COUNT, &count);
        return typeName(targetOf(t)) + " [" + std::to_string(count) + "]";
    }
    case TagBase: return baseName(t);
    case TagUDT: { DWORD kind = 0; SymGetTypeInfo(process, typeModule, t, TI_GET_UDTKIND, &kind); return std::string(kind == 1 ? "class " : kind == 2 ? "union " : "struct ") + symName(t); }
    case TagEnum: return "enum " + symName(t);
    case TagTypedef: return symName(t);
    case TagFunctionType: return "<function>";
    default: return "?";
    }
}

static std::vector<ULONG> childrenOf(ULONG t)
{
    std::vector<ULONG> kids;
    DWORD count = 0;
    if (!SymGetTypeInfo(process, typeModule, t, TI_GET_CHILDRENCOUNT, &count) || count == 0) return kids;
    std::vector<BYTE> buffer(sizeof(TI_FINDCHILDREN_PARAMS) + count * sizeof(ULONG));
    TI_FINDCHILDREN_PARAMS* p = reinterpret_cast<TI_FINDCHILDREN_PARAMS*>(buffer.data());
    p->Count = count;
    p->Start = 0;
    if (!SymGetTypeInfo(process, typeModule, t, TI_FINDCHILDREN, p)) return kids;
    for (DWORD i = 0; i < count; i++) kids.push_back(p->ChildId[i]);
    return kids;
}

// a Shalimar array: the runtime's descriptor {count, element, data}, which Compiler-Si's CodeView names by
// the array's own type ("int[]", "real[][]"); where its count is, and what its data points at
static bool shalimarArray(ULONG t, ULONG& element, DWORD& countAt, DWORD& dataAt)
{
    t = plain(t);
    if (tagOf(t) != TagUDT) return false;
    std::string name = symName(t);
    if (name.size() < 3 || name.compare(name.size() - 2, 2, "[]") != 0) return false;
    ULONG countType = 0, kindType = 0, dataType = 0;
    DWORD kindAt = 0;
    if (!memberOf(t, "count", countType, countAt) || !memberOf(t, "element", kindType, kindAt) || !memberOf(t, "data", dataType, dataAt)) return false;
    if (tagOf(plain(dataType)) != TagPointer) return false;
    element = targetOf(plain(dataType));
    return true;
}

static unsigned long long unsignedAt(DWORD64 at, ULONG type)
{
    size_t n = static_cast<size_t>(lengthOf(plain(type)));
    unsigned long long v = 0;
    if (n == 0 || n > 8 || !readMemory(at, &v, n)) return 0;
    return v;
}

// cpp11's containers, by the names of its include folder (in std, or bare as cpp11 1.29 names them) and the
// members they keep: vector<T> {items_, size_}, initializer_list<T> {first_, count_}, basic_string<C>
// {heap_, len_, small_} - where the elements are, how many, and of what type
enum class Holds { Nothing, Elements, Text };

static Holds container(ULONG t, DWORD64 at, ULONG& element, DWORD64& first, unsigned long long& count)
{
    t = plain(t);
    BYTE probe = 0;
    if (tagOf(t) != TagUDT || !readMemory(at, &probe, 1)) return Holds::Nothing;     // not there: shown member by member, unreadable
    std::string name = symName(t);
    if (name.compare(0, 5, "std::") == 0) name = name.substr(5);
    ULONG a = 0, b = 0, c = 0;
    DWORD ao = 0, bo = 0, co = 0;
    if (name.compare(0, 7, "vector<") == 0 && memberOf(t, "items_", a, ao) && memberOf(t, "size_", b, bo) && tagOf(plain(a)) == TagPointer) {
        element = targetOf(plain(a)); first = peek64(at + ao); count = unsignedAt(at + bo, b);
        return Holds::Elements;
    }
    if (name.compare(0, 17, "initializer_list<") == 0 && memberOf(t, "first_", a, ao) && memberOf(t, "count_", b, bo) && tagOf(plain(a)) == TagPointer) {
        element = targetOf(plain(a)); first = peek64(at + ao); count = unsignedAt(at + bo, b);
        return Holds::Elements;
    }
    if (name.compare(0, 13, "basic_string<") == 0 && memberOf(t, "heap_", a, ao) && memberOf(t, "len_", b, bo) && memberOf(t, "small_", c, co) && tagOf(plain(a)) == TagPointer) {
        element = targetOf(plain(a));
        DWORD64 heap = peek64(at + ao);
        first = heap ? heap : at + co;
        count = unsignedAt(at + bo, b);
        return Holds::Text;
    }
    return Holds::Nothing;
}

static long long signedOf(const BYTE* b, size_t n)
{
    switch (n) {
    case 1: return static_cast<signed char>(b[0]);
    case 2: { short v; memcpy(&v, b, 2); return v; }
    case 4: { int v; memcpy(&v, b, 4); return v; }
    default: { long long v; memcpy(&v, b, 8); return v; }
    }
}

static unsigned long long unsignedOf(const BYTE* b, size_t n)
{
    unsigned long long v = 0;
    memcpy(&v, b, n < 8 ? n : 8);
    return v;
}

static std::string formatValue(ULONG t, DWORD64 at, int depth, bool compact);
static std::string whatText(ULONG t, DWORD64 at);

static std::string pointerText(DWORD64 p) { return "0x" + hex64(p); }

static std::string quoted(DWORD64 at, size_t most)
{
    std::string s;
    for (size_t i = 0; i < most; i++) {
        char ch = 0;
        if (!readMemory(at + i, &ch, 1)) return s.empty() ? std::string() : "\"" + s + "\"";
        if (ch == 0) break;
        if (ch == '\n') s += "\\n"; else if (ch == '"') s += "\\\""; else if (static_cast<unsigned char>(ch) < 32) s += '.'; else s += ch;
        if (i + 1 == most) s += "...";
    }
    return "\"" + s + "\"";
}

// `count` units of text at `at`, one byte (UTF-8 as it is) or two (UTF-16) each, quoted as quoted() quotes
static std::string textAt(DWORD64 at, unsigned long long count, size_t unit)
{
    unsigned long long most = count < 256 ? count : 256;
    std::string s;
    for (unsigned long long i = 0; i < most; i++) {
        unsigned v = 0;
        if (!readMemory(at + i * unit, &v, unit)) return "<memory not readable>";
        if (v == '\n') s += "\\n"; else if (v == '"') s += "\\\""; else if (v < 32) s += '.';
        else if (unit == 1 || v < 128) s += static_cast<char>(v);
        else s += utf8(std::wstring(1, static_cast<wchar_t>(v)));
    }
    if (count > most) s += "...";
    return "\"" + s + "\"";
}

// `count` elements of type `element` from `at`, as an array shows them: {5, 7, 13}, a char array as text
static std::string elements(ULONG element, DWORD64 at, unsigned long long count, int depth, bool compact)
{
    ULONG el = plain(element);
    ULONG64 size = lengthOf(el);
    if (tagOf(el) == TagBase && size == 1) { std::string q = quoted(at, static_cast<size_t>(count < 256 ? count : 256)); return q.empty() ? "<memory not readable>" : q; }
    if (depth > 2) return "{...}";
    const char* sep = compact ? "," : ", ";
    std::string s = "{";
    for (unsigned long long i = 0; i < count && i < 8; i++) { if (i) s += sep; s += formatValue(el, at + i * size, depth + 1, compact); }
    if (count > 8) s += std::string(sep) + "...";
    return s + "}";
}

static std::string formatValue(ULONG t, DWORD64 at, int depth, bool compact)
{
    const char* sep = compact ? "," : ", ";
    ULONG p = plain(t);
    DWORD tag = tagOf(p);
    if (isReference(p)) { DWORD64 to = peek64(at); return to ? formatValue(targetOf(p), to, depth, compact) : pointerText(0); }
    // what a language's own types hold, as it shows them: a Shalimar array (the variable, a pointer to the
    // runtime's descriptor, or the descriptor itself) by its elements; cpp11's containers by what they hold
    {
        ULONG el = 0;
        DWORD countAt = 0, dataAt = 0;
        DWORD64 descriptor = 0;
        if (tag == TagPointer && shalimarArray(targetOf(p), el, countAt, dataAt)) descriptor = peek64(at);
        else if (tag == TagUDT && shalimarArray(p, el, countAt, dataAt)) descriptor = at;
        if (descriptor) {
            int count = 0;
            if (!readMemory(descriptor + countAt, &count, 4)) return "<memory not readable>";
            return elements(el, peek64(descriptor + dataAt), count < 0 ? 0 : static_cast<unsigned long long>(count), depth, compact);
        }
        DWORD64 first = 0;
        unsigned long long count = 0;
        Holds holds = tag == TagUDT ? container(p, at, el, first, count) : Holds::Nothing;
        if (holds == Holds::Text) return textAt(first, count, static_cast<size_t>(lengthOf(plain(el)) == 2 ? 2 : 1));
        if (holds == Holds::Elements) return elements(el, first, count, depth, compact);
    }
    ULONG64 n = lengthOf(p);
    BYTE b[16] = { 0 };
    if (tag == TagBase || tag == TagPointer || tag == TagEnum) {
        if (!readMemory(at, b, n < 16 ? static_cast<size_t>(n) : 16)) return "<memory not readable>";
    }
    if (tag == TagBase) {
        DWORD bt = 0;
        SymGetTypeInfo(process, typeModule, p, TI_GET_BASETYPE, &bt);
        char text[96];
        if (bt == 8) {
            if (n == 4) { float f; memcpy(&f, b, 4); snprintf(text, sizeof text, "%.9g", f); }
            else { double d; memcpy(&d, b, 8); snprintf(text, sizeof text, "%.17g", d); }
            return text;
        }
        if (bt == 10) return b[0] ? "true" : "false";
        if ((bt == 2 || (bt == 6 && n == 1)) && n == 1) {
            int v = static_cast<signed char>(b[0]);
            if (v >= 32 && v < 127) snprintf(text, sizeof text, compact ? "%d('%c')" : "%d '%c'", v, v);
            else snprintf(text, sizeof text, "%d", v);
            return text;
        }
        if (bt == 7 || bt == 14 || bt == 3 || bt == 32 || bt == 33 || bt == 34) { snprintf(text, sizeof text, "%llu", unsignedOf(b, static_cast<size_t>(n))); return text; }
        snprintf(text, sizeof text, "%lld", signedOf(b, static_cast<size_t>(n)));
        return text;
    }
    if (tag == TagPointer) {
        DWORD64 v = unsignedOf(b, 8);
        std::string s = pointerText(v);
        ULONG to = plain(targetOf(p));
        if (!compact && tagOf(to) == TagBase && lengthOf(to) == 1 && v) { std::string q = quoted(v, 64); if (!q.empty()) s += " " + q; }
        if (!compact && tagOf(to) == TagFunctionType && v) s += " " + where(v);
        if (!compact && tagOf(to) == TagUDT && v && depth < 2) s += " " + formatValue(to, v, depth + 1, false);
        return s;
    }
    if (tag == TagEnum) {
        long long v = signedOf(b, static_cast<size_t>(n));
        for (ULONG kid : childrenOf(p)) {
            VARIANT var;
            memset(&var, 0, sizeof var);
            if (!SymGetTypeInfo(process, typeModule, kid, TI_GET_VALUE, &var)) continue;
            long long k = var.vt == VT_I8 ? var.llVal : var.vt == VT_UI8 ? static_cast<long long>(var.ullVal) : var.vt == VT_I2 ? var.iVal : var.vt == VT_UI2 ? var.uiVal :
                          var.vt == VT_I1 ? var.cVal : var.vt == VT_UI1 ? var.bVal : var.vt == VT_UI4 ? static_cast<long long>(var.ulVal) : var.lVal;
            if (k == v) return compact ? symName(kid) + "(" + std::to_string(v) + ")" : symName(kid) + " (" + std::to_string(v) + ")";
        }
        return std::to_string(v);
    }
    if (tag == TagArray) {
        DWORD count = 0;
        SymGetTypeInfo(process, typeModule, p, TI_GET_COUNT, &count);
        ULONG el = plain(targetOf(p));
        ULONG64 size = lengthOf(el);
        if (tagOf(el) == TagBase && size == 1) { std::string q = quoted(at, count < 64 ? count : 64); return q.empty() ? "<memory not readable>" : q; }
        if (depth > 2) return "{...}";
        std::string s = "{";
        for (DWORD i = 0; i < count && i < 8; i++) { if (i) s += sep; s += formatValue(el, at + i * size, depth + 1, compact); }
        if (count > 8) s += std::string(sep) + "...";
        return s + "}";
    }
    if (tag == TagUDT) {
        if (depth > 2) return "{...}";
        std::string s = "{";
        int shown = 0;
        for (ULONG kid : childrenOf(p)) {
            DWORD kt = tagOf(kid);
            if (kt != TagData && kt != TagBaseClass) continue;
            DWORD kind = 0;
            if (kt == TagData && (!SymGetTypeInfo(process, typeModule, kid, TI_GET_DATAKIND, &kind) || kind != 7)) continue;     // members only
            DWORD off = 0;
            SymGetTypeInfo(process, typeModule, kid, TI_GET_OFFSET, &off);
            if (shown == 8) { s += std::string(sep) + "..."; break; }
            if (shown++) s += sep;
            ULONG kidType = targetOf(kid) ? targetOf(kid) : kid;
            s += symName(kt == TagBaseClass ? kidType : kid) + "=" + formatValue(kidType, at + off, depth + 1, compact);
        }
        s += "}";
        if (!compact && depth <= 1) { std::string w = whatText(p, at); if (!w.empty()) s += " what(): " + w; }
        return s;
    }
    return "?";
}

// ---- an unhandled C++ exception: what was thrown ------------------------------------------------------
// The Microsoft C++ ABI's raise, as cl's runtime and GRIDE's (grt) both make it: code e06d7363 with four words - a
// magic number, the thrown object, its ThrowInfo, and the image its offsets count from. The ThrowInfo's catchable
// types are the thrown type first, then the types a catch may take it as (its public bases); each one's
// TypeDescriptor holds the decorated name (".?AVruntime_error@std@@") and the subobject's place in the object.
// what() is read, not called (a stopped program runs nothing for its debugger): the text std::exception keeps
// ({vftable, {what, doFree}}, as vcruntime and cpp11's <exception> lay it out, the Microsoft runtime's classes
// filling it), and else, for cpp11's <stdexcept> classes, which keep theirs in a std::string msg_ after the
// std::exception, that string - by the program's types where its PDB is here, by that layout where it is not
struct Catchable { std::string decorated; int mdisp = 0, pdisp = -1; };

// a C string in the program, `most` bytes at most
static std::string cString(DWORD64 at, size_t most)
{
    std::string s;
    for (char ch = 0; s.size() < most && readMemory(at + s.size(), &ch, 1) && ch; ) s += ch;
    return s;
}

// a decorated type name as the program spells it: "std::runtime_error", "int", "char const *"
static std::string undecoratedType(const std::string& d)
{
    if (d.size() < 2 || d[0] != '.') return d;
    char b[1024] = "";
    // UNDNAME_32_BIT_DECODE | UNDNAME_NAME_ONLY | 0x2000 (a type's name alone); a pointer comes as "char * __ptr64"
    if (!UnDecorateSymbolName(d.c_str() + 1, b, sizeof b, UNDNAME_32_BIT_DECODE | UNDNAME_NAME_ONLY | 0x2000) || !b[0]) return d;
    std::string s = b;
    for (size_t at; (at = s.find(" __ptr64")) != std::string::npos; ) s.erase(at, 8);
    return s;
}

// a name read from the program, fit for one line of the answers: a control character as '.', as quoted() has it
// (a TypeDescriptor a program made itself may hold anything - a new line would make lines of the stop's one)
static std::string oneLine(std::string s)
{
    for (char& ch : s) if (static_cast<unsigned char>(ch) < 32 || ch == 127) ch = '.';
    return s;
}

// the message a cpp11 <stdexcept> object keeps in its msg_, the std::exception subobject at `base`; "" where unread
static std::string stdexceptMessage(const std::string& decorated, DWORD64 base, DWORD64 image)
{
    static const char* const family[] = { "logic_error", "domain_error", "invalid_argument", "length_error", "out_of_range",
                                          "runtime_error", "range_error", "overflow_error", "underflow_error" };
    std::string name;
    for (const char* f : family) if (decorated == std::string(".?AV") + f + "@std@@") name = std::string("std::") + f;
    if (name.empty()) return std::string();
    // by the program's types: the class's msg_, a string container() reads
    char buffer[sizeof(SYMBOL_INFO) + 1024];
    SYMBOL_INFO* info = reinterpret_cast<SYMBOL_INFO*>(buffer);
    memset(buffer, 0, sizeof buffer);
    info->SizeOfStruct = sizeof(SYMBOL_INFO);
    info->MaxNameLen = 1023;
    if (SymGetTypeFromName(process, image, name.c_str(), info)) {
        typeModule = image;
        ULONG type = 0, element = 0;
        DWORD offset = 0;
        DWORD64 first = 0;
        unsigned long long count = 0;
        if (!memberOf(info->TypeIndex, "msg_", type, offset)) return std::string();
        if (container(type, base + offset, element, first, count) != Holds::Text || lengthOf(plain(element)) != 1) return std::string();
        std::string q = textAt(first, count, 1);
        return q[0] == '"' ? q : std::string();
    }
    // with no PDB: cpp11's layout - the std::exception's 24 bytes, then msg_'s heap_, len_, cap_ and its small_[16]
    DWORD64 heap = peek64(base + 24), length = peek64(base + 32), capacity = peek64(base + 40);
    if (heap ? length > capacity || capacity > (1u << 24) : length > 15) return std::string();
    std::string q = textAt(heap ? heap : base + 48, length, 1);
    return q[0] == '"' ? q : std::string();
}

// **what() of a std::exception, or of a <stdexcept> class from it, at `at`** (1.5, the full-scale audit's D21 a), as dv
// shows a caught exception: its class is the one its vftable is named for, and its text is read as a thrown one's is -
// the text std::exception keeps, or the msg_ of cpp11's <stdexcept> classes. "" where it is none of those.
static std::string whatText(ULONG t, DWORD64 at)
{
    std::string named = typeName(t);
    for (const char* kind : { "class ", "struct " }) if (named.compare(0, strlen(kind), kind) == 0) named = named.substr(strlen(kind));
    if (named.compare(0, 5, "std::") != 0) return std::string();
    DWORD64 module = typeModule;
    DWORD64 table = peek64(at);
    Sym s = symbolAt(table);
    const std::string mark = "::`vftable'";
    std::string dynamic = named;
    if (s.ok && s.start == table && s.name.size() > mark.size() && s.name.compare(s.name.size() - mark.size(), mark.size(), mark) == 0)
        dynamic = s.name.substr(0, s.name.size() - mark.size());
    if (dynamic.compare(0, 5, "std::") != 0 || dynamic.find(':', 5) != std::string::npos) return std::string();
    std::string q;
    if (dynamic == "std::exception" || named == "std::exception") { DWORD64 what = peek64(at + 8); q = what ? quoted(what, 200) : std::string(); }
    DWORD64 image = table ? SymGetModuleBase64(process, table) : 0;
    if (q.empty() && image) q = stdexceptMessage(".?AV" + dynamic.substr(5) + "@std@@", at, image);
    typeModule = module;
    return q;
}

// " - thrown: <type>", with ", what(): \"...\"" for a std::exception whose text is read and ", the text: \"...\""
// for a char pointer; "" for an exception that is no C++ throw
static std::string thrownText(const EXCEPTION_RECORD& x)
{
    if (x.ExceptionCode != 0xE06D7363 || x.NumberParameters < 4) return std::string();
    ULONG_PTR magic = x.ExceptionInformation[0];
    if (magic != 0x19930520 && magic != 0x19930521 && magic != 0x19930522 && magic != 0x01994000) return std::string();
    DWORD64 object = x.ExceptionInformation[1], throwInfo = x.ExceptionInformation[2], image = x.ExceptionInformation[3];
    struct { DWORD attributes; int unwind, forwardCompat, catchables; } ti;
    int count = 0;
    if (!throwInfo || !image || !readMemory(throwInfo, &ti, sizeof ti) || !readMemory(image + ti.catchables, &count, 4) || count < 1 || count > 256) return std::string();
    std::vector<Catchable> types;
    for (int i = 0; i < count; i++) {
        int at = 0;
        struct { DWORD properties; int type, mdisp, pdisp, vdisp, size, copy; } ct;
        if (!readMemory(image + ti.catchables + 4 + 4 * static_cast<DWORD64>(i), &at, 4) || !readMemory(image + at, &ct, sizeof ct)) break;
        Catchable c;
        c.decorated = cString(image + ct.type + 16, 512);       // the TypeDescriptor's name, after its two pointers
        c.mdisp = ct.mdisp;
        c.pdisp = ct.pdisp;
        types.push_back(c);
    }
    if (types.empty() || types[0].decorated.empty()) return std::string();
    const std::string& exact = types[0].decorated;
    // a pointer to const: the ThrowInfo says the const, the type's name may not (cpp11's string literal is ".PEAD"
    // with the const, its wide one ".PEA_W"; cl throws one as char *, its ThrowInfo has no const, and it is shown
    // as cl has it). The name is read as the pointer to const it is: ".PEB..." for ".PEA..."
    std::string named = exact;
    if ((ti.attributes & 1) && named.compare(0, 4, ".PEA") == 0) named[3] = 'B';
    std::string type = oneLine(undecoratedType(named));
    std::string said = " - thrown: " + type;
    if (exact == ".PEAD" || exact == ".PEBD") {
        DWORD64 text = peek64(object);
        std::string q = text ? quoted(text, 200) : std::string();
        return q.empty() ? said : said + ", the text: " + q;
    }
    for (const Catchable& c : types) {
        if (c.decorated != ".?AVexception@std@@" || c.pdisp >= 0) continue;
        DWORD64 base = object + static_cast<DWORD64>(static_cast<long long>(c.mdisp));
        DWORD64 what = peek64(base + 8);
        std::string q = what ? quoted(what, 200) : std::string();
        for (size_t i = 0; q.empty() && i < types.size(); i++) q = stdexceptMessage(types[i].decorated, object + static_cast<DWORD64>(static_cast<long long>(types[i].mdisp)), image);
        if (!q.empty()) said += ", what(): " + q;
        break;
    }
    return said;
}

// ---- frames ---------------------------------------------------------------------------------------
struct Frame { CONTEXT c; DWORD64 pc = 0; };
static std::vector<Frame> frames;
static size_t currentFrame = 0;
static bool framesRead = false;

static void readFrames()
{
    if (framesRead) return;
    framesRead = true;
    frames.clear();
    CONTEXT c = context();
    STACKFRAME64 f;
    memset(&f, 0, sizeof f);
    f.AddrPC.Offset = c.Rip; f.AddrPC.Mode = AddrModeFlat;
    f.AddrFrame.Offset = c.Rbp; f.AddrFrame.Mode = AddrModeFlat;
    f.AddrStack.Offset = c.Rsp; f.AddrStack.Mode = AddrModeFlat;
    for (int n = 0; n < 64; n++) {
        if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, thread, &f, &c, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL)) break;
        if (f.AddrPC.Offset == 0) break;
        Frame fr;
        fr.c = c;
        fr.pc = f.AddrPC.Offset;
        frames.push_back(fr);
    }
    if (frames.empty()) { Frame fr; fr.c = c; fr.pc = c.Rip; frames.push_back(fr); }
}

static void forgetFrames() { framesRead = false; currentFrame = 0; }

static const Frame& frameNow()
{
    readFrames();
    if (currentFrame >= frames.size()) currentFrame = 0;
    return frames[currentFrame];
}

// the address to look scopes up at: a caller's return address can be past its call's line
static DWORD64 scopeAddress(size_t i) { readFrames(); return i == 0 ? frames[0].pc : frames[i].pc - 1; }

static std::string frameLine(size_t i)
{
    readFrames();
    const Frame& f = frames[i];
    DWORD64 ret = i + 1 < frames.size() ? frames[i + 1].pc : 0;
    std::string s = hex64(f.c.Rsp) + " " + hex64(ret) + "     " + where(f.pc);
    Line l = lineAt(scopeAddress(i));
    if (l.ok) s += " [" + l.file + " @ " + std::to_string(l.number) + "]";
    return s;
}

// ---- locals ---------------------------------------------------------------------------------------
struct Variable { std::string name; ULONG type = 0; DWORD64 mod = 0; DWORD64 at = 0; bool inRegister = false; ULONG reg = 0; std::string place; bool param = false; bool away = false; };

struct Gather { std::vector<Variable>* to; const CONTEXT* c; const char* only; };

static BOOL CALLBACK onLocal(PSYMBOL_INFO s, ULONG, PVOID ctx)
{
    Gather* g = static_cast<Gather*>(ctx);
    if (g->only && strcmp(g->only, s->Name) != 0) return TRUE;
    if (!(s->Flags & (SYMFLAG_LOCAL | SYMFLAG_PARAMETER)) && s->Tag != 7) return TRUE;
    if (!g->only && (s->Name[0] == '.' || s->Name[0] == '$')) return TRUE;     // the compiler's own temporaries (cpp11's .ilbacking0)
    Variable v;
    v.name = s->Name;
    v.type = s->TypeIndex;
    v.mod = s->ModBase;
    v.param = (s->Flags & SYMFLAG_PARAMETER) != 0;
    char b[64];
    if (s->Flags & SYMFLAG_REGISTER) { v.inRegister = true; v.reg = s->Register; v.place = std::string("@") + cvRegisterName(s->Register); }
    else if (s->Flags & SYMFLAG_REGREL) {
        v.at = cvRegister(*g->c, s->Register) + s->Address;
        long long off = static_cast<long long>(static_cast<LONG>(s->Address));
        snprintf(b, sizeof b, "@%s%s0x%llx", cvRegisterName(s->Register), off < 0 ? "-" : "+", static_cast<unsigned long long>(off < 0 ? -off : off));
        v.place = b;
    }
    else if (s->Flags & SYMFLAG_FRAMEREL) {
        v.at = g->c->Rbp + s->Address;
        long long off = static_cast<long long>(static_cast<LONG>(s->Address));
        snprintf(b, sizeof b, "@rbp%s0x%llx", off < 0 ? "-" : "+", static_cast<unsigned long long>(off < 0 ? -off : off));
        v.place = b;
    }
    // **Named in the scope, with no place here** (1.5, D7): an optimised program's local that no register holds where
    // it stopped - an S_LOCAL whose ranges do not cover the address, or that has none. dbghelp gives it no flag and
    // address 0; before, it was shown as a static at 0, "<memory not readable>"
    else if (s->Address == 0 && (s->Flags & (SYMFLAG_LOCAL | SYMFLAG_PARAMETER))) { v.away = true; v.place = "optimised"; }
    else { v.at = s->Address; v.place = "static"; }
    g->to->push_back(v);
    return TRUE;
}

static std::vector<Variable> localsOf(size_t frame, const char* only)
{
    std::vector<Variable> found;
    readFrames();
    if (frame >= frames.size()) return found;
    const CONTEXT& c = frames[frame].c;
    IMAGEHLP_STACK_FRAME f;
    memset(&f, 0, sizeof f);
    f.InstructionOffset = scopeAddress(frame);
    f.FrameOffset = c.Rbp;
    f.StackOffset = c.Rsp;
    SymSetContext(process, &f, NULL);
    Gather g = { &found, &c, only };
    SymEnumSymbols(process, 0, only ? only : NULL, onLocal, &g);
    return found;
}

static std::string valueOf(const Variable& v, bool compact)
{
    typeModule = v.mod;
    if (v.away) return "<optimised away>";
    if (v.inRegister) return formatValue(v.type, holdRegister(cvRegister(frameNow().c, v.reg)), 0, compact);
    return formatValue(v.type, v.at, 0, compact);
}

// ---- ?? expressions, breakpoints' conditions, db's address: common\debug\Expr.cpp over the program (1.8) -------
// The one C evaluator the sim6747/vm6747 shell reads its print and break ... if with (the full-scale audit's D17):
// arithmetic, comparisons, logic, casts to the basic types and to pointers, sizeof, . -> [] * &, over the frame's
// locals and parameters, the program's globals, the members of this, @rax ... @r15, @rip, @rsp, @rbp and @efl, and
// the program's memory. Until 1.7 ?? took names, . -> [] * & and numbers only: a == 25 was "Syntax error".
namespace expr = gride::expr;

static expr::Model exprModel()
{
    expr::Model m;
    m.pointerSize = 8; m.longSize = 4; m.longDoubleSize = 8; m.sizeTSize = 8; m.charSigned = true;
    return m;
}

// the evaluator's type for one of the PDB's: hosted, so that a value of it is shown by formatValue as dv shows it
static std::map<std::pair<DWORD64, ULONG>, expr::TypeRef> exprTypes;

static expr::TypeRef typeFrom(DWORD64 mod, ULONG t)
{
    const std::pair<DWORD64, ULONG> key(mod, t);
    std::map<std::pair<DWORD64, ULONG>, expr::TypeRef>::const_iterator known = exprTypes.find(key);
    if (known != exprTypes.end()) return known->second;
    std::shared_ptr<expr::Type> made = std::make_shared<expr::Type>();
    exprTypes[key] = made;
    typeModule = mod;
    made->name = typeName(t);
    made->size = lengthOf(t);
    switch (tagOf(t)) {
    case TagTypedef: {
        const std::string name = made->name;
        expr::TypeRef to = typeFrom(mod, targetOf(t));
        *made = *to;
        made->name = name;
        break;
    }
    case TagBase: {
        DWORD bt = 0;
        SymGetTypeInfo(process, mod, t, TI_GET_BASETYPE, &bt);
        made->kind = expr::Type::Integer;
        if (bt == 1) made->kind = expr::Type::Void;
        else if (bt == 8) { made->kind = expr::Type::Real; made->isSigned = true; }
        else if (bt == 10) made->kind = expr::Type::Bool;
        else if (bt == 2 || bt == 6 || bt == 13 || bt == 31) { made->isSigned = true; made->isChar = made->size == 1; }
        else if (bt == 7 || bt == 14 || bt == 34) made->isChar = made->size == 1;
        break;
    }
    case TagPointer: {
        made->kind = expr::Type::Pointer;
        made->size = 8;
        made->isReference = isReference(t);
        expr::TypeRef to = typeFrom(mod, targetOf(t));
        made->target = to;
        break;
    }
    case TagArray: {
        DWORD count = 0;
        SymGetTypeInfo(process, mod, t, TI_GET_COUNT, &count);
        made->kind = expr::Type::Array;
        made->count = count;
        expr::TypeRef to = typeFrom(mod, targetOf(t));
        made->target = to;
        break;
    }
    case TagUDT: made->kind = expr::Type::Record; break;
    case TagEnum: made->kind = expr::Type::Enum; made->isSigned = true; break;
    case TagFunctionType: made->kind = expr::Type::Function; break;
    default: made->kind = expr::Type::Other; break;
    }
    made->hosted = true; made->host = t; made->hostModule = mod;
    typeModule = mod;
    return made;
}

// a type's name as dv and ?? say it: the PDB's for its own, int64 for long long
static std::string cdbName(const expr::TypeRef& t)
{
    if (!t) return "?";
    if (t->hosted) { typeModule = t->hostModule; return typeName(static_cast<ULONG>(t->host)); }
    if (t->kind == expr::Type::Pointer && t->target) return cdbName(t->target) + " *";
    if (t->name == "long long") return "int64";
    if (t->name == "unsigned long long") return "unsigned int64";
    return t->name;
}

static bool memberOf(ULONG udt, const std::string& name, ULONG& type, DWORD& offset)
{
    for (ULONG kid : childrenOf(plain(udt))) {
        DWORD kt = tagOf(kid);
        DWORD off = 0;
        SymGetTypeInfo(process, typeModule, kid, TI_GET_OFFSET, &off);
        if (kt == TagData && symName(kid) == name) { type = targetOf(kid); offset = off; return true; }
        if (kt == TagBaseClass) {
            ULONG t2; DWORD o2;
            if (memberOf(targetOf(kid) ? targetOf(kid) : kid, name, t2, o2)) { type = t2; offset = off + o2; return true; }
        }
    }
    return false;
}

// the program as the evaluator asks for it, in the frame .frame chose (frame 0 for a breakpoint's condition)
class Program : public expr::Host {
public:
    explicit Program(const std::string& text = std::string()) : text_(text) {}

    expr::Model model() const override { return exprModel(); }

    // a local or parameter of the frame (one the compiler keeps in a register too, read through holdRegister), a
    // global, a member of *this as a member function sees it
    bool variable(const std::string& name, expr::Value& got) override
    {
        std::vector<Variable> vs = localsOf(currentFrame, name.c_str());
        if (!vs.empty()) {
            if (vs[0].away) { got.error = name + " is <optimised away> here"; return false; }
            got.lvalue = true;
            got.type = typeFrom(vs[0].mod, vs[0].type);
            if (vs[0].inRegister) { got.held = true; got.address = holdRegister(cvRegister(frameNow().c, vs[0].reg)); }
            else got.address = vs[0].at;
            return true;
        }
        char buffer[sizeof(SYMBOL_INFO) + 1024];
        SYMBOL_INFO* sym = reinterpret_cast<SYMBOL_INFO*>(buffer);
        memset(buffer, 0, sizeof buffer);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 1023;
        if (SymFromName(process, name.c_str(), sym) && sym->TypeIndex) {
            got.lvalue = true; got.type = typeFrom(sym->ModBase, sym->TypeIndex); got.address = sym->Address;
            return true;
        }
        std::vector<Variable> self = localsOf(currentFrame, "this");
        if (!self.empty() && !self[0].away) {
            typeModule = self[0].mod;
            DWORD64 obj = self[0].inRegister ? cvRegister(frameNow().c, self[0].reg) : peek64(self[0].at);
            ULONG t; DWORD off;
            if (memberOf(targetOf(plain(self[0].type)), name, t, off)) {
                got.lvalue = true; got.type = typeFrom(self[0].mod, t); got.address = obj + off;
                return true;
            }
        }
        // no local, parameter, global or member of this here: what a watch of another function's variable says
        got.error = name == text_ ? "not in scope here" : name + " is not in scope here";
        return false;
    }

    // @rax ... @r15, @rip, @rsp, @rbp, @efl: the selected frame's, an unsigned int64
    bool registerNamed(const std::string& name, expr::Value& got) override
    {
        std::string n = name;
        for (char& ch : n) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        const CONTEXT& c = frameNow().c;
        static const char* const names[] = { "rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15" };
        DWORD64 v = 0;
        bool found = false;
        for (ULONG r = 0; r < 16 && !found; r++) if (n == names[r]) { v = cvRegister(c, 328 + r); found = true; }
        if (n == "rip") { v = c.Rip; found = true; }
        if (n == "efl") { v = c.EFlags; found = true; }
        if (!found) return false;
        got.type = expr::basicType("unsigned long long", exprModel());
        got.bits = v;
        return true;
    }

    // struct account, account, a typedef's name, a class's
    expr::TypeRef typeNamed(const std::string& name) override
    {
        std::string n = name;
        for (const char* tag : { "struct ", "class ", "union ", "enum " })
            if (n.compare(0, strlen(tag), tag) == 0) { n = trim(n.substr(strlen(tag))); break; }
        char buffer[sizeof(SYMBOL_INFO) + 1024];
        SYMBOL_INFO* sym = reinterpret_cast<SYMBOL_INFO*>(buffer);
        memset(buffer, 0, sizeof buffer);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 1023;
        if (!SymGetTypeFromName(process, exeBase, n.c_str(), sym) || !sym->TypeIndex) return nullptr;
        return typeFrom(sym->ModBase ? sym->ModBase : exeBase, sym->TypeIndex);
    }

    bool member(const expr::Type& record, const std::string& name, uint64_t& offset, expr::TypeRef& type) override
    {
        if (!record.hosted) return false;
        typeModule = record.hostModule;
        ULONG mt = 0; DWORD off = 0;
        if (!memberOf(static_cast<ULONG>(record.host), name, mt, off)) return false;
        offset = off;
        type = typeFrom(record.hostModule, mt);
        return true;
    }

    // the program's own bytes, where a breakpoint is planted too (as sayStop shows them)
    bool read(uint64_t address, void* to, size_t n) override
    {
        if (!readMemory(address, to, n)) return false;
        for (size_t i = 0; i < n; i++) {
            std::map<DWORD64, Patch>::const_iterator p = patched.find(address + i);
            if (p != patched.end()) static_cast<BYTE*>(to)[i] = p->second.saved;
        }
        return true;
    }

    // a Shalimar array's element, and a cpp11 vector's, string's or initializer_list's, as the language indexes them
    bool element(const expr::Value& base, int64_t index, expr::Value& got) override
    {
        if (!base.lvalue || !base.type || !base.type->hosted) return false;
        typeModule = base.type->hostModule;
        ULONG t = plain(static_cast<ULONG>(base.type->host));
        ULONG el = 0;
        DWORD countAt = 0, dataAt = 0;
        DWORD64 first = 0;
        unsigned long long count = 0;
        bool shalimar = tagOf(t) == TagPointer && shalimarArray(targetOf(t), el, countAt, dataAt);
        if (shalimar) first = peek64(peek64(base.address) + dataAt);
        if (!shalimar && container(t, base.address, el, first, count) == Holds::Nothing) return false;
        got.lvalue = true;
        got.type = typeFrom(base.type->hostModule, el);
        got.address = first + static_cast<DWORD64>(index * static_cast<long long>(lengthOf(plain(el))));
        return true;
    }

private:
    std::string text_;
};

static std::string couldNot(const expr::Value& v) { return "Couldn't resolve error: " + v.error; }

// ?? x's answer: "type value" - an object of the program's own type as dv shows it, any other value as cdb's ?? shows
// a number ("int 26", "char 65('A')", "unsigned int64 32", "struct account * 0x...")
static std::string shown(const expr::Value& v, expr::Host& host)
{
    if (!v.ok) return couldNot(v);
    if (v.lvalue && v.type && v.type->hosted) {
        typeModule = v.type->hostModule;
        ULONG t = static_cast<ULONG>(v.type->host);
        return typeName(t) + " " + formatValue(t, v.address, 0, true);
    }
    expr::Value r = expr::load(v, host);
    if (!r.ok) return couldNot(r);
    if (r.lvalue) return cdbName(r.type) + " {...}";
    if (r.type->kind == expr::Type::Pointer) return cdbName(r.type) + " " + pointerText(r.bits);
    return cdbName(r.type) + " " + expr::text(r, true);
}

static std::string evaluated(const std::string& text)
{
    Program program(trim(text));
    return shown(expr::evaluate(text, program), program);
}

// ?? a = v: v any expression, converted to a's type as C converts it (until 1.7 a number, a character or true/false)
static std::string assign(const std::string& left, const std::string& right)
{
    Program program(trim(left));
    expr::Value l = expr::evaluate(left, program);
    if (!l.ok) return couldNot(l);
    if (!l.lvalue) return "Couldn't resolve error: not an lvalue";
    if (l.held) return "Couldn't resolve error: a variable the compiler keeps in a register is not set here";
    const expr::Type::Kind k = l.type->kind;
    if (k != expr::Type::Integer && k != expr::Type::Bool && k != expr::Type::Real && k != expr::Type::Enum && k != expr::Type::Pointer)
        return "Couldn't resolve error: only a number, a pointer or an enum can be set here";
    expr::Value r = expr::evaluate(trim(right), program);
    if (!r.ok) return couldNot(r);
    expr::Value c = expr::convert(r, l.type, program);
    if (!c.ok) return couldNot(c);
    size_t n = static_cast<size_t>(l.type->size);
    BYTE b[8] = { 0 };
    if (k == expr::Type::Real && n == 4) { float f = static_cast<float>(c.real); memcpy(b, &f, 4); }
    else if (k == expr::Type::Real) memcpy(b, &c.real, 8);
    else for (size_t i = 0; i < n && i < 8; i++) b[i] = static_cast<BYTE>(c.bits >> (8 * i));
    if (n == 0 || n > 8 || !writeMemory(l.address, b, n)) return "Couldn't resolve error: memory not writable";
    return shown(l, program);
}

// whether breakpoint b, reached now, stops the program: always, with no condition; else where its condition is true in
// the frame it is in - or cannot be evaluated there, which is said first (as gdb stops on such a condition)
static bool conditionHolds(int b)
{
    const Breakpoint& bp = breakpoints[static_cast<size_t>(b)];
    if (bp.condition.empty()) return true;
    forgetFrames();
    Program program;
    expr::Value v = expr::evaluate(bp.condition, program);
    bool yes = false;
    std::string why;
    const bool known = expr::truth(v, program, yes, why);
    forgetFrames();
    if (known) return yes;
    say("Breakpoint %d's condition %s could not be evaluated: %s\n", bp.id, bp.condition.c_str(), (v.ok ? why : v.error).c_str());
    return true;
}

// ---- the answers ------------------------------------------------------------------------------------
static void sayStop(Stop s)
{
    forgetFrames();
    programOutput(s == Stop::Exit);
    if (s == Stop::Exit) {
        sayLine("ntdll!NtTerminateProcess+0x14:");
        return;
    }
    DWORD64 rip = context().Rip;
    // Break All (1.7): cdb's break-in line, and the place of the first frame with source here, which ln, dv and ?? answer for
    if (s == Stop::Paused) {
        say("(%lx.%lx): Break instruction exception - code %08lx (first chance) - paused\n", pid, tid, static_cast<unsigned long>(EXCEPTION_BREAKPOINT));
        readFrames();
        for (size_t i = 0; i < frames.size(); i++) if (hasSource(scopeAddress(i))) { currentFrame = i; break; }
        rip = frames[currentFrame].pc;
    }
    if (s == Stop::Crash) say("(%lx.%lx): %s - code %08lx (!!! second chance !!!)%s\n", pid, tid, exceptionName(crashCode).c_str(), crashCode, crashThrown.c_str());
    if (s == Stop::Breakpoint) {
        say("Breakpoint %d hit\n", hitBreakpoint >= 0 && static_cast<size_t>(hitBreakpoint) < breakpoints.size() ? breakpoints[static_cast<size_t>(hitBreakpoint)].id : 0);
        dropOnce(hitBreakpoint);
        hitBreakpoint = -1;
    }
    // a one-line function stepped into is shown at its line: "+0x0" says the entry is where to stay (cdb's bare
    // "module!function:" would have GRIDE step on to a first statement that is not there)
    say("%s%s:\n", where(rip).c_str(), s == Stop::Entry ? "+0x0" : "");
    BYTE code[8] = { 0 };
    readMemory(rip, code, sizeof code);
    for (size_t i = 0; i < sizeof code; i++) { auto at = patched.find(rip + i); if (at != patched.end()) code[i] = at->second.saved; }
    say("%s %02x%02x%02x%02x\n", hex64(rip).c_str(), code[0], code[1], code[2], code[3]);
}

static void sayWhere()
{
    if (exited) { sayLine("No runnable debuggees"); return; }
    DWORD64 a = scopeAddress(currentFrame);
    Line l = lineAt(a);
    if (l.ok) say("%s(%lu)\n", l.file.c_str(), l.number);
    Sym s = symbolAt(frameNow().pc);
    if (s.ok) say("(%s)   %s\n", hex64(s.start).c_str(), where(frameNow().pc).c_str());
}

static void sayStack()
{
    readFrames();
    sayLine("Child-SP          RetAddr               Call Site");
    for (size_t i = 0; i < frames.size(); i++) sayLine(frameLine(i));
}

static void sayLocals()
{
    std::vector<Variable> vs = localsOf(currentFrame, NULL);
    if (vs.empty()) { sayLine("Unable to enumerate locals"); return; }
    for (const Variable& v : vs) {
        typeModule = v.mod;
        std::string at = v.inRegister ? std::string("@") + cvRegisterName(v.reg) : v.away ? std::string("@none") : hex64(v.at);
        say("%s %s %s %s = %s\n", at.c_str(), v.place.c_str(), typeName(v.type).c_str(), v.name.c_str(), valueOf(v, false).c_str());
    }
}

static void sayRegisters()
{
    const CONTEXT& c = frameNow().c;
    say("rax=%016llx rbx=%016llx rcx=%016llx\n", c.Rax, c.Rbx, c.Rcx);
    say("rdx=%016llx rsi=%016llx rdi=%016llx\n", c.Rdx, c.Rsi, c.Rdi);
    say("rip=%016llx rsp=%016llx rbp=%016llx\n", c.Rip, c.Rsp, c.Rbp);
    say(" r8=%016llx  r9=%016llx r10=%016llx\n", c.R8, c.R9, c.R10);
    say("r11=%016llx r12=%016llx r13=%016llx\n", c.R11, c.R12, c.R13);
    say("r14=%016llx r15=%016llx\n", c.R14, c.R15);
    say("efl=%08lx\n", c.EFlags);
}

static void sayMemory(const std::string& args)
{
    std::string a = trim(args);
    size_t l = a.find(" L");
    unsigned long long count = 128;
    if (l != std::string::npos) { count = strtoull(a.c_str() + l + 2, NULL, 0); a = trim(a.substr(0, l)); }
    std::string digits;
    for (char ch : a) if (ch != '`') digits += ch;
    char* end = NULL;
    DWORD64 at = strtoull(digits.c_str(), &end, 16);
    if (digits.empty() || (end && *end != '\0')) {
        // an expression (1.8, D22): db @rsp, db &x, db p->name, db @rbp-0x20
        if (exited) { sayLine("No runnable debuggees"); return; }
        Program program;
        expr::Value v = expr::evaluate(a, program);
        long long n = 0;
        if (!v.ok) { say("Couldn't resolve error at '%s': %s\n", a.c_str(), v.error.c_str()); return; }
        if (!expr::integer(v, program, n)) { say("Couldn't resolve error at '%s': not an address\n", a.c_str()); return; }
        at = static_cast<DWORD64>(n);
    }
    for (unsigned long long row = 0; row < count; row += 16) {
        BYTE b[16];
        size_t n = static_cast<size_t>(count - row < 16 ? count - row : 16);
        if (!readMemory(at + row, b, n)) { say("%s  ?? ?? ?? ??\n", hex64(at + row).c_str()); return; }
        for (size_t i = 0; i < n; i++) { auto p = patched.find(at + row + i); if (p != patched.end()) b[i] = p->second.saved; }   // not a breakpoint's int 3 (1.8)
        std::string hex, text;
        for (size_t i = 0; i < n; i++) {
            char x[8];
            snprintf(x, sizeof x, i == 8 ? "-%02x" : (i == 0 ? "%02x" : " %02x"), b[i]);
            hex += x;
            text += b[i] >= 32 && b[i] < 127 ? static_cast<char>(b[i]) : '.';
        }
        say("%s  %-48s  %s\n", hex64(at + row).c_str(), hex.c_str(), text.c_str());
    }
}

static void sayPrintf(const std::string& rest)
{
    size_t q1 = rest.find('"'), q2 = rest.rfind('"');
    if (q1 == std::string::npos || q2 <= q1) return;
    std::string format = rest.substr(q1 + 1, q2 - q1 - 1);
    std::vector<long long> args;
    std::string tail = rest.substr(q2 + 1);
    for (size_t c = tail.find(','); c != std::string::npos; c = tail.find(',', c + 1)) args.push_back(strtoll(trim(tail.substr(c + 1)).c_str(), NULL, 0));
    std::string text;
    size_t next = 0;
    for (size_t i = 0; i < format.size(); i++) {
        if (format[i] == '\\' && i + 1 < format.size()) { char e = format[++i]; text += e == 'n' ? '\n' : e == 't' ? '\t' : e; continue; }
        if (format[i] == '%' && i + 1 < format.size()) {
            char f = format[++i];
            long long v = next < args.size() ? args[next++] : 0;
            if (f == 'c') text += static_cast<char>(v);
            else if (f == 'd') text += std::to_string(v);
            else if (f == 'x') { char b[32]; snprintf(b, sizeof b, "%llx", static_cast<unsigned long long>(v)); text += b; }
            else if (f == '%') { text += '%'; next--; }
            continue;
        }
        text += format[i];
    }
    say("%s", text.c_str());
}

// **Code walked in place of its calls** (1.5, the full-scale audit's D7). cpp11 2.7 marks a function it walked in place
// of a call in its file - at -O1/-O2 - with a compiler-generated local `$inlined` in its scope. Such a function's own
// code runs only where the program still reaches it: a call, a jump, or its address taken (a function pointer, a
// vftable). Whether it does is read from the image: a rel32 that lands on its entry from outside it, or its address
// written out in full.
static BOOL CALLBACK onInlinedMark(PSYMBOL_INFO s, ULONG, PVOID found)
{
    if (strcmp(s->Name, "$inlined") == 0) *static_cast<bool*>(found) = true;
    return TRUE;
}

static bool markedInlined(DWORD64 fn)
{
    IMAGEHLP_STACK_FRAME f;
    memset(&f, 0, sizeof f);
    f.InstructionOffset = fn;
    SymSetContext(process, &f, NULL);
    bool found = false;
    SymEnumSymbols(process, 0, "$inlined", onInlinedMark, &found);
    return found;
}

static bool reached(const Sym& fn)
{
    IMAGEHLP_MODULE64 m;
    memset(&m, 0, sizeof m);
    m.SizeOfStruct = sizeof m;
    if (!SymGetModuleInfo64(process, fn.start, &m) || m.ImageSize == 0 || m.ImageSize > (256u << 20)) return true;
    std::vector<BYTE> image(m.ImageSize);
    for (DWORD at = 0; at < m.ImageSize; at += 4096) {
        DWORD n = m.ImageSize - at < 4096 ? m.ImageSize - at : 4096;
        if (!readMemory(m.BaseOfImage + at, image.data() + at, n)) memset(image.data() + at, 0, n);
    }
    DWORD64 end = fn.start + (fn.size ? fn.size : 1);
    for (size_t p = 0; p + 4 <= image.size(); p++) {
        DWORD64 here = m.BaseOfImage + p;
        if (here >= fn.start && here < end) continue;               // its own code: a loop's jump back
        LONG rel;
        memcpy(&rel, &image[p], 4);
        if (rel != 0 && here + 4 + static_cast<DWORD64>(static_cast<long long>(rel)) == fn.start) return true;     // 0: the padding before it
        if (p + 8 <= image.size()) { DWORD64 full; memcpy(&full, &image[p], 8); if (full == fn.start) return true; }
    }
    return false;
}

// "" where the line has code of its own; else what the breakpoint is told
static std::string inlinedNote(const std::vector<DWORD64>& at, DWORD line)
{
    bool marked = !at.empty(), own = false;
    for (DWORD64 a : at) {
        Sym fn = symbolAt(a);
        if (!fn.ok || !markedInlined(fn.start)) { marked = false; break; }
        if (reached(fn)) own = true;
    }
    if (!marked) return std::string();
    char b[160];
    if (own) snprintf(b, sizeof b, "line %lu: also inlined at -O1/-O2 - the breakpoint stops only where a call to it was kept", line);
    else snprintf(b, sizeof b, "line %lu has no code of its own (inlined at -O1/-O2)", line);
    return b;
}

static void setBreakpoint(const std::string& args)
{
    std::string a = trim(args);
    bool once = false;
    if (a.compare(0, 2, "/1") == 0) { once = true; a = trim(a.substr(2)); }
    // the condition (1.8): after the line's number (and its closing `), "if" and an expression
    std::string condition;
    bool conditional = false;
    for (size_t c = a.find(':'); c != std::string::npos && !conditional; c = a.find(':', c + 1)) {
        size_t d = c + 1;
        while (d < a.size() && isdigit(static_cast<unsigned char>(a[d]))) d++;
        if (d == c + 1) continue;
        if (d < a.size() && a[d] == '`') d++;
        if (d >= a.size() || (a[d] != ' ' && a[d] != '\t')) continue;
        std::string rest = trim(a.substr(d));
        if (rest != "if" && rest.compare(0, 3, "if ") != 0 && rest.compare(0, 3, "if\t") != 0) continue;
        conditional = true;
        condition = trim(rest.substr(2));
        a = trim(a.substr(0, d));
    }
    std::string spec;
    for (char ch : a) if (ch != '`') spec += ch;
    size_t colon = spec.rfind(':');
    if (colon == std::string::npos || colon == 0) { say("Couldn't resolve error at '%s'\n", spec.c_str()); return; }
    std::string file = spec.substr(0, colon);
    DWORD line = static_cast<DWORD>(strtoul(spec.c_str() + colon + 1, NULL, 10));
    if (conditional) {
        std::string bad = condition.empty() ? std::string("a condition is wanted after if") : expr::syntaxError(condition);
        if (!bad.empty()) { say("Couldn't resolve error at '`%s`': %s\n", spec.c_str(), bad.c_str()); return; }
    }
    Breakpoint b;
    b.id = nextBreakpoint++;
    b.spec = spec;
    b.once = once;
    b.condition = condition;
    if (!resolve(file, line, b.at)) { say("Couldn't resolve error at '`%s`'\n", spec.c_str()); return; }
    std::string note = inlinedNote(b.at, line);
    if (note.compare(0, 5, "line ") == 0 && note.find("no code of its own") != std::string::npos) {
        say("Couldn't resolve error at '`%s`': %s\n", spec.c_str(), note.c_str());     // GRIDE: "no breakpoint at ..."
        return;
    }
    if (!note.empty()) sayLine(note);
    for (DWORD64 x : b.at) patch(x);
    breakpoints.push_back(b);
}

static void clearBreakpoints()
{
    for (const Breakpoint& b : breakpoints) for (DWORD64 a : b.at) unpatch(a);
    breakpoints.clear();
}

static void quit()
{
    if (!exited) TerminateProcess(process, 0);
    resume();
    // off the program's console first: closing a pseudo-console sends CTRL_CLOSE_EVENT to every process attached to
    // it, and the default handler would end this one with STATUS_CONTROL_C_EXIT (0xC000013A) before ExitProcess(0)
    // (the user trial's "a session ended with 0xC000013A after q")
    if (attached) { FreeConsole(); attached = false; }
    SetConsoleCtrlHandler(NULL, TRUE);
    if (pcon) ClosePseudoConsole(pcon);
    ExitProcess(0);
}

// ---- starting the program ---------------------------------------------------------------------------
static bool start(const std::string& program, const std::string& commandLine, const std::string& symbols)
{
    COORD size = { 400, 9000 };
    HANDLE inRead = NULL, outWrite = NULL;
    bool console = CreatePipe(&inRead, &pcIn, NULL, 0) && CreatePipe(&pcOut, &outWrite, NULL, 0) &&
                   SUCCEEDED(CreatePseudoConsole(size, inRead, outWrite, 0, &pcon));
    STARTUPINFOEXA si;
    memset(&si, 0, sizeof si);
    si.StartupInfo.cb = sizeof si;
    // the program's standard handles are its console's, not this debugger's pipes from GRIDE
    if (console) si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    std::vector<BYTE> attributes;
    DWORD flags = DEBUG_ONLY_THIS_PROCESS;
    if (console) {
        SIZE_T n = 0;
        InitializeProcThreadAttributeList(NULL, 1, 0, &n);
        attributes.resize(n);
        si.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
        if (InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0, &n) &&
            UpdateProcThreadAttribute(si.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_PSEUDOCONSOLE, pcon, sizeof pcon, NULL, NULL))
            flags |= EXTENDED_STARTUPINFO_PRESENT;
        else console = false;
    }
    std::string cmd = commandLine;
    PROCESS_INFORMATION pi;
    if (!CreateProcessA(program.c_str(), &cmd[0], NULL, NULL, FALSE, flags, NULL, NULL, &si.StartupInfo, &pi)) {
        say("cannot start %s (error %lu)\n", program.c_str(), GetLastError());
        return false;
    }
    if (inRead) CloseHandle(inRead);
    if (outWrite) CloseHandle(outWrite);
    process = pi.hProcess;
    pid = pi.dwProcessId;
    if (console) CreateThread(NULL, 0, drainConsole, NULL, 0, NULL);
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_NO_PROMPTS);
    SymInitialize(process, symbols.empty() ? NULL : symbols.c_str(), FALSE);
    const char* slash = strrchr(program.c_str(), '\\');
    std::string leaf = slash ? slash + 1 : program;
    size_t dot = leaf.rfind('.');
    moduleName = dot == std::string::npos ? leaf : leaf.substr(0, dot);
    if (waitEvent() != Event::Breakpoint) { sayLine("the program did not reach its first instruction"); return false; }   // the loader's breakpoint
    if (console) {
        FreeConsole();
        if (AttachConsole(pid)) {
            screen = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
            attached = screen != INVALID_HANDLE_VALUE;
            if (attached) SetConsoleOutputCP(CP_UTF8);
        }
    }
    return true;
}

static const char* const usage =
    "usage: gride-dbg [-y <symbol dir>] [--] <program> [arguments...]\n"
    "  GRIDE's console debugger for x86_64-windows programs (GRIDE's link /DEBUG, or link.exe's): the outlooks\n"
    "  drive it as they drive cdb. It starts the program stopped and reads commands, one a line, on stdin -\n"
    "  typed, or a file (gride-dbg prog.exe < commands.txt; UTF-8, or UTF-16 as PowerShell writes it).\n"
    "  -y <dir>     where the program's .pdb is, when it is not beside the program\n"
    "  --version    the version;  --help  this text\n"
    "commands:\n"
    "  bp [/1] `file:line` [if cond]  a breakpoint at the line (/1: once), stopping only where cond holds\n"
    "                        file: a name alone (the program's own sources of that name; the runtime's only\n"
    "                        where it has none), or a path (the one it names)\n"
    "  bl  bc *              the breakpoints, with their conditions; clear them\n"
    "  g                     run to a breakpoint or the end\n"
    "  p  t  gu              step over a line, into a call, out of the function\n"
    "                        (stopped on an exception the program does not handle, each ends it, its exit code\n"
    "                        the exception's, with no Windows crash report; for a C++ throw the stop names what\n"
    "                        was thrown, and the what() text the object stores - read, not called)\n"
    "  k  .frame N           the call stack; a frame for dv and ??\n"
    "  dv [/t /V]            the frame's locals and parameters, with types and values\n"
    "  ?? expr   ?? a = v    a C expression's value - names, numbers, + - * / % << >> < == != && || ! ?:,\n"
    "                        casts, sizeof, . -> [] * &, @rsp and the other registers; an assignment\n"
    "  r   db <addr> L<n>    the registers; memory (the address an expression too: db @rsp)\n"
    "  .lastevent  ln        what stopped the program, and where\n"
    "  .step_filter \"pat;..\" functions (module!name, *) or source paths a step into does not stop in\n"
    "  .input text           a line for the program's own input\n"
    "  .break                Break All: while g, p, t or gu runs the program, stops it where it is\n"
    "  .echo text  .printf   text on the output\n"
    "  q                     end the program and the session\n"
    "example:\n"
    "  bp `main.cpp:12`\n"
    "  bp `main.cpp:20` if i == 7\n"
    "  g\n"
    "  dv /t\n"
    "  q\n";

int main(int argc, char** argv)
{
    out = GetStdHandle(STD_OUTPUT_HANDLE);
    in = GetStdHandle(STD_INPUT_HANDLE);
    std::string symbols, program, commandLine;
    int a = 1;
    for (; a < argc; a++) {
        std::string w = argv[a];
        if (w == "--version" || w == "-version") { say("gride-dbg %s - GRIDE's Windows x64 debugger\n\xc2\xa9" "2026 G. R. Akhtar\n", GRIDE_DBG_VERSION); return 0; }
        if (w == "--help" || w == "-h" || w == "-?" || w == "/?") { say("%s", usage); return 0; }
        if (w == "-y" && a + 1 < argc) { symbols = argv[++a]; continue; }
        if (w == "--") { a++; break; }                      // a program whose name begins with -
        if (w.size() > 1 && w[0] == '-') { say("gride-dbg: unknown option %s (gride-dbg --help lists them)\n", w.c_str()); return 2; }
        break;
    }
    if (a >= argc) { say("%s", usage); return 2; }
    char full[MAX_PATH];
    program = GetFullPathNameA(argv[a], MAX_PATH, full, NULL) ? full : argv[a];
    programPath = program;
    commandLine = "\"" + program + "\"";
    for (int i = a + 1; i < argc; i++) commandLine += std::string(" \"") + argv[i] + "\"";
    InitializeCriticalSection(&heardLock);
    heardEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
    CreateThread(NULL, 0, hearGride, NULL, 0, NULL);
    if (!start(program, commandLine, symbols)) return 1;

    std::string line;
    while (readLine(line)) {
        std::string cmd = trim(line);
        if (cmd.empty()) continue;
        std::string word = cmd.substr(0, cmd.find_first_of(" \t"));
        std::string rest = cmd.size() > word.size() ? trim(cmd.substr(word.size())) : std::string();
        if (cmd == "q" || cmd == "qq") quit();
        else if (word == ".printf") sayPrintf(rest);
        else if (word == ".echo") sayLine(rest);
        else if (cmd == ".lines -e" || cmd == "l+t" || cmd == "l+s" || cmd == "l-t" || cmd == "l-s" || word == "n" || word == ".symfix" || word == ".reload") { }
        else if (word == ".step_filter") {
            stepFilter.clear();
            size_t q1 = rest.find('"'), q2 = rest.rfind('"');
            std::string list = q1 != std::string::npos && q2 > q1 ? rest.substr(q1 + 1, q2 - q1 - 1) : rest;
            for (size_t from = 0; from <= list.size();) {
                size_t semi = list.find(';', from);
                std::string one = trim(list.substr(from, semi == std::string::npos ? std::string::npos : semi - from));
                if (!one.empty()) stepFilter.push_back(one);
                if (semi == std::string::npos) break;
                from = semi + 1;
            }
        }
        else if (exited && (cmd == "g" || cmd == "p" || cmd == "t" || cmd == "gu")) sayLine("No runnable debuggees");
        else if (word == "bp" || word == "bu" || word == "bm") setBreakpoint(rest);
        else if (word == "bc") clearBreakpoints();
        else if (word == "bl") { for (const Breakpoint& b : breakpoints) say(" %d e %s%s%s%s\n", b.id, b.spec.c_str(), b.once ? " (once)" : "", b.condition.empty() ? "" : " if ", b.condition.c_str()); }
        else if (cmd == "g") { moveLine = takenLines - 1; sayStop(runOn()); }
        else if (cmd == "p") { moveLine = takenLines - 1; sayStop(step(false)); }
        else if (cmd == "t") { moveLine = takenLines - 1; sayStop(step(true)); }
        else if (cmd == "gu") { moveLine = takenLines - 1; sayStop(stepOut()); }
        else if (cmd == ".lastevent") { say("Last event: %s\n", lastEvent.c_str()); }
        else if (cmd == "ln") sayWhere();
        else if (word == "k" || word == "kb" || word == "kn") { if (exited) sayLine("No runnable debuggees"); else sayStack(); }
        else if (word == ".frame") {
            readFrames();
            size_t n = static_cast<size_t>(strtoul(rest.c_str(), NULL, 16));
            if (exited || n >= frames.size()) sayLine("Invalid frame number");
            else { currentFrame = n; char b[8]; snprintf(b, sizeof b, "%02zx ", n); say("%s%s\n", b, frameLine(n).c_str()); }
        }
        else if (word == "dv") { if (exited) sayLine("No runnable debuggees"); else sayLocals(); }
        else if (word == "??") {
            if (exited) { sayLine("No runnable debuggees"); continue; }
            size_t eq = rest.find('=');
            bool isAssign = eq != std::string::npos && (eq + 1 >= rest.size() || rest[eq + 1] != '=') && (eq == 0 || (rest[eq - 1] != '!' && rest[eq - 1] != '<' && rest[eq - 1] != '>'));
            if (isAssign) sayLine(assign(trim(rest.substr(0, eq)), rest.substr(eq + 1)));
            else sayLine(evaluated(rest));
        }
        else if (cmd == "r") { if (exited) sayLine("No runnable debuggees"); else sayRegisters(); }
        else if (word == "db") sayMemory(rest);
        else say("                ^ Syntax error in '%s'\n", cmd.c_str());
    }
    quit();
    return 0;
}
