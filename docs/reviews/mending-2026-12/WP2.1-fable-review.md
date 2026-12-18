# WP2.1 `fix/c90-front-end` (c90 1.20, commit c6472d2 on 06b4b11) - review by Fable 5.2, 2026-12-16

Review only: nothing in the repository was changed, nothing committed (`git status` clean at c6472d2).
Tools: the worktree's `x64\Release\c90.exe` (1.20, built 15:35:43, after the last source edit at 15:35:38), main's 1.19,
Microsoft cl (x64), cl6x 8.2.2 / 8.3.13 / 8.5.0, sim6747. Scratch files: `scratchpad\fable21\r`, `r2`, `r3`.
Suite: `run-c90.ps1 -Bin <worktree>\x64\Release` ends **"c90: as expected"**, exit 0 (log: `fable21\suite.log`).
`frontend20.expected` is byte-for-byte what `cl -Zc:trigraphs frontend20.c frontend20tab.c` prints.

## Verdicts

| Item | Verdict |
|---|---|
| C6 nesting / stack | APPROVED WITH NOTES |
| C10 block-scoped tags | **CHANGES REQUIRED** (regression: a tag first named, then defined, in a block) |
| C11 `(int)3.9` | APPROVED |
| C14 `#if` short circuit | APPROVED |
| C15 B tables-only file | APPROVED WITH NOTES (cosmetic) |
| C15 C member declared twice | APPROVED |
| C17 `restrict` (c90) | APPROVED WITH NOTES |
| C22 trigraphs | APPROVED |
| Documents, manifest, design log, version | APPROVED WITH NOTES |
| Line endings, files touched | APPROVED |

## C10 - CHANGES REQUIRED

The audit's reproducer and every "define again in a block" case I tried are right and equal cl: hiding, `struct s;` in a
block, nested blocks, the outer tag back after the block, a typedef of the outer tag used beside an inner tag, unions,
a `for` body, a tag made in `sizeof` in one function and again in another (`r\t10g.c`, `t10e.c`, `t10h.c`: same output as cl).
A second definition in the same block is still "defined twice", and a wrong member says "'struct s' has no member 'a'", as cl.

**Fault (regression against 1.19; cl and all three cl6x accept).** A tag that is *named* in a block before it is
*defined* in that block becomes two types. `Parser::tagType` sends a use that finds no block tag to the file's
`TypeTable::structType`, which creates a file-scope incomplete type; the later `struct t {` in the block then makes a
fresh one. 1.19 compiled all three of these and printed cl's output:

```c
/* t10a.c */ int main(void){ struct t *p; struct t { int a; } v; v.a = 7; p = &v; printf("%d\n", p->a); return 0; }
/* t10b.c */ int main(void){ struct a { struct b *pb; int x; }; struct b { struct a *pa; int y; };
                             struct a va; struct b vb; va.pb = &vb; vb.pa = &va; ... }
/* t10j.c */ int main(void){ struct n { struct n *nx; struct m *o; int v; } a, b; struct m { int k; } mm; a.o = &mm; ... }
```

```
1.20: t10a.c:2:64: error: the left of '=' is 'struct t *' and this is 'struct t *' - a cast says you meant it
1.20: t10b.c:6:11: error: the left of '=' is 'struct b *' and this is 'struct b *' - a cast says you meant it
1.19: 7        / 4 3        / 3 4        (as cl; cl6x 8.2.2, 8.3.13, 8.5.0 compile t10a and t10j, rc=0)
```

The same hits `typedef struct node NODE; struct node { NODE *next; };` inside a function. C90 6.5.2.3: `struct t *p;`
with no `t` in sight declares `t` in the current scope, and the later definition completes that same type.
Suggested mend: in `tagType`, when a use finds no block tag, look the tag up in the file table *without creating it*;
only if it is not there either, make the block's tag now (`freshStruct` + `blockTags_`), so the later `struct t {` in the
same block finds and completes it. A tag named only in a block then also stops leaking into the file's table.
The test `frontend20.c` (`c10`, `c10b`) has self-reference and `struct t;` first, but no use-before-definition; add
t10a/t10b to it.

Note, not this package's: an enumerator declared again in a block (`enum e { A = 1 };` ... `{ enum e { A = 2, B }; }`)
is "'A' is declared twice" in 1.19 and 1.20 alike; cl accepts (`r\t10f.c`). Same family as C10, not in the audit.

## C6 - APPROVED WITH NOTES

Checked, both targets (Windows default, C6747 -O2):

