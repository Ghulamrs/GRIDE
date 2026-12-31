// =============================================================================
//  MainForm.File.cpp - File and Project menus: workspaces, projects, files
// =============================================================================
#include "../pch.h"
#include "MainForm.h"

namespace Gride { namespace UI {

    using namespace System::IO::Compression;

    // the project the Project / Build commands act on:
    // Project Explorer selection, else the active document's project, else the startup project
    GrideProject^ MainForm::ContextProject()
    {
        if (workspace == nullptr) return nullptr;
        GrideProject^ p = explorer->SelectedProject;
        if (p != nullptr) return p;
        EditorDocument^ d = docs->Active;
        if (d != nullptr && d->Project != nullptr) return d->Project;
        return workspace->StartupProject;
    }

    // the workspace a build or a run takes: the open one; with none open, the C, C++ or Shalimar file
    // in the editor as a one-file program of its own - built beside it (obj\<Config>\Win, out\<Config>\Win),
    // never written as a .pro, with the installation's Compiler Options (Tools > Options) as they are now,
    // as White builds a file with no project - and the Compiler box's word as it is now (1.10.47: it was never given
    // one, and the project was kept, so a compiler chosen after the first build was not seen): cpp11 chosen compiles
    // a .c as C++ (-xc++), as a project naming cpp11 does
    Workspace^ MainForm::BuildSpace()
    {
        if (workspace != nullptr) return workspace;
        EditorDocument^ d = docs->Active;
        if (d == nullptr || d->IsUntitled || !LanguageInfo::IsCompiled(d->Lang)) return nullptr;
        if (lone != nullptr && lone->StartupProject != nullptr && lone->StartupProject->ContainsFile(d->FilePath))
        {
            lone->StartupProject->Options->CopyFrom(settings->CompilerOptions);
            lone->StartupProject->Toolchain = loneCompiler;
            return lone;
        }
        GrideProject^ p = gcnew GrideProject();
        p->Name = Path::GetFileNameWithoutExtension(d->FilePath);
        p->FilePath = Path::Combine(Path::GetDirectoryName(d->FilePath), p->Name + ".pro");
        p->Lang = d->Lang;
        p->AddNamedFile(d->FilePath, "src");
        p->Options->CopyFrom(settings->CompilerOptions);
        p->Toolchain = loneCompiler;
        p->IsReadOnly = true;       // nothing of it is saved
        lone = Workspace::ForSingleProject(p);
        return lone;
    }

    // the folders a list's File column is relative to: the workspace's, then each of its projects' (one may lie
    // elsewhere); with no workspace, the folder of the file built alone
    IEnumerable<String^>^ MainForm::ProjectFolders()
    {
        List<String^>^ folders = gcnew List<String^>();
        Workspace^ w = workspace != nullptr ? workspace : lone;
        if (w == nullptr) return folders;
        if (workspace != nullptr && !String::IsNullOrEmpty(w->Directory)) folders->Add(w->Directory);
        for each (GrideProject^ p in w->Projects)
            if (p != nullptr && !String::IsNullOrEmpty(p->ProjectDir)) folders->Add(p->ProjectDir);
        return folders;
    }

    // a project opened brings its main file to the front (the user, 2026-10-21), as GRIDE 1.0 does: the file the
    // .pro names under "open", else the first that defines main, else its first file - unless one of its files is open
    void MainForm::OpenProjectEntry()
    {
        if (workspace == nullptr || workspace->StartupProject == nullptr) return;
        GrideProject^ p = workspace->StartupProject;
        for each (EditorDocument^ d in docs->Documents) if (d->Project == p) return;
        String^ entry = p->FileToOpen();
        if (entry != nullptr) OpenDocument(entry, 0);
    }

    // the project a Build, Rebuild or Clean of one project takes: the context's, else the lone file's
    GrideProject^ MainForm::BuildContextProject()
    {
        if (workspace != nullptr) return ContextProject();
        Workspace^ w = BuildSpace();
        return w == nullptr ? nullptr : w->StartupProject;
    }

