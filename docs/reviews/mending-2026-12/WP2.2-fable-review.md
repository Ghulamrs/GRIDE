# WP2.2 `fix/c90-codegen` (c90 1.21, commit 7f3e940 on f398a7a) - review, Fable 5.2, 2026-12-16

The review itself changed nothing in the repository; its two required corrections were then made in the commit that
adds this file, and the last section says what that commit did.
Scratch files, reproducers and the helper `run.sh` (cl, then c90 1.21 at -O0/-O2 on Windows and on the C6747 under
sim6747, each output compared with cl's) are in `C:\Users\gra\AppData\Local\Temp\claude\s\026830019871\scratchpad\fable22\`.

## Verdicts

| item | verdict | in one line |
|---|---|---|
| C7 `arr->m` | **APPROVED** | Right on both targets and levels; no shape found that breaks. |
| C9 postfix on a bit-field | **APPROVED WITH NOTES** | Right for every width and signedness tried; `a[i++].u++`, `p++->u++`, `gp()->u++` are still refused (as the prefix form is). |
| C12 member of a struct value | **APPROVED WITH NOTES** | Right; `?:` now copies the struct too (it worked before without a copy); one slot per use. |
| C16 headers | **APPROVED WITH NOTES** | Work, identical to cpp11's; the plan's "TI board sample using stdbool builds" is not evidenced; RIDE_Manual still says there is no `<stdbool.h>`. |
| C19 stack | **CHANGES REQUIRED** | 1 MB is right and bg.c runs, but the stack is at the bottom of RAM only by its size: moving the line in SECTIONS does nothing, and with any section over 1 MB the stack sits above the program's data again. The comments and both documents state the wrong cause. |
| C23 interrupt call | **CHANGES REQUIRED** | `(tick)();`, `(*tick)();`, `(&tick)();` still build and die at address 0; on the Windows target the word-form is now refused though it ran correctly in 1.19/1.20, while the pragma form is still accepted there. |
| Version, MANIFEST | **APPROVED** | 1.21 in `cc1Version`, MANIFEST, C90_Reference; `--version` agrees. |
| Documents | **CHANGES REQUIRED** (with C19, C23) | The stack sentences and the interrupt sentence say more than the code does. |
| Tests | **APPROVED WITH NOTES** | Suite ends "c90: as expected"; `.expected` equals cl's output; gaps listed below. |
| Line endings, unrelated changes | **APPROVED** | All 14 files CRLF in the working tree, blobs as their neighbours; nothing outside the package touched. |

## C7 - `arr->member` - APPROVED

`decay()` before the check in `postfix()`. The audit's reproducer returns 0. `fable22\c7a.c` (file-scope, local, const,
volatile and typedef'd arrays; array members `q.in->x`, `qa[1].in->x`; rows of a 2-D array `m2[1]->y`, `(*m2)->x`;
array parameters; `(c ? ga : la)->x`, `(ga, la)->y`; `&ga->y`; `sizeof(q.in->x)`; bit-field and array members through
`->`): equal to cl on Windows and C6747 at -O0 and -O2. Refusals keep their sense and position: `m->x` on a 2-D array
"not 'struct P [2] *'" (cl refuses too), `ia->x` "not 'int *'", `f->x` "not 'int (*)(void)'", `a.x` unchanged.

## C9 - postfix `++`/`--` on a bit-field - APPROVED WITH NOTES

`fable22\c9a.c`, `c9b.c`: unsigned and signed fields of 1, 2, 3, 4, 5, 7, 9, 11, 20, 31, 32, 36 and 40 bits, in
`char`, `short`, `int`, `long`, `long long` and a union; wrap up and down; neighbours in the storage unit intact;
`.`/`->`/`(*p).`/`p[0].`/nested members/arrays of structs/volatile; in `while`, `for`, `if`, `?:`, comma, arguments;
seven fields of one unit stepped 200 times; inlined and recursive use. All equal to cl on both targets at -O0 and -O2.
The result's type is the field's declared type, as a plain read of the field already is in c90 and in cl
(`(b.u++ - 1) < 0` is 0 in all three).

