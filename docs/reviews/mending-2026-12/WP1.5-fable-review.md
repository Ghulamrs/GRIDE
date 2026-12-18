# WP1.5 - sim6747 1.13, vm6747 1.8, interrupts and faults under the debugger: approval review

- Reviewer: Fable 5.2, 2026-12-16. Independent of the session that made the package.
- Reviewed: branch `fix/sim6747-debug-stops`, commit 12eab83, `git diff ab89edf 12eab83` only (ab89edf is WP1.2, approved).
- Against: `docs\reviews\full-audit-2026-12-16\2-debug-targets.md` findings 2 and 3, and `mending-plan.md` rows D2, D3 and WP1.5.
- Scratch folder (not in the repository): `%TEMP%\wp15-review`. Nothing was committed.

## Verdict: CHANGES REQUIRED

The fault half (D3) is good: every documented signal stops where it should, with the stack and the locals, and the
exit statuses are as written. The interrupt half (D2) mends the audit's own reproducer and handles nested interrupts
and an assembly routine well, but the way an interrupt's frame is taken off the stack is wrong in two cases that
ordinary programs reach, and in the first of them `next` runs away exactly as finding 2 describes. Two smaller
things should be mended in the same pass: a wrong reason text, and `continue` under `--debug` now four times slower.

| Item | Verdict |
|---|---|
| D2, interrupts (shell, both machines) | CHANGES REQUIRED (R1, R2) |
| D3, faults, the machine and shell half | APPROVED WITH NOTES (R3; notes 1-5) |
| Versions and MANIFEST | APPROVED |
| The vm6747 copy | APPROVED (the copies are identical; R1-R4 apply to both, being the shared shell) |
| Speed of a debug run | CHANGES REQUIRED (R4) |
| The tests | APPROVED WITH NOTES (notes 6, 7; a session for R1 and R2 is wanted) |
| The documented stop lines and the design-log row | APPROVED WITH NOTES (notes 1-5) |

## How it was checked

- sim6747 and vm6747 were rebuilt from 12eab83 (MSBuild, each project alone, `-t:Rebuild`), copied to the worktree's
  `GRIDEd\x64\Release`, and used throughout ("new"): they answer 1.13 and 1.8. "Old" is sim6747 1.11 and vm6747 1.7
  from `D:\gra\My Documents\GRIDE3\GRIDEd\x64\Release`, run only.
- `toolchain\TI\SIM6747\tests\debug.ps1`: 12 of 12 with the new tools. With the old ones the ten new sessions differ
  and `timer-read` passes, as the design log says.
- `toolchain\TI\RTS6x\tests\c6747.ps1`: 38 of 38.
- `common\compile\tests\run-examples.ps1`, 112 examples: 112 built, 0 failed, 110 programs end with exit 0 and the two C6747 builds of `compilerpp` with 2 (its usage, no file given - the same output and status under sim6747 1.11). The comparison with Black's own builds did not happen here ("112 Black has no program for": this worktree holds none), so the design log's "every program printing what Black's own build prints" is not confirmed by this run.
- Shared copies: `Debug.cpp`, `Debug.h`, `DebugVm.cpp` are byte-identical in `SIM6747\src` and `VM6747\src`
  (`cmp`); the added and removed lines of `Cpu.cpp`, `Cpu.h`, `Runtime.cpp` are the same in both trees (`diff` of the
  two diffs). All 49 files are CRLF in the working tree; `git diff --check` is clean.
- My own programs, each built as `debug.ps1` builds (c90 or cpp11 `-g`, asm6x, lnk6x with `rts6xd.lib`) and run on
  both machines, old and new: the audit's timer example at period 700 with 60 `next`s; a loop whose helper the
  routine also calls; two nested interrupts, the outer routine written in assembly with no `X$body`; a fault inside
  a routine; no vector table; SWE, SWBP, IDLE, an undefined word, a bad load, an unaligned load, `assert`, a double
  `free`, an exhausted heap; a build without `-g`; and a 60-command session with no interrupts (breakpoints, `next`,
  `step`, `finish`, `backtrace`, `frame N`, `info locals`, `print`, `set var`) compared old against new.

## What is right

