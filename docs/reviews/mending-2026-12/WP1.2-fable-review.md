# WP1.2 - sim6747 1.12, unaligned words in 16-bit instructions: approval review

- Reviewer: Fable 5.2, 2026-12-16. Independent of the session that made the package.
- Reviewed: branch `fix/sim6747-compact-unaligned`, commit 260aa39, one commit on main 06b4b11.
- Against: `docs\reviews\full-audit-2026-12-16\3-compilers.md` finding 5, and `mending-plan.md` rows C5 and WP1.2.
- Scratch folder (not in the repository): `%TEMP%\wp12-review`.

## Verdict: APPROVED WITH NOTES

The fix is right and complete, the acceptance of row C5 is met with each of the three cl6x, and nothing else moved.
The notes are about the test's description (two 16-bit forms it says it holds and does not), a way `debug.ps1` can
now fail on a left-over object, and the committed objects not being byte-for-byte rebuildable. None of them needs
the fix changed; note 1 is a wording change in three places or two more instructions in the test.

| Item | Verdict |
|---|---|
| C5 itself (`C6xOpcodes.inc`) | APPROVED |
| Version and MANIFEST | APPROVED |
| The new test (`unaligned`) | APPROVED WITH NOTES (notes 1, 3) |
| `debug.ps1`'s change | APPROVED WITH NOTES (note 2) |
| The design log's row | APPROVED WITH NOTES (note 1) |

## How it was checked

- sim6747 was rebuilt from the branch's sources (MSBuild, the one project) and that build was used throughout, as
  `T12`: a copy of `GRIDEd\x64\Release` with the rebuilt `sim6747.exe`. `T11` is the same folder with sim6747 1.11
  from `D:\gra\My Documents\GRIDE3\GRIDEd\x64\Release` (run only). The branch's own `GRIDEd\x64\Release\sim6747.exe`
  was run too: it answers 1.12 and passes the same tests.
- The TI compilers are where `build.cmd` says, not directly under `C:\ti`: `C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2`,
  `C:\ti\ccs2002\ccs\tools\compiler\ti-cgt-c6000_8.3.13`, `C:\ti\ccs2100\ccs\tools\compiler\ti-cgt-c6000_8.5.0.LTS`.
  All three were used wherever TI's behaviour mattered.

## 1. C5 itself - APPROVED

**The change.** Ten rows of `C6xOpcodes.inc` gain `K_UNALIGNED`: LDNW and STNW in `d_doff4_dsz_110`,
`d_dind_dsz_110`, `d_dinc_dsz_110`, `d_ddec_dsz_110`, and LDNDW in `d_ddecdw` and `d_dincdw`. Nothing else in a row
changed. The flag has one reader, `C6xExec.cpp:186`, which rounds the address down when it is absent.

**No row missed, none flagged wrongly.** Every row of the table that loads or stores, by mnemonic, format and flag:

| Mnemonics | Rows | With `K_UNALIGNED` |
|---|---|---|
| LDNW, STNW | 5 each (1 of 32 bits, 4 of 16) | all 10 |
| LDNDW, STNDW | 5 each (1 of 32 bits, 4 of 16) | all 10 |
| LDB, LDBU, LDH, LDHU, LDW, LDDW, STB, STH, STW, STDW (and CMTL, LL, SL) | 83 | none |

So the 20 non-aligned rows carry the flag and no aligned row does. `C6xOpcodes.inc` is the only such table in the
tree (vm6747 and asm6x have none), and the generator its head names is indeed not in the tree, as the new comment says.

**The acceptance of row C5**, on the audit's own fixtures (copied from the session scratchpad):

| Program | sim6747 1.11 | sim6747 1.12 |
|---|---|---|
| `d16_ti-cgt-c6000_8.2.2.out` (exit status) | 120 | 136 |
| `d16_ti-cgt-c6000_8.3.13.out` | 120 | 136 |
| `d16_ti-cgt-c6000_8.5.0.LTS.out` | 120 | 136 |
| `b_ti1-O2.out`, `b_ti2-O2.out`, `b_ti3-O2.out`: `fir`, `dot16` | 2984890, 2010640048 | 2224500, -1572130692 |
| `b_ti1-O0.out`, `b_c90-O2.out`, `b_cpp11-O2.out`: `fir`, `dot16` | 2224500, -1572130692 | 2224500, -1572130692 |

Under 1.12 the six `bench` builds print the same sixteen lines.

**Built afresh**, not from the audit's files: `d16.c` and `bench.c` compiled by each cl6x, linked by lnk6x 1.10 with
`rts6xd.lib` (`d16` with a c90-built `d16n.c`), `bench` compared with a fresh c90 -O2 build. The same for all three
compilers:

