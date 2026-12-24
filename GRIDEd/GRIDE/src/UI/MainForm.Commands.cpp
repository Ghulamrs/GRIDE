// =============================================================================
//  MainForm.Commands.cpp - the command table, menus, toolbars, context menus
//
//  Every action exists once, as a Command with an id ("Build.BuildProject").
//  Menus, toolbar buttons, context menus and keyboard shortcuts all point to
//  the same Command, so enabling/disabling and shortcuts stay consistent.
// =============================================================================
#include "../pch.h"
#include "MainForm.h"

// shorthand for member-function delegates
#define DO(m)   gcnew Action(this, &MainForm::m)
#define WHEN(m) gcnew Func<bool>(this, &MainForm::m)

namespace Gride { namespace UI {

    Command^ MainForm::Cmd(String^ id, String^ text, String^ keys, String^ icon, Action^ handler)
    {
        return commands->Add(id, text, keys, icon, handler);
    }

    // =========================================================================
    void MainForm::RegisterCommands()
    {
        Command^ c;

        // ------------------------------------------------------------- File
        commands->BeginCategory("File");
        Cmd("File.NewProject", "&Project...", "Ctrl+Shift+N", "new", DO(FileNewProject));
        Cmd("File.NewWorkspace", "&Workspace...", nullptr, "workspace", DO(FileNewWorkspace));
        Cmd("File.NewFile", "&File...", "Ctrl+N", "file", DO(FileNewFile));
        Cmd("File.OpenWorkspace", "&Project / Workspace...", "Ctrl+Shift+O", "open", DO(FileOpenWorkspace));
        Cmd("File.OpenFile", "&File...", "Ctrl+O", "open", DO(FileOpenFile));
        c = Cmd("File.OpenCcs", "&CCS 7.4 / 5.5 Project...", nullptr, "projectccs", DO(FileOpenCcs)); c->CanExecute = WHEN(CcsEnabled);
        c = Cmd("File.ImportCcs", "&CCS 7.4 / 5.5 Project...", nullptr, "projectccs", DO(FileOpenCcs)); c->CanExecute = WHEN(CcsEnabled);
        Cmd("File.ImportFolder", "&Existing Folder...", nullptr, "folder", DO(FileImportFolder));
        c = Cmd("File.Close", "&Close", "Ctrl+F4", "close", DO(FileClose)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("File.CloseWorkspace", "Close &Workspace", nullptr, nullptr, DO(FileCloseWorkspace)); c->CanExecute = WHEN(HasWorkspace);
        c = Cmd("File.Save", "&Save", "Ctrl+S", "save", DO(FileSave)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("File.SaveAs", "Save &As...", nullptr, nullptr, DO(FileSaveAs)); c->CanExecute = WHEN(HasDocument);
        Cmd("File.SaveAll", "Save A&ll", "Ctrl+Shift+S", "saveall", DO(FileSaveAll));
        c = Cmd("File.ExportZip", "Export Project as &ZIP...", nullptr, nullptr, DO(FileExportZip)); c->CanExecute = WHEN(HasProject);
        Cmd("File.PageSetup", "Page Set&up...", nullptr, nullptr, DO(FilePageSetup));
        c = Cmd("File.Print", "&Print...", "Ctrl+P", nullptr, DO(FilePrint)); c->CanExecute = WHEN(HasDocument);
        Cmd("File.Exit", "E&xit", "Alt+F4", nullptr, DO(FileExit))->SetDisplayOnly();
        c = Cmd("File.OpenSelected", "&Open", nullptr, "open", DO(FileOpenSelected)); c->CanExecute = WHEN(HasSelectedFile);

        // ------------------------------------------------------------- Edit
        commands->BeginCategory("Edit");
        Cmd("Edit.Undo", "&Undo", "Ctrl+Z", "undo", DO(EditUndo))->SetDisplayOnly();
        Cmd("Edit.Redo", "&Redo", "Ctrl+Y", "redo", DO(EditRedo))->SetDisplayOnly();
        Cmd("Edit.Cut", "Cu&t", "Ctrl+X", "cut", DO(EditCut))->SetDisplayOnly();
        Cmd("Edit.Copy", "&Copy", "Ctrl+C", "copy", DO(EditCopy))->SetDisplayOnly();
        Cmd("Edit.Paste", "&Paste", "Ctrl+V", "paste", DO(EditPaste))->SetDisplayOnly();
        Cmd("Edit.Delete", "&Delete", "Del", nullptr, DO(EditDelete))->SetDisplayOnly();
        Cmd("Edit.SelectAll", "Select &All", "Ctrl+A", nullptr, DO(EditSelectAll))->SetDisplayOnly();
        Cmd("Edit.Find", "&Find...", "Ctrl+F", "find", DO(EditFind));
        Cmd("Edit.Replace", "&Replace...", "Ctrl+H", nullptr, DO(EditReplace));
        Cmd("Edit.FindNext", "Find &Next", "F3", nullptr, DO(EditFindNext));
        Cmd("Edit.FindInFiles", "Find in F&iles...", "Ctrl+Shift+F", "find", DO(EditFindInFiles));
        c = Cmd("Edit.GoToLine", "&Go To Line...", "Ctrl+G", nullptr, DO(EditGoToLine)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.GoToDefinition", "Go To &Definition", "F12", nullptr, DO(EditGoToDefinition)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.GoToDeclaration", "Go To Dec&laration", "Ctrl+F12", nullptr, DO(EditGoToDeclaration)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Comment", "Comment Selection", "Ctrl+K,C", "comment", DO(EditComment)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Uncomment", "Uncomment Selection", "Ctrl+K,U", "uncomment", DO(EditUncomment)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Format", "Format Document", "Ctrl+K,D", nullptr, DO(EditFormat)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Upper", "Make Uppercase", "Ctrl+Shift+U", nullptr, DO(EditUpper)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Lower", "Make Lowercase", "Ctrl+U", nullptr, DO(EditLower)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Tabify", "Tabify / Untabify", nullptr, nullptr, DO(EditTabify)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Indent", "Increase Indent", nullptr, "indent", DO(EditIndent)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.Outdent", "Decrease Indent", nullptr, "outdent", DO(EditOutdent)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.ToggleBookmark", "Toggle Bookmark", "Ctrl+F2", "bookmark", DO(EditToggleBookmark)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.NextBookmark", "Next Bookmark", "F2", "nextbm", DO(EditNextBookmark)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.PrevBookmark", "Previous Bookmark", "Shift+F2", "prevbm", DO(EditPrevBookmark)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Edit.ClearBookmarks", "Clear All Bookmarks", nullptr, nullptr, DO(EditClearBookmarks)); c->CanExecute = WHEN(HasDocument);

        // ------------------------------------------------------------- View
        commands->BeginCategory("View");
        array<ToolPane^>^ viewPanes = gcnew array<ToolPane^>{ explorer, classView, filesPane, properties, output, errorList, findResults, terminal };
        array<String^>^ viewIds = gcnew array<String^>{ "View.ProjectExplorer", "View.ClassView", "View.Files", "View.Properties",
                                                         "View.Output", "View.ErrorList", "View.FindResults", "View.Terminal" };
        array<String^>^ viewKeys = gcnew array<String^>{ "Ctrl+Alt+L", "Ctrl+Shift+C", nullptr, "F4", "Ctrl+Alt+O", "Ctrl+\\,E", nullptr, "Ctrl+`" };
        for (int i = 0; i < viewPanes->Length; i++)
        {
            PaneToggle^ pt = gcnew PaneToggle(viewPanes[i], false);
            c = Cmd(viewIds[i], viewPanes[i]->Title, viewKeys[i], viewPanes[i]->IconName, gcnew Action(pt, &PaneToggle::Run));
            c->IsChecked = gcnew Func<bool>(pt, &PaneToggle::IsShown);
        }
        c = Cmd("View.BottomPanel", "Output / &Error Panel", nullptr, nullptr, DO(ViewBottomPanel)); c->IsChecked = WHEN(IsBottomShown);
        c = Cmd("View.StatusBar", "Status &Bar", nullptr, nullptr, DO(ViewStatusBar)); c->IsChecked = WHEN(IsStatusBar);
        c = Cmd("View.FullScreen", "F&ull Screen", "Shift+Alt+Enter", nullptr, DO(ViewFullScreen)); c->IsChecked = WHEN(IsFullScreen);
        for each (String^ name in Theme::Names())
        {
            ValueCommand^ vc = gcnew ValueCommand(name, gcnew Action<String^>(this, &MainForm::SetTheme), gcnew Func<String^>(this, &MainForm::CurrentTheme));
            c = Cmd("View.Theme" + name, name, nullptr, nullptr, gcnew Action(vc, &ValueCommand::Run));
            c->IsChecked = gcnew Func<bool>(vc, &ValueCommand::IsCurrent);
        }
        c = Cmd("View.ZoomIn", "Zoom &In", "Ctrl++", nullptr, DO(ViewZoomIn)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("View.ZoomOut", "Zoom &Out", "Ctrl+-", nullptr, DO(ViewZoomOut)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("View.ZoomReset", "&Reset Zoom", "Ctrl+0", nullptr, DO(ViewZoomReset)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("View.LineNumbers", "&Line Numbers", nullptr, nullptr, DO(ViewLineNumbers)); c->IsChecked = WHEN(IsLineNumbers);
        c = Cmd("View.Whitespace", "Show &White Space", nullptr, nullptr, DO(ViewWhitespace)); c->IsChecked = WHEN(IsWhitespace);

        // ------------------------------------------------------------- Project
        commands->BeginCategory("Project");
        c = Cmd("Project.AddNewItem", "Add &New Item...", "Ctrl+Shift+A", "new", DO(ProjectAddNewItem)); c->CanExecute = WHEN(HasWritableProject);
        c = Cmd("Project.AddExisting", "Add E&xisting Item...", "Shift+Alt+A", "open", DO(ProjectAddExisting)); c->CanExecute = WHEN(HasWritableProject);
        c = Cmd("Project.NewFolder", "New &Folder...", nullptr, "folder", DO(ProjectNewFolder)); c->CanExecute = WHEN(HasWritableProject);
        // F2 / Del act on the explorer only while it has the focus (MainForm::ProcessCmdKey)
        c = Cmd("Project.Remove", "&Remove from Project", "Del", "close", DO(ProjectRemoveItem)); c->CanExecute = WHEN(HasSelectedFile); c->SetDisplayOnly();
        c = Cmd("Project.Rename", "Re&name", "F2", nullptr, DO(ProjectRename)); c->CanExecute = WHEN(HasSelectedFile); c->SetDisplayOnly();
        c = Cmd("Project.Exclude", "E&xclude From Build", nullptr, nullptr, DO(ProjectExclude));
        c->CanExecute = WHEN(HasSelectedFile); c->IsChecked = WHEN(IsSelectedExcluded);
        // the file that defines main (wmain, WinMain ...) opened at its line: the tree's mark, as a command
        c = Cmd("Project.GoToMain", "Go To &main()", nullptr, nullptr, DO(ProjectGoToMain)); c->CanExecute = WHEN(HasEntryPoint);
        // the ids stay (keys the user set keep working); the words are Setup 1.10.47's (the workspace design's 4.9)
        Cmd("Project.AddProject", "Add &Existing Project...", nullptr, "project", DO(ProjectAddProject));
        c = Cmd("Project.RemoveProject", "Remove Project from Workspace", nullptr, nullptr, DO(ProjectRemoveProject)); c->CanExecute = WHEN(HasProject);
        c = Cmd("Project.SetStartup", "Set as &Active Project", nullptr, nullptr, DO(ProjectSetStartup)); c->CanExecute = WHEN(HasProject);
        c = Cmd("Project.Dependencies", "Project &Dependencies...", nullptr, nullptr, DO(ProjectDependencies)); c->CanExecute = WHEN(HasWorkspace);
        c = Cmd("Project.BuildOrder", "Build &Order...", nullptr, nullptr, DO(ProjectBuildOrder)); c->CanExecute = WHEN(HasWorkspace);
        // a reference in the tree (its context menu): to its project, linked or build order only, taken out
        c = Cmd("Project.GoToReference", "&Go to Project", nullptr, nullptr, DO(ProjectGoToReference)); c->CanExecute = WHEN(HasReferencedProject);
        c = Cmd("Project.ReferenceLink", "&Link", nullptr, nullptr, DO(ProjectReferenceLink)); c->CanExecute = WHEN(CanLinkReference); c->IsChecked = WHEN(IsReferenceLinked);
        c = Cmd("Project.ReferenceOrderOnly", "Build Order &Only", nullptr, nullptr, DO(ProjectReferenceOrderOnly)); c->CanExecute = WHEN(CanLinkReference); c->IsChecked = WHEN(IsReferenceOrderOnly);
        c = Cmd("Project.RemoveReference", "Remove &Reference", nullptr, "close", DO(ProjectRemoveReference)); c->CanExecute = WHEN(HasSelectedReference);
        // an entry of the .grws whose project is not there: the question again
        c = Cmd("Project.RemoveMissing", "Remove Missing Project...", nullptr, nullptr, DO(ProjectRemoveMissing)); c->CanExecute = WHEN(HasSelectedMissing);
        // a library already compiled, with its header folders (4.6): added to the project, edited, taken out
        c = Cmd("Project.AddPrebuilt", "Add Pre&built Library...", nullptr, nullptr, DO(ProjectAddPrebuilt)); c->CanExecute = WHEN(CanAddPrebuilt);
        c = Cmd("Project.EditPrebuilt", "&Edit...", nullptr, "properties", DO(ProjectEditPrebuilt)); c->CanExecute = WHEN(HasSelectedPrebuilt);
        c = Cmd("Project.RemovePrebuilt", "&Remove", nullptr, "close", DO(ProjectRemovePrebuilt)); c->CanExecute = WHEN(HasSelectedPrebuilt);
        c = Cmd("Project.RefreshCcs", "Refresh Imported Project", nullptr, "refresh", DO(ProjectRefreshCcs)); c->CanExecute = WHEN(HasProject);
        c = Cmd("Project.CcsMapping", "CCS / VS &Mapping...", nullptr, "info", DO(ProjectCcsMapping)); c->CanExecute = WHEN(HasImportedProject);
        c = Cmd("Project.CompilerOptions", "Compiler &Options...", nullptr, "settings", DO(ProjectCompilerOptions)); c->CanExecute = WHEN(HasProject);
        c = Cmd("Project.OpenFolder", "Open Containing Folder", nullptr, "folderopen", DO(ProjectOpenFolder)); c->CanExecute = WHEN(HasWorkspace);
        c = Cmd("Project.Properties", "&Properties...", "Alt+F7", "properties", DO(ProjectShowProperties)); c->CanExecute = WHEN(HasProject);

        // ------------------------------------------------------------- Build
        commands->BeginCategory("Build");
        c = Cmd("Build.BuildWorkspace", "&Build Workspace", "F7", "build", DO(BuildWorkspace)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.RebuildWorkspace", "&Rebuild Workspace", nullptr, "rebuild", DO(RebuildWorkspace)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.CleanWorkspace", "&Clean Workspace", nullptr, "clean", DO(CleanWorkspace)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.BuildProject", "Build Project", "Ctrl+B", "build", DO(BuildProject)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.RebuildProject", "Rebuild Project", nullptr, "rebuild", DO(RebuildProject)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.CleanProject", "Clean Project", nullptr, "clean", DO(CleanProject)); c->CanExecute = WHEN(CanBuild);
        // the build as a script, and nothing run: "DRY RUN ONLY", then every command of a full build, in the Output pane
        c = Cmd("Build.DryRun", "&Dry Run Project (commands only)", nullptr, nullptr, DO(DryRun)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.DryRunWorkspace", "Dr&y Run Workspace (commands only)", nullptr, nullptr, DO(DryRunWorkspace)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.ShowLog", "Show Build &Log", nullptr, nullptr, DO(ShowBuildLog)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.ShowMap", "Show &Map File (C6747)", nullptr, nullptr, DO(ShowMapFile)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.Compile", "Compile", "Ctrl+F7", nullptr, DO(CompileFile)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.Preprocess", "&Preprocess File (.pp)", nullptr, nullptr, DO(PreprocessFile)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.AssembleOnly", "Assemble Only (ASM6x / MASM)", nullptr, nullptr, DO(AssembleOnly)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.LinkOnly", "Link Only (LNK6x / LINK)", nullptr, nullptr, DO(LinkOnly)); c->CanExecute = WHEN(CanBuild);
        c = Cmd("Build.Batch", "Batch B&uild...", nullptr, nullptr, DO(BatchBuild)); c->CanExecute = WHEN(CanBatch);
        c = Cmd("Build.ConfigManager", "Configuration &Manager...", nullptr, "settings", DO(ConfigurationManager)); c->CanExecute = WHEN(HasWorkspace);
        c = Cmd("Build.Cancel", "Cance&l Build", "Ctrl+Break", "stop", DO(CancelBuild)); c->CanExecute = WHEN(IsBuilding);

        // ------------------------------------------------------------- Debug
        commands->BeginCategory("Debug");
        c = Cmd("Debug.Start", "&Start Debugging", "F5", "debug", DO(DebugStart)); c->CanExecute = WHEN(CanStartDebug);
        c = Cmd("Debug.StartNoDebug", "Start &Without Debugging", "Ctrl+F5", "run", DO(DebugStartNoDebug)); c->CanExecute = WHEN(CanBuild);
        // White's Build > Emulate on vm6747 and Build > Verify (tms6747), and the stop of a program running in the Output pane
        // - for the C6747 alone: with Windows chosen they only said so in the status bar (WP3.2, the full-scale audit's D22)
        c = Cmd("Debug.Emulate", "&Emulate on VM6747", nullptr, "run", DO(DebugEmulate)); c->CanExecute = WHEN(CanEmulate);
        c = Cmd("Debug.Verify", "&Verify (vm6747 against sim6747)", nullptr, nullptr, DO(DebugVerify)); c->CanExecute = WHEN(CanEmulate);
        c = Cmd("Debug.StopProgram", "Stop &Program", nullptr, "stop", DO(StopProgram)); c->CanExecute = WHEN(IsRunning);
        c = Cmd("Debug.Stop", "S&top Debugging", "Shift+F5", "stop", DO(DebugStop)); c->CanExecute = WHEN(IsDebugging);
        c = Cmd("Debug.Restart", "&Restart", "Ctrl+Shift+F5", "restart", DO(DebugRestart)); c->CanExecute = WHEN(IsDebugging);
        c = Cmd("Debug.BreakAll", "Break &All", "Ctrl+Alt+Break", "pause", DO(DebugBreakAll)); c->CanExecute = WHEN(IsDebugging);
        // F11 and F10 with nothing debugged build, start and stop at main's first line (Visual Studio's way)
        c = Cmd("Debug.StepInto", "Step &Into", "F11", "stepinto", DO(DebugStepInto)); c->CanExecute = WHEN(CanStartDebug);
        c = Cmd("Debug.StepOver", "Step &Over", "F10", "stepover", DO(DebugStepOver)); c->CanExecute = WHEN(CanStartDebug);
        c = Cmd("Debug.StepOut", "Step O&ut", "Shift+F11", "stepout", DO(DebugStepOut)); c->CanExecute = WHEN(IsInBreak);
        c = Cmd("Debug.RunToCursor", "Run to &Cursor", "Ctrl+F10", nullptr, DO(DebugRunToCursor)); c->CanExecute = WHEN(IsInBreak);
        // White's Debug menu: up and down the stack (its Ctrl-Up / Ctrl-Down), a watch, a variable set
        c = Cmd("Debug.UpStack", "&Up the Stack", nullptr, nullptr, DO(DebugUpStack)); c->CanExecute = WHEN(IsInBreak);
        c = Cmd("Debug.DownStack", "Do&wn the Stack", nullptr, nullptr, DO(DebugDownStack)); c->CanExecute = WHEN(IsInBreak);
        c = Cmd("Debug.AddWatch", "&Watch Expression...", nullptr, "find", DO(DebugAddWatch)); c->CanExecute = WHEN(IsDebugging);
        c = Cmd("Debug.SetVariable", "Set &Variable...", nullptr, "variable", DO(DebugSetVariable)); c->CanExecute = WHEN(IsInBreak);
        c = Cmd("Debug.ToggleBreakpoint", "Toggle &Breakpoint", "F9", "breakpoint", DO(DebugToggleBreakpoint)); c->CanExecute = WHEN(HasDocument);
        Cmd("Debug.DeleteAllBreakpoints", "&Delete All Breakpoints", "Ctrl+Shift+F9", nullptr, DO(DebugDeleteAllBreakpoints));
        array<ToolPane^>^ dbgPanes = gcnew array<ToolPane^>{ watch, locals, callStack, registers, memory, disasm, bpPane };
        array<String^>^ dbgIds = gcnew array<String^>{ "Debug.WinWatch", "Debug.WinLocals", "Debug.WinCallStack", "Debug.WinRegisters",
                                                        "Debug.WinMemory", "Debug.WinDisassembly", "Debug.WinBreakpoints" };
        array<String^>^ dbgKeys = gcnew array<String^>{ "Ctrl+Alt+W", "Ctrl+Alt+V", "Ctrl+Alt+C", "Ctrl+Alt+G", "Ctrl+Alt+M", "Ctrl+Alt+D", "Ctrl+Alt+B" };
        for (int i = 0; i < dbgPanes->Length; i++)
        {
            PaneToggle^ pt = gcnew PaneToggle(dbgPanes[i], true);
            c = Cmd(dbgIds[i], dbgPanes[i]->Title, dbgKeys[i], dbgPanes[i]->IconName, gcnew Action(pt, &PaneToggle::Run));
            c->IsChecked = gcnew Func<bool>(pt, &PaneToggle::IsShown);
        }
        Cmd("Debug.Connect", "Connect to VM6747...", nullptr, nullptr, DO(DebugConnect));
        c = Cmd("Debug.LoadProgram", "Load Program (.out)...", nullptr, "open", DO(DebugLoadProgram)); c->CanExecute = WHEN(CanStartDebug);

        // ------------------------------------------------------------- Tools
        commands->BeginCategory("Tools");
        Cmd("Tools.CToShalimar", "C  ->  Shalimar...", "Ctrl+Alt+S", "convert", DO(ToolsCToShalimar));
        Cmd("Tools.ShalimarToC", "Shalimar  ->  C...", "Ctrl+Alt+H", "convert", DO(ToolsShalimarToC));
        Cmd("Tools.ToolchainCheck", "&Toolchain Check...", nullptr, "info", DO(ToolsToolchainCheck));
        Cmd("Tools.CommandPrompt", "Toolchain &Command Prompt", nullptr, "terminal", DO(ToolsCommandPrompt));
        Cmd("Tools.ExternalTools", "&External Tools...", nullptr, nullptr, DO(ToolsExternalTools));
        Cmd("Tools.Snippets", "Code &Snippets Manager...", nullptr, nullptr, DO(ToolsSnippets));
        Cmd("Tools.Keyboard", "Customize &Keyboard...", nullptr, nullptr, DO(ToolsKeyboard));
        Cmd("Tools.Options", "&Options...", nullptr, "settings", DO(ToolsOptions));

        // ------------------------------------------------------------- Window
        commands->BeginCategory("Window");
        c = Cmd("Window.Split", "&Split Editor", nullptr, nullptr, DO(WindowSplit)); c->CanExecute = WHEN(HasDocument); c->IsChecked = WHEN(IsSplit);
        Cmd("Window.Float", "&Float", nullptr, "float", DO(WindowFloat));
        Cmd("Window.Dock", "&Dock", nullptr, nullptr, DO(WindowDock));
        Cmd("Window.AutoHide", "Auto &Hide All", nullptr, nullptr, DO(WindowAutoHide));
        c = Cmd("Window.PinTab", "&Pin Tab", nullptr, nullptr, DO(WindowPinTab)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Window.CloseAll", "Close &All Documents", "Ctrl+Shift+F4", nullptr, DO(WindowCloseAll)); c->CanExecute = WHEN(HasDocument);
        c = Cmd("Window.CloseAllButThis", "Close All &But This", nullptr, nullptr, DO(WindowCloseAllButThis)); c->CanExecute = WHEN(HasDocument);
        Cmd("Window.ResetLayout", "&Reset Window Layout", nullptr, nullptr, DO(WindowResetLayout));
        Cmd("Window.SaveLayout", "Sa&ve Window Layout", nullptr, nullptr, DO(WindowSaveLayout));
        c = Cmd("Window.Windows", "&Windows...", nullptr, nullptr, DO(WindowList)); c->CanExecute = WHEN(HasDocument);

        // ------------------------------------------------------------- Help
        commands->BeginCategory("Help");
        Cmd("Help.ViewHelp", "View &Help", "F1", "help", DO(HelpView));
        Cmd("Help.Reference", "Re&ference", nullptr, nullptr, DO(HelpReference));
        Cmd("Help.Shortcuts", "&Keyboard Shortcuts", nullptr, nullptr, DO(HelpShortcuts));
        Cmd("Help.ReleaseNotes", "&Release Notes", nullptr, nullptr, DO(HelpReleaseNotes));
        Cmd("Help.About", "&About GRIDE...", nullptr, nullptr, DO(HelpAbout));
    }

    // =========================================================================
    //  menus
    // =========================================================================
    ToolStripMenuItem^ MainForm::TopMenu(String^ text)
    {
        ToolStripMenuItem^ m = gcnew ToolStripMenuItem(text);
        m->DropDownOpening += gcnew EventHandler(this, &MainForm::OnMenuOpening);
        menu->Items->Add(m);
        return m;
    }

    ToolStripMenuItem^ MainForm::SubMenu(ToolStripMenuItem^ parent, String^ text)
    {
        ToolStripMenuItem^ m = gcnew ToolStripMenuItem(text);
        m->DropDownOpening += gcnew EventHandler(this, &MainForm::OnMenuOpening);
        parent->DropDownItems->Add(m);
        return m;
    }

    // "-" adds a separator
    void MainForm::AddItems(ToolStripMenuItem^ parent, array<String^>^ ids)
    {
        for each (String^ id in ids)
        {
            if (id == "-") parent->DropDownItems->Add(gcnew ToolStripSeparator());
            else parent->DropDownItems->Add(commands->MenuItem(id));
        }
    }

    void MainForm::BuildMenus()
    {
        // ---- File
        ToolStripMenuItem^ file = TopMenu("&File");
        file->DropDownOpening += gcnew EventHandler(this, &MainForm::OnFileMenuOpening);
        AddItems(SubMenu(file, "&New"), gcnew array<String^>{ "File.NewProject", "File.NewWorkspace", "File.NewFile" });
        AddItems(SubMenu(file, "&Open"), gcnew array<String^>{ "File.OpenWorkspace", "File.OpenFile", "File.OpenCcs" });
        AddItems(file, gcnew array<String^>{ "File.Close", "File.CloseWorkspace", "-", "File.Save", "File.SaveAs", "File.SaveAll", "-" });
        AddItems(SubMenu(file, "&Import"), gcnew array<String^>{ "File.ImportCcs", "File.ImportFolder" });
        AddItems(file, gcnew array<String^>{ "File.ExportZip", "-", "File.PageSetup", "File.Print", "-" });
        miRecentFiles = SubMenu(file, "Recent &Files");
        miRecentWorkspaces = SubMenu(file, "Recent &Workspaces");
        AddItems(file, gcnew array<String^>{ "-", "File.Exit" });

        // ---- Edit
        ToolStripMenuItem^ edit = TopMenu("&Edit");
        AddItems(edit, gcnew array<String^>{ "Edit.Undo", "Edit.Redo", "-", "Edit.Cut", "Edit.Copy", "Edit.Paste", "Edit.Delete",
                                             "Edit.SelectAll", "-", "Edit.Find", "Edit.FindNext", "Edit.Replace", "Edit.FindInFiles", "Edit.GoToLine", "Edit.GoToDefinition", "Edit.GoToDeclaration", "-" });
        AddItems(SubMenu(edit, "Ad&vanced"), gcnew array<String^>{ "Edit.Comment", "Edit.Uncomment", "Edit.Format", "-",
                                                                   "Edit.Upper", "Edit.Lower", "Edit.Tabify", "-", "Edit.Indent", "Edit.Outdent" });
        AddItems(SubMenu(edit, "&Bookmarks"), gcnew array<String^>{ "Edit.ToggleBookmark", "Edit.NextBookmark", "Edit.PrevBookmark", "Edit.ClearBookmarks" });

        // ---- View
        ToolStripMenuItem^ view = TopMenu("&View");
        AddItems(view, gcnew array<String^>{ "View.ProjectExplorer", "View.ClassView", "View.Files", "View.Properties", "View.Output",
                                             "View.ErrorList", "View.FindResults", "View.Terminal", "-", "View.BottomPanel", "-" });
        ToolStripMenuItem^ bars = SubMenu(view, "&Toolbars");
        AddItems(view, gcnew array<String^>{ "View.StatusBar", "View.FullScreen", "-" });
        ToolStripMenuItem^ themes = SubMenu(view, "T&heme");
        for each (String^ n in Theme::Names()) themes->DropDownItems->Add(commands->MenuItem("View.Theme" + n));
        AddItems(view, gcnew array<String^>{ "-", "View.ZoomIn", "View.ZoomOut", "View.ZoomReset", "-", "View.LineNumbers", "View.Whitespace" });
        // toolbar toggles need the toolbars, created later: remember the submenu
        bars->Tag = "toolbars";

        // ---- Project
        ToolStripMenuItem^ project = TopMenu("&Project");
        AddItems(project, gcnew array<String^>{ "Project.AddNewItem", "Project.AddExisting", "Project.NewFolder", "Project.Remove",
                                                "Project.Rename", "Project.Exclude", "Project.GoToMain", "-", "Project.AddProject", "Project.RemoveProject",
                                                "Project.SetStartup", "-", "Project.Dependencies", "Project.BuildOrder", "Project.AddPrebuilt", "-",
                                                "Project.RefreshCcs", "Project.CcsMapping", "Project.OpenFolder", "-", "Project.CompilerOptions", "Project.Properties" });

        // ---- Build
        miBuild = TopMenu("&Build");
        miBuild->DropDownOpening += gcnew EventHandler(this, &MainForm::OnBuildMenuOpening);
        AddItems(miBuild, gcnew array<String^>{ "Build.BuildWorkspace", "Build.RebuildWorkspace", "Build.CleanWorkspace", "Build.DryRunWorkspace", "-",
                                                "Build.BuildProject", "Build.RebuildProject", "Build.CleanProject", "Build.DryRun", "Build.ShowLog", "Build.ShowMap", "-",
                                                "Build.Compile", "Build.Preprocess", "Build.AssembleOnly", "Build.LinkOnly", "-",
                                                "Build.Batch", "Build.ConfigManager", "-", "Build.Cancel" });

        // ---- Debug
        ToolStripMenuItem^ debug = TopMenu("&Debug");
        AddItems(debug, gcnew array<String^>{ "Debug.Start", "Debug.StartNoDebug", "Debug.Emulate", "Debug.Verify", "Debug.StopProgram", "-",
                                              "Debug.Stop", "Debug.Restart", "Debug.BreakAll", "-",
                                              "Debug.StepInto", "Debug.StepOver", "Debug.StepOut", "Debug.RunToCursor", "-",
                                              "Debug.UpStack", "Debug.DownStack", "Debug.AddWatch", "Debug.SetVariable", "-",
                                              "Debug.ToggleBreakpoint", "Debug.DeleteAllBreakpoints", "-" });
        AddItems(SubMenu(debug, "&Windows"), gcnew array<String^>{ "Debug.WinWatch", "Debug.WinLocals", "Debug.WinCallStack",
                                                                   "Debug.WinRegisters", "Debug.WinMemory", "Debug.WinDisassembly",
                                                                   "Debug.WinBreakpoints" });
        AddItems(debug, gcnew array<String^>{ "-", "Debug.Connect", "Debug.LoadProgram" });

        // ---- Tools
        miTools = TopMenu("&Tools");
        miTools->DropDownOpening += gcnew EventHandler(this, &MainForm::OnToolsMenuOpening);
        AddItems(SubMenu(miTools, "&Convert"), gcnew array<String^>{ "Tools.CToShalimar", "Tools.ShalimarToC" });
        AddItems(miTools, gcnew array<String^>{ "-", "Tools.ToolchainCheck", "Tools.CommandPrompt", "Tools.ExternalTools", "-",
                                                "Tools.Snippets", "Tools.Keyboard", "-", "Tools.Options" });

        // ---- Window
        miWindow = TopMenu("&Window");
        miWindow->DropDownOpening += gcnew EventHandler(this, &MainForm::OnWindowMenuOpening);
        AddItems(miWindow, gcnew array<String^>{ "Window.Split", "Window.Float", "Window.Dock", "Window.AutoHide", "Window.PinTab", "-",
                                                 "Window.CloseAll", "Window.CloseAllButThis", "-", "Window.ResetLayout", "Window.SaveLayout",
                                                 "-", "Window.Windows" });

        // ---- Help
        ToolStripMenuItem^ help = TopMenu("&Help");
        AddItems(help, gcnew array<String^>{ "Help.ViewHelp", "Help.Reference", "Help.Shortcuts", "-", "Help.ReleaseNotes", "Help.About" });
    }

    // =========================================================================
    //  toolbars
    // =========================================================================
    void MainForm::BuildToolbars()
    {
        tbStandard = PaneUtil::MakeBar();
        tbStandard->Name = "Standard";
        tbStandard->Dock = DockStyle::None;
        tbStandard->Items->Add(commands->Button("File.NewProject", false));
        tbStandard->Items->Add(commands->Button("File.OpenWorkspace", false));
        tbStandard->Items->Add(commands->Button("File.Save", false));
        tbStandard->Items->Add(commands->Button("File.SaveAll", false));
        tbStandard->Items->Add(gcnew ToolStripSeparator());
        tbStandard->Items->Add(commands->Button("Edit.Undo", false));
        tbStandard->Items->Add(commands->Button("Edit.Redo", false));
        tbStandard->Items->Add(gcnew ToolStripSeparator());
        tbStandard->Items->Add(gcnew ToolStripLabel("Config"));
        cbConfig = gcnew ToolStripComboBox();
        cbConfig->DropDownStyle = ComboBoxStyle::DropDownList;
        cbConfig->Items->AddRange(gcnew array<Object^>{ "Debug", "Release" });
        cbConfig->SelectedIndex = 0;
        cbConfig->Width = 80;
        cbConfig->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnConfigChanged);
        tbStandard->Items->Add(cbConfig);
        tbStandard->Items->Add(gcnew ToolStripLabel("Target"));
        cbTarget = gcnew ToolStripComboBox();
        cbTarget->DropDownStyle = ComboBoxStyle::DropDownList;
        for each (Target t in TargetInfo::All()) cbTarget->Items->Add(TargetInfo::DisplayName(t));
        cbTarget->SelectedIndex = 0;
        cbTarget->Width = 170;
        cbTarget->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnTargetChanged);
        tbStandard->Items->Add(cbTarget);
        tbStandard->Items->Add(gcnew ToolStripLabel("Language"));
        cbLanguage = gcnew ToolStripComboBox();
        cbLanguage->DropDownStyle = ComboBoxStyle::DropDownList;
        cbLanguage->Items->AddRange(gcnew array<Object^>{ "C90", "C++11", "Shalimar" });
        cbLanguage->SelectedIndex = 0;
        cbLanguage->Width = 90;
        cbLanguage->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnLanguageChanged);
        cbLanguage->ToolTipText = "How the editor reads and colours this file. The build's compiler is the Compiler box beside it";
        tbStandard->Items->Add(cbLanguage);
        // the project's compiler (1.10.47, the user's report of 2026-12-24): filled by RefreshCompilerBox
        tbStandard->Items->Add(gcnew ToolStripLabel("Compiler"));
        cbCompiler = gcnew ToolStripComboBox();
        cbCompiler->DropDownStyle = ComboBoxStyle::DropDownList;
        cbCompiler->Width = 150;
        cbCompiler->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnCompilerChanged);
        tbStandard->Items->Add(cbCompiler);

        tbBuild = PaneUtil::MakeBar();
        tbBuild->Name = "Build";
        tbBuild->Dock = DockStyle::None;
        tbBuild->Items->Add(commands->Button("Build.BuildWorkspace", true));
        btnStart = commands->Button("Debug.Start", true);
        tbBuild->Items->Add(btnStart);
        tbBuild->Items->Add(commands->Button("Debug.Stop", false));
        tbBuild->Items->Add(gcnew ToolStripSeparator());
        ToolStripButton^ conv = commands->Button("Tools.CToShalimar", true);
        conv->Text = "C " + gcnew String(L'\x21C4', 1) + " Shalimar";
        tbBuild->Items->Add(conv);

        tbDebug = PaneUtil::MakeBar();
        tbDebug->Name = "Debug";
        tbDebug->Dock = DockStyle::None;
        for each (String^ id in gcnew array<String^>{ "Debug.BreakAll", "Debug.Restart", "Debug.StepInto", "Debug.StepOver",
                                                      "Debug.StepOut", "Debug.ToggleBreakpoint" })
            tbDebug->Items->Add(commands->Button(id, false));

        tbEditor = PaneUtil::MakeBar();
        tbEditor->Name = "Text Editor";
        tbEditor->Dock = DockStyle::None;
        for each (String^ id in gcnew array<String^>{ "Edit.Comment", "Edit.Uncomment", "Edit.Indent", "Edit.Outdent",
                                                      "Edit.ToggleBookmark", "Edit.PrevBookmark", "Edit.NextBookmark" })
            tbEditor->Items->Add(commands->Button(id, false));

        for each (ToolStrip^ ts in gcnew array<ToolStrip^>{ tbStandard, tbBuild, tbDebug, tbEditor })
        {
            ts->AutoSize = true;
            ts->Margin = WF::Padding(0, 0, 8, 0);
            toolbarHost->Controls->Add(ts);
        }

        // View > Toolbars submenu
        for each (ToolStripItem^ top in menu->Items)
        {
            ToolStripMenuItem^ tm = safe_cast<ToolStripMenuItem^>(top);
            for each (ToolStripItem^ sub in tm->DropDownItems)
            {
                ToolStripMenuItem^ sm = dynamic_cast<ToolStripMenuItem^>(sub);
                if (sm == nullptr || dynamic_cast<String^>(sm->Tag) != "toolbars") continue;
                sm->Tag = nullptr;
                for each (ToolStrip^ ts in gcnew array<ToolStrip^>{ tbStandard, tbBuild, tbDebug, tbEditor })
                {
                    ToolbarToggle^ tt = gcnew ToolbarToggle(ts);
                    Command^ c = commands->Add("View.Toolbar" + ts->Name->Replace(" ", ""), ts->Name, nullptr, nullptr,
                                               gcnew Action(tt, &ToolbarToggle::Run));
                    c->Category = "View";
                    c->IsChecked = gcnew Func<bool>(tt, &ToolbarToggle::IsShown);
                    sm->DropDownItems->Add(commands->MenuItem(c->Id));
                }
            }
        }
    }

    // =========================================================================
    //  Project Explorer context menus
    // =========================================================================
    System::Windows::Forms::ContextMenuStrip^ MainForm::MakeContextMenu(array<String^>^ ids)
    {
        System::Windows::Forms::ContextMenuStrip^ m = gcnew System::Windows::Forms::ContextMenuStrip();
        for each (String^ id in ids)
        {
            if (id == "-") m->Items->Add(gcnew ToolStripSeparator());
            else m->Items->Add(commands->MenuItem(id));
        }
        m->Opening += gcnew System::ComponentModel::CancelEventHandler(this, &MainForm::OnContextOpening);
        return m;
    }

    void MainForm::BuildContextMenus()
    {
        explorer->WorkspaceMenu = MakeContextMenu(gcnew array<String^>{ "Build.BuildWorkspace", "Build.RebuildWorkspace",
            "Build.CleanWorkspace", "Build.DryRunWorkspace", "-", "File.NewProject", "Project.AddProject", "File.ImportCcs", "-", "Build.ConfigManager",
            "Project.Dependencies", "Project.BuildOrder", "-", "Project.OpenFolder" });
        explorer->ProjectMenu = MakeContextMenu(gcnew array<String^>{ "Build.BuildProject", "Build.RebuildProject", "Build.CleanProject", "Build.DryRun",
            "-", "Project.SetStartup", "Project.GoToMain", "-", "Project.AddNewItem", "Project.AddExisting", "Project.NewFolder", "-",
            "Project.RefreshCcs", "Project.CcsMapping", "Project.Dependencies", "Project.AddPrebuilt", "Project.RemoveProject", "-", "Project.OpenFolder", "Project.CompilerOptions", "Project.Properties" });
        explorer->FolderMenu = MakeContextMenu(gcnew array<String^>{ "Project.AddNewItem", "Project.AddExisting", "-", "Project.OpenFolder" });
        explorer->ReferencesMenu = MakeContextMenu(gcnew array<String^>{ "Project.Dependencies", "Project.BuildOrder" });
        explorer->ReferenceMenu = MakeContextMenu(gcnew array<String^>{ "Project.GoToReference", "-", "Project.ReferenceLink", "Project.ReferenceOrderOnly", "-", "Project.RemoveReference" });
        explorer->MissingMenu = MakeContextMenu(gcnew array<String^>{ "Project.RemoveMissing" });
        explorer->PrebuiltFolderMenu = MakeContextMenu(gcnew array<String^>{ "Project.AddPrebuilt" });
        explorer->PrebuiltMenu = MakeContextMenu(gcnew array<String^>{ "Project.EditPrebuilt", "Project.RemovePrebuilt" });
        explorer->FileMenu = MakeContextMenu(gcnew array<String^>{ "File.OpenSelected", "Project.GoToMain", "Build.Compile", "Build.Preprocess", "-", "Project.Exclude",
            "Project.Rename", "Project.Remove", "-", "Tools.CToShalimar", "Tools.ShalimarToC", "-", "Project.OpenFolder", "View.Properties" });
    }

    // one per editor (DocumentManager asks for it); the editor disposes it
    System::Windows::Forms::ContextMenuStrip^ MainForm::MakeEditorMenu()
    {
        System::Windows::Forms::ContextMenuStrip^ m = MakeContextMenu(gcnew array<String^>{ "Edit.GoToDefinition", "Edit.GoToDeclaration", "-", "Edit.Undo", "Edit.Redo", "-", "Edit.Cut", "Edit.Copy", "Edit.Paste", "-",
            "Edit.SelectAll", "-", "Debug.ToggleBreakpoint", "Edit.ToggleBookmark", "-", "Debug.RunToCursor" });
        // the bar after the name's three items, hidden with them where no name was clicked (OnEditorMenuOpening)
        m->Items[2]->Name = "sep_Names";
        // References (2026-12-16): after Go To Declaration, a submenu of the name's uses that OnEditorMenuOpening fills
        ToolStripMenuItem^ refs = gcnew ToolStripMenuItem("References");
        refs->Name = "mi_References";
        m->Items->Insert(2, refs);
        // first, and only on an #include line: Open Document "hello.h" (OnEditorMenuOpening names it and finds it)
        ToolStripMenuItem^ open = gcnew ToolStripMenuItem("Open Document", nullptr, gcnew EventHandler(this, &MainForm::OnOpenIncluded));
        open->Name = "mi_OpenIncluded";
        ToolStripSeparator^ sep = gcnew ToolStripSeparator();
        sep->Name = "sep_OpenIncluded";
        m->Items->Insert(0, sep);
        m->Items->Insert(0, open);
        m->Opening += gcnew System::ComponentModel::CancelEventHandler(this, &MainForm::OnEditorMenuOpening);
        return m;
    }

    // =========================================================================
    //  dynamic menu content
    // =========================================================================
    void MainForm::OnMenuOpening(Object^ sender, EventArgs^ e)
    {
        ToolStripMenuItem^ mi = dynamic_cast<ToolStripMenuItem^>(sender);
        if (mi != nullptr) RefreshMenuTree(mi->DropDownItems);
    }

    void MainForm::OnContextOpening(Object^ sender, System::ComponentModel::CancelEventArgs^ e)
    {
        System::Windows::Forms::ContextMenuStrip^ cm = dynamic_cast<System::Windows::Forms::ContextMenuStrip^>(sender);
        if (cm == nullptr) return;
        OnBuildMenuOpening(nullptr, EventArgs::Empty);
        RefreshMenuTree(cm->Items);
    }

    void MainForm::OnFileMenuOpening(Object^ sender, EventArgs^ e)
    {
        miRecentFiles->DropDownItems->Clear();
        int n = 1;
        for each (String^ f in settings->Recent->Files)
        {
            ToolStripMenuItem^ mi = gcnew ToolStripMenuItem(String::Format("&{0} {1}", n++, f));
            mi->Tag = f;
            mi->Click += gcnew EventHandler(this, &MainForm::OnRecentFileClick);
            miRecentFiles->DropDownItems->Add(mi);
        }
        miRecentFiles->Enabled = miRecentFiles->DropDownItems->Count > 0;
        miRecentWorkspaces->DropDownItems->Clear();
        n = 1;
        for each (String^ f in settings->Recent->Workspaces)
        {
            ToolStripMenuItem^ mi = gcnew ToolStripMenuItem(String::Format("&{0} {1}", n++, f));
            mi->Tag = f;
            mi->Click += gcnew EventHandler(this, &MainForm::OnRecentWorkspaceClick);
            miRecentWorkspaces->DropDownItems->Add(mi);
        }
        miRecentWorkspaces->Enabled = miRecentWorkspaces->DropDownItems->Count > 0;
    }

    void MainForm::OnWindowMenuOpening(Object^ sender, EventArgs^ e)
    {
        // remove the previous document list
        for (int i = miWindow->DropDownItems->Count - 1; i >= 0; i--)
            if (dynamic_cast<String^>(miWindow->DropDownItems[i]->Tag) == "doclist") miWindow->DropDownItems->RemoveAt(i);
        int insertAt = miWindow->DropDownItems->Count - 1;      // before "Windows..."
        int n = 0;
        for each (EditorDocument^ d in docs->Documents)
        {
            if (++n > 9) break;
            ToolStripMenuItem^ mi = gcnew ToolStripMenuItem(String::Format("&{0} {1}", n, d->Title));
            mi->Tag = "doclist";
            mi->Name = String::Format("{0}", n - 1);
            mi->Checked = d == docs->Active;
            mi->Click += gcnew EventHandler(this, &MainForm::OnWindowDocClick);
            miWindow->DropDownItems->Insert(insertAt++, mi);
        }
        if (n > 0)
        {
            ToolStripSeparator^ sep = gcnew ToolStripSeparator();
            sep->Tag = "doclist";
            miWindow->DropDownItems->Insert(insertAt, sep);
        }
    }

    void MainForm::OnToolsMenuOpening(Object^ sender, EventArgs^ e)
    {
        for (int i = miTools->DropDownItems->Count - 1; i >= 0; i--)
            if (dynamic_cast<ExternalTool^>(miTools->DropDownItems[i]->Tag) != nullptr) miTools->DropDownItems->RemoveAt(i);
        int at = miTools->DropDownItems->IndexOfKey("mi_Tools.ExternalTools") + 1;
        for each (ExternalTool^ t in settings->ExternalTools)
        {
            ToolStripMenuItem^ mi = gcnew ToolStripMenuItem(t->Title);
            mi->Tag = t;
            mi->Click += gcnew EventHandler(this, &MainForm::OnExternalToolClick);
            miTools->DropDownItems->Insert(at++, mi);
        }
    }

    void MainForm::OnBuildMenuOpening(Object^ sender, EventArgs^ e)
    {
        GrideProject^ p = BuildContextProject();
        String^ name = "Project";
        if (p != nullptr) name = p->Name;
        commands->Get("Build.BuildProject")->Text = "Build " + name;
        commands->Get("Build.RebuildProject")->Text = "Rebuild " + name;
        commands->Get("Build.CleanProject")->Text = "Clean " + name;
        commands->Get("Build.DryRun")->Text = "&Dry Run " + name + " (commands only)";
        EditorDocument^ d = docs->Active;
        String^ file = explorer->SelectedFile;
        if (file == nullptr && d != nullptr && !d->IsUntitled) file = d->FilePath;
        String^ compileText = "Compile";
        if (file != nullptr) compileText = "Compile " + Path::GetFileName(file);
        commands->Get("Build.Compile")->Text = compileText;
        // push the new texts into the menu items
        for each (ToolStripItem^ it in miBuild->DropDownItems)
        {
            Command^ c = dynamic_cast<Command^>(it->Tag);
            if (c != nullptr && it->Text != c->Text) it->Text = c->Text;
        }
        for each (System::Windows::Forms::ContextMenuStrip^ cm in gcnew array<System::Windows::Forms::ContextMenuStrip^>{
                     explorer->ProjectMenu, explorer->FileMenu })
            for each (ToolStripItem^ it in cm->Items)
            {
                Command^ c = dynamic_cast<Command^>(it->Tag);
                if (c != nullptr && it->Text != c->Text) it->Text = c->Text;
            }
    }

    void MainForm::OnRecentFileClick(Object^ sender, EventArgs^ e)
    {
        String^ f = safe_cast<String^>(safe_cast<ToolStripItem^>(sender)->Tag);
        if (File::Exists(f)) OpenDocument(f, 0);
        else AskRemoveRecent(settings->Recent->Files, f, "file");
    }

    void MainForm::OnRecentWorkspaceClick(Object^ sender, EventArgs^ e)
    {
        String^ f = safe_cast<String^>(safe_cast<ToolStripItem^>(sender)->Tag);
        if (File::Exists(f) || Directory::Exists(f)) OpenPath(f);
        else AskRemoveRecent(settings->Recent->Workspaces, f, "project");
    }

    // a recent entry whose path is gone - moved, renamed, a drive not attached - is taken off the list only if the
    // user says so (the user, 2026-12-22): the menu used to drop it without asking, and the Welcome view's Recent
    // list did not check at all. The same question from the Welcome view and from File > Recent.
    void MainForm::AskRemoveRecent(List<String^>^ list, String^ path, String^ what)
    {
        if (MessageBox::Show(this, "This " + what + " is no longer there:\n" + path + "\n\nRemove it from the Recent list?",
                             "GRIDE", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
            return;
        list->Remove(path);
        // the Welcome view is rebuilt after the click that asked has finished: its own link is among what it clears
        if (list == settings->Recent->Workspaces) BeginInvoke(gcnew MethodInvoker(this, &MainForm::RebuildStartPage));
    }

    void MainForm::RebuildStartPage() { docs->Start->Build(settings->Recent->Workspaces); }

    void MainForm::OnWindowDocClick(Object^ sender, EventArgs^ e)
    {
        int i = Int32::Parse(safe_cast<ToolStripItem^>(sender)->Name);
        if (i < docs->Documents->Count) docs->Activate(docs->Documents[i]);
    }

    void MainForm::OnExternalToolClick(Object^ sender, EventArgs^ e)
    {
        RunExternalTool(safe_cast<ExternalTool^>(safe_cast<ToolStripItem^>(sender)->Tag));
    }

    // =========================================================================
    //  toolbar combos
    // =========================================================================
    void MainForm::OnConfigChanged(Object^ sender, EventArgs^ e)
    {
        if (updatingCombos) return;
        if (workspace != nullptr) { workspace->ActiveConfig = CurrentConfig(); workspace->IsDirty = true; }
        RefreshForTarget();
        UpdateStatus();
    }
    // a prebuilt library's line names the files of the active target and configuration; a reference's kind may change
    // with the configuration (a CCS or Visual Studio one): the tree drawn again where it shows one
    void MainForm::RefreshForTarget()
    {
        if (workspace == nullptr) return;
        for each (GrideProject^ p in workspace->Projects)
            if (p->Prebuilt->Count > 0 || p->References->Count > 0 || p->DependsOn->Count > 0) { explorer->RefreshTree(); return; }
    }

    void MainForm::OnTargetChanged(Object^ sender, EventArgs^ e)
    {
        if (updatingCombos) return;
        if (workspace != nullptr) { workspace->ActiveTarget = (Target)cbTarget->SelectedIndex; workspace->IsDirty = true; }
        RefreshForTarget();
        UpdateStatus();
    }

    void MainForm::OnLanguageChanged(Object^ sender, EventArgs^ e)
    {
        if (updatingCombos) return;
        EditorDocument^ d = docs->Active;
        if (d == nullptr) { UpdateStatus(); return; }
        Language l = (Language)cbLanguage->SelectedIndex;
        if (d->Lang == l) return;
        d->Lang = l;
        d->Editor->SetLanguage(l, settings->LanguageOf(l));
        UpdateStatus();
    }

    // **The Compiler box** (Setup 1.10.47; the user's report of 2026-12-24: "the other two Outlooks compiler slection is not
    // working as per demanded. In the top bar, cpp11 in the compilation trail c90 is shown as it is"). The Language box
    // beside it is the editor's reading of the file - no build ever read it, so C++11 chosen there built with c90. This box
    // is the project's compiler, written as Project > Properties > Compiler writes it, as White's Compiler menu does: the
    // first item is Automatic, naming the compiler it gives now (c90 for a project of .c files alone, cpp11 where a C++
    // file is, the settings' compiler where Tools > Options names one); then the compilers in the dialog's words. The
    // compiler the user selects wins (the user's decision of 2026-12-23): cpp11 compiles every .c as C++ (-xc++), in a
    // project of .c files alone too. With no workspace it is the lone file's compiler, for this session alone - the
    // settings' default is never written. A CCS project is compiled as CCS compiles it: "as CCS", not changed here.
    CompilerKind MainForm::AutomaticCompiler(GrideProject^ p, Language loneLang)
    {
        Language lang = p != nullptr && p->Folders != nullptr ? GrideProject::LanguageOfFiles(p->Folders) : loneLang;
        if (lang != Language::C90 && lang != Language::Cpp11 && lang != Language::Shalimar) lang = Language::C90;
        // the settings' word where its compiler takes the project and builds for the target (the block's choose)
        CompilerKind s = ToolchainRules::FromWord(settings->Env->DefaultCompiler);
        ToolDefinition^ d = s == CompilerKind::Auto ? nullptr : ToolchainRules::Definition(s);
        if (d != nullptr && d->ServesTarget(ToolchainRules::Arch(CurrentTarget())) &&
            (ToolchainRules::CanCompile(s, lang) || (s == CompilerKind::Cpp11 && lang == Language::C90))) return s;
        return ToolchainRules::Resolve(CompilerKind::Auto, lang);
    }

    void MainForm::RefreshCompilerBox()
    {
        if (cbCompiler == nullptr) return;
        GrideProject^ p = workspace != nullptr ? ContextProject() : nullptr;
        EditorDocument^ d = docs->Active;
        bool open = !engine->IsBuilding;
        bool ccs = p != nullptr && (p->IsCcs || p->IsCcs3);
        List<String^>^ items = gcnew List<String^>();
        int chosen = 0;
        String^ status = String::Empty;
        String^ tip;
        if (ccs)
        {
            items->Add("as CCS");
            open = false;
            status = "as CCS";
            tip = p->Name + " is a CCS project: it is compiled as CCS compiles it";
        }
        else if (p == nullptr && (workspace != nullptr || d == nullptr || d->IsUntitled || !LanguageInfo::IsCompiled(d->Lang)))
        {
            items->Add("Automatic");
            open = false;
            tip = "The compiler of the project (or of the C, C++ or Shalimar file built alone)";
        }
        else
        {
            CompilerKind automatic = AutomaticCompiler(p, d != nullptr ? d->Lang : Language::C90);
            String^ word = p != nullptr ? p->Toolchain : loneCompiler;
            CompilerKind named = ToolchainRules::FromWord(word);
            if (named == CompilerKind::HostCxx) named = CompilerKind::Cl;
            items->Add("Automatic (" + ToolchainRules::Name(automatic) + ")");
            array<CompilerKind>^ kinds = ToolchainRules::Compilers();
            for (int i = 0; i < kinds->Length; i++)
            {
                items->Add(ProjectPropertiesDialog::ChoiceFor(kinds[i]));
                if (kinds[i] == named) chosen = i + 1;
            }
            // what the build gives the project: the one chosen - c90 chosen where a C++ file binds the project to cpp11 gives way to it
            CompilerKind shown = chosen == 0 ? automatic : named;
            if (shown == CompilerKind::C90 && p != nullptr && p->Folders != nullptr && GrideProject::LanguageOfFiles(p->Folders) == Language::Cpp11) shown = CompilerKind::Cpp11;
            status = ToolchainRules::Name(shown) + (chosen == 0 ? "*" : "");
            tip = p != nullptr ? "The compiler of " + p->Name + ", kept in its project as Project > Properties > Compiler keeps it"
                               : "The compiler of " + Path::GetFileName(d->FilePath) + " built alone, for this session";
            // a folder's own choice stays its own, and is named
            if (p != nullptr)
                for each (KeyValuePair<String^, String^> kv in p->FolderToolchains)
                {
                    CompilerKind own = ToolchainRules::FromWord(kv.Value);
                    if (own != CompilerKind::Auto && own != named) tip += "\n" + kv.Key + " keeps " + ToolchainRules::Name(own) + " (Project > Properties > Compiler per folder)";
                }
        }
        compilerStatus = status;
        String^ key = String::Format("{0}#{1}#{2}#{3}", String::Join("|", items), chosen, open, tip);
        if (String::Equals(key, compilerBoxShown)) return;
        compilerBoxShown = key;
        updatingCombos = true;
        cbCompiler->Items->Clear();
        cbCompiler->Items->AddRange(items->ToArray());
        cbCompiler->SelectedIndex = chosen;
        cbCompiler->Enabled = open;
        cbCompiler->ToolTipText = tip;
        updatingCombos = false;
    }

    void MainForm::OnCompilerChanged(Object^ sender, EventArgs^ e)
    {
        if (updatingCombos || cbCompiler->SelectedIndex < 0) return;
        array<CompilerKind>^ kinds = ToolchainRules::Compilers();
        int i = cbCompiler->SelectedIndex;
        String^ word = i == 0 || i > kinds->Length ? gcnew String("auto") : ToolchainRules::Word(kinds[i - 1]);
        String^ name = i == 0 || i > kinds->Length ? gcnew String("automatic (by language)") : ToolchainRules::Name(kinds[i - 1]);
        GrideProject^ p = workspace != nullptr ? ContextProject() : nullptr;
        if (p == nullptr)
        {
            if (workspace != nullptr) return;
            loneCompiler = word;
            EditorDocument^ d = docs->Active;
            SetStatus("Compiler: " + name + (d != nullptr ? " for " + Path::GetFileName(d->FilePath) : String::Empty) + ", built alone - this session only");
        }
        else
        {
            if (p->IsCcs || p->IsCcs3) { compilerBoxShown = nullptr; RefreshCompilerBox(); return; }
            // as Project > Properties > Compiler writes it: a word already meaning the compiler chosen is kept as written
            if (ToolchainRules::FromWord(p->Toolchain) != ToolchainRules::FromWord(word))
            {
                p->Toolchain = word;
                // a .pro at once; an imported project's in the workspace's entry, never in Visual Studio's files
                if (p->IsImported) { p->IsDirty = false; workspace->IsDirty = true; KeepImportedState(p); }
                else
                {
                    p->IsDirty = true;
                    try { p->Save(); }
                    catch (Exception^ ex) { output->Append("Tools", "Could not save " + p->FilePath + ": " + ex->Message); bottomArea->ShowPane(output); }
                }
            }
            String^ said = "Compiler of " + p->Name + ": " + name;
            List<String^>^ kept = gcnew List<String^>();
            for each (KeyValuePair<String^, String^> kv in p->FolderToolchains)
            {
                CompilerKind own = ToolchainRules::FromWord(kv.Value);
                if (own != CompilerKind::Auto && own != ToolchainRules::FromWord(word)) kept->Add(kv.Key + " keeps " + ToolchainRules::Name(own));
            }
            if (kept->Count > 0) said += " - " + String::Join(", ", kept) + " (Project > Properties > Compiler per folder)";
            SetStatus(said);
        }
        compilerBoxShown = nullptr;
        RefreshCompilerBox();
        UpdateStatus();
    }

    // =========================================================================
    //  CanExecute / IsChecked tests
    // =========================================================================
    bool MainForm::HasWorkspace() { return workspace != nullptr; }
    bool MainForm::HasDocument() { return docs->Active != nullptr; }
    bool MainForm::HasProject() { return ContextProject() != nullptr; }
    // a CCS project's files are added and taken out in GRIDE, kept beside the project in .gride\edits.json (CcsEdits.h)
    bool MainForm::HasWritableProject() { GrideProject^ p = ContextProject(); return p != nullptr && (!p->IsReadOnly || p->TakesCcsEdits); }
    bool MainForm::HasEntryPoint() { return explorer->SelectedEntry != nullptr || explorer->EntryOf(ContextProject()) != nullptr; }
    bool MainForm::HasSelectedFile() { return explorer->SelectedFile != nullptr; }
    bool MainForm::CanBuild() { Workspace^ w = BuildSpace(); return w != nullptr && w->Projects->Count > 0 && !engine->IsBuilding && !IsDebugging() && !runner->IsRunning && !ProgramRunner::IsVerifying; }
    bool MainForm::CanBatch() { return workspace != nullptr && CanBuild(); }     // a lone file has no batch
    bool MainForm::CanEmulate() { return CanBuild() && ToolchainRules::IsEmulated(CurrentTarget()); }
    bool MainForm::IsBuilding() { return engine->IsBuilding || runner->IsRunning || ProgramRunner::IsVerifying; }
    bool MainForm::IsRunning() { return runner->IsRunning || ProgramRunner::IsVerifying; }
    // no engine before the first session (WP3.2, D20): not debugging, not stopped
    bool MainForm::IsDebugging() { return debugger != nullptr && debugger->IsActive; }
    bool MainForm::IsInBreak() { return debugger != nullptr && debugger->State == DebugState::Break; }
    bool MainForm::CanStartDebug() { return IsInBreak() || CanBuild(); }
    bool MainForm::IsLineNumbers() { return settings->Env->LineNumbers; }
    bool MainForm::IsWhitespace() { return settings->Env->ShowWhitespace; }
    bool MainForm::IsStatusBar() { return status->Visible; }
    bool MainForm::IsSplit() { CodeEditor^ e = ActiveEditor(); return e != nullptr && e->IsSplit; }
    bool MainForm::IsFullScreen() { return fullScreen; }
    bool MainForm::IsSelectedExcluded()
    {
        String^ f = explorer->SelectedFile;
        GrideProject^ p = explorer->SelectedProject;
        return f != nullptr && p != nullptr && p->IsExcludedIn(f, p->TakesCcsEdits ? CurrentConfig() : nullptr);
    }
    String^ MainForm::CurrentTheme() { return settings->Env->Theme; }
    NodeInfo^ MainForm::SelectedReference()
    {
        NodeInfo^ n = workspace == nullptr ? nullptr : explorer->Selected;
        return n != nullptr && n->Kind == NodeKind::Reference && n->Project != nullptr ? n : nullptr;
    }
    bool MainForm::HasSelectedReference() { return SelectedReference() != nullptr; }
    bool MainForm::HasReferencedProject() { NodeInfo^ n = SelectedReference(); return n != nullptr && n->Used != nullptr; }
    // Link / Build Order Only: a reference of a .pro to a library; a program is build order only whatever is said, and a
    // project Black does not write (CCS, Visual Studio) orders its builds by name alone
    bool MainForm::CanLinkReference()
    {
        NodeInfo^ n = SelectedReference();
        if (n == nullptr || !ProjectGraph::TakesReferences(n->Project)) return false;
        if (n->Used == nullptr) return n->Reference != nullptr;
        return ProjectGraph::Referable(n->Used) && ProjectGraph::IsLibrary(n->Used, CurrentConfig());
    }
    bool MainForm::IsReferenceLinked() { NodeInfo^ n = SelectedReference(); return n != nullptr && n->Reference != nullptr && n->Reference->Link; }
    bool MainForm::IsReferenceOrderOnly() { NodeInfo^ n = SelectedReference(); return n != nullptr && (n->Reference == nullptr || !n->Reference->Link); }
    // a .pro Black writes takes prebuilt libraries
    bool MainForm::CanAddPrebuilt() { GrideProject^ p = ContextProject(); return p != nullptr && ProjectGraph::TakesReferences(p); }
    bool MainForm::HasSelectedPrebuilt()
    {
        NodeInfo^ n = workspace == nullptr ? nullptr : explorer->Selected;
        return n != nullptr && n->Kind == NodeKind::Prebuilt && n->Prebuilt != nullptr && ProjectGraph::TakesReferences(n->Project);
    }
    bool MainForm::HasSelectedMissing() { NodeInfo^ n = workspace == nullptr ? nullptr : explorer->Selected; return n != nullptr && n->Kind == NodeKind::MissingProject; }
}}
