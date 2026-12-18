# Audit 2 - debug support (4(ii) "Active/Authentic") and the two targets

GRIDE3 at 4cbb33c (Setup 1.10.35). gride-dbg 1.3, sim6747 1.10, vm6747 1.7, c90 1.18, cpp11 2.3, RTS6x 1.11, grt 1.2.

How it was checked
- **Read**: `toolchain\Windows\DBG\src\main.cpp` (all), `toolchain\TI\SIM6747\src\Debug.cpp`, `Debug.h`, `DebugC6x.cpp`,
  `Devices.h`, `C6xCpu.cpp`, `C6xMem.h`; Black's `Services\Debugger.h`, `GdbDebugger.h`, `UI\MainForm.Build.cpp`,
  `UI\Panes\DebugPanes.h`; Grey's `Debug\Debugger.h` by grep (same engine text as Black's); `toolchain.json` sessions.
- **Live, command line**: projects built with `gride-plan -build` in a temp folder (c-bank, c6747-timer, and seven
  small programs of my own, t1..t7), then driven through `gride-dbg prog.exe < commands`,
  `sim6747 --run --debug x.out < commands`, `vm6747 --debug main.s < commands`.
- **Live, in Black**: a private copy of `GRIDEd\x64\Release` (without .pdb/.ilk) with a portable `settings.json`
  beside it, so `%APPDATA%\GRIDE\settings.json` was never opened for writing (SHA-1 the same before and after:
  f8f261f2...). Driven by UI Automation (toolbar buttons, menu items), posted WM_CHAR/WM_KEYDOWN to the input line,
  and PrintWindow screen copies. No mouse, no SendKeys. Only my own PIDs were touched; another auditor's GRIDE
  (PID 30084) ran throughout and was left alone.
- Nothing in the repository was edited, built or committed (`git status` clean at the end).

Paths below are under `D:\gra\My Documents\GRIDE3\`.

---

## Findings, most severe first

### 1. broken - C6747: looking at the program under the debugger can lose a write to the timer; the shipped example then hangs
- **Saw (live, CLI and Black).** `examples\projects\c6747-timer`, breakpoint on line 53 (`while (seen < TICKS)`, two
  lines after `TCR = 0x80`). CLI: `break main.c:53`, `run`, `info locals`, `delete`, `continue` - the program never
  prints a tick and never ends (killed after 25 s). The same commands without `info locals` print ten ticks and
  exit. In Black the locals, registers and 256 bytes of memory are read at every stop (logged stream: `info args`,
  `info locals`, `print &(seen)`, `backtrace`, `info registers`, `x/256xb 0x11800000`), so with that one
  breakpoint the timer never interrupts: 105 Step Overs and 27 Continues, `seen` stayed 0, the breakpoint in
  `timer_isr` was never reached.
- **Where.** `toolchain\TI\SIM6747\src\C6xCpu.cpp:306-321` `flushStores()` writes every store still in flight
  straight into plain memory. The normal path (`C6xCpu.cpp:157-163`) sends a word store at a Timer0 / INTC address
  to `dev_.write()` instead; `flushStores` has no such branch (and skips `codeWritten`). It is called by every
  debugger memory read and write: `DebugC6x.cpp:169`, `:178`.
- **Fix.** Give `flushStores` the same device (and code-written) routing as `cycleEnd`, or let the debugger read
  through a view that overlays pending stores without committing them. Add a debug-session test: stop right after a
  device store, read memory, continue, expect the interrupt.

### 2. broken - C6747: a step over or into runs away, and the call stack is wrong, once an interrupt is taken
- **Saw (live, CLI).** Timer example with the period cut to 700 cycles, breakpoints deleted after the first stop:
  the 32nd `next` in main's loop never came back - all 40 ticks ran and the next stop was in
  `Startup.cpp:43` after main returned. With breakpoints kept: `next` stops inside the ISR, then `next` from
  `printf` at line 56 descends into the runtime (`OutputSink`, `Formatter::run`), and `backtrace` shows 20 frames
  with `Formatter::run` five times, `printf` twice and `main` twice. In the unmodified example, inside the ISR:
  `#0 timer_isr () main.c:33 / #1 0xc110e858 in timer_isr () / #2 main () main.c:50` - main was really in its loop
  at 53-54; `finish` from the ISR stops at `0xc110e858 in timer_isr ()`, not in main; afterwards main shows as
  `#0 main:54, #1 main:50`.
