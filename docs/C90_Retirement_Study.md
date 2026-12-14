# Can c90 be retired? A study for the next revision of GRIDE

2026-12-10. Asked by the user: "if we allow to accept .c & .s or .asm files to the cpp11 compiler, then there may be
a case when all files are .c only, so there should be a study to leave the c90 compiler for the next revision of the
GRIDE all Outlooks."

Measured against c90 1.13 and cpp11 1.97 (Setup 1.10.25 plus the case-blind suffix fix).

## Decision (2026-12-10)

The user's verdict, in three steps the same day: "use only cpp11 for both types of c or c++ project files"; "C read
as C++"; then the rule that settles it: **"If all files in the project without any exception are .c/.C only then it
may consider it c90 project otherwise it would be C++ and cpp11 would be using instead. Also s2c/c2s like features
only using c90 or shalimar etc."** Then "Yes, implement it": **done the same day, compile 1.12** (the planner the
three outlooks share, and each outlook's own planner for imported projects), in all three outlooks:

- **A C project stays C.** When every source the project builds is `.c` (in either case, `.C` included), it is a
  c90 project: every file is compiled by c90, as today. Read here as: its headers (`.h`) and any assembly
  (`.s`/`.asm`) do not change that - they are not C++ - while one `.cpp`, `.cc`, `.cxx` or `.hpp` does.
- **Any other project is a C++ project.** Every source in it goes to cpp11, its `.c` files read as C++ (what
  `-xc++` does today, chosen for the project as a whole rather than file by file). c90 and cpp11 no longer both
  compile files of one project.
- **c2s and Shalimar stay as they are.** c2s converts C to Shalimar and back by itself (it runs no compiler), and the
  C it reads and writes is C90, so C made by it is compiled by c90; Shalimar sources go to shalimar, which has its
  own back ends.
- **c90 stays in the toolchain** for those, and GRIDE's runtime (`toolchain\Windows\RT`) keeps building its
  59 `.c` files with c90: their functions must keep their C names, which a c90 project's calls and the C6747's
  assembly use.
- **What a C++ project of `.c` files has to mind**, from this study's measurements:
  - **Linkage**: every function its `.c` files define gets a C++ (decorated) name. One that assembly
    (`.s`/`.asm`), a prebuilt C library (thirdparty-mathx) or TI's runtime calls by its C name has to be declared
    `extern "C"` - the linker otherwise stops with "unresolved symbol" (measured 2026-12-10: `plain` against
    `?plain@@YAHH@Z` on Windows, `_Z5plaini` on the C6747).
  - **C written to C's rules** - the forms in the table below - is refused there (and has to be edited) or, for
    character constants and the like, compiles to a different program. The Help says so where it explains which
    compiler a project gets; the build's compile line already says why ("chosen: ...").
- For the record: today's per-file choice, c90 and cpp11 in one project, links into one program (measured
  2026-12-10 for Windows and the C6747: five c90 objects and two cpp11 objects, a C++ constructor run before C's
  `main`, a struct passed both ways). The rule replaces it so that one project has one language.

## Where c90 stands today

- **What it compiles.** Every `.c` file a project names, in all three outlooks, chosen by the planner by extension
  (`.c` is C, the project says `auto`); `toolchain.json` names it. cpp11 turns a `.c` away and points at c90, unless
  the project says `-xc++` (TI's `--cpp_default`), when cpp11 reads the file as C++.
- **Assembly is already shared.** Both compilers take `.s` and `.asm` among their inputs (c90 1.10, cpp11 1.93) and
  hand them to the target's assembler. Nothing about assembly depends on keeping or dropping c90.
- **Who else needs it.** GRIDE's runtime `grt`: 59 `.c` files of its own (`compat\` 22, `win\` 21, `start\` 5, `c\` 1,
  tests 19) are built by c90. RTS6x's C library is `.cpp` and already compiled by cpp11. The Examples hold 21 `.c`
  files (c-stats, c-example, c-demo, c-bank, showcase, ccs, the two C6747 timers, toolchain-demo's sieve.c,
  thirdparty-mathx). The About boxes, Options pages, `build-setup.ps1`, `test-setup.ps1` and the census name it.
- **A project of `.c` files only** builds today: every file goes to c90, and the link is the same as for C++.
  Nothing in GRIDE needs cpp11 to see the `.c` files for such a project to work.

## What would change if cpp11 compiled C as C++ (`-xc++` everywhere)

Measured: the repository's 71 `.c` files (tests and RTS6x left out) were each compiled with `c90 -S` and with
`cpp11 -xc++ -S`. 43 and 42 compiled, the rest failing on both for the same reason (include folders a project
supplies, not given here). **One** file compiled with c90 and not with cpp11: `grt\compat\time32.c` (`mktime` declared
`long long` in cpp11's header and `long` there, which C++ refuses and C allows across separate declarations of an
old library).

