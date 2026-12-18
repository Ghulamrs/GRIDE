# Audit 3 - the compilers: c90 1.18 and cpp11 2.3, Windows x64 and TMS320C6747 - Fable 5.2, 2026-12-16

Read-only audit of `D:\gra\My Documents\GRIDE3` at 4cbb33c (Setup 1.10.35). Nothing in the tree was edited, built or committed.
Tools run: `GRIDEd\x64\Release` - `c90.exe` 1.18, `cpp11.exe` 2.3 (built 16-12-2026 11:43), `asm6x`, `lnk6x`, `sim6747`, `masm`, `link`;
Microsoft cl (VS 2022, 14.44, x64) as the reference; TI's cl6x 8.2.2, 8.3.13 and 8.5.0 LTS (all three, where a question turned on TI).
Every probe is under `C:\Users\gra\AppData\Local\Temp\claude\890398d87dd2c622\efc6ab99-87f9-45e5-bcbd-55ad5df7bc06\scratchpad\audit\w3`
(folder or file named per finding).

"Confirmed" = I ran the tools on the input shown and saw the result quoted. "Reading" = from the source only.

Counts: **wrong code 5** (1-5), **crash 1** (6), **refused valid code 11** (7-17), **weak 6** (18-23), **note 5** (24-28).

