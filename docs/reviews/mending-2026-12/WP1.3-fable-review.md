# WP1.3 approval review - Fable 5.2

Date: 2026-12-16. Reviewed: `D:\gra\Claude Test\GRIDE3-config`, branch `fix/project-configurations`, `git diff 06b4b11..HEAD` (one commit, 6093fc7, 23 files, +402 -114). Compile 1.15.

## Verdicts

| Item | Verdict | Why, in one line |
|---|---|---|
| I1 | **CHANGES REQUIRED** | The block's merge is right, but Black then cannot run what it built where Grey names an output folder (F1), and Black deletes a documented field of its own entry (F4). |
| I2 | **CHANGES REQUIRED** | A project's own `c6747.cmd` is silently no longer linked in two cases (F2). |
| I3 | **CHANGES REQUIRED** | A toolchain template that still names `$(Optimise)` now stops every build with an error (F3). The rest of I3 is right. |
| I4 | **APPROVED WITH NOTES** | `$(AsmFlags)` works on masm and asm6x, quoting kept, stamps right, examples unchanged. |
| I18 | **APPROVED WITH NOTES** | Right by code reading; the planned GUI test is not on record and I could not run it. |

Four must-fix defects (F1-F4) and one must-do (the planned GUI tests, see "Other findings"). Everything else is a note.

## What I ran, and what I could not