    // =========================================================================
    //  opening workspaces / projects / files
    // =========================================================================
    void MainForm::OpenPath(String^ path)
    {
        if (String::IsNullOrEmpty(path)) return;
        String^ ext = Path::GetExtension(path)->ToLowerInvariant();
        try
        {
            if (ext == ".grws")
            {
                if (!CloseWorkspace()) return;
                SetWorkspace(Workspace::Load(path, settings->Env->CcsCompilerRoot()));
                OpenProjectEntry();
                AddRecentWorkspace(path);
            }
            else if (ext == ".pro" || ext == ".pjt")
            {
                if (!CloseWorkspace()) return;
                SetWorkspace(Workspace::ForSingleProject(GrideProject::Load(path)));
                OpenProjectEntry();
                AddRecentWorkspace(path);
            }
            else if (CcsProjectReader::IsCcsProject(path) && (Directory::Exists(path) || ext == ".project" || ext == ".ccsproject" || ext == ".cproject"))
            {
                if (!CloseWorkspace()) return;
                SetWorkspace(Workspace::ForSingleProject(CcsProjectReader::Read(path, settings->Env->CcsCompilerRoot())));
                OpenProjectEntry();
                AddRecentWorkspace(CcsProjectReader::ResolveFolder(path));
            }
            // a Visual Studio solution is a workspace of read-only projects; a project alone is one of them
            else if (VsProjectReader::IsSolution(path))
            {
                if (!CloseWorkspace()) return;
                SetWorkspace(Workspace::ForSolution(VsSolution::Read(path)));
                OpenProjectEntry();
                AddRecentWorkspace(Path::GetFullPath(path));
            }
            else if (VsProjectReader::IsVsProject(path))
            {
                if (!CloseWorkspace()) return;
                SetWorkspace(Workspace::ForSingleProject(VsProjectReader::Read(path, nullptr)));
                OpenProjectEntry();
                AddRecentWorkspace(Path::GetFullPath(path));
            }
            else if (File::Exists(path)) OpenDocument(path, 0);
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(this, "Could not open " + path + "\n\n" + ex->Message, "GRIDE", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void MainForm::SetWorkspace(Workspace^ w)
    {
        workspace = w;
        if (w != nullptr)
        {
            for each (String^ err in w->LoadErrors) output->Append("Tools", "Workspace: " + err);
            // a project the list did not name that one of its projects references, taken in (1.10.47)
            for each (String^ note in w->LoadNotes) output->Append("Tools", "Workspace: " + note);
            if (w->LoadErrors->Count > 0 || w->LoadNotes->Count > 0) bottomArea->ShowPane(output);
            // **a project file that is not there** (4.9): asked, as the Welcome view asks of a missing recent project
            for each (MissingProject^ m in gcnew List<MissingProject^>(w->Missing))
                if (m->NotThere) AskMissing(m);
            for each (EditorDocument^ d in docs->Documents)
                if (!d->IsUntitled) d->Project = w->FindProjectForFile(d->FilePath);
            // share the saved breakpoints with open editors
            for each (EditorDocument^ d in docs->Documents)
            {
                if (d->IsUntitled) continue;
                SortedSet<int>^ bp;
                if (!w->Breakpoints->TryGetValue(d->FilePath, bp)) { bp = gcnew SortedSet<int>(); w->Breakpoints[d->FilePath] = bp; }
                d->Editor->ShareBreakpoints(bp);
            }
            SetStatus(String::Format("Opened workspace '{0}' with {1} project(s)", w->Name, w->Projects->Count));
        }
        if (w != nullptr) filesPane->SetRoot(w->Directory);
        else filesPane->SetRoot(nullptr);
        RefreshProjectViews();
        ReportCcsProjects();
        UpdateCombos();
        UpdateStatus();
        RefreshBreakpointsPane();
        if (w != nullptr) properties->SetObject(gcnew WorkspaceProperties(w));
        else properties->SetObject(nullptr);
    }

    bool MainForm::CloseWorkspace()
    {
        if (workspace == nullptr) return true;
        if (IsDebugging()) debugger->Stop();
        // close documents that belong to the workspace's projects
        for each (EditorDocument^ d in gcnew List<EditorDocument^>(docs->Documents))
            if (d->Project != nullptr && !docs->Close(d)) return false;
        SaveWorkspace();
        workspace = nullptr;
        SetWorkspace(nullptr);
        ClearLowerWindows();
        return true;
    }

    // A workspace closed takes what the lower windows held of it, as Grey's Close Project has since Setup 1.9.1:
    // they kept the closed projects' build log, errors, search hits, watches and debugger views, and showed them
    // under the next workspace. The Output pane's Build, Debug and Tools logs and the Error List emptied, Find
    // Results cleared, the program's input line put away unless a program still runs, the watches dropped and the
    // debugger's panes cleared (the debugger is stopped by now, and the breakpoints went with the workspace,
    // saved in it), and the Output pane back on its Build log.
    void MainForm::ClearLowerWindows()
    {
        output->Clear("Build");
        output->Clear("Debug");
        output->Clear("Tools");
        output->ShowSource("Build");
        errorList->Clear();
        findResults->Clear();
        if (!runner->IsRunning) { output->ShowInput(false, false); output->EchoInput = true; }
        watch->Expressions->Clear();
        for each (DebugPaneBase^ p in debugPanes) p->ClearView();
        ClearExecutionMarkers();
        RefreshBreakpointsPane();
    }

    void MainForm::SaveWorkspace()
    {
        if (workspace == nullptr) return;
        try
        {
            workspace->SaveProjects();
            if (!workspace->IsTemporary && workspace->HasChanges()) workspace->Save();
        }
        catch (Exception^ ex) { output->Append("Tools", "Could not save workspace: " + ex->Message); }
    }

    EditorDocument^ MainForm::OpenDocument(String^ path, int line)
    {
        if (!File::Exists(path))
        {
            MessageBox::Show(this, "File not found:\n" + path, "GRIDE", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return nullptr;
        }
        GrideProject^ p = nullptr;
        if (workspace != nullptr) p = workspace->FindProjectForFile(path);
        EditorDocument^ d = docs->Find(path);
        bool fresh = d == nullptr;
        try { d = docs->Open(path, p); }
        catch (Exception^ ex)
        {
            MessageBox::Show(this, "Could not open " + path + "\n\n" + ex->Message, "GRIDE", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return nullptr;
        }
        if (fresh)
        {
            Dictionary<String^, SortedSet<int>^>^ map = BreakpointMap();
            SortedSet<int>^ bp;
            if (!map->TryGetValue(d->FilePath, bp)) { bp = gcnew SortedSet<int>(); map[d->FilePath] = bp; }
            d->Editor->ShareBreakpoints(bp);
            AddRecentFile(d->FilePath);
        }
        AttachSymbols(d);
        if (line > 0) d->Editor->GoToLine(line);
        return d;
    }

    void MainForm::AddRecentFile(String^ path) { RecentList::Push(settings->Recent->Files, path); }

    void MainForm::AddRecentWorkspace(String^ path)
    {
        RecentList::Push(settings->Recent->Workspaces, path);
        docs->Start->Build(settings->Recent->Workspaces);
    }

    void MainForm::RefreshProjectViews()
    {
        explorer->SetWorkspace(workspace);
        classView->Scan(workspace);
        ReadProjectSymbols();
        UpdateTitle();
    }

    // =========================================================================
    //  pane / document events
    // =========================================================================
    void MainForm::OnExplorerFileActivated(String^ file, GrideProject^ project) { OpenDocument(file, 0); }

    void MainForm::OnExplorerSelection(Object^ sender, EventArgs^ e)
    {
        RefreshCompilerBox();       // the Compiler box is the selected project's
        NodeInfo^ n = explorer->Selected;
        if (n == nullptr) return;
        switch (n->Kind)
        {
        case NodeKind::Workspace: properties->SetObject(gcnew WorkspaceProperties(workspace)); break;
        case NodeKind::Project:   properties->SetObject(gcnew ProjectProperties(n->Project)); break;
        case NodeKind::File:      properties->SetObject(gcnew FileProperties(n->FilePath, n->Project, settings)); break;
        case NodeKind::SolutionItem: properties->SetObject(gcnew FileProperties(n->FilePath, nullptr, settings)); break;
        case NodeKind::SolutionFolder: properties->SetObject(gcnew WorkspaceProperties(workspace)); break;
        default:                  if (n->Project != nullptr) properties->SetObject(gcnew ProjectProperties(n->Project)); break;
        }
    }

    void MainForm::OnExplorerRemove(Object^ sender, EventArgs^ e) { commands->Execute("Project.Remove"); }

    void MainForm::OnNavigate(String^ file, int line) { OpenDocument(file, line); }

    // a place a tool named (the Output and Error List panes): a file that is not there is no reason
    // for a message box on a double-click, the status bar says so
    void MainForm::OnNavigateTo(String^ file, int line, int column)
    {
        // A message that names no file - a linker's, the build's own - says so: a double-click that did nothing looked
        // like a list that had stopped working (the user's report, 2026-12-02).
        if (String::IsNullOrWhiteSpace(file)) { SetStatus("This message names no file to go to"); return; }
        file = file->Trim();
        // As the build log spells a place: the tools' folder as <tools>, and a file of a project from its folder.
        bool found = false;
        try
        {
            if (file->StartsWith("<tools>\\")) file = Path::Combine(Application::StartupPath, file->Substring(8));
            else if (!Path::IsPathRooted(file) && workspace != nullptr)
                for each (GrideProject^ p in workspace->Projects)
                {
                    if (String::IsNullOrEmpty(p->ProjectDir)) continue;
                    String^ there = Path::GetFullPath(Path::Combine(p->ProjectDir, file));
                    if (File::Exists(there)) { file = there; break; }
                }
            found = File::Exists(file);
            // A place the path does not lead to, by its name among the workspace's own files: one file of that name is
            // the one meant, however the tool spelled where it is.
            if (!found && workspace != nullptr)
            {
                String^ leaf = Path::GetFileName(file);
                String^ only = nullptr;
                int same = 0;
                for each (GrideProject^ p in workspace->Projects)
                    for each (String^ f in p->AllFiles())
                        if (String::Compare(Path::GetFileName(f), leaf, true) == 0 && File::Exists(f) && (only == nullptr || !PathUtil::SamePath(only, f))) { only = f; same++; }
                if (same == 1) { file = only; found = true; }
            }
            // one spelling for one file: cpp11 names a header "C:\proj/inc/a.h", and the document open as
            // "C:\proj\inc\a.h" is the same one
            if (found) file = Path::GetFullPath(file);
        }
        catch (Exception^) { found = false; }
        if (!found) { SetStatus("Not found: " + file); return; }
        EditorDocument^ d = OpenDocument(file, 0);
        if (d != nullptr && line > 0) d->Editor->GoTo(line, column);
    }

    void MainForm::OnStartPageCommand(String^ id) { commands->Execute(id); }
    void MainForm::OnStartPageRecent(String^ path)
    {
        if (File::Exists(path) || Directory::Exists(path)) OpenPath(path);
        else AskRemoveRecent(settings->Recent->Workspaces, path, "project");
    }

    void MainForm::OnDocumentActivated(Object^ sender, EventArgs^ e)
    {
        EditorDocument^ d = docs->Active;
        if (d != nullptr && !d->IsUntitled && !explorer->HasFocus)
        {
            properties->SetObject(gcnew FileProperties(d->FilePath, d->Project, settings));
            explorer->Reveal(d->FilePath);   // Track active item: the explorer follows the editor
        }
        UpdateCombos();
        UpdateStatus();
        UpdateTitle();
    }

    void MainForm::OnDocumentCaret(Object^ sender, EventArgs^ e) { UpdateStatus(); }
    void MainForm::OnDocumentDirty(Object^ sender, EventArgs^ e)
    {
        UpdateTitle();
        // a document was just saved: Class View reads the files again - once for a Save All
        EditorDocument^ d = dynamic_cast<EditorDocument^>(sender);
        // and its symbols are the file as saved, under the name it was saved as
        if (d != nullptr && !d->IsDirty && !d->IsUntitled) AttachSymbols(d);     // the editor's text: what was saved
        if (d != nullptr && !d->IsDirty && !d->IsUntitled && !classViewRescanQueued)
        {
            classViewRescanQueued = true;
            BeginInvoke(gcnew MethodInvoker(this, &MainForm::RescanClassView));
        }
    }

    // a closed document's symbols: a project file's are its disk's again, any other's forgotten
    void MainForm::OnDocumentClosed(Object^ sender, EventArgs^ e)
    {
        EditorDocument^ d = dynamic_cast<EditorDocument^>(sender);
        if (d != nullptr && !d->IsUntitled) symbols->Closed(d->FilePath);
    }

    void MainForm::RescanClassView()
    {
        classViewRescanQueued = false;
        classView->Scan(workspace);
    }

    void MainForm::OnRenameRequested(GrideProject^ project, String^ oldPath, String^ newName)
    {
        if (newName->IndexOfAny(Path::GetInvalidFileNameChars()) >= 0)
        {
            MessageBox::Show(this, "The name contains characters that are not allowed.", "Rename");
            explorer->RefreshTree();
            return;
        }
        String^ newPath = Path::Combine(Path::GetDirectoryName(oldPath), newName);
        try
        {
            if (File::Exists(oldPath)) File::Move(oldPath, newPath);
            project->RenameFile(oldPath, newPath);
            project->Save();
            EditorDocument^ d = docs->Find(oldPath);
            if (d != nullptr) { d->FilePath = newPath; docs->RefreshTab(d); }
            Dictionary<String^, SortedSet<int>^>^ map = BreakpointMap();
            SortedSet<int>^ bp;
            if (map->TryGetValue(oldPath, bp)) { map->Remove(oldPath); map[newPath] = bp; }
            BreakConditions::Rename(ConditionMap(), oldPath, newPath);
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Rename", MessageBoxButtons::OK, MessageBoxIcon::Error); }
        RefreshProjectViews();
    }

    // =========================================================================
    //  File menu
    // =========================================================================
    void MainForm::FileNewProject()
    {
        NewProjectDialog^ dlg = gcnew NewProjectDialog(settings->Env->DefaultProjectLocation, workspace != nullptr);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        if (dlg->ImportCcs) { FileOpenCcs(); return; }

        GrideProject^ p = GrideProject::CreateNew(dlg->ProjectLocation, dlg->ProjectName, dlg->Lang, dlg->TemplateName, dlg->Targets);
        ProjectTemplates::Populate(p, dlg->SplitLayout, dlg->CreateHeader);
        // settings.json: the compiler a project starts with ("compiler") and the installation's Compiler Options ("options")
        String^ word = settings->Env->DefaultCompiler;
        if (!String::IsNullOrWhiteSpace(word) && String::Compare(word->Trim(), "auto", true) != 0 && ToolchainRules::FromWord(word) != CompilerKind::Auto) p->Toolchain = word->Trim();
        if (!settings->CompilerOptions->Empty) p->Options->CopyFrom(settings->CompilerOptions);
        p->Save();
        settings->Env->DefaultProjectLocation = dlg->ProjectLocation;

        if (workspace == nullptr || dlg->NewWorkspace)
        {
            if (!CloseWorkspace()) return;
            Workspace^ w = Workspace::ForSingleProject(p);
            if (p->Targets->Count > 0) w->ActiveTarget = p->Targets[0];
            w->Save();                                  // <Name>\<Name>.grws
            SetWorkspace(w);
            AddRecentWorkspace(w->FilePath);
        }
        else
        {
            workspace->AddProject(p);
            SaveWorkspace();
            RefreshProjectViews();
        }
        output->Append("Tools", "Created project " + p->FilePath);
        for each (String^ f in p->AllFiles())
            if (Path::GetFileNameWithoutExtension(f)->StartsWith("main") || p->AllFiles()->Count == 1) { OpenDocument(f, 0); break; }
    }

    void MainForm::FileNewWorkspace()
    {
        SaveFileDialog^ dlg = gcnew SaveFileDialog();
        dlg->Title = "New Workspace";
        dlg->Filter = "GRIDE workspace (*.grws)|*.grws";
        dlg->InitialDirectory = settings->Env->DefaultProjectLocation;
        dlg->FileName = "Workspace.grws";
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        if (!CloseWorkspace()) return;
        Workspace^ w = gcnew Workspace();
        w->FilePath = dlg->FileName;
        w->Name = Path::GetFileNameWithoutExtension(dlg->FileName);
        w->Save();
        SetWorkspace(w);
        AddRecentWorkspace(w->FilePath);
    }

    void MainForm::FileNewFile()
    {
        Language l = (Language)Math::Max(0, cbLanguage->SelectedIndex);
        EditorDocument^ d = docs->NewDocument(l);
        d->Editor->ShareBreakpoints(gcnew SortedSet<int>());
    }

    void MainForm::FileOpenWorkspace()
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Open Project / Workspace";
        dlg->Filter = "GRIDE workspace or project (*.grws;*.pro)|*.grws;*.pro|CCS 7.4 / 5.5 project (.project;.ccsproject)|.project;.ccsproject|CCS 3.x project (*.pjt)|*.pjt|"
                      "Visual Studio solution or project (*.sln;*.vcxproj;*.vcproj)|*.sln;*.vcxproj;*.vcproj|All files (*.*)|*.*";
        if (dlg->ShowDialog(this) == WF::DialogResult::OK) OpenPath(dlg->FileName);
    }

    void MainForm::FileOpenFile()
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Open File";
        dlg->Multiselect = true;
        dlg->Filter = DocumentManager::FileFilter();
        if (workspace != nullptr) dlg->InitialDirectory = workspace->Directory;
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        for each (String^ f in dlg->FileNames) OpenDocument(f, 0);
    }

    // the Messages lines for every CCS project of the workspace: the options mapped, GRIDE's own
    // instead, unsupported; linked files not here; what GRIDE would refuse the project for
    void MainForm::ReportCcsProjects()
    {
        if (workspace == nullptr) return;
        ApplyCcsStates();
        for each (GrideProject^ p in workspace->Projects)
            if (p->IsImported || p->IsCcs3)
                for each (String^ line in p->ImportReportLines()) output->Append("Tools", line);
    }

    bool MainForm::HasImportedProject()
    {
        GrideProject^ p = ContextProject();
        return p != nullptr && ((p->IsCcs && p->Ccs != nullptr && p->Ccs->Reading != nullptr) || (p->IsVs && p->Vs != nullptr && p->Vs->Reading != nullptr));
    }

    // GRIDE's own state for a CCS project lives in the settings, never in CCS's files (settings.json
    // "ccs.projects"): the program's arguments and emulateOnly, which the read-only .project cannot hold,
    // and here the compiler words too. The workspace's entry keeps them as well; what the entry says
    // wins, the settings fill in what it does not (a project opened alone, a workspace written before R13).
    // **GRIDE's changes to a CCS project** are in neither: they are in the file beside it, .gride\edits.json (the
    // user's "file beside the project", 2026-12-18; CcsEdits.h), read here for every project opened or read again -
    // so a change made in another outlook is seen. A file that cannot be taken is said, and CCS's own values stand.
    void MainForm::ApplyCcsStates()
    {
        if (workspace == nullptr) return;
        for each (GrideProject^ p in workspace->Projects)
        {
            if (!p->IsCcs && !p->IsCcs3) continue;
            if (p->TakesCcsEdits && !p->CcsEditsRead)
            {
                String^ problem;
                if (!CcsEdits::Load(p, problem))
                {
                    output->Append("Tools", "CCS project " + p->Name + ": " + problem);
                    bottomArea->ShowPane(output);
                }
            }
            if (!p->IsCcs) continue;
            JsonValue^ state = settings->CcsState(CcsStateKey(p));
            if (state == nullptr) continue;
            if (state->Has("args") && p->ProgramArgs->Count == 0) p->ProgramArgs = state->GetStringList("args");
            if (!p->EmulateOnly) p->EmulateOnly = state->GetBool("emulateOnly", false);
            if (ToolchainRules::FromWord(p->Toolchain) == CompilerKind::Auto) p->Toolchain = state->GetString("toolchain", p->Toolchain);
            JsonValue^ ft = state->GetObject("folderToolchains");
            if (ft != nullptr)
                for each (String^ folder in ft->KeyNames)
                {
                    String^ w = ft->GetString(folder, String::Empty);
                    if (!p->FolderToolchains->ContainsKey(folder) && ToolchainRules::FromWord(w) != CompilerKind::Auto) p->FolderToolchains[folder] = w;
                }
        }
    }

    void MainForm::RememberCcsState(GrideProject^ p)
    {
        if (p == nullptr || (!p->IsCcs && !p->IsCcs3)) return;
        KeepCcsEdits(p);
        if (p->IsCcs3) return;
        JsonValue^ state = JsonValue::MakeObject();
        if (p->ProgramArgs->Count > 0) state->SetList("args", p->ProgramArgs);
        if (p->EmulateOnly) state->SetBool("emulateOnly", true);
        if (ToolchainRules::FromWord(p->Toolchain) != CompilerKind::Auto) state->SetString("toolchain", p->Toolchain->Trim());
        if (p->FolderToolchains->Count > 0)
        {
            JsonValue^ ft = JsonValue::MakeObject();
            for each (KeyValuePair<String^, String^> kv in p->FolderToolchains) ft->SetString(kv.Key, kv.Value);
            state->SetValue("folderToolchains", ft);
        }
        WriteCcsState(p, state);
    }

    // The state into settings.json - only when it is not what the settings hold already (an OK that changed nothing
    // writes nothing), or an earlier write failed. **A settings.json that cannot be written is said** (the review of
    // 2026-12-17: Save's false went unread): the arguments stay in effect while GRIDE is open, and the next change tries again.
    void MainForm::WriteCcsState(GrideProject^ p, JsonValue^ state)
    {
        String^ key = CcsStateKey(p);
        JsonValue^ held = settings->CcsState(key);
        String^ before = held == nullptr || held->Count == 0 ? String::Empty : JsonWriter::Write(held);
        String^ after = state->Count == 0 ? String::Empty : JsonWriter::Write(state);
        if (String::Equals(before, after) && !ccsStateUnsaved) return;
        settings->RememberCcsState(key, state);
        ccsStateUnsaved = !SettingsManager::Save(settings);
        if (!ccsStateUnsaved) return;
        bool inWorkspace = workspace != nullptr && !workspace->IsTemporary;
        String^ said = "Could not write " + settings->FilePath + ": what GRIDE keeps for the CCS project " + p->Name +
                       (inWorkspace ? " - its arguments and compiler - is kept in the workspace (" + workspace->FilePath + ") alone"
                                    : " - its arguments and compiler - is NOT kept: it stays in effect until GRIDE closes, and is gone at the next start");
        output->Append("Tools", said);
        if (!inWorkspace) { output->ShowSource("Tools"); bottomArea->ShowPane(output); SetStatus("GRIDE's arguments for " + p->Name + " are not kept: settings.json cannot be written"); }
    }

    // a CCS 7.4 project's state is kept under its folder, a .pjt's under its file (a folder may hold more than one)
    String^ MainForm::CcsStateKey(GrideProject^ p) { return p->IsCcs3 ? p->FilePath : p->ProjectDir; }

    // **A CCS project changed in GRIDE** (2026-12-17; 2026-12-18, the user's "file beside the project"): its files are
    // never written; the change is kept in .gride\edits.json in its folder (CcsEdits::Keep) - the one file the three
    // outlooks read - and laid over the CCS files at the next open. **A folder that cannot be written** (read-only
    // media, a folder under C:\ti, no permission) is said, plainly: the change stays in effect until GRIDE closes, a
    // reload keeps it, and the next change tries again.
    void MainForm::KeepCcsEdits(GrideProject^ p)
    {
        if (p == nullptr || !p->TakesCcsEdits) return;
        p->IsDirty = false;
        String^ said;
        String^ problem;
        if (CcsEdits::Keep(p, said, problem))
        {
            if (!String::IsNullOrEmpty(said)) output->Append("Tools", "CCS project " + p->Name + ": " + said);
            return;
        }
        output->Append("Tools", "CCS project " + p->Name + ": the change is NOT kept - " + problem +
                                ". It stays in effect until GRIDE closes; the next change tries again");
        output->ShowSource("Tools");
        bottomArea->ShowPane(output);
        SetStatus("GRIDE's changes to " + p->Name + " are NOT kept: " + CcsEdits::FileOf(p) + " cannot be written");
    }

    // Project > Go To main(): the selected file's main, else the context project's - the tree's mark, as a command
    void MainForm::ProjectGoToMain()
    {
        GrideSymbols::EntryPoint^ e = explorer->SelectedEntry;
        if (e == nullptr) e = explorer->EntryOf(ContextProject());
        if (e == nullptr) { SetStatus("No file of this project defines main"); return; }
        OnNavigateTo(e->File, e->Line, e->Column + 1);
    }

    // an imported project's compiler words and arguments live in the workspace's entry: a workspace
    // opened from a Visual Studio solution or project is saved beside it as <name>.grws the first time
    // (GRIDE's own file - Visual Studio's are never written); one already there is not overwritten. A CCS
    // project opened alone gets no workspace file: the settings keep its arguments (RememberCcsState), and its
    // changes made in GRIDE are in its own .gride folder (KeepCcsEdits)
    void MainForm::KeepImportedState(GrideProject^ p)
    {
        if (workspace == nullptr || p == nullptr || !p->IsImported) return;
        if (!workspace->IsTemporary) { SaveWorkspace(); return; }
        if (p->IsCcs) return;
        if (File::Exists(workspace->FilePath))
        {
            output->Append("Tools", "Workspace: " + p->Name + "'s compiler and arguments are kept for this session only - " + workspace->FilePath +
                                    " is already there; open it to keep them");
            return;
        }
        try
        {
            workspace->Save();
            AddRecentWorkspace(workspace->FilePath);
            output->Append("Tools", "Workspace: saved as " + workspace->FilePath + " - " + p->Name + "'s compiler and arguments are kept there, its Visual Studio files are never written");
            UpdateTitle();
        }
        catch (Exception^ ex) { output->Append("Tools", "Could not save workspace: " + ex->Message); }
    }

    bool MainForm::CcsEnabled() { return settings->Env->CcsEnabled; }

    bool MainForm::HasCcsProject()
    {
        GrideProject^ p = ContextProject();
        return p != nullptr && p->IsCcs && p->Ccs != nullptr && p->Ccs->Reading != nullptr;
    }

    // Project > CCS Mapping: the read-only dialog - every mapped option of the configuration, then the lists
    void MainForm::ProjectCcsMapping()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr) return;
        if (p->IsCcs && p->Ccs != nullptr && p->Ccs->Reading != nullptr)
        {
            TextDialog^ dlg = gcnew TextDialog("CCS mapping - " + p->Name, p->Ccs->Reading->MappingText(String::Compare(CurrentConfig(), "Debug", true) == 0));
            dlg->ShowDialog(this);
        }
        else if (p->IsVs && p->Vs != nullptr && p->Vs->Reading != nullptr)
        {
            // what the Visual Studio files say, and what GRIDE builds with: the report lines first, then the reading
            String^ text = String::Join("\n", p->Vs->ReportLines) + "\n\n" + p->Vs->Reading->MappingText();
            TextDialog^ dlg = gcnew TextDialog("Visual Studio mapping - " + p->Name, text);
            dlg->ShowDialog(this);
        }
    }

    void MainForm::FileOpenCcs()
    {
        FolderBrowserDialog^ dlg = gcnew FolderBrowserDialog();
        dlg->Description = "Select the Code Composer Studio project folder (the one holding .project / .ccsproject), or a CCS workspace folder";
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        // a workspace is not a project: its members are named, and can all come in
        if (CcsProjectReader::IsCcsWorkspace(dlg->SelectedPath))
        {
            String^ error;
            CcsWorkspace^ ws = CcsWorkspace::Read(dlg->SelectedPath, error);
            List<String^>^ names = gcnew List<String^>();
            if (ws != nullptr) for each (CcsWorkspaceMember^ m in ws->Projects) names->Add(m->Name);
            String^ said = Path::GetFileName(dlg->SelectedPath->TrimEnd(L'\\')) + " is a CCS workspace, not a project - open one of its projects: " +
                           (names->Count == 0 ? "(none registered)" : String::Join(", ", names));
            output->Append("Tools", said);
            for each (String^ n in ws == nullptr ? gcnew List<String^>() : ws->Notes) output->Append("Tools", "CCS workspace: " + n);
            if (names->Count == 0 || MessageBox::Show(this, said + "\n\nAdd all of them to the current workspace?", "Import CCS Project",
                                                      MessageBoxButtons::YesNo, MessageBoxIcon::Question) != WF::DialogResult::Yes) return;
            if (workspace == nullptr) SetWorkspace(Workspace::ForSingleProject(CcsProjectReader::Read(ws->Projects[0]->Location, settings->Env->CcsCompilerRoot())));
            for each (CcsWorkspaceMember^ m in ws->Projects)
            {
                try
                {
                    GrideProject^ p = CcsProjectReader::Read(m->Location, settings->Env->CcsCompilerRoot());
                    if (workspace->AddProject(p)) output->Append("Tools", "Imported CCS project " + p->Name + " (read-only)");
                }
                catch (Exception^ ex) { output->Append("Tools", "CCS project " + m->Name + ": " + ex->Message); }
            }
            if (!workspace->IsTemporary) SaveWorkspace();
            RefreshProjectViews();
            ReportCcsProjects();
            return;
        }
        if (!CcsProjectReader::IsCcsProject(dlg->SelectedPath))
        {
            MessageBox::Show(this, "No .project / .ccsproject found in\n" + dlg->SelectedPath, "Import CCS Project",
                             MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        if (workspace != nullptr && !workspace->IsTemporary &&
            MessageBox::Show(this, "Add the CCS project to the current workspace?\n(No = open it on its own)", "Import CCS Project",
                             MessageBoxButtons::YesNo, MessageBoxIcon::Question) == WF::DialogResult::Yes)
        {
            try
            {
                GrideProject^ p = CcsProjectReader::Read(dlg->SelectedPath, settings->Env->CcsCompilerRoot());
                workspace->AddProject(p);
                SaveWorkspace();
                RefreshProjectViews();
                output->Append("Tools", "Imported CCS project " + p->Name + " (read-only)");
                for each (String^ line in p->Ccs->ReportLines) output->Append("Tools", line);
            }
            catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Import CCS Project", MessageBoxButtons::OK, MessageBoxIcon::Error); }
            return;
        }
        OpenPath(dlg->SelectedPath);
    }

    void MainForm::FileClose() { docs->Close(docs->Active); }

    void MainForm::FileCloseWorkspace() { CloseWorkspace(); }

    void MainForm::FileSave()
    {
        EditorDocument^ d = docs->Active;
        if (d != nullptr && docs->Save(d))
        {
            AddRecentFile(d->FilePath);
            SetStatus("Saved " + d->FilePath);
        }
    }

    void MainForm::FileSaveAs()
    {
        EditorDocument^ d = docs->Active;
        if (d != nullptr && docs->SaveAs(d)) AddRecentFile(d->FilePath);
    }

    void MainForm::FileSaveAll()
    {
        docs->SaveAll();
        SaveWorkspace();
        SettingsManager::Save(settings);
        SetStatus("All files saved");
    }

    // creates a .pro inside an existing folder of sources
    void MainForm::FileImportFolder()
    {
        FolderBrowserDialog^ dlg = gcnew FolderBrowserDialog();
        dlg->Description = "Select a folder with existing C90 / C++11 / Shalimar sources";
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        String^ dir = dlg->SelectedPath;
        String^ name = Path::GetFileName(dir)->Replace(" ", "_");
        String^ pro = Path::Combine(dir, name + ".pro");
        if (File::Exists(pro)) { OpenPath(pro); return; }

        GrideProject^ p = gcnew GrideProject();
        p->FilePath = pro;
        p->Name = name;
        p->Template = "Imported";
        p->Targets->Add(Target::Windows);
        p->Targets->Add(Target::C6747);
        int c = 0, cpp = 0, shl = 0;
        for each (String^ f in Directory::GetFiles(dir, "*.*", SearchOption::AllDirectories))
        {
            String^ e = Path::GetExtension(f)->ToLowerInvariant();
            if (e != ".c" && e != ".h" && e != ".cpp" && e != ".hpp" && e != ".shl" && e != ".asm" && e != ".cmd") continue;
            String^ rel = PathUtil::MakeRelative(dir, f);
            if (rel->StartsWith("out/") || rel->StartsWith("obj/") || rel->StartsWith(".")) continue;
            String^ folder = Path::GetDirectoryName(rel->Replace(L'/', L'\\'))->Replace(L'\\', L'/');
            if (String::IsNullOrEmpty(folder)) folder = GrideProject::DefaultFolderFor(f);
            p->AddFile(f, folder);
            if (e == ".c") c++; else if (e == ".cpp") cpp++; else if (e == ".shl") shl++;
        }
        p->Lang = cpp > c && cpp >= shl ? Language::Cpp11 : (shl > c ? Language::Shalimar : Language::C90);
        // no configuration is stored for it: the defaults are what a project without one has (2026-12-16)
        p->Save();
        output->Append("Tools", String::Format("Created {0} with {1} file(s)", pro, p->AllFiles()->Count));
        if (workspace != nullptr && !workspace->IsTemporary)
        {
            workspace->AddProject(p);
            SaveWorkspace();
            RefreshProjectViews();
        }
        else OpenPath(pro);
    }

    void MainForm::FileExportZip()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr) return;
        SaveFileDialog^ dlg = gcnew SaveFileDialog();
        dlg->Filter = "ZIP archive (*.zip)|*.zip";
        dlg->FileName = p->Name + ".zip";
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        try
        {
            if (File::Exists(dlg->FileName)) File::Delete(dlg->FileName);
            ZipArchive^ zip = ZipFile::Open(dlg->FileName, ZipArchiveMode::Create);
            int n = 0;
            try
            {
                if (!p->IsCcs && File::Exists(p->FilePath))
                {
                    ZipFileExtensions::CreateEntryFromFile(zip, p->FilePath, p->Name + "/" + Path::GetFileName(p->FilePath));
                    n++;
                }
                for each (String^ f in p->AllFiles())
                {
                    if (!File::Exists(f)) continue;
                    String^ rel = p->ToRelative(f);
                    if (Path::IsPathRooted(rel)) rel = "external/" + Path::GetFileName(f);
                    ZipFileExtensions::CreateEntryFromFile(zip, f, p->Name + "/" + rel);
                    n++;
                }
            }
            finally { delete zip; }     // always release the .zip file
            SetStatus(String::Format("Exported {0} file(s) to {1}", n, dlg->FileName));
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Export", MessageBoxButtons::OK, MessageBoxIcon::Error); }
    }

    void MainForm::FilePageSetup()
    {
        PageSetupDialog^ dlg = gcnew PageSetupDialog();
        dlg->Document = printDoc;
        dlg->ShowDialog(this);
    }

    void MainForm::FilePrint()
    {
        EditorDocument^ d = docs->Active;
        if (d == nullptr) return;
        PrintDialog^ dlg = gcnew PrintDialog();
        dlg->Document = printDoc;
        dlg->UseEXDialog = true;
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        printLines = d->Editor->GetText()->Split(L'\n');
        printIndex = 0;
        printPage = 1;
        printDoc->DocumentName = d->Title;
        try { printDoc->Print(); }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Print", MessageBoxButtons::OK, MessageBoxIcon::Error); }
    }

    void MainForm::OnPrintPage(Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e)
    {
        SD::Font^ f = gcnew SD::Font("Consolas", 9.0f);
        SD::Font^ hf = gcnew SD::Font("Segoe UI", 8.0f, FontStyle::Bold);
        try
        {
            float y = (float)e->MarginBounds.Top;
            float lh = f->GetHeight(e->Graphics);
            e->Graphics->DrawString(String::Format("{0}    page {1}", printDoc->DocumentName, printPage), hf, Brushes::Black,
                                    (float)e->MarginBounds.Left, y - 2 * lh);
            while (printIndex < printLines->Length && y + lh < e->MarginBounds.Bottom)
            {
                String^ text = String::Format("{0,5}  {1}", printIndex + 1, printLines[printIndex]->Replace("\t", "    "));
                e->Graphics->DrawString(text, f, Brushes::Black, (float)e->MarginBounds.Left, y);
                y += lh;
                printIndex++;
            }
        }
        finally { delete f; delete hf; }
        printPage++;
        e->HasMorePages = printIndex < printLines->Length;
    }

    void MainForm::FileExit() { Close(); }

    void MainForm::FileOpenSelected()
    {
        String^ f = explorer->SelectedFile;
        if (f != nullptr) OpenDocument(f, 0);
    }

    // =========================================================================
    //  Project menu
    // =========================================================================
    void MainForm::ProjectAddNewItem()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr || (p->IsReadOnly && !p->TakesCcsEdits)) return;
        NewItemDialog^ dlg = gcnew NewItemDialog(p);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        String^ path = dlg->FilePath;
        try
        {
            PathUtil::EnsureDirectory(Path::GetDirectoryName(path));
            if (!File::Exists(path)) File::WriteAllText(path, ProjectTemplates::ItemContent(Path::GetFileName(path), p->Lang), gcnew UTF8Encoding(false));
            p->AddFile(path, dlg->Folder);
            p->Save();
            KeepCcsEdits(p);
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Add New Item", MessageBoxButtons::OK, MessageBoxIcon::Error); return; }
        RefreshProjectViews();
        explorer->Reveal(path);
        OpenDocument(path, 0);
    }

    void MainForm::ProjectAddExisting()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr || (p->IsReadOnly && !p->TakesCcsEdits)) return;
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Add Existing Item - " + p->Name;
        dlg->Multiselect = true;
        dlg->InitialDirectory = p->ProjectDir;
        dlg->Filter = DocumentManager::FileFilter();
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        NodeInfo^ n = explorer->Selected;
        String^ folder = nullptr;
        if (n != nullptr && n->Kind == NodeKind::Folder) folder = n->Folder;
        int added = 0;
        for each (String^ f in dlg->FileNames) if (p->AddFile(f, folder)) added++;
        p->Save();
        KeepCcsEdits(p);
        RefreshProjectViews();
        SetStatus(String::Format("Added {0} file(s) to {1}", added, p->Name));
    }

