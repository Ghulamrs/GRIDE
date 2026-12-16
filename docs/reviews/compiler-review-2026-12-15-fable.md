# Review of cpp11 2.1, c90 1.16 and shalimar 1.3 - Fable 5.2, 2026-12-15

Read-only review of `D:\gra\My Documents\GRIDE3` (branch review/compilers-2026-12-15). Nothing in the tree was edited or built.
Every probe is in `C:\Users\gra\AppData\Local\Temp\claude\s\742395252838\scratchpad\fable` (file names given per finding).
Tools run: `x64\Release\c90.exe` 1.16, `cpp11.exe` 2.1 (built 15-12-2026 16:33), `shalimar.exe` 1.3, `sim6747.exe`;
Microsoft cl (VS 2022 Community, x64) for comparison. TI's cl6x is not on this machine: nothing below was run on it. *(Note added 2026-12-16: that was wrong - cl6x 8.2.2,
8.3.13 and 8.5.0 LTS are installed under C:\ti, off the PATH; see the main report.)*

"Confirmed" = I ran the tool on the input shown and saw the result quoted. "Reading" = from the source only.

Summary by compiler:
- cpp11: one serious wrong-code fault (finding 1, older than the last five versions, reached through 1.96's pointer
  initialisers). What 1.96-2.1 themselves changed held up: asm, the integer-to-pointer initialisers, volatile
  parameters, the lambda capture, decltype(nullptr), auto main, the redefinition warnings, __inline, -g references,
  inherited-constructor names and the static reference temporary all behaved as cl does in my probes. Findings 8 and 14 are smaller; 7, 13 and 16 are shared with c90.
- c90: most of the findings. 1.13's "no parameter information" and 1.16's "&f" were each done for one form and left
  the sibling forms wrong (findings 3, 5); 1.13's old-style definitions change the values a function sees (2); 1.15's inline breaks at link (4).
- shalimar: the last five commits changed the runtime's packaging and the --version text, not the language; the
  compiler and wrappers behaved correctly in my probe on Windows. The faults are in the driver and its texts (findings 12, 16).

---

## 1. cpp11 - a C-style (or functional) cast from a base pointer/reference to a derived one is not adjusted: wrong code
- Confirmed (Windows and C6747). Older than 1.96; found while testing 1.96's static pointer initialisers. Not in docs\EXCLUSIONS.md.
- Where: `toolchain\Compilers\C++Optimize\src\parser\ParserOperator.cpp:87` (`castExpr`: `r = convert(std::move(v), to, true)`), and the
  reference branch at :72-84, which also goes through `convert`. `convert` does the derived-to-base adjustment only; `static_cast` has the downcast.
- Input (`dc.cpp`):
  ```cpp
  #include <cstdio>
  struct A { int a; }; struct B { int b; }; struct D : A, B { int d; };
  int main() {
      D d; d.a = 1; d.b = 2; d.d = 3;
      B *b = &d;
      D *c1 = (D *)b;  D *c2 = static_cast<D *>(b);  D &r1 = (D &)*b;
      std::printf("%d %d %d | %d %d\n", (int)((char *)c1 - (char *)&d), (int)((char *)c2 - (char *)&d),
                  (int)((char *)&r1 - (char *)&d), c1->d, c2->d);
  }
  ```
- Now: `4 0 4 | <garbage> 3` (C6747: `4 0 4 | 0 3`). `(D *)b` is the B subobject's address unchanged; `c1->d` reads past the object.
  Also wrong (`dc2.cpp`): `typedef D *DP; DP(b)` (functional notation) and `(D *)cb` for a `const B *cb`.
  Also (`ip2.cpp`): `static D *pd = (D *)(B *)0x1004;` gives 0x1004, static and local alike.
- Expected: `0 0 0 | 3 3` - [expr.cast]/4: a C-style cast does what `static_cast` does where that is possible ([expr.static.cast]/11, /2),
  before `reinterpret_cast`. cl prints `0 0 0 | 3 3`; cl gives 0x1000 for the static.
