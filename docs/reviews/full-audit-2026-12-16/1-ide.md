# Audit 1 - the IDE outlooks: Black (GRIDEd) and Grey (GRIDE 2.0)

Scope: items 4(i) configuration files against their views, and 4(iii) the bottom views.
Source: `D:\gra\My Documents\GRIDE3`, `main` at 4cbb33c (Setup 1.10.35). Nothing in the repository was changed
(`git status` clean at the end). Both outlooks were already built today; no rebuild was needed.

How things were checked:

- **read** - the source was read.
- **plan** - `gride-plan.exe -no-settings -dry` (the build block's own command line, from `GRIDE 2.0\x64\Release`) was run on a scratch `.pro`.
- **live** - the built outlook was started from its `x64\Release` folder on a temp copy of `examples\projects\c-bank` or `c6747-timer`, driven by keys and UI Automation, read by UI Automation, window text and screen copy.

Paths below are relative to `D:\gra\My Documents\GRIDE3`. "The block" is `compile.dll` (compile 1.14), which plans every ordinary build in both outlooks.

Counts: broken 0, wrong 7, weak 9, note 5.

---

## Wrong

### 1. Black's Properties dialog, closed with OK and nothing changed, makes Grey's project settings dead for that configuration
**Severity: wrong.**
- Seen: in Black, Project > Properties (Alt+F7) then OK with no edit added a `"configurations": { "Debug|Windows": { outDir, objDir, defines: [], includeDirs, libDirs, libs, optimise: "O0" } }` block to `c-bank.pro` (the file had none before; a plain build did not add it).
- The block takes Black's entry for `Config|Target` when there is one, and Grey's `buildConfigurations` only when there is none. With both forms in one `.pro`, the compile line carried Black's define and output folder, and Grey's defines, flags and `outputDir` were absent (plan). With Black's block removed, Grey's `-DGREY_DEF -DGREYFLAG` and `greyout\Debug` appeared (plan).
- Grey opened on the `.pro` that Black had written still showed its own values in the Properties window: Defines `_DEBUG`, OutputDirectory `out\$(Config)\$(TargetFolder)`, against the file's `defines: []` and `out/Debug/Win` (live). Grey has no view of Black's entry and no warning that its own fields no longer reach the build.
- Where: `GRIDEd\GRIDE\src\UI\Dialogs\ProjectDialogs.h:638-648` (`ShowCurrent` adds a default configuration for whatever is viewed), `GRIDEd\GRIDE\src\Model\GrideProject.h:518-527` (`GetConfiguration` creates and marks dirty), `common\compile\src\project.cpp:40-78` (precedence), `GRIDE 2.0\src\Project\GrideProject.h:707-801` (Grey never reads `configurations`).
- How: live (Black write, Grey display), plan (precedence). Not done live: editing a Grey property and watching the build ignore it - the keys did not reach Grey's property grid.
- Fixing would mean: Black not writing a configuration nobody edited; and either Grey reading and writing the same `configurations` form, or the block merging the two, or Grey saying that the file's Black entry is in force.

### 2. The same OK on a TMS320C6747 project adds a linker command file that does not exist; every build after that warns
**Severity: wrong.**
- Seen: Black, `c6747-timer`, Alt+F7 then OK with no edit. The `.pro` gained `"Debug|TMS320C6747": { ..., "libs": ["rts6x.lib"], "optimise": "O0", "linkerCmd": "c6747.cmd" }`. The next build printed `warning  the linker command file c6747.cmd is not there - GRIDE's own ti-link.cmd, one flat memory, is linked in its place` and ended `0 errors, 1 warning`. Before the dialog the same project built with no warning.
- Where: `GRIDEd\GRIDE\src\Model\BuildConfiguration.h` (C6747 defaults `linkerCmd "c6747.cmd"`, `libs rts6x.lib`), `ProjectDialogs.h:638-648`.
- How: live.
- Fixing would mean: the default C6747 configuration carrying no `linkerCmd` (and no `rts6x.lib`, which `toolchain.json` links already), or not being written unless edited.

### 3. Black's "Optimisation" property (O0 to O3) is saved and has no effect
**Severity: wrong.**
- Seen: the property grid shows Optimisation with the text "O0 (none) to O3 (full)" and writes `"optimise"`. A `.pro` with `"optimise": "O3"` gave a compile line with no optimisation flag (plan, twice). The block sets `Optimise` to nothing, and no command in `toolchain.json` uses `$(Optimise)`; it is only named in the placeholder list. The real control is Compiler Options (`c90.opt` / `cpp11.opt`). Tools > Options still lists `$(Optimise)` among the macros.
- Where: `GRIDEd\GRIDE\src\UI\PropertyObjects.h` (ConfigurationView), `GRIDEd\GRIDE\src\Model\BuildConfiguration.h` (ToJson always writes it), `common\compile\src\plan.cpp:684`, `common\toolchain.json:122`, `GRIDEd\GRIDE\src\Services\BuildEngine.h:2218` (only Black's old planner sets it) and `2026-2041` (not in the compile signature).
- How: read, plan.
- Fixing would mean: removing the property, or mapping it onto the Compiler Options value the block reads.

### 4. Grey's "Assembler flags" are ignored by the build
**Severity: wrong.**
- Seen: a `.pro` whose active Grey configuration had `"asmFlags": "/GREYASM"` produced `masm.exe -t x64 ...greet.s -o ...greet.obj` with no such flag (plan). The block never reads `asmFlags`; only Grey's own planner does, and that planner runs only when a tool in Tools > Options is marked Custom.
- The property's description still says `({asmflags})`, and its neighbours `({flags})`, `({linkflags})`: the old placeholder spelling, not `$(Name)`.
- Where: `GRIDE 2.0\src\UI\Dialogs.h:427-503`, `GRIDE 2.0\src\Build\BuildEngine.h:641-651, 1230`, `common\compile\src\project.cpp:40-78`.
- How: read, plan.
- Fixing would mean: the block reading `asmFlags`, or the field being removed.

### 5. Keys the outlooks write and the documentation lists are reported by every build as "not a key GRIDE reads"
**Severity: wrong.**
- Seen: `warning  demo.pro's "activeConfiguration" is not a key GRIDE reads - it is left out of this build` (plan); the same for `"indent"` and `"tabs"` (plan). Grey writes `activeConfiguration` whenever the active configuration is not the first, or the key was already there. `docs\Settings_Files.html` lists `activeConfiguration` as Grey's own key and `indent, tabs` as "the project's own indentation, over the editor's".
- Neither Black nor Grey reads `indent` or `tabs`; both only keep them through a save (comments at `GRIDEd\GRIDE\src\Model\GrideProject.h:628` and `GRIDE 2.0\src\Project\GrideProject.h:805`). So for these two outlooks the documented behaviour is absent.
- Where: `common\compile\src\project.cpp:154-157` (the known-keys list), `common\compile\src\plan.cpp:523-528`, `GRIDE 2.0\src\Project\GrideProject.h:904-905`.
- How: plan, read.
- Fixing would mean: adding the three keys to the block's known list; and either reading `indent`/`tabs` in Black and Grey or correcting the document.

### 6. A portable `settings.json` beside the exe is used by the outlook but not by the build
**Severity: wrong (read only; the effect is inferred, not run).**
- Seen: Black and Grey both take `settings.json` beside `GRIDE.exe` when it exists (`GRIDEd\GRIDE\src\Settings\GrideSettings.h:753-807`, `GRIDE 2.0\src\Settings\IdeSettings.h:1080`). The block looks only at `%APPDATA%\GRIDE\settings.json` (`common\compile\src\host.cpp:117-134`, `project.cpp:358-387`).
- Inferred: in a portable copy, what Tools > Options shows and saves for the build (GRIDE root, shared include and library folders, default compiler, runtime, vcvars, TI folders, C-as-C++) is not what the build uses; the build uses whatever the `%APPDATA%` file says, or defaults.
- Fixing would mean: the outlook handing the block the path of the settings file it loaded.

### 7. The Memory pane cannot take a Windows address
**Severity: wrong.**
- Seen: in a Windows debug session in Black, stopped at a breakpoint, the Memory pane showed address `0x11800000` (a C6747 address) and `(no memory from gride-dbg)`, while Locals listed addresses such as `0x000000a6b2fffb48` (live). The address box is parsed as a 32-bit number in both outlooks, so a 64-bit address is refused ("Invalid address." in Black, "Not an address." in Grey) (read).
- Where: `GRIDEd\GRIDE\src\UI\Panes\DebugPanes.h:516, 538-540`; `GRIDE 2.0\src\UI\DebugPanes.h:486, 514`.
- How: live for the default and the empty result; read for the refusal (typing an address was not done live).
- Fixing would mean: 64-bit parsing, and a default that fits the target (for Windows, the stack pointer or nothing).

---

## Weak

### 8. Black's Properties dialog changes `arch` and cannot clear the targets
- Seen (read): on OK the targets are rebuilt in the fixed order Windows, Linux, macOS, C6747 and `arch` is written from the first, so a project whose first target was another one changes `arch`. When every target is unticked, `arch` is not written and the old value stays in the file.
- Where: `GRIDEd\GRIDE\src\UI\Dialogs\ProjectDialogs.h` (OnAccept), `GRIDEd\GRIDE\src\Model\GrideProject.h:626-687`; the block's rule at `common\compile\src\plan.cpp:505-510`.
- Fixing would mean: keeping the order the file had, and removing `arch` when no target is left.

### 9. Settings the `.pro` holds and no view shows
- Black's Properties show: targets, compiler, emulate only, program arguments, compiler per folder, depends on, the configuration grid, Compiler Options. Not shown or editable: `include`, `libraries`, `paths`, `build.groups`, `build.target`, `exclude`, `language`, `template`.
- Grey's Properties show: name, language, target, toolchain (free text), emulate only, output name, program arguments, include paths, libraries, and the active configuration only. Not shown: per-group compilers (read and written, no view), `paths`, `exclude`, `build.groups`, configurations other than the active one.
- The two differ for the same file: Grey edits `include`, `libraries` and the output name, Black does not; Black edits per-folder compilers and dependencies, Grey does not. Grey's model does not read Black's `excludeFromBuild`, `dependsOn` or `targets` (the block does honour `excludeFromBuild`), so Grey's tree shows an excluded file as an ordinary one (inferred from the reader; not seen live).
- Where: `GRIDEd\GRIDE\src\UI\Dialogs\ProjectDialogs.h:383-651`; `GRIDE 2.0\src\UI\Dialogs.h:427-503`; `GRIDE 2.0\src\Project\GrideProject.h:707-907`.
- How: read; the two views were also seen live.
- Also: Black's language setting "LinkerCmd" is saved in `settings.json` but left out of the Options tree (`GRIDEd\GRIDE\src\UI\Dialogs\OptionsDialog.h`, about line 1281). Every other user setting of both outlooks was found in its Options dialog (read).

### 10. No list in either outlook sorts by column
- Black: every list is made with `HeaderStyle = Nonclickable` (`GRIDEd\GRIDE\src\UI\Panes\OutputPanes.h:29`). Grey: debug lists the same (`GRIDE 2.0\src\UI\DebugPanes.h:39`); the Error List has clickable headers and no handler (`GRIDE 2.0\src\UI\MainForm.h:380-449`).
- Black's Error List and Find Results show a file name or a cut path ("C:\Users\gra\AppData\Local\..."): two files of one name in different folders cannot be told apart (live for Find Results).
- How: read; the cut path live.

### 11. Enter does not open a row in Black's Find Results or Breakpoints
- Seen (read): the Error List uses `ItemActivate` (double-click or Enter); Find Results uses `DoubleClick` only (`OutputPanes.h:360`), Breakpoints `DoubleClick` and Delete only (`GRIDEd\GRIDE\src\UI\Panes\DebugPanes.h`). Output opens a line by mouse double-click only.
- Not checked live: UI Automation reports these lists as not focusable and their rows are not exposed, so neither Enter nor double-click could be exercised.

### 12. Grey has no Find Results view; Find in Files wipes the build output
- Seen (live): after a build, Edit > Find in Files for "balance" replaced the whole Output text with `Find all "balance" in project c-bank` and six `file(line,col): text` lines. The build's text was gone.
- Read: it searches only the project's files, is always case-insensitive, has no whole-word or regex choice, and is refused while a build runs. Going to a line from Output uses a pattern that stops at the first "(" (`[^(]+`), so a path containing "(" does not open (read, not run).
- Where: `GRIDE 2.0\src\UI\MainForm.h:3318-3338, 3362-3408`.
- Black by contrast has its own Find Results pane, which filled correctly: `Find all "balance" - 6 match(es) in 2 file(s)`, right files and lines (live).

### 13. Black's Disassembly pane is the compiler's assembly file, not the program at the stop
- Seen (live): stopped at `account.c:11`, the pane showed the generated `account.s` from its first line ("; Generated by cc1 for x86_64-windows, in MASM syntax..."), not the instructions at the stop. `UpdateFrom` is empty (read).
- Where: `GRIDEd\GRIDE\src\UI\Panes\DebugPanes.h`.

### 14. Black notices a file changed outside only when it became newer
- Seen (live): `account.c` open in Black was replaced on disk by the original (an older date). Black did not ask to reload, kept showing the old 31-line text, and the debugger's stop at line 11 was then drawn on the wrong line of that stale text.
- Where: `GRIDEd\GRIDE\src\UI\Editor\EditorDocument.h:102-112` (`w > lastWrite.AddSeconds(1)`).
- Fixing would mean: comparing for any change of time or size.

### 15. A `settings.json` that cannot be read is reset for all three outlooks at once
- Seen (read): Black copies the file to `settings.json.bad`, starts from defaults and saves only its own keys, so Grey's and White's keys leave the live file; Grey does the same and says "Settings file could not be read and was reset... A copy was kept as settings.json.bad". The `.bad` copy is overwritten by the next failure.
- Where: `GRIDEd\GRIDE\src\Settings\GrideSettings.h:753-824`; `GRIDE 2.0\src\Settings\IdeSettings.h:1086-1107`.
- Related, seen in passing: PowerShell's `ConvertFrom-Json` refuses the real file because it holds both `Vcvars` (Grey) and `vcvars` (White). GRIDE's own readers accept it.
- Not run live.

### 16. Black's Terminal shows only whole lines
- Seen (read): `cmd.exe /Q` with redirected output, read by line, so the prompt and any partial line (a program asking for input) are not shown. `GRIDEd\GRIDE\src\UI\Panes\OutputPanes.h` (TerminalPane). Not run live.

---

## Notes

### 17. Every build in both outlooks prints a note about the settings file
`note  the settings' "compilerOptions" are what an outlook gives a project it makes; this build takes c-bank.pro's own options` appeared on every build of every project in Black and Grey (live), because the user's `settings.json` holds `compilerOptions`. It says nothing the user can act on. `common\compile\src\plan.cpp:523-528`.

### 18. Saving a `.pro` in Black turns a list of names into patterns
`"Sources": ["main.c", "vectors.asm"]` became `["*.c", "*.asm"]` when Properties was closed with OK (live). This is deliberate (`GRIDEd\GRIDE\src\Model\GrideProject.h:740-755`, "3.4"), but it happens on a save the user did not connect with the file list.

### 19. Grey writes `settings.json` when a project is opened
Opening a project in Grey rewrote the shared file at once: `LastProject`, the recent list (the oldest entry dropped), and three colour keys it did not hold before (`ColorFunction`, `ColorLocal`, `ColorGlobal`) (live, by comparing with the backup). Black, stopped by its process id, wrote nothing.

### 20. Wording
- Black's configuration grid says Libraries "(e.g. rts6747.lib)" and Grey's Target description says "TMS6747 DSP (ASM6x/LNK6x/RTS6747)"; the build says and links `RTS6x` / `rts6x.lib` (live build text).
- `GRIDEd\GRIDE\src\UI\Dialogs\OptionsDialog.h`: the page is "GRIDE Paths", the file's header comment still has the old product's name before "Paths".
- Black's Shalimar word list is a C-like placeholder; the Options page says so itself (OptionsDialog.h:633). The Shalimar extension list is `.shl` only, and the C++11 list lacks `.c++` and `.hxx` (`GrideSettings.h`, LanguageSettings defaults).

### 21. What worked
- Build output text is right for both targets in both outlooks: `Debug | Windows` / `x86_64-windows`, masm, link, "GRIDE's runtime (Debug)"; `Debug | TMS320C6747` / `tms6747`, asm6x, lnk6x, "RTS6x (Debug)" (live).
- A build error filled the Error List in both (Black: 1 error, `'undefined_name' was not declared`, c-bank, account.c, line 6; Grey: "Error List (1 errors, 0 warnings)"), and both opened the file at the right line by themselves (Black Ln 6, Grey Ln 9) (live).
- Black's Output held only the newest build after a second build (live). Grey clears Output at the start of a build (read, `MainForm.h:2726-2727, 2856`).
- Black's Locals filled at a breakpoint with names, values, types and addresses (live).
- Black's View and Debug menus: no dead item was found among those read; the debug panes are under Debug > Windows with Ctrl+Alt keys, and Call Stack and Locals join the bottom tabs only while debugging (live).

---

## Could not be checked

- **Mouse double-click** on any row or output line (no mouse scripting), and **Enter on a list row**: the lists are not reachable through UI Automation, and an Enter sent after trying went to the editor. Navigation from the Error List was seen only as the automatic jump to the first error.
- **Editing a property in Grey's property grid and in the Options dialogs of either outlook**, so "saved under the right name and read back" rests on reading the code, not on a live round trip.
- **Missing or corrupt `settings.json` and corrupt `.pro`, live.** The shared settings file was in use by other running audits, so it was not replaced with a damaged one.
- **Whether the Error List empties on the next build**, live (only the Output was seen to).
- **Watch, Registers, Call Stack, Breakpoints, Terminal** contents in Black, and **all of Grey's debug panes**: not examined live. The Call Stack screen copy was taken and not read.
- **Colours** in Black's Output (whether a line with "0 errors" is drawn red by the `\berror\b` rule): not looked at.
- **Screen copies** were unreliable during the run: other audits' GRIDE windows kept taking the foreground and one copy showed another window. Text was therefore read through UI Automation and window text wherever possible.
- **White (GRIDE 1.0)**: out of scope; its reading of `indent` / `tabs` was not checked.
- Only one error appeared in Black's Error List for a file with two undeclared names (lines 6 and 31). Whether the compiler stops at the first or the list drops one was not followed up.

## State left behind

- `%APPDATA%\GRIDE\settings.json` was backed up before the first run and restored afterwards; its hash equals the backup's (9E9B2CD9...E278) and its date was set back to 11-12-2026 10:59.
- The four GRIDE processes started were stopped by their own process ids. Another audit's GRIDE was running and was left alone.
- Scratch copies and screen copies are under `C:\Users\gra\AppData\Local\Temp\claude\890398d87dd2c622\efc6ab99-87f9-45e5-bcbd-55ad5df7bc06\scratchpad\audit\ide`.