    void MainForm::ProjectNewFolder()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr || p->IsReadOnly) return;
        InputDialog^ dlg = gcnew InputDialog("New Folder", "Folder name", "NewFolder");
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        String^ name = dlg->Value->Replace(L'\\', L'/');
        p->GetOrAddFolder(name);
        try { PathUtil::EnsureDirectory(p->ToAbsolute(name)); } catch (Exception^) { }
        p->Save();
        RefreshProjectViews();
    }

    void MainForm::ProjectRemoveItem()
    {
        String^ f = explorer->SelectedFile;
        GrideProject^ p = explorer->SelectedProject;
        if (f == nullptr || p == nullptr) return;
        if (p->IsReadOnly && !p->TakesCcsEdits) { MessageBox::Show(this, (p->IsVs ? "Visual Studio" : "CCS") + " projects are read-only in GRIDE.", "Remove"); return; }
        if (MessageBox::Show(this, "Remove " + Path::GetFileName(f) + " from " + p->Name + "?\n(The file stays on disk.)", "Remove",
                             MessageBoxButtons::OKCancel, MessageBoxIcon::Question) != WF::DialogResult::OK) return;
        p->RemoveFile(f);
        p->Save();
        KeepCcsEdits(p);
        RefreshProjectViews();
    }

    void MainForm::ProjectRename() { explorer->BeginRename(); }

    void MainForm::ProjectExclude()
    {
        String^ f = explorer->SelectedFile;
        GrideProject^ p = explorer->SelectedProject;
        if (f == nullptr || p == nullptr) return;
        // a CCS project leaves a file out of the active configuration, as CCS does
        if (p->TakesCcsEdits)
        {
            p->SetExcludedIn(f, CurrentConfig(), !p->IsExcludedIn(f, CurrentConfig()));
            KeepCcsEdits(p);
            RefreshProjectViews();
            return;
        }
        if (p->IsReadOnly) return;
        p->SetExcluded(f, !p->IsExcluded(f));
        p->Save();
        RefreshProjectViews();
    }

    void MainForm::ProjectAddProject()
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Add Project to Workspace";
        dlg->Filter = "GRIDE project (*.pro)|*.pro|CCS 7.4 / 5.5 project (.project;.ccsproject)|.project;.ccsproject|CCS 3.x project (*.pjt)|*.pjt|Visual Studio project (*.vcxproj;*.vcproj)|*.vcxproj;*.vcproj";
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        try
        {
            GrideProject^ p = PathUtil::HasExtension(dlg->FileName, ".pro") || PathUtil::HasExtension(dlg->FileName, ".pjt") ? GrideProject::Load(dlg->FileName)
                            : VsProjectReader::IsVsProject(dlg->FileName) ? VsProjectReader::Read(dlg->FileName, workspace == nullptr ? nullptr : workspace->SolutionPath)
                            : CcsProjectReader::Read(dlg->FileName, settings->Env->CcsCompilerRoot());
            if (workspace == nullptr) { SetWorkspace(Workspace::ForSingleProject(p)); return; }
            if (!workspace->AddProject(p)) { MessageBox::Show(this, "That project is already in the workspace.", "GRIDE"); return; }
            SaveWorkspace();
            RefreshProjectViews();
            if (p->IsImported) ReportCcsProjects();
        }
        catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Add Project", MessageBoxButtons::OK, MessageBoxIcon::Error); }
    }

    void MainForm::ProjectRemoveProject()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr) return;
        // other projects use it (4.9): "filters and report use window. Remove it and their references to it?"
        List<GrideProject^>^ users = workspace->Graph()->UsersOf(p);
        String^ question = users->Count == 0 ? "Remove project '" + p->Name + "' from the workspace?\n(Its files stay on disk.)"
                         : ProjectGraph::NamesAnd(users) + (users->Count == 1 ? " uses " : " use ") + p->Name + ". Remove it and their references to it?";
        if (MessageBox::Show(this, question, "GRIDE", MessageBoxButtons::OKCancel, MessageBoxIcon::Question) != WF::DialogResult::OK) return;
        for each (EditorDocument^ d in gcnew List<EditorDocument^>(docs->Documents))
            if (d->Project == p && !docs->Close(d)) return;
        workspace->RemoveProject(p);
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::ProjectSetStartup()
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr) return;
        workspace->StartupName = p->Name;
        workspace->IsDirty = true;
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::ProjectDependencies()
    {
        DependenciesDialog^ dlg = gcnew DependenciesDialog(workspace, ContextProject());
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        SaveWorkspace();
        RefreshProjectViews();
    }

    // "This project of the workspace is no longer there: ... Remove it from the workspace?" Yes: the entry dropped and
    // the references to it taken out of the projects that had them, which are named in Output; No: kept as read, the
    // tree shows it in grey. True where it was dropped.
    bool MainForm::AskMissing(MissingProject^ m)
    {
        Workspace^ w = workspace;
        if (w == nullptr || m == nullptr) return false;
        if (MessageBox::Show(this, Workspace::MissingQuestion(m), "GRIDE", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != WF::DialogResult::Yes) return false;
        List<GrideProject^>^ changed = w->DropMissing(m);
        output->Append("Tools", "Workspace: " + m->Name + " removed" + (changed->Count > 0 ? " - its references taken out of " + ProjectGraph::NamesAnd(changed) : String::Empty));
        SaveWorkspace();
        return true;
    }

    void MainForm::OnExplorerMissing(Object^ sender, EventArgs^ e) { ProjectRemoveMissing(); }

    void MainForm::ProjectRemoveMissing()
    {
        NodeInfo^ n = explorer->Selected;
        if (n == nullptr || n->Kind != NodeKind::MissingProject || n->Missing == nullptr) return;
        if (AskMissing(n->Missing)) RefreshProjectViews();
    }

    // the names a prebuilt library's files may use, for the tree: as the active configuration's build would know them
    NamedPaths^ MainForm::PrebuiltNames(GrideProject^ p)
    {
        Workspace^ w = BuildSpace();
        return engine->NamesFor(p, CurrentConfig(), CurrentTarget(), w == nullptr ? p->ProjectDir : w->Directory);
    }

    // **Prebuilt libraries** (4.6, 4.9): Project > Add Prebuilt Library, and a prebuilt library's Edit and Remove in
    // the tree - the .pro written at OK
    void MainForm::ProjectAddPrebuilt()
    {
        GrideProject^ p = ContextProject();
        if (p != nullptr && CanAddPrebuilt()) ShowPrebuiltDialog(p, nullptr);
    }

    void MainForm::ProjectEditPrebuilt()
    {
        NodeInfo^ n = explorer->Selected;
        if (n != nullptr && n->Kind == NodeKind::Prebuilt && HasSelectedPrebuilt()) ShowPrebuiltDialog(n->Project, n->Prebuilt);
    }

    void MainForm::OnExplorerPrebuilt(Object^ sender, EventArgs^ e) { ProjectEditPrebuilt(); }

    void MainForm::ShowPrebuiltDialog(GrideProject^ p, PrebuiltLibrary^ b)
    {
        Workspace^ w = BuildSpace();
        String^ dir = w == nullptr ? p->ProjectDir : w->Directory;
        PrebuiltLibraryDialog^ dlg = gcnew PrebuiltLibraryDialog(p, b, dir, engine->NamedFolders(p, CurrentConfig(), CurrentTarget(), dir), PrebuiltNames(p));
        if (dlg->ShowDialog(this) != WF::DialogResult::OK || dlg->Result == nullptr) return;
        int at = b == nullptr ? -1 : p->Prebuilt->IndexOf(b);
        if (at >= 0) p->Prebuilt[at] = dlg->Result;
        else p->Prebuilt->Add(dlg->Result);
        p->IsDirty = true;
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::ProjectRemovePrebuilt()
    {
        NodeInfo^ n = explorer->Selected;
        if (n == nullptr || n->Kind != NodeKind::Prebuilt || !HasSelectedPrebuilt()) return;
        if (MessageBox::Show(this, "Remove the prebuilt library '" + n->Prebuilt->Name + "' from " + n->Project->Name + "?\n(Its files stay on disk.)", "GRIDE",
                             MessageBoxButtons::OKCancel, MessageBoxIcon::Question) != WF::DialogResult::OK) return;
        n->Project->Prebuilt->Remove(n->Prebuilt);
        n->Project->IsDirty = true;
        SaveWorkspace();
        RefreshProjectViews();
    }

    // **A reference in the tree** (4.9): Go to Project; Link / Build Order Only; Remove Reference - the project that holds
    // it is written at once, as the Dependencies dialog writes it
    void MainForm::ProjectGoToReference()
    {
        NodeInfo^ n = SelectedReference();
        if (n != nullptr && n->Used != nullptr) explorer->RevealProject(n->Used);
    }

    void MainForm::ProjectReferenceLink() { SetReferenceLink(true); }
    void MainForm::ProjectReferenceOrderOnly() { SetReferenceLink(false); }

    void MainForm::SetReferenceLink(bool link)
    {
        NodeInfo^ n = SelectedReference();
        if (n == nullptr || !CanLinkReference()) return;
        GrideProject^ p = n->Project;
        if (n->Reference != nullptr) n->Reference->Link = link;
        else if (n->Used != nullptr)
        {
            // a dependsOn name becomes a reference
            for (int i = p->DependsOn->Count - 1; i >= 0; i--)
                if (String::Compare(p->DependsOn[i], n->Used->Name, true) == 0) p->DependsOn->RemoveAt(i);
            p->References->Add(gcnew ProjectReference(ProjectGraph::RelativePath(p, n->Used), link));
        }
        p->IsDirty = true;
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::ProjectRemoveReference()
    {
        NodeInfo^ n = SelectedReference();
        if (n == nullptr) return;
        GrideProject^ p = n->Project;
        if (n->Reference != nullptr) p->References->Remove(n->Reference);
        else if (n->Used != nullptr || n->MissingName != nullptr)
        {
            String^ name = n->Used != nullptr ? n->Used->Name : n->MissingName;
            for (int i = p->DependsOn->Count - 1; i >= 0; i--)
                if (String::Compare(p->DependsOn[i], name, true) == 0) p->DependsOn->RemoveAt(i);
        }
        p->IsDirty = true;
        // a project Black does not write keeps its order in the workspace's entry
        if (p->IsImported) workspace->IsDirty = true;
        SaveWorkspace();
        RefreshProjectViews();
    }

    void MainForm::ProjectBuildOrder()
    {
        TextDialog^ dlg = gcnew TextDialog("Build Order", BuildOrderText(workspace));
        dlg->ShowDialog(this);
    }

    // **Build Order** (4.9): the order with each project's kind and level - "1.  fir  (library)" - and what it uses; a
    // ring is shown as the error it is
    String^ MainForm::BuildOrderText(Workspace^ w)
    {
        StringBuilder^ sb = gcnew StringBuilder();
        ProjectGraph^ g = w->Graph();
        String^ config = w->ActiveConfig;
        List<String^>^ rings = g->Rings();
        for each (String^ r in rings) sb->AppendLine("error: " + r + " - none of these is built");
        if (rings->Count > 0) sb->AppendLine();
        sb->AppendLine("Projects are built in this order (what each uses first):");
        sb->AppendLine();
        int i = 1;
        for each (GrideProject^ p in g->Order())
        {
            sb->AppendFormat("{0,3}.  {1}  ({2})    level {3}", i++, p->Name, ProjectGraph::KindWord(p, config), g->LevelOf(p));
            List<String^>^ uses = gcnew List<String^>();
            for each (ProjectUse^ u in g->UsesOf(p)) uses->Add(u->Project->Name + (ProjectGraph::UseWord(u, config) == "library" ? String::Empty : " - build order only"));
            if (uses->Count > 0) sb->Append("    uses " + String::Join(", ", uses));
            sb->AppendLine();
        }
        return sb->ToString();
    }

    void MainForm::ProjectRefreshCcs()
    {
        if (workspace == nullptr) return;
        int refreshed = 0;
        for (int i = 0; i < workspace->Projects->Count; i++)
        {
            GrideProject^ p = workspace->Projects[i];
            if (!p->IsImported && !p->IsCcs3) continue;
            try
            {
                GrideProject^ again;
                if (p->IsCcs3) again = GrideProject::Load(p->FilePath);     // a .pjt, and the changes beside it read again
                else if (p->IsVs)
                {
                    again = VsProjectReader::Read(p->FilePath, p->Vs == nullptr ? nullptr : p->Vs->SolutionPath);
                    again->Vs->SolutionFolder = p->Vs == nullptr ? String::Empty : p->Vs->SolutionFolder;
                }
                else again = CcsProjectReader::Read(p->ProjectDir, settings->Env->CcsCompilerRoot());
                // its order before other projects is the workspace's (its entry's "dependsOn"), not in its files
                for each (String^ n in p->DependsOn) if (!again->DependsOn->Contains(n)) again->DependsOn->Add(n);
                // what GRIDE keeps for it (the workspace's entry) is not in the files read again
                again->Toolchain = p->Toolchain;
                for each (KeyValuePair<String^, String^> kv in p->FolderToolchains) again->FolderToolchains[kv.Key] = kv.Value;
                again->ProgramArgs = gcnew List<String^>(p->ProgramArgs);
                again->EmulateOnly = p->EmulateOnly;
                // and GRIDE's changes, laid over what the CCS files say now: the file beside it, read again by
                // ReportCcsProjects - or this model's, where they could not be written there
                if (again->TakesCcsEdits && p->CcsEditsUnkept)
                {
                    CcsEdits::Apply(again, CcsEdits::Of(p));
                    again->CcsEditsRead = true;
                    again->CcsEditsUnkept = true;
                }
                again->IsDirty = false;
                workspace->Projects[i] = again;
                refreshed++;
            }
            catch (Exception^ ex) { output->Append("Tools", "Refresh " + p->Name + ": " + ex->Message); }
        }
        for each (EditorDocument^ d in docs->Documents)
            if (!d->IsUntitled) d->Project = workspace->FindProjectForFile(d->FilePath);
        RefreshProjectViews();
        ReportCcsProjects();
        SetStatus(String::Format("Refreshed {0} imported project(s)", refreshed));
    }

    void MainForm::ProjectOpenFolder()
    {
        String^ target = explorer->SelectedFile;
        if (target == nullptr)
        {
            GrideProject^ p = ContextProject();
            if (p != nullptr) target = p->ProjectDir;
            else if (workspace != nullptr) target = workspace->Directory;
        }
        if (target == nullptr) return;
        if (File::Exists(target)) System::Diagnostics::Process::Start("explorer.exe", "/select,\"" + target + "\"");
        else if (Directory::Exists(target)) System::Diagnostics::Process::Start("explorer.exe", "\"" + target + "\"");
    }

    void MainForm::ProjectShowProperties() { ShowProjectProperties(nullptr); }

    // the Compiler Options dialog: the project's options, per configuration
    void MainForm::ProjectCompilerOptions() { ShowProjectProperties(ProjectPropertiesDialog::CompilerOptionsTab); }

    void MainForm::ShowProjectProperties(String^ tab)
    {
        GrideProject^ p = ContextProject();
        if (p == nullptr) return;
        ProjectPropertiesDialog^ dlg = gcnew ProjectPropertiesDialog(p, workspace, CurrentConfig(), CurrentTarget(), tab);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        if (p->IsCcs || p->IsCcs3) RememberCcsState(p);
        KeepImportedState(p);
        // a library named there that lnk6x would refuse (a COFF one) is said at once; nothing is held back
        List<String^>^ libs = gcnew List<String^>(p->Libraries);
        BuildConfiguration^ active = p->ConfigurationFor(CurrentConfig(), CurrentTarget());
        if (active != nullptr) for each (String^ l in active->Libs) if (!libs->Contains(l)) libs->Add(l);
        if (CurrentTarget() == Target::C6747 || p->IsCcs || p->IsCcs3)
            for each (String^ problem in LibraryArchive::Problems(p, libs)) { output->Append("Build", "warning: " + problem); SetStatus(problem); }
        RefreshProjectViews();
    }
}}