- Weight: under the project rule every .c of a C++ project is read as C++, and C has only this cast.
- Confidence: high.

## 2. c90 1.13 - an old-style definition's char/short/float parameter is not converted to its declared type: wrong values
- Confirmed (Windows and C6747). Introduced by 1.13. c90 warns ("it is taken as 'int' here"), but the program's result changes.
- Where: `toolchain\Compilers\Compiler-Ci\src\Parser.cpp:795-838` (`oldStyleParameters`; :827 `arrives`, declared with the promoted type).
- Input (`k1.c`):
  ```c
  #include <stdio.h>
  int f(c, s, x) char c; short s; float x; {
    printf("%d %d %d %d %d\n", (int)c, (int)s, (int)sizeof c, (int)sizeof s, (int)sizeof x); return 0; }
  int main(void) { f(257, 65537, 1.5); return 0; }
  ```
- Now: `257 65537 4 4 8`. The parameter is an int/double inside the function: no narrowing on entry, `sizeof` wrong, `&x` is `double *`
  (so `float *p = &x;` is refused), and `c = 300` keeps 300.
- Expected: `1 1 1 2 4` - C90 6.7.1: "On entry to the function the value of each argument expression shall be converted to the type of its
  corresponding parameter, as if by assignment to the parameter." cl prints `1 1 1 2 8` (cl's known departure for float only).
- Confidence: high.

## 3. c90 1.13 - `()` is "no parameter information" only on a function's own declaration; in every other function type it is still `(void)`
- Confirmed. 1.13 fixed `int f();` followed by calls, and left the type itself `int (void)`.
- Where: `Parser.cpp:843-847` (`parameterTypes` records `listWasEmpty_` for the caller only; the function type carries no such mark),
  used at :785 and :3004; pointer declarators, typedefs and members never see it.
- Inputs and results:
  - `k3.c`: `int add(int a, int b) {...}  int (*p)() = add;` -> "error: 'p' is 'int (*)(void)' and this is 'int (*)(int, int)'".
    With a parameter `int (*f)();` then `f(x, x)` (`k2.c` as first written) -> "'int (*)(void)' takes 0 argument(s), given 2".
    Same for `typedef int handler();` and `struct tab { int (*fn)(); };`.
  - `up2.c`: `int cmp(); ... qsort(a, 3, sizeof a[0], cmp);` (cmp defined later, old style) ->
    "argument 4 of 'qsort' is 'int (*)(void *, void *)' and this is 'int (*)(void)'".
  - `up.c`: `int inc(); int (*g)(int) = inc;` -> refused the same way.
- Expected: all accepted - C90 6.5.4.3: an empty list in a declarator that is not part of a definition "specifies that no information about
  the number or types of the parameters is supplied", and such a type is compatible with a prototyped one whose parameters are
  promotion-stable (6.5.4.3, compatibility). cl compiles and runs all three (`3 7 6`, `1 3`, `1 3 2 3 5`).
- Weight: this is the usual shape of callback tables in the TI/board sources 1.12-1.13 were made for.
- Confidence: high.

## 4. c90 1.15 - a non-static `inline` function in a header is a strong external definition in every file: the link fails
- Confirmed (Windows and C6747). Introduced by 1.15.
- Where: `Parser.cpp:305` (`if (consume("inline")) { continue; }` - the word is dropped and the function is an ordinary external one).
- Input (`i1.h`, `i1a.c`, `i1b.c`): `i1.h`: `inline int twice(int x) { return 2 * x; }`; both .c files include it and call it.
- Now: Windows `error LNK2005: twice already defined`; C6747 `lnk6x: symbol redefined: twice`.
- Expected: links and prints `4 10`. cl does (inline functions are COMDATs in C too). C99 6.7.4/6: an inline definition "does not provide an
  external definition", so two of them never collide. cpp11 compiles the same two files (as .cpp) and links them: so the same header works in a
  C++ project and fails in an all-.c one. cl6x: not run; RTS6747_Reference's row says only that `static inline` is a static function of each file.
- Confidence: high for the observation and for cl/C99/cpp11; cl6x's own handling not verified.

