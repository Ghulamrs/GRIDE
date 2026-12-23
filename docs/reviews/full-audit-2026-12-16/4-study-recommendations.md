# GRIDE audit, part 4: the compiler plug-in study (6) and the Smart and Crisp recommendations (5)

Repository `D:\gra\My Documents\GRIDE3`, `main` at 4cbb33c (Setup 1.10.35). Read-only: nothing in the repository was
edited, built or committed. Trials were run in
`C:\Users\gra\AppData\Local\Temp\claude\890398d87dd2c622\efc6ab99-87f9-45e5-bcbd-55ad5df7bc06\scratchpad\audit\a4`.

How to read the evidence: "ran" means I ran it and saw the result; "read" means from the source or document only.
The Help, examples and tidiness findings in Part 2 were gathered by two sub-audits; I spot-checked several of them
(marked "checked") and did not re-verify the rest line by line.

One correction to the brief: `toolchain.json` is at `common\toolchain.json`, not `common\compile\toolchain.json`,
and it holds no version number for any tool - only the arguments that ask a tool for its version
(`"version": { "args": "--version" }`, e.g. `common\toolchain.json:228`).

---

# Part 1 - The study: cppparse, or a similar compiler, in place of cpp11

**Status, 2026-12-21:** decided as recommended - cpp11 stays, cppparse is an example and a second opinion. Phases S0 to
S3 are done in wave 6 of the mending plan; S4 waits for cppparse to take `-c <file> -o <file>`; S5's condition is in the
design log, section 6.7.

## 1.1 Verdict

1. **Not required, and not possible today.** cppparse 6.1.40 cannot stand in for cpp11: it is C++98 with one target
   that has a back end (x86_64-windows); it has no C6000, Linux or macOS code generation. cpp11 2.3 is measured
   against ISO C++11 and serves four targets, and it also builds GRIDE's own runtimes.
2. **The boundary already exists in the planner.** A new compiler entry in `toolchain.json` was planned by
   `gride-plan` with no code change (ran). What is missing is small: a version and contract field, an "object
   writer" flag, and removing about a dozen places where the outlooks name cpp11 or c90 in code.
3. **Recommended: keep cpp11 as the C++ compiler; make the boundary explicit and gate every compiler release; offer
   cppparse only as an optional second compiler on Windows**, side by side, when it gains a `-c file -o file` driver
   mode. Do not plan a replacement until cppparse has a C6000 back end and C++11.

## 1.2 What cppparse is (from the release zip `cppparse-6.1.40-61f8f30-2026-12-15.zip`)

