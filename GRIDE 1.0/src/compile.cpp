#include "compile.h"

#include "path.h"
#include "process.h"
#include "product.h"
#include "settings.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <mutex>
#include <condition_variable>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace editor {

const char* const kArches[kArchCount] = {"x86_64-windows", "x86_64-linux", "arm64-darwin", "tms6747"};

namespace {

// A file as a line of output names it: the build's log sets every tool line in by six blanks, and a name read with
// them is no file - the Errors tab showed the row and a click found nothing to go to (the user's report, 2026-12-02).
std::string unpadded(const std::string& s) {
    size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t\r");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

bool allDigits(const std::string& s, size_t from, size_t to) {
    if (from >= to) return false;
    for (size_t i = from; i < to; ++i) if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// `file:line` or `file:line:col` - digits after the last colon, and after the one before it where there are two; the
// colon of `C:\dir\a.c:12` is the drive's and no line. A place without a column is column 1.
bool placeOf(const std::string& where, std::string& file, size_t& lineNo, size_t& colNo) {
    size_t last = where.rfind(':');
    if (last == std::string::npos || last == 0 || !allDigits(where, last + 1, where.size())) return false;
    size_t before = where.rfind(':', last - 1);
    if (before != std::string::npos && before > 0 && allDigits(where, before + 1, last)) {
        file = unpadded(where.substr(0, before));
        lineNo = static_cast<size_t>(std::atol(where.c_str() + before + 1));
        colNo = static_cast<size_t>(std::atol(where.c_str() + last + 1));
    } else {
        file = unpadded(where.substr(0, last));
        lineNo = static_cast<size_t>(std::atol(where.c_str() + last + 1));
        colNo = 1;
    }
    if (colNo == 0) colNo = 1;
    return !file.empty() && lineNo != 0;
}

bool parseGnu(const std::string& line, Diagnostic& d) {
    static const char* const markers[] = { ": fatal error: ", ": error: " };
    size_t at = std::string::npos, length = 0;
    for (const char* marker : markers) {
        size_t found = line.find(marker);
        if (found != std::string::npos && (at == std::string::npos || found < at)) { at = found; length = std::strlen(marker); }
    }
    if (at == std::string::npos) return false;

    std::string file;
    size_t lineNo = 0, colNo = 0;
    if (!placeOf(line.substr(0, at), file, lineNo, colNo)) return false;

    d.file = file;
    d.line = lineNo;
    d.col = colNo;
    d.message = line.substr(at + length);
    d.present = true;
    return true;
}

// The assemblers' shape, asm6x's and masm's: `bad.s: line 3: unknown instruction 'BOGUS'` - a file with an extension,
// so that shalimar's `Error: line 3:` is not taken for one.
bool parseLineWord(const std::string& line, Diagnostic& d) {
    const std::string marker = ": line ";
    size_t at = line.find(marker);
    if (at == std::string::npos || at == 0) return false;
    size_t from = at + marker.size(), to = from;
    while (to < line.size() && line[to] >= '0' && line[to] <= '9') ++to;
    if (to == from || to >= line.size() || line[to] != ':') return false;

    std::string file = unpadded(line.substr(0, at));
    size_t leaf = file.find_last_of("\\/");
    if (file.empty() || file.find('.', leaf == std::string::npos ? 0 : leaf) == std::string::npos) return false;
    size_t lineNo = static_cast<size_t>(std::atol(line.c_str() + from));
    if (lineNo == 0) return false;

    d.file = file;
    d.line = lineNo;
    d.col = 1;
    d.message = unpadded(line.substr(to + 1));
    d.present = true;
    return true;
}

bool parseMsvc(const std::string& line, Diagnostic& d) {
    size_t at = line.find("): ");
    if (at == std::string::npos) return false;

    std::string rest = line.substr(at + 3);
    if (rest.compare(0, 6, "error ") != 0 && rest.compare(0, 12, "fatal error ") != 0)
        return false;

    size_t open = line.rfind('(', at);
    if (open == std::string::npos) return false;

    std::string inside = line.substr(open + 1, at - open - 1);
    size_t comma = inside.find(',');
    size_t lineNo = static_cast<size_t>(std::atol(inside.c_str()));
    if (lineNo == 0) return false;

    size_t colNo = 1;
    if (comma != std::string::npos)
        colNo = static_cast<size_t>(std::atol(inside.c_str() + comma + 1));
    if (colNo == 0) colNo = 1;

    d.file = unpadded(line.substr(0, open));
    if (d.file.empty()) return false;
    d.line = lineNo;
    d.col = colNo;

    d.message = rest.compare(0, 12, "fatal error ") == 0 ? rest.substr(12) : rest.substr(6);
    d.present = true;
    return true;
}

}

bool parseCc1Preprocessor(const std::string& first, const std::string& caretLine,
                          Diagnostic& d) {
    if (first.empty()) return false;

    size_t caret = caretLine.find('^');
    if (caret == std::string::npos) return false;
    for (size_t i = 0; i < caret; ++i)
        if (caretLine[i] != ' ' && caretLine[i] != '\t') return false;

    // `file:line: <the directive>`: the line is the first `:digits: ` of the text. The last ": " was taken before, and
    // `#error stop: here` has one of its own - the diagnostic was lost.
    size_t after = std::string::npos;
    for (size_t i = first.find(':'); i != std::string::npos && after == std::string::npos; i = first.find(':', i + 1)) {
        size_t q = i + 1;
        while (q < first.size() && first[q] >= '0' && first[q] <= '9') ++q;
        if (q > i + 1 && q + 1 < first.size() && first[q] == ':' && first[q + 1] == ' ') after = q;
    }
    if (after == std::string::npos || after == 0) return false;
    std::string where = first.substr(0, after);
    size_t lineAt = where.rfind(':');
    if (lineAt == std::string::npos || lineAt == 0) return false;

    for (size_t i = lineAt + 1; i < where.size(); ++i)
        if (where[i] < '0' || where[i] > '9') return false;
    if (lineAt + 1 >= where.size()) return false;

    size_t lineNo = static_cast<size_t>(std::atol(where.c_str() + lineAt + 1));
    if (lineNo == 0) return false;

    size_t prefix = after + 2;
    size_t col = caret >= prefix ? caret - prefix + 1 : 1;

    std::string message = caretLine.substr(caret + 1);
    size_t begin = message.find_first_not_of(" \t");
    message = (begin == std::string::npos) ? std::string() : message.substr(begin);
    if (message.empty()) return false;

    d.file = unpadded(where.substr(0, lineAt));
    if (d.file.empty()) return false;
    d.line = lineNo;
    d.col = col;
    d.message = message;
    d.present = true;
    return true;
}

bool parseShalimar(const std::string& line, const std::string& source, Diagnostic& d) {
    const std::string marker = "Error: line ";
    if (line.compare(0, marker.size(), marker) != 0) return false;

    size_t at = line.find(':', marker.size());
    if (at == std::string::npos) return false;

    size_t lineNo = static_cast<size_t>(std::atol(line.c_str() + marker.size()));
    if (lineNo == 0) return false;

    size_t message = at + 1;
    while (message < line.size() && line[message] == ' ') ++message;

    d.file = source;
    d.line = lineNo;
    d.col = 1;
    d.message = line.substr(message);
    d.present = true;
    return true;
}

Diagnostic parseDiagnostic(const std::string& text, const std::string& source, bool warningsToo) {
    Diagnostic d;

    std::string previous;
    size_t at = 0;
    while (at <= text.size()) {
        size_t end = text.find('\n', at);
        std::string line = text.substr(at, end == std::string::npos ? std::string::npos
                                                                    : end - at);
        if (!line.empty() && line[line.size() - 1] == '\r') line.resize(line.size() - 1);
        // the console's line of a step names the worker that ran it first, "1> " (compile 1.24, Setup 1.10.50): the place
        // is after it - the Errors tab reads the console's lines
        {
            size_t digits = 0;
            while (digits < line.size() && line[digits] >= '0' && line[digits] <= '9') ++digits;
            if (digits > 0 && line.compare(digits, 2, "> ") == 0) line.erase(0, digits + 2);
        }

        const bool read = parseGnu(line, d) || parseMsvc(line, d) || parseShalimar(line, source, d) || parseLineWord(line, d) ||
                          parseCc1Preprocessor(previous, line, d);
        // A warning is not what a build stopped at: c90's "^ warning: #pragma DATA_SECTION is TI's" and asm6x's
        // "line 4: warning:" were, and a build that succeeded said "error: warning: ..." and moved the caret there
        // (the review of 2026-12-02).
        if (read && (warningsToo || d.message.compare(0, 8, "warning:") != 0)) return d;
        if (read) d = Diagnostic();

        previous = line;
        if (end == std::string::npos) break;
        at = end + 1;
    }

    return d;
}

namespace {

std::string temporaryDirectory(const char* what) {
    char id[32];
#ifdef _WIN32
    std::snprintf(id, sizeof id, "%lu", static_cast<unsigned long>(GetCurrentProcessId()));
#else
    std::snprintf(id, sizeof id, "%ld", static_cast<long>(getpid()));
#endif
    return path::join(path::tempDir(), std::string(what) + "-" + id);
}

}

namespace {

// **Stop, for whatever a build or a run is running.** Each command runCaptured starts is on this
// list while it runs; cancelBuilds() kills every one and moves the epoch on, and a build that began
// before the move runs nothing more. A spin lock and a fixed table: nothing here has a destructor.
std::atomic<unsigned> cancelEpoch(0);
std::atomic_flag liveLock = ATOMIC_FLAG_INIT;
const int kLive = 64;
Process* live[kLive];

thread_local unsigned scopeEpoch = 0;
thread_local int scopeDepth = 0;

void lockLive() {
    while (liveLock.test_and_set(std::memory_order_acquire)) std::this_thread::yield();
}
void unlockLive() { liveLock.clear(std::memory_order_release); }

int enlist(Process* child) {
    lockLive();
    int slot = -1;
    for (int i = 0; i < kLive && slot < 0; ++i)
        if (live[i] == 0) { live[i] = child; slot = i; }
    unlockLive();
    return slot;
}

void unlist(int slot) {
    if (slot < 0) return;
    lockLive();
    live[slot] = 0;
    unlockLive();
}

unsigned epochNow() { return scopeDepth > 0 ? scopeEpoch : cancelEpoch.load(); }

int saidStopped(std::string& output, LineSink sink, void* context) {
    output += "[stopped]\n";
    if (sink) sink(context, "[stopped]");
    return kStoppedStatus;
}

// Every line the sink is handed, and on Windows the output without the carriage returns the pipe
// used to drop - popen read it in text mode, and everything that reads it expects "\n".
struct Lines {
    std::string& output;
    LineSink sink;
    void* context;
    std::string pending;
    bool carriage;

    Lines(std::string& o, LineSink s, void* c) : output(o), sink(s), context(c), carriage(false) {}

    void add(const std::string& bytes) {
        for (size_t i = 0; i < bytes.size(); ++i) {
            char c = bytes[i];
#ifdef _WIN32
            if (carriage && c != '\n') output += '\r';
            carriage = c == '\r';
            if (carriage) continue;
#endif
            output += c;
            if (!sink) continue;
            if (c == '\n') {
                sink(context, pending);
                pending.clear();
            } else if (c != '\r') {
                pending += c;
            }
        }
    }

    void end() {
        if (carriage) output += '\r';
        carriage = false;
        if (sink && !pending.empty()) sink(context, pending);
        pending.clear();
    }
};

}

BuildScope::BuildScope() {
    if (scopeDepth++ == 0) scopeEpoch = cancelEpoch.load();
}

BuildScope::~BuildScope() { --scopeDepth; }

bool buildCancelled() { return scopeDepth > 0 && scopeEpoch != cancelEpoch.load(); }

void cancelBuilds() {
    lockLive();
    cancelEpoch.fetch_add(1);
    for (int i = 0; i < kLive; ++i)
        if (live[i] != 0) live[i]->kill();
    unlockLive();
}

namespace {

// One program, its output kept, started in directory when one is named.
int runOne(const std::string& command, const std::string& directory, std::string& output,
           LineSink sink, void* context) {
    // Nothing run from here may read the editor's own input: a compiler that inherits it eats the
    // keystrokes not yet read, and on Windows the editor's next read saw end of file and quit. The
    // child's input is the null device, as the " < NUL" once on the command made it.
    unsigned epoch = epochNow();
    if (cancelEpoch.load() != epoch) return saidStopped(output, sink, context);

    Process child;
    if (!child.startCaptured(command, directory)) {
        std::string program = command;
        if (!program.empty() && program[0] == '"') program = program.substr(1, program.find('"', 1) - 1);
        else program = program.substr(0, program.find(' '));
        const std::string said = program + " could not be started - it is not there, or not a program";
        output += said + "\n";
        if (sink) sink(context, said);
        return -1;
    }
    int slot = enlist(&child);
    if (cancelEpoch.load() != epoch) child.kill();

    Lines lines(output, sink, context);
    std::string chunk;
    for (;;) {
        chunk.clear();
        int said = child.readAny(chunk, 0, 200);
        if (said < 0) break;
        if (said > 0) lines.add(chunk);
    }
    lines.end();

    unlist(slot);
    int status = child.finish();
    if (cancelEpoch.load() != epoch) return saidStopped(output, sink, context);
    return status;
}

#ifdef _WIN32
std::string trimmed(const std::string& s) {
    size_t begin = s.find_first_not_of(" \t"), end = s.find_last_not_of(" \t");
    return begin == std::string::npos ? std::string() : s.substr(begin, end - begin + 1);
}

// **A recipe's line without cmd** (GRIDE 1.0). GRIDE's recipes are cmd lines - programs joined by
// "&&", and "cd <dir>" before an object build - and a policy may disable cmd (it does where this was
// written). So the line is taken apart here, at each "&&" outside quotes, and nothing else of cmd's
// is in a recipe: "cd" says where the programs after it start, and each program runs only when the
// one before it succeeded.
std::vector<std::string> stepsOf(const std::string& line) {
    std::vector<std::string> steps;
    std::string step;
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (c == '"') quoted = !quoted;
        if (!quoted && c == '&' && i + 1 < line.size() && line[i + 1] == '&') {
            steps.push_back(trimmed(step));
            step.clear();
            ++i;
            continue;
        }
        step += c;
    }
    steps.push_back(trimmed(step));
    return steps;
}

// "cd <dir>" (or "cd /d <dir>"): true, and the directory without its quotes.
bool directoryOf(const std::string& step, std::string& dir) {
    if (step.compare(0, 3, "cd ") != 0) return false;
    dir = trimmed(step.substr(3));
    if (dir.compare(0, 3, "/d ") == 0) dir = trimmed(dir.substr(3));
    if (dir.size() >= 2 && dir[0] == '"' && dir[dir.size() - 1] == '"') dir = dir.substr(1, dir.size() - 2);
    // quoteDirectory doubles a final backslash, so that cmd did not read it as escaping the quote
    while (dir.size() > 3 && dir.compare(dir.size() - 2, 2, "\\\\") == 0) dir.resize(dir.size() - 1);
    return true;
}
#endif

// A step that failed: the command it was given, beneath what it said, as Black shows it - which arguments the
// program saw. Not for one that could not be started (its caller says so) or that was stopped.
void showFailed(const std::string& step, int status, std::string& output, LineSink sink, void* context) {
    if (status <= 0 || status == kStoppedStatus) return;
    const std::string exe = step.empty() ? std::string() : step[0] == '"' ? step.substr(1, step.find('"', 1) - 1)
                                                                          : step.substr(0, step.find(' '));
    std::string name = path::filename(exe);
    const size_t dot = name.find_last_of('.');
    if (dot != std::string::npos && dot > 0) name.resize(dot);
    if (!output.empty() && output[output.size() - 1] != '\n') output += "\n";
    // 0x40000000 and above is a Windows stop code with its top bit taken off (process.cpp): the program crashed
    char crash[48] = "";
    if (status >= 0x40000000) std::snprintf(crash, sizeof crash, "0x%08X (it crashed)", static_cast<unsigned>(status) | 0x80000000u);
    const std::string said[2] = { "[" + name + (crash[0] ? " stopped with " + std::string(crash) : " returned " + std::to_string(status)) +
                                  " - its command line:]", "> " + step };
    for (size_t i = 0; i < 2; ++i) {
        output += said[i] + "\n";
        if (sink) sink(context, said[i]);
    }
}

// A recipe's line run, what it wrote kept; with tellFailure a step that failed is followed by its command (showFailed).
// White's own planner runs its steps without it: the console says a step's command nowhere (Setup 1.10.50).
int runLine(const std::string& command, std::string& output, LineSink sink, void* context, bool tellFailure) {
#ifdef _WIN32
    const std::vector<std::string> steps = stepsOf(command);
    std::string directory;
    int status = 0;
    for (size_t i = 0; i < steps.size(); ++i) {
        if (steps[i].empty()) continue;
        std::string dir;
        if (directoryOf(steps[i], dir)) {
            if (!path::isDirectory(dir)) {
                const std::string said = "no such directory: " + dir;
                output += said + "\n";
                if (sink) sink(context, said);
                return 1;
            }
            directory = dir;
            continue;
        }
        status = runOne(steps[i], directory, output, sink, context);
        if (status != 0) {
            if (tellFailure) showFailed(steps[i], status, output, sink, context);
            return status;
        }
    }
    return status;
#else
    const int status = runOne(command, std::string(), output, sink, context);
    if (tellFailure) showFailed(command, status, output, sink, context);
    return status;
#endif
}

}

int runCaptured(const std::string& command, std::string& output,
                LineSink sink, void* context) {
    return runLine(command, output, sink, context, true);
}

namespace {

// A build whose program cannot be written where it would go - the project's own directory, as a
// rule - is refused before any compiler runs, and the refusal names the directory and what to do.
// A directory is writable if a file can be made in it; the read-only attribute _access answers with is not what UAC withholds.
std::string unwritable(const std::string& program) {
    if (program.empty()) return std::string();
    std::string dir = path::parent(program);
    if (dir.empty()) dir = ".";
    std::string probe = path::join(dir, std::string(".") + product::kLower + "-writes-here");
    if (std::FILE* f = path::open(probe, "wb")) {
        std::fclose(f);
        path::remove(probe);
        return std::string();
    }
    return dir + " cannot be written to, and the program would go there - "
           "copy the project to a folder of your own, such as Documents, and build it there";
}

// The front end's way of asking, or none.
AskNative askNative = 0;
void* askNativeContext = 0;

bool looksLikeMissingProgram(const std::string& output) {
    bool shellSaidSo =
        output.find("command not found") != std::string::npos ||
        output.find("not recognized as an internal or external command") != std::string::npos ||
        output.find(": No such file or directory") != std::string::npos;
    if (!shellSaidSo) return false;

    const char* ranAfterAll[] = {"Undefined symbols", "symbol(s) not found", "ld: ",
                                 "LNK", "error:", "warning:"};
    for (size_t i = 0; i < sizeof ranAfterAll / sizeof *ranAfterAll; ++i)
        if (output.find(ranAfterAll[i]) != std::string::npos) return false;
    return true;
}

}

void setAskNative(AskNative ask, void* context) {
    askNative = ask;
    askNativeContext = context;
}

bool askNativeQuestion(const std::string& question, std::string& unasked) {
    unasked.clear();
    if (!askNative) {
        unasked = question + " (nothing here can ask - the build stands)";
        return false;
    }
    return askNative(askNativeContext, question);
}

// Whether a failed build is one the native tools might make: it failed, the compilers found no
// fault in the source (a fault of the user's is not the tools'), one of the project's own tools
// was in play for this target, and the settings say to ask. The question names what was in play.
// Whether the output says one of our own tools failed, and not the program: cpp11 and c90 name a
// failed assembler or linker run, GRIDE names lnk6x; an unresolved or duplicate symbol, or a library
// for another platform, is the program's fault and the vendor's tools would refuse it the same way.
bool ownToolFailed(const std::string& output, bool emulated) {
    if (emulated ? output.find("lnk6x did not link it") == std::string::npos
                 : output.find("the assembler or linker failed") == std::string::npos &&
                       output.find("the assembler failed") == std::string::npos &&
                       output.find("the link failed") == std::string::npos)
        return false;
    // lnk6x says "unresolved symbol(s)" and TI's linker "unresolved symbols remain" (2026-12-16: neither was here, and a name
    // missing from a CCS project's own libraries offered TI's linker, which misses it the same)
    const char* program[] = {"unresolved external", "undefined symbol", "unresolved symbol", "no symbol index",
                             "LNK2001", "LNK2019", "LNK1120", "LNK2005", "already defined",
                             "multiply defined", "redefined"};
    for (size_t i = 0; i < sizeof program / sizeof *program; ++i)
        if (output.find(program[i]) != std::string::npos) return false;
    return true;
}

// The project's own tools in play for a target and the vendor's that would stand in, as the question names them.
bool nativeNames(const std::string& arch, std::string& ours, std::string& theirs) {
    if (isEmulated(arch)) {
        // RTS6x is linked unless TI's compiler directory is named, and TI's linker always stops on its __TI_STACK_END (seen
        // 2026-12-16, a CCS project with TI 8.5.0): the offer stands only where TI's runtime goes with TI's linker
        if (settings::tilinker().empty() || settings::namedTi().empty()) return false;
        ours = "lnk6x"; theirs = "TI's lnk6x";
        return true;
    }
    if (arch != "x86_64-windows") return false;
    bool as = !settings::assembler().empty(), ld = !settings::linker().empty();
    if (!as && !ld) return false;
    ours = as && ld ? "masm and link" : as ? "masm" : "link";
    theirs = as && ld ? "Visual Studio's ml64 and link.exe" : as ? "Visual Studio's ml64" : "Microsoft's link.exe";
    return true;
}

bool nativeFallbackWanted(bool ok, bool sourceFault, const std::string& arch,
                          const std::string& output, std::string& question) {
    question.clear();
    if (ok || sourceFault || settings::nativeForced() || !settings::askNative()) return false;
    if ((isEmulated(arch) || arch == "x86_64-windows") && !ownToolFailed(output, isEmulated(arch)))
        return false;
    std::string ours, theirs;
    if (!nativeNames(arch, ours, theirs)) return false;
    if (!nativeToolsAvailable(arch)) {
        question = "The project's own " + ours + " did not build it, and " + theirs +
                   (isEmulated(arch) ? " is not on this machine - Tools names TI's C6000 compiler directory"
                                     : " are not on this machine - no Visual Studio was found");
        return false;
    }
    question = "The project's own " + ours + " did not build it. Use " + theirs +
               " for this build instead?";
    return true;
}

namespace {

// The build again through the native tools, when the front end says yes to the question; the
// first build's answer stands otherwise. The recipes read the settings as they go, so forcing
// native for the retry is the whole switch: assembler(), linker() and tilinker() answer nothing.
// A line of the build's own after its console's last: on the screen, and among what the tools told.
void tellAfter(Built& built, const std::string& line, LineSink sink, void* context) {
    built.output += line + "\n";
    built.told += line + "\n";
    if (sink) sink(context, line);
}

template <class Again>
Built withNativeFallback(Built first, const std::string& arch, LineSink sink, void* context,
                         Again again) {
    std::string question;
    if (buildCancelled()) return first;
    // what the tools wrote, not the console's lines, says whether one of the project's own tools failed it
    if (!nativeFallbackWanted(first.ok, first.diag.present, arch, first.told, question)) {
        if (!question.empty()) tellAfter(first, question, sink, context);
        return first;
    }
    if (!askNative) {
        // --build and --run have no one to ask: the build stands as failed,
        // and the line says what an interactive front end would have asked.
        tellAfter(first, question + " (nothing here can ask - the build stands)", sink, context);
        return first;
    }
    if (!askNative(askNativeContext, question)) return first;
    // The names the question used, so the line and the mark on the result cannot disagree with it (D5).
    std::string ours, theirs;
    nativeNames(arch, ours, theirs);
    tellAfter(first, "building again with " + theirs + " in place of the project's " + ours + ", as asked", sink, context);
    settings::forceNative(true);
    Built second = again();
    settings::forceNative(false);
    second.output = first.output + second.output;
    second.told = first.told + second.told;
    tellAfter(second, second.ok ? "[built with " + theirs + ", not " + product::kName + "'s " + ours + "]"
                                : "[not built: " + theirs + " failed as well]", sink, context);
    return second;
}

}

// A list naming what nothing knows (path.h) is said once, before any tool runs: the compiler would say something stranger.
template <typename Result>
static bool refusedNames(const Toolchain& tool, Result& result, LineSink sink, void* context) {
    if (tool.namesRefused.empty()) return false;
    result.output = tool.namesRefused + "\n";
    if (sink) sink(context, tool.namesRefused);
    return true;
}

Build build(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
            Language lang, const std::string& arch, Configuration config,
            LineSink sink, void* context) {
    Build result;
    if (refusedNames(tool, result, sink, context)) return result;
    // a packing of 1, 2 or 4 for the C6747's c90 or cpp11: compile.dll's plan error, before anything runs
    const std::string packing = packingRefusal(tool, kind, arch);
    if (!packing.empty()) {
        result.output = packing + "\n";
        if (sink) sink(context, packing);
        return result;
    }

    if (!prepareFor(kind, config, arch)) {
        result.output = "no Visual Studio found - cl, ml64 and link cannot be run; name its vcvars64.bat under Tools\n";
        if (sink) sink(context, "no Visual Studio found - cl, ml64 and link cannot be run; name its vcvars64.bat under Tools");
        return result;
    }

    Recipe recipe = assemblyRecipe(tool, kind, sourcePath, lang, arch, config);
    int status = runCaptured(recipe.command, result.output, sink, context);
    if (status < 0) {
        result.output = std::string("could not run ") + programOf(tool, kind);
        return result;
    }

    result.ok = (status == 0);
    result.diag = parseDiagnostic(result.output, sourcePath);

    if (!result.ok && !result.diag.present && looksLikeMissingProgram(result.output)) {
        std::string hint = std::string(programOf(tool, kind)) +
                           " could not be run - name it with --c90, --cpp11 or --cl, or put it on PATH";
        result.output += hint + "\n";
        if (sink) sink(context, hint);
    }

    if (result.ok) {

        FILE* assembly = path::open(recipe.assemblyPath, "rb");
        if (assembly) {
            std::string line;
            for (;;) {
                int c = std::fgetc(assembly);
                if (c == EOF) {
                    if (!line.empty()) result.asmLines.push_back(line);
                    break;
                }
                if (c == '\n') {
                    if (!line.empty() && line[line.size() - 1] == '\r')
                        line.resize(line.size() - 1);
                    result.asmLines.push_back(line);
                    line.clear();
                    continue;
                }
                line += static_cast<char>(c);
            }
            std::fclose(assembly);
        }
    }

    path::remove(recipe.assemblyPath);
    for (size_t i = 0; i < recipe.leftovers.size(); ++i)
        path::remove(recipe.leftovers[i]);

    return result;
}

namespace {

// The sources one compiler builds, as the one part of a program.
std::vector<Part> onePart(ToolchainKind kind, Language lang, const std::vector<std::string>& sources,
                          const std::string& group) {
    std::vector<Part> parts(1);
    parts[0].group = group;
    parts[0].toolchain = kind;
    parts[0].lang = lang;
    parts[0].sources = sources;
    return parts;
}

// The commands a build runs at once: settings.json's buildJobs, 0 one per processor - and no more than the
// kill table holds, so Stop reaches every one.
unsigned jobs() {
    const size_t named = settings::buildJobs();
    const size_t n = named > 0 ? named : (std::max)(1u, std::thread::hardware_concurrency());
    return static_cast<unsigned>((std::min<size_t>)(n, kLive));
}

long bytesOf(const std::string& file) {
    std::FILE* f = path::open(file, "rb");
    if (!f) return 0;
    long n = std::fseek(f, 0, SEEK_END) == 0 ? std::ftell(f) : 0;
    std::fclose(f);
    return n < 0 ? 0 : n;
}

// ---- White's own planner's console (Setup 1.10.50) ----
//
// What a build compile.dll plans prints (common/compile/src/log.cpp - its rules, not its code, which White's own
// planner does not link): one line a FILE, its compile and the assemble of what it wrote together, the worker that
// ran it first -
//     1> account.c    c90 -> masm - 0 errors
// - a link or an archive one line by the file it writes ("1> c-bank.out   lnk6x - 0 errors", "1> fir.lib      ar6x");
// under it each error and warning its tools wrote, one line each after the same worker, and nothing else of what they
// wrote: no banner, no source line and caret, no file written, no exit code, no command. A tool that failed without
// such a line has what it said shown the same way, as errors. Files the build did not reach are "not run"; no [n/m];
// the last line Success! or Failed!. The build's own lines - notes, the C runtime chosen, the linker named - stay as
// they are. A CCS project is always built here (bridge.cpp, whyNotBlock), and its console was the old one.

// between the tools of a file: "c90 -> masm", the -> as U+2192 (in UTF-8)
const char* const kArrow = " \xE2\x86\x92 ";

std::string padded(const std::string& s, size_t width) { return s.size() + 2 > width ? s + "  " : s + std::string(width - s.size(), ' '); }

// the worker that ran a step, at the line's start: "1> ", "12> "
std::string laneMark(int lane) {
    if (lane <= 0) return std::string();
    char b[16];
    std::snprintf(b, sizeof b, "%d> ", lane);
    return b;
}

std::string bare(const std::string& s) {
    const size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t\r");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

std::string lowered(std::string s) {
    for (size_t i = 0; i < s.size(); ++i) if (s[i] >= 'A' && s[i] <= 'Z') s[i] = static_cast<char>(s[i] - 'A' + 'a');
    return s;
}

// what a tool wrote, line by line, the blank lines at its end left off
std::vector<std::string> linesOf(const std::string& text) {
    std::vector<std::string> lines;
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(at, end - at);
        if (!line.empty() && line[line.size() - 1] == '\r') line.resize(line.size() - 1);
        lines.push_back(line);
        at = end + 1;
    }
    while (!lines.empty() && bare(lines.back()).empty()) lines.pop_back();
    return lines;
}

// A line counts when it says "error" or "warning" the way the tools' dialects all do, before a colon or after one; a
// line set in from the margin - a quoted source line, a message's second line - only where the word begins it (log.cpp).
int counts(const std::string& line, const char* word) {
    const std::string l = lowered(line), w = word;
    if (!l.empty() && (l[0] == ' ' || l[0] == '\t')) {
        size_t at = l.find_first_not_of(" \t>");
        if (at != std::string::npos && l[at] == '^') at = l.find_first_not_of(" \t", at + 1);
        if (at == std::string::npos) return 0;
        if (l.compare(at, w.size(), w) != 0 && !(l.compare(at, 6, "fatal ") == 0 && l.compare(at + 6, w.size(), w) == 0)) return 0;
    }
    for (size_t at = l.find(w); at != std::string::npos; at = l.find(w, at + 1)) {
        const bool before = at == 0 || l[at - 1] == ' ' || l[at - 1] == ':' || l[at - 1] == '\t';
        const size_t end = at + w.size();
        const bool after = end < l.size() && (l[end] == ':' || l[end] == ' ');
        if (before && after && (l.find(':', end) != std::string::npos || (at > 0 && l.rfind(':', at) != std::string::npos))) return 1;
    }
    return 0;
}

std::string counted(int errors, int warnings) {
    char b[64];
    std::snprintf(b, sizeof b, "%d error%s", errors, errors == 1 ? "" : "s");
    std::string r = b;
    if (warnings > 0) { std::snprintf(b, sizeof b, ", %d warning%s", warnings, warnings == 1 ? "" : "s"); r += b; }
    return r;
}

// What a tool that failed said, where no line of it reads as an error: one message a line, without the tool's name in
// front - "unresolved symbol: broken" (lnk6x) - and a line ending in ':' with each line set in under it joined to it,
// "unresolved external symbol: broken" (link). Its banner and its notes are not among them.
std::vector<std::string> toldOf(const std::vector<std::string>& lines, const std::string& tool) {
    std::vector<std::string> r;
    for (size_t k = 0; k < lines.size(); ++k) {
        const std::string& l = lines[k];
        if (l.empty() || l[0] == ' ' || l[0] == '\t') continue;
        std::string t = bare(l);
        if (t.compare(0, 2, "\xC2\xA9") == 0) continue;                                 // the (c) line
        if (t.size() > tool.size() + 2 && lowered(t.substr(0, tool.size() + 2)) == lowered(tool + ": ")) t = t.substr(tool.size() + 2);
        if (t.compare(0, 6, "note: ") == 0 || t.empty()) continue;
        if (t[t.size() - 1] != ':') { r.push_back(t); continue; }
        bool any = false;
        for (size_t n = k + 1; n < lines.size() && !lines[n].empty() && (lines[n][0] == ' ' || lines[n][0] == '\t'); ++n) {
            r.push_back(t + " " + bare(lines[n]));
            any = true;
        }
        if (!any) r.push_back(t.substr(0, t.size() - 1));
    }
    return r;
}

// A program's name as the console names its tool: "masm" for masm.exe, "ml64" for Visual Studio's
std::string toolWord(const std::string& program) {
    std::string name = path::filename(program);
    const size_t dot = name.find_last_of('.');
    if (dot != std::string::npos && dot > 0) name.resize(dot);
    return name;
}

// One step of a file's: the tool as the console names it, and its command line - and a tool the step runs inside
// itself, which the console names after it: c90's -c for Windows assembles with masm ("c90 -> masm").
struct Step6 {
    std::string tool;
    std::string command;
    std::string after;
};

// **A file's way through the build** - its compile and the assemble of what it wrote - or a link, an archive, an
// assemble of its own: one line on the console, by what it is about.
struct Item {
    std::string what;              // "account.c", "c-bank.out", "fir.lib"
    std::string source;            // the source it compiles, where it compiles one: the first error is looked for there
    std::vector<Step6> steps;
    bool alone;                    // never beside another (cl's Debug compile, whose PDB two cl's cannot share)
    long bytes;                    // the biggest source starts first
    std::vector<std::string> wrote;     // of each step that ran
    std::vector<int> status;
    int lane;                      // the worker that ran it, 1, 2, 3 ...
    bool started, done;
    Item() : alone(false), bytes(0), lane(0), started(false), done(false) {}