| input | 1.19 | 1.20 |
|---|---|---|
| audit `rob\pp1000.c`, `cc3000.c` | 0xC00000FD | compile |
| audit `rob\bb3000.c` | 0xC00000FD | message, exit 1 |
| 2040 parentheses | crash | compiles; 2046 and up: message |
| 3000 of: `- `, `sizeof`, `(int)`, `a = `, `a ? 1 :`, `{` in an initialiser, `(` in a declarator, nested struct bodies, nested `switch` | - | message, exit 1, each with its own word ("operator", "cast", "initialiser", "declarator", "struct body", "statement") |
| 5000 `*` in a declarator, 5000 `[1]`, `#if` with 100,000 parentheses / 100,001 `!` / 300,000 terms | - | compile |
| sum of 200,000 and 400,000 terms, 200,000 commas, 200,000 `\|\|`, 50,000 `.x->x[0]` | - | compile (Windows) |
| 8 files of 400,000 terms on 8 threads (`-j 8`) | - | compile (worker threads get the reserve too) |
| `else if` x 2000 / x 3000 | compiles / crash | compiles / message (cl: C1026 on both) |

Notes:
1. **The backstop is a bigger stack, not a bound**: a sum of 1,000,000 terms still ends with 0xC00000FD and no message,
   and now takes about 4 minutes to end, because Windows Error Reporting walks the 256 MB stack (`r3\sum1m.c`; c90 started
   16:20:01, ended about 16:24; WerFault used 175 s of CPU). 400,000 terms compile. A count in the binary-operator loop
   (refuse a chain past, say, 250,000 with the same message) would close it. Not what the audit asked (3001 terms).
2. **Consecutive labels count as nesting**: more than about 2040 `case` labels in a row (`case 1: case 2: ... case 2045: return 1;`)
   are refused with "this statement is nested more than 2048 levels deep", and so are 3000 `L1: L2: ...` labels. 1.19 crashed
   on both (2040 cases: 0xC00000FD), so it is no regression; but cl and cl6x 8.2.2 / 8.3.13 / 8.5.0 compile 5000
   (`r3\case5000.c`), and nothing in such a switch looks nested. Reading a run of labels in a loop would lift it.
3. A block counts twice (statement + block): 1000 nested blocks compile, 1030 are refused while the message says 2048.
   The message does say "counted together"; cl stops far earlier.
4. The plan's row says `/STACK` 64 MB and "pp1000.c gives the message"; the commit reserves 256 MB and compiles 1000
   parentheses (cl does). Both departures are stated in `cc1.vcxproj` and the design log, and are improvements.
5. Compile time on the C6747 at -O2 grows faster than the chain: sum of 20,000 terms 66 s, 200,000 commas not done in
   8 minutes (stopped), against 3-7 s at -O0 or on Windows. The suite builds sum200k at the default level only. Not a fault of this package.

## C11 - APPROVED

`r\t11a.c` (file-scope and `static` local initialisers, enumerators, array lengths, bit-field widths, case labels,
`(long long)1e18`, `(unsigned long long)1.8e19`, `(unsigned)3e9`, `(short)-32768.9`, `(int)(1.5 + 2.6)`, `(int)3.9f`,
`sizeof(char[(int)7.9])`): Windows -O0 and -O2 give cl's output (same md5), C6747 -O0 and -O2 in sim6747 the same text.
cl6x x3 compile the audit's three lines. Still refused, rightly: `(int)d` of a variable (cl C2099),
`char a[(int)2.5 + 1.0]` (cl C2058), `enum { F = 3.9 }`. `(int)1e30` and `(int)(1.0/0.0)` are refused where cl takes them
with a warning or silently - undefined in C90, and the code comment says so.
Note, not this package's: `int a = 3.9;` at file scope is refused by 1.19 and 1.20 ("not an integer constant
expression"); cl takes it with C4244. Valid C90 (6.5.7: an arithmetic constant expression, converted). Worth an item.

## C14 - APPROVED

`r\t14.c`, eleven conditions (`1 || (1/0)`, `0 && (1 % 0)`, `1 || 0 && 1/0`, both `?:` arms, nested `?:`, `#elif`,
`LLONG_MIN / -1`, signs of `/` and `%`): all taken as the standard has them. Still errors, with cl agreeing on each:
`(1 || 1/0) && 1/0`, `0 || 1/0`, `1 && 1%0`, `1 ? 1/0 : 2`, `0 ? 2 : 1/0`, `0 && 1/(1-1) || 2/(2-2)`. Syntax errors in a
dead operand are still said (`1 || (`, `0 && )`, `1 ? 2`). `w3\c05.c` compiles on both targets. cl6x x3 take
`#if 2 || 1 / 0`. The 32-to-64-bit widening of `& | ^ && ||` is right and tested (C14E). Tests cover it.