| Question | Finding | Evidence |
|---|---|---|
| What it is | A C++98 report tool (classes, diagrams, health check) that grew a compiler; "version 6" is the compiler front end | `README.md:1-6`, `:1058-1062` |
| Language level | Strict C++98; `__cplusplus=199711L`; one extension, `long long` | `README.md:8-10`, `:1034` |
| Back ends | x86_64-windows only: MASM listing and COFF object written by itself, Microsoft x64 ABI and Microsoft name decoration | `README.md:1030-1032` ("complete" for Windows) |
| Other targets | x86_64-linux reaches `-E`, `--parse6`, `--sema6`; "no back end yet". No C6000 target anywhere in the tree | `README.md:1032`; `cppparse\backend\` holds only `X86.cpp`, `Coff.cpp`, `Lower.cpp` |
| Maturity | Self-hosting: compiles its own 62 sources, generation two byte-identical at -O0 and -O2. Open gap list of valid C++98 still refused or miscompiled (rows G34 to G109) | `docs\gap-analysis-cpp98.txt` "WHAT HOLDS" / "WHAT IS LEFT" |
| Library and runtime | Its own C++98 headers (`include\`), `libcpp\iostream.cpp`, `runtime\cppparse_rt.cpp`; links over Microsoft's CRT, and is tested with GRIDE's `link` and `grtwin` | `README.md:243`, `:664-679` |
| Debug information | CodeView in the object with `-g`/`-g2`, checked through GRIDE's link PDB and gride-dbg's `dv` | `README.md:408-553` |
| Tests | A 22-group suite, self-host at several levels, and `sandbox\scripts\gate.ps1` (exit 0 only when all pass, `-RequireGride`) | `README.md:568-661` |
| Build | `sandbox\build-cppparse.ps1` with MSVC at `/W4 /permissive-`; also `cppparse.sln` | `README.md:570-575` |
| Versioning | `kVersion = "6.1.40"` in `cppparse\driver\main.cpp:74`; `crc32.txt` manifest; "from 6.1.8 (2026-12-03) every commit on main is the next 6.1.x release" | `docs\gap-analysis-cpp98.txt` header |
| Size | 62 `.cpp` files in the compiler; 472 files in the zip | counted |

Rate of change: 6.1.8 on 2026-12-03 to 6.1.40 on 2026-12-15 is 32 releases in 12 days. cpp11 moved from 1.30
(sealed 2026-10-23) to 2.3 (2026-12-15). Both are moving targets, as the brief says.

Two housekeeping facts found on the way:
- The bare store `D:\gra\My Documents\GIT Test\cpp.git` is not current: its last commit is b78008b (2026-11-26) and
  its only tag is `v6.0`. Releases 6.1.x exist only as zips and folders in `My Documents`.
- GRIDE's checker folder `%TEMP%\gcensus` still holds a cppparse built on 2026-12-09 that answers `6.1.13`.

## 1.3 cpp11 beside it

| | cpp11 2.3 | cppparse 6.1.40 |
|---|---|---|
| Language | ISO C++11, with a written list of what is missing (`toolchain\Compilers\C++Optimize\docs\EXCLUSIONS.md:1-13`) | C++98 |
| Targets with code generation | x86_64-windows, x86_64-linux, arm64-darwin, tms6747 (`common\toolchain.json:282`) | x86_64-windows |
| Output | Assembly (`-S`), for masm, asm6x, as | COFF object, plus a MASM listing |
| Library | C++11 headers including `<regex>`, `<future>`, `<atomic>` (`toolchain\Compilers\C++Optimize\include\`) | The 32 C++98 headers |
| Source size | about 85,000 lines in `src\` | about 51,000 lines |
| Tests | 3,597 tracked files under `tests\` | 22 groups, self-host, gate script |
| What else depends on it | Builds `grt`, `rts6x` and `shmrt` (`docs\Build_Policy.md`, "A compiler builds other components") | Nothing in GRIDE |

## 1.4 Trial: cppparse on GRIDE's own C++ examples (ran)

The only built cppparse at hand was the one GRIDE's checker built with cpp11 on 2026-12-09 (6.1.13, not 6.1.40);
I did not build 6.1.40. With it, `--compile6 --obj` against the zip's `include\` and `platform\`, over the 33 C++
files of `examples\programs`, `cpp-*`, `showcase\solve3-cpp11` and `compilerpp`:

- **26 compiled, 7 were refused.**
- `programs\smart.cpp`: C++11 syntax (line 30 and 97, `&&`).
- `cpp-sampleext\Math.cpp`: `Vector.h(31): error: expected a declarator name near '('`.
- `showcase\solve3-cpp11` (2 files): `cannot open include file 'initializer_list'`.
- `cpp-table\main.cpp`: `error S103: call to undeclared function 'std::_snprintf'`.
- `compilerpp\main.cpp`: no `<fcntl.h>`; `compilerpp\sample.cpp`: `undeclared identifier 'cout'`.

This is a compile-only result. I did not link or run the 26 objects, so it says nothing about whether they behave
as cpp11's programs do. A newer cppparse may refuse fewer.

## 1.5 The interface GRIDE needs from a compiler

| Part of the interface | What GRIDE expects today | Where | cppparse 6.1.40 |
|---|---|---|---|
| Entry | A `tools` entry with `role`, `languages`, `targets`, `exe`, `words`, `lookup`, and a target's `roles.cppCompiler` naming it | `common\toolchain.json:277-339`, `:150`, `:207` | Can be written (ran, 1.6) |
| Choice | Group word, then project word (`"toolchain"`), then settings word, else the role's tool | `common\compile\src\plan.cpp:406-445` | Works by word |
| Command line | `-S "src" -o "file.s" -arch <arch> <flags> -I<dir> -D<name>` | `common\toolchain.json:308` | No `-S`, no `-arch`, `-o` is a folder, `-I dir` and `-D name` take a space (`cppparse\driver\main.cpp:349`, `:375-377`) |
| Output | One `.s` per source in the object folder, then the target's assembler. A tool counts as an object writer only when its template contains `$(ObjFile)` | `plan.cpp:738-739` | Writes `<name>6.obj` plus six listing files into the folder; the name cannot be given whole (ran) |
| C as C++ | `asLanguageFlags: { "C++": "-xc++" }` - the rule of compile 1.12 depends on it | `common\toolchain.json:300`, `plan.cpp:160-164` | None |
| Assembly spelling | `asmSyntaxFlags`: `-masm=masm`, `-masm=gnu`, `-masm=ml64` | `common\toolchain.json:304`, `plan.cpp:748-762` | Not applicable (object writer) |
| Options page | Option ids `cpp11.opt`, `cpp11.g`, `cpp11.defines`, `cpp11.compress` ... listed by the tool | `common\toolchain.json:51-56`, `:303` | `-O0..-O3`, `-g`, `-g2` exist |
| Diagnostics | A dialect word: `gnu` (`file:line:col: error: msg`) for cpp11 | `common\toolchain.json:289`; parser `GRIDEd\GRIDE\src\Services\BuildMessage.h:1-11` | `file(line): error S103: msg` - the `msvc` shape without a column (ran) |
| Debug information | Windows: CodeView through the MASM-spelled assembly, GRIDE's masm and link, read by gride-dbg. C6747: `.dwpsn` line marks for sim6747 | `common\toolchain.json:143`, `:200`, `:304` | CodeView in its own COFF; README says it is checked with GRIDE's link and gride-dbg |
| Headers | cpp11 finds its own (`installIncludeDirs: []`) | `common\toolchain.json:298` | Its own `include\` and `platform\` must be given with `-I` |
| Runtime | Windows: `grt` (five libraries) or Microsoft's CRT; C6747: `rts6x`, `printf6x` - all built by cpp11 | `common\toolchain.json:1087-1177`; `docs\Build_Policy.md` | Needs `cppparse_rt` and `libcpp` objects linked as well; no entry for them |
| Version | `--version`, shown in Help > About; the tool's file time is part of every step's stamp | `common\toolchain.json:287`; `plan.cpp:466-470` | `--version` prints `cppparse 6.1.40` |
| Environment | `CPP11_AS`, `CPP11_LD`, `CPP11_DECLINES` | `common\toolchain.json:290-294` | `CPPPARSE_G` |

## 1.6 How much of the boundary is already there (ran)

I copied `toolchain.json`, `gride-plan.exe` and `compile.dll` into a temp folder, added one `cppparse` tool entry
(role `cppCompiler`, word `cppparse`, target x86_64-windows, `diagnostics: msvc`), and set `"toolchain": "cppparse"`
in a copy of `cpp-shapes.pro`. `gride-plan -dry` planned it without any change to the block:

```
[1/5] compile   circle.cpp   cppparse  chosen: the project names cppparse
      ...\cppparse.exe --compile6 --obj -q -n circle -o ...\obj\Release\Win -O2 ...
