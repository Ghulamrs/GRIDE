// =============================================================================
//  Workspace.h - a group of projects (.grws JSON), like a Visual Studio .sln
//
//  {
//    "gride": "1.0", "type": "workspace", "name": "cppparse",
//    "projects": [ { "path": "cppparse/cppparse.vcxproj", "kind": "vs", "readOnly": true, "solution": "cppparse.sln",
//                    "toolchain": "cl", "programArgs": ["--health", "."] } ],
//    "solution": "cppparse.sln",
//    "startup": "cppparse", "activeConfig": "Release", "activeTarget": "Windows"
//  }
//  A project read from Visual Studio's or CCS's files ("vs", "ccs7") is never written; what
//  GRIDE keeps for it - the compiler word, the folders' own, the program's arguments,
//  emulateOnly - is kept in its entry here.
//  "breakpoints" keeps each file's breakpoint lines, "breakpointConditions" (WP3.3, written only when there is one)
//  the conditions some of them have: { "main.c": { "22": "i == 7" } }.
//
//  **The workspace of Setup 1.10.47** (the workspace design's 4.1, 4.8, 4.9): the graph is not stored here - it is
//  what the .pro files' "references" say (ProjectGraph.h). The list always holds the whole graph: a .pro a project
//  references that the list does not name is taken in when the workspace opens, and said. An entry whose project is
//  not there, or does not read, is kept as it was read (Missing) - the window asks whether to remove it - where it was
//  lost at the next save. An imported project's "dependsOn" is kept in its entry, and a Visual Studio solution's
//  ProjectReference orders its projects as its ProjectDependencies do.
// =============================================================================
#pragma once
#include "GrideProject.h"
#include "CcsProjectReader.h"
#include "CcsEdits.h"
#include "VsProjectReader.h"
#include "ProjectGraph.h"
#include "../Services/SessionText.h"

namespace Gride { namespace Model {

    using namespace Gride::Core;

    // an entry of the .grws whose project is not there, or does not read: kept as it was read, written back where it
    // stood, shown in the tree as "(missing)"
    public ref class MissingProject
    {
    public:
        MissingProject(JsonValue^ entry, String^ path, String^ written, String^ why, bool notThere, int index)
        {
            Entry = entry; FilePath = path; Written = written; Why = why; NotThere = notThere; Index = index;
        }
        property JsonValue^ Entry;      // the entry as read
        property String^ FilePath;      // its project file, full path
        property String^ Written;       // its "path" as written
        property String^ Why;           // why it did not load
        property bool NotThere;         // the file is not there (else it does not read)
        property int Index;             // its place in the list as read
        property String^ Name { String^ get() { return Path::GetFileNameWithoutExtension(FilePath->TrimEnd(L'\\', L'/')); } }
    };