    // the tools of its first `ran` steps, all of them for 0; the last of them without the tool it runs inside itself
    // where it failed before reaching that one
    std::string tools(size_t ran = 0, bool lastWhole = true) const {
        if (ran == 0 || ran > steps.size()) ran = steps.size();
        std::string r;
        for (size_t i = 0; i < ran; ++i) {
            r += (i ? kArrow : "") + steps[i].tool;
            if (!steps[i].after.empty() && (i + 1 < ran || lastWhole)) r += kArrow + steps[i].after;
        }
        return r;
    }
    bool failed() const {
        for (size_t i = 0; i < status.size(); ++i) if (status[i] != 0) return true;
        return false;
    }
};

Item oneStep(const std::string& what, const std::string& tool, const std::string& command) {
    Item item;
    item.what = what;
    Step6 step = {tool, command};
    item.steps.push_back(step);
    return item;
}

// **The console of one build of White's own planner.** `screen` is what the Console shows, `told` all the tools wrote
// and the planner's words about them, for the first error and the native tools' question; a line goes to the sink as
// it is said.
class Console {
public:
    Console(LineSink sink, void* context)
        : sink_(sink), context_(context), errors_(0), warnings_(0), quiet_(false), began_(std::chrono::steady_clock::now()) {}

    std::string screen, told;
    std::string made;       // what the build made, where it is not the program it hands on: a C6747 build's .out

