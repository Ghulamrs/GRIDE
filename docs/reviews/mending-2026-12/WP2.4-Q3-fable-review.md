# Q3 ("xmm0-xmm15 only") - review of c9b2985 by Fable 5.2, 2026-12-17

Reviewed: `git diff aea7058 c9b2985` in the worktree of branch fix/assembler-word-names, with the tools built from it (c90 1.22, cpp11 2.6). The review changed nothing; what was corrected after it is in section 8. Paths under `fableq3\` are the review's scratch folder and are not kept.

**Overall: APPROVED WITH NOTES.** No fault found in the compilers. Four small notes on documents and tests (N1-N4); one fault that is older than this commit and not its business (P1).

## 1. The code - APPROVED

`isRefusedRegister` (both `Masm.cpp`, identical): `xmm` + 1 or 2 digits, no leading zero in two digits, value <= 15, on the lower-cased name. `std::stoi` only ever sees 1-2 digits. No other code refers to the old families: `git grep` over c9b2985 for `isVectorOrSystemRegister`, "name of an x64 register", "other than a general or segment register" finds only the earlier review document.

Boundary, each name alone as a function (`c90 -S`; cpp11 `extern "C"`, `-S`):

| | refused with the new message | built |
|---|---|---|
| c90 | xmm0 ... xmm15 (all 16) | xmm16 ... xmm31 (all 16) |
| cpp11 | xmm0 ... xmm15 (all 16) | xmm16 ... xmm31 (all 16) |
| c90 `-arch tms6747` | none | xmm0 ... xmm31 |

Also refused: `XMM15`, `Xmm9`, `xMm7`-style spellings, statics (`static int xmm0(void)`, `static int XMM15`), an imported `extern int xmm7(int)`. Built, as they should be: `xmm00`, `xmm01`, `xmm015`, `xmm010`, `xmm000`, `xmm0015`, `XMM00`, `XMM015`, `xmm32`, `xmm100`, `xmm`, `xmm1a`, `xmm16a`, `xmm_0`, `_xmm0`, `xmm0_`. `xmm0` as a local, parameter, member, tag, typedef, enumerator, label, static local, or an extern declared and never used builds (not a symbol).

## 2. Every other register's name builds - APPROVED

Ten lines each: c90 through ml64 at -O0, -O2, -g; c90 `-S` + GRIDE's masm (Release `-O2`; Debug `-g -masm=masm`, `masm -g`); cpp11 `-masm=masm` at -O0, -O2, -g; cpp11 `-masm=ml64` at -O0, -O2 (cpp11 has no `-g` with ml64, by its own message). Every program also does float and double arithmetic in both files, so xmm registers are written beside the names. Output compared with the expected sum.

| program | names | result |
|---|---|---|
| A0, A1 | all 134 listed register names other than xmm0-xmm15 (bnd0-3, cr*, dr*, k0-7, mm0-7, tmm0-7, xmm16-31, ymm0-31, zmm0-31) plus 36 near-names (`xmm00`, `cr1`, `dr4`, `tr3`, `tr6`, `st`, `st0`, `k8`, `ymm32`, ...); defined in a.c, used from b.c; A0 odd names objects and even functions, A1 the reverse | 10 of 10 ok, both |
| U0, U1 | upper and mixed case: `XMM16 Xmm31 YMM0 Ymm15 ZMM0 zMM31 K1 K7 CR0 Dr7 MM0 TMM0 BND0 XMM XMM00 XMM015 ST Xmm1A` | 10 of 10 ok, both |
| S0, S2, S3 | the same as statics in one file | 10 of 10 ok, each |
| D1 | zeroed object `ymm0`, array `zmm1`, `double k2`, `float mm3`, struct `cr4`, string `dr6`, functions `k1`, `double ymm15(double,double)`, `float tmm7(float)`, addresses in initialisers (`int *bnd0 = &zmm1[2]`, `int (*xmm31)(int) = k1`, `struct P *zmm0 = &cr4`), `const int cr8`, statics `YMM1[3]`, `double XMM16`, a table of `k1`, a switch; expected output taken from cl | 10 of 10 ok |
| p1.cpp | cpp11, C++ linkage: `int ymm0`, `int k1(int)`, `n::zmm0`, `n::cr0`, `static int xmm16`, `S::ymm1`, member `xmm0`, local `xmm2`; masm and ml64, -O0/-O2, masm -g | as expected |

Source search: neither back end writes ymm, zmm, tmm, bnd, mm, k, cr, dr, tr or xmm16+ anywhere (`grep` over both `src` trees). Should a file ever write such a word, the general rule (`written_` / `clashesWithWritten`) still renames or refuses, so the removed check leaves no hole.

## 3. The message - APPROVED WITH NOTES

c90: `'xmm0' is one of the registers xmm0-xmm15, which Windows code carries floating-point values in, and c90 refuses those sixteen as names of functions and objects - give it another name`. cpp11 the same, "in the MASM spellings", ending with `-masm=gnu`. True; the name is printed as written (`'XMM15'`); `-masm=gnu` does take them (checked, p3/p5).

- **N1 (cpp11, wording, as before this commit):** a name with C++ linkage that is not static is mangled and builds: `int xmm0 = 1; double xmm1(double); namespace n { float xmm15; }` compile and run with masm and ml64 (prints `1 5 3`). The message's "names of functions and objects" is wider than what is refused (C-linkage names and file statics). `Cpp11_Reference.html` puts the sentence under "a C-linkage name", which is right. The old message had the same breadth; no change required.

## 4. Tests - APPROVED WITH NOTES

- `run-c90.ps1 -Bin x64\Release`: all 34 asmwords lines ok, including the 8 new ones; ends `c90: as expected`, exit 0.
- `run-conformance.ps1 -Filter ^q206`: pos pass=3, neg refused=1 at -O0 and -O2; 0 regressed.
- `run-conformance-c6747.ps1 -Filter ^q206`: pos pass=3, neg accepted=1 at -O0, -O1, -O2; 0 regressed.
- `masm-words\run-files.ps1`: `masm-words: as expected`.
- `42 52 7` is right by hand (7+35+0; 3+...+10; 2*4-1), and both `.expected` files hold it.
- **N2:** the upper edge of the refusal is not tested. The neg case has `xmm0` and `xmm15` in one file, and the compiler stops at `xmm0`; c90's case has `xmm0` only. A compiler refusing xmm0-xmm9 only would pass every suite. (Measured here: all 16 are refused, section 1.) A one-name case with `xmm15`, or a message check, would close it.

## 5. Documents - APPROVED WITH NOTES

`C90_Reference.html`, `Cpp11_Reference.html`, the design-log row, both history notes (`Driver.cpp`, `Version.h`), the plan's C4 row and Q3 answer agree with the behaviour measured. "134 listed register names" is right (counted from `MasmReservedWords.inc`).

- **N3:** `toolchain\Compilers\C++Optimize\tests\conformance\README.md` line 59 still counts set q206 as `2 + 1`; with an03 it is `3 + 1` (the runner: pos pass=3).
- **N4:** `tr3` is no word of ml64's and is not in `MasmReservedWords.inc` (nor is any `tr*`), so it is not given up: the OPTION line of asmwordsreg2a.c and of an03 is `OPTION NOKEYWORD:<K7 bnd1 cr0 dr7 k1 mm1 tmm0 xmm16 ymm2 zmm31>`. Yet the design-log row names `tr3` among "the other 134 listed registers' names ... given up", and the comments of an03.cpp, asmwordsreg2a.c and run-c90.ps1's header count "test registers" among those given up with OPTION NOKEYWORD. It builds all the same, as an ordinary name; only the wording is off.

Versions unchanged (c90 1.22, cpp11 2.6), as intended.

## 6. Line endings and scope - APPROVED

CR/LF byte counts of every changed file, parent blob / commit blob / working tree, with `git ls-files --eol`:

- `README.md`, `cases.tsv`, `baseline.tsv`, `baseline-c6747.tsv`: CR=0 in all three (i/lf w/lf); the three .tsv go from 2128 to 2129 LF.
- `C90_Reference.html`, `Cpp11_Reference.html`, the q206 `.cpp`/`.expected` (attr -text): CRLF in blob and tree (CR = LF), as their siblings an01/an02.
- All others (i/lf, w/crlf): blob CR=0, working tree CR = LF. New c90 cases match their siblings `asmwords*.c`.
- Every file ends with a newline. `git diff --check` reports only the CRs of the CRLF-stored files.

20 files changed, all of them this package's; nothing else touched (`git diff --stat`).

## 7. Older than this commit, not part of it

- **P1:** two names of one file that differ only in case stop ml64 - `static int foo(...)` beside `static int FOO(...)`, or `int foo` beside `int FOO(int)`: `error A2005: symbol redefinition`. So `k1` beside `K1`, or `ymm0` beside `YMM0`, fails through ml64 (c90's own line and `cpp11 -masm=ml64`) and builds through GRIDE's masm. It is the same with any names and with main's c90 1.19, so it is not a register matter and not this commit's. Reproducer: `C:\Users\gra\AppData\Local\Temp\claude\s\026830019871\scratchpad\fableq3\h\s1.c` (`c90 s1.c -o s1.exe`).

## 8. What the commit after this review corrected

Made by the reviewer on fix/assembler-word-names, on top of c9b2985; no compiler source changed, so nothing was rebuilt and the versions stay c90 1.22, cpp11 2.6.

- **N2, corrected:** the upper edge is tested. c90: `cases\asmwordsreg15.c` (`xmm15` alone) in `run-c90.ps1` - refused on Windows with `'xmm15' is one of the registers xmm0-xmm15`, built for the C6747. cpp11: `neg\q206\masmneg\an02_xmm15_alone_as_an_extern_c_name.cpp`, a row in `cases.tsv`, frozen with `-Freeze -Filter ^q206/masmneg/an02` as "refused" in `baseline.tsv` and "accepted" in `baseline-c6747.tsv`. No further positive case was added: `xmm16`, the first name past the edge, is in an03 and asmwordsreg2a.c already.
- **N3, corrected:** the README counts q206 as `3 + 2`, and its 2.6 paragraph names both neg cases.
- **N4, corrected:** the design-log row, an03.cpp, asmwordsreg2a.c and run-c90.ps1's header say that `tr3` is no word of ml64's, is not given up and builds as an ordinary name; `tr3` stays in the test programs.
- **N1, left:** the cpp11 message is unchanged. Making it exact ("C-linkage names and file statics") would lengthen it and need a rebuild, and the reference already says "a C-linkage name".

Tests after the corrections: `run-c90.ps1 -Bin x64\Release` ends `c90: as expected` (163 lines, all ok, the two xmm15 lines among them); `run-conformance.ps1 -Filter ^q206`: pos pass=3, neg refused=2, 0 regressed; `run-conformance-c6747.ps1 -Filter ^q206`: pos pass=3, neg accepted=2 at the three levels, 0 regressed.

**Follow-up, not done here - P1:** names of one file that differ only in case stop ml64 (section 7). It wants a decision of its own - ml64's `/Cp` on c90's and cpp11's ml64 line, or `OPTION CASEMAP:NONE` in the generated text - and a check that RTS and the examples still build with it.