    public ref class Workspace
    {
    public:
        Workspace()
        {
            Name = "Workspace";
            Projects = gcnew List<GrideProject^>();
            LoadErrors = gcnew List<String^>();
            LoadNotes = gcnew List<String^>();
            Missing = gcnew List<MissingProject^>();
            StartupName = String::Empty;
            ActiveConfig = "Debug";
            ActiveTarget = Target::Windows;
            IsTemporary = false;
            IsDirty = false;
            Breakpoints = gcnew Dictionary<String^, SortedSet<int>^>(StringComparer::OrdinalIgnoreCase);
            BreakpointConditions = Gride::Services::BreakConditions::Make();
            SolutionPath = String::Empty;
            SolutionFolders = gcnew List<String^>();
            SolutionItems = gcnew Dictionary<String^, List<String^>^>();
        }

        // a Visual Studio solution opened as a workspace: the .sln, its solution folders ("Libs/Inner",
        // outer ones first) and the files they hold (absolute), which the explorer shows under them
        property String^ SolutionPath;
        property List<String^>^ SolutionFolders;
        property Dictionary<String^, List<String^>^>^ SolutionItems;

        // the solution's C++ projects read-only, their dependencies by GUID, the solution folders and
        // items; a project that cannot be read, and every non-C++ project, is a line in LoadErrors
        static Workspace^ ForSolution(VsSolution^ s)
        {
            Workspace^ w = gcnew Workspace();
            w->Name = s->Name;
            w->FilePath = Path::Combine(s->Dir, s->Name + ".grws");
            w->IsTemporary = true;
            w->SolutionPath = s->Path;
            w->ActiveTarget = Target::Windows;
            for each (String^ f in s->FolderPaths()) w->SolutionFolders->Add(f);
            for each (VsSolutionEntry^ e in s->Entries)
            {
                if (!e->IsFolder || e->Items->Count == 0) continue;
                String^ chain = s->FolderPathOf(e);
                String^ own = chain->Length > 0 ? chain + "/" + e->Name : e->Name;
                if (!w->SolutionItems->ContainsKey(own)) w->SolutionItems[own] = gcnew List<String^>();
                w->SolutionItems[own]->AddRange(e->Items);
            }
            Dictionary<String^, GrideProject^>^ byGuid = gcnew Dictionary<String^, GrideProject^>();
            for each (VsSolutionEntry^ e in s->CppProjects())
            {
                try
                {
                    GrideProject^ p = VsProjectReader::Read(e->Path, s->Path);
                    if (p->Name->Length == 0 || String::Compare(p->Name, Path::GetFileNameWithoutExtension(e->Path), true) == 0) p->Name = e->Name;
                    p->Vs->SolutionFolder = s->FolderPathOf(e);
                    w->Projects->Add(p);
                    byGuid[e->Guid] = p;
                }
                catch (Exception^ ex) { w->LoadErrors->Add(e->RelativePath + ": " + ex->Message); }
            }
            for each (VsSolutionEntry^ e in s->CppProjects())
            {
                GrideProject^ p;
                if (!byGuid->TryGetValue(e->Guid, p)) continue;
                for each (String^ dep in e->Dependencies)
                {
                    GrideProject^ d;
                    if (byGuid->TryGetValue(dep, d) && d != p && !p->DependsOn->Contains(d->Name)) p->DependsOn->Add(d->Name);
                }
                // a ProjectReference of the .vcxproj orders the builds as the solution's ProjectDependencies do (1.10.47):
                // build order only - its library is not linked through GRIDE's model (the design's 4.10)
                if (p->Vs != nullptr && p->Vs->Reading != nullptr)
                    for each (String^ rel in p->Vs->Reading->ProjectReferences)
                    {
                        GrideProject^ d = ProjectGraph::FindByPath(w->Projects, PathUtil::MakeAbsolute(p->ProjectDir, rel));
                        if (d != nullptr && d != p && !p->DependsOn->Contains(d->Name)) p->DependsOn->Add(d->Name);
                    }
            }
            for each (String^ n in s->Notes) w->LoadErrors->Add(n);
            w->StartupName = w->Projects->Count > 0 ? w->Projects[0]->Name : String::Empty;
            w->IsDirty = false;
            return w;
        }

        property String^ FilePath;
        property String^ Name;
        property List<GrideProject^>^ Projects;
        property List<String^>^ LoadErrors;
        // what opening it did besides, for the Output pane: "fir added - filters uses it"
        property List<String^>^ LoadNotes;
        // the entries whose project is not there or does not read, kept as they were read (4.9)
        property List<MissingProject^>^ Missing;
        property String^ StartupName;
        property String^ ActiveConfig;
        property Target ActiveTarget;
        property bool IsTemporary;       // opened from a single .pro - not yet saved as .grws
        property bool IsDirty;
        // full path -> 1-based lines; shared with the editors and the debugger
        property Dictionary<String^, SortedSet<int>^>^ Breakpoints;
        // a breakpoint's condition by BreakConditions::Key(full path, line) (WP3.3); shared with the Breakpoints pane
        // and the debugger
        property Dictionary<String^, String^>^ BreakpointConditions;

        property String^ Directory
        {
            String^ get() { return String::IsNullOrEmpty(FilePath) ? String::Empty : Path::GetDirectoryName(FilePath); }
        }

        property GrideProject^ StartupProject
        {
            GrideProject^ get()
            {
                GrideProject^ p = FindProject(StartupName);
                if (p == nullptr && Projects->Count > 0) p = Projects[0];
                return p;
            }
        }

        GrideProject^ FindProject(String^ name)
        {
            if (String::IsNullOrEmpty(name)) return nullptr;
            for each (GrideProject^ p in Projects)
                if (String::Compare(p->Name, name, true) == 0) return p;
            return nullptr;
        }

        // a project by its file, whatever the case of the path
        GrideProject^ FindProjectByPath(String^ path) { return ProjectGraph::FindByPath(Projects, path); }

        // the graph of the projects as the model holds them now
        ProjectGraph^ Graph() { return gcnew ProjectGraph(Projects); }

        GrideProject^ FindProjectForFile(String^ abs)
        {
            for each (GrideProject^ p in Projects)
                if (p->ContainsFile(abs)) return p;
            return nullptr;
        }

        bool AddProject(GrideProject^ p)
        {
            for each (GrideProject^ x in Projects)
                if (PathUtil::SamePath(x->FilePath, p->FilePath)) return false;
            Projects->Add(p);
            if (String::IsNullOrEmpty(StartupName)) StartupName = p->Name;
            IsDirty = true;
            return true;
        }

        // the project out of the list, and the references to it out of the projects that had them (the window asks
        // first when there are any: ProjectGraph::UsersOf); returns those projects
        List<GrideProject^>^ RemoveProject(GrideProject^ p)
        {
            ProjectGraph^ g = Graph();
            List<GrideProject^>^ users = g->UsersOf(p);
            for each (GrideProject^ u in users) g->Set(u, p, false, false);
            g->Apply();
            // a reference by path to it that the graph did not hold (two entries of one file) goes too
            for each (GrideProject^ x in Projects)
                if (x != p && ProjectGraph::TakesReferences(x))
                    for (int i = x->References->Count - 1; i >= 0; i--)
                        if (PathUtil::SamePath(x->ReferencedPath(x->References[i]), p->FilePath)) { x->References->RemoveAt(i); x->IsDirty = true; }
            Projects->Remove(p);
            for each (GrideProject^ x in Projects) x->DependsOn->Remove(p->Name);
            if (String::Compare(StartupName, p->Name, true) == 0)
                StartupName = Projects->Count > 0 ? Projects[0]->Name : String::Empty;
            IsDirty = true;
            return users;
        }

        // projects ordered so that dependencies are built first: references by path and dependsOn names, the
        // block's order (ProjectGraph.h)
        List<GrideProject^>^ BuildOrder() { return Graph()->Order(); }

        // what one project reaches (recursively) followed by the project itself
        List<GrideProject^>^ BuildOrderFor(GrideProject^ root) { return Graph()->Order(root); }

        // **a dependsOn name that names no project** (F7) is said when the workspace opens, once a project: "x: dependsOn
        // 'y' names no project of the workspace - it orders nothing"; the tree shows it as "y  (missing)"
        void SayUnmatchedNames()
        {
            for each (GrideProject^ p in Projects)
                for each (String^ n in ProjectGraph::UnmatchedNames(Projects, p))
                    LoadErrors->Add(p->Name + ": dependsOn '" + n + "' names no project of the workspace - it orders nothing");
        }

        // **The list holds the whole graph** (4.8): a .pro that a project of the list references and the list does not
        // name is read and taken in, and said ("fir added - filters uses it"); one that is not there or does not read is
        // left to the build, which says so. True when one was taken in.
        bool TakeInReferences()
        {
            bool added = false;
            for (int i = 0; i < Projects->Count; i++)
            {
                GrideProject^ p = Projects[i];
                for each (ProjectReference^ r in ProjectGraph::Unresolved(Projects, p))
                {
                    String^ path = p->ReferencedPath(r);
                    if (String::IsNullOrEmpty(path) || !File::Exists(path) || FindProjectByPath(path) != nullptr) continue;
                    try
                    {
                        GrideProject^ q = GrideProject::Load(path);
                        Projects->Add(q);
                        LoadNotes->Add(q->Name + " added - " + p->Name + " uses it");
                        added = true;
                    }
                    catch (Exception^ ex) { LoadErrors->Add(r->Path + " (" + p->Name + " uses it): " + ex->Message); }
                }
            }
            if (added) IsDirty = true;
            return added;
        }

        // **The question's Yes** (4.9): a missing project's entry dropped, and the references to it taken out of the
        // projects that had them; returns those projects. No leaves the entry as it was read.
        List<GrideProject^>^ DropMissing(MissingProject^ m)
        {
            List<GrideProject^>^ changed = gcnew List<GrideProject^>();
            if (m == nullptr || !Missing->Remove(m)) return changed;
            for each (GrideProject^ x in Projects)
            {
                if (!ProjectGraph::TakesReferences(x)) continue;
                bool had = false;
                for (int i = x->References->Count - 1; i >= 0; i--)
                    if (PathUtil::SamePath(x->ReferencedPath(x->References[i]), m->FilePath)) { x->References->RemoveAt(i); had = true; }
                if (x->DependsOn->Remove(m->Name)) had = true;
                if (had) { x->IsDirty = true; changed->Add(x); }
            }
            IsDirty = true;
            return changed;
        }

        // the question asked of each missing project when the workspace opens, as the Welcome view asks of a missing
        // recent one
        static String^ MissingQuestion(MissingProject^ m)
        {
            return "This project of the workspace is no longer there:\n" + m->FilePath + "\nRemove it from the workspace?";
        }

        // ---- load / save --------------------------------------------------------
        // cgToolRoot is needed to expand ${CG_TOOL_ROOT} in CCS projects
        static Workspace^ Load(String^ path, String^ cgToolRoot)
        {
            JsonValue^ j = JsonParser::ParseFile(path);
            Workspace^ w = gcnew Workspace();
            w->FilePath = Path::GetFullPath(path);
            w->Name = j->GetString("name", Path::GetFileNameWithoutExtension(path));
            w->StartupName = j->GetString("startup", String::Empty);
            w->ActiveConfig = j->GetString("activeConfig", "Debug");
            w->ActiveTarget = TargetInfo::Parse(j->GetString("activeTarget", "Windows"));
            String^ sln = j->GetString("solution", String::Empty);
            if (sln->Length > 0) w->SolutionPath = PathUtil::MakeAbsolute(w->Directory, sln);
            if (j->Has("solutionFolders")) w->SolutionFolders = j->GetStringList("solutionFolders");
            JsonValue^ items = j->GetObject("solutionItems");
            if (items != nullptr)
                for each (String^ folder in items->KeyNames)
                {
                    List<String^>^ abs = gcnew List<String^>();
                    for each (String^ rel in items->GetStringList(folder)) abs->Add(PathUtil::MakeAbsolute(w->Directory, rel));
                    w->SolutionItems[folder] = abs;
                }

            JsonValue^ list = j->Get("projects");
            if (list != nullptr && list->IsArray)
                for (int i = 0; i < list->Count; i++)
                {
                    JsonValue^ e = list->At(i);
                    String^ rel = e->IsObject ? e->GetString("path", String::Empty) : e->AsString();
                    String^ kind = e->IsObject ? e->GetString("kind", "gride") : "gride";
                    if (String::IsNullOrWhiteSpace(rel)) continue;
                    String^ abs = PathUtil::MakeAbsolute(w->Directory, rel);
                    try
                    {
                        GrideProject^ p;
                        if (kind == "ccs7") p = CcsProjectReader::Read(abs, cgToolRoot);
                        else if (kind == "vs")
                        {
                            String^ own = e->GetString("solution", String::Empty);
                            p = VsProjectReader::Read(abs, own->Length > 0 ? PathUtil::MakeAbsolute(w->Directory, own) : w->SolutionPath);
                            p->Vs->SolutionFolder = e->GetString("solutionFolder", String::Empty);
                        }
                        else p = GrideProject::Load(abs);
                        if (p->IsImported) ReadImportedState(e, p);
                        w->Projects->Add(p);
                    }
                    catch (Exception^ ex)
                    {
                        // kept as it was read: the next save writes it back (1.10.46 and before dropped it)
                        bool notThere = !File::Exists(abs) && !System::IO::Directory::Exists(abs);
                        w->Missing->Add(gcnew MissingProject(e, abs, rel, ex->Message, notThere, i));
                        if (!notThere) w->LoadErrors->Add(rel + ": " + ex->Message + " - its entry is kept");
                    }
                }
            JsonValue^ bps = j->GetObject("breakpoints");
            if (bps != nullptr)
                for each (String^ rel in bps->KeyNames)
                {
                    SortedSet<int>^ lines = gcnew SortedSet<int>();
                    JsonValue^ arr = bps->Get(rel);
                    if (arr == nullptr || !arr->IsArray) continue;   // hand-edited / malformed entry
                    for (int i = 0; i < arr->Count; i++) lines->Add((int)arr->At(i)->AsNumber());
                    if (lines->Count > 0) w->Breakpoints[PathUtil::MakeAbsolute(w->Directory, rel)] = lines;
                }
            JsonValue^ conds = j->GetObject("breakpointConditions");
            if (conds != nullptr)
                for each (String^ rel in conds->KeyNames)
                {
                    JsonValue^ byLine = conds->Get(rel);
                    if (byLine == nullptr || !byLine->IsObject) continue;               // hand-edited / malformed entry
                    String^ abs = PathUtil::MakeAbsolute(w->Directory, rel);
                    for each (String^ ln in byLine->KeyNames)
                    {
                        int line = 0;
                        if (Int32::TryParse(ln, line) && line > 0)
                            Gride::Services::BreakConditions::Put(w->BreakpointConditions, abs, line, byLine->GetString(ln, String::Empty));
                    }
                }
            Gride::Services::BreakConditions::Prune(w->BreakpointConditions, w->Breakpoints);
            w->IsDirty = false;
            w->savedText = JsonWriter::Write(w->ToJson());
            // after the text as read: a project taken in is a change the next save writes
            w->TakeInReferences();
            w->SayUnmatchedNames();
            return w;
        }

        // wraps a single project (opened from .pro or CCS folder) in a workspace
        static Workspace^ ForSingleProject(GrideProject^ p)
        {
            Workspace^ w = gcnew Workspace();
            w->Name = p->Name;
            w->FilePath = Path::Combine(p->ProjectDir, p->Name + ".grws");
            w->Projects->Add(p);
            w->StartupName = p->Name;
            if (p->Targets->Count > 0) w->ActiveTarget = p->Targets[0];
            w->IsTemporary = true;
            // a lone .pro with references opens with its whole graph, itself active (4.8); nothing is written until saved
            w->TakeInReferences();
            w->IsDirty = false;
            return w;
        }

        // true when saving would write something different from the file as loaded / last saved
        // (breakpoints and the active configuration are edited without setting IsDirty)
        bool HasChanges()
        {
            if (IsDirty || IsTemporary || savedText == nullptr) return true;
            return !String::Equals(JsonWriter::Write(ToJson()), savedText);
        }

        void Save()
        {
            JsonValue^ j = ToJson();
            JsonWriter::WriteFile(FilePath, j);
            savedText = JsonWriter::Write(j);
            IsTemporary = false;
            IsDirty = false;
        }

        JsonValue^ ToJson()
        {
            JsonValue^ j = JsonValue::MakeObject();
            j->SetString("gride", "1.0");
            j->SetString("type", "workspace");
            j->SetString("name", Name);
            JsonValue^ list = JsonValue::MakeArray();
            for each (GrideProject^ p in Projects)
            {
                JsonValue^ e = JsonValue::MakeObject();
                if (p->IsCcs)
                {
                    e->SetString("path", PathUtil::MakeRelative(Directory, p->ProjectDir));
                    e->SetString("kind", "ccs7");
                    e->SetBool("readOnly", true);
                }
                else if (p->IsVs)
                {
                    e->SetString("path", PathUtil::MakeRelative(Directory, p->FilePath));
                    e->SetString("kind", "vs");
                    e->SetBool("readOnly", true);
                    if (p->Vs != nullptr && p->Vs->SolutionPath->Length > 0) e->SetString("solution", PathUtil::MakeRelative(Directory, p->Vs->SolutionPath));
                    if (p->Vs != nullptr && p->Vs->SolutionFolder->Length > 0) e->SetString("solutionFolder", p->Vs->SolutionFolder);
                }
                else e->SetString("path", PathUtil::MakeRelative(Directory, p->FilePath));
                if (p->IsImported) WriteImportedState(e, p);
                list->Add(e);
            }
            // an entry whose project is not there is written back as it was read, where it stood
            if (Missing->Count > 0)
            {
                JsonValue^ all = JsonValue::MakeArray();
                int next = 0, m = 0;
                List<MissingProject^>^ kept = gcnew List<MissingProject^>(Missing);
                kept->Sort(gcnew Comparison<MissingProject^>(&Workspace::ByIndex));
                for (int at = 0; next < list->Count || m < kept->Count; at++)
                {
                    if (m < kept->Count && (kept[m]->Index <= at || next >= list->Count)) all->Add(kept[m++]->Entry);
                    else all->Add(list->At(next++));
                }
                list = all;
            }
            j->SetValue("projects", list);
            if (SolutionPath->Length > 0) j->SetString("solution", PathUtil::MakeRelative(Directory, SolutionPath));
            if (SolutionFolders->Count > 0) j->SetList("solutionFolders", SolutionFolders);
            if (SolutionItems->Count > 0)
            {
                JsonValue^ items = JsonValue::MakeObject();
                for each (KeyValuePair<String^, List<String^>^> kv in SolutionItems)
                {
                    List<String^>^ rel = gcnew List<String^>();
                    for each (String^ abs in kv.Value) rel->Add(PathUtil::MakeRelative(Directory, abs));
                    items->SetList(kv.Key, rel);
                }
                j->SetValue("solutionItems", items);
            }
            j->SetString("startup", StartupName);
            j->SetString("activeConfig", ActiveConfig);
            j->SetString("activeTarget", TargetInfo::Name(ActiveTarget));
            JsonValue^ bps = JsonValue::MakeObject();
            for each (KeyValuePair<String^, SortedSet<int>^> kv in Breakpoints)
            {
                if (kv.Value->Count == 0) continue;
                JsonValue^ arr = JsonValue::MakeArray();
                for each (int l in kv.Value) arr->Add(JsonValue::FromNumber(l));
                bps->SetValue(PathUtil::MakeRelative(Directory, kv.Key), arr);
            }
            j->SetValue("breakpoints", bps);
            // the conditions, by file and line, only when there is one: a workspace without is written as before
            JsonValue^ conds = JsonValue::MakeObject();
            bool anyCondition = false;
            for each (KeyValuePair<String^, String^> kv in BreakpointConditions)
            {
                String^ file; int line;
                if (String::IsNullOrEmpty(kv.Value) || !Gride::Services::BreakConditions::Split(kv.Key, file, line)) continue;
                SortedSet<int>^ lines = nullptr;
                if (!Breakpoints->TryGetValue(file, lines) || lines == nullptr || !lines->Contains(line)) continue;
                String^ rel = PathUtil::MakeRelative(Directory, file);
                JsonValue^ byLine = conds->GetObject(rel);
                if (byLine == nullptr) { byLine = JsonValue::MakeObject(); conds->SetValue(rel, byLine); }
                byLine->SetString(line.ToString(), kv.Value);
                anyCondition = true;
            }
            if (anyCondition) j->SetValue("breakpointConditions", conds);
            return j;
        }

        // saves every writable project that changed
        void SaveProjects()
        {
            for each (GrideProject^ p in Projects)
                if (p->IsDirty && !p->IsReadOnly) p->Save();
        }

        // what GRIDE keeps for an imported project, whose own files are never written, in its entry:
        // each field only when it says something, so an entry without them is as before
        static void WriteImportedState(JsonValue^ e, GrideProject^ p)
        {
            if (!String::IsNullOrWhiteSpace(p->Toolchain) && String::Compare(p->Toolchain->Trim(), "auto", true) != 0) e->SetString("toolchain", p->Toolchain->Trim());
            if (p->FolderToolchains->Count > 0)
            {
                JsonValue^ ft = JsonValue::MakeObject();
                for each (KeyValuePair<String^, String^> kv in p->FolderToolchains) ft->SetString(kv.Key, kv.Value);
                e->SetValue("folderToolchains", ft);
            }
            if (p->ProgramArgs->Count > 0) e->SetList("programArgs", p->ProgramArgs);
            if (p->EmulateOnly) e->SetBool("emulateOnly", true);
            // its order before other projects, which its own files cannot say (a solution's, or the dialog's)
            if (p->DependsOn->Count > 0) e->SetList("dependsOn", p->DependsOn);
            // a CCS project's changes made in GRIDE are not here: they are in the file beside it (CcsEdits.h)
        }

        static void ReadImportedState(JsonValue^ e, GrideProject^ p)
        {
            p->Toolchain = e->GetString("toolchain", "auto");
            JsonValue^ ft = e->GetObject("folderToolchains");
            if (ft != nullptr)
                for each (String^ name in ft->KeyNames)
                {
                    String^ w = ft->GetString(name, String::Empty);
                    if (!String::IsNullOrWhiteSpace(w) && String::Compare(w->Trim(), "auto", true) != 0) p->FolderToolchains[name] = w->Trim();
                }
            if (e->Has("programArgs")) p->ProgramArgs = e->GetStringList("programArgs");
            p->EmulateOnly = e->GetBool("emulateOnly", false);
            // a solution's ProjectDependencies are read again from it; the entry's are what was kept beside them
            if (e->Has("dependsOn"))
                for each (String^ n in e->GetStringList("dependsOn"))
                    if (!p->DependsOn->Contains(n)) p->DependsOn->Add(n);
            p->IsDirty = false;
        }

    private:
        String^ savedText;      // JSON of the file as loaded / last saved

        static int ByIndex(MissingProject^ a, MissingProject^ b) { return a->Index.CompareTo(b->Index); }
    };
}}