    // a line of the build's own, as it is
    void say(const std::string& line) {
        told += line + "\n";
        show(line);
    }
    // a line that stops the build: said, and counted an error
    void refuse(const std::string& line) {
        say(line);
        ++errors_;
    }
    // nothing came of the build that the console would count: "nothing to build"
    void hush() { quiet_ = true; }
    // what the build will run after what runs now: "not run" if it stops before
    void plan(const std::string& what, const std::string& tools) { pending_.push_back(std::make_pair(what, tools)); }

    // **An item's lines** (log.cpp, release): the line with the tools that ran and what came of them, then each error
    // and warning they wrote after the same worker.
    void release(const Item& item) {
        for (size_t i = 0; i < pending_.size(); ++i)
            if (pending_[i].first == item.what) { pending_.erase(pending_.begin() + static_cast<std::ptrdiff_t>(i)); break; }
        int errors = 0, warnings = 0;
        size_t ran = 0;
        bool lastWhole = true;
        std::vector<std::string> said;
        for (size_t s = 0; s < item.wrote.size() && s < item.steps.size(); ++s) {
            const Step6& step = item.steps[s];
            ++ran;
            told += item.wrote[s];
            if (!item.wrote[s].empty() && item.wrote[s][item.wrote[s].size() - 1] != '\n') told += "\n";
            const std::vector<std::string> lines = linesOf(item.wrote[s]);
            const int before = errors;
            for (size_t k = 0; k < lines.size(); ++k) {
                const int e = counts(lines[k], "error"), w = counts(lines[k], "warning");
                errors += e;
                warnings += w;
                if (e || w) said.push_back(bare(lines[k]));
            }
            const int status = item.status[s];
            if (status == 0) continue;
            // c90 -c that failed reached its assembler only where what it wrote names it ("c90: masm: ...")
            lastWhole = step.after.empty() || lowered(item.wrote[s]).find(lowered(step.after)) != std::string::npos;
            // A program that crashed ends with a Windows stop code, its top bit taken off (process.cpp): said as one.
            const unsigned code = static_cast<unsigned>(status) | 0x80000000u;
            const char* crash = status < 0x40000000 ? 0
                              : code == 0xC00000FDu ? "a stack overflow"
                              : code == 0xC0000005u ? "an access violation"
                              : code == 0xC0000409u ? "a stack buffer overrun"
                              : code == 0xC000001Du ? "an illegal instruction"
                              : code == 0xC0000094u ? "an integer division by zero"
                              : code == 0xC000013Au ? "Ctrl+C" : "a Windows exception";
            // A step that failed is an error whether or not it said so; its own lines that say "error" count instead.
            if (errors == before) {
                const std::vector<std::string> what = crash != 0 ? std::vector<std::string>() : toldOf(lines, step.tool);
                for (size_t k = 0; k < what.size(); ++k) said.push_back(item.what + ": error: " + what[k]);
                errors += what.empty() ? 1 : static_cast<int>(what.size());
                if (what.empty())
                    said.push_back(item.what + ": error: " + step.tool + (crash != 0 ? std::string(" crashed - ") + crash + " stopped it"
                                                                                      : std::string(" failed")));
            }
            // and the command, among what the tools told - not on the screen
            char returned[64];
            if (crash != 0) std::snprintf(returned, sizeof returned, "stopped with 0x%08X (it crashed)", code);
            else std::snprintf(returned, sizeof returned, "returned %d", status);
            told += "[" + step.tool + " " + returned + " - its command line:]\n> " + step.command + "\n";
            break;
        }
        const std::string mark = laneMark(item.lane);
        show(mark + padded(item.what, 13) + item.tools(ran, lastWhole) + " - " + counted(errors, warnings));
        for (size_t k = 0; k < said.size(); ++k) show(mark + said[k]);
        errors_ += errors;
        warnings_ += warnings;
    }