| cl6x options | `d16` 1.11 / 1.12 | 16-bit LDNW/STNW/LDNDW/STNDW in `bench` | `bench` under 1.11 | `bench` under 1.12 |
|---|---|---|---|---|
| `-O2` | 120 / 136 | 3 | differs | same as c90 |
| `-O2 -ms3` | 136 / 136 | 0 | same | same |
| `-O3` | 120 / 136 | 1 | differs (`dot16`, `dotf`) | differs in `dotf` only: 33493.152 for 33493.160 |
| `-O3 -mf5` | 120 / 136 | 1 | differs (`dot16`, `dotf`) | differs in `dotf` only |
| `-O3 --fp_reassoc=off` | - | - | differs | same as c90 |

The `dotf` line at -O3 is not this package's matter: it is cl6x adding the floats in another order (its
`--fp_reassoc` is on by default), it is the same under 1.11, and with `--fp_reassoc=off` the -O3 builds of all three
compilers print c90's sixteen lines under 1.12.

**The two 16-bit forms TI's assembler would not write for me** (see note 1), `LDNDW *ptr(src1)` and `STNDW *ptr(src1)`
(`d_dinddw`): made by changing two halfwords of a copy of `forms.obj` (0xa71c to 0xa51c, 0xb764 to 0xb574); dis6x of
all three compilers reads them `LDNDW.D1T1 *A6(A5),A1:A0` and `STNDW.D1T2 B7:B6,*A6(A5)`. Both read and write at
`ptr + src1`, unscaled and unrounded, on addresses 0 to 3 past a word, under 1.11 and 1.12 alike. These rows had the
flag already; the fix needed nothing there.

**More 16-bit forms than the test holds**, in a probe of my own assembled by the three cl6x (the same instructions
from each): B-side pointers, both cross paths, counts of 2 and 3 (`LDNW *B5[3]`, `*B5++[2]`, `*--B5[2]`,
`LDNDW *B5++[2]`, `*--B5[2]`, `STNW *B5[3]`, `*B5++[2]`, `STNDW *B5++[2]`, `*--B5[1]`), on addresses 0 to 3 past a
word, each checked against a byte-by-byte reading: 0 wrong under 1.12.

**Nothing else moved.** RTS6x on the C6747, `c6747.ps1 -Bin T12`: 38 of 38. The examples: see section 6.

## 2. Version and MANIFEST - APPROVED

- `main.cpp` answers `sim6747 1.12 - TMS320C6747 simulator, runs .out`; the rebuilt program and the branch's
  `GRIDEd` copy both print it. `toolchain\MANIFEST.md`'s row says 1.12 with the same words.
- No other place in the tree states sim6747's current number. `docs\GRIDE_Help.html`'s table is per Setup, and no
  Setup was made; its 1.10.36 row rightly stays at 1.11.
- 1.12 is the number the plan gives WP1.2, after WP1.1's 1.11.

## 3. The new test - APPROVED WITH NOTES

**It catches the fault and passes when mended.** `debug.ps1`:

| Tools | timer-read | unaligned |
|---|---|---|
| `T12` (1.12, rebuilt here) | as expected | as expected (about 10 s of the 60 s allowed) |
| the branch's `GRIDEd\x64\Release` (1.12) | as expected | as expected |
| `T11` (1.11) | as expected | DIFFERS: 81 WRONG lines, `81 wrong`, exit 1 |

The 81 under 1.11 are 19 for each compiler's object (4 sums, then 5 at each of the three addresses) and 24 for
`forms.asm` (8 at each address). Every one is in a form the fix mends; the LDNDW and STNDW forms that had the flag
are not among them. Each of the ten mended rows is seen on its own: the four LDNW forms and LDNDW's two by a line
each, STNW's four by one comparison of memory in which each form writes a word of its own.

**It covers TI's compact forms**, with the exception of note 1. dis6x on the committed objects:

| Object | 16-bit forms in it | 32-bit |
|---|---|---|
| `t822.obj`, `t8313.obj`, `t850.obj` (the same in each) | LDNW `++` (4), `[reg]` (1), `[ucst]` (1); STNW `[ucst]` (2); LDNDW `(ucst)` (1) | LDNW 1, STNW 1, LDNDW 3, STNDW 1 |
| `forms.obj` | LDNW `[ucst]` (2), `[reg]`, `++`, `--`; STNW `[ucst]`, `[reg]`, `++`, `--`; LDNDW `(ucst)` (2), `++`, `--`; STNDW `(ucst)`, `++`, `--` | none |

