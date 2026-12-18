# CCS project edits, CCS library, main() mark, Libraries to link - approval review - Fable 5.2

Date: 2026-12-17. Reviewed: `D:\gra\Claude Test\GRIDE3-ccs-edits`, branch `fix/ccs-project-edits`, `git diff main..ff5a279` (7 commits on 3f47830, 65 files). Compile 1.16 -> 1.17. No GRIDE window was opened in this review (the rule of the task); everything below is from reading the code, the block's and the symbol index's tests, and headless tests of the outlooks' models.

## Verdict

**APPROVED WITH CORRECTIONS.** Eight defects found, all corrected on the branch. One question is left for the user (where the changes are kept, last section); the branch can be merged as it is whichever way that is answered.

| Asked | Verdict | In one line |
|---|---|---|
| A CCS project changed in GRIDE | approved with corrections | The edit model is right in the block and the three outlooks; Black compared folders differently (F2); a `settings.json` that cannot be written was not said, or stopped every change (F4, F6, F7). |
| A CCS library built as a library | approved with one correction | Detection, name, `ar6x -r`, no link and the refusals of Run/Emulate/Debug are right; Black assembled nothing for a library with emulateOnly (F3). |
| main() marked in the tree | approved with one correction | Definitions only, comments, strings and `#if 0` passed over, several mains each marked; a `main` in a namespace was marked (F1). |
| Libraries to link in Black and White | approved | The `.pro`'s `"libraries"`, written only when changed. |
| `$(AsmFlags)` in Black's own planner | approved | Right: `BaseMacros` now fills it. Grey fills `AsmFlags` already (`GRIDE 2.0\src\Build\BuildEngine.h`), White writes its own command lines: neither was affected. |

## Defects, all corrected