Notes:
1. Still refused, with the compound assignment's message, where the object is reached with an effect: `a[i++].u++`,
   `p++->u++`, `(*p++).u++`, `gp()->u++`, `a[f()].u--` (cl takes all five). The prefix form and `+=` refuse the same,
   as before, and the design log says so ("provided the object ... can be named twice"); C90_Reference does not.
   Not in the audit's wording, so not required here.
2. The suite has no bit-field wider than 20 bits, none `--` on unsigned, none in an array of structs.

## C12 - a member of a struct-valued assignment, comma or `?:` - APPROVED WITH NOTES

`fable22\c12b.c`, `c12c.c`, `fs.c`, `inl.c`: char/short/long long/double/float/bit-field/array/struct members; nested
members and arrays of structs; `(u = t = mk())`, `((t = mk()), u)`, `(*p = mk())`, `(arr[i++] = mk())`; unions; a
300-int struct; volatile source and target; struct members passed as arguments and returned (`return (t = mk(k)).in;`,
`take((g, t).ar[1])`); in `if`/`for`/`while`/`do`/`switch`/`return`; in recursion; in `sizeof` at file scope, in an
array length, an enumerator, a case label and a static initialiser. All equal to cl on both targets, -O0 and -O2
(the only differences were my own unsequenced tests, and one where cl reads `(g = mk(n)).y[i]` from `g` after a later
call has changed `g` - c90's value is the assignment's).

Lvalue checks against cl (`fable22\d.c` shapes): `(g = h).x = 5`, `(g = h).x++`, `(g, h).x += 2`, `mk().x = 1`,
`(c ? g : h).x = 5`, `&(g = h).x`, `&(c ? g : h).x`, `&mk().x`, `&(a, b)`, `&(a += b)`, `&(g = h)` are refused by both,
c90 with file:line:column on the operator. Still accepted, rightly: `getp()->x = 5`, `getp()->y++`, `&getp()->x`,
`mkq().pp->x = 14`, `&(a, p)->x`, `&(p = q)->x`, `&*(a, &b)`, `&(a, arr)[1]` (`fable22\r1.c`, equal to cl).

Notes:
1. `?:` is included although the audit found it working. It now copies the whole struct to a slot first:
   `w3\c04.c` (`(i ? ss[0] : ss[1]).b[2]`) has two such reads and gets 12 more instructions for each and 64 more bytes of frame on Windows.
   Correct, and it is what makes `&(c ? g : h).x` and `(c ? g : h).x = 5` refusals (both were accepted by 1.19); only
   the cost is new.
2. Every use takes its own slot of the struct's size for the whole function - a function with many such reads of a
   large struct grows its frame by that much each.
3. The message for `&(c ? g : h).x` names "a call's result, an assignment's or a comma's" - not `?:`.

## C16 - `<stdbool.h>`, `<iso646.h>` - APPROVED WITH NOTES

Both blobs are identical to `fix/cpp11-refusals` (stdbool.h f07d4f34, iso646.h 1c9025dc on both branches) and are in
`x64\Release\include\c`. `fable22\hb.c` (double inclusion, `bool` bit-field, array, parameter and return, every
iso646 word, the words inside `#if`): equal to cl on both targets, both levels. TI's own stdbool.h (8.2.2, 8.3.13,
8.5.0) has `typedef unsigned char _Bool` under strict ANSI only, so the header's and the Reference's "as cl6x has it
in strict C89" is accurate.

Notes:
1. In cl6x's default mode `_Bool` is the real type: `char a[(bool)2 == 1 ? 1 : -1];` compiles with all three cl6x and
   fails with `--strict_ansi`. Board code built by default cl6x that relies on `bool on = flags & 0x100;` gives 1
   there and 0 in c90. C90_Reference says exactly this; it is the plan's decision, recorded here as the risk it is.