`forms.asm` assembles to the same instructions with each of the three cl6x, as its head says.

**The committed objects are what the sources give.** `ti-src\build.cmd`, run on a copy: exit 0, and the four objects
disassemble to exactly the committed ones (dis6x, every line). The test passes with the rebuilt objects in place of
the committed ones. See note 3 for why the files themselves are not identical.

**The reference is independent**: `main.c` (c90, 32-bit instructions from asm6x) reads and writes memory a byte at
a time, and its `fir` and `dot16` are bench.c's C.

### Note 1 - "every 16-bit form" is fourteen of the sixteen

The table has sixteen 16-bit rows for the four mnemonics, four formats each. `forms.asm` holds sixteen
*instructions* but fourteen forms: the register-indexed doubleword form (`d_dinddw`: `LDNDW *ptr(src1)`,
`STNDW *ptr(src1)`) is in neither `forms.asm` nor the cl6x objects (their `ldd_ind` is 32 bits). `main.c` itself
says "STNDW, its three forms". The words "every 16-bit form of LDNW, STNW, LDNDW and STNDW" stand in `forms.asm`'s
head, `main.c`'s head, `debug.ps1`'s help, the commit message and the design log's row ("sixteen of them").

It does not weaken the fix: the two rows had the flag before, and they read and write right (section 1). TI's
assembler did not write them in 16 bits for me in several arrangements, which may be why they are absent.

