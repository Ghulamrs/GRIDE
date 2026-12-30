#ifndef EDITOR_COMPILE_H
#define EDITOR_COMPILE_H

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "process.h"
#include "project.h"
#include "toolchain.h"

namespace editor {

struct Diagnostic {
    bool present = false;
    std::string file;
    size_t line = 0;
    size_t col = 0;
    std::string message;
};

struct Build {
    bool ok = false;
    Diagnostic diag;
    std::string output;
    std::vector<std::string> asmLines;
};

// The four targets, in the order the Target menu lists them. The fourth is
// the TI TMS320C6747, which the VM6747 emulator runs (toolchain.h).
const size_t kArchCount = 4;
extern const char* const kArches[kArchCount];

typedef void (*LineSink)(void* context, const std::string& line);

// **The question a build asks when the project's own tools failed it.** masm, link and lnk6x
// beside the editor are the tools by default; when one did not build something, the compilers
// found no fault, and settings.json says "askNative": true, the front end asks and a yes builds again with ml64 and link.exe, or TI's lnk6x. Decided by nativeFallbackWanted, so a test can hold it.
typedef bool (*AskNative)(void* context, const std::string& question);
void setAskNative(AskNative ask, void* context);
// question holds the question when the answer is yes - and, when it is no
// because the vendor's tools are not on this machine, the line that says so.
bool nativeFallbackWanted(bool ok, bool sourceFault, const std::string& arch,
                          const std::string& output, std::string& question);
// The project's own tools in play for a target and the vendor's that would stand in, as the question names them.
bool nativeNames(const std::string& arch, std::string& ours, std::string& theirs);
// The question put to the front end, and its answer. Where nothing can ask - --build and --run - the answer is
// no, and `unasked` is the line that says what would have been asked.
bool askNativeQuestion(const std::string& question, std::string& unasked);

int runCaptured(const std::string& command, std::string& output,
                LineSink sink = 0, void* context = 0);

// What runCaptured answers for a command it was stopped from running, or that was killed.
const int kStoppedStatus = 130;
// Kills every command runCaptured is running, on any thread; a build inside a BuildScope that
// began before this runs nothing more and fails with "[stopped]". Outside one, only the command.
void cancelBuilds();
struct BuildScope {
    BuildScope();
    ~BuildScope();
private:
    BuildScope(const BuildScope&);
    BuildScope& operator=(const BuildScope&);
};
// Whether this thread's BuildScope has been cancelled since it began.
bool buildCancelled();

// **A step of compile.dll's plan** (block.h): one program and its quoted arguments, started in `directory` with
// `environment` added to this process's own for it, and everything it wrote kept. `epoch` is buildEpoch() as the
// build began, on the thread that holds its BuildScope: a step run on a worker thread stops with that build, and
// Stop kills it like any command. kStoppedStatus when stopped, -1 when the program could not be started.
unsigned buildEpoch();
unsigned buildJobs();      // the commands a build runs at once: settings.json's buildJobs, 0 one per processor
int runStep(const std::string& command, const std::string& directory,
            const std::vector<std::pair<std::string, std::string> >& environment, unsigned epoch,
            std::string& output);

Build build(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
            Language lang, const std::string& arch, Configuration config,
            LineSink sink = 0, void* context = 0);

struct Ran {
    bool built = false;
    bool ran = false;
    int status = 0;
    Diagnostic diag;
    std::string output;
};

struct Built {
    bool ok;
    Diagnostic diag;
    // What the console shows. White's own planner shows it as compile.dll's builds do (Setup 1.10.50): one line a file,
    // the errors and warnings under it, Success! or Failed! last - and keeps in `told` all its tools wrote and its own
    // words about them, which the first error and the native tools' question are read from.
    std::string output;
    std::string told;
    std::string program;
    std::vector<std::string> leftovers;
    // A Shalimar program, which the emulator runs beside its runtime.
    bool shalimar;