2. The plan's done-line "A TI board sample using stdbool builds" has no evidence in the commit, the suite or the
   design log, and no example in `examples\` includes the header.
3. `docs\RIDE_Manual.html:218` (and the macOS manual) still list "no `_Bool`/`<stdbool.h>`"; C90_Reference corrects
   it, as it does for `inline` and `restrict`, so this follows the existing habit.

## C19 - the stack of c90's own C6747 link - CHANGES REQUIRED

What holds: `--stack_size=0x100000`; `w3\bg.c` prints cl's three numbers; codegen21's nine 20 KB frames run;
`fable22\lay.c` (two mallocs of 600 KB and 400 KB filled and checked around a 975 KB deep recursion) is intact with
GRIDE's lnk6x and with TI's lnk6x 8.3.13 and 8.5.0 + rts6740 (`C90_TI=`); a runaway recursion (`fable22\ovf.c`) stops
with "a 4-byte store at 0xbffffbc0, where the C6747 has no memory (down+58)". c6747-timer and c6747-timer-asm build
and print the same as with 1.19.

**Fault: the stack is not placed at the bottom of RAM; it lands there only while it is the largest section.**
lnk6x - GRIDE's and TI's - allocates output sections by descending size, ties by name, not in the command file's
order: `toolchain\TI\LNK6x\src\link.cpp:955-998` says so in words ("**The order output sections are allocated in is
descending size**, not the order the command file names them ... It cannot be the command file's order"). So moving
`.stack > RAM` to the first line of SECTIONS changes nothing; 1 MB wins a tie with the 1 MB `.sysmem` by name.
Any section over 1 MB goes below the stack again:

```c
/* fable22\lay2.c */
#include <stdio.h>
#include <stdlib.h>
static int huge[600000];            /* 2.4 MB */
static int hdata[300000] = { 1 };   /* 1.2 MB */
int main(void) { int loc; char *h1 = (char *)malloc(16);
    printf("local %lx huge %lx hdata %lx text %lx heap %lx\n", (unsigned long)&loc, (unsigned long)huge,
           (unsigned long)hdata, (unsigned long)main, (unsigned long)h1);
    return huge[5] + hdata[7]; }
