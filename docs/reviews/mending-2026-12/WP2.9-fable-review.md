# WP2.9 approval review - Fable 5.2

Date: 2026-12-16. Reviewed: `git diff 9f648b5..HEAD` (one commit, 14d1623) on `fix/block-keys-and-settings`, worktree `D:\gra\Claude Test\GRIDE3-keys`.

## Verdicts

| Item | Verdict |
|---|---|
| I5 (a) | **APPROVED** |
| I6 | **APPROVED WITH NOTES** |
| I17 | **CHANGES REQUIRED** (one line of gride-plan's help text, M1 below) |

The verdicts are of commit 14d1623 as it was reviewed; what was corrected afterwards is in the last section.

What I could not check: the GUI half of I6's planned test (a portable Black or Grey showing its folder in Output), because the outlooks were not to be started. In its place I compiled `clr\Block.cpp` of this commit into a scratch DLL and drove `Block::SettingsFile`, `Block::Plan` and `Block::UserNames` from a small harness; the two constructor lines that set the property are checked by reading only.

All scratch work is under `C:\Users\gra\AppData\Local\Temp\claude\s\812661786672\scratchpad\fable29\`. `%APPDATA%\GRIDE\settings.json` had the same md5 before and after every run. `git status --short` is empty.

Abbreviations in the commands: `N` = `GRIDE3-keys\GRIDEd\x64\Release` (1.16), `O` = `GRIDE3-config\GRIDEd\x64\Release` (1.15), `<S>` = the scratch folder.

## I5 (a) - APPROVED

- **The change.** `common\compile\src\project.cpp:262-264` adds `activeConfiguration`, `indent` and `tabs` to the known list.
- **The three keys no longer warn, and others still do.** `cb\keys.pro` is c-bank with the three keys plus two that must still warn (`"Indent": 3`, wrong case, and `"linkOptions"`).

  `gride-plan -tools <O> cb\keys.pro` (1.15):
  ```
  warning       keys.pro's "activeConfiguration" is not a key GRIDE reads - it is left out of this build
  warning       keys.pro's "indent" is not a key GRIDE reads - it is left out of this build
  warning       keys.pro's "tabs" is not a key GRIDE reads - it is left out of this build
  warning       keys.pro's "Indent" is not a key GRIDE reads - it is left out of this build
  warning       keys.pro's "linkOptions" is not a key GRIDE reads - it is left out of this build
  note          the settings' "compilerOptions" are what an outlook gives a project it makes; this build takes keys.pro's own options
  ```
  `gride-plan -tools <N> cb\keys.pro` (1.16):
  ```
  warning       keys.pro's "Indent" is not a key GRIDE reads - it is left out of this build
  warning       keys.pro's "linkOptions" is not a key GRIDE reads - it is left out of this build
  ```
  The steps and command lines of the two plans are otherwise the same.
- **What the outlooks write.** Every top-level key any of the three writes is in the known list.
  - White (`GRIDE 1.0\src\project.cpp`, `root.set`): arch, build, emulateOnly, exclude, groups, include, indent, libraries, name, open, options, tabs, toolchain. It writes `indent` and `tabs` at 494-495 and reads them at 343-346.
  - Grey (`GRIDE 2.0\src\Project\GrideProject.h`): `activeConfiguration` at 905, plus language, build, buildConfigurations, groups, options, emulateOnly, exclude, include, libraries. It keeps `indent`, `tabs` and `open` through a save (805).
  - Black (`GRIDEd\GRIDE\src\Model\GrideProject.h`): name, arch, language, template, toolchain, targets, dependsOn, exclude, excludeFromBuild, include, libraries, emulateOnly, build, configurations, groups, options. It keeps unknown keys through a save (691).
- **Document.** Every `.pro` key `Settings_Files.html` section 3 names is known to the block.
- **Test.** The new check in `testProjectKeys` (`tests.cpp:897-900`) would fail on 1.15, as the 1.15 output above shows.

## I6 - APPROVED WITH NOTES

- **The change.**
  - `clr\Block.h:113-116` adds `static property String^ SettingsFile`.
  - `clr\Block.cpp:55-60` adds `PathsOf()`, which is `defaultPaths` with `paths.settings` replaced when the property is set.
  - Black sets it at `GRIDEd\GRIDE\src\UI\MainForm.cpp:19`; Grey at `GRIDE 2.0\src\UI\MainForm.h:71`.
  - The block itself needed nothing: `workspace.cpp:60-63` already read `paths.settings`.
- **Every entry point is covered.** `bc::defaultPaths` now appears in `Block.cpp` only inside `PathsOf` (line 57).
  - `Block::Plan` uses `PathsOf` at line 94. That covers both outlooks' `PlanByBlock` and Black's `GrideProject::ConfigurationFor`.
  - `Loaded()` uses it at line 190. That covers `Files`, `WithFile`, `WithoutFile`, `Renamed`, `UserNames`, `CppFileOf` and `AsPatterns`.
  - `ProjectText` (254) reads no workspace. `Problem`, `Version` and `Expected` read no settings.
  - Of the `Loaded()` calls, only `UserNames` uses settings at all (`workspace.cpp:192`, the `paths`).
- **Set before the first call.** In both constructors the order is `Block::Problem` (no settings), then `Load`, then the assignment, before any project is opened. `Main.cpp` in both outlooks does nothing but `Application::Run(gcnew MainForm(args))`. `SettingsManager::Load` and `IdeSettings::Load` are each called once in the whole outlook.
- **The built outlooks carry it.** Both `GRIDE.exe` files hold `set_SettingsFile` and the string `compile 1.16 - plans`, and no `1.15`.
- **The bridge, run.** `pb\h.exe` loads `pb\bridge.dll` (this commit's `Block.cpp`, linked to `compile.lib`, with `compile.dll` 1.16 and `toolchain.json` beside it), sets `SettingsFile`, and prints the compile line of main.c from `Plan(...)->DryRun()`:

  | `SettingsFile` | Result |
  |---|---|
  | null or `""` | `...main.c -masm=masm` (the `%APPDATA%` file, which has no shared includes) |
  | `pb\settings.json` | `-I.../inc_portable_black`, and `UserNames: PORT = .../inc_port` |
  | a file in a folder with an Urdu name | `-I.../inc_urdu` |
  | `nosuch.json` | no `-I`, no warning: the defaults |
  | `bad.json` (trailing comma) | `warning  settings.json is not read, the defaults stand: ...bad.json: expected a string at character 103` |

  No run printed a compilerOptions note, though `pb\settings.json` holds `compilerOptions`. ("c90 not found" errors in these runs come from my `pb` folder holding no tools.)
- **A file that does not exist yet, or is unreadable.**
  - Black, no file: `Load` saves one at once (`GrideSettings.h:800-805`), so the block finds it.
  - Grey, no file: `SettingsPath()` is the `%APPDATA%` path; the block finds no file and takes the defaults, as before.
  - Unreadable: both outlooks fall to defaults and warn; the block reads the same file, takes defaults and warns. Outlook and build agree.
- **Old key order.** `readBuildSettings` (`project.cpp:467-492`) is untouched apart from the I17 line. With one file holding all three forms (`three.json`):

  | `-outlook` | Folder taken |
  |---|---|
  | Black | inc_black |
  | Grey | inc_grey |
  | White | inc_white |
  | gride-plan, or none | inc_black |

  `build.includes` wins over all three. The bridge with "Grey 2.0" gives inc_grey.
- **gride-plan `-settings`.** It works, and `plan\main.cpp` is not in the diff: it worked in 1.15 too.
  - `gride-plan -tools <O> -settings portable.json cb\keys.pro -dry` (1.15) and the same with `<N>` (1.16) both end each compile line with `-IC:/.../fable29/inc_port`.
  - A real build: `cb2\main.c` includes `<port.h>`, which exists only in `inc_port`. `gride-plan -tools <N> -settings portable.json cb2\keys.pro -build` gives `built  out\Debug\Win\c-bank.exe   0 errors, 2 warnings`. With `-no-settings` it gives `failed  1 error, 2 warnings`.
  - A BOM, a relative path from another folder and a non-ASCII folder are all read.
- **White and the CLI.** No file of `GRIDE 1.0` or `common\compile\plan` is in the diff. White's `pathsNow()` (`src\block.cpp:82-87`) is as it was.

Notes on I6 are N1 to N6 below. None of them makes the item wrong as the audit wrote it, which names `settings.json` only.

### The GUI half of I6, as the lane ran it

I did not run this. The lane ran it before my review, on binaries built from 14d1623, and reported it so:

- Portable copies of Black and Grey each had their own `settings.json` beside `GRIDE.exe`, naming a shared include folder `inc-PORTABLE`.
- Each built c-bank with `activeConfiguration`, `indent` and `tabs` in the `.pro`. Both compile lines had `-I...inc-PORTABLE`, with no key warning and no compilerOptions note. Black built Debug; Grey built Release, from `activeConfiguration`.
- WP1.3's Black (compile 1.15), as the same portable copy, had no `inc-PORTABLE`, three key warnings and the note.
- White 1.16 built the same keyed project with no warning.
- `%APPDATA%\GRIDE\settings.json` was unchanged throughout.

## I17 - CHANGES REQUIRED (small)

- **The note is gone.** `plan.cpp:524-527` is removed. The 1.15 plan above prints the note; no 1.16 plan or build I ran does, with `%APPDATA%`'s file (which holds `compilerOptions`), with `-settings portable.json` (which holds it), or through the bridge.
- **The field is gone everywhere.** `git grep newProjectOptions` finds nothing outside `docs\reviews`. compile-tests links and passes.
- **G1 loses nothing a user of the outlooks needs.** `Settings_Files.html` (section "settings.json: GRIDE's memory, not the project's") already says the settings' `compilerOptions` are what a new project starts with and that a project's own are its `.pro`'s `options`. The plan allowed the note to be dropped outright.
- **Why changes are required.** gride-plan's own help still promises the note; see M1.

## Tests

- `common\compile\x64\Release\compile-tests.exe` prints `314 checks, 0 failed`.
- Of the 5 new checks, 2 would fail on 1.15:
  - the three keys (`tests.cpp:897-900`);
  - "its compilerOptions bring no note" (`tests.cpp:920`).
- The other 3 (`tests.cpp:915`, `917-918`, `923-925`) would pass on 1.15, because `Paths::settings` was already honoured there; the 1.15 `-settings` run above shows it. They guard the behaviour but do not test this commit's change.
- Nothing automated tests the change I6 actually made: `Block::SettingsFile`, `PathsOf`, and the two constructor lines. The commit's evidence for them is its live run; mine is the bridge harness above.
- The plan's tests are met, with one exception on my side:
  - I5a (a plan with the three keys shows no warning): met.
  - I6 (`gride-plan -settings portable.json -dry` uses that file's include folders): met for the include folders. I did not check a GRIDE root from the file.
  - I6 GUI: not run by me.
  - I17 (the plan of c-bank has no such note): met.

## Docs and bookkeeping

- `gride_compile.h:82-87`: 1.16, MINOR 16, and the history paragraph matches the change.
- `toolchain\MANIFEST.md:73`: the row says 1.16.
- `GRIDE_Design_and_Development.html:913`: one row, last in the table. It is accurate, except that it lists `-settings` among what is new (N6).
- `Settings_Files.html:32`: accurate for Black and Grey.
  - White has no portable form: `perUserInstallFile()` (`GRIDE 1.0\src\settings.cpp:200`) always gives the `%APPDATA%` file on Windows. So "(Black, Grey)" is right.
  - White's `settings.json` beside `GRIDE.exe` is a different thing, the installation's defaults under the user's; `GRIDE_Help.html:180` says so. See N4.
- Line endings: `git ls-files --eol` gives `i/lf w/crlf` for all 12 changed files; none is mixed.

## Other findings

**M1 - must-fix. gride-plan's help promises a note that no longer exists.**
- Where: `common\compile\plan\main.cpp:138-139`.
- Text: `Its "compilerOptions" are what an outlook gives a project it makes; a build takes the .pro's own options, and the log says so`.
- Reproducer: run `gride-plan.exe` with no arguments and read the `-settings` paragraph; then run `gride-plan -tools <N> -settings portable.json cb\keys.pro`. The log says nothing of it.
- Fix: drop "and the log says so".

**N1 - note. A portable copy's `toolchain.user.json` is still not the block's.** The commit says so.
- Reproducer: put `{ "installation": { "include": "portable-include" } }` in `pb\toolchain.user.json` and run `pb\h.exe <S>\cb\c-bank.pro "Black 1.0.0" <S>\pb\settings.json`. The plan's head says `tools  compile 1.16, toolchain.json as shipped`.
- Cause: `host.cpp:130` and `PathsOf` leave `userToolchain` at `%APPDATA%\GRIDE\toolchain.json`. Black reads the file beside the exe (`ToolchainDefinitions::UserPath(portable)`, `GrideSettings.h:759`), and Grey likewise (`ToolchainFile.h:498`).
- The reverse also holds: a portable copy on a machine with an installed GRIDE builds with the installed user's toolchain changes.
- Acceptable for I6 as written. But it is recorded only in the design log; `mending-plan.md` has no row for it. It should get one, or it will be lost.

**N2 - note. Grey can drift from what was set.** `IdeSettings::Save` computes `SettingsPath()` afresh (`IdeSettings.h:1114`), while `Block::SettingsFile` is fixed at start.
- If a `settings.json` appears beside, or is removed from beside, `GRIDE.exe` while Grey runs, Grey saves to one file and the build reads the other until restart.
- Black has no such drift: it keeps `FilePath`.
- A narrow case. Having Grey remember the path it loaded would close it.

**N3 - note. Black with only the old-named file on read-only media.** If only `gride.settings.json` is beside the exe and the save to `settings.json` fails, Black runs on the old file's values in memory, and the block is pointed at a `settings.json` that does not exist, so it takes defaults (`GrideSettings.h:756-757`, `800-805`). Before this commit it took `%APPDATA%`'s; neither is what Black shows. Read only, not run.

**N4 - note. White and its installation defaults.** White reads the installation's `settings.json` beside `GRIDE.exe` as defaults under the user's (`settings.cpp:241-248`), but hands the block only the `%APPDATA%` file (`block.cpp:85`).
- A key present only in the installation's file is White's but not the build's.
- Older than this package and outside I6's wording. But the new sentence in `Settings_Files.html`, "The build reads the file the outlook loaded", is not the whole truth for White.
- Read only, not run.

**N5 - note. A `-settings` file that does not exist is taken in silence.** `gride-plan -settings nosuch.json ...` plans with defaults and says nothing. The same was true in 1.15. A mistyped path looks like a working one.

**N6 - note. `-settings` is described as new and is not.** The commit message and the design-log row list gride-plan's `-settings <file>` among what the package brings. It was in 1.15 and `main.cpp` is unchanged. Harmless, but the log reads as if it were added here.

## Corrections (commit on this branch)

Made by the reviewer at the lane's request, as one commit after 14d1623. The version stays compile 1.16.

### Changed

- **M1.** `common\compile\plan\main.cpp`: the `-settings` help no longer says "and the log says so".
- **N5.** `common\compile\plan\main.cpp`: a `-settings` file that is not there is said on the error stream, and the plan goes on with the defaults as before:
  ```
  gride-plan: -settings <S>\nosuch.json: there is no such file - GRIDE's defaults stand
  ```
  The exit code and standard output are unchanged, so a script reading the plan sees what it saw. With `-no-settings` as well, nothing is said. The help names it.
- **N2.** `GRIDE 2.0\src\Settings\IdeSettings.h`: `Load` keeps the path it read in a private static, and `SettingsPath()` returns that path once `Load` has run. Its four users then agree on one file: `Save`, the build's named paths (`Build\BuildEngine.h:1149`), Options' "Settings file" line (`UI\OptionsDialog.h:152`) and `Block::SettingsFile` (`UI\MainForm.h:71`). `MainForm.h` needed no change. The static is not a data member, so nothing more is written to `settings.json`.
- **N4.** `docs\Settings_Files.html`: the sentence now says the build reads the file Black or Grey loaded, that White keeps no portable file, and that the `settings.json` beside White's `GRIDE.exe` is the installation's defaults, which a build does not read.
- **N6.** `docs\GRIDE_Design_and_Development.html`, the WP2.9 row: `-settings` is said to be older than this package, and a "Corrected the same day" sentence lists the four changes above. The earlier commit's message is left as it is.
- `common\compile\gride_compile.h`: one line more in the 1.16 paragraph, for N5. A comment only.

### Left, and why

- **N1**, the portable `toolchain.user.json`: not this package's, by the lane's word. The lane reports it as a follow-up; the plan file is not the lane's or mine to edit.
- **N3**, Black with only `gride.settings.json` on read-only media: not asked for, and a rare case.
- **N4's code side**, White handing the block its installation defaults: not asked for; only the document was to be made true.
- The three new checks that would also pass on 1.15, and the lack of an automated test of `Block::SettingsFile`: left. A test of the bridge needs a managed test project, which this package does not have.

### What was run after the corrections

- Built, one project at a time, all exit 0: `compile.vcxproj`, `gride-plan.vcxproj`, `compile-tests.vcxproj`, Black's, Grey's and White's `GRIDE.vcxproj`.
- `compile-tests.exe`: `314 checks, 0 failed`.
- The examples (`run-examples.ps1` with `-Work` in my scratch folder): `112 builds: 112 built, 0 failed; 112 programs with the same output as Black's, 0 that differ`.
- gride-plan 1.16, rebuilt:
  - `-settings nosuch.json` prints the line above on the error stream, exits 0, and plans with the defaults.
  - `-settings portable.json` prints nothing on the error stream and puts `inc_port` on both compile lines.
  - `-settings nosuch.json -no-settings` prints nothing on the error stream.
  - The plan of `cb\keys.pro` with `-settings portable.json` has no compilerOptions note.
- `%APPDATA%\GRIDE\settings.json`: the same md5 as before the review.
- Not run: Grey's window. N2 is checked by reading and by Grey building clean; the lane runs the GUI tests after this commit.

## The lane's check of the corrections (0b6139a)

Done by the session that owns the lane, on a fresh build of 0b6139a (compile-tests, Black, Grey and White, each project alone, no error or warning).

- compile-tests: `314 checks, 0 failed`. The 112 examples on 14d1623, the same block code: `112 built, 0 failed; 112 programs with the same output as Black's, 0 that differ`; the reviewer's run on 0b6139a gave the same.
- Line endings: the six files of the commit are `i/lf w/crlf`, CR and LF counts equal in each.
- gride-plan: `-settings <a file that is not there>` prints `there is no such file - GRIDE's defaults stand` on the error stream; the help's `-settings` paragraph no longer promises a note.
- N2, live: a portable Grey of 0b6139a started with its own `settings.json`; the file was renamed away while it ran; a build took the defaults (the loaded file, now absent); Alt+F4 wrote `settings.json` back beside `GRIDE.exe`, and `%APPDATA%\GRIDE\settings.json` kept its hash. With the file in place the same copy put `-I...inc-PORTABLE` on both compile lines.
- Not changed by the lane: the commit's trailer names Claude Fable 5.2, the reviewer that wrote it.