## C15 B - APPROVED WITH NOTES

`w3\prev\pB.c` compiles on both targets; `pBm.c` + tables links and runs (Windows rc 0, sim6747 rc 0; also with `-g`).
Files of declarations only, of a static and a tentative definition only: compile silently. Empty file, comment only,
white space only, `#if 0 ... #endif` only: warning, exit 0 (cl: C4206; cl6x x3: silent).
Cosmetic: (a) a file whose only line is `#include "b2.c"` (an empty file) gets the warning as `./b2.c:1:1`, not at
itself; (b) for the `#if 0` file the line shown under the warning is blank. Neither worth holding the package.
Not this package's: a lone `;` at file scope is "expected a type" (cl and cl6x accept).

## C15 C - APPROVED

`w3\prev\pC.c`: "member 'r' is declared twice in struct S", line and column of the second `r` (checked across lines:
`x.c:3:8`). Also right for unions, `int a, b, a;`, bit-fields, a function-pointer member, an untagged struct ("in struct"),
a struct in a block. No false alarm for unnamed bit-fields, the same name in a nested struct or union, a member named as
an ordinary variable or as another struct's member, or `A` beside `a`. cl says C2020 on every refused case and cl6x x3
say "has already been declared in the current scope". Test `frontend20bad.c` covers it.

## C17 (c90) - APPROVED WITH NOTES

`short *restrict d`, `int *restrict *q`, `*restrict const`, `* const restrict`, unnamed prototype parameters,
`sizeof(int *restrict)`, a cast, a struct member, a typedef, `__restrict`, `__restrict__`: accepted. `w3\in1.c` gets past
the `restrict` line and keeps the intrinsics' note. `int restrict x;` keeps "expected ';'" with the reworded note.
`restrict` stays an ordinary name in `int *restrict;`, `int *restrict = 0;`, `int restrict = 2;`, `T *restrict, x;`.

Notes - two valid C90 programs that 1.19 compiled and 1.20 refuses (cl and cl6x x3 refuse both too, since `restrict` is
their keyword, so this is the right side to err on):
- `int f(int *restrict) { return *restrict; }` -> "a parameter of a definition needs a name" (a parameter named `restrict`).
- `int *restrict(int a) { ... }` -> "expected ')'" (a function named `restrict` returning a pointer).

`docs\C90_Reference.html` says "elsewhere `restrict` is a name, as C90 has it"; these two are the exceptions and could be
named there. The suite has no refused-`restrict` case; one line for `int restrict x;` would pin the note.

## C22 - APPROVED

`r2\g1.c` (all nine trigraphs in directives, `??=` and `??=??=` in macros, strings, character constants `'??/''` and `'??''`,
`???/`, `??/` splicing a line and a `//` comment, LF and CRLF copies): Windows, and C6747 -O2 in sim6747, print exactly
what `cl -Zc:trigraphs` prints. One warning a file, at the first trigraph's line and column (checked on line 3 of a
file and in an included header, which gets its own). `?? ` , `??x`, `???` are left alone. cl6x 8.2.2 / 8.3.13 / 8.5.0
replace trigraphs by default (`"x??/x41"` is 3 bytes: 0x78 0x41 0) and say nothing, so c90 now agrees with TI.
After a replacement, later messages on that line show the replaced text with columns that fit it (`g3.c`). `-E` shows
the replaced text. Tests cover the nine and the count; the splice and the warning's position are not in the suite.

## Documents, manifest, design log, version - APPROVED WITH NOTES

- `--version`: "c90 1.20 - ISO C 90 compiler". `MANIFEST.md`, `C90_Reference.html`, `Driver.cpp` agree. The design log
  has its row; `RIDE_Manual.html` mentions `restrict`.
- `GRIDE_Help.html:112` and five places in `GRIDE_Design_Diagrams.html` still say 1.19: right, the plan moves those at
  Setup time only.
- The built exe's stack reserve is inherited by worker threads (checked by run, above).
- To correct with the mends above: the Reference's "elsewhere restrict is a name" (C17 note) and, if C10 is mended as
  suggested, nothing else. The design log's C6 text ("3000 parentheses or blocks are refused") is accurate.

## Line endings and files touched - APPROVED

