# The full-scale audit of 2026-12-16: its compiler reproducers

The files the audit's compiler findings were shown with (`docs\reviews\full-audit-2026-12-16\3-compilers.md`; the
audit's own folder was `w3`), kept by its regression package (WP1.0 of the mending plan) so a reboot cannot take them.
Each finding the mending plan acts on also has a case in a suite, which is what decides whether it is mended; these
are the originals, as the audit ran them.

| file | finding | what it shows | in the suites |
|---|---|---|---|
| `H.c` | C1 | cpp11 -O2 on the C6747 (as C++, or `-xc++`): a pointer stepped between two accesses was left in a register nothing wrote. cl prints `19 -1 3`. Mended in cpp11 2.4. | cpp11 `tests\conformance` `a1216/c1_stepped_pointer` |
| `ll2.c` | C2 | a `long long` or `double` stored to an element whose subscript computes in a condition: c90 lost the subscript. Mended in c90 1.19. | c90 `tests\cases\audit.tsv` `ll2`; cpp11 `a1216/c2_long_long_subscript` |
| `reg.c` | C3 | C names that are C6747 registers (`B3`, `a4`, `b15`, `A0`). cl prints `42 17`. Mended in c90 1.19 and asm6x 1.9. | c90 `reg`; cpp11 `a1216/c3_register_names` |
| `kw\` | C4 (and C3) | the name probes: 179 names (MASM's words, C6000 registers and mnemonics) as a function and as an object, ten as C++ `extern "C"`. `kw\kw.ps1` writes and runs them; `kw-known.txt` lists the builds that fail today - C4's, and two of C3's, marked: a function named `IRP` or `NRP` built by c90 for the C6747 at -O0 runs to address 0 (WP1.1). `kw-audit.txt` is the audit's own list, of 180 names: its `extern` is a keyword of C and is no longer probed, and `public`, a keyword of C++, with c90 only. | c90 `names-windows`, `names-tms6747`, `xmm0`; cpp11 `a1216/c4_assembler_words` |
| `bench\` | C18 (and C5) | sixteen kernels on the C6747, cycles from `sim6747 --run -p`. `bench\bench.ps1` measures c90 and cpp11 against the audit's table (no kernel more than 5% slower) and cl's output; `-Ti` adds cl6x 8.2.2, 8.3.13 and 8.5.0 at -O2 and -O0. | - (run at each Setup, C18) |
| `bg.c` | C19 | `int a[20000]` in a function: c90's own C6747 link gives a 16 KB stack, and the program dies in `printf` ("two results land in B0 in one cycle"). cpp11's link and cl print `339660`, `1096902`, `5404593`. | c90 `bg` (known failing until WP2.2) |
| `prev\` | C15, C23; found right | the faults of the TI-packages verdict checked again, and the fixes of 2026-12-15 (below). | see below |

The cl6x-built `d16` program of finding C5 is with the simulator's tests, `toolchain\TI\SIM6747\tests\programs\`
(the audit's own `d16n.out` with its caller `d16n.c`, TI's objects from all three cl6x versions, and a `.out` this
package linked from the first of them with a caller that prints). The random check that found C1, C2, C8
and C9 is `toolchain\Compilers\random-check\`.

## `prev\`

| file | what | the audit's verdict |
|---|---|---|
| `pA.c` | `#define NAME=5` (C15 A) and a macro defined twice differently | cpp11 refuses `NAME=5`; c90 and cl6x take it. cpp11 `a1216/c15a_define_no_space` (known until WP2.3) |
| `pB.c`, `pBm.c` | a file of tables only (C15 B) | c90: "the file defines no functions". c90 `tables` (known until WP2.1) |
| `pC.c` | two members of one name (C15 C) | c90 accepts it without a word. c90 `dupmember` (known until WP2.1) |
| `p13.c` | a direct call of an `interrupt` function (C23) | builds, and dies at address 0. c90 `intcall` (known until WP2.2), cpp11 `a1216/c23_interrupt_called` (until WP2.3) |
| `p1.cpp` | the base-to-derived C cast, through two bases | right |
| `p2.c`, `p3.c` | old-style parameters converted; `()` in every function type | right |
| `p5.c` | `&*pf` and calls through it | right |
| `p6.c` | a static in its own initialiser | right |
| `p8.cpp` | the twice-inherited constructor template | right |
| `p9.c` | static pointer arithmetic | right |
| `p10.c` | a parameter of function type | right |
| `p15.c` | implicit int (with its warnings; cpp11 refuses the old-style `helper(a)`) | right |
| `i1a.c`, `i1b.c`, `i1.h` | `inline` in two files | right |
