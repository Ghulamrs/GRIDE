# The fault database - design document

Opus 5.5, 2026-11-25. **Draft 1, for discussion: nothing in it is implemented, and nothing is to be until the
decisions of section 12 are taken.** Written in a session of its own beside the work for the release freeze of
2026-11-26; section 11 says how the two fit.

The user's words: *"an architectural database to save the exceptions, crashes, breaks and faults in it, which
automatically tells you the issues, when brought to you. Such log file may be a global encompass on all components
of the toolchain and the outlooks as well."*

## 1. The aim

One record, per Windows user, of every time a part of GRIDE went wrong in a way no input should make it go wrong -
and of every time a program GRIDE built crashed under GRIDE's eyes - kept so that a person, or Claude, who is handed
the file later sees **what failed, in which version, doing what, how often, and since when**, without rebuilding the
scene from memory, screenshots or the Output pane.

1. **One place.** One folder for the three outlooks, the twelve programs GRIDE installs beside them (`cpp11`,
   `c90`, `shalimar`, `c2s`, `asm6x`, `lnk6x`, `sim6747`, `vm6747`, `masm`, `link`, `gride-dbg`, `gride-plan`),
   `compile.dll`, and the programs built by GRIDE as far as a runner sees them. (`ar6x.exe`, which only packs the
   C6747 libraries during GRIDE's own build and is not installed, is left out.)
2. **One record shape.** A crash of cpp11 under Grey, an unhandled .NET exception in Black, an `internal error` of
   asm6x under `gride-plan` and an access violation of a user's program under gride-dbg are the same kind of line.
3. **Self-explaining.** The file can be read without this document: every record names its component and version,
   what it was doing, what ended it, in words as well as in numbers; the file's first line says what the file is.
4. **Grouped.** A stable fingerprint makes forty repeats of one crash one issue with a count, not forty issues.
5. **A summary on request.** One command prints the issues, newest and most frequent first, as text meant to be
   pasted or attached as it is (section 8).
6. **Harmless.** Recording never slows a build noticeably, never fails one, never stops a tool that would otherwise
   have finished, and holds no source text.

**Not in scope.** Diagnostics (a compile error, an unresolved symbol, a refused program) are the user's input
judged correctly and are the build log's matter (`common\Common_Compilation_Design.md` 5.1), not faults. Wrong code
that runs to the end and prints a wrong answer is invisible to any fault record; it stays the business of the suites
and the oracles. Telemetry: nothing is ever sent anywhere; the file is on the user's disk until they hand it over.
The macOS copy is not covered.

## 2. What a fault is

| kind | what it means | who sees it | example |
|---|---|---|---|
| `crash` | a process ended by a Windows exception: an exit status `0xC0000000`-`0xCFFFFFFF` | the process itself (when it can), and always its parent | cpp11 ends with `0xC00000FD`, a stack overflow |
| `fastfail` | `0xC0000409`: `abort`, a failed `assert`, `_purecall`, a `/GS` check, `std::terminate` on grt or Microsoft's Release CRT | always the parent; the process itself only where its `abort` raises SIGABRT first (the static CRT's and grt's do) - the fast fail itself runs no handler | a grt program calls `abort()` |
| `exception` | an exception nothing caught: a C++ exception reaching a tool's `main`, a .NET exception reaching an outlook's handler | the process itself | `std::out_of_range` out of lnk6x; `NullReferenceException` in Grey's project tree |
| `internal` | a tool's own "this cannot happen" - an internal error, an assertion of its own, an exhausted limit it names as its own fault - that it reports and then exits from in good order | the process itself | `masm: internal error: ...` |
| `hang` | a step a runner stopped because it ran past its time limit (a user's Stop is not a fault; D10 asks) | the parent | asm6x still running after the build's limit |
| `program` | a program built by GRIDE crashed, fast-failed or (on the C6747) stopped at a fault, under an outlook's Run, gride-dbg, sim6747 or vm6747 | the runner, the debugger or the simulator | a cpp11 program's access violation under gride-dbg; an illegal opcode at `0xC00012A0` on sim6747 |
| `break` | a stop that is neither a breakpoint the user set nor a step: `__debugbreak`, an `int3` compiled in, a Debug runtime's assertion dialog - in a debugged program | gride-dbg | a Debug grt `assert` under F5 |

An exit code that is not a Windows status (1, 2, 255) is **not** a fault: it is a tool saying "the input was wrong"
and the build log already counts it. The exceptions are a tool's own `internal` exit, which the tool records
itself before it exits and the block recognises in its output (6.2), and the simulators' fault ends 70, 71 and 134,
which the simulators record themselves (6.4).

## 3. Where GRIDE stands today

What exists already, and what each piece lacks for the aim.

| component | what happens on a fault today | where it goes | what is missing |
|---|---|---|---|
| `compile.dll`'s build log (`common\compile\src\log.cpp`, since compile 1.2) | a step's Windows status is named: `exit code -1073741571 (0xC00000FD: a stack overflow stopped the program - it crashed)`; a failed step counts as an error even when it printed none | `obj\<Config>\<Target>\<project>.build.log`, replaced by every build (one `.previous`) | the fault is lost at the second build; it is scattered across every project's `obj\`; nothing groups it |
| Black (`GRIDEd\GRIDE\src\Main.cpp`) | `Application::ThreadException` shows the exception in a message box | the screen only | no record; `AppDomain::UnhandledException` (other threads) not handled; native faults in `compile.dll` not caught |
| Grey (`GRIDE 2.0\src\Main.cpp`) | the same, with "please save your work" | the screen only | the same |
| White (`GRIDE 1.0\GRIDE\Program.cpp`, `bridge.cpp`) | `Note(...)` logs both .NET handlers; a vectored handler (`onFault`) writes access violations, heap corruption, stack overflow and illegal instruction with a symbolised stack | `%TEMP%\GRIDE.log` and `%TEMP%\GRIDE-fault.log`, 1 MB each, one `.old` | the best of the three, and the model for this design - but White's alone, in two files of two shapes, in `%TEMP%` (which cleaners empty), without versions or fingerprints |
| the twelve programs | see section 3.1 | the console | no record anywhere once the console is gone |
| grt | `abort`, a failed `assert`, `_purecall` and a null `FILE *` end by the fast fail `0xC0000409`, as Microsoft's Release CRT does; an uncaught C++ exception ends the program saying what was thrown | the console, then the exit status | nothing kept; a fast fail cannot be caught inside the process |
| RTS6x under sim6747 / vm6747 | see section 3.1 | the console | nothing kept |

The installer already knows two of these files: `cleanup.ps1` removes `%TEMP%\GRIDE.log` and `GRIDE-fault.log` and
their `.old` on a removal.

### 3.1 The programs, one by one

Checked in the sources at `292d067` plus the working tree of 2026-11-25. **None of the twelve programs installs
a handler of any kind** (no `SetUnhandledExceptionFilter`, vectored handler, `set_terminate`, `signal`,
`_set_purecall_handler`, `_set_invalid_parameter_handler`), and none writes a log file. All but `gride-plan` link the
static CRT (`/MT`); `gride-plan` links `/MD`, as `compile.dll` does.

| program | entry | what it catches | what an uncaught fault gives |
|---|---|---|---|
| cpp11 | `toolchain\Compilers\C++Optimize\src\main.cpp:25` | only its own `CompileFailed` (`Driver.cpp`) | the static CRT's terminate -> `abort` -> fast fail `0xC0000409`; its one self-check, `optimizer\C6xSched.cpp:378`, prints `cpp11: liveness held by ... is stale` and calls `std::abort()` |
| c90 | `Compiler-Ci\src\main.cpp:25` | nothing | the same; a diagnostic ends by `std::exit(1)`, which is not a fault |
| shalimar | `Compiler-Sn\shalimar\main.cpp` | nothing | the same |
| c2s | `Converter-C2S\src\main.cpp:74` | its `SourceError`: `c2s: <what>`, exit 2 | the same |
| asm6x | `TI\ASM6x\src\main.cpp:76` | `std::exception` per file: `internal: <what>`, the exit code the number of failed files | the same outside a file's work |
| lnk6x | `TI\LNK6x\src\main.cpp:101` | nothing (its own errors exit 1) | the same |
| sim6747, vm6747 | `TI\SIM6747\src\main.cpp:69`, `TI\VM6747\src\main.cpp:67` | nothing of their own | the same; for the **simulated** program see below |
| masm | `Windows\MASM\src\main.cpp:50` | per job: `bad_alloc` -> `out of memory`, `std::exception` -> `internal error: <what>`, exit 1 | the same |
| link | `Windows\LINK\src\main.cpp:116` | nothing | the same |
| gride-dbg | `Windows\DBG\src\main.cpp:1704` | nothing | the same |
| gride-plan | `common\compile\plan\main.cpp:146` | nothing | the same, under `/MD` |

Every program prints its `--version` line from a literal or a macro of its own (cpp11's `CXX1_VERSION`, masm's
`MASM_VERSION`, link's `LINK_VERSION`, gride-dbg's `GRIDE_DBG_VERSION`, the compilers' `kName` and version
functions, `GRIDE_COMPILE_NUMBER`): the name and number `gride_fault_init` is given are already at hand in each.

So today a tool that meets an exception nothing catches ends silently with `0xC0000409`, which the build log names
"a Windows exception ... it crashed" and nothing keeps; an access violation or a stack overflow ends with its own
status the same way; and asm6x's and masm's `internal` lines end with exit 1, which the build log counts as an
error like any other - **an internal error of a tool is not told apart from a mistake in the user's source.**

**The runtimes** (what a program GRIDE built does):

| | grt (Windows) | RTS6x on sim6747 / vm6747 |
|---|---|---|
| `abort` | SIGABRT to a handler if one is set, then (Release) the fast fail `0xC0000409`, no message; (`GRT_DEBUG`) `abort() has been called`, exit 3 | silent, exit **134** |
| failed `assert` | `Assertion failed: ..., file ..., line ...` on stderr, then `abort` | the same message, exit 134 |
| uncaught C++ exception, `terminate` | `__grt_unhandled` -> `terminate` -> `abort`, nothing printed | `sim6747: terminate called: <why>` (some paths without a reason), exit 134 |
| a signal left at `SIG_DFL` | exit 3, nothing printed | `sim6747: signal N`, exit 128 + N |
| a hardware fault | Windows ends the process with its status (`0xC0000005` ...) unless a SIGSEGV/SIGILL/SIGFPE handler is set | the simulator's `Cpu::fault`: `sim6747: fault at <where>, cycle N: <what>` and five registers, exit **70** (a null or misaligned access, an unknown instruction, SWE, divide by zero, heap exhausted, a double free, a pure virtual call) |
| a step or cycle limit | - | `sim6747: stopped after N steps, M cycles, at 0x... (fn)`, exit **71** |

Two consequences for the design: on the C6747 the simulator, not the exit status, is what knows a fault happened
(70, 71 and 134 are ordinary exit codes to a parent), so sim6747 and vm6747 write the `program` records themselves
(6.4); and a grt Debug program's `abort` ends with exit 3, which no parent can tell from `return 3` - the runner
records it only when the program's last line on stderr is grt's own `abort() has been called` or
`Assertion failed:` (6.4).

## 4. The model

```
  cpp11  c90  shalimar  c2s  masm  link  asm6x  lnk6x  sim6747  vm6747  gride-dbg  gride-plan     (static /MT tools)
     \      in-process: gride_fault.c, compiled into each - catches what it can, writes one line, lets the
      \     process end as it would have
       \
        +--> %LOCALAPPDATA%\GRIDE\faults\faults.jsonl  <--+  as parent: compile.dll's BuildLog::finished sees every
       /       (append-only, one JSON object a line)       |  step's exit - in Black, Grey, White and gride-plan
      /                                                    |
  Black  Grey  White  (.NET handlers + native handler)  ---+  as runner: Run, Debug (gride-dbg), Simulate, Emulate
                                                           |
                       gride-faults  (and Help > Fault Report in each outlook) --> the report of section 8
```

**Two witnesses.** A fault is seen by the process it happened in (which knows the most - the exception's address,
the stack, the message - but may be too broken to say it, and cannot at all after a fast fail or on a full stack)
and by the process that started it (which always sees the exit status, the command line, the project and the
action, but nothing inside). Both write; the report joins their two records into one issue by the child's process
id and start time (each record carries `pid` and `started`; the parent has them from `CreateProcess`). So no record
is lost when one witness cannot write, and no variable needs to be passed down to the child (D6).

**One writer.** `common\fault\gride_fault.h` / `gride_fault.c`: about 600 lines of plain C over Win32, no heap in
the crash path, no CRT stdio, no C++ exceptions - so that it can be compiled into every static `/MT` tool, into
`compile.dll`, and into the outlooks' native parts alike, the way `AboutBox.h` and `Editors.h` are shared today.
Its interface:

```c
/* gride_fault.h - the one writer of the fault database. Every function returns quietly whatever happens. */
void gride_fault_init(const char *component, const char *version);   /* once, first thing in main: names the
         process and installs the handlers of section 6.1; reads GRIDE_FAULTS (section 5.3) */
void gride_fault_context(const char *key, const char *value);        /* "project", "target", "action", "file" ... */
void gride_fault_internal(const char *message);                      /* a tool's own internal error, before it exits */
void gride_fault_child(const gride_fault_child_end *end);            /* a parent's record: a child ended by a
         Windows status, or was stopped; fields of section 5 */
void gride_fault_managed(const char *kind, const char *type, const char *message, const char *stack); /* outlooks */
```

**One reader.** The same source holds the reader and the report (section 8), used by `gride-faults.exe` and, through
an export of `compile.dll`, by the three outlooks' Help > Fault Report - one text in all four places, as the build
log is one text (D14 of the common compilation).

## 5. The record

### 5.1 Where it lives

`%LOCALAPPDATA%\GRIDE\faults\` (D1):

| file | what |
|---|---|
| `faults.jsonl` | the live file, appended to |
| `faults.1.jsonl` ... `faults.4.jsonl` | the rotated ones, `.1` the newest |
| `README.txt` | ten lines written beside the file when the folder is made: what the folder is, that it is never sent anywhere, how to read it (`gride-faults`), how to turn it off |

`LOCALAPPDATA`, not `APPDATA` where the settings are: the record is this machine's (its paths, its installed
versions) and should not roam with a profile; and a crash in a roaming folder's sync window is a worse place to be.
It is also outside what `cleanup.ps1` removes today, which matters for section 9.

### 5.2 Format

**JSON Lines**: UTF-8, one object a line, `\n`-ended, never rewritten in place. A line is written by one `WriteFile`
on a handle opened with `FILE_APPEND_DATA` (an append of one call is whole on a local disk, so two tools crashing at
once give two whole lines, never one torn one). A line is at most 16 KB: what would pass it is cut from the end of
the `stack` and `tail` lists, and the cut is said (`"cut": true`). Fields are written in the order of the table, so
the raw file reads in a fixed shape for a person too.

The first line of every file is a header record, so the file explains itself when it is handed over alone:

```json
{"v":1,"record":"header","what":"GRIDE's fault database: one line per crash, unhandled exception, internal error or stop of a GRIDE component or of a program GRIDE ran. Read it with gride-faults, or as JSON Lines; the fields are described in docs\\Fault_Database_Design.md section 5.","made":"2026-12-01T09:12:44+01:00","by":"gride-faults 1.0"}
```

### 5.3 Fields

| field | always | what | example |
|---|---|---|---|
| `v` | yes | the record's format, 1 | `1` |
| `record` | yes | `fault` (or `header`, `repeat` - 5.5) | `"fault"` |
| `time` | yes | local time with its offset, to the millisecond | `"2026-11-25T14:05:11.204+01:00"` |
| `kind` | yes | section 2's | `"crash"` |
| `component` | yes | the program or outlook the fault was in: its `--version` name, its number, Release or Debug | `{"name":"cpp11","version":"1.83","build":"Release"}` |
| `witness` | yes | `self`, or the component that saw it from outside, with its version | `{"by":"compile","version":"1.2","outlook":"Black 1.5.0"}` |
| `pid`, `started` | yes | the faulted process and its start time, which join the two witnesses' records | `11236`, `"2026-11-25T14:05:09.870+01:00"` |
| `fingerprint` | yes | 5.4 | `"cpp11/crash/C00000FD/5c1e09a2"` |
| `what` | yes | one sentence in words, written by the writer from the fields: the line the report leads with | `"cpp11 1.83 crashed with a stack overflow (0xC00000FD) compiling main.cpp for tms6747, Release"` |
| `status` | for an end | the exit status as decimal and hex, and its name in words, as `log.cpp` names it today | `{"code":-1073741571,"hex":"0xC00000FD","words":"a stack overflow"}` |
| `exception` | self, native | the exception code, the faulting module and offset, for an access violation the address and read/write, the thread | `{"code":"0xC0000005","at":"cpp11.exe+0x1A2F40","access":"read","address":"0x10"}` |
| `type`, `message` | managed, `exception`, `internal` | the exception's type, its message, or the tool's own internal-error line | `"std::out_of_range"`, `"vector::_M_range_check"` |
| `stack` | where it can | up to 32 frames as `module+offset`, and `symbol+offset (file.cpp:line)` where the process could name them; file paths cut to the file's name | `["cpp11.exe+0x1A2F40 Parser::readDeclarator+0x40 (ParserTopLevel.cpp:812)", ...]` |
| `modules` | with a stack | for each module the stack names: its timestamp and PDB signature, so that `gride-faults -symbols` can name the frames later from the matching PDB | `{"cpp11.exe":{"time":"6741A2B0","pdb":"8F3...-1"}}` |
| `action` | when known | what was being done: `build`, `rebuild`, `compile-file`, `run`, `debug`, `simulate`, `emulate`, `dry-run`, an outlook's menu command, `about`, ... | `"build"` |
| `step` | for a build | the step as the build log names it | `"[2/5] compile main.cpp"` |
| `argv` | for a tool | the command line, each argument with its paths shortened (5.6) | `["cpp11","-S","<project>\\main.cpp","-o","<project>\\obj\\Release\\C6747\\main.s","-arch","tms6747","-O2"]` |
| `project`, `configuration`, `target` | when known | the project's name (not its folder), Debug or Release, the target | `"pearls"`, `"Release"`, `"tms6747"` |
| `tail` | from a parent or a runner | the last 20 lines the process wrote before it ended, shortened, with any quoted source line taken out (5.6) | `["main.cpp(212): note: in the instantiation of ..."]` |
| `elapsed` | from a parent | seconds from start to end | `61.2` |
| `machine` | yes | Windows' version and build, the processor's architecture and count, whether the process ran inside a package (the Claude desktop app's MSIX, which redirects `%APPDATA%`) - no name of the machine or the user | `{"windows":"10.0.26200","arch":"x64","cpus":12,"packaged":false}` |
| `gride` | yes | the installation the component came from: the Setup's number when installed, else `tree` with the commit when built from the repository (from `Editors.h`/the version resource), and the outlook | `{"setup":"1.10.9","outlook":"Black"}` |
| `cut` | when true | the line was shortened to its 16 KB | `true` |

### 5.4 The fingerprint

`<component>/<kind>/<code>/<hash>`, where the hash is the first eight hex digits of a 64-bit FNV-1a over what makes
two faults the same fault and nothing that differs from one occurrence to the next:

- a native crash with a stack: the top five frames **of the component's own module** as `symbol` where known, else
  as the offset *within its function's start* where the module has unwind data, else as the module offset - so that
  a rebuilt cpp11 with the same fault keeps its fingerprint when symbols are known (D7);
- a managed exception: its type and the top five frames' method names;
- an internal error or a C++ exception: its type and its message with numbers, quoted names and paths replaced by
  `#` (`"no section named '.cinit' at 0x1F40"` becomes `"no section named # at #"`);
- seen only from outside (a fast fail, a stack overflow the process could not report): the step's kind and the
  component's options that change its path (`-O2`, `-arch tms6747`, `-g`) - weak, and the report says it is.

The version is **not** in the fingerprint: the same fault in cpp11 1.80 and 1.83 is one issue, seen in two
versions, which is the question "is it fixed?" asked of the file.

### 5.5 Size, rotation and floods

- `faults.jsonl` rotates at **1 MB** (about 500 records with stacks): `.4` is deleted, `.3` becomes `.4`, ..., the
  live file becomes `.1` and a new one begins with its header. Five files, 5 MB at most (D4).
- Rotation is done under a named mutex, `Local\GRIDE-faults`, waited for 50 ms at most; a writer that does not get it
  appends anyway and leaves the rotation to the next.
- **A flood is counted, not copied.** A suite of 1,171 programs can crash the same way 1,171 times. Past 20 records of
  one fingerprint in an hour, a writer keeps a count in a small file beside the log (`repeats.json`, fingerprint ->
  count and last time) and writes one `repeat` record (`{"record":"repeat","fingerprint":...,"count":1151,"from":...,
  "to":...}`) when the hour ends or the next record of another fingerprint is written. The report adds them in.

### 5.6 Privacy

What a record never holds:

- **no source text**: not a line of a user's file, not the text of a `#define` on the command line beyond its name
  (`-DKEY=...` keeps `-DKEY=#`), not a string the program printed; a tool's `tail` keeps only lines in the shape of a
  diagnostic (`file(line): ...`, `file:line:col: ...`) and the tool's own messages, and drops a quoted source line
  and its caret line beneath (the compilers' caret display);
- **no folder that names a person**: the project's folder becomes `<project>`, the tools' folder `<tools>` (both as
  the build log shortens them today), the user's profile `%USERPROFILE%`, the temporary folder `%TEMP%`, and any
  other path keeps its last two parts only (`...\include\vector`);
- **no machine name, user name, environment variable or registry value**; no memory - no minidump is ever written
  (D9);
- of a user's own program under Run: its name and its exit, not its arguments (only how many there were) and not
  its output.

The file is the user's: nothing reads it but `gride-faults` and the outlooks' report, nothing sends it.

### 5.7 Turning it off, and pointing it elsewhere

`GRIDE_FAULTS` in the environment, read once by `gride_fault_init` (D5):

| value | what |
|---|---|
| not set | the folder of 5.1 |
| `off` | nothing is recorded, by any witness of that process |
| a folder | records go there instead - how a test suite, a census or a user trial keeps a fault database of its own run, and how three trial users get three files |

And `settings.json`'s `faults.record` (`true` by default), which the outlooks read and pass down as `GRIDE_FAULTS=off`
when it is `false`. No dialog: one line on the Help's settings page.

## 6. How each part writes

### 6.1 The toolchain's programs - in-process

`gride_fault_init(name, version)` as `main`'s first statement, with the name and number the program's `--version`
line already has. It installs, at no cost while nothing goes wrong:

- `SetUnhandledExceptionFilter` and a vectored **continue** handler for the second-chance native exceptions
  (access violation, stack overflow, illegal instruction, divide by zero, heap corruption) - it writes the record and
  returns `EXCEPTION_CONTINUE_SEARCH`, so the process ends with the same status as before and the parent sees what it
  always saw;
- `SetThreadStackGuarantee(64 KB)` on the main thread, so that the handler has a stack after a stack overflow (cpp11
  runs on a 256 MB stack since 1.26; its own thread gets the guarantee too);
- `std::set_terminate` (an exception nothing caught; the record names its type and `what()` where the type derives
  from `std::exception`), `_set_purecall_handler`, `_set_invalid_parameter_handler`, and `signal(SIGABRT)` - each
  writes, then lets the process end as it would have. The parent session's current work makes every tool say
  something on an uncaught exception (the freeze's item "uncaught exceptions saying nothing"); this hooks the same
  place and adds the record;
- a tool's own internal-error path calls `gride_fault_internal(message)` beside the line it prints. Today there
  are three such paths (3.1): asm6x's `internal: <what>`, masm's `internal error: <what>` and `out of memory`, and
  cpp11's stale-liveness check in `C6xSched.cpp`, which aborts. Each gets the call; the static CRT's `abort` raises
  SIGABRT before it fast-fails, so the `signal(SIGABRT)` hook sees cpp11's `abort` and every uncaught exception's
  `terminate` -> `abort` too.

The crash path uses only stack buffers and Win32 (`CreateFileW`, `WriteFile`, `RtlCaptureStackBackTrace`,
`GetModuleHandleExW`); it does not call `dbghelp` - the tools ship no PDBs, and loading symbols in a broken process
is how a second crash hides the first. A frame is `module+offset`, named later by `gride-faults -symbols <folder>`
against the matching PDB (the `modules` field). Where a tool is a Debug build beside its PDB, the writer does name
frames, after the plain record is written.

What each program needs, in its `main` (from section 3.1): one `#include`, one call, and its internal-error path
pointed at `gride_fault_internal`. No program changes its output, its exit codes or its speed.

### 6.2 The build - from outside, in `compile.dll`

Every runner of the block - Black's, Grey's and White's through `common\compile\clr\Block.cpp` and
`GRIDE 1.0\src\block.cpp`, and `gride-plan -build` - reports each step's end through one function,
`BuildLog::finished(step, exitCode, output, seconds)`. `log.cpp` already decides there that an exit is a Windows
status and names it. **The record is written at that place**: the step, its argv, the project, configuration and
target, the outlook, the status, the last lines of the step's output and its time - all of which the block already
holds. This one change covers a crash of every tool in every build of every outlook, with no change to any tool, and
it is the first to make (section 10, phase 1).

The block also writes an `internal` record, without the tool's help, when a failed step's output holds the
tools' own internal-error shape - `<tool>: internal`, `internal error:` at a line's start - so that asm6x's and
masm's internal errors (exit 1, today counted as the user's errors) are told apart from phase 1 on. The build log
itself says the same in its exit line: `exit code 1 (an internal error of masm, not of the source)`.

The block's rule that the planner makes no operating-system call holds: `BuildLog` is handed the writer through the
`FileSystem` interface it already has (a new `append` beside `write`), so its tests see the record as text.

The runner also needs two facts the block does not have, the child's `pid` and start time, so that the report can
join this record with the child's own: `finished` gains an overload that takes them (D8). A runner that stops a step
(a time limit, the user's Stop) says so through the same call, and a `hang` record is written.

### 6.3 The outlooks - their own handlers

In each of Black, Grey and White, `main`:

- `Application::ThreadException` (already there in all three) and `AppDomain::UnhandledException` (White's only
  today) write a `exception` record - the exception's type, message, the managed stack as `Method (file.cs/.h:line)`
  with paths cut to the file's name, its inner exceptions to three deep - and then do what each does today: Black and
  Grey their message box, White its note and the window carrying on. The message box gains one line: "Recorded in
  GRIDE's fault database."
- `TaskScheduler::UnobservedTaskException` where an outlook uses tasks.
- A native vectored handler for faults in the native code each hosts (`compile.dll`; White's core): White's
  `onFault` in `bridge.cpp` becomes the shared writer's handler, and its `%TEMP%\GRIDE-fault.log` is retired in
  favour of the database (D11). White's `%TEMP%\GRIDE.log`, a running log of what the window did and not a fault log,
  stays; its last 20 lines become the `tail` of White's own records.
- `action` is the menu command or the page that was being served, which each outlook can name from its command
  dispatcher (one string set as each command begins - `gride_fault_context("action", ...)`).

### 6.4 Programs GRIDE built - the runners, the debugger, the simulators

| runner | what it records | how it knows |
|---|---|---|
| an outlook's Run / Start Without Debugging, Windows target | a `program` record when the program ends with a Windows status (crash or fast fail), or with exit 3 after grt Debug's `abort() has been called` / `Assertion failed:` as its last stderr line: the program's name, the project, configuration, the runtime it was linked with (grt or Microsoft's, from the plan), the status in words | the exit status the runner already reads, and the program's last line |
| gride-dbg | a `program` record for a second-chance exception in the debuggee, with the faulting address and the debuggee's stack as gride-dbg already walks it for `k` (symbolised - the program's PDB is there, GRIDE wrote it); a `break` record for an `int3` that is no breakpoint of the session | the Win32 debug events it handles today |
| sim6747 | a `program` record at each of its own fault ends (3.1): `Cpu::fault` (exit 70) with the place, the cycle, the reason and the five registers it prints; the step or cycle limit (exit 71) as `hang`; `abort`, a failed `assert`, `terminate` and a default signal (134, 128 + N) as `fastfail`-like `program` records, with the reason it printed | the places in `Cpu.cpp`, `C6xHost.cpp` and `Runtime.cpp` that print and exit today: one call beside each |
| vm6747 | the same, at the same places in its own copy | the same |

The program itself writes nothing: a user's program does not link the writer (D12). grt could - a fast fail is
invisible inside the process, but grt's `abort`, `assert` and terminate paths run code before it - but that would put
a file write into every program GRIDE builds. The runners see every such end already, and a program run outside
GRIDE is not GRIDE's to record.

On the C6747 there is no file to write to: RTS6x stays as it is, and the simulators are its witnesses.

## 7. What it must never do

1. **Fail anything.** Every writer function returns quietly. A folder that cannot be made, a file that is locked, a
   full disk, a read-only profile: the record is dropped, and nothing is said - except by `gride-faults`, which says
   when the folder is not writable. A build's result, a tool's exit code and its output are the same with the
   database as without it.
2. **Slow a build.** Nothing is written while nothing goes wrong: no record of success, no start record (D3). The
   cost on a good run is `gride_fault_init` - installing four handlers and reading one variable, microseconds. A
   record's write waits at most 50 ms for the file (a sharing violation is retried four times, 10 ms apart), then is
   dropped.
3. **Change how a process ends.** Handlers record and pass on; the exit status a parent sees is the one it saw
   before, so the build log, the suites' expectations and the users' scripts are unchanged.
4. **Hide a crash under another.** No heap, no symbol loading, no CRT stdio in the crash path; a fault inside the
   handler is not handled again (a flag per thread).
5. **Grow without end.** 5 MB at most, section 5.5.
6. **Leave the machine.** No network call, ever.

## 8. The report - "bring it to Claude"

`gride-faults` (D2), and the same text in each outlook under Help > Fault Report, with buttons Copy and Open Folder:

```
gride-faults                    the summary: open issues, newest first
gride-faults -all               every record, one block each, in time order
gride-faults -since 2026-11-20  from that day
gride-faults -component cpp11   one component (or -kind crash, -project pearls)
gride-faults -symbols <folder>  names module+offset frames from the PDBs in <folder> (the tree's x64\Release)
gride-faults -json              the records as they are, joined and grouped, for a script
gride-faults -archive           moves the files to faults\archive-<date>\ and starts afresh
```

The summary is plain text written to be pasted whole into a conversation or attached as a `.txt`. Its shape:

```
GRIDE fault report   2026-11-25 16:40   records 2026-11-18 .. 2026-11-25   37 records, 6 issues
installed            Setup 1.10.9, Black outlook; also seen: Grey 2.0.4 (tree), gride-plan 1.2
machine              Windows 10.0.26200 x64, 12 processors

#1  cpp11  crash: a stack overflow (0xC00000FD)          12 times  2026-11-20 .. 2026-11-25
    seen in     cpp11 1.80 (9), 1.83 (3) - still in the newest version recorded
    doing       compile, tms6747 Release -O2; projects: pearls (10), stats (2)
    witnesses   compile 1.2 under Black (12); cpp11 itself (0 - a full stack leaves it no room)
    latest      2026-11-25 14:05:11  [2/5] compile main.cpp   61.2 s
                cpp11 -S <project>\main.cpp -o <project>\obj\Release\C6747\main.s -arch tms6747 -O2
    last output main.cpp(212): note: ...
    fingerprint cpp11/crash/C00000FD/5c1e09a2 (weak: seen from outside only)

#2  Grey 2.0.4  exception: System.NullReferenceException  1 time  2026-11-24 10:02:57
    doing       Project > Properties on a project with no configurations
    message     Object reference not set to an instance of an object.
    stack       Gride::ProjectPage::Load (ProjectPage.h:214)
                Gride::MainForm::OnProjectProperties (MainForm.h:3310)
    ...

#5  program  c-bank.exe (cpp11 1.83, grt Debug)  fast fail (0xC0000409: abort, assert or terminate)  2 times
    doing       Run, Windows Debug, under Black
...
not faults, for reference: 0 records dropped for size; the folder is writable
```

Rules of the text, so that it is clear without reconstruction:

- an issue is a fingerprint; issues are ordered by their latest record, then by count;
- every number has its words (`0xC00000FD: a stack overflow`), every component its version, every record its time;
- "still in the newest version recorded" or "not seen since 1.81, while 1.83 has run 40 builds" - the second needs
  a count of runs, which this design does not keep (D3), so it says only "last seen in 1.81; 1.83 recorded since"
  when the newer version has records of its own;
- the two witnesses of one process are one record in the text, with both named;
- where a frame is only `module+offset`, the text says how to name it (`-symbols`), once, at the end.

When the user brings the raw `faults.jsonl` instead, the header line says what it is and the `what` sentence of each
record says the issue in words; Claude can group them by `fingerprint` without the tool.

## 9. The installer and `test-setup.ps1`

- **Setup** installs `gride-faults.exe` beside the other programs of each outlook, and its README line. It makes no
  folder: the first record makes `%LOCALAPPDATA%\GRIDE\faults\`.
- **An upgrade keeps the database; a removal takes it** (D1). `cleanup.ps1` is run on every full removal,
  including the removal of the version before in a major upgrade; Windows Installer sets `UPGRADINGPRODUCTCODE` in
  exactly that case. The custom action passes it as a fifth argument, and `cleanup.ps1` removes
  `%LOCALAPPDATA%\GRIDE\faults` only when it is empty - a real removal. So a user trial that goes from Setup 1.10.9 to
  1.11.0 keeps its record across the upgrade, which is when it is most wanted; and "a removal leaves nothing behind"
  (2026-11-11) still holds. Removing it would be a deletion of the user's diagnostic data on an upgrade, so the
  default chosen here is to keep it; section 12 asks.
- `cleanup.ps1` also takes `%TEMP%\GRIDE-fault.log` and its `.old` as it does today, for installations before.
- **`test-setup.ps1`**: (a) backs up and restores `%LOCALAPPDATA%\GRIDE\faults` with the settings it already must
  (the memory of 2026-11-13: it removes the user's settings); (b) checks that `gride-faults` answers `--version` and
  prints a report on an empty database; (c) checks that a removal takes the folder and an upgrade (1.x over 1.x-1)
  keeps it; (d) runs one tool to a known record - see D13 for how without shipping a crash switch; (e) the existing
  "`%APPDATA%\GRIDE` removed" checks are joined by one for `%LOCALAPPDATA%\GRIDE`, which, like them, fails inside the
  Claude desktop app's package and passes in the user's own shell.
- The **Help** (`GRIDE_Help.html`, "where things are") names the folder and the command; `GRIDE_Reference.html#settings`
  names `faults.record` and `GRIDE_FAULTS`; the design history gets an entry; `GRIDE_Design_Diagrams.html` gets
  `gride-faults.exe` and the `gride_fault` sources in its list of every exe, lib and dll; Help > About lists
  `gride-faults 1.0 - reads GRIDE's fault database`.
- The **lean source zip** (release deliverables) carries `common\fault\`; the tests stay out of it as all tests do.

## 10. Order of work

Each phase a Setup of its own, built and checked as every Setup is; nothing before the decisions of section 12.

| phase | what | covers | size (lines, about) |
|---|---|---|---|
| 0 | this document; the decisions | - | - |
| 1 | `common\fault\` writer and reader with its unit tests; `BuildLog::finished` writes the parent's record; `gride-faults` with the summary; Setup, `cleanup.ps1`, `test-setup.ps1`, Help | every tool's crash, fast fail and hang in a build, in all three outlooks and `gride-plan` | 1,400 |
| 2 | the three outlooks' handlers (6.3); White's fault log into the database; Help > Fault Report | every unhandled exception and native fault of an outlook | 500 |
| 3 | `gride_fault_init` in the twelve programs (6.1); `-symbols` | stacks, messages and internal errors from inside each tool | 400 + 12 x 10 |
| 4 | the runners (6.4): Run in the three outlooks, gride-dbg, sim6747, vm6747 | the user's programs on both targets | 400 |

Phase 1 alone answers most of what the user trials of Setup 1.10.5 met (a crash in a build, said as `failed 0
errors`, then lost); its parts are new files and one function in `log.cpp`.

**How we know it is right**: unit tests of the writer (two hundred concurrent appenders give two hundred whole lines;
a locked file drops the record within 50 ms; rotation under contention; the 16 KB cut; the shortening of 5.6 on the
census's command lines; the fingerprint the same across two builds of one fault); a fault injected into a copy of
each tool in the tests' own build (D13) recorded from both witnesses and joined; the suites run with
`GRIDE_FAULTS=<their folder>` and their timings compared with and without, which must not differ beyond noise; a
`grep` of a week's database for any line of the examples' sources, which must find none.

## 11. How it fits the freeze of 2026-11-26

**Nothing of this enters the release frozen on 2026-11-26.** The freeze's own work - the right error count on a
crash, sim6747's arguments, `gride-dbg --help`, an uncaught exception that says what it was - is the ground this
stands on, and none of it needs to wait for or change because of this design:

- the crash words `log.cpp` writes since compile 1.2 become the `status.words` of a record unchanged;
- the "uncaught exception says what it was" handlers the freeze adds to the tools are the place `gride_fault_init`
  hooks in phase 3 - they should print, as they will, and phase 3 adds the record beside the print;
- no format, file or exit code of the freeze is changed by phases 1 to 4.

Phase 1 can begin on a branch of its own after the freeze, aimed at the first Setup after it; its new files
(`common\fault\`, `gride-faults`) collide with nothing, and its one edit to the frozen code is in
`BuildLog::finished`, made once the freeze's own changes to `log.cpp` are merged.

## 12. Decisions for the user

| # | question | recommendation | other choices |
|---|---|---|---|
| D1 | Where the database lives, and what Setup does with it | `%LOCALAPPDATA%\GRIDE\faults\`; kept across an upgrade, removed by a real removal | `%APPDATA%\GRIDE\faults` beside the settings (roams; removed by every upgrade as the settings are); kept even after a removal (leaves something behind, against 2026-11-11's rule); under `Documents\GRIDE` (visible, but the user's documents folder is not for machine records) |
| D2 | The report command | a new small program, `gride-faults.exe`, one more line in About and the diagrams | a mode of `gride-plan` (`gride-plan -faults`): no new program, but gride-plan is the build's front end and the report would not be found under that name; in the outlooks only (no command line for Claude or scripts) |
| D3 | Record only faults, or every run too | only faults: no cost on a good run, and a small file | a start-and-end record of every tool run (gives "not seen in 40 runs of 1.83", a real "fixed?" answer, at the cost of a write per step and a file a hundred times larger); a per-component run counter in a side file (a middle way: one small rewrite per run) |
| D4 | Size | 1 MB a file, five files, 16 KB a record, floods counted past 20 an hour | larger (the user trials' 73 projects would fit either way); no cap |
| D5 | Turning it off | on by default; `GRIDE_FAULTS=off`, or `faults.record: false` in `settings.json`; `GRIDE_FAULTS=<folder>` for suites and trials | off by default, on for trials only; an outlook setting with a dialog |
| D6 | Joining the two witnesses | by the child's pid and start time | a run id passed to the child in a variable (`GRIDE_FAULT_RUN`): exact, but it adds a variable to every step, against the block's rule that a step carries only what its tool reads |
| D7 | The fingerprint across versions | without the version, from the component's own frames by symbol where known | with the version (every release starts its issues afresh, and "is it fixed" is lost) |
| D8 | `BuildLog::finished` grows a pid and a start time | yes, an overload; the three runners pass them | the record without them (no join: two issues where there is one) |
| D9 | Minidumps | never: memory holds the user's source and data | an opt-in `GRIDE_FAULTS_DUMP=1` writing a small minidump beside the record, for the developer's machine only |
| D10 | A step the user stopped | not a fault: recorded only when a runner's time limit stopped it; the user's Stop is not recorded | both recorded, as `hang` and `stopped` |
| D11 | White's `%TEMP%\GRIDE-fault.log` | retired into the database (phase 2); `GRIDE.log`, the window's running log, stays | kept beside the database |
| D12 | Does a program GRIDE builds write records itself (grt's `abort` / `assert` / terminate paths) | no: the runners, gride-dbg and the simulators record its end; a user's program writes no file of GRIDE's | an opt-in in grt's Debug libraries only |
| D13 | How a test makes a fault happen | a fault injected only in the tests' own build of each tool (a define the shipped build does not have), so no shipped program has a crash switch; `test-setup.ps1` checks the writer through `gride-faults -selftest`, which writes and reads back a record marked as a test and removes it | a hidden `--gride-fault-test` switch in every shipped tool |
| D14 | Diagnostics lines in `tail` | kept, shortened, with quoted source lines dropped | no `tail` at all (stricter privacy, much less to go on); the whole tail as written |
| D15 | Where the document lives and its name | `docs\Fault_Database_Design.md`, beside `Runtime_Design.md` | `common\fault\Fault_Database_Design.md`, as the common compilation's design sits in `common\` |

### Open questions beyond the table

1. Should the database also take the **suites' verdicts** - a conformance case that crashed the compiler, a census
   build that crashed - by running them with `GRIDE_FAULTS` pointed at the run's folder, so that each suite report
   carries a fault report? (Recommended yes; it costs the suites one variable.)
2. Should Help > Fault Report **offer itself** after a crash, as a line in the Output pane ("cpp11 crashed: recorded
   as issue #1 - Help > Fault Report") - or stay silent until asked? (Recommended the line: it is the build log's
   crash line with the issue's number added.)
3. The macOS copy: out of scope here; should a later phase give it the same file format (the writer is plain C but its
   crash path is Win32)?
4. Are the three users of a user trial to be run each with a database of their own, and the reports joined into the
   trial's report?
