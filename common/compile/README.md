# The block - `compile.dll`

One piece of code that turns a project, its settings and `toolchain.json` into the commands of a build, for
GRIDE's three outlooks. It plans and never runs. The design is `common\Common_Compilation_Design.md`; this folder
is its step 2. **Black and Grey build through the block** (steps 3 and 4, 2026-11-13; their bridge is
`GRIDEd\GRIDE\src\Services\Block.cpp`). Grey takes it in step 4, White in 5.

| here | what |
|---|---|
| `gride_compile.h` | the interface: `Workspace`, `Plan`, `Step`, `BuildLog`, `Stamps`, the two interfaces a caller supplies |
| `src\` | the block's sources (C++11) |
| `compile.vcxproj` | builds `compile.dll` (native, `/MD`) |
| `plan\` | `gride-plan.exe`, the command-line front end and the DLL's first user |
| `tests\` | `compile-tests.exe` and `run-examples.ps1` |
| `census\` | step 1: what the three outlooks ran before the block existed - the ground truth the plans are set against; Black's record is kept |

## The sources

| file | holds |
|---|---|
| `json.*` | the JSON reader and writer (White's, moved in) |
| `text.*` | words, paths, command lines: cutting a template into words, filling it, writing a command line from argv |
| `definitions.*` | `toolchain.json` as records; the merge of the user's file over the shipped one; `compatibility.json` laid over it |
| `compat.cpp` | the parts of the toolchain held to each other by their versions (compile 1.19) |
| `project.*` | a `.pro`; a project's files by pattern (design 3.4); `settings.json`'s `build` keys with the three old vocabularies |
| `context.*` | where things are on the machine: tools, libraries, the installation, Visual Studio, TI's compiler |
| `plan.cpp` | the planner: the design's section 4, rule by rule |
| `log.cpp` | the build log of design 5.1 |
| `stamps.cpp` | which steps need to run: a step's stamp, what it writes and what it reads (design 5, "Up to date") |
| `workspace.cpp` | the exported class |
| `host.cpp` | this machine's files, environment and registry - the only file that calls the operating system; and the two definition files as the program carries them |

The planner asks every question about the machine through the caller's `FileSystem` and `Environment`, so the
tests give it a machine that is not there. Nothing in the sources names a tool, a flag or a folder: those are
`toolchain.json`'s.

## The two definition files, and the copies the block carries (compile 1.20)

| file | holds | read from |
|---|---|---|
| `common\toolchain.json` | the tools, targets, libraries, languages and Compiler Options | beside the program (`Paths::shippedToolchain`) |
| `common\compatibility.json` | which versions go together: the `"interfaces"` and their levels, and what each tool and library `"needs"` and `"has"` by its version | beside `toolchain.json` |

`compile.rc` puts both files into `compile.dll` as they are when it is built (`TOOLCHAIN_JSON`, `COMPATIBILITY_JSON`;
`tests\compile-tests.rc` does the same for the tests' program), so the copy is always that build's file and none is
kept by hand. A file beside the program that is not there or does not read does not stop a build: the block reads its
own copy and every build says so in a warning -

```
warning       toolchain.json is not read - C:\...\toolchain.json: expected a comma or a closing brace at line 20, column 40 - the built-in definitions of compile 1.20 are in use
```

The line and column are where the reader gave up; a comma left out is said where it belongs, after the value before
it. `compatibility.json` is laid over `toolchain.json` as the user's `toolchain.json` is, so a tool the user defines
may still say its own `"interfaces"` in that file; a rule that is wrong is a warning and stops nothing.

## Building

```
MSBuild.exe common\compile\plan\gride-plan.vcxproj   /p:Configuration=Release /p:Platform=x64
MSBuild.exe common\compile\tests\compile-tests.vcxproj /p:Configuration=Release /p:Platform=x64
```

Both go to `common\compile\x64\<Configuration>\`; the first builds `compile.dll` too. `compile` and `gride-plan` are in
`GRIDE3.sln` and in Black's `GRIDE.sln`, are built with Black, and are copied beside its `GRIDE.exe`.

## `gride-plan.exe`

```
gride-plan <project.pro> [-config Debug|Release] [-target <arch>] [-rebuild | -clean | -compile <file>]
           [-tools <folder>] [-settings <file> | -no-settings] [-outlook <name>] [-native]
           [-steps | -files | -build | -dry]
