# WP1.4 review - gride-dbg 1.4, an unhandled exception ends the program under the debugger (D4)

- Branch: `fix/gride-dbg-unhandled-exception`
- Commit reviewed: `0660f0cfcf69134d75a350159985db9dd5dd5d48` (one commit on `main` 06b4b11)
- Date: 2026-12-16
- Reviewer: Fable 5.2 (independent approval review; nothing in the tree was changed but this file)

## Overall verdict: CHANGES REQUIRED - one small change, the rest approved

D4 is mended and mended correctly: no path continues a second chance as handled any more, first chances still
reach the program, the thrown type and what() are read safely, the stop line is safe for the outlooks' parsers
as they stand, the test fails on 1.3 and passes on 1.4, and ordinary sessions are unchanged.

The one change I ask for (item 1, R1): continuing a second chance with `DBG_EXCEPTION_NOT_HANDLED` hands the
dying program to **Windows Error Reporting**. From a parent with the default error mode (PowerShell
`Start-Process`, and so GRIDE) every Continue after a crash takes about **5 seconds** and files an
"Application Error" event and an AppCrash report for the user's program. A `TerminateProcess(process,
crashCode)` before the `ContinueDebugEvent` gives the same output and exit code in 0.3-0.7 s with no report
(measured, below). The other points are notes; none of them blocks.

| # | Item | Verdict |
|---|------|---------|
| 1 | D4 itself | CHANGES REQUIRED (R1, one line); the mending itself is right |
| 2 | The plan's "prints terminate called ... exits with 3" | APPROVED - the package's behaviour is the right one; the plan's text is not achievable in gride-dbg |
| 3 | Thrown type / what() reading | APPROVED WITH NOTES |
| 4 | Stop line and the outlooks' parsers | APPROVED WITH NOTES |
| 5 | The new test | APPROVED WITH NOTES |
| 6 | Docs | APPROVED WITH NOTES |
| 7 | Anything else | APPROVED |

## What was run

- Built gride-dbg alone from the worktree (MSBuild, `dbg.vcxproj`, Release x64, Rebuild): `/W4 /WX`, no warning.
  `gride-dbg --version` says `gride-dbg 1.4 - GRIDE's Windows x64 debugger`.
- `tests\unhandled.ps1` with the new build, four times: `24 of 24 sessions as expected` each time
  (127, 122, 138, 135 s). With gride-dbg 1.3: `0 of 24 sessions as expected`, exit 1, 22 s.
- My own reproducers, in `C:\Users\gra\AppData\Local\Temp\claude\s\937184765034\scratchpad\fable\r`
  (`kinds.cpp` - 27 kinds of throw; `fake.c` - 14 hand-made `RaiseException(0xE06D7363)`; `seh.cpp` - first
  chances the program handles, a throw in a second thread, DebugBreak, a stack overflow; `step.cpp` - steps and
  breakpoints around a throw), each built by cpp11 `-g`, cpp11 `-O2` (no PDB), cl `/Zi` and cl `/O2` (no PDB) where
  the compiler takes the source (`build.sh` there builds them as `unhandled.ps1` does).
- Ordinary sessions on scratch copies of `examples\projects\cpp-shapes` and `c-bank` (built by gride-plan,
  Debug), 1.3 against 1.4.
- No cdb is on this machine (no Windows Kits debuggers), so "as cdb does" is judged from the Win32 debug API's
  behaviour, not from a cdb run.

## 1. D4 itself - CHANGES REQUIRED (R1), otherwise right

**The mending works.** The audit's t2 shape (`step.cpp`: `risky(99)` throws `std::runtime_error("too big")`,
breakpoints on the line after the throw and the line after the call):

```
(90dc.8830): C++ EH exception - code e06d7363 (!!! second chance !!!) - thrown: std::runtime_error, what(): "too big"
KernelBase!RaiseException+0x8a:
ntdll!NtTerminateProcess+0x14:                      <- the next g, p, t or gu
Last event: 90dc.8830: Exit process 0:90dc, code e06d7363
No runnable debuggees
```

1.3 on the same input: `step!__grt_raise+0x54:` - on past the raise. With 1.4 neither breakpoint after the throw
is hit and "after the throw" is never printed, in all four builds.

**Every path was read and run.** There is one `ContinueDebugEvent` for a stopped program, `resume()`, and it is
the only reader of `unhandled`; `waitEvent()` sets the flag only when it returns `Event::Crash`, and no event is
continued between that return and the next `resume()`. So:

