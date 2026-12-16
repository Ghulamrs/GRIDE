# The three compilers reviewed - Fable 5.2's findings and what Opus 5.5 did with them, 2026-12-15

The user's scheduled task of 2026-12-15: "Ask Fable 5.2 to review all the three compilers, against the changes made
in last 5 versions critically and pass back the report to Opus 5.5 to mend if required, and then create a new
installer as well as Complete Binary Free Source Code Zip ... Also create a version by version change log/report from
the very start ... and add it to the end of the Help document as an Appendix."

Branch `review/compilers-2026-12-15`, taken from `setup-1.10.32` (which holds the unreleased Setup 1.10.32 with asm6x
and lnk6x 1.8; the lnk6x fix branch the task names had already been merged into main as 3a6c8bc and pushed). So the
new Setup is **1.10.33**, not 1.10.32: 1.10.32 had been built on that branch but never handed out.

## The review

Fable 5.2 (`claude-fable-5-2`) reviewed, read-only, cpp11 1.96-2.1, c90 1.12-1.16 and shalimar's last five commits,
with the diffs (`git log -p` per folder), the development log, the Help, MANIFEST and the test suites, and ran the
built tools and Microsoft's cl on small probes. It was given no conclusions of mine. It took TI's cl6x to be absent and
ran nothing on it - wrongly. **Correction of 2026-12-16:** three are installed, off the PATH: cl6x 8.2.2 (CCS 7.4,
`C:\ti\ccsv7`), 8.3.13 (`C:\ti\ccs2002`) and 8.5.0 LTS (`C:\ti\ccs2100`). Items 7, 13 and 15 were checked on all
three that day; see "Left out, and why". Its report found 16 items; each was confirmed here before anything was changed. Fable's report itself, as it gave it (probe files named in it were in this run's scratch folder), is beside this one: `compiler-review-2026-12-15-fable.md`.

