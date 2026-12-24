// =============================================================================
//  MainForm.Build.cpp - Build, Debug and Tools menus
// =============================================================================
#include "../pch.h"
#include "MainForm.h"

namespace Gride { namespace UI {

    using namespace System::Diagnostics;

    String^ MainForm::CurrentConfig()
    {
        String^ c = safe_cast<String^>(cbConfig->SelectedItem);
        if (c == nullptr) return "Debug";
        return c;
    }

    Target MainForm::CurrentTarget()
    {
        return (Target)Math::Max(0, cbTarget->SelectedIndex);
    }

    // =========================================================================
    //  Build
    // =========================================================================
    bool MainForm::StartBuild(BuildAction action, List<GrideProject^>^ projects, String^ singleFile) { return StartBuild(action, projects, singleFile, nullptr); }

    // the projects in the graph's order (Workspace::BuildOrder, BuildOrderFor); the engine skips a project whose
    // reference failed and plans each knowing what this run builds before it (the workspace design's 4.3)
    bool MainForm::StartBuild(BuildAction action, List<GrideProject^>^ projects, String^ singleFile, GrideProject^ rebuildOnly)
    {
        Workspace^ space = BuildSpace();
        if (space == nullptr || engine->IsBuilding) return false;
        if (settings->Env->SaveBeforeBuild) { docs->SaveAll(); SaveWorkspace(); }
        // the block plans from the .pro on disk: what Project > Properties changed must be in the file by now
        if (workspace != nullptr) workspace->SaveProjects();

        BuildRequest^ r = gcnew BuildRequest();
        r->Projects = projects;
        r->Config = CurrentConfig();
        r->TargetKind = CurrentTarget();
        r->Action = action;
        r->SingleFile = singleFile;
        r->WorkspaceDir = space->Directory;
        r->Space = space;
        r->RebuildOnly = rebuildOnly;

        output->Clear("Build");
        output->ShowSource("Build");
        errorList->Clear();
        bottomArea->ShowPane(output);
        SetStatus("Build started...");
        if (engine->StartAsync(r)) return true;
        SetStatus("A build is already running");
        return false;
    }

    void MainForm::BuildWorkspace()   { Workspace^ w = BuildSpace(); if (w != nullptr) StartBuild(BuildAction::Build, w->BuildOrder(), nullptr); }
    void MainForm::RebuildWorkspace() { Workspace^ w = BuildSpace(); if (w != nullptr) StartBuild(BuildAction::Rebuild, w->BuildOrder(), nullptr); }
    void MainForm::CleanWorkspace()   { Workspace^ w = BuildSpace(); if (w != nullptr) StartBuild(BuildAction::Clean, w->BuildOrder(), nullptr); }

    void MainForm::BuildProject()
    {
        GrideProject^ p = BuildContextProject();
        if (p != nullptr) StartBuild(BuildAction::Build, BuildSpace()->BuildOrderFor(p), nullptr);
    }
    // Rebuild Project (4.3): what the project references is built - brought up to date - and the project itself is
    // rebuilt from nothing
    void MainForm::RebuildProject()
    {
        GrideProject^ p = BuildContextProject();
        if (p == nullptr) return;
        StartBuild(BuildAction::Rebuild, BuildSpace()->BuildOrderFor(p), nullptr, p);
    }
    void MainForm::CleanProject()
    {
        GrideProject^ p = BuildContextProject();
        List<GrideProject^>^ one = gcnew List<GrideProject^>();
        if (p == nullptr) return;
        one->Add(p);
        StartBuild(BuildAction::Clean, one, nullptr);
    }

    // Build > Dry Run: the build of the project (and of what it depends on, first) as a script in the Output pane -
    // "DRY RUN ONLY", then every command a full build would run, compile, assemble and link, each written whole.
    // Nothing is run and nothing is written; the Error List and the last build's log are left as they are.
    void MainForm::DryRun()
    {
        GrideProject^ p = BuildContextProject();
        Workspace^ space = BuildSpace();
        if (p == nullptr || space == nullptr || engine->IsBuilding) return;
        StartDryRun(space->BuildOrderFor(p));
    }

    // Build > Dry Run Workspace: the same for every project of the workspace - of a CCS workspace, of a Visual
    // Studio solution - in the order a build of it takes them
    void MainForm::DryRunWorkspace()
    {
        Workspace^ space = BuildSpace();
        if (space == nullptr || engine->IsBuilding) return;
        StartDryRun(space->BuildOrder());
    }

    // The dry run goes the way a build goes - the engine's thread, the Output pane - with the request marked: no
    // tool is started, nothing is cleaned or written, the Error List is not touched and nothing follows it.
    void MainForm::StartDryRun(List<GrideProject^>^ projects)
    {
        Workspace^ space = BuildSpace();
        if (space == nullptr || projects == nullptr || projects->Count == 0) return;
        if (workspace != nullptr) workspace->SaveProjects();      // the block reads the .pro: what Properties changed must be in it
        BuildRequest^ r = gcnew BuildRequest();
        r->Projects = projects;
        r->Config = CurrentConfig();
        r->TargetKind = CurrentTarget();
        r->Action = BuildAction::Build;
        r->WorkspaceDir = space->Directory;
        r->Space = space;
        r->DryRun = true;
        afterBuild = AfterBuild::Nothing;
        output->Clear("Build");
        output->ShowSource("Build");
        bottomArea->ShowPane(output);
        SetStatus("Dry run...");
        if (!engine->StartAsync(r)) SetStatus("A build is running");
    }

