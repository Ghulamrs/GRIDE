# lnk6x 1.16: Part 3 of the review of 2026-12-21, done

Each rank of Part 3 of `lnk6x-review-2026-12-21.html`, and what lnk6x 1.16 does now. Every form was linked
by TI's lnk6x 8.2.2 and by lnk6x 1.16 from the same objects (TI's `rts6740_elf.lib`), and the sections and
segments of the two images compared; the programs were run on sim6747. TI's 8.3.13 and 8.5.0 were given the
same command files: they read every form as 8.2.2 does, except where noted. Test: `toolchain\TI\LNK6x\tests\forms.ps1`.

| Rank | Form | lnk6x 1.16 |
|---|---|---|
| 1 | `GROUP { a b c } > R`, `GROUP (name)` | The members one after another in the order written, placed as one unit by their total size, in one segment. A GROUP inside a GROUP, and a member with a placement of its own, are refused by name. |
| 2 | `out : { file.obj(.text) lib<member.obj>(.text) *(.x) file.obj }` | Input sections by file, by library member and by section pattern, `*` and `?` in each. The most exact pattern wins, the first on a tie; a bare file name takes all of that file. A line that matches nothing is warned of. |
| 3 | An output section collecting inputs of other names | Done by the same lists. One item: its sections in lnk6x's usual order. Two or more: in list order. |
| 4 | `--reread_libs`, `--warn_sections`, `--display_error_number`, `--xml_link_info=file` | Taken on the line and in the command file. `--xml_link_info` writes the link information: input files, object components, logical groups, placement map, symbol table. |
| 5 | `table(BINIT)`, `table(name)`, `LOAD_START` `RUN_START` `LOAD_END` `RUN_END` `LOAD_SIZE` `RUN_SIZE` `START` `END` `SIZE` | Copy tables in `.binit` and `.ovly`, the symbols defined. RTS6x has `copy_in`, and its startup copies the boot table before the constructors. sim6747 loads a section at its load address. |
| 6 | `--retain=sym`, `--retain='*(sect)'`, `retain` in SECTIONS | `--retain` keeps the symbol's section or the sections named. `retain` as a section property is refused with TI's words, "bad section property" - TI's linker refuses it too. |
| 7 | `>> A \| B`, `> A \| B` | A split section in pieces `.name.1`, `.name.2`, filled first range first; `> A \| B` is the first range it fits. Splitting a section the startup code initialises from `.cinit`, or one in a GROUP, loaded apart, with holes, `palign` or a table, is refused by name. |
| 8 | `> 0xADDRESS`, `(HIGH)`, `align(n)`, `palign(n)`, `. += n`, `. = align(n)`, `type = NOINIT / NOLOAD / DSECT / COPY`, `fill =`, MEMORY's `fill =` | Each as TI's linker has it. Two sections bound to one place are refused, naming both, as TI's linker refuses them. An address off the section's alignment wins, with TI's warning. |
| 9 | `--cinit_compression=off / rle / lzss`, `--zero_init=off`, `--trampolines=off`, `--unused_section_elimination=off`, `-c`, `-cr` | Each honoured. `--trampolines=off` with a call out of reach is refused, naming the call. |
| 10 | Trampolines as TI packs them | 16 bytes each for a compiled caller, after the code of the section; 32 bytes where the output section holds initialised data too. |
| 11 | `.TI.persistent`, `.rodata`, `.far`-named code, `.c6xabi.exidx.<section>` | `.TI.persistent` and code in a section named `.far...` are loaded in place; `.rodata` is initialised through `.cinit` under `--rom_model`; `.c6xabi.exidx.<section>` joins `.c6xabi.exidx`. |
| 12 | lzss, `UNION`, `PAGE`, CRC tables, `--xml_link_info` | lzss images, with `__TI_decompress_lzss` in RTS6x. `UNION`: its members run at one address. `PAGE 0` is read; another page is refused by name - the C6000 has one address space. `crc_table()` is ignored with a warning, as TI's three linkers ignore it for the C6000. |

Also: `.name: sub > place`, a space after the colon, is read as the subsection `.name:sub`, with a note that
TI's linker reads the line as `.name` alone.

## Where lnk6x 1.16 still differs from TI's linker

- A command file of plain `name > RANGE` lines, as GRIDE writes it, keeps 1.15's order of sections, so its
  image is byte for byte 1.15's (int3mb and five examples compared). TI's order - by the sum of the parts'
  sizes, without alignment holes - is used once SECTIONS has any other form in it. The exception is a program
  with `.rodata`: rank 11 changes its image.
- An empty output section named by a subsection (`.text:nothing`) has no flags; TI's has the flags of its kind.
- Trampolines: TI sets some between the items of a list, lnk6x after the code; lnk6x makes one for a near call
  to a section laid later where TI makes none. A split `.text` has more trampolines than TI's.
- A hole-only section: flags A as 8.2.2 has it; 8.5.0 gives it A and W.
- With the runtime library of 8.3.13 or 8.5.0, TI's linker swaps in `__TI_auto_init_nobinit_nopinit`; lnk6x
  links the `__TI_auto_init` the object asks for.
