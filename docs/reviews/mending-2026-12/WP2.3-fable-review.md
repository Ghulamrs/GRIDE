# WP2.3 `fix/cpp11-refusals` (cpp11 2.5, f07ea57 against 06b4b11) - independent review

Fable 5.2, 2026-12-16. The review itself changed nothing in the repository; what was corrected afterwards, in the commit that carries this file, is listed in the last section.

## Verdicts

| Item | Verdict | In one line |
|---|---|---|
| C7 `arr->m` | APPROVED | Right on both targets, -O0/-O2, in every shape tried. |
| C8 bit-field behind `?:`, comma, assignment | APPROVED WITH NOTES | The audit's forms and many more give the right values; a nested `?:` as an assignment target and `++(++(c ? s.a : s.b))` are still refused (cleanly). |
| C13 `F f1, f2;` | APPROVED WITH NOTES | Works at file, namespace, `extern "C"` and block scope; older neighbouring faults remain (class members, `F *p, f1;`). |
| C15 A `#define NAME=5` | APPROVED | Same warnings on the same lines as cl6x 8.2.2 / 8.3.13 / 8.5.0. |
| C16 headers | APPROVED WITH NOTES | Right in C++ and in C (c90 1.19 of this branch already uses them); the `unsigned char` bool has a silent trap. |
| C17 `restrict` | CHANGES REQUIRED (small) | Three shapes of valid C++ with `restrict` as a name, accepted by 2.4, are now refused. Either narrow the rule or decide to follow TI and say so. |
| C21 uncaptured local | APPROVED WITH NOTES | Message right and well placed, no stale state; a `static` local in a lambda is still refused as "not declared" (as in 2.4). |
| C23 call of an interrupt function | APPROVED WITH NOTES | The reproducer is refused; a call written before the `interrupt` declaration still builds and dies at 0. |
| Version, MANIFEST, design log, README, cases, baselines | APPROVED | 2.5 everywhere it should be; p205 and the filtered suites rerun without regression. |
| Cpp11_Reference.html | CHANGES REQUIRED (one sentence) | Says TI's compilers refuse a direct call of an interrupt function. They do not. |
| Line endings, unrelated changes | APPROVED | No mixed endings, nothing outside the package. |

## What was run

- Audit reproducers with 2.5:
  - `bf1.cpp` gives `100 101 -3 11 -3 5 1` on Windows and C6747 at -O0/-O1/-O2, equal to cl.
  - `dg.cpp` gives "'x' is not captured by this lambda" at 1:57.
  - `prev\pA.c` gives the two warnings and then the reproducer's own error (`0 =5`), exactly as the three cl6x do.
  - `prev\p13.c` is refused on both targets.
  - `in1.c` keeps the intrinsic messages word for word (compared with 2.4), and its `restrict` line now passes.
- The four random programs the audit kept (`fz\w216, w254, w262, w292`) now match cl's output on Windows and C6747 at -O0 and -O2.
- Conformance, rerun for the review (the full runs were not repeated then):
  - Windows `-Filter "p205|p3pp"`, 54 cases: fixed 0, regressed 0.
  - Windows `-Filter "bit|cond|lambda|comma|assign|capture|typedef|interrupt|arrow|increment"`, 253 cases: fixed 0, regressed 0.
  - C6747 `-Filter p205`: 7 pos pass and 4 neg refused at -O0/-O1/-O2, regressed 0.
- `c6747-timer\main.c` and `c6747-timer-asm\main.c` compile for tms6747.
- References: cl (VS 2022), VS's clang++ as a second opinion, cl6x 8.2.2 / 8.3.13 / 8.5.0. clang cannot compile an assignment to a bit-field `?:` ("cannot compile this conditional operator yet") and cl refuses several (C2106), so the C8 values beyond the audit's were checked by hand.

## C7 - APPROVED

