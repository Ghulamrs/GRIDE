# WP2.4 (C4, Q3) - review of bfdb29f and the merge ccdbbed

Reviewer: Fable 5.2, 2026-12-16. Worktree `D:\gra\Claude Test\GRIDE3-asm`, branch `fix/assembler-word-names`, HEAD ccdbbed.
Reviewed `git diff f67c406 bfdb29f` and `git diff bfdb29f ccdbbed`. Tools: `x64\Release` of the worktree (c90 1.22, cpp11 2.6,
masm 1.0), ml64 14.44.35207, cl; "old" = main's tools, read only (c90 1.19, cpp11 2.4; their Masm.cpp word lists are the base's).
Nothing in the repository was changed; no commit made. Scratch: `...\scratchpad\fable24\`.

## Verdict

**CHANGES REQUIRED.** The audit's own reproducers now build (verified), but the package brings in one serious new fault
(cpp11 with several files in one run), two regressions against the base, and the word list is not complete.

| # | Aspect | Verdict |
|---|---|---|
| 1 | The audit's 28 names, single file, ml64 and the IDE's line | APPROVED |
| 2 | cpp11: several files in one run (threads) | **CHANGES REQUIRED** (F1, new, serious) |
| 3 | The reserved-word list | **CHANGES REQUIRED** (F2: 229 words missing, 8 of them regressions) |
| 4 | Names used across files / with cl's objects | **CHANGES REQUIRED** (F3: regressions on the IDE's line and in cpp11) |
| 5 | Q3, register names | APPROVED WITH NOTES for `xmm0`-`xmm15`; a decision is needed for the rest (F4) |
| 6 | OPTION ordering, long lines, many names | APPROVED WITH NOTES (F5: `option` in two spellings) |
| 7 | The "written" lists against what the back ends emit | APPROVED WITH NOTES (F6: `_bss`, `section`; dead entries) |
| 8 | Documents | APPROVED WITH NOTES |
| 9 | Tests | APPROVED WITH NOTES (suites pass; the faults above are outside what they cover) |
| 10 | Line endings, nothing unrelated, the merge ccdbbed | APPROVED |

## 1. What holds (evidence)

- **The audit's names.** Each of the 28 from `w3\kw` (`f_` and `v_`) with `c90 x.c -o x.exe` (ml64): all print 42 / 44, as cl;
  `exit` LNK2005 as cl; `xmm0` refused by name. Through the IDE's line (`gride-plan demo.pro -config Release|Debug -build`,
  GRIDE's masm): the same 27 build and print 42 / 44 in both configurations; `xmm0` refused. (`w3\kw` has no `k1`-`k7` files.)
- **Every word of the list, 41,620 runs.** Each of the 2081 words as an external function, an external object, a static function,
  an imported function and an imported object; c90 -O2 -> ml64, c90 -g -masm=masm -> masm, cpp11 -O2 -masm=ml64 -> ml64,
  cpp11 -g -masm=masm -> masm. **No assembler failure.** Outcomes: built; refused as a register (150 words); import refused
  (171 words in c90, 187 in cpp11); 18 C/C++ keywords. Upper-case and Capitalised spellings of 341 words (13,640 runs): no
  failure except `JNZ`, `SETZ`, `SETNZ` (F2).
- **Many names in one file.** 1745 give-up words in one C file (objects, statics, functions): cl, c90 -O0 and -O2 through ml64,
  and c90 -g through masm all print `83961 1745`. 191 NOKEYWORD lines, the longest 100 characters, `option` last. The same as
  `extern "C"` in cpp11 (1744 names), -masm=masm and -masm=ml64: `83885 1744`, as cl.
- **Linking.** `str code option addr echo repeat alias equ real4 subtitle st` defined in one file and used in another: c90+c90
  (ml64, -O0/-O2), c90 uses + cl defines, c90 defines + cl uses, masm objects, masm defines + cl uses, cpp11 (`extern "C"`, both
  spellings) uses + c90 defines: all `1023 0.5`, as cl.
- **`div`, `idiv`, `dup`** as names with real divisions and zero fills: c90 and cpp11, both assemblers, -O0/-O2: as cl.
- **Locals, parameters, members, labels, block statics** named `xmm0`, `k1`, `option`, `frame`, `rax`: unaffected (as cl). C++
  names (`n::xmm0`, `S::ymm0`) unaffected.
- **Written lists.** c90: kRules read, and 216 compiles of the suite's, the examples' and the audit's C files at -O0/-O1/-O2/-g:
  the only reserved tokens written outside the list are `option` and `xmm0`-`xmm3` (refused as names). cpp11: 2265 compiles (a
  third of the conformance sources and examples, five option sets): only `div`, `idiv`, `dup`, `option`, each handled.
- **Suites.** `run-c90.ps1 -Bin x64\Release`: "c90: as expected". Conformance `-Filter q206`: pos pass at O0/O2, neg refused,
  0 regressed.
- **sweep.js** run again (7493 runs): output byte-identical to `MasmReservedWords.inc`; the two .inc files are identical.

## 2. Faults

### F1 - cpp11 2.6: several files in one run give wrong assembly, or never end (new; serious)

`masmReserved()` in `C++Optimize\src\backend\Masm.cpp` fills a function-static `std::set` behind `if (words.empty())` with no
lock. cpp11 compiles the files of one command on threads (`Driver.cpp`, `compileCaught` in the pool), so two threads fill and
read the set at once. The base's list was a `static const char*[]`, which is safe. c90 has no threads.

```
r1.cpp .. r8.cpp, each:  extern "C" { extern int wait, loop; int f1(int x) { return x + wait + loop; } }
cpp11 r1.cpp r2.cpp r3.cpp r4.cpp r5.cpp r6.cpp r7.cpp r8.cpp -S        (30 runs each, 20 s limit)
cpp11 2.6: 29 runs with OPTION NOKEYWORD missing from some .s, 1 run never ended
cpp11 2.4:  0 and 0
cpp11 2.6 with -j 1: 8 of 8 files right, every run
```

With -masm=ml64 the files without the line fail: `r1.s(10) : error A2008:syntax error : code`. Three cpp11 processes of my
runs hung until stopped. `wait` and `loop` were given up correctly by 2.5, so this is a regression for names that worked.
Minimal mend: build the set in the initialiser of a `static const` (C++11 makes that thread-safe), in both compilers.

### F2 - the list is not complete: 229 more words ml64 refuses, 8 of them built before

The sweep takes its candidates from ml64.exe, clang.exe and a directive list. Run with other candidates (the condition-code
spellings of j/set/cmov/loop/rep, and the tokens of msvcdis140.dll, c1.dll, c2.dll, link.exe; same three tests), ml64 refuses
229 words that are not in the .inc (`fable24\missing.txt`): `jnz jng jnae jnbe jnge jnle setz setnz setna setnae setnb setnbe
setnc setng setnge setnl setnle setpe setpo cmovz cmovnz cmovc cmovna ... loopz loopnz fwait fcomip fucomip bnd bndmov ...
cmpeqps cmpltsd ... vcmpeqpd ...` and AVX10.2/AMX words. My candidates are not exhaustive either.

Eight of them were in the base's list, were renamed, and built: `fwait jng jnz loopnz loopz setna setnz setz`.

```
int jnz(int x) { return x + 1; }
int setz = 3;
int main(void) { return jnz(41) + setz == 45 ? 0 : 1; }
c90 1.22:  error A2008:syntax error : jnz ... syntax error : setz      c90 1.19: builds, exit 0
cpp11 2.6 -masm=ml64 (extern "C"): error A2076:jump destination must specify a label    cpp11 2.4: builds, exit 0
```

cpp11's written list holds `jnz`, `setz`, `setnz` (and `flat`, `rip`, `_bss`, `const`), but `mangle` asks the reserved list
first, so those entries do nothing.

A way out that needs no complete list: `OPTION NOKEYWORD:<w>` with a `w` that is no keyword is accepted silently by ml64 and
by GRIDE's masm (tried: `OPTION NOKEYWORD:<foo_not_a_word main jnz setz fwait>`, both assemble). So every external C name that
is not on the written list could be given up without asking whether ml64 reserves it; only the written lists must be right.

The log, Version.h and Driver.cpp say the base listed 260 words; it listed 337.

### F3 - names used across files: regressions, and `frame` is not mended for more than one file

A word on the written list is defined as `$name` and its import is refused. The plan's row C4 asked for the other thing: the
directives the file needs (it names FRAME, IMAGEREL, SECTIONREL) written before the NOKEYWORD line or in another spelling. The
design log says why ALIAS was not used; I confirm that half: ml64's `ALIAS <frame> = <$frame>` does export the name (cl's
caller prints 42), an import cannot be written, and GRIDE's masm has no ALIAS.

(a) **The IDE's line, c90** - worked before, refused now. The base did not know these words, wrote them as they are, and
GRIDE's masm took them:

```
a.c:  int frame(int x) { return x + 1; }   int setp = 5;
b.c:  extern int frame(int); extern int setp;  int main(void) { printf("%d\n", frame(36) + setp); return 0; }
gride-plan demo.pro -config Release -build    old tools: 42 (Release and Debug)
new tools: c90: masm: 'setp' is a name ml64 reserves and this file emits, so an imported symbol cannot be spelled it
           (the same for 'frame')