## 5. c90 1.16 - `&*pf`, pf a pointer to function, is the address of the pointer variable
- Confirmed. 1.16 fixed `&f` for a function's name only.
- Where: `Parser.cpp:1996-2003` (`unary`: the new test is `u->op() == '&' && operand is a function`; `*pf` is not that shape).
- Input (`s5.c` variants): `void hit(void); typedef void fn_t(void); fn_t *f = hit;`
  - `(&*f)();` -> "error: expected ';'"
  - `f = &*f;` -> "the left of '=' is 'void (*)(void)' and this is 'void (*)(void) *'"
  - `s6.c`: `printf("%d\n", (void *)&*f == (void *)hit);` builds without a word and prints `0` (cl: `1`): the value is the address of the variable `f`, not the function - wrong code.
- Expected: `&*f` is `f` - C90 6.3.3.2 (`*f` is a function designator; `&` of a function designator is a pointer to the function). cl takes both lines.
- Related, low: `p = & &f;` (`a1.c`) is accepted without a word; C90 6.3.3.2 makes it a constraint violation (`&f` is no lvalue). cl accepts it with C4047.
- Confidence: high.

## 6. c90 1.13 - a static object is not in scope in its own initialiser (1.13 did it for automatic locals only)
- Confirmed (Windows and C6747).
- Where: `Parser.cpp:2524-2561` (static locals: `declareStaticLocal` at :2553, after `parseInitialiser`); file scope: `fileScopeList` (:3016) the same order.
- Input (`s1.c`, `s2.c`):
  ```c
  struct node { struct node *next; int v; };
  struct node head = { &head, 1 };                              /* file scope */
  int main(void) { static struct node loc = { &loc, 2 }; static int sz = sizeof sz; ... }
  ```
- Now: "error: 'head' was not declared"; "error: 'loc' was not declared". (An automatic `struct node n = { &n, 5 };` works - `loc.c`.)
- Expected: accepted - C90 6.1.2.1, the clause 1.13's own comment cites: a declarator's scope "begins just after the completion of its
  declarator". cl prints `1 2 4`. cpp11 compiles the same file.
- Confidence: high.

## 7. c90 and cpp11 disagree on a macro defined again, and c90 says nothing against a -D
- Confirmed.
- Where: c90 `Compiler-Ci\src\Preprocessor.cpp:1036` (`it->second.line != 0` skips command-line and built-in macros entirely) and :1039
  (`squeezed` also squeezes inside string literals); cpp11 `C++Optimize\src\Preprocessor.cpp:852-857` (`fail`).
- Inputs:
  - `a3.c` = `#define X 2` + main printing X, compiled with `-DX=1`: c90 prints nothing and takes 2; cpp11 (`-xc++`) stops:
    "'X' is a macro already, defined differently by the compiler or the command line - [cpp.replace]/2". cl, C and C++: warning C4005, takes 2.
  - `m2.cpp` = `#define LIMIT 1` / `#define LIMIT 2`: cpp11 refuses; c90 1.14 warns and takes the later (its own test `redefine.c`); cl warns (C4005).
  - `rd.c`: `#define B "a  b"` then `#define B "a b"`: c90 says nothing (cl: C4005).