- **The audit's reproducer for D2.** `examples\projects\c6747-timer` with `PERIOD` 700, `break main.c:53`, `run`,
  `delete`, sixty `next`s: all sixty stop in main, lines 53 to 56, through seven ticks, and `backtrace` is
  `main`, `Startup::run`, `__rts6x_start`. Old: after thirty stops a `next` runs to the end of the program.
- **Nested interrupts, and a routine in assembly.** Interrupt 4 goes to an assembly `isr4` (no `X$body` pair) that
  saves IRP and CSR, sets GIE and raises interrupt 5, whose routine is c90's. In the inner routine `backtrace` reads
  `#0 timer_isr () at main.c:16`, `#1 <interrupt>`, `#2 0x... in isr4 ()`, `#3 <interrupt>`,
  `#4 0x... in spin () at main.c:27`, `#5 ... main`; `frame 4` and `info locals` give spin's `k` and `s`; `finish`
  stops in `isr4`, a second `finish` in `spin` at the interrupted packet, and the stack is then clean. A breakpoint
  on `isr4` stops during a `finish` in main ("only a breakpoint stops in it"). The same on vm6747.
- **An interrupt at a function's first packet** is not pushed twice (`track`'s `fromInterrupt`); read, and met in the
  runs above without a doubled frame.
- **NMI and `B NRP`**: neither machine takes an NMI (`takeInterrupt` looks at bits 4 to 15 only), so there is no NRP
  return to track. Nothing to do.