```

So for `frame`, `_text`, `_data`, `setp`, `setnp`, `cvtsi2ss`, `cvttss2si`: old c90 -S -masm=masm + masm built the definition
and the import; new c90 refuses the import. `frame` is one of the audit's everyday names; a two-file IDE project using it
built before this package and does not now.

(b) **cpp11** - `lock`, `xchg`, `xadd` were added to the written list (rightly: `extern "C" int lock(int)` in a file using
`std::atomic` failed in 2.4 with `syntax error : xadd`, and builds now). But a file that only calls a C function of that name:

```
extern "C" { int lock(int); }  int main() { printf("%d\n", lock(41)); }      + a cl object defining lock
cpp11 2.4 -masm=ml64: 42   (and -masm=masm -c: compiles)
cpp11 2.6, both spellings: 'lock' is a name ml64 reserves and this file emits, so an imported symbol cannot be spelled it
```

`lock` is an everyday name. Deciding per file (renamed or refused only when the file really writes the word) would keep both.

(c) Not regressions, but still open after "every other assembler word gets built": the import of any written word is refused -
171 words in c90, 187 in cpp11, among them `add sub push pop call test end label align word byte ptr cmp neg` (as before the
package). c90 says nothing when it exports `$frame` (cpp11 warns): a cl object calling `frame` gets LNK2019 at the link.
cpp11 does not write PROC FRAME, so `frame` is free there; c90 writing its unwind data as cpp11 does would free `frame` in c90.

### F4 - Q3: the registers other than xmm0-xmm15 can be built; the message is not true of them

The user's answer covers `xmm0` and `k1`-`k7`. The package refuses every `xmm ymm zmm mm k cr dr tr bnd tmm` + digits (150
words), with "no MASM assembler takes a register's name as the name of a function or an object". Measured:

```
OPTION NOKEYWORD:<k1>  +  PUBLIC k1 / k1 PROC FRAME / call k1 / lea rcx,[k1] / mov rdx, OFFSET k1 / DQ k1
ml64: assembles for k1 k7 ymm2 zmm31 cr0 dr7 mm3 tmm0 bnd1 tr3 xmm0      GRIDE's masm: the same, and without the OPTION
line too for all but xmm0.   k1 PROC + ymm2 DD 35 by ml64, called from a cl program: prints 42.
```

Neither back end writes any register of these families but xmm0-xmm15, so they could be given up like any other word. And as
the design log itself says, `k1`, `ymm2`, `cr0`, `mm1` as names built on the IDE's line before and are refused now (confirmed
with the old tools, definition and import). Refusing xmm0-xmm15 is right as Q3 was answered. For the rest the user should be
asked again with this fact; the plan's "done" column also says `k1`-`k7` "builds", against its own Q3 sentence.
Smaller: c90 refuses a file-scope `static int xmm0` or `static int k1(void)` too, and cpp11 a namespace-scope static object
`xmm0` (C++ linkage), where a rename would cost nothing.

### F5 - `option` in two spellings (masm, where names keep their case)

```
int Option = 1, option = 2;
int main(void) { return Option + option == 3 ? 0 : 1; }
c90 -S -masm=masm + masm:  OPTION NOKEYWORD:<Option>
                           OPTION NOKEYWORD:<option>     <- line 8: syntax error: 'OPTION' is a name after OPTION NOKEYWORD