    // **The last line**: "Success!      <program>   0 errors, 0 warnings   0.1 s", or what the build did not reach and
    // "Failed!       1 error, 0 warnings   0.0 s".
    void end(bool ok, const std::string& program) {
        if (quiet_) return;
        const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - began_).count();
        char count[96];
        std::snprintf(count, sizeof count, "%d error%s, %d warning%s   %.1f s", errors_, errors_ == 1 ? "" : "s",
                      warnings_, warnings_ == 1 ? "" : "s", seconds);
        if (ok) {
            std::string shown = made.empty() ? program : made;
#ifdef _WIN32
            std::replace(shown.begin(), shown.end(), '/', '\\');
#endif
            say(padded("Success!", 14) + (shown.empty() ? std::string() : shown + "   ") + count);
            return;
        }
        for (size_t i = 0; i < pending_.size(); ++i) say(padded("not run", 14) + padded(pending_[i].first, 13) + pending_[i].second);
        pending_.clear();
        say(padded("Failed!", 14) + count);
    }

private:
    void show(const std::string& line) {
        screen += line + "\n";
        if (sink_) sink_(context_, line);
    }

    LineSink sink_;
    void* context_;
    int errors_, warnings_;
    bool quiet_;
    std::chrono::steady_clock::time_point began_;
    std::vector<std::pair<std::string, std::string> > pending_;
};

// **The items at once, jobs() at a time** - the one with the most source first, each one's steps one after another on
// one worker - and their lines said in the order given, whatever order they end in. The first to fail stops the rest:
// those running end, no more start; what ran is said, what did not stays "not run". A build stopped says nothing more.
// True when every item ran and none failed.
bool runItems(std::vector<Item>& items, Console& console) {
    if (items.empty()) return true;
    const unsigned epoch = epochNow();
    std::vector<size_t> order(items.size());
    for (size_t k = 0; k < order.size(); ++k) order[k] = k;
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return items[a].bytes > items[b].bytes; });

    std::atomic<size_t> next(0);
    std::atomic<bool> stop(false);
    std::mutex held, pdb;
    std::condition_variable ended;
    auto work = [&](int lane) {
        // the build's scope, so a Stop before a command starts it runs nothing
        scopeEpoch = epoch;
        ++scopeDepth;
        for (size_t k; (k = next.fetch_add(1)) < order.size();) {
            Item& item = items[order[k]];
            std::vector<std::string> wrote;
            std::vector<int> status;
            const bool run = !stop.load() && cancelEpoch.load() == epoch;
            if (run) {
                std::unique_lock<std::mutex> only(pdb, std::defer_lock);
                if (item.alone) only.lock();
                for (size_t s = 0; s < item.steps.size(); ++s) {
                    std::string out;
                    const int rc = runLine(item.steps[s].command, out, 0, 0, false);
                    wrote.push_back(out);
                    status.push_back(rc);
                    if (rc != 0) { stop.store(true); break; }
                }
            }
            std::lock_guard<std::mutex> lock(held);
            item.wrote.swap(wrote);
            item.status.swap(status);
            item.lane = lane;
            item.started = run;
            item.done = true;
            ended.notify_all();
        }
        --scopeDepth;
    };
    std::vector<std::thread> pool;
    for (size_t t = 0; t < (std::min<size_t>)(items.size(), jobs()); ++t) pool.emplace_back(work, static_cast<int>(t + 1));

    bool failed = false;
    std::vector<char> said(items.size(), 0);
    for (size_t i = 0; i < items.size(); ++i) {
        {
            std::unique_lock<std::mutex> lock(held);
            ended.wait(lock, [&] { return items[i].done; });
        }
        if (failed || cancelEpoch.load() != epoch) { failed = true; continue; }
        if (!items[i].started) { failed = true; continue; }
        console.release(items[i]);
        said[i] = 1;
        if (items[i].failed()) failed = true;
    }
    for (size_t t = 0; t < pool.size(); ++t) pool[t].join();
    if (cancelEpoch.load() != epoch) return false;
    // what ran beside the one that failed, and ended after it
    for (size_t i = 0; failed && i < items.size(); ++i)
        if (!said[i] && items[i].started) console.release(items[i]);
    return !failed;
}

// A C6747 build's TI program: <program>.out, Windows' .exe taken off
std::string tiOut(const std::string& program) {
    std::string out = program;
    if (out.size() > 4 && path::endsIn(out, ".exe")) out.resize(out.size() - 4);
    return out + ".out";
}

// What a tms6747 build runs after the files' items: a CCS project's own assembly, then its link or its archive
// (makeTiProgram) - "not run" when the build stops before them.
void planTi(const Toolchain& tool, const std::string& program, Console& console) {
    if (tool.emulateOnly || tool.emulating) return;
    std::vector<std::string> own = tool.tiLink.assembly;
    own.insert(own.end(), tool.ownAssembly.begin(), tool.ownAssembly.end());
    for (size_t i = 0; i < own.size(); ++i) console.plan(path::filename(own[i]), "asm6x");
    if (!tool.tiLink.library.empty()) console.plan(path::filename(tool.tiLink.library), "ar6x");
    else console.plan(path::filename(tiOut(program)), "lnk6x");
}

void makeTiProgram(Built& result, const Toolchain& tool, const std::string& program, Configuration config,
                   Console& console, const std::vector<std::string>& assembled);
Built linkParts(const Toolchain& tool, const std::vector<Part>& parts, const std::string& arch, Configuration config,
                const std::string& program, Console& console);

// The console's last line, and the build's screen and what its tools told handed on; a build stopped ends without one.
void finish(Built& result, Console& console) {
    if (!buildCancelled()) console.end(result.ok, result.program);
    result.output = console.screen;
    result.told = console.told;
}

}

unsigned buildEpoch() { return epochNow(); }
unsigned buildJobs() { return jobs(); }

int runStep(const std::string& command, const std::string& directory,
            const std::vector<std::pair<std::string, std::string> >& environment, unsigned epoch,
            std::string& output) {
    if (cancelEpoch.load() != epoch) { output += "[stopped]\n"; return kStoppedStatus; }
    Process child;
    if (!child.startCaptured(command, directory, &environment)) return -1;
    int slot = enlist(&child);
    if (cancelEpoch.load() != epoch) child.kill();

    Lines lines(output, 0, 0);
    std::string chunk;
    for (;;) {
        chunk.clear();
        int said = child.readAny(chunk, 0, 200);
        if (said < 0) break;
        if (said > 0) lines.add(chunk);
    }
    lines.end();

    unlist(slot);
    int status = child.finish();
    if (cancelEpoch.load() != epoch) { output += "[stopped]\n"; return kStoppedStatus; }
    return status;
}

