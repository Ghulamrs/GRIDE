# GRIDE - a full-scale audit, final round - Fable 5.2, 2026-12-16

The user's brief, `FABLE 5.2, A FULL SCALE AUDIT.txt` (Documents, 2026-12-16), asked for an audit of:

1. the IDE: GRIDEd (Black) and GRIDE 2.0 (Grey);
2. the compilers: c90 and cpp11 2.3;
3. the targets: Windows and the TI C6747, with all their sub-modules;
4. (i) the configuration files against Project/Properties and Tools/Options; (ii) debug support, active and authentic;
   (iii) all the bottom views;
5. recommendations for making the whole project smart and crisp, removing no GUI and no compiler, looking especially at the
   examples and the Help;
6. a study of plugging cppparse, or a similar compiler, in place of cpp11, keeping in mind that these compilers keep changing.

**What was audited.** The tree was `main` at 4cbb33c, which is Setup 1.10.35. Four Fable 5.2 auditors ran in parallel:

| Part | Brief | Detail report |
|---|---|---|
| 1 | Items 1, 4(i), 4(iii): Black and Grey, configuration and bottom views | [full-audit-2026-12-16/1-ide.md](full-audit-2026-12-16/1-ide.md) |
| 2 | Items 3, 4(ii): debugging and the two targets | [full-audit-2026-12-16/2-debug-targets.md](full-audit-2026-12-16/2-debug-targets.md) |
| 3 | Items 2, 3: c90 1.18 and cpp11 2.3, against cl and all three cl6x | [full-audit-2026-12-16/3-compilers.md](full-audit-2026-12-16/3-compilers.md) |
| 4 | Items 5, 6: the plug-in study and the recommendations | [full-audit-2026-12-16/4-study-recommendations.md](full-audit-2026-12-16/4-study-recommendations.md) |

**How it was checked.** The auditors read the source, ran the tools, and drove the built outlooks live. They used UI
Automation and keys only, and backed up and restored the settings. Nothing in the repository was changed.

Opus 5.5 then reproduced the worst findings before writing this summary:
- compilers 1, 2 and 3, by running them: the results were exactly as reported;
- debug 1, by reading the code: `sim6747`'s `Cpu6x::flushStores` writes device registers into plain memory, where the
  ordinary store path (`C6xCpu.cpp:157-163`) routes them to Timer0 and the interrupt controller;
- IDE 1, by reading the code at the places the auditor names.

White (GRIDE 1.0) was outside the brief. It was compared only where that helped.

Totals: 21 IDE findings, 22 debug, 28 compiler. The study's verdict, and 25 ranked recommendations.

---

## 1. Fix first - wrong results that a user can meet without knowing

Ranked by harm. The reference after each item names the part and the finding there (C = part 3, D = part 2, I = part 1).