- **D3, every documented case**, new tools (old: the session ends with `exited with code 0106` or `0206`):

  | Case | sim6747 1.13 | vm6747 1.8 |
  |---|---|---|
  | store through null | SIGSEGV, `a 4-byte store at 0x00000000, where the C6747 has no memory`, `0x... in put () at main.c:8` | SIGSEGV, `memory access at 0 is through a null pointer` |
  | load at 16 (assembly) | SIGSEGV, `a 4-byte load at 0x00000010, ...`, frame shown `#1 ... main () at main.c:7` | SIGSEGV |
  | call to 0x40 | SIGSEGV, `an instruction fetched where the C6747 has no memory`, `#0 0x00000040 in ?? ()`, `#1 main` | SIGSEGV, `a branch below the text base` |
  | interrupt with ISTP not set | SIGSEGV, `interrupt 4 with no vector table: ...` | SIGSEGV (note 4) |
  | undefined word | SIGILL, `an undefined instruction word` | SIGSEGV, `no instruction here` (vm6747 has no word to decode) |
  | SWE / SWBP 3 / IDLE, interrupts off | SIGTRAP, each | SIGTRAP, each |
  | unaligned LDW | runs (the C6747 allows it) | SIGBUS, `a 4-byte access at 33554341 is not aligned` |
  | `abort()` | SIGABRT, `abort() was called`, `#1 ... checked () at main.c:10` | SIGABRT, the same words |
  | uncaught `throw` | SIGABRT, `std::terminate was called`, `#5 ... _ZL5parsei () at main.cpp:9` | SIGABRT, `std::terminate was called: an exception was not caught` |
  | `assert` | SIGABRT, `the run-time ended the program as abort does`, `#2 ... chk () at main.c:3` | SIGABRT, `an assertion failed` |
  | double `free`, heap exhausted | (RTS6x's own heap; not a stop) | SIGABRT, `free of a block already freed`, `the heap is exhausted` |
  | fault inside the routine | SIGSEGV, `#0 timer_isr`, `#1 <interrupt>`, `#2 ... main () at main.c:53` | the same |

  SWENR could not be assembled by asm6x ("not an instruction this assembler knows"); it shares SWE's line of
  `C6xExec.cpp`, read only.
- **Going on from a stop** (`continue`, `next`, `step`, `finish`, each tried): an empty line,
  `Program terminated with signal SIGSEGV, Segmentation fault.`, `The program no longer exists.`; afterwards
  `backtrace` says `No stack.`. **Exit statuses**: 70 for the faults and 134 for the SIGABRT stops, whether the
  session ends at the stop (end of input, or `quit`) or after a `continue`.
- **The stderr line**: `sim6747: at 0xc1110ae0, cycle 159489: a 4-byte store at 0x00000000, where the C6747 has no
  memory (main.c:8)` under `--run` and under `--debug`; old: `(put+96)`. Without `-g` it is still `(put+96)`.
- **Plain `--run`**: the output and exit status of all the programs above are the same old and new, but for the
  stderr texts of note 3. `--run` of a 30-million-packet program takes the same time (5.6 s old, 5.5 s new).
- **No regression without interrupts**: the 60-command session gives the same output old and new on both machines,
  but for outer frames' locals while frame 0 stands on a function's first packet, which were wrong and are now
  right (old `local = -1055840576`, `buf = ""`, `here = 8`; new `local = 8`, `buf = "abc"`, `here = 6`, the true
  values). That mend is in `Debug.cpp`'s comment on `addressOf` and deserves a clause in the design log.

## Changes required

### R1. An interrupt taken on the packet a call returns to leaves its frame on the stack: `next` runs away, `backtrace` keeps a false `<interrupt>`

- **Saw (sim6747 1.13, and vm6747 1.8).** The program below (`shared`), `PERIOD` 3209:

  ```
  break main.c:45 / run / delete / next (300 times)
  ```
  stops at 45, 46, 43, 44, 45, 46, 43, 44 - and the next `next` prints `done 40 74` and stops in
  `Startup.cpp:43`: 72 turns of the loop ran under one `next`. Of twenty periods tried (2903 ... 3347) eight ran
  away (2927, 2939, 3023, 3067, 3137, 3163, 3187, 3209). vm6747 1.8 runs away at `PERIOD` 3000 on the 27th turn.
  And, same image:

  ```
  break main.c:45 / run / delete / next (7 times) / break timer_isr / continue / bt 4 / delete / finish / bt 4
  ```
  ```
  Run till exit from #0  timer_isr () at main.c:29
  0xc110e7ea in main () at main.c:44
  44	        sum += helper(seen);
  #0  main () at main.c:44
  #1  <interrupt>
  #2  0xc110e7ea in main () at main.c:44
  ```
  The `<interrupt>` row stays through every later stop in main.
- **Why.** `0xc110e7ea` is `L$main$ret8`, the packet `helper` returns to; an interrupt that becomes due in the
  five delay slots of a `B B3` is taken exactly there, with B3 still equal to it. So IRP == B3, and the routine's
  own frame (pushed at `timer_isr`'s entry with `returnPc` = B3, the "vector-entered" frame) has the same
  `returnPc` as the interrupt frame under it. `track()` (`Debug.cpp:~175`) searches from the top for
  `returnPc == pc`, finds the routine's frame first, cuts the stack there and leaves the interrupt frame, with
  `fromInterrupt` false. From then on `interruptsOnStack() > interrupts0`, so a `next`, `step` or `finish` in
  progress "runs through the interrupt" for ever. Any return, in the program or in the run-time, is such a place;
  the committed `interrupt-step` session misses it only because its interrupts fall in main's own loop.
- **Fix.** Do what row D2 planned: let the machine say when the routine returns (`B IRP` landing), and pop the
  interrupt frame, and all above it, on that event and on nothing else. Short of that, `track()` must never pop a
  vector-entered frame by its `returnPc` (`vectorEntered(k)` is already there to ask) - but that leaves R2.

### R2. The interrupt frame is popped when the PC merely passes IRP inside the routine: a `step` stops in the routine

- **Saw (sim6747 1.13).** `shared`, `PERIOD` 3000: `break main.c:44`, `run`, `delete`, then `step` 700 times. Eleven
  times the session walks out of `helper` into the routine:

  ```
  19	    for (k = 0; k < 6; k++)
  21	    return s;
  timer_isr () at main.c:32
  32	    work = helper(ticks);
  33	    if (++ticks == TICKS) TCR = 0;
  timer_isr () at main.c:26
  26	    return a + 1;
  helper () at main.c:19
  ```
  The lines of `helper` just before are the routine's call of it, not main's, shown with main as its caller.
  `Debug.cpp`'s header says "an interrupt taken during a next, a step or a finish is run through".
- **Why.** The interrupt came while main's `helper` was at packet P. The routine calls `helper` too; when that
  call reaches P, `track()` sees `pc == returnPc` of the interrupt frame and pops it and everything above, though
  no `B IRP` has run. Any function both the program and a routine call does it: a helper, `memcpy`, a divide.
- **Fix.** The same as R1's: pop on the machine's word that the routine returned, not on an address.

  The program (`vectors.asm` as in `tests\interrupt-step`):

  ```c
  #include <stdio.h>
  #include <c6x.h>
  #define REG(address)  (*(volatile unsigned *)(address))
  #define TIMER0        0x01C20000u
  #define TIM12         REG(TIMER0 + 0x10)
  #define PRD12         REG(TIMER0 + 0x18)
  #define TCR           REG(TIMER0 + 0x20)
  #define TGCR          REG(TIMER0 + 0x24)
  #define INTCTLSTAT    REG(TIMER0 + 0x44)
  #define PERIOD  3209
  #define TICKS   40
  volatile int ticks;
  volatile int work;
  extern void vectors(void);

  int helper(int a)
  {
      int k, s = 0;
      for (k = 0; k < 6; k++)
          s += a * k + work;
      return s;
  }

  int leaf(int a)
  {
      return a + 1;
  }

  interrupt void timer_isr(void)
  {
      INTCTLSTAT = 3;
      work = helper(ticks);
      if (++ticks == TICKS) TCR = 0;
  }

  int main(void)
  {
      int seen = 0, sum = 0;
      printf("start\n");
      TCR = 0; TGCR = 0; TIM12 = 0; TGCR = 0x05; PRD12 = PERIOD - 1; INTCTLSTAT = 1;
      ISTP = (unsigned)vectors; ICR = 0xFFF0; IER |= 0x12; CSR |= 1;
      TCR = 0x80;
      while (ticks < TICKS) {
          sum += helper(seen);
          sum = leaf(sum);
          seen++;
      }
      printf("done %d %d\n", ticks, seen);
      return 0;
  }
  ```
  A session of it (300 `next`s at 3209; the `step`s at 3000) belongs in `tests\`, on both machines.

### R3. `abort()` under any function with "terminate" in its name is reported as std::terminate

- **Saw.** `static void terminate_link(int why) { if (why) abort(); }` called from main:
  `Program received signal SIGABRT, Aborted: std::terminate was called.` It was `abort()`.
- **Where.** `Debug.cpp`, `go()`: `functionName(f.entry).find("terminate") != npos` over every frame.
- **Fix.** Ask for the run-time's own names (`_ZSt9terminatev`, `_ZN5rts6x8Handlers9terminateEv`), as
  `runtimeFunction` does by prefix. WP1.6 shows this text to the user.

### R4. A run under `--debug` is four times slower than it was

- **Saw.** `tests\unaligned`'s image (30 million packets), `run` to the end, twice each: sim6747 1.11 `--debug`
  8.5 s and 9.2 s; 1.13 `--debug` 34.2 s and 35.6 s; plain `--run` 5.6 s both. In `debug.ps1` that session took
  56.4 s in one of my runs, against the script's limit of 60: it will fail on a busy machine.
- **Where.** `go()` now computes `level()` on every packet in every mode, `continue` too: `bodyOfWrapper` for each
  frame, two `functionAt` and two strings each; besides `interruptsOnStack()` and `faulted()` with its two strings.
- **Fix.** Keep the level and the count of interrupt frames as the frames are pushed and popped (or decide
  wrapper-and-body once, at the push), and do not compute a depth for `continue`.

## Notes

1. **The stop is three lines where there is no source line**, not four: a program without `-g` gives the empty
   line, the `Program received signal` line and `0xc11079a0 in put ()`. The design log says "four lines". WP1.6
   should not wait for the fourth.
2. **The frame line has two shapes**, and WP1.6 must read both: `0x... in put () at main.c:8` (or without the
   address) for frame 0, and `#1  0x... in main () at main.c:13` when the frame shown is an outer one. That is
   documented in both places and is what the tools print. The same for an assembly function of the program's own
   with no lines: a fault in `f` shows `#1 ... main () at main.c:7`, which the rule as written covers.
3. **Plain `--run` changed in three stderr texts**, none in a test or a current document: a PC where there is no
   memory now says `an instruction fetched where the C6747 has no memory` (was `no instruction at this address
   (an odd address, or one inside a 32-bit word)`); the two that had no place now have one - `sim6747: at
   0xc11114c4, cycle 154991: IDLE with interrupts off ... (f+4)` (was `sim6747: IDLE with interrupts off ...`), and
   the like for `interrupt 4 with no vector table`. All three are better; the design log mentions only the
   label-to-line change.
4. **vm6747, an interrupt whose vector has no instruction**: the stop is right (SIGSEGV), but `backtrace` shows
   `#0 main () at main.c:53`, `#1 <interrupt>`, `#2 0x... in main ()` - the interrupt was counted before the fault.
   sim6747 shows main alone. Small.
5. **vm6747 under `--debug` writes no fault line on stderr** (1.7 wrote `vm6747: fault at ...` and the registers);
   the reason is in the `Program received signal` line only. sim6747 writes its stderr line in both modes. And
   vm6747's heap faults end a plain run with 70 but a debug session with 134 (SIGABRT), where the header says the
   session's status "is the run's". Either is defensible; the design log should say it, since WP1.6 reads it.
6. **Until WP1.6, the outlooks see no end of session after a fault**: `GdbDebugger.h:120`, Grey's
   `Debugger.h:347` and White's `debugger.cpp:757` end on `exited with ...` / `exited normally`, and 1.13 prints
   `Program terminated with signal ...` and `The program no longer exists.` instead. WP1.6 must take those as the
   end. No Setup should be made between the two packages (the design log says none was).
7. **`debug.ps1` compares stdout only.** The exit statuses (70, 134) and the stderr line with `main.c:8`, both
   documented, are checked by no session; I checked them by hand. A line for each in the script would hold them.
8. **Seen on the way, older than this package** (1.11 does the same), for the debug-information package: inside an
   interrupt routine `info locals` says "No symbol table info available." and `print mine` "No symbol" (the
   variables are tagged under `timer_isr`, the code is under `timer_isr$body`); a `volatile int` global does not
   print; the routine's wrapper carries the line of the function before it (`timer_isr () at main.c:26`). And
   RTS6x's `free` of a block twice hangs sim6747 (`--run`, old and new).

## Addendum, 2026-12-16: the corrections, made by the reviewer at the coordinator's word

One commit on top of 12eab83, on the same branch; the versions stay sim6747 1.13 and vm6747 1.8, of which no
Setup was made. With it the verdict on every row above is **APPROVED** (the notes that are facts of the output
are now written where WP1.6 will read them; note 8 stays a note).

### What was changed

- **R1 and R2 - the machine says when a routine returns.** A new `Machine::interruptReturned()` beside
  `interruptTaken` (`Debug.h`): the last `step()` landed a `B IRP` (or `B NRP`). sim6747's CPU marks such a branch
  (`C6xCpu.h` `Branch::iret`, set in `C6xExec.cpp`) and counts it where branches land (`C6xCpu.cpp`, the two places
  of `C6xLoop.cpp`); vm6747's CPU does the same (`Cpu.h`, `Cpu.cpp`, the same edit in both trees); `C6xMachine`
  and `VmMachine` compare the count around a step. In the shell (`Debug.cpp`), `go()` calls `popInterrupt()` on that
  word: the innermost interrupt frame goes with all above it, `entryPos_` is put back, and the packet landed on is
  not tracked again (it was, before the interrupt). `track()` no longer pops an interrupt frame by address at all:
  it looks only at the frames above the innermost interrupt, and never at a frame entered from the vector. A
  routine that leaves otherwise than by `B IRP` keeps its frame; the header says so.
- **R3.** "std::terminate was called" only with `_ZSt9terminatev`, `_ZN5rts6x8Handlers9terminateEv` or
  `__cxa_call_terminate` on the stack.
- **R4.** A frame says once, when it is pushed, whether it is an `X$body` on its wrapper and whether it was entered
  from a vector (`Frame::body`, `Frame::vector`, in `pushFunction`); `level()` and `stack()` read the two flags, and
  `bodyOfWrapper` and `vectorEntered` are gone. `go()` works out the place and the level only for `next`, `step`
  and `finish`. No behaviour changed by it.
- **Note 4, mended**: vm6747 counts an interrupt once its vector has been found, so one with no instruction at its
  vector stops with main alone in the backtrace.
- **The documents.** `Debug.cpp`'s header and the design-log row now hold: how the interrupt frame is popped and
  why; the three-line stop where there is no source line; the two shapes of the frame line; the three changed
  `--run` stderr texts; vm6747 writing no stderr fault line under `--debug`, and its heap faults' 70 against 134;
  the missing vector on vm6747; the names that make "std::terminate was called"; the outer frames' locals; the
  speed of `continue`; and the counts of the tests (twelve new sessions, fourteen in all).
- **A session of its own**, `interrupt-return` and `interrupt-return-vm` (`tests\interrupt-return\main.c`,
  `vectors.asm`; described in `debug.ps1`): the reproducer of R1 and R2 with `leaf()` called inside `helper()`'s
  loop, so that returns are frequent, `PERIOD` 4001, 60 ticks. 120 `step`s through `helper` and `leaf`, 160
  `next`s, a breakpoint in the routine with `backtrace 3`, `finish`, `backtrace 1`, `continue`.

### What was checked after

- Both projects built alone (MSBuild, no warnings shown), copied to `GRIDEd\x64\Release`.
- `debug.ps1`: **14 of 14**. The twelve sessions of 12eab83 pass with their expected files untouched. With
  12eab83's own tools (built from `git archive 12eab83` in the scratch folder) the two new sessions differ and
  `interrupt-step` passes: there the steps stop twice in the routine (`timer_isr () at main.c:47`) on both machines,
  and a `next` then runs the program to its end on both (77 and 76 commands answered "The program is not being
  run."). With sim6747 1.11 and vm6747 1.7 they differ too.
- `c6747.ps1`: **38 of 38**.
- R1's scan again, the review's `shared` program, 300 `next`s, periods 2903, 2927, 2939, 3000, 3023, 3067, 3137,
  3163, 3187, 3209, on both machines: in every one the stops at line 46 equal the turns the program counts (63 to
  74), and no stop is anywhere but lines 43 to 46. Before: eight of them ran away on sim6747.
- R1's second symptom, period 3209, `finish` from the routine: `#0  main () at main.c:44`, then `Startup::run` -
  no `<interrupt>`.
- R2, period 3000, 700 `step`s, both machines: no stop in `timer_isr` (before: eleven on sim6747).
- Nested interrupts with the assembly `isr4`, both machines: `backtrace`, `frame`, `info locals`, the two
  `finish`es and the breakpoint during `finish` as before the change.
- R3: `terminate_link()` calling `abort()` now says `abort() was called.`; `uncaught` still says `std::terminate
  was called.` (its session passes).
- R4, the same image and command as in R4 above, two runs each: sim6747 1.11 `--debug` 7.7 s and 7.1 s; 12eab83
  34.2 s and 35.6 s (measured before); now **5.7 s and 6.1 s**; plain `--run` 4.6 s (1.11: 4.9 s). `unaligned` in
  `debug.ps1`: 7.5 s (56.4 s and 33.0 s before).
- vm6747 with no vector table: `#0  main () at main.c:53` alone; without `--debug` the same stderr text and status
  70 as 1.7. A fault inside a routine still shows `#1  <interrupt>`.
- The 60-command session without interrupts: the same output as 12eab83's on both machines.
- The examples, since the change touches the machines' own code (a flag on a branch, a count where it lands):
  112 built, 0 failed, and each program ends with the status it had in my run on 12eab83 (110 with 0, the two C6747 builds of `compilerpp` with 2). This worktree holds no builds of Black's, so the outputs were not compared here; the coordinator's run on 12eab83 had all 112 the same as Black's.
- `Debug.cpp`, `Debug.h`, `DebugVm.cpp` byte-identical in the two trees (`cmp`); the edits of `Cpu.cpp` and `Cpu.h`
  the same in both; every changed file CRLF in the working tree (`git ls-files --eol`), none mixed;
  `git diff --check` clean.
