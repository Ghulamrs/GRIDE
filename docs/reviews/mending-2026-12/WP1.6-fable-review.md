# WP1.6 review - the outlooks say why the program stopped, and the exit code after a fault (D5, the outlooks' half of D3)

- Branch: `fix/outlook-stop-reasons`
- Commit reviewed: `318af0d97dd460bde18641a4b1946f3b586d168a` (one commit on `cf6d08b`)
- Date: 2026-12-17
- Reviewer: Fable 5.2 (approval review; the corrections below are in the same commit as this file)

## Overall verdict: APPROVED WITH CORRECTIONS - six defects corrected here; seven window cases still owed

The design is right and the three outlooks carry it alike: the stop's line is read into the stop (the fault,
whether it ends the program, the frame's number), a fault with no source of the program's own is placed on the
program's first frame, one with none is a crash stop that says so, and the end names what ended the program with
its exit code. Ordinary stops and steps read as before.

Reading the three engines against gride-dbg 1.4's and sim6747 1.13's real lines found six defects. Two are
White's alone and would have failed White's part of the new test; one was handed to this package by the review of
WP1.4 and not taken up; three are narrower. All six are corrected in this commit and the corrected readers were
run - without GRIDE.exe - on the debuggers' lines (below).

**What this verdict does not cover.** The antivirus removed the outlooks' programs before Grey's other three
window cases, White's four and the new test script could be run, and nothing in this review could run them
either. The code is approved as read, compiled and checked through its readers. The package is not verified in
the window for Grey (three of four cases) or White (all four) until `stop-reasons.ps1` has run; see "Not
verified" at the end.

| # | Item | Verdict |
|---|------|---------|
| 1 | D5 and D3 in the three engines: the reason, the place, the end | APPROVED WITH CORRECTIONS (F2, F3) |
| 2 | The frame-number mapping | APPROVED WITH CORRECTIONS (F1, F5) |
| 3 | Run-time / own-source placement | APPROVED WITH NOTES |
| 4 | Ordinary stops and steps (WentNowhere, step filters, ILT thunks) | APPROVED WITH CORRECTIONS (F4, F6) |
| 5 | Threading and the windows | APPROVED WITH NOTES (read only - no window could be opened) |
| 6 | The new test | APPROVED WITH NOTES - never run |
| 7 | The design-log row | APPROVED WITH CORRECTIONS (one claim was not true of White; row updated) |

## What was run

- **Compile only, no link** (`MSBuild <proj> -t:ClCompile`, Release x64), after the corrections:
  `GRIDEd\GRIDE\GRIDE.vcxproj`, `GRIDE 2.0\GRIDE.vcxproj`, `GRIDE 1.0\GRIDE\GRIDE.vcxproj` - each exit 0, no
  warning. No GRIDE.exe, gride-dbg.exe or link.exe was built, and none was run.