| Path | How it reaches the event | Ran |
|------|--------------------------|-----|
| `g` (runOn) | `resume()` in the loop; or `singleStep()` first when RIP is on a breakpoint | g after the stop: ends, exit code the exception's |
| `p`, `t` (step) | `singleStep()` -> `resume()`; with no line at RIP (RaiseException) `stepOut()` | both end the program |
| `gu` (stepOut, runTo) | `runTo` patches the return address, `resume()`; `unpatch` is skipped once `exited` | ends the program |
| `q` and end of input (quit) | `TerminateProcess(process, 0)`, then `resume()` | session ends, gride-dbg exits 0, no program left |
| the start | `waitEvent()` for the loader's breakpoint - never a second chance before it | unchanged |

A breakpoint set after the stop and then `g`/`t`: never hit, the program ends. `dv`, `k`, `.frame N`, `??` at
the stop work (frame 3 of the cpp11 build shows `int n = 99`). `.lastevent` after the stop repeats the stop's
line; after the end it is `Exit process 0:<pid>, code e06d7363`.

**First chances still reach the program** (`seh.cpp`, cl): a vectored handler that continues, an `__except`
filter on a null store, an `__except` on a raise, three caught `throw i`, all pass with no stop; then the
worker thread's uncaught `std::out_of_range` stops with the worker's own stack, and `g` ends the program.
`DebugBreak` stops and continues as before. A stack overflow stops as `Stack overflow - code c00000fd` and `g`
ends it. `noexcept` violated: cpp11 `-g` ends by `abort`, exit 3, no stop; the others stop at `c0000409`
(fail-fast) and `g` ends them.

**R1 (required). Continuing as not handled calls Windows Error Reporting: 5 s a Continue, and a crash report.**

```
PS> Start-Process gride-dbg.exe '"...\uncaught-gride-g\uncaught.exe"','int' -RedirectStandardInput x.in ... ; WaitForExit
branch build  [g q]     347 ms
branch build  [g g q]  4654 ms      <- the second g
gride-dbg 1.3 [g g q]   351 ms
```