- `common\compile\x64\Release\compile-tests.exe`: `291 checks, 0 failed`.
- The binaries are the commit's: every changed source is older than the binary built from it (sources 15:20-15:30, compile.dll 15:26, Black's GRIDE.exe 15:39), and `GRIDEd\x64\Release\toolchain.json` is byte-identical to `common\toolchain.json`. I rebuilt nothing.
- Baseline for comparison: the compile 1.14 `gride-plan.exe` in `D:\gra\Claude Test\GRIDE3-sim-wp12\GRIDEd\x64\Release` (its `common\` has no difference from 06b4b11; its toolchain.json is the base's). Executed only, nothing written there.
- **The examples' plans**: all 31 `.pro` under a copy of `examples\projects`, Debug and Release, four targets, `-dry`, 1.14 against 1.15 with the tool folder, version and time normalised: **248 plans, 1 differs**, and that one only by a new note (`cpp-sampleext.pro's "optimise": "O0" of Debug|Windows is not read - use Compiler Options`). No command line changed. `-dry` wrote no file.
- About 30 `.pro` files of my own, planned and some built; all are kept under `C:\Users\gra\AppData\Local\Temp\claude\s\812661786672\scratchpad\fable13\` (one folder per case, the project file is `p.pro`). The command for every case below is
  `GRIDEd\x64\Release\gride-plan.exe -tools "D:\gra\Claude Test\GRIDE3-config\GRIDEd\x64\Release" -no-settings <case>\p.pro [-config ..] [-target ..] -dry` (or `-build`).
- **Not run: anything in a window.** I was told not to start the outlooks, and Black's GRIDE.exe cannot be loaded as an assembly for model-level checks (`Attempt to load an unverifiable executable with fixups`). Every statement about Black's and Grey's dialogs below is from reading the code, and is marked so.

## I1 - the two forms merged; Properties' OK writes nothing unasked: CHANGES REQUIRED

### What is right (run)

`common\compile\src\project.cpp:73-157`. Grey's entry is the base, Black's is laid over field by field, an entry of Black's defaults is not read.

| Case (folder) | Result |
|---|---|
| Black-only unasked entry (`wu`) | the rule's folders, no note - the same plan as no entry (`w0`) |
| Grey-only (`wg`) | `-DGREY_D -DGREYF`, program `bin\Debug\bank.exe`, objects `bin\Debug\obj` |
| Grey + Black's 1.10.36 entries for Debug/Release Windows, Debug Linux, Debug macOS (`wgu`) | Grey's values on Windows, Linux and macOS, Debug and Release (Release: `-O2 -DNDEBUG=1 -DGREY_R`, `out\Release\Win`); no note |
| Both, Black edited (`wb`) | `-Iinc -DBLACK_D -DGREYF`, `/GREYLINK`, `/GREYASM`, program `blackout\bk.exe`; note below |
| Both, Release, four targets (`w4`) | each of `Release\|Windows`, `Release\|Linux`, `Release\|macOS`, `Release\|TMS320C6747` found and merged |
| Key by arch, any case (`e10`: `debug\|x86_64-windows`) | found |
| Entry not an object (`e11`) | Grey's values, no fault |
| Whitespace-only strings in Black's entry (`e1`: outDir, objDir, compileFlags, linkFlags, outputName, linkerCmd) | none counts; Grey's stand |
| Whitespace-only values in Grey's entry (`e2`) | none counts; the rule's folders |
| Grey `outputDir` `build\$(Name)\$(Target)\$(TargetFolder)\$(Config)\` (`e3`) | `build\bank\Windows\Win\Debug\`, objects in `obj` under it |
| Grey's former default `build\$(Target)\$(Config)` (`e4`) and its present one | the rule's `out\..` and `obj\..` |
| Black objDir alone over Grey's outputDir (`e7`) | program in Grey's `gout`, objects in Black's `myobj` |
| Black outDir alone over Grey's outputDir (`wb`, and the block's own test) | program in Black's folder, **objects in Grey's `outputDir\obj`** - consistent with the rule as written |
| Named configuration `Release-small` (`e14`) | found in both forms; its unasked entry not read |

The note, as printed for `wb`:
`note  p.pro stores Debug in both forms - from Black's "configurations" Debug|Windows: outputName, outDir, includeDirs, defines; from Grey's "buildConfigurations" Debug: flags, linkFlags, asmFlags, outputDir`

Grey (read): `GRIDE 2.0\src\Project\GrideProject.h:925-990` `BlackSettingsLine` reads the same keys in the same order as the block and applies the same unasked test; `UI\Dialogs.h:461-465, 486-487` shows it read-only as "Black's settings", `none` when nothing applies; the wording is the plan's ("Black's settings for Debug|Windows also apply: ..."). Grey's save starts from the JSON it read (`GrideProject.h:806`), so Black's `configurations` is kept.

Black (read): `GetConfiguration` is gone and has no caller left (grep over the repository: none); the nine callers use `ConfigurationFor`, which creates nothing (`Model\GrideProject.h:527-542`). New projects and "project from files" store no configuration (`GrideProject.h:794`, `MainForm.File.cpp:686`). OK compares the project's JSON before and after (`ProjectDialogs.h:410, 593`); the default object made for display is dropped at OK unless edited (`:551`).

### F1 (must-fix) - Black builds into Grey's folder and then runs from its own

Black's Run, Debug, Map File, Preprocess File and the Disassembly pane take the program and object folders from Black's own configuration or its defaults - `MainForm.Build.cpp:148, 185, 332, 458, 636, 712-713, 867` via `BuildEngine::ProgramPath` (`BuildEngine.h:161-165`). Black never reads `buildConfigurations` (grep: no occurrence in `GRIDEd\GRIDE\src`), and it does not use the plan's program (`summary->Program` is set at `BuildEngine.h:1230` and read nowhere). Grey does remember what the block built (`GRIDE 2.0\src\Build\BuildEngine.h:383-390`, `blockPrograms`); Black has no counterpart.

With 1.15 the block builds where Grey's `outputDir` says whenever Black's entry is absent or unasked. So for exactly the files I1 is about - a Grey `outputDir` plus Black's 1.10.36 entry - Black now builds `bin\Debug\bank.exe` and Run looks for `out\Debug\Win\bank.exe`: "no ... - build it first" (`MainForm.Build.cpp:770`), or, where an earlier build left one there, **the old program is run**.

Reproducer (the block's half, run): `wgu\p.pro` -

```
"buildConfigurations": [ { "name": "Debug", "defines": ["GREY_D"], "flags": "-DGREYF", "outputDir": "bin\\$(Config)", ... } ],
"configurations": { "Debug|Windows": { "outDir": "out/Debug/Win", "objDir": "obj/Debug/Win", "defines": [], "includeDirs": [], "libDirs": [], "libs": [], "optimise": "O0" }, ... }
```

`gride-plan ... wgu\p.pro -build` ends `built  bin\Debug\bank.exe  0 errors, 0 warnings`; `wgu\out\Debug\Win` does not exist. Compile 1.14 on the same file: `would build  wgu\out\Debug\Win\bank.exe`. Black's half is by reading; in the window: open `wgu\p.pro` in Black, F7, Ctrl+F5.

At the base this mismatch existed only until Black's next save wrote its entry (the I1 fault itself hid it). The fix makes it permanent. Suggested: Black takes the program and object folder of a block-built project from the plan, as Grey does. If the user prefers to accept it, it needs saying in the log and the documents.

### F4 (must-fix) - Black deletes `asmFlags` from its own entry, and an unedited OK can still write

The block reads `asmFlags` from Black's entry (`project.cpp:115`), the block's test relies on it (`tests.cpp:735-738`), and `docs\Settings_Files.html:227` lists `asmFlags` among the fields of Black's entry. Black's model has no such field: `BuildConfiguration::FromJson` (`BuildConfiguration.h:98-113`) does not read it and `ToJson` (`:82-96`) does not write it. Consequences, by reading:

1. Any save by Black of a project whose entry holds `asmFlags` writes the entry without it.
2. An entry that differs from the defaults **only** by a key Black does not model - `asmFlags`, or `"optimise": "O3"` (a value a user really chose in 1.10.36) - is kept at load (`IsUnasked` is false, `GrideProject.h:610`), becomes a default object in memory, and at an unedited OK is dropped by `ProjectDialogs.h:551`. The JSON after then lacks `configurations`, differs from `before`, and the file is written (`:593`). So "OK with nothing changed writes nothing" does not hold for these files, and for `asmFlags` the write changes the build.

Reproducer file (Black's half not run): `"configurations": { "Debug|Windows": { "asmFlags": "-g" } }` on a copy of c-bank; `gride-plan -dry` shows `masm ... -g`; open in Black, Project > Properties, Enter; expected by the code: the entry is gone and `-g` with it.

Suggested: give Black's `BuildConfiguration` an `AsmFlags` it reads, clones and writes (no grid row needed), or take `asmFlags` out of Black's form in the block, the test and Settings_Files.html. For the `optimise`-only case, drop such an entry at load as an unasked one is, so OK finds nothing changed.

### Notes on I1

- **Trailing slash, three readers, two answers** (run, `e9`): Black's entry `"outDir": "OUT\\debug\\win\\", "objDir": "obj/Debug/Win/"` is the rule's folder to Black's `IsUnasked` and Grey's `BlackUnasked` (both `TrimEnd('/')`), but a choice to the block (`project.cpp:43-45` does not trim): the build takes Black's folders and hides Grey's `gout`, while Grey's line says `none`. Only a hand-written file can have it. The same in Grey's own default: `"outputDir": "out/$(Config)/$(TargetFolder)/"` (`e5`) puts the objects in `out\Debug\Win\obj`.
- **A list of blank strings counts as a value** (run, `e1`): Black's `"defines": [" "]` replaces Grey's `["G"]` with nothing, and `"includeDirs": [""]` adds `-I<project folder>`. The plan row says "present and not empty".
- **The note's "outputDir"** where Black gave `outDir`: Grey's `outputDir` then gives only the object folder, and the note reads as if it gave the output folder too. "outputDir (objects)" would say it.
- The folders compared in `blacksFolder` are `out|obj\<Config>\<TargetFolder>` literally, not toolchain.json's `folders` rule; the same if a settings file changes the rule. Fine while nobody changes it.
- `neverMatched` (`project.cpp:612-628`) lists Black's `outDir`/`objDir` and not Grey's `outputDir`; older than this package, but Grey's folders are now used more often.

## I2 - no `c6747.cmd`, no `rts6x.lib` forced on a C6747 build: CHANGES REQUIRED

### What is right (run)

- `tu\p.pro`, c6747-timer with the 1.10.36 entries for Debug and Release (`libs ["rts6x.lib"]`, `linkerCmd "c6747.cmd"`, O0/O2): the plan is the same as with no entry (`t0`), no warning, `ti-link.cmd`, `-l rts6xd.lib` in Debug and `-l rts6x.lib` in Release.
- A project made from Black's template, which lists `c6747.cmd` in a built group (`td`): still links its own file, now with `note  the linker command file is the project's own c6747.cmd, from among its files`. Same link line as 1.14.
- Black's default (`BuildConfiguration.h:57-62`) and the grid's hint (`PropertyObjects.h:154`) by reading.

### F2 (must-fix) - the project's own `c6747.cmd` silently replaced by GRIDE's flat memory

The unasked test treats `linkerCmd: "c6747.cmd"` as never meant (`project.cpp:68`, `BuildConfiguration.h:141`, Grey `GrideProject.h:989`). The commit says "no project has" such a file. Black's own template writes one into every C6747 project (`Services\ProjectTemplates.h:146-147`), and until this commit the property's hint read "(e.g. c6747.cmd)" while every build warned that the file was missing - an invitation to make one.

**(a) The block (run).** `tc\p.pro`: c6747-timer, the 1.10.36 entry, and a `c6747.cmd` lying in the folder but in no built group:

```
"groups": { "Sources": ["main.c", "vectors.asm"] }, "build": { "groups": ["Sources"] }, "arch": "tms6747",
"configurations": { "Debug|TMS320C6747": { "outDir": "out/Debug/C6747", "objDir": "obj/Debug/C6747", "defines": [], "includeDirs": [], "libDirs": [], "libs": ["rts6x.lib"], "optimise": "O0", "linkerCmd": "c6747.cmd" } }
```

- 1.14: `lnk6x -mv6740 --abi=eabi -i <lib> tc\c6747.cmd main.obj vectors.obj -l rts6xd.lib ...`
- 1.15: `lnk6x -mv6740 --abi=eabi -i <lib> tc\obj\Debug\C6747\ti-link.cmd ...`, **no note, no warning**; `-build` ends `0 errors, 0 warnings` and the map shows RAM `c0000000 04000000` where the project's file gives `0x00100000`.

The same happens where the file is listed in a group that `build.groups` does not name (`td` before I added "Linker" to `build.groups`).

**(b) Black's own planner (read).** Link Only, Assemble Only, a changed Toolchains page, `GRIDE_OLD_PLANNER` and a missing compile.dll still build a `.pro` by Black's planner (`BuildEngine.h:1073-1102`). It links `cfg->LinkerCmd` if that file exists, else writes `ti-link.cmd` (`:1939-1950`); it has no "a .cmd among the project's files". Until now the default `"c6747.cmd"` made a template project link its own file there. With the default empty, and the stored entry dropped at load, **Build > Link Only on a C6747 template project links the flat memory**, while Build links the project's file.

**(c)** A user who types `c6747.cmd` (or `rts6x.lib`) into the grid on a C6747 configuration has it dropped at OK (`ProjectDialogs.h:551`): that is not "an edit is kept however it was made".

Suggested, one rule for all three: `linkerCmd "c6747.cmd"` is unasked only where no such file is in the project folder (the block has `cx_.fs.isFile`; Black and Grey `File::Exists`), and Black's planner takes the first `.cmd` among the project's built files when the configuration names none, as the block does. A block test for the C6747 branch is missing in any case (see below).

### Note on I2

- An old C6747 entry the user did edit (`w4`: `libs ["rts6x.lib", "my.lib"]`, `linkerCmd "c6747.cmd"`, no such file) is read whole, so `warning  the linker command file c6747.cmd is not there ...` stays on every build, and the note counts `linkerCmd` as Black's. The rule suggested above settles this too.

## I3 - Black's Optimisation property removed: CHANGES REQUIRED

### What is right

- Run: `"optimise": "O3"` gives no flag and `note  p.pro's "optimise": "O3" of Debug|Windows is not read - use Compiler Options` (`e12`, `e10`); the default word in an unasked entry gives no note (`wu`); a Release entry with O0 is noted (`e13`).
- Read: the property is gone from the model, Clone, ToJson, FromJson (`BuildConfiguration.h`), the grid (`PropertyObjects.h:148-149`), the CCS and VS readers, Black's planner (`BuildEngine.h:2225`) and the Options macro list (`OptionsDialog.h:534-538`). No `->Optimise`, `OptimiseOf` or `$(Optimise)` is left in Black or the block.

### F3 (must-fix) - a template that names `$(Optimise)` now fails every build

1.14 filled `$(Optimise)` with nothing; toolchain.json's `placeholders` section and Black's macro list both offered it, and the user's overrides live in `%APPDATA%\GRIDE\toolchain.json` (`docs\TOOLCHAIN-FORMAT.md:13-23`). 1.15 takes the name out of the table (`plan.cpp:689-695`), so `fill` reports it unknown and `plan.cpp:481` makes it an error.

Reproducer (run): `tools2\` under the scratch folder is a copy of `GRIDEd\x64\Release` (without GRIDE.exe) whose toolchain.json has `$(Optimise)` added to c90's `compileToAssembly` args; `tools3\` is the same with compile 1.14.

```
tools2\gride-plan.exe -tools <scratch>\tools2 -no-settings w0\p.pro -dry
error         toolchain.json: $(Optimise) in c90's compileToAssembly is not a placeholder
      c90.exe -S w0\account.c -o w0\obj\Debug\Win\account.s $(Optimise) -arch x86_64-windows ...
```

1.14 with the same file plans four steps and `would build w0\out\Debug\Win\bank.exe`.

Suggested: keep `Optimise` in the table as empty words, with one note where a template uses it ("$(Optimise) is no longer filled - use Compiler Options"), as the `.pro`'s `optimise` is noted.

### Notes on I3

- `examples\projects\cpp-sampleext\cpp-sampleext.pro` still stores `"optimise": "O0"` beside real choices, so this shipped example prints the note on every Debug|Windows build. Taking the key out of the example would end it.
- Grey still carries its own `Optimise`: `GRIDE 2.0\src\Build\BuildEngine.h:1270` fills `d["Optimise"]`, and the VS import report says `optimization: ... ($(Optimise) O2)` (`Import\VsImporter.h:191`), a placeholder toolchain.json no longer has. Outside the plan row (Black's property), but it now reads oddly.

## I4 - Grey's Assembler flags reach the assembler: APPROVED WITH NOTES

Run:

- asm6x, `ta\p.pro` (`"buildConfigurations": [{ "name": "Debug", "asmFlags": "--no_compress" }, { "name": "Release", "asmFlags": "  -x \"a b\"  'c d' " }]`): Debug `asm6x main.s -o main.obj --no_compress` and the same on `vectors.asm`; Release `... -x "a b" 'c d'` in `-dry` and in `-steps` - the double-quoted word stays one argument, edges trimmed.
- A real C6747 build with `--no_compress`: `0 errors, 0 warnings`; built again: all three steps "up to date"; `asmFlags` changed to `--compress`: the assemble and link steps run again, the compile does not. The stamp follows the flags.
- masm, `wa\p.pro` (`"asmFlags": "-g"`): `masm.exe -t x64 obj\Debug\Win\account.s -o ...account.obj -g`, program and .pdb built.
- Empty or whitespace-only `asmFlags`: nothing added, and the 248 example plans are unchanged (above).
- Black's entry over Grey's (`wb`, and the block's test).
- Grey (read): `Build\BuildEngine.h:1258` gives `AsmFlags` to its own planner; `UI\Dialogs.h:453-457` has the `$(Name)` spellings.

Notes:

- `as` (Linux, macOS) carries `$(AsmFlags)` in toolchain.json:661 but nothing on this machine assembles for those targets, so that line is checked only by the block's test with its own small toolchain.
- The flags go to every assemble step, the compiler's own `.s` included (the test says so: "on the compiler's assembly too"). That is the only reading possible on Windows, where all assembly is the compiler's; worth one sentence in Settings_Files.html.
- Black cannot hold `asmFlags` (F4).
- Grey's Help > Placeholder Reference (`UI\MainForm.h:3548-3567`) lists `{flags}` and `{linkflags}` with their `$(..)` names but has no `{asmflags} - $(AsmFlags)` line of its own; the toolchain.json list appended below it does name `$(AsmFlags)`.

## I18 - Save keeps a list of names unless the file list was edited: APPROVED WITH NOTES

By reading only. `FilesEdited` (`Model\GrideProject.h:193-195`) is set in every place that changes a folder's entries - `GetOrAddFolder` on a new folder (`:362`), the two `AddFile` paths (`:431, :447`), `RemoveFile` (`:470`), `RenameFile` (`:494`), `Apply` (`:507`) - and I found no other writer of `Entries` or `Folders` outside loading (grep). It is cleared after load and after save. `Save` turns names into patterns only when it is set (`:767`); otherwise `ToJson` writes each folder's entries as read (`:659-671`).

Notes:

- The planned test (c6747-timer with `["main.c", "vectors.asm"]`, one unrelated property edited, OK, `Sources` unchanged) is not in the commit's test list and I could not run it.
- I18 leans on I1's "unedited OK writes nothing"; where that fails (F4, case 2) the file is still written, though with the lists as read.

## Other findings

| # | Finding | |
|---|---|---|
| 1 | **The plan's GUI tests are not on record.** The commit lists compile-tests, the 112 examples, gride-plan on three kinds of file and "open and build" in the three outlooks. The plan rows ask for more: I1 - Properties, Enter, the `.pro` hash unchanged, and Grey's line read by UI Automation; I2 - Alt+F7, Enter, build, "0 errors, 0 warnings", hash unchanged; I3 - the property gone from the grid and the macro list; I18 - above. The design-log row names only the block's checks. They need running and recording; I could not start a window. | must-fix |
| 2 | **No block test for the C6747 half of the unasked rule** (`rts6x.lib`, `c6747.cmd`), nor for Release/O2, a key by arch, or a named configuration. The 14 new checks are all Debug on the test toolchain's "Box" target. My cases `tu`, `tc`, `w4`, `e10`, `e14` can be turned into checks. | must-fix with F2 |
| 3 | `docs\Settings_Files.html:227` lists `asmFlags` in Black's entry; Black neither reads nor writes it (F4). | must-fix with F4 |
| 4 | The commit message and `BuildConfiguration.h:59-61` say of `c6747.cmd` "which no project has"; Black's template writes one (`ProjectTemplates.h:147`). | note (correct with F2) |
| 5 | `common\Common_Compilation_Design.md` still describes the forms as before (`:169-171` "Grey's buildConfigurations is read and written back as configurations", G5 at `:766`) and has no word of the merge; the 1.14 bump did add its section there. | note |
| 6 | Version bookkeeping: `gride_compile.h` 1.15 with its paragraph, `gride-plan` prints 1.15, MANIFEST has the new `compile` row (it had none before), the design log has its row. `docs\GRIDE_Help.html:117` and `docs\GRIDE_Design_Diagrams.html` (five places) still say compile 1.14; history shows those are moved at a Setup (e69be88), so they are due at Setup 1.10.37. | note |
| 7 | The design-log row says the unasked entries are of "1.10.36"; the block's test comment says "(1.10.35)" (`tests.cpp:697`). | note |
| 8 | Line endings: all 23 changed files are `i/lf w/crlf` in `git ls-files --eol`, none mixed; `git diff --check 06b4b11..HEAD` is silent. | fine |
| 9 | Compatibility otherwise: a `.pro` in either form, or both, plans in the block that all three outlooks use, and Grey keeps Black's `configurations` on save. White was not changed and builds by the block. Black's own planner (F2b's cases) reads neither Grey's form nor the merge; that is older than this package. | note |

## Corrections (commit on this branch)

Made by the reviewer in one commit on `fix/project-configurations`, after 6093fc7. Compile stays 1.15. The text above is the review as it was given; the line numbers in it are those of 6093fc7.

### F1 - Black runs what the block built

Chosen: **Black asks the block where it builds.** `GrideProject::ConfigurationFor` (`GRIDEd\GRIDE\src\Model\GrideProject.h`) now hands out a copy of the project's entry (or of the defaults) whose `OutDir` and `ObjDir` are the output and object folders of the block's plan for that configuration and target (`PlaceByBlock`). The plan is asked once for a `.pro` as it is on disk - the file's time is in the key - so the Disassembly pane's calls while stepping cost one file-time read. Every reader of the folders goes through `ConfigurationFor`: Run, Debug, Map File, Preprocess File, Disassembly, and Black's own planner, which therefore builds in the same folders as the block (Link Only links the objects Build made). Nothing is asked for a CCS 7.4 or Visual Studio project, a lone file, or when compile.dll cannot be used; then, and where the block plans nothing for the target, Black's own folders stand. The stored entry is not touched, and the Properties dialog shows and writes Black's own form as before. Black's own planner still reads Black's form alone for everything but the two folders.

Grey's way (remember the program of the last plan) was not taken: it knows nothing until a build has run in the session, and Run of a program built yesterday would still look in the wrong folder.

### F2 - the project's own `c6747.cmd`

- One rule in the three readers (`common\compile\src\project.cpp` `unaskedCmd`, Black's `BuildConfiguration::IsUnasked`, Grey's `BlackUnasked`): `linkerCmd: "c6747.cmd"` on the C6747 is Black's unasked default **only where the project's folder has no such file**. With the file there the entry is read (and kept by Black) and the file is linked, as 1.14 linked it. `Project::configuration` takes the answer as a third argument; the planner asks its file system.
- The same per field: in an entry that holds a real choice beside it, `c6747.cmd` without the file is not read, so the "is not there" warning of every build ends for those files too (the note on I2).
- Black's own planner: `BuildEngine::LinkerCmdOf` - the configuration's file, else the first `.cmd` among the files the project builds that speaks of MEMORY or SECTIONS, as the block's `projectCmds_`. Used for the link, its signature and `$(LinkerCmd)`.
- (c) OK in Black's Properties no longer applies the legacy test to what was typed: see F4.
- The comment in `BuildConfiguration.h` that said "which no project has" is corrected. The message of 6093fc7 says it still; history is left.

Rerun: `tc` links `tc\c6747.cmd` again; `tu` (no file) plans `ti-link.cmd` with no warning, Debug and Release; `td` (template-like) links its file; `w4` Release C6747 has no warning and `-l rts6x.lib -l my.lib`.

### F3 - `$(Optimise)` in a template

`plan.cpp`: `Optimise` is in the table again, empty, as 1.14 had it; `Planner::make` adds one note where a template names it: `toolchain.json: $(Optimise) in c90's compileToAssembly is no longer filled - use Compiler Options`. It stays out of toolchain.json's `placeholders` list and Black's macro list; `docs\TOOLCHAIN-FORMAT.md` says that it is still read. Rerun on `tools2`: the note, four steps, `would build`.

### F4 - Black and `asmFlags`; an unedited OK

- `BuildConfiguration` has `AsmFlags`: read, cloned and written (`asmFlags`), no grid row. A save by Black keeps it.
- `IsUnasked` (load) takes any `optimise` word for nothing, so an entry that differs from the defaults only by `"optimise": "O3"` is dropped at load like the others, and OK finds nothing changed. The block still reads such an entry, to print its "not read" note, until Black's next save takes it out.
- OK (`ProjectDialogs.h`): every stored entry stays as it is; of the objects the dialog made to show a configuration the project does not store (`made`), those no longer at the defaults of their Config|Target are added (`BuildConfiguration::IsDefault`). No event is needed, so an edit through UI Automation's ValuePattern is kept as before, and so are `c6747.cmd` and `rts6x.lib` when typed. An unedited OK leaves the project's JSON as it was whatever keys its entries hold.
- One corner stays: `c6747.cmd` typed for a C6747 configuration of a project that has no such file, with nothing else edited, is written by OK and then taken for the old default at the next load. There is no file to link in that case, and the two cannot be told apart in the file.

### Other findings

1. The GUI tests the plan asks for were run by the coordinating session on the first commit's build, before this review reached it. They are now in the design-log row's Tests sentence, with that said. **The windows have not been driven on the corrected build**: F1, F2(b), F2(c) and F4 in Black, and Grey's line, are corrected by reading and compiling only.
2. Block tests added, 18 checks (309 in all): the slash and the blank lists, Black's object folder alone, the C6747's unasked entries for Debug and Release with and without the file, an edited C6747 entry, another command file, a key by the arch, a named configuration, `c6747.cmd` on another target, `$(Optimise)` in a template.
3. `docs\Settings_Files.html`: `asmFlags` in Black's entry is now true, and said to have no grid row.

### Notes taken up

- A folder with a slash at its end is the same folder in the block (`folderAsWritten`), as it was in Black and Grey; Grey's own default `outputDir` too.
- A list of blank entries says nothing, in the block, Black's `IsUnasked` and Grey's line.
- The note says `outputDir (objects)` where Black's entry gives the output folder, `outputDir (program)` where it gives the object folder.
- `examples\projects\cpp-sampleext\cpp-sampleext.pro` lost its `"optimise": "O0"`; with it gone the 1.14 and 1.15 plans of the examples differ nowhere.
- The test comment "(1.10.35)" reads "(Setup 1.10.36 and before)".
- `Settings_Files.html` says that `asmFlags` go to every assembly of the build, and that Black's Run and Debug use the build's folders.

### Left, and why

- **Grey's own `Optimise`** (`Build\BuildEngine.h`, `Import\VsImporter.h`'s report naming `$(Optimise)`): Grey's planner and its Visual Studio import, outside the plan row; a decision of its own.
- **Grey's Placeholder Reference** has no `{asmflags}` line of its own: older than this package, and the toolchain.json list below it names `$(AsmFlags)`.
- **`common\Common_Compilation_Design.md`** still tells the two forms as before 1.15. It wants a section, not a sentence.
- **`neverMatched`** does not list Grey's `outputDir`: older than this package; touching what patterns match is not a correction to make in passing.
- `blacksFolder` compares with `out|obj\<Config>\<TargetFolder>` literally, not with toolchain.json's `folders`: right while nobody changes the rule.
- The Help's and the Diagrams' version tables say compile 1.14: moved at a Setup.
- `as` with `$(AsmFlags)` for Linux and macOS: checked only by the block's test; nothing here assembles for them.

