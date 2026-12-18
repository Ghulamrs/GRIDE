# WP1.0 - Fable 5.2's approval review

2026-12-16. Reviewer: Fable 5.2, independent of the package's author.

## What was reviewed

- Worktree `GRIDE3-wp10`, branch `test/audit-regressions`: the one commit `fa12571` ("WP1.0: the full-scale audit's
  reproducers kept as tests (C24, C25, C27)") on base `06b4b11` (main). `git diff 06b4b11..fa12571`, 150 files.
- Against the plan's rows `WP1.0`, C24, C25, C27 and the rows its cases refer to (C1, C2, C3, C5, D1-D5, D13, D14) in
  `docs\reviews\full-audit-2026-12-16\mending-plan.md`, and against the audit's own material
  (`audit-2026-12-16-material\`: `w3`, `ide`, `review-2026-12-16`).
- With the tools of `GRIDEd\x64\Release` of this tree (cpp11 2.4, c90 1.19, asm6x 1.9, sim6747 1.11), Microsoft's cl
  (Visual Studio 2022) and TI's cl6x 8.2.2, 8.3.13 and 8.5.0. Everything was run from a scratch folder under `%TEMP%`;
  nothing in the worktree was edited, staged or committed (this file aside, which is left unstaged).

What was run: `run-c90.ps1` whole and `-SelfTest`; `run-conformance.ps1` whole (2,119 cases, -O0 and -O2), with
`-Filter a1216` and `-SelfTest`; `run-conformance-c6747.ps1 -Filter` on a1216, the four pq cases and the two long
cases; `run-diagnostics.ps1`; `run-examples.ps1 -SelfTest` and `-Only c-bank`; SIM6747 `debug.ps1` and `programs.ps1`;
DBG `debug.ps1`; `fuzz.sh` on seeds 1-4 and 90-91; `kw.ps1 -Filter` (112 builds); `bench.ps1 -Ti`; every pos case of
a1216 and every c90 audit case built by cl and compared with its `.expected`; `H.c`, `ll2.c`, `reg.c` built for the
C6747 by hand.

## Verdicts

| item | verdict |
|---|---|
| C24 - pq01, pq02, pq03, pq31 re-judged, README's count | **CHANGES REQUIRED** (one number; change 1) |
| C25 - a per-case limit on the C6747 runner | **APPROVED** |
| C27 - retry, then "blocked", in the three runners | **CHANGES REQUIRED** (run-examples; change 2) |
| Reproducers: cpp11 conformance cases (a1216, dg10) | **APPROVED WITH NOTES** |
| Reproducers: c90 `tests\cases\audit` and `run-c90.ps1` | **APPROVED WITH NOTES** |
| Reproducers: SIM6747 debug sessions (D1, D2, D3) | **APPROVED** |
| Reproducers: Windows DBG debug sessions (D4, D5, D13, D14) | **APPROVED WITH NOTES** |
| Reproducers: random-check (`gen.js`, `fuzz.sh`) | **CHANGES REQUIRED** (seed 91; change 3) |
| Fixture `H.c` | **APPROVED** |
| Fixture `ll2.c` | **APPROVED** |
| Fixture `reg.c` | **APPROVED** |
| Fixture `kw\` probes | **CHANGES REQUIRED** (IRP, NRP; change 4) |
| Fixture cl6x-built `d16` `.out` | **CHANGES REQUIRED** (not the audit's file, and said to be; change 5) |
| Fixture `bench.c` | **APPROVED WITH NOTES** |
| Fixture `bg.c` | **APPROVED** |
| Fixture `prev\` probes | **APPROVED** |
| MANIFEST note | **APPROVED** |
| No tool version changes | **APPROVED** (no `Version.h` or source of a tool in the diff) |
| Portability, line endings | **APPROVED** |

**Overall: CHANGES REQUIRED** - five small changes, all to test data, words or one runner's report; none needs a new
design. The body of the package is sound and does what its row says.

## Evidence, item by item

### C24 - CHANGES REQUIRED (change 1)

- `cases.tsv`: the four are `neg` / `warn`, with the reason in the note; `baseline.tsv` and `baseline-c6747.tsv` say
  `warned`. Both runners count the class on a line of its own (`neg-warn`), and `goodFor` makes `warned` its pass.
- The whole Windows suite, run for this review:

  ```
  2119 of 2119 cases
  pos O0: asm-fail=1, pass=1204, refused=5
  pos O2: asm-fail=1, blocked=1, pass=1203, refused=5
  neg O0: accepted=1, refused=903
  neg-warn O0: refused=1, warned=4
  regressed against the baseline: 1
    O2 q200/limits/b34_placeholders_10: pass -> blocked  blocked (antivirus?): could not start: ...
  ```

  So the README's 1,204 and 1,203 passes, 903 of 904 refused, four warned and c15a refused are the run's. On the
  C6747 the four pq cases are `warned` at -O0, -O1 and -O2.
- **What is wrong:** `README.md` line 279 says "1,204 of **1,209** valid programs pass ... the five that are refused
  are a1216's known failing ones". The suite holds 1,210 valid programs (`cases.tsv`: 1,183 `output` + 3 `run` + 24
  `own`), and six do not pass: five refused and c4 `asm-fail`. The README owns up to it two sentences later ("c4 was
  added after that run"), but the plan's check is "the README's numbers equal the run's", and they do not: the total
  is one short.
- Note: the paragraph near line 61 that explains `check` still names `output`, `run` and `own` only; `warn` is
  explained 200 lines further down. One clause there would help.

### C25 - APPROVED

- `run-conformance-c6747.ps1:29-32`: `$LongRuns`, keyed set/group/case, 1,200 s for `p154/p154/lr02_random_engines_
  seed_seq_distributions` and `r125/t13-opt/op12_string_building_perf`; both keys are rows of `cases.tsv`. Line 108
  takes the larger of `-RunSecs` and the case's own limit; the table is passed to the shard jobs (line 168).
- Run here with the filter: lr02's -O0 run took about 730 s (the machine was busy with this review's other runs) -
  past the 600 s every case had - and the runner let it end; -O1 took about 490 s. Both long cases `pass` at -O0,
  -O1 and -O2 ("pos O0: pass=6, refused=5", the same at -O1 and -O2; "regressed against the baseline: 0").
- The plan's "Done when" (a full C6747 run with no timeouts at each release point) is a release-time check, not this
  package's.

### C27 - CHANGES REQUIRED (change 2)

- `run-conformance.ps1`: `runProgram` relinks an exe that has gone, starts once more after "could not start" or
  "Access is denied", and gives `blocked` after the second try. `-SelfTest`: "r125/t1-lex/lex01_literal_types, its
  program locked against execution: blocked / as it should be", exit 0. In the whole run q200's b34 came out
  `blocked`, not `differs`, as the README says. Note: a blocked case whose baseline is `pass` is still listed under
  "regressed" and the run exits 1; that is defensible (it did not pass), and the line says "blocked (antivirus?)".
- `run-c90.ps1 -SelfTest`: "a program locked against execution: blocked (antivirus?): Program 'forms.exe' failed to
  run: Access is denied / as it should be", exit 0.
- `run-examples.ps1 -SelfTest`: "c-bank.Debug.x86_64-windows, its program locked against execution: blocked
  (antivirus?) ... / as it should be", exit 0. `-Only c-bank`: 4 of 4 built, same output as Black's.
- **What is wrong:** in `run-examples.ps1` a blocked program is still compared with Black's
  (`common\compile\tests\run-examples.ps1:112-115`), so its row says "blocked" in the Run column and **"OUTPUT
  DIFFERS"** in the Black column, and it is counted in "that differ". The self-test exits before the table is
  printed, so it does not show. Reproducer: a scratch copy of the script with the `if ($SelfTest) { ... exit }` block
  of lines 125-129 taken out (and `$PSScriptRoot` pointed at the tree), run with `-SelfTest`:

  ```
  Case                        Build Run                                             Black
  c-bank.Debug.x86_64-windows built blocked (antivirus?): could not start: ...      OUTPUT DIFFERS (Black exit 0)
  1 builds: 1 built, 0 failed; 0 programs with the same output as Black's, 1 that differ, 0 Black has no program for
  1 program(s) blocked (antivirus?) - not a wrong output; run them again
  ```

  The row C27 asks for "blocked (antivirus?)", not "differs"; this says both.
- Cosmetic: the text reads "Access is deniedException calling "Start" ..." - the inner and the outer message are
  joined without a space (line 42).

### cpp11 conformance cases - APPROVED WITH NOTES

- `pos\a1216` (9), `neg\a1216` (3), `diagnostics\dg10` with its new `.words` file. Each pos case built by cl prints
  its `.expected` (checked, all nine).
- C1, C2, C3 pass now: Windows -O0 and -O2 `pass`; C6747 -O0, -O1, -O2 `pass` for c1, c2, c3 (and c4, which fails on
  Windows only, as its note says). By hand: `H.c` with cpp11 `-xc++` on the C6747 prints `19 -1 3` at -O0, -O1 and
  -O2; `reg.c` prints `42 17`.
- Known-failing cases are marked in capitals in their `cases.tsv` note, in the README's table row, and their baseline
  verdict is today's (`refused`, `asm-fail`, `accepted`). `-Filter a1216`: "fixed against the baseline: 0, regressed:
  0", exit 0.
- Note: when one is mended the runner lists it under "fixed against the baseline" and exits 0 - it is seen, but it
  is not a failure, unlike every other suite of this package ("NOW PASSES" and exit 1). That is the suite's standing
  design and the README says so; the mending package must remember to freeze and to take "KNOWN FAILING" out of the
  note, and nothing makes it. A pos case going from `refused` to `differs` is not reported at all.
- `run-diagnostics.ps1`: "known failing dg10_lambda_not_captured ... 9 of 10 diagnostics cases as expected, 1 known
  failing", exit 0; the script fails with "NOW AS EXPECTED" once it passes (lines 37-46).

### c90 cases - APPROVED WITH NOTES

- `run-c90.ps1`, whole: "c90: as expected (33 known failing, the audit's faults not yet mended)", exit 0. ll2 and reg
  (C2, C3) are `ok` on both targets at -O0 and -O2; `ll2.c` on the C6747 prints the same 17 lines as on Windows.
- A known row is "known ... until WPx.y: why"; one that passes is "FAIL ... NOW PASSES: set its state in
  cases\audit.tsv to pass" and counts (lines 184-187). Good.
- The `.expected` files are cl's for every `output` case (checked by building each with cl) but two, where cl is not
  the measure and the file holds what the standard asks: `trigraph` (cl replaces no trigraph without
  `/Zc:trigraphs`) and `restrict` (cl's C has no `restrict` without `/std:c11`). The header comment of `run-c90.ps1`
  calls every `.expected` "cl's"; a word in the two rows' notes would keep the next reader from "correcting" them.
- Note: a known row passes as "known" whatever the reason it fails for. `xmm0` today fails in masm, which is the
  fault; fine.

### SIM6747 debug sessions - APPROVED

- `debug.ps1` is extended, not replaced: `timer-read.cmds` and `.expected` are untouched; added are `# source:`,
  `# replace:`, `# seconds:`, `# known-failing:` and the `.check` patterns.
- Run: "timer-read: as expected (0.4 s)" - D1 passes; timer700-next, timer700-isr (D2) and the four fault sessions
  (D3) "known failing (D2/D3, WP1.5 (sim6747 1.13))"; "1 of 7 sessions as expected, 6 known failing", exit 0. A known
  session that comes right is "NOW AS EXPECTED - take its known-failing line out" and fails the run.
- The checks follow the plan's "Done when" for D2 (40 `next`s stay on lines 53-59 of main; `backtrace` in the routine
  is timer_isr, `<interrupt>`, main at 53 or 54; `finish` stops in main) and D3 (signal, line, main in the stack, no
  "exited" line).

### Windows DBG debug sessions - APPROVED WITH NOTES

- New `toolchain\Windows\DBG\tests\debug.ps1` with d4-uncaught, d5-crash, d13-catch, d13-stepover, d14-loop. Run:
  "d5-crash: as expected (0.8 s)", the other four known failing (d14-loop "NOT ENDED in 15 s - stopped", its own
  debugger and that debugger's child stopped by id), exit 0.
- Note: the sources `t2`, `t5` and `loop` are written again from the audit's description, not the audit's files: the
  audit's t2 was a longer program (its lines 34, 35 and 71; `biggest<int>`), and neither it nor t5 is in the material
  folder (`ide\` holds t1 and t3 only). The sessions' line numbers are the new files' (10, 11, 18, 21, 23; t5 keeps
  line 17), so the plan's D4 and D13 rows, which say "line 35" and "line 34", no longer match the test; the header of
  `debug.ps1` says which line is which. Acceptable - there was nothing else to keep - but the plan's rows should point
  at the sessions.
- Note: d5-crash checks the crash line and the stack, not what the second `g` does (D5's "Continue ends the session
  with the exit code"); that half is the outlooks' and WP1.6's.

### random-check - CHANGES REQUIRED (change 3)

- `gen.js` is the audit's (`w3\fz\gen.js`) but for the header comment and `L2D` (three lines), as its README says;
  `fuzz.sh` no longer names `D:\gra\My Documents\GRIDE3` - tools by `$3` or the tree's `GRIDEd\x64\Release`, `clc.bat`
  by vswhere; `.gitattributes` keeps `fuzz.sh` LF. `i2.c` is the audit's.
- Run from a scratch folder: seeds 1-4, "4 agreed, 0 known to differ, 0 differed", exit 0, nothing left behind;
  seeds 90-91, "seed 90 known: cpp116O2 / seed 91 known: c90wO2", exit 0.
- **What is wrong: seed 91's `c90wO2` is not a compiler's difference.** Its result file holds

  ```
  timeout: failed to run command 'w91/c90O2.exe': Permission denied
  ```

  Built again under another name (`c90 w91/s.c -o r91/prog91.exe -arch x86_64-windows -O2`), the program could not
  be started either ("Permission denied"; from cmd "The process cannot access the file because it is being used by
  another process"), and half a minute later `w91\c90O2.exe` had been removed. The -O0 build of the same file runs and
  prints cl's four lines. This is the machine's antivirus - C27's own subject - and `known.txt`, the README's table
  ("91 | c90 Windows -O2 | ... the Windows build is new"), the commit message and the design-log row record it as a
  new, unreduced compiler fault. On a machine without that antivirus the run would say "seed 91 NOW AGREES" and fail.
- Seed 90, cpp11 C6747 -O2, is real: 372 KB of wrong lines until the 300 s limit (so a known seed costs five minutes
  a run). The program is the audit's own (the unused `L2D` define aside), and the audit's log
  (`w3\fz\round1\fuzz1.log`: "seed 90 MISMATCH: c906O0 c906O2") shows cpp11 2.3 had it right at -O2. See "For the
  plan" below.
- Seeds 57, 141 and 143 were not run again here. `L2D` itself is right on the C6747 (nine values, c90, the same as
  Windows).

### The fixtures

- **`H.c`, `ll2.c`, `reg.c`, `bg.c`, `bench\bench.c`, `prev\` (17 files): APPROVED.** Each is the audit's file, line
  ends aside (`w3\red\H.c`, `w3\ll2.c`, `w3\kw\reg.c`, `w3\bg.c`, `w3\perf\bench.c`, `w3\prev\*`; every source of
  `w3\prev` is kept). The README of `audit-2026-12-16\` says which suite holds each one's case.
- **`bench\`: APPROVED WITH NOTES.** `bench.ps1 -Ti`: every GRIDE build's cycles equal the audit's table, outputs
  equal cl's, "3 known (C5)" for the cl6x -O2 builds' fir and dot16, exit 0. Notes: the cl6x paths are the three
  under `C:\ti` (a missing one is skipped with a line, so it is no dependency); the "known (C5)" branch has no "now
  passes" side - once WP1.2 lands the lines just stop, and the comment about WP1.2 stays behind.
- **`kw\`: CHANGES REQUIRED (change 4).** `kw-audit.txt` is the audit's `w3\kw.txt` exactly; `kw.ps1` writes the
  probes itself (the audit's folder held 180 names' files and no script), with numbered file names so `A4`/`a4` no
  longer collide. `-Filter` on twelve names: "112 builds, 96 as they should be, 16 known failing (C4, until WP2.4), 0
  other". What is wrong is what `kw-known.txt` is said to be - "C4's faults until WP2.4" - for three kinds of line:
  - `f_IRP.c c90 6` and `f_NRP.c c90 6` are **C3's fault, and silent**: c90 1.19 writes `B NRP`, asm6x takes the
    register, and the program runs to address 0. Reproducer:

    ```
    #include <stdio.h>
    int NRP(int x) { return x + 1; }
    int main(void) { printf("%d\n", NRP(41)); return 0; }

    c90 upNRP.c -o upNRP.out -arch tms6747 -nologo  &&  sim6747 --run upNRP.out
    sim6747: at 0x00000000, cycle 14714: no instruction at this address ...
    ```

    (-O2 prints 42; AMR, CSR, IER, ISTP print 42.) The audit's own build of this probe, `w3\kw\f_NRP.c906.out`,
    prints 42 in the same simulator, so it is new since c90 1.18. The plan's C3 row names IRP and NRP among the
    names to quote, and its check is "the `w3\kw` single-name probes ... all run". Filed under C4 and wave 2, a
    wrong program waits where nobody will look for it.
  - `f_extern.c` and `v_extern.c` (every build) and `f_public.c`, `v_public.c` (cpp11) can never pass: `extern` is a
    keyword of C and `public` one of C++. They are right refusals, and WP2.4 cannot shorten the list past them.
- **The `d16` `.out`: CHANGES REQUIRED (change 5).** `programs.ps1` runs: the four TI-built rows "known failing
  (until WP1.2) - line 2: said 'n=16 120', expected 'n=16 136'", d16-c90 "as expected", exit 0; a mended row is "NOW
  AS EXPECTED" and fails. That is a better test than the audit had (three cl6x versions, the objects linked afresh).
  But `programs.tsv` says of `d16-cl6x-8.2.2.out` "the .out as the audit's session built it", and the README of
  `audit-2026-12-16\` "the `.out` the audit linked": it is neither of the audit's two - `w3\perf\d16n.out` (22,996
  bytes, returns the sum as its exit code: 120 in this simulator) and `w3\perf\d16.out` (95,744 bytes) - but a
  92,876-byte program with a new caller (`d16-main.c`), and its object is not `w3\perf\d16-O2.obj` (6,820 bytes, with
  `dot16u` too) either.

### MANIFEST - APPROVED

`toolchain\MANIFEST.md:45-50` names c90's `tests\`, `TI\SIM6747\tests\`, `Windows\DBG\tests\`, `Compilers\random-check\`
and `Compilers\audit-2026-12-16\` as this tree's own, which copy-toolchain.py leaves alone.

### Portability and line endings - APPROVED

- No added line of a script names the session's scratch folder, another worktree or `D:\gra\My Documents`; the only
  such paths are in `kw-audit.txt`, the audit's record kept as it was. Every script finds the tree from
  `$PSScriptRoot` (or `dirname $0`) and works in a folder of its own under `%TEMP%`. (`run-examples.ps1`'s defaults
  under `%TEMP%\gcensus` are the base's.)
- `git ls-files --eol` over the 150 files: 114 `i/lf w/crlf`; in the conformance folder (`-text`) 21 `lf` and 10
  `crlf` - the nine `.expected` (as a Windows program writes them, like the suite's other 1,126) and
  `run-diagnostics.ps1`, which was CRLF in the base; `fuzz.sh` `lf` by its `.gitattributes`; 4 binaries. None mixed.
  The worktree is clean (`git status --short` empty before this file).

## Required changes

1. **README's total (C24).** `tests\conformance\README.md`, the paragraph "The whole suite on x86_64-windows with
   cpp11 2.4": say 1,204 of **1,210** valid programs at -O0 and 1,203 at -O2, six of them a1216's known failing ones
   (five refused, c4 `asm-fail`), and drop "c4 was added after that run". The design-log row's "1,204 of 1,209" with
   it.
2. **run-examples.ps1 (C27).** A blocked program must not also be "OUTPUT DIFFERS": when `$mine.Code` is -997 leave
   Black's program unrun and the Black column empty or "blocked", so the summary's "that differ" does not count it.
   Make the self-test look at the Black column too, so it would have caught this.
3. **Seed 91 (random-check).** Take `91 c90wO2` out of `known.txt`, and out of the README's table, the design-log row
   and (in the next commit's message) the count: four seeds differ, not five. Give `fuzz.sh` the same guard the
   three runners got: a Windows program that cannot be started ("Permission denied", "cannot access the file") or
   has gone is built and run once more, then reported "blocked (antivirus?)" - not MISMATCH, and not written into
   `known.txt`.
4. **kw-known.txt's three kinds.** Mark `f_IRP.c c90 6` and `f_NRP.c c90 6` as C3's (WP1.1), a wrong program on the
   C6747, in `kw-known.txt` (or a second list `-Record` keeps apart), in `kw.ps1`'s summary line and in the README;
   and either take `extern` out of the names (and `public` out of the cpp11 builds) or expect their refusal, so the
   list holds only what a package is to mend.
5. **The d16 `.out`'s description.** Either keep the audit's own `w3\perf\d16n.out` (with `d16n.c`; it must return
   136) beside the new one, or say in `programs.tsv`, `programs.ps1` and the fixtures' README what the kept file is:
   built by this package from the audit's `dot16` with cl6x 8.2.2 -O2 and a new caller.

## For the plan (not this package's to mend)

- **C3 is not whole in the base**: `int IRP(int)` / `int NRP(int)` with c90 on the C6747 at -O0 (above). WP1.1.
- **Seed 90, cpp11 C6747 -O2**, differs with cpp11 2.4 where 2.3 agreed: C1's "the 160 random programs are clean on
  the C6747 at -O2" does not hold in the base, and this one may come from C1's own mending. WP1.1 should reduce it
  before C1 is called done.
- **Seeds 57, 141, 143** differ on every C6747 build with the `L2D` generator: three more unreduced, with no item.
- The plan's D4 and D13 rows name lines of the audit's lost t2 (34, 35); the kept sessions use their own.

## Notes

- `d14-loop` and seed 90 each cost their whole time limit on every run while they are known (15 s; 300 s).
- `run-c90.ps1` took 290 s here beside another run; its audit part builds 24 cases twice over.
- The package's commit is co-authored "Claude Opus 5.5"; this review is Fable 5.2's and independent of it.

**Overall verdict: CHANGES REQUIRED (changes 1-5; everything else approved, some with notes).**

## Corrections

Made by the reviewer at the coordinator's word, as a second commit on `test/audit-regressions`; the verdicts above
are of `fa12571` and stand as written. With them the five required changes are met.

1. **README's total.** `tests\conformance\README.md`: 1,204 of 1,210 valid programs, six not passing (five refused,
   c4 not assembling); the sentence "c4 was added after that run" is gone. The design-log row says 1,210.
2. **run-examples.ps1.** A blocked program is not compared with Black's: its Black column says "(not compared:
   blocked)", so it is not among "that differ". `-SelfTest` prints that column and fails on "OUTPUT DIFFERS". The
   doubled "Access is denied" text is one message now. Run: self-test "blocked (antivirus?): could not start: Access
   is denied / against Black's: (not compared: blocked) / as it should be", exit 0; the scratch copy that prints the
   table, "0 that differ ... 1 program(s) blocked"; `-Only c-bank`, 4 of 4 the same output as Black's.
3. **Seed 91.** Out of `known.txt`; `fuzz.sh` builds and runs a Windows program once more when it cannot be started
   or has gone, then calls the build "BLOCKED (antivirus?)": `seed N blocked (antivirus?): <builds>`, counted apart
   in the last line, not a difference and not a failure. The README's table and words, and the design-log row, say
   four seeds differ. Run from a scratch folder, seeds 89-91: "seed 90 known: cpp116O2 / seed 91 blocked
   (antivirus?): c90wO2 - not checked, not a difference; run it again / random check: 1 agreed, 1 known to differ
   (known.txt), 0 differed, 1 blocked (antivirus?), 0 not built by cl", exit 0.
4. **kw.** `extern` is no longer a probed name (179 names), and `public` is probed with c90 only; `kw-known.txt`
   lost their twelve lines and marks `f_IRP.c c90 6` and `f_NRP.c c90 6` "# C3 (WP1.1)"; `kw.ps1` reads the mark as a
   comment, counts the two on their own in its last line, and `-Record` writes the mark again. `kw-audit.txt` is
   untouched. Run whole: "kw: 1448 builds, 1389 as they
   should be, 57 known failing (C4, until WP2.4), 2 known failing (C3, WP1.1: a wrong program on the C6747), 0
   other", exit 0; then `-Record` wrote the same file again, byte for byte (59 lines, the two marked).
5. **d16.** The audit's own `w3\perf\d16n.out` is kept, byte for byte, as `programs\d16n.out`, with its caller
   `d16n.c` to read and `d16n.expected` ("exit 136"); `programs.ps1` adds a line "exit N" to what a program said
   when it ends with a code other than 0. The row of the program the package built says that it built it, and the
   fixtures' README likewise. Run: "d16n-audit: known failing (until WP1.2) - line 1: said 'exit 120', expected
   'exit 136'", the other four TI rows known as before, d16-c90 as expected; "1 of 6 programs as expected, 5 known
   failing", exit 0.

Not changed: the points under "For the plan", and the notes.