Each such `g` adds one `Application Error` event 1000 ("Faulting application name: uncaught.exe ... Exception
code: 0xe06d7363") and one `Windows Error Reporting` 1001 ("Fault bucket ..., Event Name: APPCRASH") to the
Application log, and an `AppCrash_uncaught.exe_...` folder under `C:\ProgramData\Microsoft\Windows\WER\ReportArchive`;
two hours of this review left about 200 of each. From Git Bash it does not show (0.4 s): its children inherit an
error mode that keeps WER out, which is why a `gride-dbg prog.exe < cmds.txt` there looks instant. GRIDE starts
gride-dbg as PowerShell does. This is also why the test takes two minutes on 1.4 and 22 s on 1.3.

For a C++ throw this is also *not* how the program ends outside a debugger: there grt's filter says "terminate
called ..." and `abort` exits 3 with no report.

Tried: the worktree's `main.cpp` copied to scratch (`...\fable\alt`) with one line added to `resume()`, built
`/W4 /WX`:

```cpp
static void resume()
{
    if (unhandled) TerminateProcess(process, crashCode);
    ContinueDebugEvent(pid, tid, unhandled ? DBG_EXCEPTION_NOT_HANDLED : DBG_CONTINUE);
    unhandled = false;
}
```

```
branch build   uncaught-gride-g int      5065 ms   Application Error events added: 1
branch build   uncaught-cl-O2 runtime    5020 ms   Application Error events added: 1
with the line  uncaught-gride-g int       677 ms   Application Error events added: 0
with the line  uncaught-cl-O2 runtime     315 ms   Application Error events added: 0
```

The output is the same in both (`ntdll!NtTerminateProcess+0x14:`, `Exit process 0:<pid>, code e06d7363`).
Asked: that line (or an equivalent), a sentence in the design row and the file-head comment that gride-dbg ends
the program itself with the exception's code so that Windows files no crash report for a program being
debugged, and the test run again.

**Notes (not blocking).**
- N1. A stop at a second chance is now final. With cdb one can mend the cause (`?? p = ...`, or move RIP) and
  `gh`; gride-dbg has no such command and the outlooks send none, so nothing is lost today; the head comment says
  it ("never made to go on past it"). Fine as a decision.
- N2. Black after the end will say `the program ran to the end and returned -529697949`
  (`GdbDebugger.h:1578`; `ParseInt` wraps `e06d7363` into a negative int). Before 1.4 it said "returned 0" after
  running the wrong code, so this is better, but WP1.6 should word a program ended by an exception.

## 2. The plan's verification text - APPROVED (the package is right, the plan's sentence is not)

The plan says the next `g` "prints terminate called ... and exits with 3". Under a debugger that cannot happen,
and it is not gride-dbg's to make happen:

- "terminate called ..." is printed by grt's `terminate`, reached from `__grt_unhandled`, the process's
  unhandled-exception filter (`RT\cxx\exceptions.cpp:794-805`). Windows' `UnhandledExceptionFilter` does not call
  the program's filter when the process is being debugged; it lets the exception go on to its second chance. So
  with any debugger that uses the debug API the filter never runs - there is no continue status that runs it.
- Measured: under 1.4, in all four builds, the session has no `terminate called` and the exit code is
  `e06d7363`; outside, the cpp11 builds say `terminate called after throwing an instance of 'app::err::Deep'` /
  `what():  deep one` / `abort() has been called`, exit 3.
- The only ways to the plan's sentence are outside this package: grt ending in `terminate` from a frame handler
  rather than from the filter (then the debugger would get no second chance to stop at, which is worse for the
  user), or the debugger hiding itself from the program (wrong).

What the package does instead - the stop's line says what terminate would have said, and the program then ends
with the exception's code - is the correct behaviour, and the design row and the test say so openly
(`'terminate called'` is in the test's must-not list). The plan's row should be reworded when it is next
touched: "the next `g` ends the program with code e06d7363; the breakpoint on line 35 is never hit".

## 3. thrownText, stdexceptMessage, undecoratedType - APPROVED WITH NOTES

Results (the same in cpp11 `-g`, cpp11 `-O2`, cl `/Zi`, cl `/O2` unless said):

| Thrown | Said after `(!!! second chance !!!)` |
|--------|--------------------------------------|
| `std::runtime_error("too big")` | ` - thrown: std::runtime_error, what(): "too big"` |
| a 40-char message from a `std::string` (cpp11: on the heap) | `what(): "a message longer than sixteen characters"` |
| `std::runtime_error("")` | `what(): ""` |
| a 600-char message | cut with `..."` (cpp11 at 256, cl at 200) |
| `app::err::Deep : std::logic_error` | ` - thrown: app::err::Deep, what(): "deep one"` |
| `Second : Other, std::runtime_error` (the exception not at offset 0) | `what(): "second base"` |
| `std::bad_alloc()` | `what(): "bad allocation"`; `std::exception()`: the type alone |
| `Tpl<Plain,3>` | ` - thrown: Tpl<Plain,3>` |
| a local class | `` `main'::`2'::Local `` (cl: `` `9' ``) |
| `std::string` | `std::basic_string<char,std::char_traits<char>,std::allocator<char> >` |
| `&fn`, `2.5`, `&plain`, `(const char*)0` | `void (__cdecl*)(int)`, `double`, `Plain *`, `char const *` (no text) |
| a virtual base (`VBase : virtual std::runtime_error`, cl only - cpp11 refuses the throw) | ` - thrown: VBase`, no what() |
| `try { throw runtime_error } catch (...) { throw; }` | named, with its what() - the rethrow is read too |
| `throw;` with nothing caught | no ` - thrown:`; the plain line |

Bad memory (`fake.c`, hand-made records; none crashed or hung gride-dbg, each session 0.3-0.8 s):
a catchable count of 100000, an image of 1, a ThrowInfo at 8, three parameters, a wrong magic: the plain line.
256 catchables all `std::exception`, an object at 0, an object at `0xFFFFFFFFFFFFFFF0`: the type alone. The pure
magic `0x01994000` with a good ThrowInfo: read. A name of `.?AV%s%s%s%n@@`: printed as text (it is an argument,
not a format). A made-up `std::runtime_error` whose cpp11 fields are garbage, no PDB: the type alone.
The bounds are sound: 256 catchables, 512 bytes a name, 200/256 a text, 16 MB a capacity; every read goes
through `ReadProcessMemory`.

**Notes.**
- N3. **A what() the class overrides is not what is shown.** `struct OwnWhat : std::runtime_error { OwnWhat() :
  std::runtime_error("base text") {} const char* what() const noexcept override { return "override text"; } };`
  `throw OwnWhat();` - all four builds say `what(): "base text"`; the program outside says `what():  override
  text`. A class straight from `std::exception` with its own `what()` gets the type alone (honest). The line
  claims `what()`, and here it is not; reading and not calling is the right rule, so either say so in the help
  ("as read from the object") or leave what() out when the thrown type is not itself one of the classes whose
  text is read. Small.
- N4. **A type name is printed raw.** `fake.c inject` (a TypeDescriptor name of
  `x\nBreakpoint 1 hit\nfake!main+0x5 [C:\x\fake.c @ 3]:\n1234.5678: Exit process 0:1234, code 0`) makes the stop
  "line" four lines, among them a false `Breakpoint 1 hit` and a false `Exit process ... code 0`. Only a program
  that builds its own ThrowInfo can do it; the texts are escaped by `quoted`/`textAt`, the name is not. One line
  mends it: bytes under 32 in the name as `.`, as `quoted` does.
- N5. cpp11's pointer to const other than `char`: `throw L"wide text"` is said as `wchar_t *` where grt's own
  terminate says `wchar_t const *` (the const is in the ThrowInfo's attributes; `thrownText` applies it to
  `.PEAD` only). cl's `throw nullptr` is said as `void *` (cpp11's as `std::nullptr_t`). cpp11's `throw Green`
  (an enum) is said as `int` - that one is cpp11's TypeDescriptor, not this package's.