```

```
c90 1.21, GRIDE's lnk6x:        local c046f4ac huge c0000000 hdata c024a324 text c0576e60 heap c046f510
c90 1.21, C90_TI=8.5.0 (TI's):  local c046ee4c huge c0000000 hdata c0249f00 text c0573ce0 heap c046ee88   (8.3.13 the same)
```

The stack is at 0xC036F4B0-0xC046F4B0, directly above `hdata`: an overflow writes the program's data without a word,
which is the audit's second sentence ("nothing notices an overflow") and what the plan's "places the stack as in
D15(e)" was to end. Stated as fact in three places and wrong in each: `Driver.cpp` (the comment over
`kTiLinkCommands` and the 1.21 note), the design log ("puts `.stack` first, so lnk6x lays it at the bottom of RAM"),
C90_Reference ("links with a 1 MB stack at the bottom of RAM").

A way that works with both linkers (tried, `fable22\split.cmd`, on lay2's object):

```
MEMORY { STACK : origin = 0xC0000000, length = 0x00100000
         RAM   : origin = 0xC0100000, length = 0x03F00000 }
SECTIONS { .stack > STACK   ... the rest > RAM }
```

```
GRIDE's lnk6x + rts6x:      local c00fffa4 huge c0100000 hdata c034a324 text c0576e60 heap c046f510
TI's lnk6x 8.5.0 + rts6740: local c00fffcc huge c0100000 hdata c0349f00 text c0573ce0 heap c046ee88
```

WP3.1's ti-link.cmd (D15 e) will meet the same rule.

Also: the suite has no test that the stack is below the data, and none that an overflow faults. With
`C90_TI=...8.2.2` the link fails on `__c6xabi_unwind_cpp_pr3`; 1.19 fails the same way, so it is not this package's.

## C23 - a call of an interrupt function - CHANGES REQUIRED

What holds: `w3\prev\p13.c` is refused with the plan's words, at the call's line and column (3:18); `interrupt`,
`__interrupt`, `void interrupt f`, `#pragma INTERRUPT`, `#pragma NMI_INTERRUPT`, an `extern` prototype named by the
pragma, the word or the pragma after the call (reported at the call, 4:7), a call inside the routine itself, a call
through a macro, an implicitly declared call made an interrupt function later: all refused on the C6747. Not refused,
rightly: a local or parameter function pointer of the same name, `int interrupt;` as a variable, `p = tick; p();`.
c6747-timer builds and ticks.

**Fault 1: a parenthesised or starred name is still called.** Only the `name(` path in `primary()` is checked.

```c
/* fable22\i6.c */
#include <stdio.h>
int ticks; interrupt void tick(void) { ticks++; }
int main(void) { (tick)(); (*tick)(); printf("ticks %d\n", ticks); return 0; }
```

```
c90 i6.c -arch tms6747 -o i6.out      -> builds, no message
sim6747 --run i6.out                  -> sim6747: at 0x00000000, cycle 14912: no instruction at this address
```

`(&tick)();` builds too. These are direct calls of a known function, the audit's fault unchanged; C90_Reference says
"A call of a function declared `interrupt` ... is an error". (A call through a pointer variable cannot be known and
is not asked for.)

**Fault 2: the Windows target.** There `interrupt` makes an ordinary function, and p13.c built and ran correctly:

```
c90 1.19  p13.c -o p13.exe   -> ticks 2
c90 1.21  p13.c -o p13.exe   -> error: 'tick' is an interrupt function, and an interrupt function is entered by the hardware, not called
```

while the pragma spelling of the same program on Windows still builds, with the old warning "the function is an
ordinary one here, not an interrupt service routine". So on Windows one spelling is refused for a reason that does
not apply there and the other is accepted; board code run on the host to test an ISR's logic by calling it stops
building. Either refuse on the C6747 only (where 1.20 produced a broken program), or decide Windows refuses both
spellings and say so; the suite checks the refusal on tms6747 only, which suggests the first was meant.

Tests: the suite has the pragma-after-call order only; the audit's own shape (the word, then the call) and
`__interrupt` are not in it.

## Version, MANIFEST, documents

- `c90 --version`: `c90 1.21 - ISO C 90 compiler`; `cc1Version`, `toolchain\MANIFEST.md` and C90_Reference agree. No
  other place carrying c90's number was found.
- C90_Reference and the design log: accurate for C7, C9, C12, C16. To correct with the faults above: the stack "at
  the bottom of RAM" and its cause (three places), and the interrupt sentence (parenthesised calls; Windows).
- C90_Reference does not mention postfix on a bit-field (a gap closed needs no line) nor its remaining limit.

## Tests and regressions

- `run-c90.ps1 -Bin ...\x64\Release`: every line ok, ends "c90: as expected". `codegen21.expected` equals cl's
  output of codegen21.c; cl6x 8.2.2/8.3.13/8.5.0 compile the case (one "expression has no effect" warning).
- 1.19 against 1.21, `-S`, every `.c` under `examples\`, c90's `tests\` and the audit's `w3\` (542 files, both
  targets, -O0 and -O2; `rob\r10_bomb.c`, a macro bomb, stopped by hand): 1918 identical; 8 differ - `w3\c03.c`
  (1.20's trigraph) and `w3\c04.c` (the `?:` copy of C12, note 1); 18 newly refused - p13.c and codegen21int.c (C23,
  p13.c on Windows too: fault 2), frontend20bad.c, pC.c and r40_initnest.c (1.20's). Nothing else moved.
- The random check on 40 new seeds (1001-1040, `fable22\fz\`): all 160 runs equal to cl.
- `-g` builds of codegen21.c: Windows -O0/-O2 and C6747 -O0 build and run.

## Line endings and scope

All 14 changed files: `w/crlf`, and by byte count every LF has its CR, no lone CR, final newline present. Blobs:
C90_Reference.html CRLF before and after (22/22); the other six modified files and the seven new ones LF in the
index, as `frontend20.c`, `stddef.h` and the rest of their folders are (`core.autocrlf=true`). `git diff --stat`
lists only the package's files; the diff has no unrelated hunk.

## What is required

1. C19: place `.stack` by a memory range of its own (or an address), not by its position in SECTIONS; correct the
   three texts; add a test with a section over 1 MB (addresses printed) and, if wanted, the overflow fault.
2. C23: refuse `(f)()`, `(*f)()`, `(&f)()` of an interrupt function; settle the Windows target (word and pragma
   alike) and test it; add the word-form (p13's shape) to the suite.

## Corrected in the commit that adds this file

1. **C19.** `kTiLinkCommands` gives the stack a memory range of its own: `STACK : origin = 0xC0000000, length =
   0x00100000`, `RAM : origin = 0xC0100000, length = 0x03F00000`, `.stack > STACK`. lay2.c now prints
   `local c00fffa4 huge c0100000 hdata c034a324` with GRIDE's lnk6x and `local c00fffcc huge c0100000 ...` with
   TI's 8.3.13 and 8.5.0 (`C90_TI=`); lay.c is intact with all three; bg.c prints cl's numbers; ovf.c stops at
   0xbffffbc0 as before. The Driver.cpp comment and 1.21 note, the design-log row and C90_Reference now give the
   range, not the line's position, as the cause. New case `codegen21stack.c` (2.4 MB of .bss, 1.2 MB of data): the
   stack's address is compared with the data's, the code's and the heap's.
2. **C23.** A call whose callee is a function's name under any number of `*`, `&` and parentheses is checked as
   `name(` is - `(tick)()`, `(*tick)()`, `(&tick)()`, `(**tick)()` - at once or, when the word or the pragma comes
   later, at the end of the file, reported at the start of the callee. A local or parameter pointer of the same name
   and a pointer kept in a variable are not refused. The refusal is for the C6747 only: for Windows p13.c builds and
   prints "ticks 2" again, with the word and with the pragma (which keeps its "ordinary one here" warning).
   C90_Reference and the design-log row say so. New case `codegen21isr.c`, five spellings by `-DFORM=n`: refused
   for the C6747, built and run for Windows.
3. Tests: `run-c90.ps1` ends "c90: as expected" (126 lines ok); RTS6x 38 of 38; the 112 example builds all build,
   c6747-timer and c6747-timer-asm printing what they print with 1.19; 40 more random seeds (1101-1140), all 160
   runs equal to cl. c90 stays 1.21.

## Follow-ups (the notes above, not done here)

- **C9:** postfix `++`/`--` on a bit-field whose object is reached with an effect - `a[i++].u++`, `p++->u++`,
  `gp()->u++`, `a[f()].u--` - is still refused, as the prefix form and `+=` are; cl takes them. C90_Reference does
  not name the limit.
- **C12:** each member read of a struct value takes a slot of the struct's size for the whole function, and `?:`,
  which worked without a copy, now copies; the message for `&(c ? g : h).x` does not name `?:`.
- **C16:** the plan's "a TI board sample using stdbool builds" is still without evidence; `bool` is an unsigned
  char where default cl6x has a real `_Bool`; RIDE_Manual still lists "no `<stdbool.h>`".
- **Tests:** no bit-field wider than 20 bits in the suite; no test that an overflow faults.
- With `C90_TI=...8.2.2` the link stops on `__c6xabi_unwind_cpp_pr3`, as with 1.19.