A program with these shapes gives output equal to clang's on both targets at -O0 and -O2:
- global, local and member arrays (`w.in->x`, `this->in->y`), `grid[1]->x`;
- an array of a class with its own `operator->` (`pa->x` is the built-in on the decayed pointer, `pa[0]->x` the overloaded one);
- a virtual call `da->v()`, templates (`T (&a)[N]`, `H<T>::arr->x`), a lambda, `sizeof(a->x)`, `decltype(a->x)`.

Still refused, rightly: `g->x` for `Q g[2][2]`, `ia->x` for `int ia[2]`, `c->x = 1` for a const array. The test ar01 covers the item.

## C8 - APPROVED WITH NOTES

Right on both targets at -O0/-O1/-O2, all six runs identical:
- mixed arms (`(c ? x : s.a) = 77`), value and truncation of the assignment (`(c ? s.b : s.a) = 40` gives 8), all ten compound operators, operands evaluated once;
- chains (`(c ? s.a : s.b) = (c ? s.b : s.a) = 4`, `((c ? s.a : s.b) = 5) = 6`);
- `bool`, enum, 40-bit `long long` and 33-bit `unsigned long long` fields, volatile fields and structs, a union's fields;
- `++`/`--` prefix and postfix, three-deep commas, member functions with implicit `this`, templates, lambdas in lambdas with `[&]` and `[=] mutable`, `s.*pm` as the other arm;
- conditions of `while`/`for`/`switch`, `throw`, namespace-scope initialisers, default arguments, default member initialisers, a class value with `operator int`.

Refusals are at the right line and column: `&(c ? s.a : s.b)`, `&(s.d, s.a)`, `&(s.a = 1)`, `&++s.a`, `int &r = ...` for each, `int &f() { return c ? s.a : s.b; }`, const objects. `const int &` takes a copy.

The code generator's note works, in a header too: `k += (int &)s.a;` gives `codegen: 'a' is a bit-field and has no address` then `cg.cpp:5:3: note: the statement whose code was being written`.

Notes:

1. **A nested `?:` with bit-field arms is not assignable.** Reading works; writing is refused.
   `struct S { int a : 4; int b : 4; int d; } s; int main() { (s.d ? (s.d > 1 ? s.a : s.b) : s.a) = 2; return s.a - 2; }`
   gives `error: the left of '=' is not something that can be assigned to`. The same for `(c1 ? s.b : c2 ? s.b : s.a) = 2` and `(c ? (s.a = 1) : s.b) = 3`. With plain ints the same shapes compile. Cause: the new `Conditional` carries the Lvalue mark, but `isGlvalue` (`parser\Parser.cpp:54`) knows only Var, MemberAccess, `*` and Comma, so the outer `?:` sees a non-lvalue arm and becomes a value.
2. **`++(++(c ? s.a : s.b))` is refused** ("the left of a compound assignment is not something that can be assigned to"). `++(++s.b)`, `++(++(c ? x : z))` with ints, and `((c ? s.a : s.b) += 1) += 1` compile. `incDec` through `throughBitField` leaves the arms without the Lvalue mark that the `takeAssigned` path sets.
3. Accepted though ill-formed (minor): `sizeof(c ? s.a : s.b)`, `sizeof((s.d, s.a))`, `sizeof(s.a = 1)` compile to 4; `sizeof(s.a)` is refused, and clang refuses the conditional form. `int &&r = (c ? s.a : s.b);` is accepted.
4. Not this package's, seen on the way: `(c ? s.c : s.c) - 5` with `unsigned c : 3` is 4294967294, the same as plain `s.c - 5` (the field is not promoted to int); and `(int &)s.a` reaches the code generator.
5. Tests: bf01/bf02 cover the audit's forms. No case for a mixed arm, a nested `?:`, the `&` refusal, or the code generator's note.

## C13 - APPROVED WITH NOTES

Right: three names, `extern F`, `static F`, `inline F`, in a namespace, in `extern "C" { }` and `extern "C" F c3, c4;`, `X<int>::F`, an alias (`using G = long(long)`), in a block mixed with objects (`F h1, h2; int x = 2, y; F *p = h1, h3;`), repeated (`F f1, f1;`).