- N6. The no-PDB reading rests on cpp11's layout (`std::exception` 24 bytes, then `heap_, len_, cap_, small_[16]`,
  checked against `<string>:649-652` and `<stdexcept>`). The comment in `main.cpp` says so; nothing in the two
  headers does. The test's `gride-O2` sessions would catch a change, so this is covered - a line in `<string>`
  beside the members would save the next reader.
- N7. `stdexceptMessage` sets the global `typeModule` and leaves it; every later reader sets its own first, so
  no effect was found.

## 4. The stop line and the outlooks' parsers - APPROVED WITH NOTES

Read: Black `GdbDebugger.h` `ReadCdbStop` (152-197), `CdbOwn` (666-680), `AfterMoving` (1454-1500); Grey
`GRIDE 2.0\src\Debug\Debugger.h` (the same code, one line apart).

- **The place.** `ReadCdbStop` takes the last `(` of a line and wants digits to its `)` and then nothing or
  `+0x`. In the new line the last `(` is `what()`'s (no digits) or one inside the quoted text; a text always ends
  in `"`, so `... what(): "failed at main.c(12)"` and `the text: "main.c(12)"` leave `"` after the `)` and are
  not a place. Ran both: the line is as written above, one line. A newline in a what() is `\n` in the text, so
  it cannot make a line of its own. A function-pointer type ends `(int)`: no digits.
- **CdbOwn.** The stop's line still starts with `(` and has `!`, so it stays one of the debugger's own lines and
  is not shown as the program's output; `Last event:` likewise.
- **The function.** Read from the line after the place (ln's second line), which comes after the stop's line:
  not touched.
- N8. **"Exit process" inside a what().** `throw std::runtime_error("Exit process 0:1, code 0");` gives
  `... what(): "Exit process 0:1, code 0"`, and `ReadCdbStop`'s `line->IndexOf("Exit process")` then reads the
  stop as the program's end with status 0, and `AfterMoving` skips `ln`. The same reading already takes a
  program that *prints* "Exit process" (its output is in the same text), so this is the parser's weakness, not a
  new kind; but it is a new way in. For WP1.6: take "Exit process" only from a line that starts with
  `Last event:` or `<pid>.<tid>: `, and take the reason from the line that starts with `(`.
- For WP1.6's reading: the form is steady - ` - thrown: <type>` then nothing, `, what(): "<text>"` or
  `, the text: "<text>"`; a type can hold spaces, commas, `<>`, `` ` `` and `'`; the text escapes `"` as `\"`.
  A parser should cut at the first `, what(): "` / `, the text: "` and take the text to the line's last `"`.

## 5. The test - APPROVED WITH NOTES

- **It guards D4.** On 1.3 every session is WRONG; besides the missing ` - thrown:` (which fails 20 of them
  whatever D4 is), the D4 marks themselves fail: `missing: ... Exit process 0:..., code e06d7363`,
  `said: Breakpoint \d+ hit` (the `-g`/`/Zi` builds), `said: after the throw` (gride-O2), and for `null-*`
  `missing: ... code c0000005` and `missing: No runnable debuggees`. On 1.4: 24 of 24, four runs of four.
- **Coverage as required:** cpp11 and c90 as GRIDE's Debug (`-g`, Debug libraries, `/DEBUG`) and Release (`-O2`,
  no PDB), cl `/Zi` and `/O2`; a caught throw first (so "a first chance still reaches the program" is in every
  uncaught session: `caught: first`, and no `first chance)`); five kinds of throw; a null store.