[4/5] assemble  circle.s, main.s, rect.s  masm      the target's assembler
[5/5] link      cpp-shapes.exe  link
```

So selection, lookup, flags and the log already come from the data. The plan is still wrong in one way: it adds
an assemble step for `.s` files cppparse does not write, because the planner infers "writes an object" from
`$(ObjFile)` in the template (`plan.cpp:739`), and cppparse cannot be told an object path. The build would fail at
step 4. That is the precise size of the gap on the planner's side.

Where the boundary leaks - compilers named in code rather than in `toolchain.json` (read):

| Place | What is fixed in code |
|---|---|
| `common\compile\src\plan.cpp:816` | The option id `cpp11.compress` |
| `GRIDEd\GRIDE\src\Services\BuildEngine.h:1654` | `cpp11.compress` again |
| `GRIDEd\GRIDE\src\Model\CcsProjectReader.h:128`, `:141` | `{ "c90", "cpp11" }` |
| `GRIDE 2.0\src\Settings\IdeSettings.h:1248-1249` | Tool definitions for `c90.exe` and `cpp11.exe` |
| `GRIDE 2.0\src\UI\OptionsDialog.h:406-407`, `GRIDE 1.0\GRIDE\MainForm.h:4016-4019` | Labels "cpp11's headers", "c90's headers" |
| `GRIDE 1.0\src\options.cpp:14-30` | A second copy of the whole Compiler Options table, with hints that differ from `toolchain.json:47` |
| `GRIDE 1.0\src\product.h:26-27`, `toolchain.h:123-124`, `about.cpp:124-125`, `bridge.cpp:2596` | Compiler names as constants |
| `common\toolchain.json:42`, `:51-56` | Tab "C++ (cpp11)" and option ids prefixed with the compiler's name |

I did not check which of White's copies are still on the live build path now that White plans through the block.

## 1.7 What a plug-in boundary should look like

The aim: a compiler that keeps changing is swapped or upgraded by replacing a folder and a data entry, with no
change to an outlook.

**A. A compiler package.** One folder per compiler and version, holding the program, its headers, its runtime
objects and a small manifest. Today the pieces of cpp11 are spread: the exe beside the editor, headers found by the
exe, runtimes under `lib\`. cppparse already ships as one tree with a CRC manifest (`crc32.txt`).

**B. A versioned profile in `toolchain.json`.** Add to a tool entry, without changing `format: 1` semantics for
entries that lack them:

| Field | Meaning |
|---|---|
| `contract` | The interface number the entry is written for (the command-line shape in 1.5) |
| `version.min`, `version.tested` | The oldest version the entry works with, and the one the gate last passed |
| `version.pattern` | How to read the number from the `--version` line |
| `writes` | `assembly` or `object` on the compile operation, replacing the `$(ObjFile)` inference of `plan.cpp:739` |
| `objectName` | For a tool that names its own output (`$(Name)6.obj`), until it takes `-o file` |
| `language.standard` | `c++11` or `c++98`, so the planner can say why a file was refused |
| `headers`, `runtimeObjects` | The package's include folders and the objects or libraries a link must add |
| `profiles` | Several entries under one role, e.g. `cpp11@2.3` and `cpp11@2.4-candidate`, with one marked default |

The user's overlay file already merges field by field (`docs\TOOLCHAIN-FORMAT.md`, "Files and precedence"), so a
candidate profile can live in the user's file and never touch the shipped one.

**C. Compiler-neutral option ids.** `cxx.opt`, `cxx.g`, `cxx.defines` with a per-tool spelling, the old
`cpp11.*` ids kept as aliases so existing `.pro` files still read. `cpp11.compress` becomes an assembler option,
which is where `plan.cpp:814-817` already applies it.

**D. A conformance gate before a version is accepted.** Nothing new has to be invented; the parts exist and are
run by hand today:

1. Contract check: `--version` parses; a refused file gives a line the dialect parses; `-S`/`-o` (or `-c`/`-o`)
   writes exactly the named file; exit codes.
2. The compiler's own suite (cpp11's `tests\`, cppparse's `gate.ps1`).
3. `common\compile\tests\run-examples.ps1` - the 112 builds, output compared.
4. The runtimes rebuilt by the candidate and their harnesses (`docs\Build_Policy.md` lists them), with the
   assembly compared against the last release's.
5. For C6747 changes, the volatile check and, where TI's tools are installed, the TI comparison.

The gate writes one result file (compiler, version, hash, date, pass counts). `version.tested` is set from it.
An outlook that finds a compiler newer than `version.tested` says so in Tools > Toolchain Check rather than
refusing to build.

**E. Side by side.** Two forms, both cheap once A to D exist:
- *Two versions of one compiler*: the candidate profile builds the examples next to the accepted one and the
  outputs are compared - `run-examples.ps1` already compares each program's output with a reference build.
- *Two compilers*: a project names the second by word (`"toolchain": "cppparse"`), exactly as the trial in 1.6.
  A "compile with both and compare diagnostics" command is the useful product of this: each compiler is a
  reviewer of the other. The review of 2026-12-15 found a cpp11 wrong-code fault by comparing with cl
  (`docs\reviews\compiler-review-2026-12-15-fable.md:23`); a second in-house compiler does that without Visual
  Studio.

## 1.8 Costs and risks

| Item | Cost or risk |
|---|---|
| Replacing cpp11 by cppparse | Not a plug-in job. It needs a C6000 back end (GRIDE's main embedded target), C++11, Linux and macOS back ends, and the three runtimes rebuilt and re-proved. The 7 of 33 example files refused show the language gap alone |
| Two compilers shipped | Two header sets and two runtime sets on Windows; two sets of "known differences" for users; Setup grows |
| ABI | Both use Microsoft's decoration on Windows, but cppparse's gap list names cases whose tables and layouts are "not to be mixed with cl's objects" (`docs\gap-analysis-cpp98.txt`, rows G47, G48). Mixing cppparse and cpp11 objects in one program has not been tested by anyone; a side-by-side profile should compile a whole project with one compiler, which is already the rule of compile 1.12 |
| Churn | 32 cppparse releases in 12 days. Without the gate and `version.tested`, every refresh is a manual judgement. The example copy in GRIDE has been refreshed by hand 18 times |
| Renaming option ids | Touches `.pro` files and three option pages; aliases remove the risk, but it must be tested in all three outlooks |
| Doing nothing | The leaks in 1.6 stay; each new compiler flag keeps being written in up to four places |

## 1.9 Recommendation, in phases

Each phase stands alone and can be the last.

| Phase | What | Effort | Result |
|---|---|---|---|
| 0 | Decide: cpp11 stays the C++ compiler. Record that cppparse is an example and a second opinion, not a successor yet | S | No open question in the documents |
| 1 | Add `contract`, `version.min/tested/pattern` and `writes` to the tool entry; planner reads `writes` instead of inferring; Toolchain Check reports a version outside the tested range | S-M | An upgrade is a data change and is visible |
| 2 | One gate script that runs D.1 to D.5 for a named compiler and writes the result file; cpp11 and c90 releases go through it | M | "Ever changing" compilers are accepted by the same test every time |
| 3 | Remove the leaks of 1.6: neutral option ids with aliases, `cpp11.compress` to the assembler, White's second options table read from `toolchain.json` | M | No compiler name in an outlook's code |
| 4 | Only if wanted: ask cppparse for `-c <file> -o <file>` (and `-Idir` joined), add an optional `cppparse` profile for x86_64-windows with its headers and runtime objects, chosen by word; add "compare with the other compiler" | M on GRIDE's side | A second compiler, side by side, Windows only |
| 5 | Revisit replacement only when cppparse has a C6000 back end and C++11 and passes phase 2's gate on all 112 builds | - | A decision on evidence |

Phases 1 and 2 are worth doing whatever happens to cppparse, because they also serve cpp11 and c90.

---

# Part 2 - Recommendations: making GRIDE Smart and Crisp

Nothing here removes a GUI or a compiler. Ranked by benefit for the effort. Effort: S under a day, M a few days,
L a week or more.

## 2.1 Top of the list

| # | What | Why (evidence) | Effort | Benefit |
|---|---|---|---|---|
| 1 | **Add `examples\README.md` as an index in learning order, and start the Help's "First steps" from a hello project** | No index exists anywhere: no Start-page list (`GRIDEd\GRIDE\src\UI\Controls\StartPage.h:58` has only "Recent"), no Examples menu. The Help's first step is cppparse, a 474-file compiler (`docs\GRIDE_Help.html:36-38`); `hello.c`, `c-demo`, `cpp-*`, `shl-*` are lumped as "the rest" (`:39`) | S | The largest gain for a new user |
| 2 | **Split Help section 3 and give the page a contents list** | Section 3 "Keys" is 42% of the page; the key table is lines 54-70, and lines 73-106 hold Go to Definition, Dry Run, the one-compiler rule, CCS import and the whole gride-plan reference. No table of contents; 8 anchors; twelve paragraphs over 1,500 characters (`:77` is 3,435) | S | Users find the build rule and gride-plan; the page becomes scannable |
| 3 | **Slim the cppparse example to what it builds, refreshed by one script from the release zip** | 474 files, 6.46 MB: 88.7% of the examples' bytes and 16% of all tracked bytes. `cppparse.pro` builds only `cppparse\` (126 files, 2.87 MB); the other 348 files (3.58 MB) are its own examples, docs (`docs\next-targets.md` alone 586,855 bytes), headers and sandbox. Refreshed by hand 18 times since 2026-10-20, each needing Help and README edits and three special cases (`installer\windows\build-setup.ps1:202`, two `.gitignore` rules) | M | Examples tree about half the size; a one-command refresh; ties in with the gate of Part 1 |
| 4 | **Move history out of the instructions** - Help body, root README, the outlook READMEs | Help body: `:41` "since 2026-12-07", `:76-77` "Black since Setup 1.7.0, Grey since 1.8.0", `:78` "the user's rule of 2026-12-10", `:121`. Root `README.md`: 36 dates, about 70% changelog, one 9,223-character table cell at `:41`. The appendix already exists for history | M | Help 15-20% shorter and in the present tense; a one-screen README |
| 5 | **Fix the statements that are wrong today** | See 2.2; each is one line | S | Trust in the documents |

## 2.2 Wrong or contradictory text (all S; do as one pass)

| Where | Says | Is |
|---|---|---|
| `docs\GRIDE_Help.html:174` | c90 has no `-E` | It has: `toolchain\Compilers\Compiler-Ci\src\Driver.cpp:908`; Help `:40` and `C90_Reference.html:20` say so |
| `docs\GRIDE_Help.html:34`, `:39`, `:182` | "eleven programs" | `:117` lists ar6x too; `README.md:41` says ten, `README.md:64` fourteen projects |
| `docs\GRIDE_Help.html:181`; `docs\Settings_Files.html:358` | White reads no `toolchain.json` | `GRIDE 1.0\GRIDE\GRIDE.vcxproj:193` copies it; White plans through the block |
| `docs\GRIDE_Help.html:120` | "this release's is 1.0" (compile) | compile is 1.14 (checked: `gride-plan` prints "compile 1.14") |
| `docs\GRIDE_Help.html:186` | "sixteen sheets" | 15 numbered sheets |
| `README.md:12` | Examples install "as each outlook's `examples\`"; "472 files"; "29 `.pro`" | Documents\GRIDE\Examples (Help `:179`); 474; 31 |
| `README.md:59`, `:73` | `SetupVersion` 1.5.0 | 1.10.35 |
| `README.md:76`, `:87`, `:137` | "GRIDEx2", "both IDEs" | Three outlooks; the title at `:1` says GRIDEx3 |
| `common\compile\README.md:5-6`, `:38-39`, `:89-97` | "Grey takes it in step 4, White in 5"; a "left to their steps" list | All three build through the block (checked `:5-6`) |
| `GRIDE 2.0\README.md:144`, `:156` | "Compiler for the file's extension" | The one-compiler rule, Help `:78` |
| `GRIDEd\README.md:299-304` | "Known limits (v1.0)"; Windows debugging through cdb, "not shipped" | gride-dbg is the default (`common\toolchain.json:150`, `ownDebugger`) |
| the old manual, removed in Setup 1.10.45 (its line 365) | "The editor never sends ... a .c to cpp11" | Opposite of the rule since compile 1.12 |
| `docs\TOOLCHAIN-FORMAT.md:1`, `:4` | "of GRIDEd and GRIDE 2.0", "Both IDEs" | Three |
| `docs\TOOLCHAIN-FORMAT.md:188` | `GGRIDE_DEBUG_SIM6747` | `GRIDE_DEBUG_SIM6747` (checked) |
| `common\toolchain.json:464` | `/Feride-run` | `gride-run` everywhere else (checked) |
| `common\toolchain.json:18` | `defaultRoots`: a folder under `%ProgramFiles%` named after the old product | The product is GRIDE; confirm whether these roots are still wanted |
| `docs\reviews\README.md` | Lists 5 files; `:11` findings went "nowhere yet" | 8 files; Help `:215-217` says Setups 1.10.6-1.10.8 fixed them |
| `examples\programs\smart.cpp:4`, `:62`; `c-example\hello.c:1`; `cpp-table\table.h:16` | cc1, cxx1, "Ctrl-K switches to cl" | c90, cpp11; Ctrl-K exists only in White |
| `examples\projects\showcase\solve3-cpp11\src\main.cpp:14-15` | A workaround for cpp11 1.8 | Fixed in 1.10 |
| `examples\toolchain-demo\demo.ps1:36`, `:44-48`, `:83-84` | "build GRIDE.sln"; needs Visual Studio; Debug through clang | Help `:37` says none is needed |

## 2.3 Examples

| # | What | Why | Effort | Benefit |
|---|---|---|---|---|
| 6 | **Add `hello-c`, `hello-cpp`, `hello-shl` projects**, each with a short README for Windows and C6747 | There are hello files in `examples\programs` but no hello `.pro` for any language, and none for tms6747 | S | A first project per language and target |
| 7 | **Add `mixed-c-cpp`** | The rule "any C++ source puts the whole project through cpp11" is nowhere shown; no project builds `.c` and `.cpp` together | S | The rule the user set on 2026-12-10 has an example |
| 8 | **Add a C6747 library pair and a C++ timer** | The planner supports a Library project with ar6x (`common\compile\src\plan.cpp:529-553`) and `linkerCommandFile`; no example uses either. The only C++ on C6747 is inside `ccs\Sample*`, which the checker does not build | M | Covers the embedded user's real workflow |
| 9 | **Merge or rename the small C projects** | Four small C projects; `c-demo` is 319 bytes and is covered by the others. `c-demo\demo.pro` and `c-example\example.pro` break the folder-equals-`.pro` rule every other example keeps | S | Three distinct C lessons, one naming rule |
| 10 | **Repair `cpp-sampleext`** | Three files byte-identical to `ccs\SampleExt`; its `.pro` names `"includeDirs": ["inc"]`, a folder that does not exist; `Math.cpp:1` calls itself "hello.cpp" | S | No broken sample |
| 11 | **A five-line README in every example folder, one format**; add `args` to `average-c90.pro` | 12 of 17 project folders have none. Program arguments appear only in the two compilers; `average-c90` takes a seed its `.pro` does not give | S | Consistency; arguments shown in a small example |
| 12 | **One prefix scheme** | `c-`, `cpp-`, `shl-`, `c6747-` beside `shalimar-classic`, `showcase`, `compilerpp`, `cppparse`, `ccs`, `thirdparty-mathx` | S | The folder list reads as a syllabus. Renames touch the checker and Setup, so do it with #1 |

`compilerpp` (34 files, 557 KB) and `cppparse` are compiler test loads more than lessons. Keep them, since they
prove cpp11 on large programs, but place them last in the index under a heading such as "Large programs".

## 2.4 Help and documents

| # | What | Why | Effort | Benefit |
|---|---|---|---|---|
| 13 | **Add the task sections users look for** | In the Help: 0 mentions of Watch, Locals, Call Stack, Convert, or troubleshooting; Emulate, Simulate and Verify get 1, 1 and 2 passing mentions; the first C6747 build exists only as a narrative at `:40`; outlook differences are a 3-row table (`:30-32`) | M | The Help answers "how do I" |
| 14 | **Stop installing developer documents** | Setup ships 15 files, 1,108 KB, per outlook (`GRIDEd\GRIDE\GRIDE.vcxproj:260`, and the same rule in Grey and White). The Help is 72 KB of it. `GRIDE_Design_and_Development.html` (305 KB), `GRIDE_Design_Diagrams.html`, `Runtime_Design.md` (176 KB) and `C90_Retirement_Study.md` are internal | S | Installed docs fall to about 0.5 MB; users do not meet internal studies |
| 15 | **Deal with the old manual** (removed in Setup 1.10.45) | 179 KB, the old product's name 64 times, "GRIDE" once. `C90_Reference.html`, `Cpp11_Reference.html` and `ASM6x_LNK6x_Reference.html` are redirect stubs into it, and it contradicts the Help (`:365`). The Help menus of all three outlooks lead there | M for a "what differs in GRIDE" banner; L to extract the chapters | Removes the largest contradiction reachable from the Help menu |
| 16 | **Mark status at the top of parked and decided documents** | `Fault_Database_Design.md:3` still says "Draft 1, for discussion"; `C90_Retirement_Study.md:1` still asks the question, the decision is at `:9`; `Runtime_Design.md:3-4` says "stage 2 is next"; `GRIDE_Design_and_Development.html:99-106` says "Version 2.0, 2026-10-27, Issued for review" while its body cites cpp11 2.1 | S | A reader knows what is current |
| 17 | **State versions in one place** | `toolchain\MANIFEST.md:58-71` is current and is the best single source; versions also appear in the Help, READMEs and design log, and that is where the stale ones are | S | No more version drift |
| 18 | **Bring the outlook READMEs to the present and add `GRIDE 1.0\README.md`** | White has no README; it is described only in a 1,040-character cell at `README.md:9`. `GRIDE 2.0\README.md:6`, `:154` cite the port's conventions file (named after the old product), which is not in the repository | M | Three outlooks described alike |

## 2.5 Repository tidiness

| # | What | Why | Effort | Benefit |
|---|---|---|---|---|
| 19 | **Add a root `.gitattributes`** | None exists. The index holds 1,231 CRLF, 5,323 LF and 32 mixed files, so behaviour depends on each clone's `core.autocrlf` | S | Ends CRLF/LF accidents |
| 20 | **Point `run-examples.ps1` at the repository's `examples\` by default; then drop `census\after-step0`** | `common\compile\tests\run-examples.ps1:11-12` defaults to `%TEMP%\gcensus\...`, a copy made by `census.ps1 -Prepare` - which is why a stale cppparse 6.1.13 was still there. `common\compile\census` is 576 files, 82% of `common\`; `after-step0` (229 files, 1.23 MB) is cited only in `common\Common_Compilation_Design.md:100`. The four CCS projects are not built by the checker | M | The checker stands alone; 229 files go |
| 21 | **One source for the Compiler Options table** | `GRIDE 1.0\src\options.cpp:14-30` repeats `common\toolchain.json:44-60`, and the hints have drifted (`c90.opt`: "x86_64 targets only" against the json's tms6747 text) | M | Same as Part 1, phase 3 |
| 22 | **Resolve `macos\`** | 115 tracked files, 3.0 MB; 23 files byte-identical to `GRIDE 1.0\src`; its workspace and icon still named after the old product; `macos\help\manual.html` and `shalimar-language.html` are drifted twins of the two in `docs\` (115 differing lines); two `build-pkg.sh` | M | One copy of each document and source |
| 23 | **Names that match the tools** | Folders `C++Optimize`, `Compiler-Ci`, `Compiler-Si` and projects `cxx1.vcxproj`, `cc1.vcxproj` hold cpp11, c90 and shalimar (`GRIDEd\GRIDE.sln:23-25`) | M (touches three solutions and scripts) | A newcomer finds the compiler by its name. Lowest priority; do only with other solution work |
| 24 | **Housekeeping of ignored output** | `GRIDEdx64\Release` is an empty folder; top-level `x64\` 324 MB; `installer\dist` 1.1 GB with 23 MSIs (1.10.13 to 1.10.35) and 143 MB of logs. None is tracked | S | About 1 GB of disk; a tidy top level |
| 25 | **Bring `cpp.git` up to the releases** (outside GRIDE) | The bare store stops at 6.0 (2026-11-26) while 6.1.40 exists only as zips | S | The store is the record again |

What is already good and should be left: no build output is tracked; `docs\` has no duplicate inside the
repository; version numbers agree between the Help table, `MANIFEST.md`, `SetupVersion.h` and the tools; the planner
itself names no tool except at `plan.cpp:816`.