- **Where.** `toolchain\TI\SIM6747\src\Debug.cpp:121-128` `track()`: the stack is a shadow list, pushed when the PC
  reaches a function's entry with B3 as its return, popped when the PC reaches that return. An interrupt enters
  `timer_isr` (and `timer_isr$body`) with a B3 that belongs to main, and returns through IRP, which no frame
  names - so the frames are never popped. `go()` (`Debug.cpp:~185-215`) compares depths, so `next` (depth <=
  depth0) can no longer stop in the interrupted function. vm6747 runs the same shell (Debug.h: "this file,
  copied").
- **Fix.** The machine must tell the shell when an interrupt is taken and returned (push a frame whose return is
  IRP, pop it on `B IRP`/`B NRP`), or the shell must unwind from A15/B15 and the frame layout instead of
  tracking. `next`/`finish` should ignore frames pushed by an interrupt.

### 3. broken - C6747: a fault does not stop the debugger; Black says "the program ran to the end and returned 70"
- **Saw (live, CLI and Black).** A store through a null pointer, a call to a bad address, `abort()`, an uncaught
  C++ exception: `sim6747 --run --debug` answers `[Inferior 1 (process 1) exited with code 106]` (octal 70; 206 for
  abort) and the session is over - no stop at the line, no stack, no locals. The reason goes to stderr
  (`sim6747: at 0xc110e2ac, cycle 160365: a 4-byte store at 0x00000000, where the C6747 has no memory
  (L$main$blk$b1+34)`) and names a label, not file:line. In Black's Debug pane (t6, breakpoint at 12, Continue):
  `stopped at main.c:12 in main` / `the program ran to the end and returned 70` - the stderr line is not shown at
  all.
- **Where.** `Debug.cpp:172` `exited()`; the fault path of `C6xCpu` ends the run. Black
  `GRIDEd\GRIDE\src\Services\GdbDebugger.h:1578` (same in Grey `GRIDE 2.0\src\Debug\Debugger.h:1776`).
- **Fix.** On a CPU fault or abort under `--debug`, stop like gdb's `Program received signal ...` at the faulting
  packet with the stack intact, and have the outlooks show that reason and the stderr text.

### 4. wrong - Windows: Continue (or a step) after an unhandled C++ exception runs the code after the `throw`; the program then "returns 0"
- **Saw (live, CLI).** t2 (`if (y == 5) risky(99);`, risky throws `std::runtime_error`, nothing catches it).
  Outside the debugger: "terminate called after throwing ... what(): too big", exit 3. Under gride-dbg: `g` stops
  with `C++ EH exception - code e06d7363 (!!! second chance !!!)` at `KernelBase!RaiseException+0x8a`; a second `g`
  hits a breakpoint on line 35 (`return n + 1;`, the statement after the throw) with `n = 99`, and the next `g`
  ends with `Exit process ... code 0`. The terminate message never appears.
- **Where.** `toolchain\Windows\DBG\src\main.cpp:738` `resume()` always continues with `DBG_CONTINUE`; after a
  second-chance event (`main.cpp:716-727`) that marks the exception handled, so `RaiseException` returns.
- **Fix.** After a second-chance stop continue with `DBG_EXCEPTION_NOT_HANDLED` (the process then dies as it does
  outside), or refuse to continue; for a C++ throw, report the thrown type and `what()`.

### 5. wrong - Black (and Grey, same code): a crash is shown as an ordinary stop; an unhandled C++ exception as "the debugger stopped answering"
- **Saw (live, Black).** t5, null store on line 17: Debug pane `stopped at main.c:17 in main`, status bar
  `main.c:17 in main` - nothing says "access violation". Continue and Step Over each give the same line again,
  for ever. t2, Step Over on line 71 (the uncaught throw): `stopped at main.c:71 in main` / `the debugger stopped
  answering` / status "Debugging ended".
- **Where.** `GdbDebugger.h:1566-1586` `Announce` knows only "breakpoint" or "step"; `ReadCdbStop`
  (`GdbDebugger.h:152-`) reads only the place. gride-dbg does print the reason
  (`Access violation - code c0000005 (!!! second chance !!!)`); the outlook drops it.
- **Fix.** Read the `(pid.tid): <name> - code ... (second chance)` line into the stop and show it in the Debug pane,
  the status bar and a marker on the line; treat a no-source crash stop as a crash, not as silence.

### 6. wrong - both targets: a stop at a one-line function shows its parameters and `this` before they are stored
- **Saw (live, CLI and Black).** `static inline int twice(int v) { return v * 2; }` called with 9: Step Into stops
  at `twice+0x0`; Black's Locals shows `v = 0`. Breakpoint on `double area() const { return w * h; }`: Black's
  Locals shows `this = 0x00000000'00000000`; `?? this->w` is "memory not readable". The next step leaves the
  function, so the true value is never seen. On the C6747 the same breakpoint gives `this = 0xc1124bec`,
  `*this = {id = 335807488, w = 4.5e-217}` (garbage); the step into `twice` is right there (`v = 9`).
- **Where.** `main.cpp:602-627` `resolve()` and `:920` `Stop::Entry`: the body's address is used only "where the
  compiler wrote it" - cpp11 writes one line record for a one-line function, at its entry. sim6747:
  `DebugC6x.cpp` `addressOfLine` takes the first row of the line.
- **Fix.** cpp11 (and c90) should emit a second line row after the prologue (or mark prologue end); failing that
  the debuggers should run the prologue (to the instruction after the parameter stores) before stopping.

### 7. wrong - Windows: at -O1/-O2 the locals of cpp11 code are read from stack slots the variables are not in
- **Saw (live, CLI).** t2 built `cpp11 -g -O2` (and `-O1`), masm, link /DEBUG. In `biggest<int>`:
  `i = 13446936384`, `v = 0x3ff00000'00000000 {memory not readable}`, `best = 151` (-O2); `i = 21487417600`
  (-O1). In main after the calls: `t = 0`, `big = 0` while the program later prints 18 and 8. No "optimised away"
  mark. Breakpoints on `twice` (line 22) and inside `swapInts` are accepted and listed but never hit at -O2 (both
  are inlined) - nothing says so. Line breakpoints and stepping in main still follow the source.
- **Where.** The CodeView cpp11 writes gives a frame-relative place for a variable it keeps in a register (the
  writer was not located; seen through `dv /V`). `main.cpp:1379` also prints any register variable as a signed
  integer whatever its type.
- **Reach.** A Release build cannot be debugged at all (see 12); this is a Debug configuration with Optimization
  set to -O1/-O2 in Compiler Options. c90 on Windows is safe: its -O1/-O2 keeps every local in memory (read in the
  generated .s; t1 at -O2 showed every local of `sum` and `main` right, live).
- **Fix.** Emit S_REGISTER / range records for register variables, or no record (so the debugger says "optimised
  away"); warn when a breakpoint's line has only inlined code.

### 8. broken - Break All does nothing on either target
- **Saw (live, Black).** Program spinning in a 2-billion loop under gride-dbg, Break All pressed: Debug pane
  `a program running under gride-dbg cannot be interrupted here - it stops at a breakpoint or at its end`. The
  toolbar button, the menu item and Ctrl+Alt+Break are all enabled while running.
- **Where.** `GdbDebugger.h:1173`; Grey `Debugger.h:1414`. gride-dbg reads commands only between moves
  (`main.cpp` `readLine`; only `.input` is taken while running); sim6747's shell is the same.
- **Fix.** gride-dbg: a `.break` line taken by `hearGride` that calls `DebugBreakProcess`; sim6747/vm6747: poll
  stdin (or a signal) inside `go()`. Until then, disable the command.

### 9. broken - the Memory pane cannot show Windows memory
- **Saw (live, Black, read).** On Windows the pane opens at `0x11800000` (a C6747 address) and says
  `(no memory from gride-dbg)`. The address is parsed as 32 bits and `ReadMemory` takes a `UInt32`, while every
  address of an x64 program (stack `0x000000c9'fc1ffb20`, image `0x00007ff6'...`) is above 4 GB; a name or `&x`
  is not accepted.
- **Where.** `GRIDEd\GRIDE\src\UI\Panes\DebugPanes.h:516, 538-541`; `Services\Debugger.h` (`ReadMemory(UInt32,...)`),
  `GdbDebugger.h:1277`; Grey `UI\DebugPanes.h:486, 515`, `Debug\Debugger.h:131, 1518`.
- **Fix.** 64-bit addresses in the engine contract; accept an expression (ask the debugger for its address); start
  at the stack pointer or the first local.

### 10. wrong - C6747: a step that did not take the `if` shows the cursor on the last line of its body
- **Saw (live, CLI and Black).** Timer example, Step Over in the loop: 53, 54, **56** (`printf("tick ...")`), 53 ...
  while `seen` stays 0 and nothing is printed. t7 on the C6747: 9, 10, 11, **13**; the same source on Windows: 9,
  10, 11, **15** (the loop's closing brace) - right.
- **Where.** c90's tms6747 output: the back branch `B L$main$begin0` after `L$main$end1:` has no `.dwpsn` of its
  own (`obj\Debug\C6747\main.s`), so it keeps the body's last line.
- **Fix.** c90 (tms6747 backend) writes a `.dwpsn` at a loop's back edge and after an `if`'s end label, as its x64
  backend does with `.LINE`.

### 11. wrong - C6747: global and static variables do not exist for the debugger
- **Saw (live, CLI).** t1: `print counter`, `hidden`, `ratio`, `name`, `origin`, `table` - `No symbol "..." in
  current context` on sim6747 and vm6747; `print geo::depth` (cpp11) the same; in the timer example `ticks`, the
  one variable the example is about, cannot be printed or watched. Windows shows all of them.
- **Where.** c90 and cpp11 write `.dwtag` only for a function's parameters and locals
  (`obj\Debug\C6747\main.s`: `DW_TAG_subprogram`, `DW_TAG_variable ... DW_OP_breg15`); `Debug.h` has a `global`
  field and `symbol` name that nothing fills for file-scope variables.
- **Fix.** Emit `.dwtag DW_TAG_variable` with a symbol location for file-scope and static variables; the shell
  already resolves a symbol's address.

### 12. weak - optimised code: no debugging on the C6747 at all, none of a Release on either target
- **Saw (live, read).** `c90 -arch tms6747 -g -O1`: "-g with -O is not supported yet for tms6747 - a line position
  is written at -O0 alone"; cpp11 the same ("the C6000 scheduler does not carry a source position through its
  packets"). So a Debug configuration with -O1/-O2 does not build for the C6747. A Release build is refused by
  every outlook before a debugger starts: "release is built without -g - choose Build > Configuration > Debug,
  then F5" (`GdbDebugger.h:~876`). On the C6747 the code that ships (packets scheduled, -O1/-O2) can therefore only
  be run, never stepped or stopped in.
- **Where.** `toolchain\Compilers\Compiler-Ci\src\Driver.cpp:1021`, `C++Optimize\src\Driver.cpp:1365`.
- **Fix.** Carry a line through the scheduler (one row per packet is enough for breakpoints); allow an
  assembly-level session (address breakpoints, registers, disassembly) for a build with no lines.

### 13. wrong - Windows: a step over a `throw` that a caller catches does not stop in the handler
- **Saw (live, CLI).** t2, stopped in `risky(7)` on line 34, `p`: the catch block ran ("caught too big"), the
  program ran on to the next event (here the uncaught exception of line 71). Step Over on the `risky(7);` call line
  behaves the same (inferred from the same code path, `runTo` the return address that is never reached).
- **Where.** `main.cpp:807-834` `runTo`, `:893-950` `step` - first-chance exceptions are passed on and nothing
  watches for the unwind.
- **Fix.** On a first-chance C++ exception during a step, put a temporary breakpoint on the handler (or stop at
  first chance and say so).

### 14. wrong - Windows: Step Over a one-line loop single-steps it; long loops take minutes and can stop mid-loop
- **Saw (read, live).** `main.cpp:904`: a step is at most 5,000,000 trap-flag steps, then `Stop::Line` wherever it
  is. `for (i = 0; i < 3000000L; i++) g++;` on one line: the `p` ran its 5,000,000 steps
  and then stopped in the middle of the loop, still on line 16, with `i = 172413` of 3,000,000 - 4 min 35 s for one
  Step Over, and it would take about 17 more to leave the line. Nothing says the step gave up.
- **Fix.** For a line that jumps backwards inside itself, run to breakpoints on the line's exits instead of
  single-stepping.

### 15. weak - sim6747 as a debug target: what is and is not there
- **Modelled (read, live).** Timer64P0 and the interrupt controller (EVTFLAG/SET/CLR/MASK, combiner, INTMUX1-3),
  maskable interrupts 4-15 with IFR/IER/ISTP/IRP/GIE/PGIE, IDLE, cycle counts (`-c`, `-p`); time stands still while
  stopped (a stop does not let ticks pile up). The timer is clocked by CPU cycles, not the PLL's AUXCLK (said in
  `Devices.h` and the example's README).
- **Not modelled, silently (live).** Every other peripheral is plain memory: a write to UART2's THR is kept, LSR
  reads 0 (`UART2 THR written, LSR=0`) - a loop waiting for THRE spins for ever with no word; Timer64P1 never
  counts (`Timer1 TIM12=0 then 0`). Only Timer0's watchdog/chained modes say "not modelled". `Devices.h:28-30`,
  `C6xMem.h`.
- **Not modelled, said.** `SWE`/`SWENR` stop the run ("the exception machinery is not modelled",
  `C6xExec.cpp:593`); NMI and the EFR/IERR exception path do not exist; a bus error or bad PC ends the run (see 3).
- **Debugger view (live).** `x 0x01C20010` shows `00 00 00 00` for TIM12 while the timer counts: the debugger reads
  plain memory, not the device (`DebugC6x.cpp:166-174`). `info registers` and the Registers pane have A0-A31,
  B0-B31 and pc only - no CSR, IER, IFR, ISTP, IRP, NRP, AMR; `print $CSR` is "No symbol" (`Debug.cpp:40-42, 799`).
  `x/4xw` ignores the unit and format and prints bytes (`Debug.cpp:773`).
- **Other (live).** Integer divide by zero returns 32 and goes on. A stack overflow walks down through the heap
  (`.stack` sits directly above `.sysmem` in the written `ti-link.cmd`) and faults only at the bottom of RAM.
- **Fix.** Warn once per unmodelled peripheral block touched (the memory map already names the regions); route
  debugger reads of device addresses to the device (without side effects); add the control registers to the
  shell.

### 16. weak - C6747 call stack and values are rougher than Windows'
- **Saw (live).** C++ functions appear mangled in the stack and stop lines: `_ZL5twicei`,
  `_Z7biggestIiET_RKSt6vectorIS0_St9allocatorIS0_EE`, `_ZNK4Rect4areaEv`. `std::vector` and `std::string` show
  their members (`{items_ = 0xc0000008, size_ = 3, cap_ = 4, ...}`) where Windows shows `{3, 8, 5}` and `"hello"`.
  A reference parameter shows as a pointer. Black's Locals has an empty Type column on the C6747. Stepping out of
  `main` lands in `Startup.cpp:43` under the build machine's path `D:\gra\My Documents\GRIDE3\toolchain\TI\RTS6x\...`.
- **Fix.** Demangle in the shell (or the outlook); container views as gride-dbg has them; fill Type from `whatis`.

### 17. weak - expressions: Watch cannot compute on Windows, cannot compare on the C6747
- **Saw (live).** gride-dbg: `?? alice.balance + 1` and `* 2` are "Syntax error"; `sizeof`, casts - not known
  (names, `.`, `->`, `[]`, `*`, `&` only; `main.cpp:~1390-1560`). sim6747: `a+b`, `a*2` work; `a == 25` gives
  "There is no member named that"; `sizeof`, casts unknown. No conditional or data breakpoints, no hit counts, no
  thread list on either.
- **Fix.** One small C expression evaluator shared by both debuggers.

### 18. weak - Black: the Registers pane cuts 64-bit values; the "Disassembly" pane is not a disassembly
- **Saw (live).** Windows: every value reads `000000000000...` / `00007ff7adba...` - the columns are too narrow
  for 16 digits, and widening needs the mouse. No flags decoded, no XMM. Debug > Windows > Disassembly shows the
  compiler's `obj\Debug\Win\main.s` from its first line ("; Generated by cc1 ...") - no addresses, no current
  instruction, not what the CPU is running (`DebugPanes.h:570`).
- **Fix.** Wider columns (or group the digits); rename the pane "Generated assembly" or position it on the
  stopped line; a real disassembly would need `u` in gride-dbg and `x/i` in the shell (sim6747 has `--dis`).

### 19. weak - Black: the Locals pane covers the program's output and its input line when a session starts
- **Saw (live).** t5 prints `name? ` and waits; after F5 the bottom area shows Locals (empty, "Running..."). The
  prompt and the input line are in Output, behind it: a program waiting for input looks like one that is running.
- **Where.** `MainForm.Build.cpp:658-660` shows Watch, Call Stack, Locals after the Output pane.
- **Fix.** Keep Output in front while the program runs; bring Locals forward at the first stop.

### 20. weak - a simulated debugger is still in Black
- **Saw (read).** `PlaceholderDebugger` (`Services\Debugger.h:248-444`) fabricates registers and memory from the
  line number. It is attached at start-up (`MainForm.cpp:44`) and `LaunchDebugger` keeps it when there is no
  start-up project (`MainForm.Build.cpp:632`); with a project it is replaced or the launch is refused. By reading, no
  command reaches it without a project (F5 and Load Program need `CanBuild`), so it is dead weight rather than a live
  lie - but Debug > Connect to VM6747... prints "Active debugger: Placeholder debugger (simulation)" before any
  session and a note to the developer ("implement a Vm6747Debugger class ... instead of PlaceholderDebugger",
  `MainForm.Build.cpp:553-556`). Not confirmed live.
- **Fix.** Delete the class and the dialog's text; start with no engine.

### 21. weak - debug information: enough for GRIDE's own debuggers at -O0, not a standard on the C6747
- **Windows (live).** link /DEBUG writes a PDB dbghelp reads: lines, functions, locals with scopes (an inner
  block's `a` hides the outer one correctly), parameters, structs, enums, arrays, pointers, globals, statics,
  C++ classes with bases, namespaces. Gaps: register variables (7), one line row for a one-line function (6), a
  catch variable `e` listed for the whole of main as `class std::exception *` whose target shows
  `{data_={what=0x0, doFree=false}}` - not the object thrown.
- **C6747 (live, read).** The image carries `.debug_line` (every object, the runtime included) and GRIDE's own
  `.gride.dwtag` text section for variables and types - no `.debug_info`. So sim6747 shows no locals for a
  program cl6x built, and CCS would show lines but no variables for a program GRIDE built (both inferred from the
  section list and `DebugC6x.cpp`; not run in CCS). No globals (11), no rows for optimised code (12).

### 22. note - small things
- gride-dbg at the command line: `bp main.c:11` with a bare name also binds the runtime's
  `toolchain\Windows\RT\start\main.c:11`, so the first `g` stops in `mainCRTStartup` (live). Documented
  ("a name alone is every source of that name", `main.cpp:503`) and the outlooks send the path, but every C
  program has a `main.c`. `db @rsp L16` does not know `@rsp`.
- gdb's own lines leak into Black's Debug pane on the C6747 (`poke () at ...`, `Run till exit from #0 ...`,
  `0xc1110bb2 in main () ...`) between the program's lines (live).
- Black's toolbar says "Start (VM6747)" on the C6747 though the session it starts is `[sim6747] ... --run --debug`
  (`MainForm.cpp:466`, live). `WhyNoLocals` still says "the emulator has none" (`GdbDebugger.h:1205`); vm6747 1.7
  does show locals (live).
- Debug > Emulate on VM6747 and Verify are enabled with the Windows target (live; they only set a status line).
- vm6747's addresses (`fact` at 0x1150, stack at 0x1ffff..) are the emulator's, not the chip's (live).
- The written `ti-link.cmd` is one flat RAM at 0xC0000000 (SDRAM) with a 1 MB stack and 16 MB heap, entry
  `_c_int00`; there is no reset vector, boot image or default vector table - the timer example brings its own
  `vectors.asm`. Fine for the simulator; a board would need more (read; no board to try).

---

## Feature x target

| feature | Windows (gride-dbg, Black) | C6747 (sim6747, Black) |
|---|---|---|
| Breakpoint binds to the line, -O0 | works (blank line moves to next code) | works |
| Breakpoint in a one-line function | partly - stops before parameters are stored (6) | partly - same (6) |
| Breakpoints at -O1/-O2 | partly - lines hold; inlined functions never hit, silently (7) | no - `-g` with `-O` is refused (12) |
| Release build | no - refused with a reason (12) | no - refused (12) |
| Step over | works; a throw runs away (13); one-line loops crawl (14) | partly - runs away after an interrupt (2); wrong line after an untaken `if` (10) |
| Step into | works, runtime filtered; one-line callee shows stale parameters (6) | works without interrupts; after one it walks into the runtime (2) |
| Step out | works | works; from an ISR it stops inside the ISR's wrapper (2) |
| Call stack | works | partly - mangled C++ names; wrong after any interrupt (2, 16) |
| Locals, parameters | works at -O0; wrong at -O1/-O2 with cpp11 (7) | works at -O0 (no Type shown) |
| Globals, statics | works | no (11) |
| Watch / evaluate | partly - no arithmetic (17) | partly - arithmetic, no comparisons, no globals (17, 11) |
| Set a variable | works (int, float, enum, char, pointer) | works for locals |
| Registers | partly - values cut off in the pane, no XMM (18) | partly - A, B, pc only; no control registers (15) |
| Memory | no (9) | works for RAM; device registers read as plain memory (15) |
| Disassembly | no - the pane shows the generated .s (18) | no - same |
| Pause (Break All) | no (8) | no (8) |
| Continue, run to cursor, restart, stop | works | works |
| Program output and input | works (output hidden behind Locals at start, 19) | works (output) |
| Crash / fault | partly - stops on the line, the outlook does not say why (5) | no - session ends, "ran to the end" (3) |
| C++ exceptions | partly - caught ones run normally; uncaught: wrong continue, "stopped answering" (4, 5, 13) | no stop - terminate text, then exit 134 (3) |
| Interrupts | n/a | partly - taken and breakable in the ISR; stepping and stack break (2); inspection can kill the timer (1) |
| Debug really debugs (not run-with-output) | yes - F5 runs under gride-dbg, Ctrl+F5 runs the program alone | yes - F5 is `sim6747 --run --debug`, Run is `sim6747 --run -c` |

## Not checked
- Grey and White live: Grey's engine was compared by grep only (same strings and signatures as Black's at the
  lines cited); White's debugger (`GRIDE 1.0\src\debugger.cpp`) was not read.
- cdb and lldb sessions (the alternative Windows debuggers), the Shalimar session, Shalimar programs under either
  debugger.
- Run to Cursor, Set Variable and Watch through Black's own dialogs (they need keyboard focus; checked at the
  debuggers' command lines instead). Up/Down the Stack in Black.
- Multi-threaded Windows programs; DLL projects; programs with arguments in an outlook.
- TI's cl6x images under sim6747's debugger and GRIDE's images under CCS 7.4 (finding 21 is inferred there).
- A real C6747 board: boot, the linker command file against real memory, PLL-clocked timers.
- grt / masm / link / RTS6x / printf6x beyond what the debug sessions exercised (startup, printf, scanf, C++
  exceptions, abort, CIO): no fault of their own showed in these runs.
- Finding 20 (placeholder debugger) and the "Connect to VM6747" dialog were read, not opened.