| # | Compiler | Finding (Fable's) | Verdict | Done |
|---|---|---|---|---|
| 1 | cpp11 | `(D *)pb`, `(D &)*pb`, `DP(pb)` from a second base not adjusted - wrong code ([expr.cast]/4) | confirmed (cl: `0 0 0 0 0 4`, cpp11 2.1: `4 0 4 ...`) | fixed, 2.2 |
| 2 | c90 | old-style `char`/`short`/`float` parameters not converted on entry (C90 6.7.1) - wrong values | confirmed (`257 65537 4 4`) | fixed, 1.17 |
| 3 | c90 | `()` is `(void)` in pointers, typedefs, members (C90 6.5.4.3) | confirmed | fixed, 1.17 |
| 4 | c90 | non-static `inline` in a header: two files fail to link | confirmed | fixed, 1.17 (each file's own, C99 6.7.4/7) |
| 5 | c90 | `&*pf` is the address of the variable pf - wrong code; `& &f` accepted | confirmed | fixed, 1.17 |
| 6 | c90 | a static object not in scope in its own initialiser | confirmed | fixed, 1.17 |
| 7 | c90 / cpp11 | macro redefined: c90 silent against a `-D` and inside string literals; cpp11 refuses where c90 warns | the c90 half confirmed | c90 fixed (warns, 1.17); **cpp11's refusal left** - see below |
| 8 | cpp11 | constructor template inherited through two using-declarations not found | confirmed | fixed, 2.2 |
| 9 | c90 | `(int *)0x1000 + 4` refused as a static initialiser, which cpp11 and cl take | confirmed | fixed, 1.17 |
| 10 | c90 | a parameter declared as a function refused (C90 6.7.1) | confirmed | fixed, 1.17 |
| 11 | c90 | `inline` accepted on objects, members, parameters, typedefs; `int inline;` refused; manual says no inline | confirmed | inline on non-functions refused, 1.17; `int inline` left (a keyword since 1.15, as cl and TI's relaxed mode); documented |
| 12 | shalimar | the driver's own C6747 link asks TI's lnk6x and rts6740 | confirmed | fixed, 1.4 |
| 13 | c90, cpp11 | a direct call of an `interrupt` function lands on its IRP return | observed; Fable's authority weak | **not changed** - see below |
| 14 | cpp11 | cl's name for `template <class T> void t(volatile T)` at a pointer T drops the R/Q/S | confirmed against cl | fixed, 2.2 |
| 15 | c90 | implicit `int` refused | confirmed, a choice made before | **not changed** - see below |
| 16 | docs | shalimar `-h` text; RIDE manual chapters 7, 15, 16, 17 behind the programs; cpp11's "'asm' is not supported yet" | confirmed | shalimar usage and cpp11's message fixed; C90 and C++11 reference pages say what the manual does not; RIDE_Manual.html left as RIDE 5.17's |

Found on the way, beside finding 4: **on Windows every c90 function was public**, `static` ones too - MASM makes a PROC
public unless told otherwise, and c90 never said `OPTION PROC:PRIVATE` (cpp11 does). Two files with a
`static int h(void)` each failed to link with LNK2005. Fixed in c90 1.17; the `inline2` test covers it.

## What changed

**cpp11 2.2** (`Version.h`):
- `parser\ParserOperator.cpp` `cCastDowncast`, used by the C-style cast and by the functional cast
  (`ParserExpr.cpp` `functionalCast`): a base-to-derived pointer or lvalue reference walks back by the base's offset,
  null kept null, refused through a virtual base as static_cast is.
- `parser\ParserTemplate.cpp` `instantiateViableMemberTemplatesUnder`: a base that itself inherits constructors is walked.
- `parser\ParserTemplate.cpp` `instantiate`: cl's name from the parameters as written (`manglingType`), taken before
  the pattern's reading replaces them. `??$t1@PEAH@@YAXREAH@Z`, `...QEAH@Z`, `...SEAH@Z`, as cl.
- `parser\Parser.cpp`: `asm` moved from "not supported yet" to "implemented, but cannot be a name".

**c90 1.17** (history above `cc1Version` in `Driver.cpp`):
- `Parser.cpp` `oldStyleParameters`: a hidden slot of the promoted type, the name a local of the declared type, assigned on entry.
- `Type.h`/`Type.cpp`: a function type carries "no parameter information"; `Parser::functionTypesAgree` is C90's
  compatibility rule for it (same return type, the prototype neither variadic nor with char/short/float parameters);
  calls through such a pointer are unchecked and promoted.
- `Parser::functionParameter`: `int f(int)` as a parameter is `int (*)(int)`.
- `&*pf` is pf; `& &f` refused.
- statics (file scope and block) declared before their initialisers are read.
- `Parser::foldIntegerAddress`: an integer-constant address plus or minus an integer constant.
- `inline`: allowed only in a declaration's specifiers (`inlineAllowed_`), refused unless a function is declared;
  a definition whose declarations in the file are all `inline` without `extern` is the file's own.
- `Preprocessor.cpp`: a definition against a `-D` or built-in is said; string and character literals compared exactly.
- `backend\Masm.cpp`: `OPTION PROC:PRIVATE` before the PUBLIC list.

**shalimar 1.4** (`runtime\ShalimarVersion.h`; shmrt numbered with it, its source unchanged): `src\Driver.cpp`
`finishTi` takes lnk6x and `lib\tms6747\rts6x.lib` beside shalimar unless SHALIMAR_TI/SHALIMAR_TILIB name TI's;
the usage names shalimar, `.shl` and "the Shalimar language compiler".

### Tests (expected outputs from Microsoft's cl, run through vcvars64)

- c90: `tests\cases\review17.c` (findings 2, 3, 5, 6, 9, 10), `inlineA.c` + `inlineB.c` + `inl.h` (4 and the
  static functions), `refused.c` / `refused2.c` (7, 11, 5's `& &f`), in `run-c90.ps1`, Windows and the C6747.
- cpp11: conformance `pos\p199\p199\dc01_c_style_downcast_through_a_second_base` (1) and
  `ic01_constructor_template_inherited_through_two_levels` (8), in `cases.tsv` and both baselines.
- Finding 14 was checked by comparing the symbols in cpp11's assembly with cl's; there is no automated case.
- Finding 12: a program using twelve of C's functions through shalimar's wrappers built with
  `shalimar --target=tms6747` and ran on sim6747 with the same output as its Windows build (strcmp's positive value
  aside: 55 there, 1 on Windows, both C's answer). shalimar has no test suite of its own.

## Left out, and why

- **7, cpp11's half**: cpp11 refused a program's macro defined twice differently, where c90 and cl warn; left for the
  user. *2026-12-16:* all three cl6x warn ("incompatible redefinition of macro") in C and C++ and go on; on the user's
  "Yes, as TI" cpp11 2.3 warns and takes the later definition.
- **13**: a direct call of an interrupt routine. Not changed. *2026-12-16:* all three cl6x compile it without a word,
  even with --issue_remarks, as a plain CALLP to a routine that returns through IRP - what c90 and cpp11 do. The
  decision stands, with TI's compilers behind it.
- **15**: implicit `int`, refused by c90 on purpose. *2026-12-16:* all three cl6x take it with a warning ("explicit
  type is missing"), in C and - with a storage class or a qualifier, or at namespace scope - in C++; on the user's
  "Yes, as TI" c90 1.18 and cpp11 2.3 take it the same way.
- **11's `int inline = 3;`**: refused, as cl refuses it, now that inline is taken (1.15); the C90 reference page says so.
- **16, RIDE_Manual.html**: it is RIDE 5.17's manual as shipped; the C90 and C++11 reference pages that open it now
  say what GRIDE's compilers have beyond it. The Shalimar reference had nothing out of date that the review named.

## Regression

All run on the full Rebuild's tools (GRIDEd\x64\Release; the solution build put the new compilers in all three
outlooks' folders), 2026-12-15:

| Suite | Result |
|---|---|
| cpp11 conformance, x86_64-windows (-O0, -O2) | 2107 cases: pos -O0 1201 pass; pos -O2 1200 pass, 1 "differs" = q200/limits/b34_placeholders_10, "could not start: ... Access is denied" (this machine, as known); neg 906 refused at each level. 0 fixed, 0 real regressions against the baseline |
| cpp11 conformance, tms6747 (-O0, -O1, -O2) | 2107 cases: at each level pos 1145 pass, 50 differs, 3 link-fail, 3 refused; neg 905 refused, 1 accepted - all as the baseline: 0 regressed, 0 fixed |
| c90, run-c90.ps1 (Windows and C6747) | 44 checks, all ok ("c90: as expected"), the 3 new cases included |
| RTS6x, c6747.ps1 | 38 of 38 runs as expected (rts6x.lib) |
| common\compile\tests (compile-tests.exe) | 277 checks, 0 failed |
| examples, run-examples.ps1 | 112 builds: 112 built, 0 failed; 112 programs with the same output as Black's |
| Fable's probes | every confirmed finding's probe gives cl's answer on Windows, and the C6747 runs give the same |

## Setup and source

- Setup: GRIDE3.sln -t:Rebuild, Release x64: 0 errors; "104 of 104 ICEs run; 0 errors, 0 warnings, 0 failures".
  `installer\dist\GRIDE-Setup-1.10.33.msi`, 34,734,080 bytes. Black 1117 files, Grey 1117, White 1118, Examples
  625. The staged Black, Grey and White each have setup.txt "GRIDE Setup 1.10.33" and answer cpp11 2.2, c90 1.17,
  shalimar 1.4, asm6x 1.8, lnk6x 1.8. Its File table holds 3,978 files, the same names and components as 1.10.32's.
- Version numbers moved by `bump-1.10.33.js` (split/join, an expected count for each edit) in SetupVersion.h,
  Setup.vcxproj, build-setup.ps1, the Help's table, the design diagrams (also mending sheet 14's stale "RTS6x 1.7" to
  1.10), the RTS6747 reference, the solution svg and README; the pptx's slide and notes through System.IO.Compression.
- Commit 71dad6e on review/compilers-2026-12-15 (this report is the commit after it).
- Source: `GRIDE3-source-71dad6e-2026-12-15.zip`, 12,638,490 bytes - `git archive -9`, prefix
  `GRIDE3-71dad6e/`, with SOURCE-CONTENTS.txt, less the two mathx libraries and the pptx: 6,631 of the commit's
  6,634 files and the note. Unpacked into a fresh folder under %TEMP% (gride-trial-4IGu9p) and built there: 0 errors,
  the msi validated (104 ICEs, 0 errors, 0 warnings), the same tool versions; its Examples 623 files, the Setup's 625.
- Both copied into `D:\gra\My Documents` and compared byte for byte (identical); the previous pair there,
  GRIDE-Setup-1.10.31.msi and GRIDE3-source-3355f66-2026-12-15.zip, removed. `GIT Test` untouched: it still holds
  the 1.10.31 pair.

## Version history appendix

`docs\GRIDE_Help.html` ends with "Appendix: version history" (anchor `version-history`, linked from section 4, the
Help having no contents list): one row per Setup from 1.0.0 to 1.10.33, the versions that moved and what changed,
from `git log`, each Setup commit's own Help table, the development log and the tools' histories. Where it is
incomplete is stated there: the toolchain's numbers before 2026-10-16, cpp11 before 1.24, the Help's table lagging at
1.6.0-1.6.1 and 1.10.26/1.10.28, damaged at 1.10.12/1.10.15/1.10.16.

## Not done

- Nothing merged into main and nothing pushed. GIT Test is untouched.
- The msi was not installed and `installer\test-setup.ps1` not run (the user runs it).
- No GUI test of the outlooks (no GUI change was made).
- Nothing was run on TI's cl6x or real hardware.