namespace {

// What stops a build before anything runs, said as the console says it - and counted an error: a list naming what
// nothing knows (path.h), a program that could not be written where it would go.
bool refusedNamesHere(const Toolchain& tool, Console& console) {
    if (tool.namesRefused.empty()) return false;
    console.refuse(tool.namesRefused);
    return true;
}

// A packing of 1, 2 or 4 for the C6747's c90 or cpp11 (the project's "structAlignment"): compile.dll's plan error, said once.
bool refusedPackingHere(const Toolchain& tool, ToolchainKind kind, const std::string& arch, Console& console) {
    const std::string why = packingRefusal(tool, kind, arch);
    if (why.empty()) return false;
    console.refuse(why);
    return true;
}

bool refusedUnwritableHere(const std::string& program, Console& console) {
    const std::string why = unwritable(program);
    if (why.empty()) return false;
    console.refuse(why);
    return true;
}

const char* const kNoVisualStudio = "no Visual Studio found - cl, ml64 and link cannot be run; name its vcvars64.bat under Tools";

std::string notRunHint(const Toolchain& tool, ToolchainKind kind) {
    return std::string(programOf(tool, kind)) + " could not be run - name it with --c90, --cpp11 or --cl, or put it on PATH";
}

Built buildProgramWith(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
                       Language lang, const std::string& arch, Configuration config, Console& console) {
    Built result;
    if (refusedNamesHere(tool, console)) return result;
    if (refusedPackingHere(tool, kind, arch, console)) return result;

    if (!prepareFor(kind, config, arch)) {
        console.refuse(kNoVisualStudio);
        return result;
    }

    Recipe recipe = programRecipe(tool, kind, sourcePath, lang, arch, config);
    result.program = recipe.assemblyPath;
    result.leftovers = recipe.leftovers;
    result.shalimar = isShalimar(kind);
    if (refusedUnwritableHere(result.program, console)) return result;

    // The program where the recipe would have put it, linked here (linkedHere): its PDB beside it goes with it.
    if (linkedHere(kind, arch)) {
        Built made = linkParts(tool, onePart(kind, lang, std::vector<std::string>(1, sourcePath), path::filename(sourcePath)),
                               arch, config, result.program, console);
        if (!made.ok && !made.diag.present) made.diag = parseDiagnostic(console.told, sourcePath);
        const std::string stem = result.program.substr(0, result.program.size() - 4);
        made.leftovers.push_back(stem + ".pdb");
        made.leftovers.push_back(stem + ".ilk");
        made.program = result.program;
        return made;
    }

    const std::string noLines = lineTableNote(kind, arch, config);
    if (!noLines.empty()) console.say(noLines);

    // Run and Verify run the .out: a single file's build links one beside its .s (5.0).
    const bool tiToo = tool.linkSingleFile && isEmulated(arch) && isEmulatedProgram(result.program);
    const std::string stem = tiToo ? result.program.substr(0, result.program.size() - 2) : std::string();
    std::vector<Item> items(1, oneStep(path::filename(sourcePath), toolchainShown(tool, kind), recipe.command));
    items[0].source = sourcePath;
    console.plan(items[0].what, items[0].tools());
    if (tiToo) planTi(tool, stem, console);
    result.ok = runItems(items, console);
    if (buildCancelled()) return result;

    result.diag = parseDiagnostic(console.told, sourcePath);
    if (!result.ok && !items[0].status.empty() &&
        (items[0].status[0] < 0 || (!result.diag.present && looksLikeMissingProgram(console.told))))
        console.say(notRunHint(tool, kind));
    if (result.ok && tiToo) makeTiProgram(result, tool, stem, config, console, std::vector<std::string>());
    return result;
}

struct ProgramAgain {
    const Toolchain* tool; ToolchainKind kind; const std::string* source; Language lang;
    const std::string* arch; Configuration config; LineSink sink; void* context;
    Built operator()() const {
        Console console(sink, context);
        Built made = buildProgramWith(*tool, kind, *source, lang, *arch, config, console);
        finish(made, console);
        return made;
    }
};

}

Built buildProgram(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
                   Language lang, const std::string& arch, Configuration config,
                   LineSink sink, void* context) {
    ProgramAgain again = {&tool, kind, &sourcePath, lang, &arch, config, sink, context};
    return withNativeFallback(again(), arch, sink, context, again);
}

namespace {

// in quotes, a folder's final backslashes doubled, as the C runtime splits a command line: -i "lib\" would end
// in \", a quote of the text, and run on into the next argument
std::string q(const std::string& s) {
    const size_t last = s.find_last_not_of('\\');
    return "\"" + s + std::string(last == std::string::npos ? s.size() : s.size() - 1 - last, '\\') + "\"";
}

bool copyText(const std::string& from, const std::string& to) {
    std::FILE* in = path::open(from, "rb");
    if (!in) return false;
    std::FILE* out = path::open(to, "wb");
    if (!out) { std::fclose(in); return false; }
    char buffer[4096];
    size_t got;
    bool ok = true;
    while ((got = std::fread(buffer, 1, sizeof buffer, in)) > 0)
        if (std::fwrite(buffer, 1, got, out) != got) { ok = false; break; }
    std::fclose(in);
    if (std::fclose(out) != 0) ok = false;
    return ok;
}

// The linker command file lnk6x needs: one flat memory for the C6747 with every section the
// compilers and TI's runtime write placed in it - the file VM6747/tests/ti.sh links with.
// A function and not a std::string global: see debugger.cpp - a native global with a destructor killed the mixed-mode window before main.
std::string tiLinkCmd() {
    return
    std::string("/* one flat memory for the C6747 and every section in it - written by ") + product::kName + " */\n" +
    "--rom_model\n--stack_size=0x100000\n--heap_size=0x1000000\n--args=0x1000\n"
    "MEMORY\n{\n    RAM : origin = 0xC0000000, length = 0x04000000\n}\n"
    "SECTIONS\n{\n"
    "    .text        > RAM\n    .const       > RAM\n    .data        > RAM\n    .bss         > RAM\n"
    "    .far         > RAM\n    .fardata     > RAM\n    .neardata    > RAM\n    .rodata      > RAM\n"
    "    .cinit       > RAM\n    .init_array  > RAM\n    .switch      > RAM\n    .cio         > RAM\n"
    "    .stack       > RAM\n    .sysmem      > RAM\n    .args        > RAM\n    .vm6747.eh   > RAM\n"
    "    .c6xabi.exidx > RAM\n    .c6xabi.extab > RAM\n    vectors      > RAM\n}\n";
}

std::vector<std::string> assemblyIn(const std::string& dir) {
    std::vector<std::string> found;
    std::vector<path::Entry> all = path::entries(dir);
    for (size_t i = 0; i < all.size(); ++i) {
        const std::string& n = all[i].name;
        // a name with a blank in it is a file like any other - every command line here quotes its names; "my util.c"
        // was compiled and then left out of the assembly, and the link missed what it defines (the review of 2026-12-02)
        if (!all[i].directory && n.size() > 2 && path::endsIn(n, ".s"))
            found.push_back(path::join(dir, n));
    }
    return found;
}

// **A tms6747 build is a TI program** (R5): asm6x makes each .s in <program>.vm a TI object and lnk6x links
// them against RTS6x, or TI's runtime named under Tools, into <program>.out, which Run hands to sim6747.
// A refusal, a failed link or no .out at all fails the build (D2), unless emulateOnly or an Emulate asks for none.
// The .s the files' items assembled already (`assembled`, linkParts) have their objects beside them; every other .s
// there - a Shalimar program's, its runtime's, a single file's - is assembled here, a line each on the console.
void makeTiProgram(Built& result, const Toolchain& tool, const std::string& program, Configuration config,
                   Console& console, const std::vector<std::string>& assembled) {
    if (!result.ok) return;
    // **A tms6747 build without a .out is a failed build** (D2), unless the project or the run asks for none.
    auto fail = [&](const std::string& line) { result.ok = false; console.refuse(line); };
    if (tool.emulateOnly || tool.emulating) {
        console.say(tool.emulating ? "[no .out: Emulate on vm6747 runs the assembly]"
                                   : "[no .out: the project says emulateOnly - Run is Emulate on vm6747]");
        return;
    }
    const std::string asMissing = c6xAssemblerMissing();
    if (!asMissing.empty()) { fail(asMissing); return; }
    std::string as = c6xAssembler();
    std::string dir = result.program;
    std::vector<std::string> sources;
    // A single file's build is one .s, not a .vm directory: it is linked as well, beside itself (5.0).
    if (!path::isDirectory(dir) && isEmulatedProgram(dir)) {
        sources.push_back(dir);
        dir = path::parent(dir);
    } else {
        sources = assemblyIn(dir);
    }
    if (sources.empty()) return;
    std::string say;
    // Shalimar's runtime packaged as a library beside RTS6x - shmrt6x.lib, or shmrt6xd.lib for a Debug build -
    // is linked with -l like it; with TI's runtime named, or none packaged, its assembly is copied in as before.
    const std::string shmLib = config == ConfigDebug ? "shmrt6xd.lib" : "shmrt6x.lib";
    const bool shmPacked = result.shalimar && settings::namedTi().empty() && !rts6xRuntimeDir().empty() &&
                           path::exists(path::join(rts6xRuntimeDir(), shmLib));
    if (result.shalimar && !shmPacked) {
        // the runtime's assembly, copied in and assembled here rather than
        // beside the editor, which is the installation's to keep
        std::string runtime = shalimarRuntimeDir(config);
        std::string into = path::join(dir, "shmrt");
        path::makeDirectories(into);
        std::vector<std::string> theirs = assemblyIn(runtime);
        for (size_t i = 0; i < theirs.size(); ++i) {
            std::string to = path::join(into, path::filename(theirs[i]));
            if (!copyText(theirs[i], to)) { say = "cannot copy the Shalimar runtime's " + path::filename(theirs[i]); break; }
            sources.push_back(to);
        }
        if (!say.empty()) { fail(say); return; }
    }
    // compact instructions off is the assembler's to honour (cpp11 -S only passes the word to an asm6x it runs)
    const std::string compress =
        configFlags(tool, ToolCxx1, config, "tms6747").find("--no_compress") != std::string::npos ? " --no_compress" : "";
    std::vector<std::string> done;
    for (size_t i = 0; i < assembled.size(); ++i) done.push_back(path::lower(path::withSlashes(assembled[i])));
    std::vector<std::string> objects;
    std::vector<Item> items;
    for (size_t i = 0; i < sources.size(); ++i) {
        const std::string obj = sources[i].substr(0, sources[i].size() - 2) + ".obj";
        objects.push_back(obj);
        if (std::find(done.begin(), done.end(), path::lower(path::withSlashes(sources[i]))) != done.end()) continue;
        Item item = oneStep(path::filename(sources[i]), "asm6x", q(as) + compress + " " + q(sources[i]) + " -o " + q(obj));
        item.bytes = bytesOf(sources[i]);
        items.push_back(item);
    }
    if (!runItems(items, console)) {
        result.ok = false;
        console.told += "asm6x refused the assembly - the emulator would run it, but it is not a TI program\n";
        return;
    }
    // A CCS project's own assembly (a vectors.asm): each assembled where it is, its object put here beside the others,
    // as Black and Grey do it - never beside the source, in the CCS folder. A .pro's the same (compile 1.21).
    std::vector<std::string> own = tool.tiLink.assembly;
    own.insert(own.end(), tool.ownAssembly.begin(), tool.ownAssembly.end());
    items.clear();
    for (size_t i = 0; i < own.size(); ++i) {
        std::string leaf = path::filename(own[i]);
        size_t dot = leaf.find_last_of('.');
        std::string obj = path::join(dir, (dot == std::string::npos ? leaf : leaf.substr(0, dot)) + ".obj");
        if (std::find(objects.begin(), objects.end(), obj) != objects.end())
            obj = path::join(dir, leaf + ".obj");                   // main.c and main.asm: both kept
        Item item = oneStep(leaf, "asm6x", q(as) + compress + " " + q(own[i]) + " -o " + q(obj));
        item.bytes = bytesOf(own[i]);
        items.push_back(item);
        objects.push_back(obj);
    }
    if (!runItems(items, console)) {
        result.ok = false;
        console.told += "asm6x refused the project's own assembly - see its messages above\n";
        return;
    }

    // **A CCS library configuration is archived, not linked** (2026-12-17, the user: "If we are compiling a ccs library
    // project, where the settings say, it is library"): ar6x, beside GRIDE as lnk6x is, makes the .lib afresh from
    // these objects - the configuration's own folder under GRIDE's for the project, never CCS's.
    if (!tool.tiLink.library.empty()) {
        const std::string lib = tool.tiLink.library;
        const std::string ar = path::besideProgram("ar6x.exe");
        if (ar.empty() || !path::exists(ar)) { fail("no ar6x beside " + std::string(product::kName) + " - a CCS library is archived by GRIDE's own ar6x"); return; }
        path::makeDirectories(path::parent(lib));
        path::remove(lib);
        std::string archive = q(ar) + " -r " + q(lib);
        for (size_t i = 0; i < objects.size(); ++i) archive += " " + q(objects[i]);
        std::vector<Item> archiving(1, oneStep(path::filename(lib), "ar6x", archive));
        const bool archived = runItems(archiving, console);
        if (!archived || !path::exists(lib)) {
            if (archived) fail("ar6x did not make " + path::filename(lib));
            result.ok = false;
            return;
        }
        result.program = lib;
        return;
    }

    // **RTS6x unless TI's own compiler directory is named under Tools** (5.1): GRIDE's lnk6x against
    // rts6x.lib beside the editor, so nothing of TI's is on the link line; a CCS found, not named, does not count.
    const std::string named = settings::namedTi(), ours = rts6xRuntimeDir();
    const bool rts6x = named.empty() && !ours.empty();
    std::string ti = rts6x ? std::string() : settings::ti();
    const std::string made = "[" + std::to_string(objects.size()) + " TI objects made] no .out: ";
    if (!rts6x && ti.empty()) {
        fail(made + "a tms6747 build links against RTS6x in lib/tms6747 beside " + product::kName +
             ", or TI's runtime when its compiler directory is named under Tools, and neither is here");
        return;
    }
    // A CCS found rather than named ships rts6740_elf.lib alone, and these objects want the
    // unwind personality only rts6740_elf_eh.lib has - so without one in reach, stop at objects.
    std::string lib = rts6x ? ours : path::join(ti, "lib"), extra = rts6x ? std::string() : settings::tilib();
    const bool eh = rts6x || path::exists(path::join(lib, "rts6740_elf_eh.lib")) ||
                    (!extra.empty() && path::exists(path::join(extra, "rts6740_elf_eh.lib")));
    if (!eh && named.empty()) {
        fail(made + ti + " has only rts6740_elf.lib - these objects need rts6740_elf_eh.lib, "
             "named under Tools (TI library directory)");
        return;
    }
    // The project's own C6000 linker where one is named, TI's otherwise; the runtime and the
    // command file are TI's either way. See settings::tilinker and tiLinker, which also says when
    // a linker that was named has gone, so that TI's standing in for it is never silent.
    LinkerChoice choice = rts6x ? ourLinker() : tiLinker(settings::tilinker(), settings::namedTilinker(), ti);
    if (choice.path.empty()) {
        fail(!choice.say.empty() ? choice.say
             : rts6x ? std::string("no lnk6x beside the editor - RTS6x's link needs GRIDE's own C6000 linker")
             : "no lnk6x under " + ti + " - Tools names TI's C6000 compiler directory, the one with bin\\lnk6x");
        return;
    }
    if (!choice.say.empty()) console.say(choice.say);
    std::string lnk = choice.path;
    // **A CCS project's link is the project's**: its .cmd files, sizes, search paths, libraries
    // and initialisation model, as .cproject says them (ccs/ccsproject.h); GRIDE's own flat memory map otherwise.
    const TiLink& given = tool.tiLink;
    std::string cmdfile = path::join(dir, "ti-link.cmd");
    // a .pro's own command file (compile 1.21) is in cmdFiles with "given" false: linked as the block links it
    if (given.cmdFiles.empty()) {
        if (std::FILE* f = path::open(cmdfile, "wb")) { std::fputs(tiLinkCmd().c_str(), f); std::fclose(f); }
    }
    // the exception-handling build of TI's runtime where there is one (CCS
    // ships the other; the C++ programs need this one), else the shipped one
    // RTS6x comes in two: rts6x.lib built at -O2 for a Release build, rts6xd.lib at -O0 with _DEBUG for a Debug one.
    // A project read from CCS (its link settings given, a linker command file of its own) links the optimized one in
    // both, as CCS links its one rts6740 library in both: that command file is a board's memory, sized for it. With
    // rts6xd.lib the Debug program of ccsSampleExt asked 339 KB of the 256 KB its C6747.cmd gives.
    const bool ccsMemory = given.given && !given.cmdFiles.empty();
    const std::string ours6x = config == ConfigDebug && !ccsMemory ? "rts6xd.lib" : "rts6x.lib";
    std::string rts = rts6x ? ours6x : eh ? "rts6740_elf_eh.lib" : "rts6740_elf.lib";
    const std::string out = tiOut(program);
    std::string link = q(lnk) + " -mv6740 --abi=eabi -i " + q(lib) + (extra.empty() ? std::string() : " -i " + q(extra));
    for (size_t i = 0; i < given.searchPaths.size(); ++i) {
        if (path::isDirectory(given.searchPaths[i])) { link += " -i " + q(given.searchPaths[i]); continue; }
        console.say("[library search path not on this machine, left out: " + given.searchPaths[i] + "]");
    }
    if (!given.cmdFiles.empty()) {
        for (size_t i = 0; i < given.cmdFiles.size(); ++i) link += " " + q(given.cmdFiles[i]);
    } else {
        link += " " + q(cmdfile);
    }
    if (given.given && !given.heap.empty()) link += " --heap_size=" + given.heap;
    if (given.given && !given.stack.empty()) link += " --stack_size=" + given.stack;
    // the project's names for its command files' #ifdef (CCS's OMAPL137.cmd: DSP_CORE)
    for (size_t i = 0; given.given && i < given.defines.size(); ++i) link += " " + q("--define=" + given.defines[i]);
    if (given.given && given.romModel == 1) link += " --rom_model";
    if (given.given && given.romModel == 0) link += " --ram_model";
    // TI's linker takes c_int00 from the library only under --rom_model, the model CCS defaults to.
    if (!rts6x && (!given.given || given.romModel < 0) && lnk.compare(0, ti.size(), ti) == 0)
        link += " --rom_model";
    for (size_t i = 0; i < objects.size(); ++i) link += " " + q(objects[i]);
    std::string ownLibs;   // the project's own libraries, for the line the kept text has of the link
    if (given.given && !given.libraries.empty()) {
        // With RTS6x a project's TI runtime - libc.a, read as rts6740_elf_eh.lib, or either rts6740 - is RTS6x's
        // for the configuration, rts6x.lib or rts6xd.lib; a project naming rts6x.lib itself gets the same choice.
        // The runtime is known by its file's name wherever it lies, as Black and Grey know it: a copy of rts6740_elf.lib
        // in a CCS project's folder comes here by its path, was not known for the runtime and was linked beside RTS6x -
        // two runtimes in one program, which printed nothing (the review of 2026-12-16). With RTS6x it is linked once.
        std::vector<std::string> libs;
        bool runtimeNamed = false;
        for (size_t i = 0; i < given.libraries.size(); ++i) {
            std::string one = given.libraries[i];
            const std::string leaf = path::lower(path::filename(one));
            if (leaf == "libc.a" || leaf.compare(0, 7, "rts6740") == 0 || leaf == "rts6x.lib" || leaf == "rts6xd.lib") {
                if (rts6x && runtimeNamed) continue;
                if (rts6x) one = ours6x;
                rts = one;
                runtimeNamed = true;
            }
            libs.push_back(one);
        }
        // The runtime is linked whether the configuration names it or not, then last, as Black and Grey link it: the
        // libraries lying in a CCS project are given here too now (2026-12-16), and a project whose options named none of
        // TI's runtime was linked with those alone - every printf and _c_int00 unresolved. Named, it stays where the
        // project has it: after the project's own files, as CCS's link line has libc.a (ccs/ccsproject.cpp).
        if (!runtimeNamed) libs.push_back(rts);
        for (size_t i = 0; i < libs.size(); ++i)
            if (libs[i] != rts) ownLibs += ", " + path::filename(libs[i]);
        if (shmPacked) link += " -l " + shmLib;
        for (size_t i = 0; i < libs.size(); ++i) link += " -l " + q(libs[i]);     // a path may hold a blank
    } else {
        // Shalimar's runtime before the C runtime it calls into, so lnk6x finds what it needs after it.
        if (shmPacked) link += " -l " + shmLib;
        link += " -l " + rts;
        // The project's own, as Black and Grey link them; the shared lists are for host links (the bridge's toolFrom).
        for (size_t i = 0; i < tool.libraries.size(); ++i) link += " -l " + q(tool.libraries[i]);
    }
    // the map beside the program, as Black, Grey and the block's links leave it (2026-12-07: a CCS project built here
    // left none, where CCS writes ${ProjName}.map) - TI's spelling, which GRIDE's lnk6x takes too
    link += " --map_file=" + q(out.substr(0, out.size() - 4) + ".map");
    // and the program as Intel HEX beside it, for a device programmer (the user, 2026-12-22), as Black's and Grey's links
    // leave it: GRIDE's own lnk6x since 1.16 writes it (--hex). TI's lnk6x, which a project may link with, has no such
    // option - its hex6x makes the file - so it is asked of a linker whose --version says it is GRIDE's 1.16 or later.
    {
        std::string said;
        runCaptured(q(choice.path) + " --version", said);
        unsigned major = 0, minor = 0;
        if (said.compare(0, 6, "lnk6x ") == 0 && sscanf(said.c_str() + 6, "%u.%u", &major, &minor) == 2 &&
            (major > 1 || (major == 1 && minor >= 16)))
            link += " --hex";
    }
    link += " -o " + q(out);
    // what the link takes, in a line among what the tools told: the console says the link's file and tool alone
    console.told += "$ lnk6x " + std::to_string(objects.size()) + " objects, " + (shmPacked ? shmLib + ", " : std::string()) + rts + ownLibs +
                    (!given.cmdFiles.empty() ? ", " + path::filename(given.cmdFiles[0]) : std::string()) + " -o " + path::filename(out) + "\n";
    std::vector<Item> linking(1, oneStep(path::filename(out), "lnk6x", link));
    if (!runItems(linking, console)) {
        result.ok = false;
        console.told += "lnk6x did not link it - see its messages above\n";
        return;
    }
    console.made = out;
}

}