- **Sound:** whole-line, case-sensitive matches; a session that does not end is killed by its own process
  object and counted; a build that fails is counted against every session it would have run; the cl builds are
  left out with a line when there is no Visual Studio.

**Notes.**
- N9. Only `g` (uncaught) and `p` (null) continue a second chance. `t` and `gu` go another way through the code
  (`step` -> `stepOut` -> `runTo`, which patches the dying program); I ran them by hand and they are right, but
  the test would not see them break. Two more sessions on the `gride-g` build would do.
- N10. Two minutes a run, 100 s of it Windows Error Reporting, and 24 crash reports left in the machine's WER
  archive each run - R1 removes both.
- N11. The work folder is fixed (`%TEMP%\gride-dbg-unhandled`): two runs at once collide. I did it by mistake
  and got `Remove-Item : Cannot remove item ...\null-cl-O2\null.exe: Access to the path 'null.exe' is denied`.
- N12. `$event` is one of PowerShell's automatic variables; the script's use works, another name is safer.
- N13. Cases worth a line each, since they are where the reading is cleverest: a message over 15 characters on
  the `gride-O2` build (the heap branch of the no-PDB layout; it works: `kinds.cpp heap`), and a rethrow.

## 6. Docs - APPROVED WITH NOTES

- `toolchain\MANIFEST.md`: the row says 1.4 and the tool's first line; `--version` prints exactly that. Right.
- `main.cpp`'s head comment and `--help`: right as they stand ("each lets it end, its exit code the
  exception's; for a C++ throw the stop names what was thrown"). With R1 the head comment should say that
  gride-dbg ends the program itself.