How the wrong-code faults were found: a random C program generator (`w3\fz\gen.js`, defined behaviour only: unsigned or guarded
arithmetic, guarded division, masked shifts and indexes), each program built by cl (the reference), by c90 at -O0/-O2 and by
cpp11 `-xc++` at -O0/-O1/-O2, for both targets (`w3\fz\fuzz.sh`). First 160 programs: 55 had at least one configuration that differed
from cl. All but the antivirus cases (finding 27) reduce to findings 1, 2, 8 and 9. With finding 1 partly masked (`CPP11_C6XSKIP=rename0`),
finding 2 avoided (no 64-bit operation in an assignment's subscript) and 8/9 avoided, the next 90 programs (seeds 200-290) were clean on
Windows at every level and on the C6747 at -O0/-O1 for both compilers; the two C6747 -O2 failures left (seeds 254, 262) are finding 1
again (it does not always need rename0 - see there), and one was the antivirus (seed 216).

---

## 1. cpp11 -O2, C6747 - a pointer stepped between two accesses is left in a register nothing wrote: load or store through address 0
- **Severity: wrong code.** cpp11 2.3, tms6747, **-O2 only** (-O0, -O1 right; Windows right). Confirmed. Hit by 31 of the first 160 random programs.
- Reproducer (`w3\red\H.c`, as C++ or with `-xc++`):
  ```c
  #include <stdio.h>
  int g6 = 7; int ar0[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }; short ar2[8] = { -127, -1, 23474, 0, 256, 1, 5, 2 };
  int fn0(unsigned p0) {
      int i0 = 0, k = 100 / g6;
      do { int *p = &ar0[1]; *p = ar2[p0 & 7]; p++; *p = *p ^ 1; } while (++i0 < 6);
      return 5 + k; }
  int main(void) { printf("%d %d %d\n", fn0(1), ar0[1], ar0[2]); return 0; }
  ```
- Expected (cl, cpp11 -O0/-O1, c90): `19 -1 3`. Actual at -O2: `sim6747: ... a 4-byte load at 0x00000000, where the C6747 has no memory
  (L$_Z3fn0j$begin1+56)`. On a board address 0 is readable, so the program would go on with garbage.
- The code written: `ADD A4, A19, A20` ... `STW A23, *A20++(4)` then `LDW *B10, A24` - B10 is never written. At -O1 the same lines are
  `ADD B13, A6, B10` / `STW A4, *B10++(4)` / `LDW *B10, A4`.
- Cause: `toolchain\Compilers\C++Optimize\src\optimizer\C6xSched.cpp:588` `forwardMoves`, in `goes()` at :628-640. For `MV A20, B10` followed by
  `STW A23, *B10++(4)` the test `if (!v[j].pred.empty() || (!has(writes, D) && !deadHere(j, D))) break;` takes "the reader also writes D"
  as "D's old value dies here", renames the address to `*A20++(4)` and drops the copy. But the write is the address step: the stepped
  pointer now lands in A20 and the later `LDW *B10` reads a register nobody set. A stepped address (`*D++(k)`, `*++D(k)`, `*D--`) must
  count as a read of D that leaves D live.
- Evidence for the place: `CPP11_C6XSKIP=prepipe` gives the right program for every failing case tried; `CPP11_C6XSKIP=rename0` (the
  first `renameTemporaries`, :3484, which makes the `MV A20, B10` shape more often) cures H.c and most cases, not all (`w3\fz\w254`).
- Not in the conformance suite: p164's three C6000 -O2 cases do not have this shape.

## 2. c90, C6747 - a `long long` or `double` assigned to an element whose address needs a 64-bit or double operation gets a wrong high word
- **Severity: wrong code.** c90 1.18, tms6747, -O0 and -O2 (Windows right; cpp11 right). Confirmed. Hit by 19 of the first 160 random programs.
- Reproducer (`w3\ll2.c`, shortened):
  ```c
  #include <stdio.h>
  long long a[8]; double da[8]; double gd = 1e19; long long gl = 0x1234567800000001LL;
  struct S { long long l; double d; } s[4];
  int main(void) {
      da[gd > 1.0 ? 1 : 0] = 2.5;        printf("%g\n", da[1]);
      a[gl > 5 ? 2 : 0] = -7;            printf("%08x%08x\n", (unsigned)(a[2] >> 32), (unsigned)a[2]);
      s[gd > 1.0 ? 2 : 0].d = 0.1;       printf("%.15g\n", s[2].d);
      a[gd > 1.0 ? 3 : 0] += 5;          printf("%08x%08x\n", (unsigned)(a[3] >> 32), (unsigned)a[3]);
      return 0; }
  ```
- Expected (cl, cpp11, c90 on Windows): `2.5`, `fffffffffffffff9`, `0.1`, `0000000000000005`.
  Actual: `1e+19`, `12345678fffffff9`, `1.00000019596274e+19`, `43e158e400000005`. The high word stored is the high word of whatever
  the subscript last computed (here gd's or gl's). Also wrong: `a[f()] = v` when f uses doubles or long long, `*(p + (d > 1.0)) = v`,
  `ps[gl > 5 ? 3 : 0].l = i`.
- Cause: `toolchain\Compilers\Compiler-Ci\src\backend\Tms6747.cpp:501-518`, `Tms6747::visit(const Assign &)`: the value is evaluated into
  A5:A4, then `push()` (:238) saves **A4 only**, the target's address is generated (free to use A5), and `pop("A4")` brings back the low
  word alone before `store()` writes `STDW A5:A4`. It should be `pushValue(n.type())` / `popValue(n.type(), "A4")` (:264-275), which
  exist for exactly this. The compound-assignment path has the same fault (`+=` above).

## 3. c90 and cpp11, C6747 - a C name that is also a register's name (a0-a31, b0-b31, any case) is taken as the register
- **Severity: wrong code** (silent in some shapes), otherwise an assembler error. c90 1.18 and cpp11 2.3 (`extern "C"` functions and every
  namespace-scope object, whose names are not mangled), tms6747, all levels. Confirmed. TI's three compilers build and run the same file.
- Reproducer (`w3\kw\reg.c`):
  ```c
  #include <stdio.h>
  int B3(int x) { return x + 1; }
  int a4 = 5; int b15 = 7; static int A0 = 3;
  int a10(int x) { return x * 2 + a4 + b15 + A0; }
  int main(void) { printf("%d %d\n", B3(41), a10(1)); return 0; }
  ```
- Expected (cl6x 8.2.2, 8.3.13, 8.5.0 through lnk6x and sim6747): `42 17`.
  Actual: c90: `asm6x ... MVKL takes a constant or a symbol, and a register` / `CALLP takes a label`. With one name at a time
  (`w3\kw\f_B3.c`, `f_A0.c`): `int B3(int x)` builds and **prints 41 for B3(41)**; `int A0(int)` builds and dies at address 0.
  cpp11 with `extern "C" int B3(int)`: prints 41; `extern "C" int a10(int)`, `int b9`: die at address 0; `int a4 = 41;` at file scope:
  the assembler's error. An array called `a0`, `a1`, `a2` (my generator's first names) is enough.