// RTS6x's link is GRIDE's own lnk6x: the one settings.json names, else the one beside the editor.
LinkerChoice ourLinker() {
    LinkerChoice choice;
    std::string named = settings::tilinker();
    choice.path = !named.empty() && path::exists(named) ? named : path::besideProgram("lnk6x.exe");
    return choice;
}

// Nothing named: TI's own, .exe or not. Named and there: that one, and the
// console says which, because ours and TI's carry the same name and only the
// path tells them apart. Named and gone: TI's, and the console says so.
LinkerChoice tiLinker(const std::string& chosen, const std::string& named,
                      const std::string& tiDir) {
    LinkerChoice choice;
    // --tilinker skips the check settings::tilinker() makes, so a path typed wrong arrives here
    // whole. It is a choice stated for this run: say that it is not there, rather than falling
    // through to TI's and failing with TI's directory named, which is not what went wrong.
    if (!chosen.empty() && !path::exists(chosen)) {
        choice.say = "the linker named for tms6747 is not there: " + chosen;
        return choice;
    }
    if (!chosen.empty()) {
        choice.path = chosen;
        choice.say = "[linking with " + chosen + "]";
        return choice;
    }
    std::string theirs = path::join(path::join(tiDir, "bin"), "lnk6x.exe");
    if (!path::exists(theirs)) theirs = path::join(path::join(tiDir, "bin"), "lnk6x");
    if (!path::exists(theirs)) return choice;
    choice.path = theirs;
    if (!named.empty())
        choice.say = "[" + named + " is not there - linking with TI's " + theirs + "]";
    return choice;
}

namespace {

Built buildTargetWith(const Toolchain& tool, ToolchainKind kind,
                      const std::vector<std::string>& sources, Language lang,
                      const std::string& arch, Configuration config,
                      const std::string& program, Console& console) {
    Built result;
    if (refusedNamesHere(tool, console)) return result;
    if (refusedPackingHere(tool, kind, arch, console)) return result;

    if (sources.empty()) {
        console.say("nothing to build");
        console.hush();
        return result;
    }
    if (refusedUnwritableHere(program, console)) return result;
    // linked here; and for the C6747 each source to its .s and a TI object, a line a file - linkParts' items
    if (linkedHere(kind, arch) || (isEmulated(arch) && !isShalimar(kind)))
        return linkParts(tool, onePart(kind, lang, sources, std::string()), arch, config, program, console);

    if (!prepareFor(kind, config, arch)) {
        console.refuse(kNoVisualStudio);
        return result;
    }

    const std::string noLines = lineTableNote(kind, arch, config);
    if (!noLines.empty()) console.say(noLines);

    // One command: a Shalimar program's one compilation for the C6747, or a compiler that links what it compiles - a
    // line by the file it writes.
    Recipe recipe = targetRecipe(tool, kind, sources, lang, arch, config, program);
    result.program = recipe.assemblyPath;
    result.shalimar = isShalimar(kind);
    result.leftovers = recipe.leftovers;
    const bool emulated = isEmulated(arch);
    std::vector<Item> items(1, oneStep(path::filename(emulated ? sources[0] : program), toolchainShown(tool, kind), recipe.command));
    items[0].source = sources[0];
    for (size_t i = 0; i < sources.size(); ++i) items[0].bytes += bytesOf(sources[i]);
    console.plan(items[0].what, items[0].tools());
    if (emulated) planTi(tool, program, console);

    result.ok = runItems(items, console);
    if (buildCancelled()) return result;
    result.diag = parseDiagnostic(console.told, sources[0]);

    if (!result.ok && !items[0].status.empty() &&
        (items[0].status[0] < 0 || (!result.diag.present && looksLikeMissingProgram(console.told))))
        console.say(notRunHint(tool, kind));

    for (size_t i = 0; i < result.leftovers.size(); ++i)
        path::remove(result.leftovers[i]);
    result.leftovers.clear();
    if (emulated) makeTiProgram(result, tool, program, config, console, std::vector<std::string>());
    return result;
}

struct TargetAgain {
    const Toolchain* tool; ToolchainKind kind; const std::vector<std::string>* sources; Language lang;
    const std::string* arch; Configuration config; const std::string* program; LineSink sink; void* context;
    Built operator()() const {
        Console console(sink, context);
        Built made = buildTargetWith(*tool, kind, *sources, lang, *arch, config, *program, console);
        finish(made, console);
        return made;
    }
};

}