Refusals are clear: `F f1, *pf;` ("declare 'pf' in a declaration of its own"), `static F` in a block, `F h1 = 0;`, `F f1, f2 { ... }`.

Notes (all the same in 2.4, none introduced here):

1. `struct S { F m1; };` ends with `target: no size for this type yet`, no file or line, and no statement note either. Same family as C13; worth an item of its own.
2. `F *pf, f1;` at namespace scope takes `f1` for a variable: a later `int f1(int a) {...}` gives "'f1' redeclares a variable as a function".
3. `int v, g(int), *h(void);` at namespace scope is "expected ';'" (an object followed by a function prototype in one declaration is accepted in a block).
4. The design log says an object after the functions "is refused by name"; `F f1, *pf;` is valid C++, so this is a documented limit, not a diagnosis of wrong code.

## C15 A - APPROVED

- `#define A=5`, `B"str"`, `C+1`, `F'c'`, `G[2]`, `H-3`, `I.5`, `J<:1:>`, `K??=x` each get the warning; `D/**/7` and `E(x)(x)` rightly do not.
- cl6x 8.2.2, 8.3.13 and 8.5.0 warn on exactly the same nine lines.
- Output `5 str 3 7 4 c 2 7 1.5 3 [=5] [+1]` on both targets.
- A continued line (`#define B\` newline `=6`) and an empty body (`#define C=`) work; `-E` shows the expansion.
- cl refuses (C2008), as the README says. pq04's move to "accepted" in both baselines follows pq01-03.

## C16 - APPROVED WITH NOTES

- A test with double inclusion, `#if true and not false`, all eleven words, bool in a struct and as a return type prints `1 7 244 1 1 1 1` from cpp11 on both targets as `.cpp`, and from c90 1.19 of this worktree on both targets. As `.c` with `-xc++` cpp11 compiles it on both targets (not run).
- The headers are in `x64\Release\include` and `include\c`; `stdbool.h` was compared and is identical to the source.
- A small C test that includes TI's own `<stdbool.h>` and `<iso646.h>` compiles with the three cl6x, also under `--strict_ansi`. GRIDE's two header files themselves were not run through cl6x.
- `common\compile\src\plan.cpp:30` already lists the five names as standard headers.

Notes:

1. **The C `bool` is an `unsigned char`, and that loses values without a word** (c90 1.19): `bool c = 256;` is 0, `bool d = 0.5;` is 0, `(bool)p` for a pointer is its low byte (63 in the trial), `b == true` is false for `bool b = 2`. TI's own header does the same only under strict ANSI; otherwise `bool` is the compiler's `_Bool` (read from TI's header, not run). So board code such as `bool on = flags & 0x100;` is false with c90. The header's comment says to test for zero, and the plan row asked for `unsigned char`, so this is as planned. It is still a wrong-result trap for an all-`.c` project and deserves a line in c90's reference, or a c90 warning when a `bool` is given a constant outside 0 and 1.
2. c90 on this branch already accepts both headers at 1.19, with no c90 version or document change. WP2.2 (c90 1.21) plans the same files: it should take these, not add its own.
3. `stdalign.h` defines `__alignas_is_defined` and `__alignof_is_defined`; the existing `<cstdalign>` defines only the first. Harmless.
4. The plan's "a TI board sample using stdbool builds" was not shown by the package and not tried here.

## C17 - CHANGES REQUIRED (small)

Right: `int *restrict p`, `*__restrict`, `*__restrict__ const`, `*restrict const`, `*restrict volatile`, `int *restrict*restrict pp`, `int (*restrict fp)(int)`, casts and `sizeof(int *restrict)`, `static_cast<int *__restrict>`, members, typedefs, lambda parameters and return types.

As a name it still works in: `int *restrict = &v, *q = restrict;`, `int *restrict{&v};`, `struct S { int *restrict; }`, `int restrict = 0; ... 2 *restrict`, `int *restrict[3];`. One improvement over 2.4: `typedef int restrict; const restrict *restrict q;` now compiles.

**Fault: valid C++ that 2.4 compiled is refused by 2.5** (each line is a whole program; 2.4 exit 0):

```
int *restrict(int *p) { return p; } int main() { int v = 0; return *restrict(&v); }
    2.5: 1:15: error: expected a name
int f(int *restrict) { return *restrict; } int main() { int v = 0; return f(&v); }
    2.5: 1:32: error: 'restrict' was not declared      (also with ", int n" after it)
int main() { int v = 0; int *restrict(&v); return *restrict; }
    2.5: 1:40: error: 'v' is a reference and has to be initialised here ...
struct A { int *restrict() { return 0; } }; int main() { A a; return a.restrict() != 0; }
    2.5: 1:26: error: expected a name
```

The cause is in `consumeRestrict` (`ParserType.cpp`). Its comment says `restrict` is the qualifier "only where a name could not be", but two of its cases are places where a name can be:
- before `(` (a function's name, or a variable with a parenthesised initialiser);
- with `nameOptional`, before `)` or `,` (a parameter's name).

The note attached to the new errors then tells the user to "leave it out here", which is the wrong advice for a name.

TI, for the judgement: a file with three shapes (the function named `restrict`, the parameter named `restrict`, and `int *restrict = &v;`) is refused by cl6x 8.2.2, 8.3.13 and 8.5.0 at line 1, the function ("expected an identifier"), in C++ and in C. Their errors cascade from there, so the other two shapes were not judged separately, and the `int *restrict(&v);` and member-function shapes were not put to cl6x. So there are two defensible ends, and the package is at neither:

- **Keep `restrict` a name** (what the comment promises). Take `(` as a qualifier's follower only when a `*` comes next (`int *restrict (*pf)(int)`), and in a parameter list before `)` or `,` take `restrict` as the parameter's name. That costs nothing: `void f(int *restrict);` declares the same function either way, and only abstract declarators that can never hold a name (casts, `sizeof`, template arguments) need the qualifier reading.
- **Or follow TI**: `restrict` after `*` is always the qualifier. Then the comment, Cpp11_Reference and the RTS6747 row should say a declarator cannot be named `restrict` after a `*`, and the note's wording should fit.

Other notes:

- Taken by all three cl6x but still refused here: `int &restrict r` and `X<int *restrict>`. `new int *restrict[2]` is refused here too (not tried with cl6x then). `X<int *__restrict>` was not confirmed in the review: the one probe that held it also held `X<int *restrict>` and failed on that. Messages are clear.
- The test rs01 has no case that keeps `restrict` a name. Whichever rule is chosen, one positive case and one negative case should pin it.

## C21 - APPROVED WITH NOTES

Right, with the caret on the name: a local, a parameter, a `for` variable, an array in a range-for, inside a template (with the instantiation note), in a member function with `[this]`, a lambda in a lambda (`[=]` outside and `[]` inside, and the reverse), `x.y`, `x = 2`, `&x`, `y(3)`.

No false message: a local that has gone out of scope, one declared after the lambda, a later function, a later namespace-scope initialiser and a later class all say "was not declared". Shadowing by the lambda's own parameter or local compiles. A const with a known value still needs no capture.

Notes (the first two as in 2.4):

1. **A `static` local named in a lambda is refused**: `int main() { static int s = 1; auto f = []() { return s; }; return f() - 1; }` gives "'s' was not declared". It is valid, needs no capture, and gets exactly the misleading message C21 was about.
2. `int x = 7; int main() { int x = 1; auto f = []() { return x; }; return f(); }` compiles and returns 7 (the global); it should be refused as not captured.
3. `sizeof(x)` of an uncaptured local now says "not captured", with advice to capture; no capture is needed there. Presumably "not declared" in 2.4 (not run there), and `decltype(x)` presumably the same (not tried then). Neither message is right.
4. Test lc01 covers one shape only.

## C23 - APPROVED WITH NOTES

Right on the C6747: `tick();`, `::tick();`, a function declared `__interrupt`, one named by `#pragma NMI_INTERRUPT` before the call, and `#pragma INTERRUPT` before the call. `tick();` is refused on Windows too.

Not refused: `(tick)()`, `(*tick)()`, `(&tick)()` (a way round the check; acceptable).

Notes:

1. **The audit's fault remains when the call comes before the word.**
   `int ticks; void tick(void); int main(void) { tick(); ... } interrupt void tick(void) { ticks++; }`
   compiles without a message, and `sim6747` ends "at 0x00000000 ... no instruction at this address". With `#pragma INTERRUPT(later)` after the call, the call also compiles without a message (not run in the simulator). A prototype without the word in a header and the word on the definition is an ordinary way to write it. The check needs the calls kept and looked at when the unit ends, as `mainUses_` is.
2. `interruptFns_` is keyed by the bare name (older than this package). With a global `interrupt void tick()`, a call of `N::tick()` from inside namespace N is now refused as a call of the interrupt function. In 2.4 that program built and died at 0 (C6747) or failed to link (Windows), so the refusal is no loss, but its message blames the wrong function. Because of this refusal, a member function, a pointer, a lambda or a function object sharing the name could not be probed.
3. cl6x 8.2.2, 8.3.13 and 8.5.0 compile `p13.c` with no diagnostic. The refusal is GRIDE's own; see the document fault below.

## Version and documents

- `Version.h` 2.5, seal file name `cxx1-2.5.dat`, banner `cpp11 2.5`; MANIFEST row 2.5; design log row present and matching what was found (2118 cases, p205 7 pos + 4 neg). README, cases.tsv and both baselines agree with each other and with the reruns.
- **Cpp11_Reference.html - CHANGES REQUIRED:** "As TI's do too (2.5): ... and a direct call of an `interrupt` function is an error". All three cl6x accept the call silently. Move that clause out of the "As TI's do" sentence.
- RTS6747_Reference.html names "c90 1.20" (restrict) and "c90 1.21" (interrupt call); on this branch c90 is 1.19. True only once WP2.1 and WP2.2 are merged.
- `fix/c90-front-end` (c90 1.20) merges with a conflict in `toolchain\MANIFEST.md` only (neighbouring rows; trivial).
- If C17 is settled as "follow TI", the documents need the sentence about `restrict` as a name; if as "keep it a name", they are right as written.

## Line endings and scope

- `git ls-files --eol` plus CR and LF counts for all 48 files: every file has CR count equal to LF count (CRLF throughout), except `README.md`, `cases.tsv`, `baseline.tsv`, `baseline-c6747.tsv`, which have 0 CR (LF, `-text`, by design).
- Index forms match the neighbours: sources `i/lf w/crlf`, `Walker.cpp` and `Cpp11_Reference.html` `i/crlf` as at the base, the p205 cases `i/crlf -text` like p199's. Every file ends with a newline.
- The diff touches nothing outside the package: cpp11 sources, its headers, the two shared C headers, the conformance set, three documents, MANIFEST.

## After the review: what the second commit corrected, and what is left

Corrected in the commit that carries this file (cpp11 stays 2.5):

- **C17.** `restrict` is a name wherever C++ lets a name stand: the four programs above compile and run as in 2.4. It is the qualifier before the declared name, another `*`, `const`/`volatile`, or `(*`, and always in a type-id, which can hold no name: casts, `sizeof`, template arguments, `new`, an alias, a trailing return type. `X<int *restrict>` and `new int *restrict[2]` are taken now. The note under an error at the word no longer says "leave it out here" of a name. New cases: rs02 (the name) and rs03 (the type-ids and `int *restrict (*pick(void))(int *restrict)`); cl gives the expected output of both, cl6x 8.3.13 and 8.5.0 accept rs03 (8.2.2 has no `using` alias or trailing return type), and all three refuse rs02 from its line 3 on, the function named `restrict` first ("expected an identifier"), `restrict` being their keyword. One thing seen on the way: cl6x refuses `int (*restrict fp)(int)` ("a pointer or reference to function type may not be qualified by restrict"), which the review had listed as right; cpp11 reads and ignores it, and rs03 does not use it.
- **C8, notes 1 to 3.** A nested `?:` with a bit-field arm, and an assignment to a bit-field as an arm, are assignable; `++(++(c ? s.a : s.b))` and `--(--(s.d, s.b))` go on; `sizeof` of a `?:`, comma or assignment that names a bit-field is refused. New cases: pos bf03 (mixed arm, nested, chains; values by hand, and cl's build of the per-arm equivalents agrees), neg bf03 (`&(c ? s.a : s.b)`), neg bf04 (the sizeof; cl accepts it, clang refuses).
- **C23, notes 1 and 2.** Every direct call with no arguments is kept by the symbol it resolved to and looked at when the file has been read and the templates instantiated, so a call before the word, or before `#pragma INTERRUPT`, is refused; a call after the declaration is still refused where it stands, each one. The routines are keyed as the table of functions is (the namespace before the name, the plain name with C linkage), so `N::tick` beside an interrupt `::tick` is an ordinary function: it had been compiled as an interrupt routine too, and the trial now prints 2220 on both targets. An interrupt routine in a namespace, one defined with a qualified name and one named by the pragma with C linkage are still interrupt routines (three `B IRP` in the listing). New case: neg ir02.
- **C21, note 3.** In `sizeof`, `decltype` or another unevaluated operand the message says that C++11 asks for no capture there and that the compiler does not read the local in a lambda yet, with the advice to take the size or type outside.
- **Documents.** Cpp11_Reference: the interrupt call is GRIDE's own diagnosis, not TI's, and the `restrict` rule is stated. RTS6747_Reference: the two rows say the same. Design log row and the 2.5 comment in `Version.h` extended.

Checks for the second commit: cpp11 rebuilt (cxx1.vcxproj alone). Whole Windows conformance, 2124 cases at -O0 and -O2: regressed 1, the machine's known `q200/limits/b34_placeholders_10` at -O2; fixed 0. C6747 subset `^(p16|p17|p18|p19|p2|w6)`, 263 cases at -O0, -O1, -O2: regressed 0. p205: 10 pos pass, 7 neg refused, on both targets at every level; the six new cases frozen into both baselines by `-Filter` and `-Freeze`. RTS6x: 38 of 38. Both timer examples compile.

Left as follow-ups (none introduced by the package):

1. C21 notes 1 and 2: a `static` local named in a lambda is "was not declared"; a global shadowed by an uncaptured local is read in its place.
2. C13 notes 1 to 3: a member function declared through a function typedef (`target: no size for this type yet`), `F *pf, f1;`, and `int v, g(int);` at namespace scope.
3. C16 note 1: the C `bool` of `<stdbool.h>` is an unsigned char; c90's reference should say so, or c90 warn. Note 2: WP2.2 should take these two headers as they are.
4. C17: `int &restrict r` (cl6x takes it) is still refused; `restrict` on a pointer to a function is ignored where cl6x refuses it.
5. C8 notes 3 and 4: `int &&r = (c ? s.a : s.b);` is accepted; an unsigned bit-field is not promoted to int; `(int &)s.a` reaches the code generator.
6. C23: `(tick)()` and a call through a pointer are not refused; a template that calls an interrupt function is refused where it is written, instantiated or not.
7. RTS6747_Reference names c90 1.20 and 1.21, which arrive with WP2.1 and WP2.2; `toolchain\MANIFEST.md` will conflict with `fix/c90-front-end` on neighbouring rows.
