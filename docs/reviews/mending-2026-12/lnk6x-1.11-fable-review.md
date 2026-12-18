# lnk6x 1.11 (R_C6000_ALIGN / FPHEAD / NOCMP passed over) - approval review

Reviewer: Claude Fable 5.2, 2026-12-16. Change: branch `fix/lnk6x-align`, commit 6ec37e5, against main (06b4b11).

## Verdict: CHANGES REQUIRED (two small ones)

The decision itself is right and is confirmed against the ABI text and against TI's own linker in all
three versions: the three types are markers, TI's linker changes no byte and no address because of them,
and lnk6x places every input section whole at its own `sh_addralign`. Two things must be mended before
the merge:

1. **R1 - a trailing `.align` indexes one past the section's bytes** (`link.cpp:1574`). The Release
   program gets away with it; the Debug program stops in an assertion box and hangs the link.
2. **R2 - the test does not catch a wrong layout**, and covers neither R1's case nor NOCMP nor FPHEAD.
   A linker that ignores `sh_addralign` above 4 for code passes it 3 of 3.

Everything below was run on this machine; my files are in
`C:\Users\gra\AppData\Local\Temp\claude\890398d87dd2c622\efc6ab99-87f9-45e5-bcbd-55ad5df7bc06\scratchpad\align\review\`
(`elf.ps1`, `exp.ps1`, `ti\*.asm`, `ti\*.c`). Nothing was committed, staged, merged or pushed; the main
checkout was not touched.

## 1. Is passing the three over right?

### The ABI

SPRAB89A (the copy at `C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\doc\SPRAB89A.pdf`), 13.5.1, Table 30:
ALIGN 253, FPHEAD 254, NOCMP 255, operation "None"; the field table gives them "none / none". The text
under the table:

> "R_C6000_ALIGN and R_C6000_FPHEAD are used as markers for the C64+ compressor. They have no effect under the ABI."

It goes on to say that a tool combining relocatable files into relocatable files (a partial link) should
preserve them or mark the section NOCMP, and that NOCMP "marks a section as being uncompressable".
lnk6x has no `-r` (nothing in `src\*.cpp` answers `-r`, `--relocatable` or a partial link), so the
preserving duty does not arise.

### What the markers carry (ofd6x -v, the same in 8.2.2, 8.3.13 and 8.5.0 LTS)

| type | where the assembler writes it | offset | symbol | addend |
|---|---|---|---|---|
| ALIGN 253 | `.align 8` or more in a code section (`.align 4` wrote none; none in `.const`); 8.5.0's `#pragma CODE_ALIGN(f, 64)` in C | where the alignment falls - can equal the section's size (R1) | the section's own section symbol | the alignment asked: 8, 0x10, 0x20, 0x40, 0x80 |
| NOCMP 255 | `.nocmp`, and data placed in a code section (W9999 "This section will not be compressed") | inside the section (0, 0x1c, 0x20, 0x30 seen) | the section symbol | 0 |
| FPHEAD 254 | an explicit `.fphead n, l, W, BU, nobr, nosat, 0000001b` directive at a fetch packet's start | the packet's start (0), not the header word at +0x1c | the section symbol | 0x180 (the directive's fields; not an address) |

Neither the symbol nor the addend asks anything of a non-compacting linker: the symbol is always the
section the relocation is in, and in every object I made the largest ALIGN addend of a section is no
more than that section's `sh_addralign` (`.align 64` gives a 64-aligned section, `.align 128` a
128-aligned one), so honouring `sh_addralign` honours every `.align`. The assembler has already written
the padding and the header word; a compact packet made by the assembler itself carries no FPHEAD at all
(align.asm's `.fphead` at 0x1c has none).

So all three do occur. cl6x on C at -O0/-O2/-O3/-ms3/-mf5 with -mv6740 wrote none of them in 8.2.2 and
8.3.13; 8.5.0 writes one ALIGN for `CODE_ALIGN` (the older two do not know the pragma). TI's own
`rts6740_elf.lib` has none in any of the three versions (`ofd6x -v` over the whole library: ABS32,
ABS_L16/H16, PCR_S21, PCR_L16/H16, NONE only).

### TI's linker on the same objects (`exp.ps1`)

For each version, TI's `lnk6x` linked a cl6x-built `main.c`, `tests\align-<v>.obj`, and my `edge`, `mix`
and `nocmp` objects (11 code sections, 9 ALIGN, 3 NOCMP) with `rts6740_elf.lib`, five ways:

- A: as assembled. B: every marker's type made R_C6000_NONE. C: every ALIGN addend made 0x100.
- D: `sh_addralign` of the marked sections made 4, markers kept. E: as D with the markers made NONE.

Result, the same in 8.2.2, 8.3.13 and 8.5.0 LTS:

```
A  rc=0 code bytes as the object's: True   add3=c1107000 ... bigf=c1107200 ...      (8.2.2)
B  rc=0 code bytes as the object's: True   (every address as A)
C  rc=0 code bytes as the object's: True   (every address as A)
A against B: loaded sections that differ: none      (only .debug_info, .debug_str, .strtab differ)
A against C: placement identical: True
D and E: identical to each other; bigf=c11071a0 - no longer on a 128 boundary
```

TI's linker writes every code section byte for byte as the object has it, puts it at the same address
with the markers and without them, ignores the addend, and takes the alignment from `sh_addralign`
alone (D = E, and the 128-aligned section loses its boundary when only the header says 4). The FPHEAD
object (`fph3.asm`) gave the same: code as the object's, no loaded section differing with the marker
made NONE, three versions.

**Conclusion: ignoring the three is what the ABI says and what TI's linker does.**

## 2. Does lnk6x really never move code inside an input section?

Read in `toolchain\TI\LNK6x\src\link.cpp`:

- Placement, `lay_out` (1099-1128): each part gets `align_up(end, c->align)` or
  `align_up(hole.first, c->align)` on absolute addresses, and is placed whole; `c->align` is the
  object's `sh_addralign` (`elf.cpp:39`). The output section's alignment is the largest of its parts
  (838) and its base is aligned to that (1150-1185).
- Trampolines (1496): a 32-byte, 32-aligned section of the linker's own, appended after the parts
  ("Never into a hole", 1105); a far call is redirected by its PCR_S21 field only (1554-1563).
- The unwind index (`compose_exidx`, 1244-1354): composed from the input `.c6xabi.exidx` entries into
  one section of the linker's own; it reads code addresses and moves no code.
- Merging: parts are ordered (818-831) and dropped whole by `eliminate`; nothing splits or pads inside one.

Measured with lnk6x 1.11 (built here from the worktree, `x64\Release\lnk6x.exe`): the 11 code sections
of each version's objects, linked with a c90 `main` and RTS6x, all lie on their own `sh_addralign`
(32, 64 and 128) and are byte for byte the object's; sim6747 prints `42 22 4 2 3 7 6 16 14 17 19 14`,
the expected values, for all three. The FPHEAD object prints `fr 7`. The claim holds.

## 3. Defects

### R1 (required) - a trailing `.align` reads `c->data[size]`: `link.cpp:1574`

A code section that ends with `.align 32` on a boundary gets an ALIGN whose offset equals the
section's size. The check at 1541 lets it by, rightly (width 0), and then 1574 forms
`&c->data[rl.offset]` with `rl.offset == c->data.size()` - outside the vector. Release never touches
the address and links correctly; the Debug program stops in the run-time library's box and waits.

Reproducer (`review\ti\e3.asm`, cl6x 8.2.2 `-mv6740 --abi=eabi -c`):

```
        .sect ".text"
        .global e3f
e3f:    BNOP    .S2     B3,5
        NOP                     ; seven of these
        .align 32
```

`ofd6x -v e3.obj`: `.text` size 0x20, `R_C6000_ALIGN  Offset: 0x00000020  Addend: 0x00000020`.

```
Release 1.11:  lnk6x ... main3.obj e3.obj -l rts6x.lib -o r3.out   rc=0, sim6747 prints "e3 3"
Debug 1.11:    the same line never returns. The box:
               Debug Assertion Failed! ... include\vector  Line: 1931
               Expression: vector subscript out of range
```

(The Debug link of `tests\align-8.2.2.obj` alone is fine, so it is this case and nothing older.)

Fix, tried in a copy of the 1.11 sources: one line before `std::string e2; bool range = false;` at
`link.cpp:1573`, after the tally so the map still counts the markers:

```
            if (reloc_width(rl.type) == 0) continue;   /* a marker or NONE: nothing to write, and its offset may be the section's end */
```

With it the Debug program links `e3.obj` (rc 0, "e3 3") and the whole probe set, and that image is
identical (`cmp`) to Release 1.11's.

### R2 (required) - `tests\align.ps1` passes on a linker that ignores the alignment

The runner's one layout check is `add3 % 32 == 0` (align.ps1:52-54). Every `.text` piece in that link
has a size that is a multiple of 32, so add3 lands on a 32 boundary whether the linker aligns or not.
Mutant: 1.11 with one line added after `elf.cpp:39`,
`if ((c.flags & 4) && c.align > 4) c.align = 4;`

```
align.ps1 -Bin <mutant>:   align-8.2.2 as expected / align-8.3.13 as expected / align-8.5.0.LTS as expected / 3 of 3
```

The same mutant on my wider set puts the 128-aligned `bigf` at c11082e0 (1.11: c1108300), so a section
aligned above 32 does expose it. The commit message also says "the code byte for byte the object's";
the runner does not check that.

What the test does do well: it fails 3 of 3 on 1.10 (built here from 6ec37e5~1: "relocation type 253
is not handled") and passes 3 of 3 on 1.11, both the given `rel` folder and my own build; its map
parsing is right (`^\s*([0-9a-fA-F]{8})\s+add3\s*$` finds `c1107f60  add3`, `^R_C6000_ALIGN\s+2\s`
finds the tally line); a marker applied as a 4-byte relocation would overwrite the ADD or the BNOP and
the run would show it.

To change:

- `tests\align.asm`: add sections for (a) the trailing `.align` of R1, (b) `.align 128` in a section of
  its own, (c) `.nocmp`, (d) an explicit `.fphead` packet (`review\ti\fph3.asm` assembles in all three
  versions and runs), and have `align-main.c` call them; rebuild the three objects.
- `tests\align.ps1:48-56`: check every code section of the object against its own `sh_addralign` read
  from the object (not a fixed 32), compare its bytes in the `.out` with the object's, and expect the
  NOCMP and FPHEAD tallies. `review\elf.ps1` has a reader that does both in about 40 lines.

## 4. Notes (not blocking)

- N1, wording in `lnk.h:89-94` and the design log row: FPHEAD is written at the start of a packet that
  has an explicit `.fphead` directive, not "at a compact fetch packet's header" (the assembler's own
  packets carry none); NOCMP marks a whole section; ALIGN is not at every `.align` (`.align 4` writes
  none). The ABI's words are "markers for the C64+ compressor", which is TI's assembler stage - TI's
  linker does not compact either, as section 1 shows.
- N2: the map's heading "RELOCATIONS APPLIED" now lists markers that were passed over; harmless, the
  test leans on it.
- N3: `align.ps1` works in the fixed folder `%TEMP%\lnk6x-align`; two sessions running it at once
  would collide.
- N4: line endings of the new text files are as the rest (`i/lf w/crlf`); the three objects are binary.

## 5. Not re-run

The commit message's "RTS6x's C6747 tests 38 of 38 and sim6747's debug test 1 of 1 with 1.11" - not
repeated, to keep the machine free. The change only adds cases for types 253-255, which 1.10 refused
outright, so an object without them links exactly as before.

## 6. Commands

```
MSBuild toolchain/TI/LNK6x/lnk6x.vcxproj -p:Configuration=Release -p:Platform=x64 "-p:SolutionDir=D:/gra/Claude Test/GRIDE3-lnkalign/" -p:SolutionName=GRIDE3
   (and the same on git-archive copies of 6ec37e5~1 -> 1.10, 6ec37e5 Debug, 6ec37e5 + the mutant line)
& toolchain\TI\LNK6x\tests\align.ps1 -Bin <rel | bin110 | bin111 | binmut>      3/3, 0/3, 3/3, 3/3
cl6x -mv6740 --abi=eabi -c <x>.asm ; ofd6x -v ; dis6x                           three versions
& review\exp.ps1                                                                TI's linker, A to E
lnk6x -mv6740 --abi=eabi -i <bin>\lib\tms6747 ti-link.cmd main-g.obj align-<v>.obj edge-<v>.obj mix-<v>.obj nocmp-<v>.obj -l rts6x.lib --map -m g-<v>.map -o g-<v>.out ; sim6747 --run g-<v>.out
```

One process of mine was killed: the Debug lnk6x waiting in its assertion box (PID 7884). The worktree
build left `x64\Release\` (ignored by git); `git status` is clean apart from this file.

## 7. Corrections made

The same day, by the reviewer, as one commit on `fix/lnk6x-align` after 6ec37e5. The version stays lnk6x 1.11.

- **R1** - `link.cpp`, in `fix_up`, after the tally and before any byte is addressed:
  `if (reloc_width(rl.type) == 0) continue;`. A marker or R_C6000_NONE is counted and left. No other path
  forms `&data[offset]` for a width-0 relocation: `elf.cpp:120` reads only ABS32, EHTYPE and PREL31 of a
  REL table and checks `offset + 4 <= size` first; the trampoline and unwind-index passes take PCR_S21 and
  PREL31 only.
- **R2** - `tests\align.asm` now has, beside add3: a section closed by `.align 32` on a boundary (ALIGN at
  offset = size), two sections of `.align 128`, a `.nocmp` section and an explicit `.fphead` packet; the
  three objects were rebuilt (5 ALIGN, 1 FPHEAD, 1 NOCMP each, the same in the three versions).
  `tests\align.ps1` reads the object with the new `tests\elf.ps1` and checks every code section of it in
  the image: on its own `sh_addralign`, byte for byte the object's; the map's count of each marker against
  the object's; and the object itself for the cases (all three markers, an ALIGN at a section's end, two
  sections aligned above 32). Its work folder is `%TEMP%\lnk6x-align-<pid>`.
- **Notes** - N1: the wording in `lnk.h` and in the design log's row says what was measured. N2: the map
  adds one line under the table when a marker was counted: "R_C6000_ALIGN, R_C6000_FPHEAD and
  R_C6000_NOCMP are markers: counted, passed over, no byte written". N3: the work folder, above.

Results with the corrected sources (lnk6x built from the worktree, Release):

```
align.ps1, lnk6x 1.11:                 3 of 3 as expected ("align 42 22 8 8 10 6 4")
align.ps1, lnk6x 1.10:                 0 of 3 - "relocation type 253 is not handled"
align.ps1, 1.11 capping code sh_addralign at 4 (the mutant of R2):
                                       0 of 3 - ".text:big7 at c1108160 is not on its 128-byte boundary"
align.ps1, 1.11 Debug build:           3 of 3 (before R1 it stopped in the assertion box on such a section)
RTS6x tests\c6747.ps1, lnk6x 1.11:     38 of 38 runs as expected (rts6x.lib)
```

The Release test cannot see R1 by itself - the released program never touched the address - so the Debug
run above is its check; the test keeps the case in the objects.