That number is low because GRIDE's own C is written as clean C that is also C++. User C is not, and the cost
is not in what stops but in what does not:

| C idiom | c90 | cpp11 `-xc++` |
|---|---|---|
| `sizeof('a')` | 4 | **1, with no message**, a different program |
| `int *p = malloc(n);` (no cast) | accepted | refused: `void *` needs a cast in C++ |
| `int class, new;` (C++ keywords as names) | accepted | refused |
| `enum e x = 1;` | accepted | refused |
| `undeclared(3)` with no prototype | warning (C90 implicit `int`) | refused |
| `int count; int count;` (tentative definitions) | accepted | refused: defined twice |
| `struct s { struct t {...} in; }; struct t keep;` | `t` at file scope | `t` is `s::t`: refused |
| `const int n = 5;` at file scope | external linkage | internal linkage: another file's `extern const int n` does not link |
| name of every function | `f` | a C++ (mangled) name: a C library or an assembly file calling `f` does not link without `extern "C"` |

The last two are link errors in a project of several files; `sizeof('a')`, and character-constant and promotion
rules of the same kind, are silent. **Dropping c90 and reading C as C++ is not recommended**: GRIDE would compile
programs that are valid C into something else, and the projects most likely to be all `.c` (TI and CCS projects,
board support libraries, the C6747 examples) are the ones written to C's rules.

## The options for the next revision

1. **Keep two programs (today).** Nothing to do. Cost: two compilers to keep level (the 1.13/1.97 suffix fix had
   to be made twice), two version lines in every About box, two entries in toolchain.json.
2. **One compiler program, two languages (recommended).** cpp11 gains `-xc` (and takes `.c` by name), and under it
   runs c90's front end — its parser, its C type rules and its C90 diagnostics — over the back ends the two already
   share in kind (x86-64 MASM, C6747). This is how cl, cl6x, gcc and clang are built: one driver, the language by
   suffix or `-x`. The user sees one compiler for C, C++ and assembly; a project of `.c` files only needs nothing
   else; C stays C. c90.exe can stay one revision as a thin name that calls `cpp11 -xc`, so existing projects, the
   runtime's build and toolchain.json keep working, then go. Cost: the larger change — the two front ends' trees
   are separate today (Compiler-Ci and C++Optimize), so either c90's front end is linked into cpp11 as a second
   front end, or cpp11's parser learns a C mode; the first keeps every C rule c90 already has.
3. **Drop c90, read C as C++.** Not recommended, for the reasons in the table.

Whichever is chosen, the outlooks need no new UI: the planner already chooses the compiler by extension and says
why on each compile line ("chosen: by extension"), so option 2 changes that line's tool name and nothing a user
does.

## Faults in c90 found by this study

Valid C90 that c90 refused, **fixed in c90 1.13** (the user's "the faults observed/reported by you just above in
c90 to be shunted out is required", 2026-12-10):

- `int *p = malloc(4 * sizeof *p);` - "'p' was not declared": a declarator's scope begins at its end, before the
  initialiser (C90 6.1.2.1), so `p` is in scope there.
- `int f(); int f(int x) { ... }` - "declared with 0 parameter(s), and this says 1": `int f();` gives no parameter
  information, and a later prototype whose types are unchanged by the default promotions is compatible (6.5.4.3).
- Old-style (K&R) function definitions, `int old(a, b) int a; int b; { ... }` - "expected a type": still standard
  C90 (6.7.1), and common in old TI and board-support sources. A parameter declared `char`, `short` or `float`
  there is taken as what it arrives as (`int`, `double`), with a warning.
- With the second: `int printf();` - no parameter information - would pass printf's arguments where the C6747's
  printf does not look for them, so the library's variadic functions declared so are called as `<stdio.h>`
  declares them, with a warning, as an implicit declaration of them already was (1.12).

Found with them, and left as it is: on Windows a C function cannot be named as one of MASM's instructions
(`add`, `sub`, `div` ...) - both compilers stop with "'add' is a name ml64 reserves". Older than this study.

## Upper and lower case in file names (the same request)

Windows names are the same file in either case, so GRIDE now reads every suffix case-blind: `LIB.C` is C and
`MAIN.CPP`, `UTIL.HPP` are C++, everywhere (c90 1.13, cpp11 1.97, the planner, the three outlooks). Before this,
c90 turned `.C` away as C++ (gcc's convention on a file system that tells `.C` from `.c`) and let `.CPP` through
as C, and cpp11 compiled `LIB.C` as C++ and took `MAIN.OBJ` for a source. GRIDE does not follow gcc's `.C`
convention: on Windows it cannot be relied on, since Explorer, cl and cl6x all treat `x.C` and `x.c` as one file.