Either say so (for example "every 16-bit form but the register-indexed doubleword one, which TI's assembler leaves
in 32 bits"), or add them. If added, a halfword by hand is the only way I found.

### Note 3 - the objects are not rebuilt byte for byte, and carry the building folder's path

A rebuild differs from the committed files in size (`forms.obj` 5628 for 5680 bytes here) because cl6x writes the
absolute path of the build into the object: the committed ones hold
`D:\gra\Claude Test\GRIDE3-sim\toolchain\TI\SIM6747\tests\unaligned\ti-src` and the compilers' include paths. So
"rebuilds them" in the design log is true of the instructions, not of the bytes, and a later rebuild will show as a
change in git with no change of code. Worth a line in `build.cmd`. The path names a folder of this machine; whether
that matters in the repository is the user's call.

A small thing in the test's output: the check named `"fir at +2"` prints as `fir at +2 at +2` when it fails.

## 4. `debug.ps1` - APPROVED WITH NOTES

- Backward compatible: `timer-read` (`# project: c6747-timer`) passes as before with 1.11 and 1.12. A name without
  `./` still means a folder of `examples\projects`.
- `# project: ./unaligned` resolves beside the script; the objects are copied and linked first, then `main.c` is
  compiled by c90 and added. The session and comparison are unchanged.
- The help text describes the new first line and the new test correctly.

### Note 2 - an object with the name of a source is linked twice

`$objs` now starts with every `.obj` in the folder, and each `.c` and `.asm` then adds `<name>.obj` again. A
left-over `main.obj` in `tests\unaligned` (from building there by hand) fails the test with a message that does not
point at the cause. Reproduced on a copy of the tests folder:

```
unaligned: lnk6x: symbol redefined: main, in main.obj and in main.obj
0 of 1 sessions as expected
```

`.gitignore`'s new line lets every `.obj` of that folder into git, `main.obj` included, so such a file would also
show as untracked and could be committed. And `-Include *.obj` now applies to example projects too: an object left
in the root of an example's folder would be linked into its session (none is there today).

Suggested, small: take only the objects that have no source of the same name (or list the objects once), and
consider naming the four files in `.gitignore` rather than `*.obj`.

## 5. The design log's row - APPROVED WITH NOTES

The row is the last of the table, well formed, and its statements were checked one by one:

| Statement | Found |
|---|---|
| `dot16` over sixteen shorts 2 past a word gave 120 under 1.11 with each cl6x | True, on the d16 fixture and on fresh builds |
| `bench.c`'s `fir` and `dot16` differed from TI's -O2 objects | True |
| Ten rows lacked the flag; their 32-bit forms and the other 16-bit LDNDW and STNDW rows carry it | True |
| The generator is not in the tree; the table's head says the rows were mended by hand | True |
| cl6x's -O2 code has 16-bit LDNW, STNW and LDNDW | True, all three compilers |
| `forms.asm` has every 16-bit form, sixteen of them | **Fourteen forms in sixteen instructions** (note 1) |
| Each function a section of its own, so that TI's assembler compacts all of them | True: no 32-bit one is left in `forms.obj` |
| Addresses 1, 2 and 3 past a word; byte-by-byte reference in c90-built `main.c` | True |
| `build.cmd` rebuilds the objects | True of the instructions, not of the bytes (note 3) |
| 81 wrong under 1.11, each in a mended form; none under 1.12 | True |
| lnk6x 1.10 does not read `R_C6000_ALIGN` ("relocation type 253 is not handled") | True: reproduced with a `.align` in `.text` |
| d16 gives 136 with each cl6x's -O2 object | True |
| `bench.c` the same from the six builds | True |
| RTS6x's C6747 tests 38 of 38; debugger tests 2 of 2 | True |
| The examples, 112 builds, all built and printing what Black's build prints | 112 of 112 built here; the comparison with Black's build could not be repeated (section 6) |

In the test under 1.11, cl6x 8.3.13's and 8.5.0's `dot16` print 151265521, not 120 (the second array sits where the
rounded read finds other data); the row's 120 is the d16 fixture's and is right there.

## 6. The examples

`run-examples.ps1 -Tools T12 -Examples examples\projects`: `112 builds: 112 built, 0 failed`; 110 programs end with status 0 and
compilerpp's two with 2.

The row's "every program printing what Black's own build prints" I could not repeat: on this run the script found no
program of Black's to compare with ("0 programs with the same output as Black's, 0 that differ, 112 Black has no program
for"), the work folders' names following the worktree's. In its place, each of the 56 C6747 programs the run built was
run under sim6747 1.11 and under 1.12: the same output and the same exit status from both, all 56 (compilerpp's 2
included). The 56 Windows programs do not meet the simulator. So no example moved with this change.

## Commands, for a second look

```
MSBuild toolchain\TI\SIM6747\sim6747.vcxproj -p:Configuration=Release -p:Platform=x64 "-p:SolutionDir=<worktree>\\" -p:SolutionName=GRIDE3
toolchain\TI\SIM6747\tests\debug.ps1 -Bin %TEMP%\wp12-review\T12        (2 of 2)
toolchain\TI\SIM6747\tests\debug.ps1 -Bin %TEMP%\wp12-review\T11        (1 of 2; 81 wrong)
toolchain\TI\RTS6x\tests\c6747.ps1 -Bin %TEMP%\wp12-review\T12          (38 of 38)
common\compile\tests\run-examples.ps1 -Tools %TEMP%\wp12-review\T12 -Examples examples\projects -Work %TEMP%\wp12-review\examples-work
sim6747 --run <the audit's d16_*.out and b_*.out>, with 1.11 and with 1.12
cl6x -mv6740 --abi=eabi -O2 | -O3 | -O2 -ms3 | -O3 -mf5 | -O3 --fp_reassoc=off, d16.c and bench.c, each of the three compilers
dis6x on the committed and the rebuilt objects
```

The probes are in `%TEMP%\wp12-review\probe` (`probe.asm`, `main.c`; `fpatch.obj`, `m2.c`) and `%TEMP%\wp12-review\fresh`.

## After the review: the corrections, made by the reviewer in the commit that carries this file

The coordinator asked for the notes to be mended on the branch. The fix itself (`C6xOpcodes.inc`, `main.cpp`,
MANIFEST) and the committed objects are untouched.

| Note | Change |
|---|---|
| 1 | The wording, not the test: `forms.asm`, `main.c`, `debug.ps1`'s help and the design log's row now say fourteen of the sixteen 16-bit forms, all but the register-indexed doubleword one, which TI's assembler writes in 32 bits. The check `"fir at +2"` is named `"fir"`, so a failure prints `fir at +2`. |
| 2 | `debug.ps1` leaves out a folder's object that has a `.c` or `.asm` of its name there. `.gitignore` names the four committed objects in place of `*.obj`. |
| 3 | `build.cmd` says cl6x writes the build's path into an object, so a rebuild has the same instructions and other bytes. The design log's row says the same. |

Checked after the changes, with `%TEMP%` set to a folder of this review's own:

- `debug.ps1` with the branch's `GRIDEd\x64\Release` (1.12): 2 of 2.
- The same with a left-over `main.obj` put into `tests\unaligned`: 2 of 2 (it failed with "symbol redefined: main"
  before), and git does not list the file.
- `debug.ps1 -Bin T11` (1.11): `unaligned` differs, 81 wrong, as before.

On the examples (section 6): the coordinator's own run of `run-examples.ps1` on this branch, where Black's programs
are at hand, said "112 builds: 112 built, 0 failed; 112 programs with the same output as Black's, 0 that differ, 0
Black has no program for". That statement of the design log's row stands; the 56-program comparison of 1.11 with
1.12 above is beside it.