`git ls-files --eol` on all 19 files: every working copy is `w/crlf`, none mixed. No BOM added or removed; last-byte state
unchanged on the 14 existing files (`RIDE_Manual.html` still ends without a newline, as before). `git diff --check`
reports only the CRs of the two files stored CRLF in the index (`C90_Reference.html`, `cc1.vcxproj`), as on main.
Only the plan's files changed, plus the three documents, the manifest and the tests; nothing outside
`Compiler-Ci`, `docs` and `MANIFEST.md`.

## What must change before merge

1. C10: a tag first named and then defined in the same block must be one type (`r\t10a.c`, `t10b.c`, `t10j.c`), with
   those cases added to `frontend20.c`.

Worth doing in the same pass, not blocking: labels read in a loop (C6 note 2), a bound on operator-chain length so no
input ends in a silent stack overflow (C6 note 1), the Reference's sentence on `restrict`.

## Corrected after this review (the second commit on `fix/c90-front-end`, c90 still 1.20)

Asked for by the coordinator on the review above; one commit on top of c6472d2.

1. **C10 (the required change).** `Parser::tagType`: a use that finds the tag in no block takes the file's only if the
   file has one (`TypeTable::findStruct`, a look-up that makes nothing); otherwise the use declares the tag in its
   block and the later body completes it. `r\t10a.c`, `t10b.c`, `t10j.c` and the in-function
   `typedef struct node NODE; struct node { NODE *next; };` print cl's output; all four shapes are in `frontend20.c`
   (`c10c`), with the file's tag used in a block before the block's own and a tag named only in a block (`c10d`).
   cl6x 8.2.2, 8.3.13 and 8.5.0 compile the new `frontend20.c` (rc 0).
2. **C6 note 2.** A run of labels before a statement is read in a loop (`Parser::statement`, `PendingLabel`) and is not
   nesting: 5000 and 100,000 `case` labels in a row compile, 5000 run right on both targets. Cases are numbered and
   listed innermost first, as before, so the code is the same. Two errors the old reading hid are now said, as cl says
   them: `case 1: case 1:` ("duplicate case value 1") and `default: default:`.
3. **C6 note 1.** One expression may chain 250,000 operators - binary operators and commas, and postfix operators
   counted twice, since one makes up to two nodes - and is refused by name past that ("this expression is a chain of
   more than 250000 operators"); counted afresh for each statement, initialiser and constant expression. 250,000 `+`,
   `,` or `<` compile on Windows -O0/-O2 and C6747 -O0; 250,001 are refused in a second; a million-term sum is refused
   where it had taken four minutes to die. A run of labels is bounded at the same number. Found while checking that no
   input still ends silently: `#if` with 3,000,000 parentheses was a stack overflow too (100,000 compiled), so the
   `#if` evaluator's parentheses, prefix operators and `?:` are bounded at 2048 levels with a message.
4. **C17.** `C90_Reference.html` names the two exceptions; `run-c90.ps1` checks that `int restrict x;` is refused with
   the note.
5. The design log's WP2.1 row and `Driver.cpp`'s version note say the above.

Checks on the final binary: `run-c90.ps1` "c90: as expected" (96 ok lines; new: frontend20's tag and label lines,
case5000 built and run, sum300k and `int restrict x;` refused); RTS6x's C6747 tests 38 of 38; `-S` of 52 C files (the
audit's `w3\*.c`, `w3\prev\*.c` and the suite's cases) on both targets at -O0 and -O2, 174 assembly files: 166 the same
byte for byte as c6472d2's, 4 differ only in `__TIME__` (`c05.c`), 4 are `frontend20.c`, whose source changed; every
exit code the same.

Left, not corrected:
- A tag first named in a function definition's parameter list and defined in its body
  (`int f(struct t *p) { struct t { int a; } v; p = &v; ... }`) is two types in 1.20; 1.19 and the three cl6x take it
  (cl6x with "declaration is not visible outside of function"), cl refuses it as 1.20 does. C90 6.1.2.1 gives both the
  body's scope. Rare; it needs the parameter list's tags handed to the body's block.
- The chain bound was not run at its limit on the C6747 at -O2: that level's time grows with the square of the chain
  (20,000 terms 66 s), so 250,000 would take hours.
- 1,000,000 `*` in one declarator and 300,000 array dimensions did not finish in four minutes (50,000 and 20,000 take
  seconds); `F(F(...))` 100,000 macro calls deep took 12 GB before I stopped it. Slow rather than silent, and not
  examined further.