    Built() : ok(false), shalimar(false) {}
};

Built buildProgram(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
                   Language lang, const std::string& arch, Configuration config,
                   LineSink sink = 0, void* context = 0);

Built buildTarget(const Toolchain& tool, ToolchainKind kind,
                  const std::vector<std::string>& sources, Language lang,
                  const std::string& arch, Configuration config,
                  const std::string& program, LineSink sink = 0, void* context = 0);

// **Which C6000 linker a tms6747 build links with, and what to say about it.** Chosen here so the
// suite can hold every case: nothing named, one named and there, one named and gone - where TI's
// would otherwise stand in unsaid. `path` empty means the build cannot go on, and `say` is why.
struct LinkerChoice {
    std::string path;
    std::string say;
};

// GRIDE's own lnk6x, for a link against RTS6x: settings.json's, else the one beside the editor.
LinkerChoice ourLinker();
LinkerChoice tiLinker(const std::string& chosen, const std::string& named,
                      const std::string& tiDir);

Built buildParts(const Toolchain& tool, const std::vector<Part>& parts,
                 const std::string& arch, Configuration config,
                 const std::string& program, LineSink sink = 0, void* context = 0);

Ran runBuilt(const std::string& program, LineSink sink = 0, void* context = 0,
             bool shalimar = false,
             const std::vector<std::string>& args = std::vector<std::string>());

void removeProgram(const Built& built);

// **What a Run runs (R5).** Asked: 0 Run, 1 the simulator, 2 Verify, 3 Emulate on vm6747. On tms6747 a
// Run is the linked .out on sim6747 - asm6x, lnk6x and RTS6x on its path - or Emulate when the project says emulateOnly.
enum { RunAsked = 0, RunSimulator = 1, RunVerify = 2, RunEmulator = 3 };
int runnerFor(int asked, const std::string& arch, bool emulateOnly);
// The line said in front of a tms6747 run, naming the runner: "$ sim6747 --run p.out" or "$ vm6747 p.vm".
std::string runnerLine(int runner, const std::string& program);

// **Run and Build > Verify, for tms6747 (R5).** A build links <program>.out
// with asm6x and lnk6x beside GRIDE against RTS6x, or TI's runtime named under Tools; sim6747 runs
// that TI program as TI's simulator does. Why a simulated run cannot happen, or empty when it can.
std::string simulationMissing(const std::string& program);
// The .out run on the simulator with a real input, as startProgram runs the emulator.
bool startSimulated(Process& process, const std::string& program, const std::vector<std::string>& args = std::vector<std::string>());
// Both runs, captured: the emulator on the assembly and the simulator on the .out, their outputs
// compared line for line - the simulator's cycle line aside. Status 0 when they agree, 1 when they
// differ, 2 when one of them could not run; the report goes to the sink line by line.
Ran verifyBuilt(const std::string& program, bool shalimar, const std::vector<std::string>& args,
                LineSink sink = 0, void* context = 0);

Ran runProgram(const Toolchain& tool, ToolchainKind kind, const std::string& sourcePath,
               Language lang, const std::string& arch, Configuration config,
               LineSink sink = 0, void* context = 0);

// A built program run with a real input (README.md, "Input"): started on a Process another thread
// may send to, close or kill, and read here until its output closes; then Process::finish.
typedef void (*ChunkSink)(void* context, const char* bytes, size_t size, bool isStderr);
// **Build > Clean.** What a build of `program` made and left - the program, its .pdb, .ilk, .map, .out
// and .dSYM, the <program>.vm of the emulated target, and with `itsFolder` the folder it was built in
// (a CCS project's, which is GRIDE's own) - and this process's scratch in the temporary directory.
// Each path removed, by its full name; a source, a .pro or CCS's own files are never among them.
std::vector<std::string> cleanBuilt(const std::string& program, bool itsFolder);

bool startProgram(Process& process, const std::string& program, bool shalimar = false,
                  const std::vector<std::string>& args = std::vector<std::string>());
void pumpProgram(Process& process, ChunkSink sink, void* context);

// warningsToo: the Errors tab lists a warning; a build does not take one for what it failed on.
Diagnostic parseDiagnostic(const std::string& text, const std::string& source = std::string(), bool warningsToo = false);

}

#endif