- **The readers themselves, as small console programs** (in the session's scratch folder, not in the tree):
  Black's `GdbDebugger.h` and Grey's `Debug\Debugger.h` compiled `/clr` and linked with the objects the compile
  check had made; White's `debugger.cpp` included whole into a native program. Each was built twice - from
  `318af0d` (taken out of git into scratch) and from the corrected tree - and given the same input:
  `DebugTranscript::ReadStop`, `ReadFrames`, `ProgramOutput`, `FaultLine`, `EndLine` (White: `dbg_readStop`,
  `dbg_readFrames`, `dbg_programOutput`, `dbg_faultLine`, `dbg_endLine`, and the unnamed-namespace helpers).
- **sim6747 1.13's real lines.** `sim6747.exe` is still beside the outlooks. The test's `c6x-null` and
  `c6x-throw` sources were built as GRIDE builds them - `gride-plan -dry` shows the compiler is given the
  source's **whole path** - in a scratch folder with a space in its name, and run under `sim6747 --run --debug`
  with the commands the outlooks send. What it said went to the readers.
- **gride-dbg 1.4's lines** could not be taken from a run (see the end). They were written from its source
  (`toolchain\Windows\DBG\src\main.cpp`: `sayStop` 1751-1771, `waitEvent` 711-744, `.lastevent` 2043,
  `frameLine` 1459, `where` 329, `.frame` 2046) and from the sessions recorded in the review of WP1.4.
- `stop-reasons.ps1`: parsed with PowerShell's parser (0 errors), not run. Its eight patterns were tried on the
  lines the readers give.

Results, corrected tree, all three readers: every line as expected. The stop lines:

```
stopped: Access violation (code c0000005) - main.c:17 in main
stopped: unhandled C++ exception std::runtime_error, what(): "too big" - where there is no source to show      (before PlaceFault places it)
the program was ended by its Access violation (code c0000005) - exit code -1073741819 (0xC0000005)
the program was ended by its unhandled C++ exception std::runtime_error - exit code -529697949 (0xE06D7363)
the program ran to the end and returned 3
sim6747, null store:  fault "SIGSEGV, Segmentation fault: a 4-byte store at 0x00000000, where the C6747 has no memory"
                      place ...\sp ace\null\main.c:8 in put, frame 0; list 0 = #0 put, list 1 = #1 main
sim6747, the throw:   fault "SIGABRT, Aborted: std::terminate was called", place ...\main.cpp:9, frame 5
                      list 0..3 = #0..#3 (the run-time's), list 4 = #5 _ZL5parsei, list 5 = #6 main   (#4 __cxa_throw has no line)
sim6747, continue:    exited, fault "signal SIGSEGV, Segmentation fault", status 70; "signal SIGABRT, Aborted", 134
```

sim6747's own exit codes in those runs were 70 and 134, as `SignalStatus` assumes (`Cpu.cpp:839`).

## The defects, and what was changed

### F1. White: a frame chosen in the stack was asked for by the list's index (wrong variables at every fault) - corrected

`Debugger::selectFrame(which)` (`GRIDE 1.0\src\debugger.cpp`) sent `.frame <which>` / `frame <which>`, `which`
being the index in `frames()`'s list. That list leaves out frames with no source. Black and Grey got
`DebuggerFrame(index)` in this package, which maps the index to the debugger's number; White did not, though
`placeFault` works the numbers out and `looking` is set from them.

At the C6747 throw the list is `[#0, #1, #2, #3, #5 parse, #6 main]`: White shows "looking at" list 4 (parse,
right, sim6747 chose it). Choose `main` (list 5) and White sent `frame 5` - parse again - under the heading
"the variables are main's". On Windows, with `KernelBase!RaiseException` and grt's throw above `risky`, the
list's index 1 (`main`) was sent as `.frame 1`, a frame of the run-time.

The design-log row said of all three "the frames list keeps the debugger's own frame numbers".

**Changed:** a helper `frameNumbers(kind, said)` (the numbering `placeFault` had inline, now also for lldb's
`frame #N`), used by `placeFault` and by `selectFrame`, which asks the stack and sends the debugger's number.

### F2. White: the exit code of a Windows fault was read with strtol - "exit code 2147483647 (0x7FFFFFFF)" - corrected

`dbg_readCdbStop` read `code c0000005` with `std::strtol(..., 16)`. `long` is 32 bits here, so any code with
the top bit set - every exception code - comes back as `LONG_MAX`. Black and Grey wrap in `ParseInt` and give
-1073741819. The strtol was there before; this package is what prints the code in hex beside it and tests for it.

```
white, 318af0d:   the program was ended by its Access violation (code c0000005) - exit code 2147483647 (0x7FFFFFFF)
white, corrected: the program was ended by its Access violation (code c0000005) - exit code -1073741819 (0xC0000005)
```

`stop-reasons.ps1` asks White for `exit code -1073741819 \(0xC0000005\)` and `-529697949 \(0xE06D7363\)`: White's
`win-null` and `win-throw` would both have failed on their end line.

**Changed:** `strtoul`, kept as the `int` the others have.

### F3. All three: a what() that says "Exit process" ended the session as "returned 0" (WP1.4's N8) - corrected

The review of WP1.4 handed this to WP1.6 by name ("take 'Exit process' only from ... and take the reason from
the line that starts with `(`"). In all three, `ReadCdbStop` tested every line for `Exit process` *before* the
new fault test, and `AfterMoving` skipped `ln` when `.lastevent`'s answer contained it. So
`throw std::runtime_error("Exit process 0:1, code 0");`:

```
318af0d (Black, Grey, White):  exited true, fault ""      -> "the program ran to the end and returned 0", session quit
corrected:                     exited false, fault: unhandled C++ exception std::runtime_error, what(): "Exit process 0:1, code 0"
```

**Changed:** `CdbExceptionEvent(line)` (White: `cdbExceptionEvent`) recognises gride-dbg's exception event in
both its forms - the move's `(pid.tid): <name> - code <8 hex> (... chance)` and `.lastevent`'s `Last event:
pid.tid: <name> - code ...`. Such a line is never the end; `CdbSaysExit` replaces the bare `Contains` after
`.lastevent`. Everything up to the chance is the debugger's own text, so the program cannot forge it.

Not changed: a program that itself *prints* a line with "Exit process" is still read as ended. That is the old
weakness N8 named, it is not a fault path, and telling the two apart needs gride-dbg to mark its own lines.

### F4. Black and Grey: the frame line of a C6747 stop was shown as the program's output when the path has a space - corrected

`GdbOwn`'s new rule for the frame line ends `( at \S+:\d+)?$`. GRIDE gives the compilers the source's whole
path, so sim6747 names it whole, and a project under `My Documents` (or this very worktree, `Claude Test`) has
a space in it. White's `gdbFrameLine` takes any path.

```
318af0d (Black, Grey), program's lines:
    a store through a null pointer | 0xc1110ae0 in put () at C:\...\sp ace\null\main.c:8
corrected:
    a store through a null pointer
```

**Changed:** the place is `.+:\d+`. With it, as in White, a line with a place and no number or address
(`put () at ...\main.c:8`, what a step into a function says) is the debugger's too.

### F5. All three: k's rows were counted only when they had a symbol - corrected

`.frame N` counts every frame. The row test was "starts with a hex digit, has a backtick, has a `!`", and
gride-dbg writes a frame with no symbol as `module+address` (`where()`, `main.cpp:329`) - no `!`. With one such
frame above the program's (a call through a bad pointer; a module with no exports), every frame below it got a
number one too low and `.frame` chose the frame above the one shown.

```
k: RaiseException / +00000000`00000040 / _CxxThrowException / risky [main.cpp @ 10] / main [main.cpp @ 23]
318af0d:   risky=2 main=3        corrected:   risky=3 main=4
```

**Changed:** `CdbStackRow` (White: `cdbStackRow`): a row is the two addresses `xxxxxxxx`xxxxxxxx` side by side,
with cdb's own row number before them or not.

### F6. Black: a fault met on the way back out of a function with no source was stepped past - corrected

`OutOfNoSource` steps out until it has a source. `MoveNow` guards the call (`stop->Fault->Length == 0`), but
the loop inside did not look at the stops it makes: a step out that ends in a fault where there is no source
went round again, and that move ends the program. The fault was never announced, `faultSeen` was never set, and
the end said "the program ran to the end and returned -1073741819 (0xC0000005)". Grey and White have no such
loop.

**Changed:** the loop stops at a fault, and the "finish the line" step is not taken from one.

## 1. D5 and D3 against the audit - APPROVED (with F2, F3)

- **The reason is read.** gride-dbg's `(pid.tid): <name> - code <hex> (!!! second chance !!!)[ - thrown: ...]`
  by one anchored pattern (White: by hand, the offsets counted and right); the debugger's own breakpoint and
  single-step events (80000003, 80000004) are left out; `.lastevent`'s copy has no `(` and is not read twice.
  sim6747's `Program received signal ...` is taken before the place is looked for, so its "a 4-byte store **at**
  0x00000000" is not mistaken for a place.
- **Shown** in the Debug pane (`FaultLine`), the status bar and the Locals head (White: the Debug tab's first
  line), with a red disc in the gutter; Black and White tint the line. D5's check - "Access violation at
  main.c:17" in the pane and the bar - is met in words that say more. D3's check - "stopped: a 4-byte store at
  0x00000000 ... main.c:12" - likewise.
- **A stop with a reason and no source is a crash stop**: Black and Grey `Announce` it before the old "stopped
  answering" branch; the window opens no file and says "Continue ends the program". White has its own branch.
- **Continue (or any step) after a fault ends the session with the code.** gride-dbg: `Exit process ..., code
  c0000005` gives the status, `faultSeen` the cause. sim6747: `Program terminated with signal ...` is the end,
  the status 70 or 134 as the simulator's own. The status bar takes the same sentence (`EndText`).
- The step over the uncaught throw (D5's second check) is the `win-throw` case: `unhandled C++ exception
  std::runtime_error, what(): "too big"`, placed on `risky`.

## 2. The frame-number mapping - APPROVED (with F1, F5)

- gdb: the stop's `#N` is kept (`Frame`), every listed frame carries its `#N`, and `PlaceFault` finds the list's
  index whose number it is. Checked on the real backtrace above: frame 5 is list 4. Before this package a frame
  chosen in the Call Stack was sent as the list's index; with `#4 __cxa_throw` unlisted that was already wrong.
- cdb: the row of `k` (F5). `.frame N` is sent with that row.
- N1 (not changed). **gride-dbg reads `.frame`'s number as hex** (`strtoul(rest, NULL, 16)`, `main.cpp:2048`)
  and the outlooks send it in decimal: frame 10 is asked as frame 16. It was so before; the program's innermost
  frame at a fault is far below 10, so placing is not touched, but a frame chosen deep in a recursion is. It is
  gride-dbg's to settle (decimal, or `0n`), with its next version.

## 3. Run-time / own-source placement - APPROVED WITH NOTES

- gdb-like engines place the fault themselves (sim6747 shows `#5 ... parse`), and the outlooks only follow.
  cdb: frame 0 when its source is the program's, else the first frame whose source is. Black and Grey tell the
  run-time by the folders of the session's `.step_filter` (read from the preamble as stored, so "step into the
  run-time" does not change it); White by the same four folders written out.
- N2. **Own source differs a little.** Black and Grey also want the file to be one of the project's sources
  when the engine was given a list, so a fault in an inline function of a project *header* is shown at its
  caller. White takes any file that exists and is not the run-time's. Neither misleads; they should be one rule.
- N3. With cdb, a fault whose frame 0 is in a run-time source and with no frame of the program's at all is
  shown at the run-time's line, not as a crash stop. The row's "with none it is a crash stop" is true of a stop
  with no source, which is the case that matters.
- N4. The C6747 stop names a static C++ function by its mangled name (`in _ZL5parsei`). That is what sim6747
  says, for ordinary stops too; not this package's.

## 4. Ordinary stops and steps - APPROVED (with F4, F6)

- The readers on an ordinary session (a breakpoint, a step into, a finish, the end), all three, corrected
  tree: the same places as before, no fault, "exited normally" as status 0.
- `WentNowhere` only gains "a fault is a stop of its own". The ILT-thunk loop, the function-entry step and
  `OutOfNoSource` are each skipped at a fault and otherwise untouched (F6 was the one gap).
- gdb's place loop now also stops at an end (`|| stop->Exited`): right, a line after "Program terminated" is
  not a place.
- N5 (not changed, was so before). After Step Out on the C6747 the line `Run till exit from #0 ...` is shown
  as the program's output, in all three.

## 5. Threading and the windows - APPROVED WITH NOTES (read only)

- `PlaceFault` asks the debugger from the worker thread inside the move, while the state is still Running, so
  no pane asks at the same time, and `Ask` holds the gate. `endText` is written before the state changes and
  read by the window after; it is cleared at each start.
- Black: `SetExecutionLine(line, fault)` clears the old line before the flag changes; `ClearExecutionMarkers`
  resets it. Grey: `ClearStopArrow` resets `StopFault`, and a crash stop now clears the old arrow. White:
  `faultStop_` is set before the painting it colours and cleared with the session.
- N6. White's crash stop shows its sentence and no stack, though the bridge reads the stack for it; Black and
  Grey fill their panes.
- None of this was seen in a window by this review.

## 6. The new test - APPROVED WITH NOTES, never run

It has not run once: not by the package, not here. Read and parsed only.

- Its eight patterns match the lines the corrected readers give; White's two Windows end lines did not match
  what `318af0d` gave (F2).
- N7. `First` is `main\.cpp:23` (and `:17`): a line "no breakpoint at main.cpp:23 - ..." would match and the
  step would be sent early. `main\.cpp:23 in main` is safer. A wrong early match can only fail the case, not
  pass it.
- N8. The work folder is fixed (`%TEMP%\gride-stop-reasons`): two runs at once collide (as WP1.4's N11).
- N9. It copies `settings.json` and `state.json` and puts them back, in a `finally`. One the outlook creates
  when there was none is left behind.
- It needs each outlook's own `x64\Release` with the tools beside it, and an interactive desktop.

## 7. The design-log row - APPROVED WITH CORRECTIONS

Its account of the fault, the mending and the texts is accurate, and its "verified" and "not yet verified"
lists match the commit message. One claim was not true: "the frames list keeps the debugger's own frame
numbers" did not hold for White (F1). The row now ends with what this review corrected and how that was
checked, and says the window checks are still to run. The commit message of `318af0d` carries
`Co-Authored-By: Claude Opus 5.5`; noted for whoever keeps the authorship record.

Not in the package: `macos\src\debugger.cpp` has the same reader and none of this. The plan names the three
outlooks only.

## Corrections made (this commit)

| File | Change |
|------|--------|
| `GRIDE 1.0\src\debugger.cpp` | F1 `frameNumbers`, `selectFrame` by the debugger's number; F2 `strtoul`; F3 `cdbExceptionEvent`, `cdbSaysExit`; F5 `cdbStackRow` |
| `GRIDEd\GRIDE\src\Services\GdbDebugger.h` | F3 `CdbExceptionEvent`, `CdbSaysExit`; F4 the frame line's pattern; F5 `CdbStackRow`; F6 `OutOfNoSource` |
| `GRIDE 2.0\src\Debug\Debugger.h` | F3, F4, F5 as Black |
| `docs\GRIDE_Design_and_Development.html` | the row: the review's corrections and how they were checked |

The test script is not changed (N7-N9 are notes).

## Not verified, and why

About 11:20 on 2026-12-17 the machine's antivirus removed the builds' `GRIDE.exe`, `gride-dbg.exe` and
`link.exe`. By instruction nothing was rebuilt, no outlook or GUI test was run, and the antivirus was not
touched. So:

- **No outlook was opened.** Grey `win-throw`, `c6x-null`, `c6x-throw` and White's four cases are still
  unverified in the window, as the package left them. Black's four and Grey's `win-null`, verified by the
  package, were verified *before* these corrections and have not been repeated on the corrected code.
- **`stop-reasons.ps1` has never run.**
- **gride-dbg was not run.** Its lines here are from its source and from WP1.4's recorded sessions, not from a
  session of this review. F3, F5 and F6 in particular are corrected by reading and by the readers' checks, not
  by a debugger session; F6 has no check at all beyond the compile (it needs a live session).
- **The windows' drawing** - the red marker, the tinted line, the status bar - was read, not seen.
- **run-examples' 56 Windows builds** and gride-dbg's `debug.ps1` were not repeated (they need `link.exe` and
  `gride-dbg.exe`).
- Seen while checking that nothing had been rebuilt: `x64\Release\gride-dbg.exe` and `x64\Release\link.exe`
  are present in the worktree with times of 11:01, before the removal, and there is no `GRIDE.exe` anywhere.
  They were not run and not touched; whether they survived or were put back is the user's to say.

**Owed before the package is called verified:** with the programs back, `stop-reasons.ps1 -Outlooks
Black,Grey,White` (twelve cases), and by hand in White at the `c6x-throw` stop: choose `main` in the stack and
see `r = 8` (F1).

## Final review (2026-12-17)

- Reviewed: the whole of `git diff cf6d08b e2e8c21` - `318af0d`, the corrections of `f8043e6` (not reviewed by
  anyone since they were made) and `e2e8c21` (not reviewed at all).
- Reviewer: Fable 5.2, for the approval before the merge.

### Verdict: APPROVED WITH CORRECTIONS - no code changed; the design-log row made exact in three places

The three engines read what gride-dbg 1.4 and sim6747 1.13 print, the six corrections of `f8043e6` are right,
and no new defect was found in the code. `e2e8c21`'s account of what was not verified is accurate as far as it
goes; it left out three things this file already knew, and one of its sentences contradicted another. Those are
corrected in the row, in this commit.

**What this approval still does not cover** is unchanged: nothing was seen in a window after `f8043e6`. See the
end.

### What was done

- Read, as they stand at `e2e8c21`: Black's `GdbDebugger.h`, `Debugger.h` and its window's part; Grey's
  `Debug\Debugger.h` and its window's part; White's `src\debugger.cpp`, `debugger.h`, `bridge.cpp`, `MainForm.h`;
  `stop-reasons.ps1` and its four projects. Black's and Grey's engine changes were compared line for line: they
  are the same but for Black's thunk loop and `OutOfNoSource`, which Grey does not have.
- Against the debuggers themselves, not this file's earlier account of them: gride-dbg's `waitEvent`
  (`main.cpp` 711-744), `sayStop` (1751), `sayWhere`, `frameLine` (1459), `where` (329), `hex64` (106),
  `thrownText` and `quoted` (1153: a what() is always one line, in quotes), `.lastevent` and `.frame` (2043-2050),
  and `tests\d4-uncaught.check`, `d5-crash.check`; sim6747's `signalStop`, `terminated`, `exited`, `place`
  (`Debug.cpp` 296-387), `Cpu.cpp` 839, and the recorded sessions `tests\null-store.expected`,
  `uncaught.expected`, `abort-call.expected`, `bad-call.expected`.
- Black's and Grey's four patterns (`CdbFault`, `CdbExceptionEvent`, `CdbStackRow`, `GdbOwn`'s two), taken out of
  the source text and tried in .NET's own Regex on nineteen lines in those shapes - the two stop lines, the
  what() that says "Exit process", `.lastevent`'s three forms, k's rows with a symbol, with none, with cdb's row
  number, the header, ln's second line, sim6747's frame lines with a space in the path, with `#N`, with no
  address, with `?? ()`, and two lines of a program's own: each as it should be. White's hand-written readers
  were traced on the same lines by reading.
- Compile only, no link, at `e2e8c21`: `GRIDEd\GRIDE\GRIDE.vcxproj`, `GRIDE 2.0\GRIDE.vcxproj`,
  `GRIDE 1.0\GRIDE\GRIDE.vcxproj`, Release x64 - each exit 0.
- Not done, by instruction: no GRIDE.exe was linked or started, no window, no UI Automation. Beyond the
  instruction, by choice: gride-dbg was not run (a debugger session is what the antivirus acted on), and no
  reader program was linked this time, so nothing here repeats the first review's console programs.

### 1. The corrections of f8043e6 - right, all six

| # | Checked against | Finding |
|---|-----------------|---------|
| F1 | `frameNumbers` beside `dbg_readFrames`: the same lines skipped, the same stop at `main`, so the two lists have one length and order; `placeFault` and `selectFrame` both go through it | right |
| F2 | `%lx` of the exit code in `waitEvent` (no leading zeros, top bit set for an exception): `strtoul`, then `unsigned` to `int` | right |
| F3 | The event line in both forms comes from one `snprintf` whose only free text is after the chance; `exceptionName` is the debugger's; what() cannot hold a line break (`quoted`). `CdbSaysExit` is asked of `.lastevent`'s answer only | right |
| F4 | `place()` writes the file as the compiler was given it; `signalStop` writes `#N  ` + `place(pc, true)` or `place(pc, false)` with or without the address | right |
| F5 | `frameLine` is `hex64 + " " + hex64 + 5 spaces + where`, and `where` without a symbol is `module+hex64`: no `!`. The header row is not counted | right |
| F6 | The loop's new test, and the "finish the line" step's; `MoveNow` then goes to `PlaceFault` with the fault kept | right, by reading alone - as before, it has no other check |

One thing looked for and not found: a line of the debugger's own that the new fault test or the row test would
now take from the place reader. `.lastevent`'s copy of an event falls through to the place test and fails it
(its last bracket is the chance, or the text ends in a quote); `.frame`'s answer, which does look like a row
with cdb's number, is asked for and thrown away, never given to `ReadFrames`.

### 2. The readers against what the debuggers print - they match

- gride-dbg: the crash stop's three lines, `.lastevent`'s, ln's two (or its one where frame 0 has no line), the
  end's `ntdll!NtTerminateProcess+0x14:` and `Exit process 0:pid, code <hex>`. The codes come out as the test
  asks: c0000005 is -1073741819, e06d7363 is -529697949.
- sim6747: the blank line, `Program received signal S, meaning[: what].`, the frame line in its two shapes, the
  source echo; `Program terminated with signal S, meaning.` and `The program no longer exists.`; 70 and 134.
  On `uncaught.expected` the frame shown is `#5` and the list's index for it is 4, `#4 __cxa_throw ()` having no
  line - what `PlaceFault` works out.
- `stop-reasons.ps1`'s eight patterns agree with `FaultLine` and `EndLine` on those lines, in the three.

### 3. e2e8c21 - accurate, not complete; corrected

| Claim | Finding |
|-------|---------|
| Not verified: Grey's other three, White's four, any run of the test, the 56 Windows builds | agrees with this file and with `318af0d` and `f8043e6` |
| Black's four and Grey's null store were seen before the corrections, not after | agrees |
| The antivirus took nine files from the three outlooks' `x64\Release`; the top folder's two were left | **cannot be checked now**: the worktree it happened in is gone. It agrees with what this file saw at 11:20 (the top folder's two present, no `GRIDE.exe`). The main working copy's folders hold all of them today, built from `main` |
| "no Windows program linked" | **not exact**: later in the same row it says the readers were "compiled into a small console program", and this file says "linked". What was not linked is anything by GRIDE's own `link.exe` - corrected |
| The readers were given "gride-dbg 1.4's lines" | **left out**: those lines were written from gride-dbg's source and WP1.4's sessions, not taken from a run (this file, "What was run") - added |
| (nothing) | **left out**: F6 has no check beyond the compile - added |
| Still to run: `stop-reasons.ps1 -Outlooks Black,Grey,White` | **left out**: the check by hand in White (choose `main` at the C6747 throw's stop, see `r = 8`), which is F1's only window check and is in no script - added |

The head of `stop-reasons.ps1` is accurate and is not changed. This file's own heading still says "seven window
cases still owed" and "one commit": that was true of `318af0d` on the day and is left as written.

### Notes (nothing changed for them)

- N1 stands, and is real: gride-dbg reads `.frame`'s number as hex (`main.cpp:2048`) and the outlooks send
  decimal, so a frame chosen at depth 10 or more is another frame. Real cdb is right as sent (its preamble has
  `n 10`), so it is gride-dbg's to change, not the outlooks'. A fault's own placing is far below 10.
- N10. The end is blamed on the last fatal fault seen (`faultSeen`, White's `endedBy`), and every gdb signal is
  taken as fatal. sim6747 and vm6747 do end the program after any signal, so it is true here. A real gdb whose
  program takes a signal and runs on (SIGINT) would be told "ended by its SIGINT ... exit code 0". gdb is the
  Linux machines' debugger in `toolchain.json`; for whoever takes this code there.
- N11. `ToEntry`'s step over at main's entry (Black, Grey; White's `runToEntry`) is not kept from a fault stop
  as the other added steps are. It needs a fault at main's first instruction: not reachable by a program's own
  code.
- N7 stands: `First` is `main\.cpp:23` and `main\.cpp:17`, which a pane that lists the breakpoint could match
  before the stop. It can fail a case that should pass, never the reverse; `main\.cpp:23 in main` is what every
  outlook's stop says. Not changed: the script has never run, and its first run should be of the text reviewed.

### Corrections made (this commit)

| File | Change |
|------|--------|
| `docs\GRIDE_Design_and_Development.html` | the row: "no Windows program linked" said exactly; gride-dbg's lines were from its source; F6 unchecked; White's check by hand owed; the final review |
| this file | this section |

No source file, and not the test script.

### Still only checkable by running the windows

1. `stop-reasons.ps1 -Outlooks Black,Grey,White`: twelve cases, none seen since `f8043e6`, seven never seen.
2. White, by hand, at `c6x-throw`'s stop: choose `main` in the stack, see `r = 8` (F1).
3. F6 (Black): Step Into a call with no source that faults before it returns - the fault is the stop, and the
   end names it. No project of the test does this.
4. The drawing: the red disc, the tinted line (Black, White), White's red bar, the status bar's sentence.
5. gride-dbg's lines themselves in a live session, which this package's readers have only ever met as written
   from its source and from WP1.4's record - the test's two Windows cases are that check.