| # | Where | What | Corrected in |
|---|---|---|---|
| F1 | `common\SymbolScan.h` (entryPoints, line 1097; `add`, line 392) | `int main()` inside `namespace app { }` or an unnamed namespace was marked as where the program starts. It is not the program's `main`. `extern "C" { }` is not a namespace and is still marked. | `SymbolScan.h`; cases added to `common\tests\symbols` |
| F2 | `GRIDEd\GRIDE\src\Model\CcsEdits.h` (`Same`, line 59; `Place`, line 68) | Black took `inc/` and `inc` for two folders (`Path::GetFullPath` keeps the last separator); the block, Grey and White take them for one. Typing CCS's folder with a `/` at its end became a change: one "remove" and one "add". | `CcsEdits.h` |
| F3 | `GRIDEd\GRIDE\src\Services\BuildEngine.h` line 1672 | A CCS library whose project says emulateOnly was not assembled, and `ar6x` was handed objects that were not there. Grey has the condition. | `BuildEngine.h` |
| F4 | `GRIDEd\GRIDE\src\UI\MainForm.File.cpp` (`RememberCcsState`, `WriteCcsState` line 534) | `SettingsManager::Save`'s false went unread. For a project opened alone the settings are the only place its changes are kept: with `settings.json` locked they were gone at the next start without a word. | `MainForm.File.cpp`, `MainForm.h`: said in the Output pane (Tools) and the status line; tried again at the next change |
| F5 | same | `settings.json` was written at every Properties OK of a CCS project, changed or not (WP1.3's rule: OK writes nothing the user did not change). | same: written only when the state differs from what the settings hold |
| F6 | `GRIDEd\GRIDE\src\Model\Workspace.h` (`WriteCcsEdits`, line 359) | A workspace entry whose changes were all taken back had no `"edits"`, so at the next open it looked as one that never had a say, and changes still held in the settings (a `settings.json` that could not be written when they were taken back) came back. | `Workspace.h`: such an entry says `"edits": {}`; an entry that never had changes is left alone |
| F7 | `GRIDE 2.0\src\UI\MainForm.h` (`SaveSettings` line 781, `SayCcsUnkept` line 796, `SetCcsEdits`) | Grey keeps the changes in `settings.json` alone. A failed save was one status line, overwritten at once by "kept in GRIDE's settings". | `MainForm.h`: a warning line in the Output pane each time, a message the first time, and the "kept" status is not shown |
| F8 | `GRIDE 1.0\src\project.cpp` (`setCcsEdits`, line 1792; `reloadIfCcs`; `save`) | White refused the change when `settings.json` could not be written. Honest, but with the file locked a CCS project could not be changed at all - the complaint this work began with. | `project.cpp`, `project.h`, `workspace.cpp`, `GRIDE\bridge.cpp`: the change is made, kept over the reload before each build, said "NOT kept: settings.json cannot be written ..." in the outcome line, and written by the next save that succeeds |

Also corrected, in the documents: Help and the design log said Black, Grey and White keep the changes in one place, `settings.json`'s `"ccs.projects"`. They do not: Black writes `"ccsProjects"`, Grey `"CcsProjects"`, White `"ccs"`: `"projects"`, and each reads only its own, so a change made in one outlook is not seen in another. The documents now say so, say what happens when `settings.json` cannot be written, and the design log says what was not verified.

## Checked and found right

- **Edit model.** A list is CCS's, less "remove", then "add" not already there, in the block (`ccs3.cpp applyCcsEdits`), Black (`CcsEdits::Of/Apply`, the difference from the project as the CCS files alone give it), Grey (`CcsEditing::Diff`) and White (`normalisedCcsEdits`). An unchanged value is not kept and follows CCS; a value changed back leaves nothing; a define is compared as written, a path by its place without regard to case (after F2, in all four).
- **Renames.** Black and Grey do not rename a CCS project's file; White's `renameFile` carries the edits to the new name. A configuration cannot be renamed in a CCS project. No stale edit found.
- **Properties' OK.** Grey and White write only when the edits differ; Black after F5.
- **Library.** `artifactExtension="lib"` or a `...staticLib` `buildArtefactType`; `<artifactName>.lib` with `${ProjName}` filled, the project's name where there is none; Black and Grey re-archive when the object list or an object changed, White always; nothing is linked.
- **main().** My own probe: in a comment, a string, `#if 0` - not marked; K&R `main()`, `void main`, a definition over several lines, the `#else` branch, `wmain`, `extern "C" int main` - marked; a prototype, a call, a pointer, `mainly`, `domain`, a `static` function, a member - not marked.

## Tests run

| Test | Result |
|---|---|
| `common\compile` compile-tests (rebuilt) | 333 checks, 0 failed |
| `common\tests\symbols\run.cmd` (with the new cases) | symbols: as expected; clr: as expected |
| `common\compile\tests\run-examples.ps1 -Examples <the worktree's examples\projects>` | 112 builds, 112 built, 112 with Black's output |
| `GRIDE 1.0\tests\ccs-edits\run.cmd` (new) | 18 checks, 0 failed |
| `GRIDEd\GRIDE\tests\ccs-edits\run.cmd` (new; 4 of its checks fail on the code before F2) | 9 checks, 0 failed |
| Single-project Release x64 builds of the three outlooks after the corrections | built, no warnings |

`run-examples.ps1` with its default `-Examples` (`%TEMP%\gcensus\examples\projects`) built nothing on this machine: that copy has no sources. It is not a fault of the branch.

## Not verified

- **Anything in a window**: Properties and its bold values, Back to CCS, the tree's main() mark and Go To main(), the refusals of Run for a library, and the new messages about a `settings.json` that cannot be written (F4, F7; F8 is covered by the headless test up to the outcome text).
- **A build of `examples\projects\ccs\MathLib` from an outlook.** `gride-plan` does not plan a CCS 7.4 project, so the library step was read, not run.
- **The implementer's headless model tests** (Black 42, Grey 65, White 80 checks) and the one-off `.pro` linking a cl6x-built library: they are not in the branch and could not be run again. The two tests added here are in the branch.
- Grey has no headless test of F7; it is a change to what the window says.

## For the user to decide

Where should GRIDE keep its changes to a CCS project?

- **(a) As it is now.** Black: in the workspace file (`.grws`) and in `settings.json`; Grey and White: in `settings.json`, each under a key of its own. A change made in one outlook is not seen in the other two, and while `settings.json` cannot be written (as on this machine since this morning) Grey and White keep a change only until GRIDE closes - they now say so.
- **(b) One GRIDE file beside the CCS project** (for example `.gride\edits.json` in its folder), read and written by all three. The changes go with the project, are the same in every outlook and do not depend on `settings.json`. It puts one GRIDE file into the CCS project's folder; CCS's own files stay unwritten.
- **(c) One shared key in `settings.json`** for all three outlooks. The same changes in every outlook, nothing in the project's folder, but a change is still kept only until GRIDE closes while `settings.json` cannot be written.

"Keep changes in workspace" is met by Black only for a project opened in a saved workspace; Grey and White have no workspace file. (b) is the nearest to it for all three.