Built buildTarget(const Toolchain& tool, ToolchainKind kind,
                  const std::vector<std::string>& sources, Language lang,
                  const std::string& arch, Configuration config,
                  const std::string& program, LineSink sink, void* context) {
    TargetAgain again = {&tool, kind, &sources, lang, &arch, config, &program, sink, context};
    return withNativeFallback(again(), arch, sink, context, again);
}

namespace {

Built buildPartsWith(const Toolchain& tool, const std::vector<Part>& parts,
                     const std::string& arch, Configuration config,
                     const std::string& program, Console& console) {
    Built result;
    if (refusedNamesHere(tool, console)) return result;
    for (size_t i = 0; i < parts.size(); ++i)
        if (refusedPackingHere(tool, toolchainOf(tool, parts[i]), arch, console)) return result;

    if (parts.empty()) {
        console.say("nothing to build");
        console.hush();
        return result;
    }
    if (refusedUnwritableHere(program, console)) return result;

    // One part is its compiler's own link - unless the project names libraries, which cc1 and
    // cxx1 do not take: those go to the host's linker below, with the objects. The emulated
    // target links nothing and a Shalimar program links its own runtime, so those two stay -
    // but for a Windows program of the three, which is linked here with the runtime chosen for it.
    if (parts.size() == 1) {
        ToolchainKind only = toolchainOf(tool, parts[0]);
        // a .pro's own assembly is assembled for the link here on Windows (compile 1.21)
        if ((tool.libraries.empty() || isEmulated(arch) || isShalimar(only)) && (tool.ownAssembly.empty() || isEmulated(arch)) && !linkedHere(only, arch))
            return buildTargetWith(tool, only, parts[0].sources, parts[0].lang, arch, config, program, console);
    }
    return linkParts(tool, parts, arch, config, program, console);
}

// **Each part to objects by its compiler, and the objects linked here**: a program of several parts, or of
// one whose compiler is not to link it. On Windows the link takes the C runtime chosen for it (windowsCrt) -
// said once - and a Shalimar program the Shalimar runtime built for that runtime, before the project's libraries.
// **A line a file** (Setup 1.10.50): each source is an item of its own - a compiler's -c of it, which on Windows
// assembles what it compiled ("c90 -> masm"); for the C6747 its -S and the asm6x of the .s ("c90 -> asm6x") - all
// of them jobs() at a time; then the project's own assembly, and the link, a line each.
Built linkParts(const Toolchain& tool, const std::vector<Part>& parts, const std::string& arch, Configuration config,
                const std::string& program, Console& console) {
    Built result;

    for (size_t i = 0; i < parts.size(); ++i) {
        const std::string noLines = lineTableNote(toolchainOf(tool, parts[i]), arch, config);
        if (noLines.empty()) continue;
        console.say(noLines);
        break;
    }

    // cl's objects name Microsoft's runtime themselves, and they and clang's CodeView are Microsoft's link.exe's in a Debug build
    bool withCpp = false, clObjects = false, clangCodeView = false, shalimar = false;
    for (size_t i = 0; i < parts.size(); ++i) {
        ToolchainKind kind = toolchainOf(tool, parts[i]);
        if (!prepareFor(kind, config, arch)) {
            console.refuse(kNoVisualStudio);
            return result;
        }
        if (parts[i].lang == LangCpp) withCpp = true;
        if (kind == ToolMsvc) clObjects = true;
        if (isShalimar(kind)) shalimar = true;
        if (debugsWithCodeView(kind, arch, config)) clangCodeView = true;
    }
    const bool microsoftDebug = clObjects || clangCodeView;

    // For the emulated target the parts' assembly is the program: each part
    // writes its .s files straight into <program>.vm, and there is no link.
    const bool emulated = isEmulated(arch);
    std::string objects = emulated ? emulatedProgram(program) : temporaryDirectory((std::string(product::kLower) + "-parts").c_str());
    if (emulated) path::removeTree(objects);
    path::makeDirectories(objects);

    // The C6747's .s made a TI object in the file's own item, where a TI program is to be made and asm6x is here;
    // makeTiProgram says why not otherwise, and assembles whatever .s no item did.
    const bool tiProgram = emulated && !tool.emulateOnly && !tool.emulating && c6xAssemblerMissing().empty();
    const std::string as6x = tiProgram ? c6xAssembler() : std::string();
    const std::string compress = tiProgram && configFlags(tool, ToolCxx1, config, "tms6747").find("--no_compress") != std::string::npos
                                     ? " --no_compress" : "";
    // c90's and cpp11's -c for Windows assemble what they compile: with GRIDE's masm, or the assembler named under Tools
    const std::string hostAssembler = settings::assembler().empty() ? std::string("masm") : toolWord(settings::assembler());

    std::vector<Item> items;
    std::vector<ToolchainKind> kinds;          // each item's compiler
    std::vector<std::string> made, assembled;
    for (size_t i = 0; i < parts.size(); ++i) {
        const ToolchainKind kind = toolchainOf(tool, parts[i]);
        const std::string compiler = toolchainShown(tool, kind);
        // a Debug build's cl writes the one PDB objectRecipe names for every source
        const bool alone = kind == ToolMsvc && config == ConfigDebug;
        const std::vector<std::string>& sources = parts[i].sources;
        if (emulated || isShalimar(kind)) {
            // the C6747's recipe is one command a source already, each writing its .s (named apart where two
            // sources share a name); a Shalimar program for Windows is one compilation
            std::vector<std::string> theirs;
            const Recipe recipe = objectRecipe(tool, kind, sources, parts[i].lang, arch, config, objects, theirs);
            made.insert(made.end(), theirs.begin(), theirs.end());
            if (recipe.commands.size() == sources.size() && theirs.size() == sources.size()) {
                for (size_t s = 0; s < sources.size(); ++s) {
                    Item item = oneStep(path::filename(sources[s]), compiler, recipe.commands[s]);
                    item.source = sources[s];
                    item.bytes = bytesOf(sources[s]);
                    item.alone = alone;
                    if (tiProgram && path::endsIn(theirs[s], ".s")) {
                        const std::string obj = theirs[s].substr(0, theirs[s].size() - 2) + ".obj";
                        const Step6 assemble = {"asm6x", q(as6x) + compress + " " + q(theirs[s]) + " -o " + q(obj), std::string()};
                        item.steps.push_back(assemble);
                        assembled.push_back(theirs[s]);
                    }
                    items.push_back(item);
                    kinds.push_back(kind);
                }
            } else {
                Item item = oneStep(path::filename(sources[0]), compiler, recipe.command);
                item.source = sources[0];
                for (size_t s = 0; s < sources.size(); ++s) item.bytes += bytesOf(sources[s]);
                item.alone = alone;
                items.push_back(item);
                kinds.push_back(kind);
            }
            continue;
        }
        // a compiler's -c, one source at a time: what it says, and how it ends, is that file's
        for (size_t s = 0; s < sources.size(); ++s) {
            std::vector<std::string> theirs;
            const Recipe recipe = objectRecipe(tool, kind, std::vector<std::string>(1, sources[s]), parts[i].lang, arch, config,
                                               objects, theirs);
            made.insert(made.end(), theirs.begin(), theirs.end());
            Item item = oneStep(path::filename(sources[s]), compiler, recipe.command);
            if (arch == "x86_64-windows" && usesArch(kind)) item.steps[0].after = hostAssembler;
            item.source = sources[s];
            item.bytes = bytesOf(sources[s]);
            item.alone = alone;
            items.push_back(item);
            kinds.push_back(kind);
        }
    }

    // what runs after the files, "not run" if one of them fails
    for (size_t i = 0; i < items.size(); ++i) console.plan(items[i].what, items[i].tools());
    const std::string hostAs = settings::assembler().empty() ? path::besideProgram("masm.exe") : settings::assembler();
    const std::string linker = config == ConfigDebug && microsoftDebug ? std::string("link.exe") : linkerName(withCpp);
    if (emulated) {
        planTi(tool, program, console);
    } else {
        if (arch == "x86_64-windows")
            for (size_t i = 0; i < tool.ownAssembly.size(); ++i) console.plan(path::filename(tool.ownAssembly[i]), toolWord(hostAs));
        console.plan(path::filename(program), toolWord(linker));
    }

    if (!runItems(items, console)) {
        if (!buildCancelled()) {
            size_t failed = 0;
            while (failed + 1 < items.size() && !(items[failed].started && items[failed].failed())) ++failed;
            result.diag = parseDiagnostic(console.told, items[failed].source);
            const Item& it = items[failed];
            if (!it.status.empty() && it.status.size() == 1 &&
                (it.status[0] < 0 || (!result.diag.present && looksLikeMissingProgram(console.told))))
                console.say(notRunHint(tool, kinds[failed]));
        }
        path::removeTree(objects);
        return result;
    }

    if (emulated) {
        result.program = objects;
        result.ok = true;
        for (size_t i = 0; i < parts.size(); ++i)
            if (isShalimar(toolchainOf(tool, parts[i]))) result.shalimar = true;
        makeTiProgram(result, tool, program, config, console, assembled);
        return result;
    }

    // **A .pro's own assembly, whatever compiler is selected** (compile 1.21, the user: ".cmd and .asm inside a .c
    // project or .cpp project, would be acceptable to all of the options other than shalimar"): GRIDE's masm - or the
    // assembler named under Tools - makes each .asm an object for this link, as the block plans it. It was left out.
    if (arch == "x86_64-windows" && !tool.ownAssembly.empty()) {
        const bool ml64 = path::lower(path::filename(hostAs)).compare(0, 4, "ml64") == 0;
        std::vector<Item> own;
        for (size_t i = 0; i < tool.ownAssembly.size(); ++i) {
            const std::string leaf = path::filename(tool.ownAssembly[i]);
            const size_t dot = leaf.find_last_of('.');
            std::string obj = path::join(objects, (dot == std::string::npos ? leaf : leaf.substr(0, dot)) + ".obj");
            if (std::find(made.begin(), made.end(), obj) != made.end()) obj = path::join(objects, leaf + ".obj");   // main.c and main.asm: both kept
            const std::string command = ml64 ? q(hostAs) + " /nologo /c /Fo" + q(obj) + " " + q(tool.ownAssembly[i])
                                             : q(hostAs) + " -t x64 " + q(tool.ownAssembly[i]) + " -o " + q(obj);
            Item item = oneStep(leaf, toolWord(hostAs), command);
            item.bytes = bytesOf(tool.ownAssembly[i]);
            own.push_back(item);
            made.push_back(obj);
        }
        if (!runItems(own, console)) {
            console.told += path::filename(hostAs) + " refused the project's own assembly - see its messages above\n";
            path::removeTree(objects);
            return result;
        }
    }

    std::string crt;
    if (arch == "x86_64-windows") {
        const WindowsCrt chosen = windowsCrt(config, clObjects);
        if (!chosen.error.empty()) {
            console.refuse(chosen.error);
            path::removeTree(objects);
            return result;
        }
        for (size_t at = 0; at < chosen.said.size();) {
            size_t end = chosen.said.find('\n', at);
            if (end == std::string::npos) end = chosen.said.size();
            console.say(chosen.said.substr(at, end - at));
            at = end + 1;
        }
        if (!chosen.warning.empty()) console.say(chosen.warning);
        crt = chosen.libraries;
        // the Shalimar runtime built for that C runtime, the session's (-debug) where shalimar was given --debug
        if (shalimar) {
            const bool session = configFlags(tool, ToolShc, config, arch).find("--debug") != std::string::npos;
            const std::string shm = windowsShalimarRuntime(tool, chosen.crt, session);
            if (path::exists(shm)) {
                made.push_back(shm);
                console.say("[" + path::filename(shm) + " linked first: the Shalimar runtime]");
            } else {
                console.say("[" + path::filename(shm) + " is not beside " + product::kName + " (" + path::parent(shm) +
                            ") - the link may miss the Shalimar runtime]");
            }
        }
    }

    Recipe link = linkRecipe(tool, made, withCpp, arch, config, program, crt, microsoftDebug);
    std::vector<Item> linking(1, oneStep(path::filename(program), toolWord(linker), link.command));
    const bool linked = runItems(linking, console);

#ifdef __APPLE__
    // **The DWARF is in the objects, and the objects are about to go.** On a Mac the linker leaves
    // debug information in the objects and maps to them; only a driver that compiled the sources runs dsymutil, and a link of objects gets no bundle however many -g it is given.
    // So the bundle is asked for here, or a breakpoint in a project of two compilers stops nowhere.
    if (linked && config == ConfigDebug)
        runCaptured("dsymutil \"" + program + "\"", console.told);
#endif

    path::removeTree(objects);

    if (!linked) {
        const int status = linking[0].status.empty() ? kStoppedStatus : linking[0].status[0];
        if (status < 0) {
            console.say(linkerName(withCpp) +
                        " could not be run - it is the host's linker, and on Windows "
                        "Visual Studio's, found where its installation keeps it");
        } else if (arch == "x86_64-windows" && status != kStoppedStatus) {
            // said as the compilers say a failed link of their own, so the question of the native tools is put
            console.told += "the link failed - the command was:\n  " + link.command + "\n";
        }
        return result;
    }

    result.program = program;
    result.shalimar = shalimar;
    result.ok = true;
    return result;
}

struct PartsAgain {
    const Toolchain* tool; const std::vector<Part>* parts; const std::string* arch;
    Configuration config; const std::string* program; LineSink sink; void* context;
    Built operator()() const {
        Console console(sink, context);
        Built made = buildPartsWith(*tool, *parts, *arch, config, *program, console);
        finish(made, console);
        return made;
    }
};

}