- The design-log row: its account of the fault, of the mending, of "under a debugger no filter runs, so
  'terminate called' is not printed", of the reading order (std::exception's text, else `msg_` by PDB, else by
  layout), of the five forms and of the verification all check out against what I ran (24 sessions; 1.3 fails
  them the way it says; c-bank and cpp-shapes say what 1.3 said).
  - N14. "as it does under any debugger (cdb, Visual Studio)" (and the commit message's "as under cdb or Visual
    Studio"): not checked against either here - there is no cdb on this machine - and I doubt it for Visual
    Studio, whose Continue after an unhandled exception shows the same exception again rather than ending the
    program. Safer: "as Windows ends a program whose debugger does not handle the second chance".
  - N15. It does not say that a what() is the text the object keeps, not what an overriding `what()` returns
    (N3), nor anything of Windows Error Reporting (R1).
- `docs\GRIDE_Help.html` has no row; the design row says Setup carries it at the wave's end. Accepted.
- The plan's verification sentence (item 2) is still as it was; that file is not in this package.

## 7. Anything else - APPROVED

- `/W4 /WX`: clean. `git diff --check`: clean. All five changed or new files are CRLF in the working tree, LF in
  the index, like their neighbours.
- Ordinary sessions, 1.3 against 1.4, addresses and ids normalised: `cpp-shapes` (two breakpoints, `bl`,
  `dv /t`, `k`, `p`, `t`, `ln`, `gu`, `?? shapes`, an assignment, `.frame 1`, `bc *`, `bp /1`, `dv /t /V`,
  steps to the end, `.lastevent`; 59 lines) and `c-bank` (28 lines): **identical**.
- Code: `resume()` is the single place, the flag is set and cleared in one place each; `thrownText` is one
  screen, bounded, and returns "" at the first doubt. `crashThrown` is stale after a later, non-C++ crash only
  in theory (it is rewritten at every second chance, and there is no going on from one). No finding.
- The commit carries a `Co-Authored-By: Claude Opus 5.5` line; nothing to do with the code, noted for whoever
  keeps the authorship record.

## What I ask for before approval

1. R1: end the program from `resume()` when the event is a second chance (`TerminateProcess(process,
   crashCode)` before the `ContinueDebugEvent`), say so in the head comment and the design row, run
   `unhandled.ps1` again (it should fall to about 20 s).

Cheap to do in the same pass, not conditions: N4 (escape the type name), N9 (a `t` and a `gu` session), N14
(the "cdb, Visual Studio" wording), N3/N15 (say what() is as read).

## Corrections made (2026-12-16, the same day, by the reviewer, at the coordinator's word)

One commit on the branch after 0660f0c, with this file. The verdicts above are of 0660f0c and stand as written;
with these corrections R1 is met and I have no condition left.

**Changed**

1. **R1.** `resume()`: at a second chance `TerminateProcess(process, crashCode)`, then the event continued as
   not handled; the comment says why. The same output and exit code; a session with the dying move takes
   0.3-0.7 s, and the full test added **0** `Application Error` events (before: one a session).
2. **N4.** The thrown type's name goes through `oneLine()`: a control character is a dot. `fake.c inject` is
   now one line: `- thrown: x.Breakpoint 1 hit.fake!main+0x5 [C:\x\fake.c @ 3]:.1234.5678: Exit process 0:1234, code 0`.
3. **N5.** A pointer whose const is only in the ThrowInfo's attributes is named as the pointer to const it is,
   for every pointer and not for `.PEAD` alone (`.PEA...` read as `.PEB...`): cpp11's `throw L"wide text"` is
   now `wchar_t const *`; its string literal is `char const *, the text: "..."` as before; cl's are as cl has
   them (`char *`, `wchar_t *`).
4. **The test** (`unhandled.ps1`): `$event` is `$stopHead`; the work folder is the run's own
   (`%TEMP%\gride-dbg-unhandled-<pid>`), removed at the end and kept and named when a session was wrong; two
   more sessions a build, `uncaught-<build>-runtime-t` and `-gu` (N9); a session that takes over `-Quick`
   seconds (3) is WRONG, which is the guard against Windows Error Reporting coming back.
5. **Docs.** The head comment, `--help` and the design row: "as under cdb, Visual Studio" is gone (the row says
   what was measured, and that neither was to hand); what() is said to be the text the object stores, a class
   that overrides it showing its base's stored text (N3, N15); that gride-dbg ends the program itself, with the
   exception's code and no crash report; the row's verification is the new one. The version stays 1.4.

**Run after the corrections**

- `dbg.vcxproj` alone, Release x64, `/W4 /WX`: no warning.
- `unhandled.ps1 -Bin <main's tools> -Dbg <the new build>`: `32 of 32 sessions as expected`, exit 0, 33 s
  (before: 24 in about 125 s); its work folder gone at the end.
- The same test on the source of 0660f0c (built in scratch), sessions `uncaught-gride-g-int` and
  `-runtime-gu`: WRONG, `took 5.5 s` / `took 4.7 s, over the 3 s a session may take` - the guard catches it.
  On gride-dbg 1.3: `0 of 32`.
- cpp-shapes (59 lines) and c-bank (28 lines) sessions against 1.3, addresses normalised: the same.
- My reproducers again on the new build: the kinds of throw as in the table of item 3 (but the wide literal),
  `p` then `gu` and `g` then `t` from a second chance, the worker thread's throw: as before.

**Left, and why**

- **N3 in the code.** A class that overrides `what()` still shows the text its base stores, under the name
  `what()`. Calling the override would mean running the stopped program for the debugger, which gride-dbg does
  nowhere; leaving the text out for such classes would lose the common case of a derived class that does not
  override (`MyError`), which cannot be told from one that does without the vftable's symbols. It is said in
  the help, the head comment and the design row instead.
- **cl's `throw nullptr` as `void *`**, and cpp11's enum thrown as `int`: the first is what dbghelp makes of
  cl's name, the second is the TypeDescriptor cpp11 writes - neither is this package's, and neither misleads
  about where the program stopped.
- **N6** (a line in cpp11's `<string>` beside the members the debugger reads by layout): a change to the
  compiler's headers, outside this package's files; the test's `gride-O2` sessions guard the layout.
- **N13** (a heap message and a rethrow as test sessions): run by hand, right; not added, to keep the test's
  one source small. Worth adding with WP1.6's tests.
- **N1, N2, N8** are for WP1.6 (the outlooks): nothing in gride-dbg to change.
- **The plan's verification sentence** for D4 ("prints terminate called ... exits with 3") is in
  `mending-plan.md`, not in this package; it should read "the next `g` ends the program with code e06d7363;
  the breakpoint on line 35 is never hit".
- The first commit's message still says "as under cdb or Visual Studio"; history is left as it is.