| # | What | Where | Ref |
|---|---|---|---|
| 1 | **cpp11 -O2 on the C6747 writes wrong code.** When a pointer is stepped between two accesses (`*p = x; p++; *p ^= 1`), the code then reads a register nothing wrote, so it loads or stores at address 0. Hit by 31 of 160 random programs. -O0, -O1 and Windows are right. | `C6xSched.cpp:588-640` `forwardMoves`: a stepped address `*D++` is taken as D dying | C1 |
| 2 | **c90 on the C6747, at -O0 and -O2, stores a wrong high word.** A `long long` or `double` assigned to `a[expr]` gets a wrong high word when the subscript itself uses a double or a long long. `+=` too. Hit by 19 of 160. | `Compiler-Ci\src\backend\Tms6747.cpp:501-518`: `push`/`pop` save A4 only; `pushValue`/`popValue` exist for this | C2 |
| 3 | **A C name that is a register name is read as the register.** On the C6747, a name such as `a4`, `B3` or `b15` becomes the register, in both compilers. `int B3(int x)` silently returns its argument; other such names die at address 0. All three cl6x build the same file correctly. | Both C6747 back ends write C names bare into the assembly | C3 |
| 4 | **Inspecting a C6747 program under the debugger can lose a timer write.** With a breakpoint on line 53 of the shipped c6747-timer, its interrupt never comes. | `SIM6747\src\C6xCpu.cpp:306-321` `flushStores` bypasses the device routing | D1 |
| 5 | **Black's Project > Properties, closed with OK and no edit, changes the `.pro`.** It writes a `configurations` entry, which takes precedence over Grey's settings, so Grey's defines, flags and output folder silently stop reaching the build. On a C6747 project, the same OK adds a `c6747.cmd` that does not exist, and every build after warns. | `GRIDEd\...\ProjectDialogs.h:638-648`, `GrideProject.h:518-527`, `common\compile\src\project.cpp:40-78` | I1, I2 |
| 6 | **On Windows, Continue after an unhandled C++ exception runs the code after the `throw`.** The program then "returns 0". | `gride-dbg` `resume()` always `DBG_CONTINUE` (`main.cpp:738`) | D4 |
| 7 | **TI's cl6x -O2 objects compute wrong sums under sim6747.** The 16-bit forms of LDNW, STNW and two LDNDW forms are aligned down to a word. | `C6xOpcodes.inc:553-554, 558-561, 801-804` lack `K_UNALIGNED` | C5 |
| 8 | **A C6747 fault does not stop the debugger.** A null store, a bad call, an abort or an uncaught exception ends the session, and Black says "the program ran to the end and returned 70". | Black's debug engine drops sim6747's reason | D3 |
| 9 | **After a C6747 interrupt, stepping runs away and the call stack has bogus frames.** | `Debug.cpp:121-128`: the shadow stack never pops interrupt frames | D2 |
| 10 | **Two saved settings are ignored by the build:** Black's Optimisation (O0 to O3) and Grey's Assembler flags. | `toolchain.json` never uses `$(Optimise)`; the block never reads `asmFlags` | I3, I4 |

## 2. Then - refused valid code, crashes, dead controls

- **The compilers:**
  - c90 on Windows: 28 everyday names (`str`, `code`, `option`, `repeat`, `frame`, `addr`, `echo`...) stop the assembler; 9 of them with GRIDE's own masm. (C4)
  - c90 dies of a stack overflow, with no message, on a 3001-term sum or 1000 nested parentheses. (C6)
  - Refused in both compilers: `arr->member` (C7). Refused in cpp11: `c ? s.bf : s.bf`, with an internal message and no line (C8). Refused in c90: `v.bf++` (C9), an inner struct tag (C10), `(int)3.9` as a constant (C11), `#if 2 || 1/0` (C14).
  - `<stdbool.h>` and `<iso646.h>` are missing (C16).
  - Faults A, B and C of the TI-packages verdict are still open (C15).
- **The debugger:**
  - Break All does nothing on either target (D8).
  - The Memory pane cannot show Windows memory: it takes 32-bit addresses only (D9, I7).
  - On Windows, cpp11 -O1/-O2 locals are read from the wrong stack slots, with no marker (D7).
  - C6747 globals and statics do not exist for the debugger (D11).
  - A stop at a one-line function shows its parameters before they are stored (D6).
  - Step Over of a one-line loop single-steps it, for minutes (D14).
- **The IDE:**
  - Every build warns about `activeConfiguration`, `indent` and `tabs`, keys that Grey writes and `Settings_Files.html` documents (I5).
  - A portable `settings.json` beside the exe is used by the outlook but not by the build (I6).
  - No list sorts by column (I10).
  - Grey's Find in Files wipes the build output (I12).
  - Black's "Disassembly" pane shows the compiler's `.s` file (I13, D18).

## 3. Debug support: active and authentic?

**Yes at -O0 without interrupts, on both targets.** F5 really runs under the debugger: gride-dbg on Windows, `sim6747 --debug` on
the C6747. Breakpoints, Step Over, Into and Out, the call stack, locals and Set Variable work.

**Not yet authentic** in these cases:
- after an interrupt (D2);
- on a fault (D3);
- after an unhandled exception (D4, D5);
- in optimised code: on the C6747 `-g` with `-O` is refused, and on Windows cpp11's -O1/-O2 locals are wrong;
- for Pause;
- for Memory on Windows;
- for C6747 globals.

The feature-by-target table is at the end of part 2.

## 4. The compilers: what is right