### What was run after the corrections

- Rebuilt, each project alone (MSBuild, Release x64): `common\compile\tests\compile-tests.vcxproj`, Black (`GRIDEd\GRIDE\GRIDE.vcxproj`, which builds compile.dll and gride-plan), Grey (`GRIDE 2.0\GRIDE.vcxproj`), White (`GRIDE 1.0\GRIDE\GRIDE.vcxproj`). No error, no warning.
- `compile-tests.exe`: `309 checks, 0 failed`.
- `run-examples.ps1` with `-Work` in the scratch folder: `112 builds: 112 built, 0 failed; 112 programs with the same output as Black's, 0 that differ, 0 Black has no program for`. That run was on the corrected sources before the last edit, which changed only the comment of `gride_compile.h`; after the rebuild that followed it, `-Only c-bank,c6747-timer,cpp-sampleext`: `10 built, 0 failed`, 10 the same, 0 that differ.
- The examples' plans again, 31 `.pro`, two configurations, four targets, `-dry`, compile 1.14 (the build in `D:\gra\Claude Test\GRIDE3-sim`, whose `common\` and toolchain.json are the base's) against the corrected 1.15: **248 plans, 0 differ**.
- The review's reproducers with `gride-plan -dry`: `tc`, `tu`, `td`, `w4`, `e1`, `e5`, `e7`, `e9`, `wb`, `wgu`, `tools2` - results as said under each finding above.
- Line endings: every changed file `i/lf w/crlf`, none mixed; `git diff --check` silent.
- Not run: the outlooks' windows.