- Expected: C90 6.8.3 makes a different redefinition a constraint violation, so c90 owes a diagnostic in the first and third cases. cpp11's
  refusal is allowed by [cpp.replace]/2, but it is the inconsistency the 2026-12-14 review set out to remove: c90 1.14's own comment says
  "old TI and board sources define a macro twice", and those sources stop building the day one .cpp joins the project (the project rule
  sends them to cpp11 -xc++). cl, gcc and (by c90's comment) cl6x warn in both languages.
- Confidence: high for the observations; which way to settle it is the user's choice.

## 8. cpp11 - a constructor template inherited through two using-declarations is not found
- Confirmed (Windows and C6747). In code 1.99 touched (`ctorTemplateOf_`, "its own and any inherited one's"); probably older.
- Where: `C++Optimize\src\parser\ParserClass.cpp:4529` (`declareInheritingCtors`).
- Input (`ih.cpp`):
  ```cpp
  struct CT { double v; template <class T> CT(T x) : v(x) {} CT(int a, int b) : v(a + b) {} };
  struct DCT : CT { using CT::CT; };
  struct E : DCT { using DCT::DCT; };
  int main() { DCT d(1.5); E e(7L); }
  ```
- Now: "error: no function called 'E::E' takes these 1 argument(s)  candidate: E()  candidate: E(int, int)" - also when `DCT pre(7L);` comes first.
  One level (`DCT d(7L)`) works, and its names are cl's (`??$?0J@DCT@@QEAA@J@Z`).
- Expected: accepted - [class.inhctor]/1 (C++11): the candidate set includes the base's constructor templates, and DCT's inheriting
  constructors are constructors of DCT. cl compiles and prints 7.
- Confidence: high.

## 9. c90 1.12 - a static pointer initialised by arithmetic on an integer cast to a pointer is refused; cpp11 takes it
- Confirmed.
- Where: `Compiler-Ci\src\Parser.cpp:1644-1660` (the loop takes a chain of casts only; anything else falls to "not an integer constant expression").
- Input (`a4c.c`, `a4b.c` as first written):
  ```c
  static int *p = (int *)0x1000 + 4;
  static char *s = (char *)0x1000 - 1;
  static unsigned long u = (unsigned long)(char *)0x3000;
  ```
- Now: c90: "error: expected a constant initialiser, and this is not an integer constant expression" for each. cpp11 (same text as .cpp):
  builds, `1010 fff`. cl: builds, `1010 ...`. (`(T *)(BASE + 0x100)`, the arithmetic inside the cast, works in c90.)
- Expected: accepted as cl and cpp11 do. C90 6.4 does not require it (it lets an implementation take "other forms"), which is the ground 1.12
  itself stands on for `(T *)0x01C42000`; C99 6.6/9 makes address constant +/- integer constant an address constant.
- Confidence: high for the observation; medium that it must be fixed (C90 strictly allows the refusal).

## 10. c90 - a parameter declared as a function is refused (found beside finding 3; older than 1.12)
- Confirmed.
- Where: parameter declarators, `Parser.cpp` topLevel's prototype branch (near :3230) and :3027 ("cannot have type void").
- Input (`s4.c`): `int apply(int f(int), int v) { return f(v); }` -> "error: expected ','".
  `void cb(void fn(void)) {...}` -> "error: 'fn' cannot have type void".
- Expected: accepted, the parameter adjusted to a pointer - C90 6.7.1 ("A declaration of a parameter as 'function returning type' shall be
  adjusted to 'pointer to function returning type'"). cl prints 8.
- Confidence: high.

## 11. c90 1.15 - what `inline` is taken on, and what the manual still says
- Confirmed (`in1.c`, `a2.c`).
- Where: `Parser.cpp:305` (dropped wherever specifiers are read), :75 (`atDeclarationStart`), `Lexer.cpp:57-63` (a keyword).
- Now: `inline int gv = 3;`, `struct S { inline int m; };`, `typedef inline int I;`, `int f(inline int x)`, `inline int loc = 1;` are all
  accepted without a word. cl: error C2433 "'inline' not permitted on data declarations" for each; C99 6.7.4/2 (function specifiers "shall be
  used only in the declaration of an identifier for a function").
- And `int inline = 3;` is refused ("expected a name"). That is a valid C90 program (inline is no C90 keyword); cl refuses it too and TI's
  relaxed mode takes inline as a keyword, so this is a choice - but the shipped manual (docs\RIDE_Manual.html, chapter 7, which
  docs\C90_Reference.html points at) still says c90 has "no `inline` as a C99 keyword", and --version says "ISO C 90 compiler".
- Confidence: high.

## 12. shalimar - the driver's own C6747 link still asks for TI's linker and TI's rts6740 (the fault fixed in c90 1.14)
- Confirmed.
- Where: `toolchain\Compilers\Compiler-Si\src\Driver.cpp:819-896` (:868 `linker = "lnk6x"` off PATH, :874 `rts6740_elf.lib`).
- Input (`w1.shl`, any program): `shalimar --target=tms6747 w1.shl -o w1.out`
- Now: `'"lnk6x"' is not recognized ...  shalimar: the linker failed ... -l rts6740_elf.lib ...  lnk6x and rts6740_elf.lib are TI's`.
  lnk6x.exe and lib\tms6747\rts6x.lib / shmrt6x.lib are beside shalimar.exe and are not looked at; the driver also assembles and links all 39
  runtime members by name (`w1.out-rt0.obj` .. `-rt38.obj`), so the one-member-per-wrapper saving of ffc99cf does not reach this link.
  (The IDE's own build links through toolchain.json with shmrt6x.lib and is not affected. The Windows build of the same program ran correctly.)
- Expected: as c90 1.14 and cpp11 do - GRIDE's lnk6x beside the program and RTS6x, with `-rts=`/`SHALIMAR_TI` for TI's. Authority: c90 1.14's
  own change ("c90 asked TI's rts6740 of a machine that has none") and the Help's account of the toolchain.
- Confidence: high.

## 13. Both compilers - a direct call of an `interrupt` function is compiled to a branch to its entry, which returns through IRP
- Confirmed on sim6747 (c90 and cpp11). Observation with a weak authority - see below.
- Where: c90 `backend\Tms6747.cpp:1389-1390` (entry at the name, body at `<name>$body`); cpp11 `backend\Tms6747.cpp:2577-2578`.
- Input (`isrcall.c`): `interrupt void tick(void) { ticks++; }  int main(void) { tick(); tick(); printf("ticks %d\n", ticks); }`
- Now: builds without a word; `sim6747: at 0x00000000 ...: no instruction at this address` (the call lands on the entry, which ends `B IRP`).
- Expected: a diagnostic, or a call of `tick$body`. I did not re-read TI's guide for this and cl6x was not run: a cl6x interrupt routine also
  returns through IRP, so cl6x may well produce the same crash. Treat as a missing diagnostic, not as a departure from cl6x.
- Confidence: high for the observation, low for the "expected".

## 14. cpp11 - Microsoft names of function templates whose parameter is a cv-qualified T, instantiated on a pointer (older; 1.99 claims the non-template case)
- Confirmed against cl.
- Where: `ParserClass.cpp:6617` (`parameterAsWritten`) is right for ordinary functions and class-template members; the function-template path does not use it.
- Input (`v2.cpp`): `template <class T> void t1(volatile T v) {}  template <class T> void t2(const T v) {}  template <class T> void t3(const volatile T v) {}`, each called with `int *`.
- Now: `??$t1@PEAH@@YAXPEAH@Z`, `??$t2@PEAH@@YAXPEAH@Z`, `??$t3@PEAH@@YAXPEAH@Z`.
- Expected (cl): `??$t1@PEAH@@YAXREAH@Z`, `??$t2@PEAH@@YAXQEAH@Z`, `??$t3@PEAH@@YAXSEAH@Z`.
  (Non-templates, members of `W<int *>`, and the Itanium names for the C6747 all matched.) Matters only when linking with cl's objects.
- Confidence: high.

## 15. c90 - implicit `int` is refused (deliberate, but against "the whole of C90" and against the sources 1.13's K&R support is for)
- Confirmed (`ii1.c`, `ii2.c`).
- Where: `Parser.cpp:388` ("this declaration has no type - C90 would read it as 'int', and this compiler does not guess").
- Input: `main() { ... }`, `static helper(a) { return a + 1; }`, `const k = 5;`, `register i = 2;`.
- Now: "error: expected a type" / "this declaration has no type ...". cl compiles all of it (prints 11).
- Expected by C90 6.5.2 / 6.7.1: valid. The manual's chapter 7 says "The whole of C90". Old-style definitions, which 1.13 took "as TI's and
  the board makers' older sources are written", come with implicit int more often than not.
- Confidence: high that it is valid C90 and refused; whether to take it is a decision already made once - listed so it is made knowingly.

## 16. Documentation and texts that no longer match the programs
All confirmed by reading the shipped text and running the program.
- shalimar `-h` (`Compiler-Si\src\Driver.cpp:48-60`): says "shalimar 1.3 - the Shalimar compiler" where --version says "the Shalimar language
  compiler"; "usage: shc [options] file.shm" (the program is shalimar.exe, the examples and the Help say .shl); and the TI-link paragraph of finding 12.
- docs\RIDE_Manual.html chapter 17 (the page docs\Shalimar_Reference/C90_Reference/Cpp11_Reference lead to): lists `-lNAME` - shalimar answers
  "unknown option -lm" (the option is `--with=<path>`); gives the banner as "Shalimar 1.2" (it is 1.3); says "Shalimar carries no line info"
  where the usage has `-g`; `--no-search` described as "do not add the default library search" (it stops the search of sibling files).
- RIDE_Manual chapter 15 (c90): no `-rts=`, no object/library inputs (1.14), no `-E`; "--version print the banner and stop" (it prints
  `c90 1.16 - ISO C 90 compiler` and the copyright); chapter 7 "no inline as a C99 keyword" (finding 11).
- RIDE_Manual chapter 16 (cpp11): "refuses .c by name" with no word of `-xc++`, which the project rule and the Help's "One compiler to a
  project" stand on; no `-rts=`, `-E`.
- cpp11 `parser\Parser.cpp:125`: `struct s { int asm; };` in a .c read as C++ answers "'asm' is not supported yet" - asm has been supported since 1.96; the fault is a keyword used as a name.
- cpp11 `Preprocessor.cpp:845-847`: when both definitions are in the library's headers the warning calls the second "this program's definition" (reading only).

---

## Checked and found right (so the next reader need not repeat it)
- cpp11 1.96 asm: file scope, function, member function, template, lambda, `if`/`for` bodies, -O0 and -O2 on sim6747 (`as1.cpp`); refused for Windows.
- cpp11 1.96 / c90 1.12 integer-to-pointer initialisers: tables, nested pointer casts, masks on the C6747 (`ip.cpp`, `a4b.c`); derived-to-base of a constant adjusts and null stays null.
- cpp11 1.99/2.0: `_Z`/`?` names for volatile and const-volatile pointer parameters, typedef'd ones, member defined without the volatile, pointers to such functions - all cl's (`v1.cpp`); lambda capture returned by copy twice, shadowed in nested blocks (`l1.cpp`); inherited constructor template names and `?$RT1@r@@3AEBHEB` equal cl's; `-g` with reference parameters builds on both targets (`ih3.cpp`).
- cpp11 2.0 NULL: program's `((void *)0)` before or after the library's headers stays 0 (`n1.cpp`, `n3.cpp`). After an explicit `#undef NULL` the program's own is taken and `int *p = NULL;` is refused, as cl refuses it in C++ (`n2.cpp`) - correct, though outside the "NULL stays 0" promise.
- __cregister in both compilers: the documented errors (read-only, write-only, address, ++/--) all given, identical text; two files using CSR link (`cg.c`, `cr1.c`/`cr2.c`).
- `interrupt`, `__interrupt`, `#pragma INTERRUPT`/`NMI_INTERRUPT` in the C and C++ forms, each compiler; IRP/NRP; refused shapes (arguments, non-void) (`p1.c`, `p2.cpp`, `kw.c`).
- c90 1.12-1.13 calls: implicit declarations and `int f();` across files with char/short/float/long/struct arguments and 11 arguments, Windows and C6747, equal cl (`u1.c`/`u2.c`, `k2.c`, `k4.c`, `im1.c`); redefinition checks (`rd1-4.c`).
- c90's own run-c90.ps1: 30 of 30 with the built tools.
- shalimar 1.3 on Windows: strlen, atoi, atof, frexp, modf, remquo, strcmp, labs, lround, strspn, difftime, getenv through the per-function wrappers give C's answers (`w1.shl`). MANIFEST's versions and --version lines agree with the programs for all three.