    // Build > Show Build Log: the log of the project's last build for the configuration and target chosen, as the
    // block kept it - every step, its whole command line, all its tool wrote - opened as a document
    void MainForm::ShowBuildLog()
    {
        GrideProject^ p = BuildContextProject();
        Workspace^ space = BuildSpace();
        if (p == nullptr || space == nullptr) return;
        String^ file = engine->LogFileOf(p, CurrentConfig(), CurrentTarget(), space->Directory);
        if (file == nullptr || !File::Exists(file))
        {
            MessageBox::Show(this, file == nullptr ? "The build log is kept for GRIDE projects (.pro) that compile.dll plans; this project has none."
                                                   : "No build of " + p->Name + " for " + CurrentConfig() + " | " + TargetInfo::Name(CurrentTarget()) + " has left a log yet:\n" + file,
                             "Build Log", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        OpenDocument(file, 0);
    }

    // **Build > Show Map File** (2026-12-04; the user's "Could we have provision to generate a map file of a tms6747
    // project"): every link for the C6747 leaves <program>.map beside the .out - lnk6x --map, asked for by
    // toolchain.json - with the memory and what is used of it, each section with what every object gave it, and every
    // global symbol with its address. This opens it.
    void MainForm::ShowMapFile()
    {
        GrideProject^ p = BuildContextProject();
        if (p == nullptr) return;
        if (!ToolchainRules::IsEmulated(CurrentTarget()))
        { MessageBox::Show(this, "A map file is written for a TMS320C6747 program, by its linker lnk6x - choose that target.", "Map File", MessageBoxButtons::OK, MessageBoxIcon::Information); return; }
        String^ map = Path::ChangeExtension(BuildEngine::ProgramPath(p, p->ConfigurationFor(CurrentConfig(), CurrentTarget())), ".map");
        if (!File::Exists(map))
        { MessageBox::Show(this, "No link of " + p->Name + " for " + CurrentConfig() + " has left a map yet - build the project:\n" + map, "Map File", MessageBoxButtons::OK, MessageBoxIcon::Information); return; }
        OpenDocument(map, 0);
    }

    void MainForm::CompileFile()
    {
        String^ file = explorer->SelectedFile;
        EditorDocument^ d = docs->Active;
        if (file == nullptr && d != nullptr && !d->IsUntitled) file = d->FilePath;
        if (file == nullptr) return;
        Workspace^ w = BuildSpace();
        GrideProject^ p = w == nullptr ? nullptr : w->FindProjectForFile(file);
        if (p == nullptr) { MessageBox::Show(this, "This file is not part of any project in the workspace.", "Compile"); return; }
        List<GrideProject^>^ one = gcnew List<GrideProject^>();
        one->Add(p);
        StartBuild(BuildAction::CompileFile, one, file);
    }

    // **Build > Preprocess File** (2026-12-04; the user's "add a feature to generate a preprocessed file of some .cpp file",
    // with CCS 7.4's --preproc_only for reference): the file as the compiler read it after its #includes and macros,
    // written as <name>.pp in the objects' folder and opened. It is a Compile of the one file with
    // GRIDE_PREPROCESS_DIR set for the compiler, which writes the text and compiles on - so the options, the include
    // folders and the defines are the project's own, whichever planner made the command.
    void MainForm::PreprocessFile()
    {
        String^ file = explorer->SelectedFile;
        EditorDocument^ d = docs->Active;
        if (file == nullptr && d != nullptr && !d->IsUntitled) file = d->FilePath;
        if (file == nullptr) return;
        String^ ext = Path::GetExtension(file)->ToLowerInvariant();
        if (ext != ".c" && ext != ".cpp" && ext != ".cc" && ext != ".cxx" && ext != ".c++")
        { MessageBox::Show(this, "Preprocess File is for a C or a C++ source: " + Path::GetFileName(file) + " is neither.", "Preprocess File"); return; }
        Workspace^ w = BuildSpace();
        GrideProject^ p = w == nullptr ? nullptr : w->FindProjectForFile(file);
        if (p == nullptr) { MessageBox::Show(this, "This file is not part of any project in the workspace.", "Preprocess File"); return; }
        String^ dir = p->ToAbsolute(p->ConfigurationFor(CurrentConfig(), CurrentTarget())->ObjDir);
        try
        {
            Directory::CreateDirectory(dir);
            preprocessOpen = Path::Combine(dir, Path::GetFileNameWithoutExtension(file) + ".pp");
            if (File::Exists(preprocessOpen)) File::Delete(preprocessOpen);
        }
        catch (Exception^ e) { preprocessOpen = nullptr; MessageBox::Show(this, "The preprocessed file cannot be written in " + dir + ": " + e->Message, "Preprocess File"); return; }
        Environment::SetEnvironmentVariable("GRIDE_PREPROCESS_DIR", dir);
        List<GrideProject^>^ one = gcnew List<GrideProject^>();
        one->Add(p);
        StartBuild(BuildAction::CompileFile, one, file);
    }

    void MainForm::AssembleOnly()
    {
        GrideProject^ p = BuildContextProject();
        if (p == nullptr) return;
        List<GrideProject^>^ one = gcnew List<GrideProject^>();
        one->Add(p);
        StartBuild(BuildAction::AssembleOnly, one, nullptr);
    }

    void MainForm::LinkOnly()
    {
        GrideProject^ p = BuildContextProject();
        if (p == nullptr) return;
        List<GrideProject^>^ one = gcnew List<GrideProject^>();
        one->Add(p);
        StartBuild(BuildAction::LinkOnly, one, nullptr);
    }

    // runs the checked project|config|target combinations one after another
    void MainForm::BatchBuild()
    {
        BatchBuildDialog^ dlg = gcnew BatchBuildDialog(workspace);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        if (settings->Env->SaveBeforeBuild) { docs->SaveAll(); SaveWorkspace(); }
        List<BuildRequest^>^ requests = gcnew List<BuildRequest^>();
        for each (BatchItem^ item in dlg->Selected)
        {
            BuildRequest^ r = gcnew BuildRequest();
            r->Projects->Add(item->Project);
            r->Config = item->Config;
            r->TargetKind = item->TargetKind;
            r->Action = dlg->Action;
            r->WorkspaceDir = workspace->Directory;
            r->Space = workspace;
            requests->Add(r);
        }
        output->Clear("Build");
        output->ShowSource("Build");
        errorList->Clear();
        bottomArea->ShowPane(output);
        SetStatus("Batch build started...");
        engine->StartBatchAsync(requests);
    }

    void MainForm::ConfigurationManager()
    {
        ConfigurationManagerDialog^ dlg = gcnew ConfigurationManagerDialog(workspace);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        UpdateCombos();
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::CancelBuild()
    {
        // White's Build > Stop ends a running program the same way, and everything it started
        if (runner->IsRunning || ProgramRunner::IsVerifying) { StopProgram(); return; }
        engine->Cancel();
        afterBuild = AfterBuild::Nothing;
        SetStatus("Cancelling build...");
    }

    // ---- engine events arrive on the worker thread: marshal to the UI ------------
    // (BeginInvoke throws once the window handle is gone, e.g. while closing)
    void MainForm::OnEngineOutput(String^ line)
    {
        if (IsDisposed || !IsHandleCreated) return;
        try { BeginInvoke(gcnew Action<String^>(this, &MainForm::AppendBuildOutput), line); }
        catch (InvalidOperationException^) { }
    }
    void MainForm::OnEngineMessage(BuildMessage^ m)
    {
        if (IsDisposed || !IsHandleCreated) return;
        try { BeginInvoke(gcnew Action<BuildMessage^>(this, &MainForm::AddBuildMessage), m); }
        catch (InvalidOperationException^) { }
    }
    void MainForm::OnEngineFinished(BuildSummary^ s)
    {
        if (IsDisposed || !IsHandleCreated) return;
        try { BeginInvoke(gcnew Action<BuildSummary^>(this, &MainForm::BuildFinishedUI), s); }
        catch (InvalidOperationException^) { }
    }

    // the native-tools question, asked from the build thread and answered on the window's
    bool MainForm::OnEngineQuestion(String^ question)
    {
        if (IsDisposed || !IsHandleCreated) return false;
        try { return safe_cast<bool>(Invoke(gcnew Func<String^, bool>(this, &MainForm::AskYesNo), question)); }
        catch (Exception^) { return false; }
    }
    bool MainForm::AskYesNo(String^ question)
    {
        return MessageBox::Show(this, question, "GRIDE", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == WF::DialogResult::Yes;
    }

    void MainForm::AppendBuildOutput(String^ line) { output->Append("Build", line); }
    void MainForm::AddBuildMessage(BuildMessage^ m) { errorList->Add(m); }

    void MainForm::BuildFinishedUI(BuildSummary^ s)
    {
        if (s->DryRun) { SetStatus("Dry run only - nothing was built"); afterBuild = AfterBuild::Nothing; return; }
        if (s->Cancelled) SetStatus("Build cancelled");
        else if (s->Ok) SetStatus(String::Format("Build succeeded  ({0} warning(s))", s->Warnings));
        else SetStatus(String::Format("Build failed  ({0} error(s), {1} warning(s))", s->Errors, s->Warnings));
        if (s->Errors > 0) bottomArea->ShowPane(errorList);
        if (preprocessOpen != nullptr)
        {
            // Preprocess File: the text is written before the compile reads it, so it is there after an error too
            String^ pp = preprocessOpen;
            preprocessOpen = nullptr;
            Environment::SetEnvironmentVariable("GRIDE_PREPROCESS_DIR", nullptr);
            if (File::Exists(pp)) { OnNavigateTo(pp, 1, 1); SetStatus("Preprocessed: " + pp); }
            else output->Append("Build", "no preprocessed file was written: " + pp + " - the compiler of this file does not write one (c90 and cpp11 do)");
        }
        for each (EditorDocument^ d in docs->Documents) d->ChangedOnDisk();   // swallow timestamp changes made by tools
        // the caret goes to the first error, opening the file when nothing has - never the assembly a
        // compiler generated (a .s or .asm no project lists): the Error List still names it
        if (!s->Ok && !s->Cancelled && settings->Env->JumpToFirstError)
        {
            BuildMessage^ first = s->FirstError != nullptr ? s->FirstError : errorList->FirstError();
            Workspace^ owner = workspace != nullptr ? workspace : lone;
            String^ ext = first == nullptr ? String::Empty : Path::GetExtension(first->File)->ToLowerInvariant();
            bool generated = (ext == ".s" || ext == ".asm") && (owner == nullptr || owner->FindProjectForFile(first->File) == nullptr);
            if (first != nullptr && File::Exists(first->File) && !generated) OnNavigateTo(first->File, first->Line, first->Column);
        }

        AfterBuild next = afterBuild;
        afterBuild = AfterBuild::Nothing;
        if (!s->Ok) return;
        Workspace^ w = workspace != nullptr ? workspace : lone;
        if (w == nullptr || w->StartupProject == nullptr) return;   // closed during the build
        if (next == AfterBuild::Debug || next == AfterBuild::DebugAtEntry)
        {
            GrideProject^ p = w->StartupProject;
            LaunchDebugger(BuildEngine::ProgramPath(p, p->ConfigurationFor(CurrentConfig(), CurrentTarget())), next == AfterBuild::DebugAtEntry);
        }
        else if (next == AfterBuild::Run || next == AfterBuild::Emulate || next == AfterBuild::Verify) RunChosen(next);
    }

    // =========================================================================
    //  Debug
    // =========================================================================
    // **A CCS library has nothing to run** (2026-12-17): Run, Emulate, Verify and Debug are turned away before anything
    // is built, in the words the three outlooks share
    // **A library as the active project** (1.10.47, 4.3): Build builds it; Run, Debug, Emulate and Verify say
    // "fir is a library: nothing to run - make a program the active project"
    bool MainForm::RefusedAsLibrary(GrideProject^ p)
    {
        if (p == nullptr) return false;
        String^ lib = p->CcsLibraryName(CurrentConfig());
        if (lib == nullptr && !ProjectGraph::IsLibrary(p, CurrentConfig())) return false;
        String^ why = lib != nullptr ? p->Name + " is a library (" + lib + "): nothing to run - link it into a program"
                                     : p->Name + " is a library: nothing to run - make a program the active project";
        output->Clear("Build"); output->ShowSource("Build"); bottomArea->ShowPane(output);
        output->Append("Build", why);
        SetStatus(why);
        return true;
    }

    void MainForm::DebugStart()
    {
        if (IsInBreak()) { debugger->Continue(); return; }
        Workspace^ w = BuildSpace();
        if (w == nullptr || w->StartupProject == nullptr) return;
        if (RefusedAsLibrary(w->StartupProject)) return;
        afterBuild = AfterBuild::Debug;
        if (!StartBuild(BuildAction::Build, w->BuildOrderFor(w->StartupProject), nullptr))
            afterBuild = AfterBuild::Nothing;
    }

    void MainForm::DebugStartNoDebug()
    {
        Workspace^ w = BuildSpace();
        if (w == nullptr || w->StartupProject == nullptr) return;
        if (RefusedAsLibrary(w->StartupProject)) return;
        // a Run of a cross target is turned away before anything is built
        if (!ToolchainRules::RunsHere(CompilerKind::C90, CurrentTarget()))
        {
            output->Clear("Build"); output->ShowSource("Build"); bottomArea->ShowPane(output);
            output->Append("Build", ToolchainRules::WhyNotRun(CompilerKind::C90, CurrentTarget()));
            SetStatus(ToolchainRules::WhyNotRun(CompilerKind::C90, CurrentTarget()));
            return;
        }
        afterBuild = AfterBuild::Run;
        if (!StartBuild(BuildAction::Build, w->BuildOrderFor(w->StartupProject), nullptr))
            afterBuild = AfterBuild::Nothing;
    }

    // White's Build > Emulate on vm6747 and Build > Verify: the same build a Run makes, with what runs the program changed
    void MainForm::DebugEmulate()
    {
        Workspace^ w = BuildSpace();
        if (w == nullptr || w->StartupProject == nullptr) return;
        if (RefusedAsLibrary(w->StartupProject)) return;
        if (!ToolchainRules::IsEmulated(CurrentTarget())) { SetStatus("Emulate on vm6747 is for tms6747 - choose it under Target"); return; }
        afterBuild = AfterBuild::Emulate;
        if (!StartBuild(BuildAction::Build, w->BuildOrderFor(w->StartupProject), nullptr))
            afterBuild = AfterBuild::Nothing;
    }

    void MainForm::DebugVerify()
    {
        Workspace^ w = BuildSpace();
        if (w == nullptr || w->StartupProject == nullptr) return;
        if (RefusedAsLibrary(w->StartupProject)) return;
        if (!ToolchainRules::IsEmulated(CurrentTarget())) { SetStatus("Verify is for tms6747 - choose it under Target"); return; }
        afterBuild = AfterBuild::Verify;
        if (!StartBuild(BuildAction::Build, w->BuildOrderFor(w->StartupProject), nullptr))
            afterBuild = AfterBuild::Nothing;
    }

    void MainForm::StopProgram()
    {
        // a Verify runs its two programs on a thread of its own, outside the runner: Stop Program ends it too
        if (ProgramRunner::IsVerifying) { SetStatus("Stopping Verify..."); ProgramRunner::StopVerify(); return; }
        if (!runner->IsRunning) return;
        SetStatus("Stopping the program...");
        runner->Stop();
    }

    // the running program's lines, and its end, land in the Output pane on the window's thread
    void MainForm::OnRunOutput(String^ line)
    {
        if (IsDisposed || !IsHandleCreated) return;
        try { BeginInvoke(gcnew Action<String^>(this, &MainForm::AppendBuildOutput), line); }
        catch (InvalidOperationException^) { }
    }

    void MainForm::OnRunExited(int status, bool stopped)
    {
        if (IsDisposed || !IsHandleCreated) return;
        try { BeginInvoke(gcnew Action<Object^, Object^>(this, &MainForm::RunExitedUI), status, stopped); }
        catch (InvalidOperationException^) { }
    }

    void MainForm::RunExitedUI(Object^ status, Object^ stopped)
    {
        int code = safe_cast<int>(status);
        bool wasStopped = safe_cast<bool>(stopped);
        output->InputEnabled = false;
        output->Append("Build", String::Empty);
        output->Append("Build", wasStopped ? "[stopped]" : String::Format("[program returned {0}]", code));
        SetStatus(wasStopped ? "The program was stopped" : String::Format("The program returned {0}", code));
    }

    // a line typed below the output: for the program being debugged when its debugger hands input over,
    // else for the program running in the pane
    void MainForm::OnOutputInput(String^ line)
    {
        if (IsDebugging() && debugger->TakesInput)
        {
            programLineLast = false;
            if (!debugger->SendInput(line)) SetStatus("The program being debugged could not be given that line");
            return;
        }
        if (!runner->Write(line)) SetStatus("No program is running to read that");
    }

    void MainForm::DebugStop()        { if (debugger != nullptr) debugger->Stop(); }
    void MainForm::DebugBreakAll()    { if (debugger != nullptr) debugger->BreakAll(); }
    void MainForm::DebugStepInto()    { if (IsInBreak()) debugger->StepInto(); else DebugStartAtEntry(); }
    void MainForm::DebugStepOver()    { if (IsInBreak()) debugger->StepOver(); else DebugStartAtEntry(); }
    void MainForm::DebugStepOut()     { if (IsInBreak()) debugger->StepOut(); }

    // F11 or F10 with nothing debugged: the build, then the program started and stopped at main's first line
    void MainForm::DebugStartAtEntry()
    {
        if (IsDebugging()) return;      // running: a step waits for the next stop
        Workspace^ w = BuildSpace();
        if (w == nullptr || w->StartupProject == nullptr) return;
        if (RefusedAsLibrary(w->StartupProject)) return;
        afterBuild = AfterBuild::DebugAtEntry;
        if (!StartBuild(BuildAction::Build, w->BuildOrderFor(w->StartupProject), nullptr))
            afterBuild = AfterBuild::Nothing;
    }

    void MainForm::DebugRestart()
    {
        if (debugger != nullptr) debugger->Stop();
        GrideProject^ p = nullptr;
        if (workspace != nullptr) p = workspace->StartupProject;
        else if (lone != nullptr) p = lone->StartupProject;
        if (p != nullptr) LaunchDebugger(BuildEngine::ProgramPath(p, p->ConfigurationFor(CurrentConfig(), CurrentTarget())));
    }

    void MainForm::DebugRunToCursor()
    {
        EditorDocument^ d = docs->Active;
        if (d != nullptr && !d->IsUntitled && IsInBreak()) debugger->RunToCursor(d->FilePath, d->Editor->CurrentLine);
    }

    void MainForm::DebugToggleBreakpoint()
    {
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr) ed->ToggleBreakpoint(0);
    }

    // White's Ctrl-Up / Ctrl-Down: the frame looked at - its variables in Locals, the editor on its line,
    // "the variables are main's, at f.c:11" in the status bar; the top frame is the stop again
    void MainForm::DebugUpStack() { if (IsInBreak()) LookAtFrame(debugger->CurrentFrame + 1); }
    void MainForm::DebugDownStack() { if (IsInBreak()) LookAtFrame(debugger->CurrentFrame - 1); }
    void MainForm::OnFrameChosen(int index) { LookAtFrame(index); }

    void MainForm::LookAtFrame(int index)
    {
        if (!IsInBreak()) return;
        if (index < 0) { SetStatus("at the stop"); return; }
        List<DebugFrame^>^ frames = debugger->CallStack();
        if (index >= frames->Count) { SetStatus(frames->Count <= 1 ? "nothing called this" : "the stack ends here"); return; }
        if (index == debugger->CurrentFrame && index == 0) { SetStatus("at the stop"); return; }
        if (!debugger->SelectFrame(index))
        {
            String^ why = debugger->WhyNoStackWalk();
            SetStatus(why->Length > 0 ? why : debugger->Name + " cannot look at another frame");
            return;
        }
        DebugFrame^ f = frames[index];
        if (!String::IsNullOrEmpty(f->File) && f->Line > 0)
        {
            EditorDocument^ d = OpenDocument(f->File, 0);
            if (d != nullptr) d->Editor->GoToLine(f->Line);
        }
        RefreshDebugPanes();
        SetStatus(index == 0 ? "back at the stop" : DebugTranscript::LookingAt(f));
    }

    // White's Watch expression... and the setting of a variable: the panes' own input lines
    void MainForm::DebugAddWatch()
    {
        bottomArea->ShowPane(watch);
        watch->FocusAdd();
    }

    void MainForm::DebugSetVariable()
    {
        bottomArea->ShowPane(locals);
        locals->FocusSet();
    }

    void MainForm::OnVariableSet(String^ name, String^ value)
    {
        if (!IsInBreak()) return;
        String^ said;
        if (!debugger->SetVariable(name, value, said))
        {
            output->Append("Debug", "cannot set " + name + ": " + said);
            programLineLast = false;
            SetStatus("cannot set " + name + " - " + said);
        }
        else SetStatus(name + " = " + value);
        RefreshDebugPanes();
    }

    void MainForm::DebugDeleteAllBreakpoints()
    {
        for each (SortedSet<int>^ s in BreakpointMap()->Values) s->Clear();
        for each (EditorDocument^ d in docs->Documents) d->Editor->RefreshGutter();
        RefreshBreakpointsPane();
        if (workspace != nullptr) workspace->IsDirty = true;
    }

    // Debug > Connect to VM6747...: what a C6747 session runs on and how it is started - there is no board to connect to, the
    // two machines are programs beside GRIDE (WP3.2, the full-scale audit's D20: it printed the simulated debugger's name
    // and a note to GRIDE's developer)
    void MainForm::DebugConnect()
    {
        ToolchainSettings^ tc = settings->Toolchain(Target::C6747);
        String^ vm = tc->ResolveFor("emulator", tc->Emulator);
        String^ sim = tc->ResolveFor("simulator", tc->Simulator);
        bool vmHere = !String::IsNullOrEmpty(vm) && File::Exists(vm);
        bool simHere = !String::IsNullOrEmpty(sim) && File::Exists(sim);
        StringBuilder^ sb = gcnew StringBuilder();
        sb->AppendLine("TMS320C6747 debugging");
        sb->AppendLine("=====================");
        sb->AppendLine();
        sb->AppendLine("A C6747 program is debugged on this computer, on one of two machines beside GRIDE;");
        sb->AppendLine("there is no board or probe to connect to. F5 builds the program and starts the session.");
        sb->AppendLine();
        sb->AppendLine("Simulator : " + (String::IsNullOrEmpty(sim) ? "(none named)" : sim) + (simHere ? "  (found)" : "  (not found)"));
        sb->AppendLine("            runs the linked .out (sim6747 --run --debug), stopping on its line table");
        sb->AppendLine("Emulator  : " + (String::IsNullOrEmpty(vm) ? "(none named)" : vm) + (vmHere ? "  (found)" : "  (not found)"));
        sb->AppendLine("            runs the compiler's assembly (vm6747 --debug) when the setting asks for it, or the");
        sb->AppendLine("            build left no current .out with lines");
        sb->AppendLine();
        sb->AppendLine("Setting   : " + settings->Env->EffectiveC6747Debugger() + "  (Tools > Options, TMS320C6747 debugger; auto takes the");
        sb->AppendLine("            simulator when the build's .out is current and carries its lines, else the emulator)");
        sb->AppendLine("Next F5   : " + NextC6747Machine());
        sb->AppendLine();
        sb->AppendLine("Run cmd   : " + tc->RunCmd);
        sb->AppendLine("Emulate   : " + tc->EmulateCmd);
        sb->AppendLine("Debug cmd : " + tc->DebugCmd);
        sb->AppendLine();
        sb->AppendLine("Session   : " + (IsDebugging() ? debugger->Name : "none running - F5 starts one, F10 or F11 stops at main"));
        TextDialog^ dlg = gcnew TextDialog("Connect to VM6747", sb->ToString());
        dlg->ShowDialog(this);
    }

    // the C6747 machine F5 would start a session on (C6747Session::Backend), found again at most every two seconds: the
    // Start button asks on every idle tick, and finding the simulator may search the PATH
    String^ MainForm::NextC6747Machine()
    {
        if (nextC6747Machine != nullptr && (DateTime::UtcNow - nextC6747MachineAt).TotalSeconds < 2) return nextC6747Machine;
        String^ found = "vm6747";
        try
        {
            ToolchainSettings^ tc = settings->Toolchain(Target::C6747);
            ToolchainDefinitions^ defs = ToolchainDefinitions::Current;
            ToolDefinition^ simDef = defs->ToolFor(Target::C6747, "simulator");
            ToolDefinition^ vmDef = defs->ToolFor(Target::C6747, "emulator");
            String^ sim = tc->ResolveFor("simulator", tc->Simulator);
            bool simHere = simDef != nullptr && !String::IsNullOrEmpty(sim) && File::Exists(sim);
            found = C6747Session::Backend(settings->Env->EffectiveC6747Debugger(), simHere,
                                          simDef == nullptr ? nullptr : simDef->Name, vmDef == nullptr ? nullptr : vmDef->Name);
        }
        catch (Exception^) { }
        nextC6747Machine = found;
        nextC6747MachineAt = DateTime::UtcNow;
        return found;
    }

    void MainForm::DebugLoadProgram()
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Load Program";
        dlg->Filter = "Programs (*.out;*.exe;*.elf)|*.out;*.exe;*.elf|All files (*.*)|*.*";
        if (dlg->ShowDialog(this) == WF::DialogResult::OK) LaunchDebugger(dlg->FileName);
    }

    // searches the project sources for main() - C's and C++'s, and Shalimar's "fun <> = main("
    bool MainForm::FindEntryPoint(GrideProject^ p, String^% file, int% line)
    {
        String^ f; int l;
        if (DebuggerChoice::EntryOf(p, f, l)) { file = f; line = l; return true; }
        EditorDocument^ d = docs->Active;
        if (d != nullptr && !d->IsUntitled) { file = d->FilePath; line = 1; return true; }
        return false;
    }

    // the engine the window talks to: the events of the one before are let go
    void MainForm::AttachDebugger(DebugEngine^ engine)
    {
        if (debugger != nullptr)
        {
            debugger->StateChanged -= gcnew DebugStateHandler(this, &MainForm::OnDebugState);
            debugger->Stopped -= gcnew DebugStopHandler(this, &MainForm::OnDebugStopped);
            debugger->Output -= gcnew TextLineHandler(this, &MainForm::OnDebugOutput);
            debugger->ProgramOutput -= gcnew TextLineHandler(this, &MainForm::OnDebugProgramOutput);
        }
        debugger = engine;
        debugger->StateChanged += gcnew DebugStateHandler(this, &MainForm::OnDebugState);
        debugger->Stopped += gcnew DebugStopHandler(this, &MainForm::OnDebugStopped);
        debugger->Output += gcnew TextLineHandler(this, &MainForm::OnDebugOutput);
        debugger->ProgramOutput += gcnew TextLineHandler(this, &MainForm::OnDebugProgramOutput);
    }

    // what the emulator debugs: the one assembly file of a one-file program, else the object folder of them
    String^ MainForm::AssemblyProgramFor(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc)
    {
        String^ objDir = p->ToAbsolute(cfg->ObjDir);
        try
        {
            if (Directory::Exists(objDir))
            {
                array<String^>^ asms = Directory::GetFiles(objDir, "*" + tc->AsmExt);
                if (asms->Length == 1) return asms[0];
            }
        }
        catch (Exception^) { }
        return objDir;
    }

    void MainForm::LaunchDebugger(String^ program) { LaunchDebugger(program, false); }

    // White's F8: the engine for the build (dbg_planFor), or the reason when there is none - and no session;
    // atEntry: F10 / F11 started it, so it stops at main's first line
    void MainForm::LaunchDebugger(String^ program, bool atEntry)
    {
        String^ file = nullptr;
        int line = 1;
        GrideProject^ p = nullptr;
        if (workspace != nullptr) p = workspace->StartupProject;
        else if (lone != nullptr) p = lone->StartupProject;
        if (p == nullptr)
        {
            // what debugs a program is chosen from its project's target and build: with none, nothing starts (WP3.2, D20 -
            // the simulated debugger stood in here, stepping through the text of the open file)
            String^ why = "nothing to debug: open a project or a source and build it, then F5";
            output->Clear("Debug"); output->ShowSource("Debug"); bottomArea->ShowPane(output);
            output->Append("Debug", why);
            SetStatus(why);
            return;
        }
        if (!FindEntryPoint(p, file, line))
        {
            MessageBox::Show(this, "No main() found and no file is open.", "Debug", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        output->Clear("Debug");
        output->ShowSource("Debug");
        bottomArea->ShowPane(output);
        programLineLast = false;
        Target t = CurrentTarget();
        BuildConfiguration^ cfg = p->ConfigurationFor(CurrentConfig(), t);
        ToolchainSettings^ tc = settings->Toolchain(t);
        bool shalimar = false;
        for each (String^ f in p->AllFiles()) if (settings->DetectLanguage(f, p->Lang, p->CAsCpp) == Language::Shalimar) shalimar = true;
        String^ shmrt = shalimar ? ToolchainRules::FindShalimarRuntimeDir(tc->ToolDir, ToolchainSettings::InstallationRoot, cfg->IsDebug) : nullptr;
        DebugLaunch^ launch = DebuggerChoice::For(p, cfg, tc, settings, program, AssemblyProgramFor(p, cfg, tc), shalimar, shmrt);
        if (!launch->Possible)
        {
            // No debugger for this build - a Release has no line table, or none is installed: it is said, and no
            // session starts, as in Grey and White (the review of 2026-12-02)
            output->Append("Debug", launch->WhyNot);
            SetStatus(launch->WhyNot);
            return;
        }
        DebugEngine^ engine;
        if (launch->Kind == DebuggerKind::Shalimar) engine = gcnew ShalimarSession(launch);
        else engine = gcnew ProcessDebugger(launch);
        AttachDebugger(engine);
        engine->SetSourceFiles(p->AllFiles());
        debugger->SetBreakpoints(BreakpointMap());
        debugger->SetBreakpointConditions(ConditionMap());
        // the variables' panes are put up, but Output stays in front while the program runs - its prompt and its input
        // line in sight - and Locals comes forward at the first stop (WP3.2, the full-scale audit's D19)
        bottomArea->ShowPane(watch);
        bottomArea->ShowPane(callStack);
        bottomArea->ShowPane(locals);
        bottomArea->ShowPane(output);
        localsAtFirstStop = true;
        // the program's input line below the output, when its debugger hands input over; what is typed comes
        // back as the console echoes it, among the program's lines
        if (debugger->TakesInput && !runner->IsRunning) { output->EchoInput = false; output->ShowInput(true, false); }
        debugger->StopAtEntry = atEntry;
        debugger->StepIntoRuntime = settings->Env->StepIntoRuntime;
        debugger->Start(program, CurrentTarget(), file, line);
    }

    // the program's own lines, as heard through the debugger (White's console): the rest of a line it had not
    // finished goes on that line while nothing else was written after it
    void MainForm::OnDebugProgramOutput(String^ line)
    {
        if (InvokeRequired) { BeginInvoke(gcnew Action<String^>(this, &MainForm::OnDebugProgramOutput), line); return; }
        String^ rest;
        if (DebugEngine::Continues(line, rest) && programLineLast) output->Continue("Debug", rest);
        else output->Append("Debug", rest);
        programLineLast = true;
    }

    // Ctrl+F5: run the startup program
    void MainForm::RunProgram() { RunChosen(AfterBuild::Run); }

    // the run's worker for Verify: both programs captured on a thread, the lines posted to the Output pane
    ref class VerifyJob
    {
    public:
        VerifyJob(MainForm^ form, String^ emulate, String^ simulate, String^ workDir, String^ outName, String^ missing)
        {
            this->form = form; this->emulate = emulate; this->simulate = simulate; this->workDir = workDir;
            this->outName = outName; this->missing = missing;
        }
        void Run()
        {
            int status = ProgramRunner::Verify(emulate, simulate, workDir, 65001, outName, missing, gcnew Action<String^>(this, &VerifyJob::Say));
            form->OnRunExited(status, status == 3);
        }
    private:
        MainForm^ form;
        String^ emulate; String^ simulate; String^ workDir; String^ outName; String^ missing;
        void Say(String^ line) { form->OnRunOutput(line); }
    };

    // the program of the startup project, run as White runs one: inside the Output pane with an input
    // line, "[program returned N]" at the end; on tms6747 the simulator on the .out (the emulator on
    // the assembly when the project says emulateOnly), Emulate always the emulator, Verify both
    void MainForm::RunChosen(AfterBuild how)
    {
        Workspace^ w = workspace != nullptr ? workspace : lone;
        if (w == nullptr || w->StartupProject == nullptr || runner->IsRunning) return;
        GrideProject^ p = w->StartupProject;
        Target t = CurrentTarget();
        BuildConfiguration^ cfg = p->ConfigurationFor(CurrentConfig(), t);
        String^ program = BuildEngine::ProgramPath(p, cfg);
        ToolchainSettings^ tc = settings->Toolchain(t);
        bool emulated = ToolchainRules::IsEmulated(t);
        if (!settings->Env->RunInIde && how == AfterBuild::Run && !emulated) { RunExternal(p, tc, program); return; }

        output->ShowSource("Build");
        bottomArea->ShowPane(output);
        List<String^>^ args = p->ProgramArgs;
        bool shalimar = false;
        for each (String^ f in p->AllFiles()) if (settings->DetectLanguage(f, p->Lang, p->CAsCpp) == Language::Shalimar) shalimar = true;
        String^ cmd; String^ shown;
        int codePage = tc->OutputCodePage;
        if (emulated)
        {
            if (how == AfterBuild::Run && p->EmulateOnly) how = AfterBuild::Emulate;
            String^ sim = tc->ResolveFor("simulator", tc->Simulator);
            String^ vm = tc->ResolveFor("emulator", tc->Emulator);
            String^ out = ToolchainRules::TiProgramOf(program);
            String^ asmDir = p->ToAbsolute(cfg->ObjDir);     // the assembly the build wrote, which vm6747 runs
            String^ shmrt = shalimar ? ToolchainRules::FindShalimarRuntimeDir(tc->ToolDir, ToolchainSettings::InstallationRoot, cfg->IsDebug) : nullptr;
            String^ missing = ToolchainRules::SimulationMissing(sim, out);
            if (codePage == 0) codePage = 65001;             // GRIDE's runners write UTF-8
            if (how == AfterBuild::Verify)
            {
                VerifyJob^ job = gcnew VerifyJob(this, ToolchainRules::EmulateCommand(vm, asmDir, shalimar, args, shmrt),
                                                 ToolchainRules::SimulateCommand(sim, out, args), p->ProjectDir, Path::GetFileName(out), missing);
                SetStatus("Verifying " + Path::GetFileName(out) + " on vm6747 and sim6747...");
                System::Threading::Thread^ th = gcnew System::Threading::Thread(gcnew System::Threading::ThreadStart(job, &VerifyJob::Run));
                th->IsBackground = true;
                th->Start();
                return;
            }
            if (how == AfterBuild::Emulate)
            {
                if (!File::Exists(vm))
                {
                    output->Append("Build", "no " + tc->Emulator + " - the emulator runs the assembly (looked in " + tc->LookedIn(tc->Emulator) + ")");
                    SetStatus("no emulator"); return;
                }
                cmd = ToolchainRules::EmulateCommand(vm, asmDir, shalimar, args, shmrt);
                shown = "$ " + Path::GetFileNameWithoutExtension(vm) + " " + PathUtil::MakeRelative(p->ProjectDir, asmDir);
            }
            else
            {
                if (missing->Length > 0) { output->Append("Build", missing); SetStatus(missing); return; }
                cmd = ToolchainRules::SimulateCommand(sim, out, args);
                shown = ToolchainRules::RunnerLine(true, program);
            }
        }
        else
        {
            if (String::IsNullOrEmpty(tc->RunCmd))
            {
                String^ why = ToolchainRules::WhyNotRun(CompilerKind::C90, t);
                if (why->Length == 0) why = TargetInfo::Name(t) + " programs cannot run on this Windows PC - copy " + program + " to the target";
                output->Append("Build", why); SetStatus(why); return;
            }
            if (!File::Exists(program)) { output->Append("Build", "no " + program + " - build it first"); SetStatus("nothing to run"); return; }
            cmd = ToolchainRules::LaunchCommand(program, false, args, String::Empty, nullptr);
            shown = "$ " + PathUtil::MakeRelative(p->ProjectDir, program) + (args->Count > 0 ? " " + String::Join(" ", args) : String::Empty);
        }
        output->Append("Build", shown);
        List<String^>^ env = tc->EnvironmentVars == nullptr ? gcnew List<String^>() : gcnew List<String^>(tc->EnvironmentVars);
        if (!runner->Start(cmd, p->ProjectDir, env, codePage)) { SetStatus("The program could not be started"); return; }
        output->EchoInput = true;
        output->InputEnabled = true;
        SetStatus("Running " + Path::GetFileName(program) + " - type its input below the output, Stop Program ends it");
    }

    // the way before the port, kept as an option: the program in a console window of its own
    void MainForm::RunExternal(GrideProject^ p, ToolchainSettings^ tc, String^ program)
    {
        if (String::IsNullOrEmpty(tc->RunCmd))
        {
            MessageBox::Show(this, TargetInfo::Name(tc->TargetKind) + " programs cannot run on this Windows PC.\n" +
                             "Copy " + program + " to the target, or set a Run command in\nTools > Options > Toolchains > " + tc->Name + ".",
                             "Start Without Debugging", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        MacroExpander^ mx = gcnew MacroExpander();
        mx->Set("Program", program);
        mx->Set("Simulator", tc->ResolveFor("simulator", tc->Simulator));
        mx->Set("ToolDir", tc->ToolDir);
        mx->Set("ProjectDir", p->ProjectDir);
        String^ cmd = mx->Expand(tc->RunCmd);
        output->Append("Debug", "> " + cmd);
        try
        {
            ProcessStartInfo^ si = gcnew ProcessStartInfo("cmd.exe", "/c \"" + cmd + " & echo. & pause\"");
            si->WorkingDirectory = p->ProjectDir;
            si->UseShellExecute = true;
            Process::Start(si);
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Run", MessageBoxButtons::OK, MessageBoxIcon::Error); }
    }

    // ---- debugger events (may come from another thread for real debuggers) ----------
    void MainForm::OnDebugState(DebugState s)
    {
        Object^ boxed = s;     // DebugState travels boxed through BeginInvoke
        if (InvokeRequired) BeginInvoke(gcnew Action<Object^>(this, &MainForm::DebugStateUI), boxed);
        else DebugStateUI(boxed);
    }

    void MainForm::OnDebugStopped(StopInfo^ info)
    {
        if (InvokeRequired) BeginInvoke(gcnew Action<StopInfo^>(this, &MainForm::DebugStoppedUI), info);
        else DebugStoppedUI(info);
    }

    void MainForm::OnDebugOutput(String^ line)
    {
        if (InvokeRequired) { BeginInvoke(gcnew Action<String^>(this, &MainForm::OnDebugOutput), line); return; }
        output->Append("Debug", line);
        programLineLast = false;
    }

    void MainForm::DebugStateUI(Object^ state)
    {
        DebugState s = safe_cast<DebugState>(state);
        if (s == DebugState::Running) { ClearExecutionMarkers(); SetStatus("Running..."); }
        if (s == DebugState::Idle || s == DebugState::Terminated)
        {
            if (!output->EchoInput && !runner->IsRunning) { output->ShowInput(false, false); output->EchoInput = true; }
            ClearExecutionMarkers();
            for each (DebugPaneBase^ p in debugPanes) p->ClearView();
            // the program's end, with its exit code, as the Debug pane said it; "Debugging ended" when it was stopped
            SetStatus(debugger != nullptr && debugger->EndText->Length > 0 ? debugger->EndText : "Debugging ended");
        }
        UpdateTitle();
    }

    void MainForm::DebugStoppedUI(StopInfo^ info)
    {
        ClearExecutionMarkers();
        // a crash stop (a fault where the program has no source) opens no file: the reason is in the status bar
        bool placed = !String::IsNullOrEmpty(info->File) && info->Line > 0 && File::Exists(info->File);
        EditorDocument^ d = placed ? OpenDocument(info->File, 0) : nullptr;
        if (d != nullptr) d->Editor->SetExecutionLine(info->Line, info->IsFault);
        // a new stop: what the panes saw at the last one is what a value is compared with (White's NewStop)
        watch->NewStop();
        locals->NewStop();
        // the session's first stop brings Locals forward; later stops leave the pane the user chose (WP3.2, D19)
        if (localsAtFirstStop) { localsAtFirstStop = false; bottomArea->ShowPane(locals); }
        RefreshDebugPanes();
        String^ place = Path::GetFileName(info->File) + ":" + info->Line + (info->Function->Length > 0 ? " in " + info->Function : String::Empty);
        if (info->IsFault) SetStatus(info->Fault + (placed ? " - " + place : " - where there is no source; Continue ends the program"));
        else SetStatus(place);
        Activate();
    }

    void MainForm::RefreshDebugPanes()
    {
        if (debugger == nullptr) return;        // no session has started
        for each (DebugPaneBase^ p in debugPanes) p->UpdateFrom(debugger);
        // Generated assembly shows the compiler's .s for the current source, at the stopped line's code (WP2.8)
        StopInfo^ loc = debugger->Location;
        if (loc != nullptr && workspace != nullptr)
        {
            GrideProject^ p = workspace->FindProjectForFile(loc->File);
            if (p != nullptr)
            {
                BuildConfiguration^ cfg = p->ConfigurationFor(CurrentConfig(), CurrentTarget());
                disasm->ShowFile(loc->File, engine->AsmFileFor(p, cfg, loc->File), loc->Line);
            }
        }
    }

    void MainForm::ClearExecutionMarkers()
    {
        for each (EditorDocument^ d in docs->Documents) d->Editor->SetExecutionLine(0);
    }

    // ---- breakpoints -----------------------------------------------------------------
    void MainForm::OnBreakpointToggled(EditorDocument^ doc, int line)
    {
        if (doc != nullptr && doc->IsUntitled)
        {
            SetStatus("Save the file to keep its breakpoints");
            return;
        }
        if (workspace != nullptr) workspace->IsDirty = true;
        RefreshBreakpointsPane();
        if (IsDebugging()) debugger->BreakpointsChanged();     // toggling while stopped resends them
        if (IsDebugging() && debugger->State == DebugState::Running) SetStatus("The program is running: the breakpoint takes effect from its next stop");
    }

    void MainForm::OnBreakpointRemove(String^ file, int line)
    {
        SortedSet<int>^ s;
        if (BreakpointMap()->TryGetValue(file, s)) s->Remove(line);
        EditorDocument^ d = docs->Find(file);
        if (d != nullptr) d->Editor->RefreshGutter();
        RefreshBreakpointsPane();
        if (IsDebugging()) debugger->BreakpointsChanged();
    }

    // Condition... (F2) on a row of the Breakpoints pane (WP3.3, the full-scale audit's D17): a C expression the
    // breakpoint stops only where it is true; nothing typed takes it away. Sent with the breakpoint by the session's
    // breakIf - at F5, or at the next stop while the program runs
    void MainForm::OnBreakpointCondition(String^ file, int line)
    {
        if (String::IsNullOrEmpty(file) || line <= 0) return;
        String^ was = BreakConditions::Of(ConditionMap(), file, line);
        InputDialog^ dlg = gcnew InputDialog("Breakpoint Condition - " + Path::GetFileName(file) + ":" + line, "Stop only if", was, true);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        if (!BreakConditions::Put(ConditionMap(), file, line, dlg->Value)) return;
        if (workspace != nullptr) workspace->IsDirty = true;
        RefreshBreakpointsPane();
        if (IsDebugging()) debugger->BreakpointsChanged();
        if (IsDebugging() && debugger->State == DebugState::Running) SetStatus("The program is running: the condition takes effect from its next stop");
    }

    // a breakpoint taken away takes its condition with it (BreakConditions::Prune)
    void MainForm::RefreshBreakpointsPane()
    {
        BreakConditions::Prune(ConditionMap(), BreakpointMap());
        bpPane->Fill(BreakpointMap(), ConditionMap());
    }

    // =========================================================================
    //  Tools
    // =========================================================================
    void MainForm::ToolsCToShalimar() { ToolsConvert(ConvertDirection::CToShalimar); }
    void MainForm::ToolsShalimarToC() { ToolsConvert(ConvertDirection::ShalimarToC); }

    void MainForm::ToolsConvert(ConvertDirection dir)
    {
        String^ input = explorer->SelectedFile;
        EditorDocument^ d = docs->Active;
        if (input == nullptr && d != nullptr && !d->IsUntitled) input = d->FilePath;
        if (d != nullptr && d->IsDirty) docs->Save(d);
        ConvertDialog^ dlg = gcnew ConvertDialog(settings->Converter, input, dir);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        String^ outFile = dlg->OutputPath;
        output->Append("Tools", "Converted to " + outFile);
        GrideProject^ p = nullptr;
        if (workspace != nullptr && input != nullptr) p = workspace->FindProjectForFile(input);
        if (p != nullptr && !p->IsReadOnly && !p->ContainsFile(outFile) &&
            MessageBox::Show(this, "Add " + Path::GetFileName(outFile) + " to project " + p->Name + "?", "Convert",
                             MessageBoxButtons::YesNo, MessageBoxIcon::Question) == WF::DialogResult::Yes)
        {
            p->AddFile(outFile, p->FolderOfFile(input));
            p->Save();
            RefreshProjectViews();
        }
        if (settings->Converter->OpenResult) OpenDocument(outFile, 0);
    }

    void MainForm::ToolsToolchainCheck()
    {
        ToolchainCheckDialog^ dlg = gcnew ToolchainCheckDialog(settings);
        if (dlg->ShowDialog(this) == WF::DialogResult::Retry) ShowOptions("TC:" + TargetInfo::Name(CurrentTarget()));
    }

    void MainForm::ToolsCommandPrompt()
    {
        try
        {
            ProcessStartInfo^ si = gcnew ProcessStartInfo("cmd.exe", "/k echo GRIDE toolchain prompt - tool folders are on PATH");
            si->UseShellExecute = false;
            String^ extra = ToolchainPath();
            if (extra->Length > 0) si->EnvironmentVariables["PATH"] = extra + ";" + si->EnvironmentVariables["PATH"];
            if (workspace != nullptr) si->WorkingDirectory = workspace->Directory;
            Process::Start(si);
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Command Prompt"); }
    }

    void MainForm::ToolsExternalTools()
    {
        ExternalToolsDialog^ dlg = gcnew ExternalToolsDialog(settings->ExternalTools);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        settings->ExternalTools = dlg->Tools;
        SettingsManager::Save(settings);
    }

    void MainForm::RunExternalTool(ExternalTool^ t)
    {
        MacroExpander^ mx = gcnew MacroExpander();
        EditorDocument^ d = docs->Active;
        if (d != nullptr && !d->IsUntitled)
        {
            mx->Set("FilePath", d->FilePath);
            mx->Set("FileDir", Path::GetDirectoryName(d->FilePath));
            mx->Set("FileName", Path::GetFileName(d->FilePath));
        }
        GrideProject^ p = ContextProject();
        if (p != nullptr) { mx->Set("ProjectDir", p->ProjectDir); mx->Set("ProjectName", p->Name); }
        if (workspace != nullptr) mx->Set("WorkspaceDir", workspace->Directory);
        try
        {
            ProcessStartInfo^ si = gcnew ProcessStartInfo(mx->Expand(t->Command), mx->Expand(t->Arguments));
            String^ dir = mx->Expand(t->InitialDir);
            if (Directory::Exists(dir)) si->WorkingDirectory = dir;
            si->UseShellExecute = true;
            Process::Start(si);
            output->Append("Tools", "Started " + t->Title);
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, t->Title, MessageBoxButtons::OK, MessageBoxIcon::Error); }
    }

    void MainForm::ToolsSnippets()
    {
        SnippetsDialog^ dlg = gcnew SnippetsDialog(settings->Snippets, docs->Active != nullptr);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        settings->Snippets = dlg->Snippets;
        SettingsManager::Save(settings);
        CodeEditor^ ed = ActiveEditor();
        if (dlg->InsertText != nullptr && ed != nullptr) ed->InsertText(dlg->InsertText);
    }

    void MainForm::ToolsKeyboard() { ShowOptions("Keyboard"); }
    void MainForm::ToolsOptions() { ShowOptions(nullptr); }

    void MainForm::ShowOptions(String^ page)
    {
        OptionsDialog^ dlg = gcnew OptionsDialog(settings, commands, page);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        settings = dlg->Result;
        SettingsManager::Save(settings);
        ApplySettings();
        SetStatus("Options saved to " + settings->FilePath);
    }
}}