## The lane's check of the corrections (6666bd1)

Done by the session that owns the lane, on a fresh build of 6666bd1 (compile-tests, Black, Grey and White, each project alone, no error or warning).

- compile-tests: `309 checks, 0 failed`.
- The 112 examples: `112 built, 0 failed; 112 programs with the same output as Black's, 0 that differ`.
- Line endings: the 15 files of the commit are `i/lf w/crlf`, CR and LF counts equal in each.
- Black, on fresh copies: c-bank and c6747-timer, Alt+F7 then Enter, `.pro` hash unchanged; c6747-timer built `0 errors, 0 warnings`, hash unchanged; Output Name set to `timerx` through UI Automation's ValuePattern and OK: the entry `Debug|TMS320C6747` gained `outputName`, `groups.Sources` stayed `["main.c", "vectors.asm"]`.
- F1, live: a project whose Grey entry says `bin\$(Config)` and whose Black entry is the 1.10.36 default. Black built `bin\Debug\f1.exe` and Ctrl+F5 ran `bin/Debug/f1.exe` (it printed its line; no "build it first"). Grey and White built the same file into `bin\Debug`, `0 errors, 0 warnings`; the `.pro` was unchanged by all three.
- `%APPDATA%\GRIDE\settings.json` and `%USERPROFILE%\.gride\state.json` restored to their hashes after the window tests.
- Not changed by the lane: the commit's trailer names Claude Fable 5.2, the reviewer that wrote it.