gride-plan -compat [-tools <folder>]
```

With nothing more it prints the build log as it is planned before anything runs. `-steps` prints every step for a
script. `-files` prints the project's groups with what each pattern gave. `-patterns` rewrites the `.pro`, its lists
of names as patterns where nothing is lost by it (design 3.4, step 5b). `-build` runs the steps one after another
and prints the log as it is released - the block plans, and this program, like an outlook, runs; a step that is
up to date is not run (`-rebuild` runs them all). `-dry` prints the dry run of the design's 5.2: `DRY RUN ONLY`,
then every command of a full build written whole, and nothing run. `-tools` is the
folder that holds `toolchain.json`, `compatibility.json` and the tools (an outlook's `x64\Release`); the default is
the program's own.

`-compat` takes no project: it prints every interface with the level each tool and library of the folder needs and
has, and then one line for each thing wrong. Its exit code is 0 only when the folder was checked and everything goes
together; the Setup build (`installer\windows\build-setup.ps1`) and the compilers' gate (`tools\gate-compiler.ps1`)
stop on anything else.

| line | means | exit code |
|---|---|---|
| `compatible: ...` | every part has the level of each interface that the others need | 0 |
| `NOT COMPATIBLE: ...` | a pair that does not go together, with the version that would | 1 |
| `NOT CHECKED: ...` | it could not be checked: `toolchain.json` or `compatibility.json` of the folder is not read (the parts were held to the built-in copy), or the folder has no tool that says its version | 1 |

## Testing

```
compile-tests                                                       the unit tests
compile-tests census <census\baseline\Black> <examples\projects> <tools folder> [-v]
compile-tests patterns <examples\projects>
powershell -File tests\run-examples.ps1 -Tools <tools folder> [-Only c-bank,cpp-*] [-Patterns]
```

- **The unit tests** cover the parts with rules: cutting and quoting words, filling a template, paths, the merge of
  the two `toolchain.json`, the settings' three vocabularies, patterns, object naming, the Compiler Options, the
  compiler of a source, stored configurations, Clean, Compile File, the response file, a tool that is nowhere, and
  the build log's order; the line and column of a JSON file that is wrong, a definition file that is damaged or not
  there (the built-in copy, the warning), the compatibility rules and what could not be checked.
- **`census`** sets every build Black recorded in step 1 against the block's plan for the same project, as sets of
  commands, and says for each: the same, the same after the listed fixes, or different.
- **`patterns`** writes every example's name lists as patterns and checks that each group gives the files it gave.
- **`run-examples.ps1`** builds the examples from the plans with `gride-plan -build`, runs the programs, and compares
  what each prints with what Black's program of the same build prints. `-Patterns` does it from projects that list
  no file by name.

The portable sources (all of `src\` but `host.cpp`) also compile with GRIDE's own cpp11, which the design asks of
them (D9):

```
cpp11 -S common\compile\src\plan.cpp -o plan.s -arch x86_64-windows -DGRIDE_COMPILE_STATIC
```

## What step 2 holds, and what it leaves

Planned: Build, Rebuild, Clean and Compile File of a `.pro`, for the four targets of `toolchain.json`.

Left to their steps of the design: `settings()`, `compilerOptions()`, `tools()` and `change()` for the pages (6);
run, emulate, simulate, debug, convert and the diagnostics reader (7) - until then the log counts errors and
warnings by the words; CCS and Visual Studio projects and Black's `.grws` (8).

Not done in step 2, and to be decided when Black takes the block: a tool's version in its line of the log (the
block starts no program, so the outlook, which already asks the tools for Help > About, has to hand the numbers
over); TI's own runtime standing in when RTS6x is not there; the Shalimar runtime assembled from its sources where
its library is not packed; steps of one wave run side by side (`gride-plan -build` runs them one after another).