- Cause: the compilers write the C name bare into the assembly (`MVKL a4, A4`, `CALLP B3, B3`) and asm6x reads a register. TI's compiler
  has the same assembly language and avoids it; GRIDE needs either an escape for symbols in asm6x or a check in the two back ends
  (`Compiler-Ci\src\backend\Tms6747.cpp`, `C++Optimize\src\backend\Tms6747.cpp`) that renames or refuses such a name with a message.

## 4. c90, Windows - a C name that is a word of the assembler stops the build (28 names with c90's own driver, 9 in an IDE build)
- **Severity: refused valid code.** c90 1.18, x86_64-windows, all levels. Confirmed. (cpp11: `extern "C" int option(int)` alone fails, same cause.)
- Reproducer: `int alias(int x) { return x + 1; }` or `int str = 41;` plus a main (`w3\kw\f_<name>.c`, `v_<name>.c`), as a function or as an object.
- With `c90 x.c -o x.exe` (the driver assembles with Visual Studio's ml64): `error A2008: syntax error : alias`. Failing names found:
  `addr alias catstr code echo equ exit extrn frame fword imagerel instr irpc option purge real4 real8 repeat sbyte sdword sectionrel str
  substr subtitle sword syscall textequ xmm0`, and `k1`..`k7` (ml64's mask registers; `w3\c02.c`).
- With the IDE's line (`c90 -S`, then GRIDE's `masm -t x64`): `equ extrn imagerel option real4 real8 sectionrel subtitle xmm0` fail
  (`OPTION PROC needs PRIVATE, PUBLIC or EXPORT`, `unexpected 'FRAME'`, ...).
- Expected: built; cl builds all of them. `code`, `str`, `option`, `repeat`, `frame`, `addr`, `echo` are everyday C names.

## 5. sim6747 - the compact (16-bit) forms of LDNW, STNW and two of LDNDW are aligned down to a word: TI's -O2 objects compute wrong sums
- **Severity: wrong code (in the simulator, met while timing TI's code; it makes cl6x -O2 objects give wrong answers under GRIDE).** Confirmed.
- Reproducer (`w3\perf\d16.c` built by cl6x 8.2.2 -O2, `d16n.c` by c90, linked by lnk6x):
  ```c
  int dot16(const short *a, const short *b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * b[i]; return s; }
  /* caller: short pointers at an address that is 2 mod 4, n >= 16, a[i] = i + 1, b[i] = 1 */
  ```
- Expected 136 (TI -O0, c90, cpp11; and TI -O2 when the arrays are 4-aligned). Actual 120/121: for n >= 16 cl6x uses
  `SPLOOPD` with `LDNW *A6++(4), A4` in its 16-bit form, and the simulator loads from the address rounded down (trace `w3\perf\tr.txt`:
  the first load at 0xc11029a2 returns the word at 0xc11029a0).
- Cause: `toolchain\TI\SIM6747\src\C6xOpcodes.inc:558-561` (LDNW, the four compact formats), `:801-804` (STNW) and `:553-554` (LDNDW
  Ddecdw/Dincdw) lack `K_UNALIGNED`, which the 32-bit forms (:557, :800, :552) and the other compact LDNDW/STNDW rows have;
  `C6xExec.cpp:186-187` then masks the address.
- Consequence here: `bench.c`'s `fir` and `dot16` printed different sums from cl6x -O2 objects than from every other build.

## 6. c90 - deep nesting or a long expression ends the compiler with a stack overflow and no message
- **Severity: crash.** c90 1.18, both targets. Confirmed (`w3\rob\pp1000.c`, `bb3000.c`, `cc3000.c`).
- Inputs: 1000 nested parentheses `((((...1...))))`; 3000 nested blocks `{{{...}}}`; **a sum of 3001 terms** `a + a + ... + a`
  (1000 terms compile). The last is what generated tables and flag lists look like.
- Actual: exit code 0xC00000FD (STATUS_STACK_OVERFLOW), nothing printed. cpp11 says "nested more than 2048 levels deep" for the first two.
- Expected: compiled (cl does), or cpp11's message. Cause: c90's recursive-descent parser and tree walkers have no depth bound
  (cpp11 got one in 1.26).

## 7. c90 and cpp11 - `arr->member`, the array's name on the left of `->`, is refused
- **Severity: refused valid code.** Both compilers, both targets. Confirmed.
- `struct s { int a; struct s *n; } ss[2]; int main(void) { ss[0].n = &ss[1]; ss[1].a = 7; return ss->n->a - 7; }`
- Actual: `error: '->' needs a pointer to a struct or union, not 'struct s [2]'`. Expected: accepted (the array decays; cl accepts in C and C++).

## 8. cpp11 - `c ? s.a : s.b` with a bit-field arm: "codegen: 'a' is a bit-field and has no address", no file or line
- **Severity: refused valid code**, with an internal message. cpp11 2.3, both targets, all levels; also every `.c` of a C++ project. Confirmed (`w3\bf1.cpp`).
- `struct S { int a : 20; int b : 5; int d; } s; int main() { s.d = 1; int x = s.d ? s.a : s.b; return x; }`
- Also `(s.d ? s.a : s.a) + 1`, `s.d ? s.a : s.d`, `(s.d, s.a) = 11`. `s.d ? s.a : 5` works.
- Expected: accepted ([expr.cond]/4: the result is a bit-field lvalue; reading it needs no address). Hit by the random programs (fz w26).
- Related, rarer: `(s.a = 3) = 9;`, `++(++s.b);`, `(s.c += 1) += 1;` are refused as "not something that can be assigned to".

## 9. c90 - postfix `++`/`--` on a bit-field is refused
- **Severity: refused valid code.** c90, both targets. Confirmed. `struct b { unsigned a : 3; } v; ... v.a++;`
- Actual: "postfix '++' and '--' on a bit-field are not supported yet - the prefix form works". A named gap, but plain C90, and hit
  twice in 160 random programs.

## 10. c90 - a struct tag declared again in an inner scope is "defined twice"
- **Severity: refused valid code.** c90, both targets. Confirmed.
- `struct s { int a; }; int main(void) { struct s { char q; } loc; loc.q = 1; return sizeof(struct s) - 1; }`
- Actual: `error: struct s is defined twice`. Expected: accepted (C90 6.1.2.1: a new scope, a new tag); cl and cpp11 accept.

## 11. c90 - `(int)3.9` is not accepted as an integer constant expression
- **Severity: refused valid code.** c90, both targets. Confirmed.
- `int k4 = (int)3.9; enum { E = (int)1.5 + 1 }; char arr[(int)2.9];` -> "expected a constant initialiser, and this is not an integer
  constant expression". C90 6.4: a floating constant that is the immediate operand of a cast is allowed. cl and cpp11 accept.

## 12. c90 - a member of a struct-valued assignment or comma expression: "codegen: this has no address", no line
- **Severity: refused valid code**, internal message. c90, both targets. Confirmed.
- `(t = mk(3)).x`, `(g, t).x`, `(t = g).y[2]` (T a struct, mk returning one). `mk(5).x` and `(c ? g : t).x` work.

## 13. cpp11 - two functions declared through a function typedef in one declaration are refused
- **Severity: refused valid code.** cpp11, both targets. Confirmed. `typedef int F(int); F f1, f2;` -> `error: expected ';'` at the comma.
  One per declaration (`F f1; F f2;`) works. c90 accepts the original.

## 14. c90 - `#if 2 || 1 / 0` is refused: "division by zero in this condition"
- **Severity: refused valid code** (minor). c90 only; cpp11 accepts. Confirmed (`w3\c05.c:25`). The right operand of `||` is not evaluated
  (C90 6.4, 6.8.1).

## 15. Still open from the TI-packages verdict (2026-12-16), faults A, B and C - checked again at 4cbb33c
- **Severity: refused valid code (A, B) / accepted error (C).** Confirmed (`w3\prev`).
  - A. cpp11: `#define NAME=5` is still an error ("needs white space between its name and what replaces it"); c90 and cl6x take it.
  - B. c90: a file of tables only (`const int table[3] = {1,2,3};`) is still "the file defines no functions"
    (`Compiler-Ci\src\Parser.cpp:3527-3528`). An empty file the same; cpp11 compiles both.
  - C. c90: `struct S { int a; char r[4]; int b; char r[8]; };` is still accepted without a word.

## 16. The headers `<stdbool.h>` and `<iso646.h>` are missing for both compilers
- **Severity: refused valid code / library coverage.** Confirmed: "cannot find <stdbool.h>" from c90 and cpp11.
- cpp11 owes them ([depr.c.headers]: `<stdbool.h>`, `<iso646.h>`, also `<complex.h>`, `<tgmath.h>`, `<stdalign.h>`, all absent;
  `<cstdbool>`, `<ciso646>`, `<ccomplex>`, `<ctgmath>`, `<cstdalign>` are present). `<iso646.h>` is C90's (Amendment 1). TI ships both,
  and board code written for cl6x includes `<stdbool.h>` freely; under the project rule such a `.c` goes to cpp11, where `bool` is
  built in and only the header is missing.

## 17. `restrict` and TI's intrinsics are refused by both compilers (known, named in the messages; listed for the comparison with cl6x)
- **Severity: refused valid code for a TI source / coverage.** Confirmed (`w3\in1.c`): `short *restrict d` -> "expected ','" with the note
  "'restrict' is C99's and TI's"; `_sadd`, `_lmbd`, `_norm`, `_mpy`, `_ext`, `_nassert` -> "an intrinsic of TI's C6000 compiler ... GRIDE's
  compilers have none of them". cl6x accepts `restrict` in its default C89 mode. Accepting and ignoring `restrict` (and `__restrict`)
  would cost nothing and loses nothing; the messages themselves are good.

## 18. Generated code on the C6747 against cl6x -O2 (cycles from main, `sim6747 --run -p`, `w3\perf\bench.c`; cl6x 8.2.2 = 8.3.13 = 8.5.0 except fir)
- **Severity: weak (performance).** Confirmed; sums equal across builds except where finding 5 applies.

  | kernel | cl6x -O2 | cl6x -O0 | cpp11 -O2 | cpp11 -O1 | cpp11 -O0 | c90 -O2 | c90 -O0 |
  |---|---|---|---|---|---|---|---|
  | fir (32 taps, 1024) | 67,539 | 622,630 | 133,085 | 621,641 | 4,508,304 | 1,448,826 | 7,255,985 |
  | dot16 (1023) | 1,056 | 17,408 | 1,079 | 15,368 | 125,895 | 44,024 | 208,802 |
  | dotf (1024 floats) | 4,116 | 22,545 | 4,146 | 18,455 | 129,094 | 47,139 | 212,082 |
  | saxpy | 2,087 | 22,545 | 14,361 | 22,550 | 159,799 | 46,118 | 250,967 |
  | matmul 8x8 double | 4,213 | 21,208 | 7,381 | 20,821 | 114,103 | 35,556 | 167,687 |
  | crc32 table, 4096 | 32,787 | 81,938 | 36,374 | 94,226 | 454,720 | 155,675 | 733,287 |
  | insertion sort 256 | 142,432 | 431,105 | 344,886 | 344,886 | 2,704,384 | 1,036,983 | 4,256,895 |
  | isum 1024 | 1,043 | 14,353 | 1,107 | 8,211 | 86,080 | 38,944 | 148,585 |
  | byte copy 2048 | 2,074 | 26,638 | 16,403 | 32,787 | 118,825 | 55,322 | 227,396 |
  | strlen 2047 | 12,308 | 22,537 | 7,947 | 24,587 | 69,691 | 49,181 | 112,705 |
  | switch over 2047 chars | 30,647 | 85,515 | 108,729 | 108,729 | 188,591 | 150,790 | 244,850 |
  | lcg 5000 | 25,015 | 60,016 | 65,019 | 75,017 | 285,049 | 115,026 | 450,076 |
  | fib(18) recursive | 125,409 | 204,838 | 254,994 | 254,994 | 731,561 | 359,508 | 836,072 |
  | 64-bit multiply loop | 3,516 | 7,516 | 7,021 | 8,521 | 40,553 | 14,027 | 60,092 |
  | divide/modulo 500 | 7,018 | 11,018 | 12,523 | 12,523 | 64,567 | 33,037 | 91,108 |
  | saturating add 1017 | 4,097 | 31,652 | 32,550 | 38,652 | 194,992 | 78,012 | 314,221 |

- Reading: cpp11 -O2 equals cl6x -O2 on the plain reductions (dot16, dotf, isum, crc; strlen is better) and is 2 to 8 times slower
  where cl6x pipelines and cpp11 does not: a loop with a store through one pointer and a load through another (saxpy, byte copy: 7-8x),
  a loop with an `if` in it (saturating add 8x, switch 3.5x), calls (fib 2x), `x * K + C` with a 5-cycle recurrence (lcg 2.6x).
  **c90 -O2 is 10 to 40 times slower than cl6x -O2 and slower than cl6x -O0 on every kernel**; c90's -O2 is about 1.5x its -O0.
  An all-C project is given to c90 by the build rule, so a C6747 C project runs 2-6x slower than the same sources in a project with one `.cpp`.

## 19. c90's own link for the C6747 gives a 16 KB stack and nothing notices an overflow
- **Severity: weak.** Confirmed (`w3\bg.c`): `int a[5000]` in a function, `c90 bg.c -arch tms6747 -o bg.out` -> `sim6747: ... two results land in
  B0 in one cycle ... (printf+4)`. `Compiler-Ci\src\Driver.cpp:491` writes `--stack_size=0x4000`; cpp11's driver links 8 MB, the IDE's plan 1 MB.
  The same file built by cpp11's driver or through gride-plan runs. The stack sits just above `.bss`, so an overflow writes the program's data.

## 20. cl-built C++ objects do not link against GRIDE's own Windows runtime
- **Severity: weak (ABI, Windows).** Confirmed (`w3\cxxabi`). `cpp11 main.cpp lib_cl.obj` (lib built by `cl /c /GS- /Zl`):
  `unresolved external symbol: ??3@YAXPEAX_K@Z` (sized `operator delete`, which cl calls by default), `__CxxFrameHandler4`, and from a
  cl-built main `__stdio_common_vfprintf` (c90's link has that one). On Microsoft's CRT (the conformance suite's link line) every pairing
  of cl and cpp11 objects linked and gave cl's output - see "found right".

## 21. c90 stops at the first error; cpp11's message for an uncaptured variable in a lambda
- **Severity: weak (diagnostics).** Confirmed (`w3\dg.*`). c90 reports one error per run (`return f(1, 2) + g(3) + undefined_var;` -> the
  first only); cpp11 reports each. cpp11: `int x; auto f = [](int a) { return a + x; };` -> "'x' was not declared" - it is declared; it is
  not captured. c90 has no warning for a non-void function with no return, `if (u = 3)`, `char c = 1000`. Otherwise both compilers'
  messages were exact and well placed in 13 probes.

## 22. c90 does not replace trigraphs
- **Severity: weak (conformance, harmless).** Confirmed: `"tri??/x41"` keeps `??/` in c90 (C90 5.1.1.2 phase 1); cpp11 replaces it. cl does not either by default.

## 23. A direct call of an `interrupt` function still builds and dies at address 0 (finding 13 of 2026-12-15, unchanged)
- **Severity: weak (missing diagnostic).** Confirmed for c90 and cpp11 (`w3\prev\p13.c`). cl6x not checked for this.

## 24. Note - conformance suite, Windows: one "regression" that is the antivirus, and the four macro cases
- `run-conformance.ps1` (whole suite, -O0 and -O2): pos 1201/1201 at -O0, 1200 at -O2; neg 902 refused, 4 accepted
  (`p3pp/pq01, pq02, pq03, pq31` - the redefined-macro cases 2.3 accepts on purpose; `cases.tsv` still lists them as ill-formed, so the
  README's "892 of 892 refused" no longer holds and the four should move or be re-judged).
- The one regression reported, `O2 q200/limits/b34_placeholders_10: pass -> differs`, reproduces, but the program is not wrong: the
  linked exe cannot be started ("Access is denied"), and the same objects linked against GRIDE's runtime print 220. See 27.

## 25. Note - conformance suite, C6747 (filtered `p16|p17|p18|p19|p2|w6/`, -O0 -O1 -O2): 296 cases, no regression against baseline-c6747.tsv
- pos pass 223, differs 8, link-fail 3, refused 1 at each level - all as the baseline records; neg 61 of 61 refused. The whole suite was
  not run on the C6747 (an hour or more).

## 26. Note - c90's suite: `run-c90.ps1` ends "c90: as expected".

## 27. Note - executables written by the toolchain are sometimes blocked or removed by the antivirus
- Seen four times in about 2,000 links: `b34_placeholders_10` at -O2 (24), and three c90/cpp11 programs of the random run ("Permission
  denied", the exe gone a moment later). Not reproducible by content alone; named so that a "differs" in a suite is looked at before
  it is believed.

## 28. Note - cl folds `(long long)(double)x` away at /O2
- In `w3\i2.c`, `(long long)(double)l` for a 60-bit l prints l unchanged from cl /O2; c90 and cpp11 round to 53 bits on both targets,
  which is the correct answer. Not a GRIDE fault; recorded so the difference is not chased again.

---

## Found right (so the next reader need not repeat it)
- **C6747 EABI against cl6x, C** (`w3\abi`): structs of 1-20 bytes by value and returned, doubles, floats, long long, 13 int arguments,
  mixed 12-argument lists, varargs of every kind (structs included), a callback both ways, char/short returns, long double, struct
  layout and offsets, two bit-field layouts byte for byte, enum sizes, globals read and written across objects (near and far, const,
  pointers). main and callee each built by c90 -O0/-O1/-O2, cpp11 `-xc++` -O0/-O1/-O2 and cl6x 8.2.2, 8.3.13, 8.5.0 at -O2 and -Ooff:
  **144 pairings, all identical**.
- **C6747 EABI against cl6x, C++** (`w3\cxxabi`): overloads (names), references, a non-POD class by value and returned, virtual calls
  through the other compiler's table, two polymorphic bases and the adjusting thunk, `new` in one object and `delete` in the other,
  static members, an enum, bool/wchar_t/long double arguments: cpp11 with cl6x 8.2.2 and 8.5.0, **9 pairings, all identical**.
- **Windows x64 against cl**: the same C file (`w3\abi`) with c90 and cpp11 against cl /O2 and /Od objects, both directions - equal to cl,
  layout and bit-fields included; the C++ file on Microsoft's CRT, cl and cpp11 -O0/-O2 objects in either role - equal.
- Integer arithmetic (`w3\i1.c`): every operator over 24 edge values squared, signed and unsigned, 32 and 64 bits, all shifts 0-63,
  division by constants, conversions to and from float and double - c90 and cpp11, both targets, every level, equal to cl.
- A 300-line C program of kernels and the C library (`w3\k1.c`, `c06.c`: string, stdlib, ctype, math with errno, printf/scanf
  families, files, time, signal, setjmp) and a C++ program over the containers, strings, streams, exceptions, RTTI, virtual bases and
  lambdas (`w3\p1.cpp`): equal to cl on both targets at every level.
- The fixes of 2026-12-15 (`w3\prev`): the base-to-derived C cast, old-style parameters converted, `()` in every function type, `inline`
  in two files, `&*pf`, a static in its own initialiser, the static pointer arithmetic, a parameter of function type, implicit int, the
  twice-inherited constructor template - all right now, on both targets.
- Robustness, both compilers: empty file, unterminated comment and string, 5,000 bytes of noise, a file that includes itself, a
  1,000,001-element initialiser (1-3 s): a message and exit 1, or compiled.

## What I could not check, or did not finish
- The robustness set beyond its first ten inputs was still running when this was written (a 10^10-token macro expansion takes c90 past
  90 s, and a 200,000-term sum takes cpp11 past 90 s - neither was pursued to a bound); the 1 MB identifier, 50,000 functions,
  100,000-case switch, deep templates and constexpr recursion have no verdict here.
- The random programs cover C's arithmetic, control flow, arrays, bit-fields and calls. They have no pointers to locals, no structs by
  value, no floats (single precision), no recursion, no C++ constructs. The C6747 -O2 failures seen after finding 1 was masked all
  have its signature (a load or store at 0); a second -O2 fault hidden behind it cannot be excluded until 1 is fixed. Three -O2 cases
  that printed wrong values rather than faulting (fz round1 w59, w95, w102) were not reduced.
- The whole conformance suite on the C6747; the library census (needs Python, which this machine has not).
- cl6x 8.3.13 in the C++ pairing (8.2.2 and 8.5.0 were used); exceptions thrown across cl6x and cpp11 objects; RTTI across them.
- Code size, and performance on Windows against cl.
- -g output and the debuggers; any real board.