- **ABI against TI:** C and C++ calls between c90/cpp11 and cl6x 8.2.2, 8.3.13 and 8.5.0 LTS: 144 + 9 pairings, all identical.
- **ABI on Windows:** against cl, also identical.
- **Earlier fixes:** the fixes of 2026-12-15 hold.
- **Suites:** the c90 suite passes. The filtered C6747 conformance (296 cases, -O0 -O1 -O2) has no regression. The one Windows "regression" was the antivirus blocking an exe (C24, C27).
- **The C6747 case that timed out** during this session's full run (`p154 lr02_random_engines`) passes alone at all three levels. It takes about 500 s per level, against a 600 s limit, so a loaded machine pushes it over.

**Performance:** on 16 kernels, c90 -O2 on the C6747 is 10 to 40 times slower than cl6x -O2, and slower than cl6x -O0 on
every kernel. cpp11 -O2 is between equal and 8 times slower (C18).

## 5. The study (item 6): cppparse in place of cpp11

**Verdict: not required, and not possible today.**
- **What cppparse is:** cppparse 6.1.40 is C++98 and generates code for x86_64-windows only, with no C6000 back end. cpp11 2.3 is C++11 on four targets and also builds grt, RTS6x and shmrt.
- **Trial:** with cppparse 6.1.13, the only built one at hand, 26 of GRIDE's 33 example C++ files compiled and 7 were refused.

**The boundary is mostly there already.** A `cppparse` entry in `toolchain.json` was planned with no code change. It would fail,
though: the planner adds a masm step, because it infers "writes an object" from `$(ObjFile)` (`plan.cpp:739`).

**Recommended, in phases:**
1. Keep cpp11.
2. Give each tool entry `contract`, `version.min/tested` and `writes`.
3. Make one gate script that every compiler release must pass: its own suite, the 112 example builds and the runtime harnesses.
4. Remove the dozen places where an outlook names cpp11 or c90 in its own code.
5. Offer cppparse only as an optional second Windows compiler, once it takes `-c file -o file`.

Part 4, sections 1.5 to 1.9, has the interface, the costs and the phases.

## 6. Smart and crisp (item 5): the top recommendations

No GUI and no compiler is removed in any of these. All 25, ranked with evidence, are in part 4, part 2.

1. **An `examples\README.md` index in learning order, and hello projects** for C, C++ and Shalimar. The Help's "First steps" should start from a hello project, not from the 474-file cppparse. (S)
2. **A contents list for the Help, and section 3 split.** "Keys" is 42% of the page and hides the one-compiler rule, CCS import and gride-plan. Then add the task sections users look for: Watch, Locals, Call Stack, troubleshooting. (S-M)
3. **One pass over the statements that are wrong today,** about 20 lines in all. Examples: "c90 has no -E", "eleven programs", "White reads no toolchain.json", and cc1/cxx1 in the examples. (S)
4. **History moved out of the instructions:** the Help body, the root README (about 70% changelog, still "GRIDEx2" and Setup 1.5.0), and the outlook READMEs. The Help's version-history appendix keeps it. (M)
5. **The cppparse example slimmed to what it builds, and refreshed by one script.** It is 88.7% of the examples' bytes; 348 of its 474 files are never built; it has been refreshed by hand 18 times. (M)
6. **Examples that teach the rules:** a mixed C/C++ project for the one-compiler rule, a C6747 library pair and a C++ timer. (S)
7. **Repository hygiene:**
   - a root `.gitattributes`: 1,231 CRLF, 5,323 LF and 32 mixed files today;
   - one source for the Compiler Options table;
   - stop installing developer documents with every outlook;
   - a decision on `macos\` and on `RIDE_Manual.html`. (S-M)

## 7. What was not checked

- **White:** not checked; it was outside the brief.
- **IDE, beyond the keyboard:** mouse double-click on list rows (no scripted mouse), Grey's property grid and both Options dialogs live, Grey's debug panes and the Terminal.
- **Debugging:** cdb/lldb sessions, Shalimar, multi-threaded programs, a real C6747 board, and a CCS debug-info comparison.
- **Compilers:** the whole C6747 conformance run (filtered parts only), most of the robustness set, three -O2 wrong-value seeds not reduced, exceptions across cl6x and cpp11 objects, and code size.