```

cpp11 (`extern "C"`) the same. One last line holding every spelling mends it. (Through ml64 any two names differing only in
case fail anyway - see the side findings.)

### F6 - segment and masm words the package did not reach (as before the package; inside C4's subject)

- `int _bss = 41;` (any case) in a file with zeroed data: ml64 `error A2005:symbol redefinition : _bss`, c90 and cpp11. `_data`
  and `_text` were mended; `_bss` is on cpp11's written list but not in the reserved list, so it is never renamed. The sweep's
  test file has only _DATA and _TEXT segments.
- `int section = 41;` on the IDE's line: masm `expression expected` (Release and Debug, c90 and cpp11 `extern "C"`; old tools
  the same). ml64 does not reserve `section`; GRIDE's masm does. Found by putting masm.exe's own 3541 word tokens through
  c90 -g -masm=masm + masm: `section` is the only one that fails. The plan asked for masm to be checked word by word.

## 3. Documents, tests, hygiene

- C90_Reference and Cpp11_Reference state the rename and the refused import honestly; MANIFEST, Version.h, Driver.cpp and the
  conformance README agree with the code. To correct with the mends: "260" (337); "no MASM assembler takes a register's name"
  (F4); "every word ml64 reserves" (F2). cpp11's rename warning still says "the default GNU syntax" (not in this diff).
  `MasmReservedWords.inc` is not listed in cc1.vcxproj / cxx1.vcxproj, where `Masm.h` is (it builds through the #include).
- Tests: `asmwords` runs only c90's own driver (ml64), not the IDE's line; q206 only cpp11's default (masm), not ml64. Nothing
  tests a name across two files, several files in one cpp11 run, two spellings of `option`, or a word dropped from the old list.
- Line endings: every changed file checked by CR/LF byte count in the blob and the working copy and by `git ls-files --eol`:
  sources `i/lf w/crlf`, CR = LF in the working copy, no CR in the blobs; the q206 cases `i/crlf -text` as p205's; README and
  the .tsv LF `-text` as before. No mixed file. `git status` clean.
- Nothing unrelated in bfdb29f (22 files, all of the subject).
- **Merge ccdbbed: right.** The added and removed lines of `git diff bfdb29f ccdbbed` are those of 0f08da8
  (`git diff 7f3e940 0f08da8`), 377 lines each, differing only in the C90_Reference paragraph carrying "1.22" for "1.21".
  Driver.cpp has the corrected 1.21 note, then 1.22's, version 1.22; run-c90.ps1 has codegen21isr/stack, then asmwords; the
  suite passes on the merged tree's tools.

## 4. Side findings, outside this package (all the same with main's tools)

- c90 and cpp11 never end on a keyword as a function's name: `int struct(int x) { return x + 1; }` or `int union(int x) ...`
  (c90 1.19 and 1.22, cpp11 2.4 and 2.6 in `extern "C"`; stopped after 10-15 s).
- Through ml64 two names that differ only in case fail: `int Foo = 1, foo = 2;` -> `A2005:symbol redefinition` (c90's driver
  and cpp11 -masm=ml64; GRIDE's masm builds it). ml64 is run without `/Cp` or `OPTION CASEMAP:NONE`.
- cpp11 refuses two functions declared in one declaration: `int foo(int), bar(int);` -> `expected '{'`.

## 5. What I did not check

The C6747 lanes of the conformance suite and its whole Windows run (only q206), RTS6x's tests, the examples and the rebuilt
grt, which the commit message reports; a Setup. My extra word candidates (F2) are a sample, not a proof of completeness.

## 6. The correcting commit (2026-12-16, on `fix/assembler-word-names`, on top of ccdbbed)

Made by the reviewer at the coordinator's request. Versions stay c90 1.22, cpp11 2.6, masm 1.0 (masm was not changed).

### What it corrected

- **F1.** `masmReserved()` is `static const std::set<std::string> words = masmReservedWords();` in both compilers.
  `tests\masm-words\run-files.ps1` (new): eight files in one cpp11 run, 30 runs - every `.s` has its NOKEYWORD line, none hung
  (the first 2.6: 29 runs of 30 wrong, one hung).
- **F2.** The list has 2312 words: the 2081, the 229 of `missing.txt`, and `_bss` and `const`, which `sweep.js` now finds
  because its test file has those segments. `sweep.js` takes its candidates also from the tools beside ml64 and from the
  condition-code spellings; run twice more, it wrote the installed `.inc` byte for byte (8294 runs each). `jnz`, `setz`,
  `fwait` build with c90 and cpp11, both assemblers. "260" is 337 wherever it was written.
  **My advice in F2 was wrong and is not followed.** I wrote that a word that is no keyword is accepted silently in
  `OPTION NOKEYWORD` by both assemblers, so every C name could be given up. ml64 accepts the line, but it may give up
  *another* word for it: `<push_back>` gives up PUSH, `<mov2>` and `<xxmov>` MOV, `<popq>` POP, `<v_option>` OPTION,
  `<r10x>` R10 - and the file's own `push rax` is then a syntax error (`<amov>`, `<main>`, `<printf>`, `<foo_not_a_word>`
  give up nothing; I found no rule). Found when the sweep of a first corrected build, which gave up every name, failed on
  `extern int v_option;`; then measured (`fable24\fix\fz\kills.js`: each listed word written `w DD 0` after the OPTION line).
  A listed word gives up itself alone: all 2254 that a generated file does not write, given up at once, lose it no word, and no
  listed word loses a listed piece of itself (78 pairs). So only listed words are given up, as in the first commit, and the
  list must hold every word a C name may be - it is still a sample of candidates, now a larger one.
- **F3.** What a file writes is collected from its text when the file is whole: `mangle` writes a C name between two marks,
  `finishText` collects the words of every chunk and settles each name (`spelt`). A word is renamed or its import refused only
  in a file that writes it. cpp11 imports `lock` from cl's object again (prints 42, as 2.4); two c90 files share `setp`.
  For `frame`, c90 no longer writes `PROC FRAME`: functions are `PROC`, and their `.pdata`/`.xdata` are written by hand at the
  head of the file, before any word is given up (so `segment`, `readonly`, `imagerel`, `ends` do not become words of every
  file). The unwind data is what ml64 made of the directives: `dumpbin -unwindinfo` of the old and the new program is the same,
  for functions with no frame, a frame to 128 bytes, a larger one, one probed with `__chkstk`, and one of 600 KB, at -O0 and
  -O2, through ml64 and through GRIDE's masm; under `-g` the `.debug$S` and `.debug$T` of the object are byte for byte the
  old ones. A c90 definition renamed `$name` is warned of when the name is external, as cpp11's.
- **F4.** Q3 is as answered: the register families stay refused. The message says "'k1' is the name of an x64 register, and
  c90 refuses it on Windows as the name of a function or an object - give it another name" (cpp11: "... refuses it in the
  MASM spellings ..., or write the GNU syntax, -masm=gnu"); the reference documents, the design log and the neg case's
  comment no longer say "no MASM takes".
- **F5.** Every spelling of `option` is on one last `OPTION NOKEYWORD` line. `int Option = 1, option = 2;` builds on the
  IDE's line (through ml64 two names that differ only in case fail as before - side finding below).
- **F6.** `_bss` beside zeroed data is a word the file writes (`.DATA?`), so it is `$_bss` there, and a name like any other
  where there is none. `section` is given up for GRIDE's masm, which takes it in NOKEYWORD as it is (no masm change); in
  ml64 it gives up nothing. `_text` and `_data` are ml64's segments in every file, so they are always `$_text`, `$_data`
  (the first corrected build kept `_data` in a file with no data, and ml64 refused it).
- **Tests added.** `run-c90.ps1`: two files sharing `frame`, `setp`, `lock`, `jnz` and `echo`; `jnz`, `setz`, `fwait`,
  `_bss`, `section`; through ml64 and through c90 -S + masm with Release's and Debug's options; `Option`/`option` through
  masm. Conformance: `q206/masm/an02`, frozen in both baselines. `tests\masm-words\run-files.ps1` for what needs several files.

### Checked before the commit

All with the worktree's rebuilt c90 1.22 and cpp11 2.6.

- `run-c90.ps1`: "c90: as expected" (also after grt was rebuilt).
- The audit's 341 name programs (`w3\kw`) with cl, c90 through ml64, and c90 -S + GRIDE's masm with Release's and with Debug's
  options: 335 give cl's output on all three; `exit` (cl refuses it too), `extern` (a keyword), `xmm0` (refused by name).
- Each of the 2312 listed words as a function, an object, a static function and two imports, c90 and cpp11, both assemblers:
  46,240 runs in lower case and 46,240 with a capital - no assembler failure (refusals: the register families, imports of
  words the file writes, C and C++ keywords).
- 2309 listed words, each as `v_w`, `w_2`, `w9q`, in one file: cl's sum with c90 through ml64 and through masm (Release's and
  Debug's options) and with cpp11 in both spellings.
- Two files sharing `frame`, `setp`, `lock`, `jnz`: ml64, the IDE's line, and `gride-plan -build` Release and Debug - cl's output.
  cpp11 importing `lock` from cl's object, -masm=ml64: 42.
- c90's unwind data against `PROC FRAME`'s (`dumpbin -unwindinfo`, -O0 and -O2, both assemblers), its `-g` debug sections,
  and C++ exceptions thrown through c90 frames of every size and through the rebuilt grt's `qsort`: the same as before.
- `tests\masm-words\run-files.ps1`: "masm-words: as expected".
- cpp11's conformance on Windows, 2127 cases at -O0 and -O2: as the baseline but the machine's known q200 b34 at -O2. The
  C6747 subset, 263 cases at three levels: 0 regressed. RTS6x's tests 38 of 38. The 112 example builds built.
- `sweep.js` twice more: the installed `.inc`, byte for byte.
- grt rebuilt by the new compilers: its thirteen libraries hold the same public names (`dumpbin -linkermember:1`).

Not checked: a Setup; the x86_64-linux and arm64 spellings, which this commit does not touch.

### Left, as follow-ups

- **F3c, imports of words the file writes.** Still refused by name: with c90's own line 26 words (`add call dword eax ecx end
  endp jmp leave mov movsxd pop proc ptr public push r10 r10d rax rbp ret rsp sub xor _data _text`, by the sweep's small
  importing file; a larger file writes more instructions), where the first 1.22 refused 171. Under `-g` a file also writes
  `SEGMENT`, `ENDS`, `SECTIONREL`, `ALIGN`, `DB`/`DD`/`DW` for its CodeView, so `segment` or `sectionrel` shared by two files
  builds in Release and is refused in Debug. A definer that writes the word and an importer that does not disagree
  (`$name` against `name`): the link fails, and the definer's warning says why.
- **The list is a sample.** A word ml64 reserves that no candidate source holds still stops ml64 when a C name is that word.
- **A keyword as a function's name never ends**: `int struct(int x) { ... }`, `int union(int x) ...` - c90 and cpp11, as
  with main's tools.
- **Names that differ only in case fail through ml64** (`int Foo = 1, foo = 2;`, A2005): ml64 is run without `/Cp` or
  `OPTION CASEMAP:NONE`. GRIDE's masm builds them.
- **cpp11 refuses `int foo(int), bar(int);`** - two functions in one declaration.
- **c90's `PROC FRAME`** was listed as a follow-up; it is done in this commit (F3), since `frame` across two files, which the
  correction was asked to mend, cannot be built with it. masm's `PROC FRAME` is unchanged and still used by grt's `.asm`.
- **Q3** is for the user: ml64 takes every register's name as a symbol after NOKEYWORD (F4), so the families could be built
  like the general registers' names if the answer changes.