Built buildParts(const Toolchain& tool, const std::vector<Part>& parts,
                 const std::string& arch, Configuration config,
                 const std::string& program, LineSink sink, void* context) {
    PartsAgain again = {&tool, &parts, &arch, config, &program, sink, context};
    return withNativeFallback(again(), arch, sink, context, again);
}

Ran runBuilt(const std::string& program, LineSink sink, void* context, bool shalimar,
             const std::vector<std::string>& args) {
    Ran result;
    if (program.empty()) return result;

    result.built = true;
    result.ran = true;
    result.status = runCaptured(launchCommand(program, shalimar, args), result.output, sink, context);
    return result;
}

void removeProgram(const Built& built) {
    // A program for the emulated target is a .s file or a .vm directory, and the .out linked beside it.
    if (!built.program.empty() && path::isDirectory(built.program)) {
        path::removeTree(built.program);
        path::remove(tiProgramOf(built.program));
    }
    else if (!built.program.empty()) {
        path::remove(built.program);
        // a single file's .s, and what its TI link left beside it: the object and the .out (5.0)
        if (isEmulatedProgram(built.program)) {
            path::remove(tiProgramOf(built.program));
            path::remove(built.program.substr(0, built.program.size() - 2) + ".obj");
        }
    }
    for (size_t i = 0; i < built.leftovers.size(); ++i)
        path::remove(built.leftovers[i]);
#ifdef __APPLE__
    // The .dSYM a debug build leaves beside the program - the compiler's driver makes one for a
    // single file, buildParts for a project - is a directory, and std::remove does not take those.
    // Left behind, the temporary directory filled with gride-run-<pid>.dSYM bundles, one per F8.
    if (!built.program.empty()) path::removeTree(built.program + ".dSYM");
#endif
}

int runnerFor(int asked, const std::string& arch, bool emulateOnly) {
    if (asked != RunAsked || !isEmulated(arch)) return asked;
    return emulateOnly ? RunEmulator : RunSimulator;
}

std::string runnerLine(int runner, const std::string& program) {
    if (runner == RunSimulator) return "$ sim6747 --run " + path::filename(tiProgramOf(program));
    std::string leaf = program;
    while (!leaf.empty() && (leaf.back() == '/' || leaf.back() == '\\')) leaf.pop_back();
    return "$ vm6747 " + path::filename(leaf);
}

std::string simulationMissing(const std::string& program) {
    if (simulatorProgram().empty())
        return "no sim6747 beside " + std::string(product::kName) + " - the C6747 simulator ships with it from 5.0";
    const std::string out = tiProgramOf(program);
    if (!path::exists(out))
        return "no " + path::filename(out) + ": a tms6747 build links one only with asm6x and lnk6x beside " +
               product::kName + " and a runtime - RTS6x in lib/tms6747 beside it, or TI's named under Tools";
    return std::string();
}

bool startSimulated(Process& process, const std::string& program, const std::vector<std::string>& args) {
    if (!simulationMissing(program).empty()) return false;
    return process.startInteractive(simulateCommand(tiProgramOf(program), args));
}

namespace {

std::vector<std::string> outputLines(const std::string& text, bool simulator) {
    std::vector<std::string> lines;
    size_t at = 0;
    while (at < text.size()) {
        size_t nl = text.find('\n', at);
        std::string line = text.substr(at, nl == std::string::npos ? std::string::npos : nl - at);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        at = nl == std::string::npos ? text.size() : nl + 1;
        if (simulator && line.compare(0, 7, "CYCLES ") == 0) continue;   // the count, not the program's
        lines.push_back(line);
    }
    return lines;
}

}

Ran verifyBuilt(const std::string& program, bool shalimar, const std::vector<std::string>& args,
                LineSink sink, void* context) {
    Ran result;
    if (program.empty()) return result;
    result.built = true;
    auto say = [&](const std::string& line) { result.output += line + "\n"; if (sink) sink(context, line); };
    const std::string missing = simulationMissing(program);
    if (!missing.empty()) { say("[verify] " + missing); result.status = 2; return result; }

    std::string emulated, simulated;
    const int emuStatus = runCaptured(launchCommand(program, shalimar, args), emulated);
    const int simStatus = runCaptured(simulateCommand(tiProgramOf(program), args), simulated);
    result.ran = true;
    const std::vector<std::string> a = outputLines(emulated, false), b = outputLines(simulated, true);
    std::string cycles;
    for (const std::string& line : outputLines(simulated, false))
        if (line.compare(0, 7, "CYCLES ") == 0) cycles = line.substr(7);

    for (const std::string& line : a) say(line);
    say("[verify] emulator  (vm6747, the assembly):    " + std::to_string(a.size()) + " lines, exit " + std::to_string(emuStatus));
    say("[verify] simulator (sim6747, " + path::filename(tiProgramOf(program)) + "): " +
        std::to_string(b.size()) + " lines" + (cycles.empty() ? std::string() : ", " + cycles));
    size_t k = 0;
    while (k < a.size() && k < b.size() && a[k] == b[k]) ++k;
    if (k == a.size() && k == b.size()) {
        say("[verify] the two agree, line for line");
        result.status = 0;
    } else {
        say("[verify] they differ at line " + std::to_string(k + 1) + ":");
        say("  emulator : " + (k < a.size() ? a[k] : std::string("(no more output)")));
        say("  simulator: " + (k < b.size() ? b[k] : std::string("(no more output)")));
        result.status = 1;
    }
    (void)simStatus;
    return result;
}

Ran runProgram(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
               Language lang, const std::string& arch, Configuration config,
               LineSink sink, void* context) {
    Ran result;

    Built made = buildProgram(tool, kind, sourcePath, lang, arch, config, sink, context);
    result.output = made.output;
    result.diag = made.diag;
    result.built = made.ok;

    if (result.built) {
        result.ran = true;
        result.status = runCaptured(launchCommand(made.program, isShalimar(kind)),
                                    result.output, sink, context);
    }

    removeProgram(made);
    return result;
}


std::vector<std::string> cleanBuilt(const std::string& program, bool itsFolder) {
    std::vector<std::string> removed;
    // A file only - a project named as one of its own folders must not lose the folder - and a
    // directory only where it is a build's own: a .dSYM, a .vm, GRIDE's folder for a CCS project.
    auto gone = [&removed](const std::string& p, bool directory) {
        if (p.empty() || !path::exists(p) || path::isDirectory(p) != directory) return;
        if (directory) path::removeTree(p);
        else path::remove(p);
        if (!path::exists(p)) removed.push_back(p);
    };
    if (!program.empty()) {
        std::string stem = program;
        if (stem.size() > 4 && path::endsIn(stem, ".exe")) stem.resize(stem.size() - 4);
        gone(program, false);
        gone(program + ".dSYM", true);
        gone(stem + ".pdb", false);
        gone(stem + ".ilk", false);
        gone(stem + ".map", false);
        gone(stem + ".out", false);
        gone(emulatedProgram(program), true);
        // GRIDE's own folder for a CCS project, and only when it is: named <product>-ccs-<project>.
        const std::string folder = path::parent(program);
        if (itsFolder && path::filename(folder).compare(0, std::string(product::kLower).size() + 5,
                                                        std::string(product::kLower) + "-ccs-") == 0)
            gone(folder, true);
    }
    // This process's own scratch: <product>-run-<id>, <product>-build-<id> and what hangs off them -
    // never another GRIDE's, which may be building as this one cleans.
    char id[32];
#ifdef _WIN32
    std::snprintf(id, sizeof id, "-%lu", static_cast<unsigned long>(GetCurrentProcessId()));
#else
    std::snprintf(id, sizeof id, "-%ld", static_cast<long>(getpid()));
#endif
    const std::string ours = std::string(product::kLower) + "-";
    const std::string tag(id);
    std::vector<path::Entry> scratch = path::entries(path::tempDir());
    for (size_t i = 0; i < scratch.size(); ++i) {
        const std::string& name = scratch[i].name;
        if (name.compare(0, ours.size(), ours) != 0) continue;
        size_t at = name.find(tag);
        if (at == std::string::npos) continue;
        size_t after = at + tag.size();
        if (after < name.size() && name[after] != '.') continue;   // -123 is not -1234
        gone(path::join(path::tempDir(), name), scratch[i].directory);
    }
    return removed;
}

bool startProgram(Process& process, const std::string& program, bool shalimar,
                  const std::vector<std::string>& args) {
    if (program.empty()) return false;
    return process.startInteractive(launchCommand(program, shalimar, args));
}

// Until the program's output closes: handed over as it comes. A program that has ended but left a
// child holding its output open is given a moment for the last of it, not forever.
void pumpProgram(Process& process, ChunkSink sink, void* context) {
    std::string chunk;
    int quiet = 0;
    for (;;) {
        chunk.clear();
        bool isStderr = false;
        int said = process.readAny(chunk, &isStderr, 50);
        if (said < 0) break;
        if (said > 0) {
            quiet = 0;
            if (sink) sink(context, chunk.data(), chunk.size(), isStderr);
            continue;
        }
        if (process.ended(0) && ++quiet >= 6) break;
    }
}

}
