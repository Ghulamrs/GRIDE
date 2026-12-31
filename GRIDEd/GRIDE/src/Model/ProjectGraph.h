// =============================================================================
//  ProjectGraph.h - who uses whom among a workspace's projects (Setup 1.10.47, the workspace design's 4.3 and 4.8)
//
//  The graph as Black's model holds it, which may be ahead of the files: a .pro's "references" (by path) and any
//  project's "dependsOn" (by name: build order alone - what Black keeps for the projects it never writes, Visual
//  Studio's and CCS 7.4's). The tree, Project Dependencies, Build Order, Remove Project and the build's order ask it;
//  the dialog changes it in memory and writes it back with Apply. The order is the block's rule (common\compile\src\
//  graph.cpp): depth first, a project's references in the order written and its dependsOn names after them - stable,
//  so the same workspace always builds in the same order. A ring is never followed round: Rings() names it, and a
//  build is stopped by the block's own check of the graph (Block::Graph, BuildEngine).
// =============================================================================
#pragma once
#include "GrideProject.h"

namespace Gride { namespace Model {

    using namespace Gride::Core;

    // one project another uses: by a reference of its .pro, or by a dependsOn name
    public ref class ProjectUse
    {
    public:
        ProjectUse(GrideProject^ p, bool link, bool byName) { Project = p; Link = link; ByName = byName; }
        property GrideProject^ Project;
        property bool Link;             // "link" as written; a dependsOn name: false
        property bool ByName;           // a dependsOn name, not a reference
    };

    public ref class ProjectGraph
    {
    public:
        ProjectGraph(IEnumerable<GrideProject^>^ list)
        {
            projects = gcnew List<GrideProject^>(list);
            uses = gcnew Dictionary<GrideProject^, List<ProjectUse^>^>();
            read = gcnew Dictionary<GrideProject^, String^>();
            levels = gcnew Dictionary<GrideProject^, int>();
            before = gcnew Dictionary<GrideProject^, List<ProjectUse^>^>();
            for each (GrideProject^ p in projects)
            {
                if (uses->ContainsKey(p)) continue;
                uses[p] = Read(p);
                before[p] = Copy(uses[p]);
                read[p] = Shape(p);
            }
        }

        property List<GrideProject^>^ Projects { List<GrideProject^>^ get() { return projects; } }

        // ---- finding projects ------------------------------------------------------------------------------------
        static GrideProject^ FindByPath(IEnumerable<GrideProject^>^ list, String^ path)
        {
            if (String::IsNullOrEmpty(path)) return nullptr;
            for each (GrideProject^ p in list)
                if (!String::IsNullOrEmpty(p->FilePath) && PathUtil::SamePath(p->FilePath, path)) return p;
            return nullptr;
        }

        static GrideProject^ FindByName(IEnumerable<GrideProject^>^ list, String^ name)
        {
            if (String::IsNullOrEmpty(name)) return nullptr;
            for each (GrideProject^ p in list)
                if (String::Compare(p->Name, name, true) == 0) return p;
            return nullptr;
        }

        // the project a reference names, among these; null where it names none of them
        static GrideProject^ Referenced(IEnumerable<GrideProject^>^ list, GrideProject^ owner, ProjectReference^ r)
        {
            return owner == nullptr || r == nullptr ? nullptr : FindByPath(list, owner->ReferencedPath(r));
        }

        // the references of a project that name none of these projects: a .pro that is not there, or not in the list
        static List<ProjectReference^>^ Unresolved(IEnumerable<GrideProject^>^ list, GrideProject^ p)
        {
            List<ProjectReference^>^ r = gcnew List<ProjectReference^>();
            if (p != nullptr && !p->IsImported)
                for each (ProjectReference^ ref in p->References)
                    if (Referenced(list, p, ref) == nullptr) r->Add(ref);
            return r;
        }

        // a project whose .pro Black writes, and so the one that holds "references": a GRIDE project, not a CCS 3.x .pjt
        // (read-only) and not one read from another IDE's files
        static bool TakesReferences(GrideProject^ p)
        {
            return p != nullptr && !p->IsReadOnly && !p->IsImported && !String::IsNullOrEmpty(p->FilePath) && PathUtil::HasExtension(p->FilePath, ".pro");
        }

        // a project a reference can name - what the block plans, a .pro or a .pjt; any other is used by its name
        static bool Referable(GrideProject^ p)
        {
            return p != nullptr && !p->IsImported && !String::IsNullOrEmpty(p->FilePath) &&
                   (PathUtil::HasExtension(p->FilePath, ".pro") || PathUtil::HasExtension(p->FilePath, ".pjt"));
        }

        // **A library** - in one place for the tree, the dialogs and Run: a .pro's "kind" (else its template), a CCS
        // 7.4 configuration that makes a .lib, a Visual Studio configuration that is a static or dynamic library
        static bool IsLibrary(GrideProject^ p, String^ config)
        {
            if (p == nullptr) return false;
            if (config != nullptr && p->CcsLibraryName(config) != nullptr) return true;
            if (p->IsCcs) return false;
            String^ vsName;
            if (p->IsVs && p->Vs != nullptr && p->Vs->Reading != nullptr && config != nullptr && p->Vs->MappedConfigs->TryGetValue(config, vsName))
                for each (VsProjectConfig^ c in p->Vs->Reading->Configurations)
                    if (String::Equals(c->Name, vsName, StringComparison::OrdinalIgnoreCase))
                        return c->ConfigurationType != nullptr && c->ConfigurationType->EndsWith("Library", StringComparison::OrdinalIgnoreCase);
            return p->IsLibrary;
        }

        static String^ KindWord(GrideProject^ p, String^ config) { return IsLibrary(p, config) ? "library" : "program"; }

        // what a use gives, in the words of the tree and of the dialog: (library), (program - build order), (build order only)
        static String^ UseWord(ProjectUse^ u, String^ config)
        {
            if (!IsLibrary(u->Project, config)) return "program - build order";
            return u->Link && !u->ByName ? "library" : "build order only";
        }

        // a reference's path as Black writes it: relative to the using project's folder, '/' between folders
        static String^ RelativePath(GrideProject^ from, GrideProject^ to)
        {
            return PathUtil::MakeRelative(from->ProjectDir, to->FilePath)->Replace(L'\\', L'/');
        }

        // ---- the uses ----------------------------------------------------------------------------------------------
        List<ProjectUse^>^ UsesOf(GrideProject^ p)
        {
            List<ProjectUse^>^ own;
            return p != nullptr && uses->TryGetValue(p, own) ? gcnew List<ProjectUse^>(own) : gcnew List<ProjectUse^>();
        }

        ProjectUse^ Use(GrideProject^ from, GrideProject^ to)
        {
            List<ProjectUse^>^ own;
            if (from == nullptr || !uses->TryGetValue(from, own)) return nullptr;
            for each (ProjectUse^ u in own) if (u->Project == to) return u;
            return nullptr;
        }

        // the projects that use this one directly, in the list's order
        List<GrideProject^>^ UsersOf(GrideProject^ p)
        {
            List<GrideProject^>^ r = gcnew List<GrideProject^>();
            for each (GrideProject^ x in projects)
                if (x != p && Use(x, p) != nullptr && !r->Contains(x)) r->Add(x);
            return r;
        }

        // the projects `from` reaches from it to `to`, both included, following uses depth first; null where it does not
        List<GrideProject^>^ PathOf(GrideProject^ from, GrideProject^ to)
        {
            List<GrideProject^>^ path = gcnew List<GrideProject^>();
            return Walk(from, to, path, gcnew HashSet<GrideProject^>()) ? path : nullptr;
        }

        // **No ring can be made** (4.9): null where `from` may use `to`; else why not, in words -
        // "window already uses filters (window -> fir -> filters): that would be a ring"
        String^ WouldCycle(GrideProject^ from, GrideProject^ to)
        {
            if (from == nullptr || to == nullptr) return nullptr;
            if (from == to) return from->Name + " cannot use itself: that would be a ring";
            List<GrideProject^>^ path = PathOf(to, from);
            if (path == nullptr) return nullptr;
            return to->Name + " already uses " + from->Name + " (" + Names(path, " -> ") + "): that would be a ring";
        }

        // `from` uses `to`, or no longer; `link`: the library it makes is linked. A ring is not refused here: the dialog
        // asks WouldCycle first.
        void Set(GrideProject^ from, GrideProject^ to, bool used, bool link)
        {
            if (from == nullptr || to == nullptr || from == to) return;
            List<ProjectUse^>^ own;
            if (!uses->TryGetValue(from, own)) { own = gcnew List<ProjectUse^>(); uses[from] = own; }
            bool byName = !(TakesReferences(from) && Referable(to));
            for (int i = 0; i < own->Count; i++)
                if (own[i]->Project == to)
                {
                    if (!used) { own->RemoveAt(i); return; }
                    own[i]->Link = link;
                    own[i]->ByName = byName;
                    return;
                }
            if (used) own->Add(gcnew ProjectUse(to, link, byName));
        }

        // ---- the order ---------------------------------------------------------------------------------------------
        // every project, dependencies first; the list's order for the roots
        List<GrideProject^>^ Order() { return Order(projects); }

        // a project and everything it reaches, dependencies first, the project last
        List<GrideProject^>^ Order(GrideProject^ root)
        {
            List<GrideProject^>^ one = gcnew List<GrideProject^>();
            if (root != nullptr) one->Add(root);
            return Order(one);
        }

        List<GrideProject^>^ Order(IEnumerable<GrideProject^>^ roots)
        {
            List<GrideProject^>^ result = gcnew List<GrideProject^>();
            levels->Clear();
            HashSet<GrideProject^>^ visiting = gcnew HashSet<GrideProject^>();
            for each (GrideProject^ p in roots) Visit(p, result, visiting);
            return result;
        }

        // after an Order: 0 - the project uses nothing, else one more than the highest level it uses
        int LevelOf(GrideProject^ p)
        {
            int l;
            return p != nullptr && levels->TryGetValue(p, l) ? l : 0;
        }

        // a project's dependsOn names that name no project of the list, as written (F7)
        static List<String^>^ UnmatchedNames(IEnumerable<GrideProject^>^ list, GrideProject^ p)
        {
            List<String^>^ names = gcnew List<String^>();
            if (p == nullptr || p->DependsOn == nullptr) return names;
            for each (String^ n in p->DependsOn)
                if (!String::IsNullOrWhiteSpace(n) && FindByName(list, n) == nullptr && !names->Contains(n)) names->Add(n);
            return names;
        }

        // every ring of uses, once, in the block's words: "a cycle of references: app -> filters -> fir -> app"
        List<String^>^ Rings()
        {
            List<String^>^ r = gcnew List<String^>();
            HashSet<String^>^ seen = gcnew HashSet<String^>();
            Dictionary<GrideProject^, int>^ state = gcnew Dictionary<GrideProject^, int>();
            for each (GrideProject^ p in projects) FindRings(p, state, gcnew List<GrideProject^>(), r, seen, nullptr);
            return r;
        }

        // the same rings, each as its projects (the first again at its end), in the order Rings() names them
        List<List<GrideProject^>^>^ RingProjects()
        {
            List<String^>^ r = gcnew List<String^>();
            List<List<GrideProject^>^>^ members = gcnew List<List<GrideProject^>^>();
            HashSet<String^>^ seen = gcnew HashSet<String^>();
            Dictionary<GrideProject^, int>^ state = gcnew Dictionary<GrideProject^, int>();
            for each (GrideProject^ p in projects) FindRings(p, state, gcnew List<GrideProject^>(), r, seen, members);
            return members;
        }

        // ---- written back --------------------------------------------------------------------------------------------
        // The uses as they now are, into the model: a .pro's "references" - paths relative to it; a dependsOn name of a
        // .pro becomes a reference with "link": false, so the build does what it did - and the "dependsOn" names of a
        // project Black never writes, in memory, as before. A reference that names no project of the list, and a name
        // that names none, is kept as written. Only a project whose uses were changed by Set is written back: one left
        // alone keeps its model, and so its file, as they were (its dependsOn names stay names). The projects whose uses
        // changed are marked changed and returned.
        List<GrideProject^>^ Apply()
        {
            List<GrideProject^>^ changed = gcnew List<GrideProject^>();
            for each (GrideProject^ p in projects)
            {
                List<ProjectUse^>^ now = UsesOf(p);
                List<ProjectUse^>^ asRead;
                if (before->TryGetValue(p, asRead) && SameUses(asRead, now)) continue;
                List<String^>^ names = gcnew List<String^>();
                for each (String^ n in p->DependsOn) if (FindByName(projects, n) == nullptr) names->Add(n);
                if (TakesReferences(p))
                {
                    List<ProjectReference^>^ refs = gcnew List<ProjectReference^>();
                    HashSet<GrideProject^>^ done = gcnew HashSet<GrideProject^>();
                    for each (ProjectReference^ r in p->References)
                    {
                        GrideProject^ q = Referenced(projects, p, r);
                        if (q == nullptr) { refs->Add(r); continue; }
                        ProjectUse^ u = Use(p, q);
                        if (u == nullptr || done->Contains(q)) continue;
                        refs->Add(gcnew ProjectReference(r->Path, u->ByName ? false : u->Link));
                        done->Add(q);
                    }
                    for each (ProjectUse^ u in now)
                    {
                        if (done->Contains(u->Project)) continue;
                        done->Add(u->Project);
                        if (Referable(u->Project)) refs->Add(gcnew ProjectReference(RelativePath(p, u->Project), u->ByName ? false : u->Link));
                        else names->Add(u->Project->Name);
                    }
                    p->References = refs;
                }
                else
                    for each (ProjectUse^ u in now) if (!names->Contains(u->Project->Name)) names->Add(u->Project->Name);
                p->DependsOn = names;
                String^ shape = Shape(p);
                String^ was;
                if (read->TryGetValue(p, was) && String::Equals(was, shape)) continue;
                read[p] = shape;
                p->IsDirty = true;
                changed->Add(p);
            }
            // what was written is now what the model says
            for each (GrideProject^ p in projects) { uses[p] = Read(p); before[p] = Copy(uses[p]); }
            return changed;
        }

        static String^ Names(IEnumerable<GrideProject^>^ list, String^ between)
        {
            List<String^>^ n = gcnew List<String^>();
            for each (GrideProject^ p in list) n->Add(p->Name);
            return String::Join(between, n);
        }

        // "a, b and c"
        static String^ NamesAnd(IEnumerable<GrideProject^>^ list)
        {
            List<String^>^ n = gcnew List<String^>();
            for each (GrideProject^ p in list) n->Add(p->Name);
            if (n->Count <= 1) return String::Join(String::Empty, n);
            return String::Join(", ", n->GetRange(0, n->Count - 1)) + " and " + n[n->Count - 1];
        }

    private:
        List<GrideProject^>^ projects;
        Dictionary<GrideProject^, List<ProjectUse^>^>^ uses;
        Dictionary<GrideProject^, String^>^ read;      // each project's uses as they were read, to tell a change
        Dictionary<GrideProject^, List<ProjectUse^>^>^ before;   // each project's uses as read, to tell which Set changed
        Dictionary<GrideProject^, int>^ levels;

        static List<ProjectUse^>^ Copy(List<ProjectUse^>^ list)
        {
            List<ProjectUse^>^ r = gcnew List<ProjectUse^>();
            for each (ProjectUse^ u in list) r->Add(gcnew ProjectUse(u->Project, u->Link, u->ByName));
            return r;
        }

        // the same uses, in the same order, each linked and named as before
        static bool SameUses(List<ProjectUse^>^ a, List<ProjectUse^>^ b)
        {
            if (a->Count != b->Count) return false;
            for (int i = 0; i < a->Count; i++)
                if (a[i]->Project != b[i]->Project || a[i]->Link != b[i]->Link || a[i]->ByName != b[i]->ByName) return false;
            return true;
        }

        // a project's uses as its model says them: its references (a .pro of the list), then its dependsOn names
        List<ProjectUse^>^ Read(GrideProject^ p)
        {
            List<ProjectUse^>^ r = gcnew List<ProjectUse^>();
            if (!p->IsImported)
                for each (ProjectReference^ ref in p->References)
                {
                    GrideProject^ q = Referenced(projects, p, ref);
                    if (q != nullptr && !Has(r, q)) r->Add(gcnew ProjectUse(q, ref->Link, false));
                }
            for each (String^ n in p->DependsOn)
            {
                GrideProject^ q = FindByName(projects, n);
                if (q != nullptr && q != p && !Has(r, q)) r->Add(gcnew ProjectUse(q, false, true));
            }
            return r;
        }

        static bool Has(List<ProjectUse^>^ list, GrideProject^ p)
        {
            for each (ProjectUse^ u in list) if (u->Project == p) return true;
            return false;
        }

        // what a project's uses are written as, to tell whether Apply changed them
        static String^ Shape(GrideProject^ p)
        {
            StringBuilder^ sb = gcnew StringBuilder();
            for each (ProjectReference^ r in p->References) sb->Append(r->Path->Replace(L'\\', L'/'))->Append(r->Link ? "|1\n" : "|0\n");
            sb->Append("--\n");
            for each (String^ n in p->DependsOn) sb->Append(n)->Append("\n");
            return sb->ToString();
        }

        void Visit(GrideProject^ p, List<GrideProject^>^ result, HashSet<GrideProject^>^ visiting)
        {
            if (p == nullptr || result->Contains(p) || visiting->Contains(p)) return;
            visiting->Add(p);
            int level = 0;
            for each (ProjectUse^ u in UsesOf(p))
            {
                Visit(u->Project, result, visiting);
                int l;
                if (result->Contains(u->Project) && levels->TryGetValue(u->Project, l) && l + 1 > level) level = l + 1;
            }
            visiting->Remove(p);
            levels[p] = level;
            result->Add(p);
        }

        bool Walk(GrideProject^ at, GrideProject^ to, List<GrideProject^>^ path, HashSet<GrideProject^>^ seen)
        {
            if (at == nullptr || seen->Contains(at)) return false;
            seen->Add(at);
            path->Add(at);
            if (at == to) return true;
            for each (ProjectUse^ u in UsesOf(at))
                if (Walk(u->Project, to, path, seen)) return true;
            path->RemoveAt(path->Count - 1);
            return false;
        }

        void FindRings(GrideProject^ p, Dictionary<GrideProject^, int>^ state, List<GrideProject^>^ path, List<String^>^ rings, HashSet<String^>^ seen,
                       List<List<GrideProject^>^>^ members)
        {
            int s;
            if (state->TryGetValue(p, s) && s != 0) return;
            state[p] = 1;
            path->Add(p);
            for each (ProjectUse^ u in UsesOf(p))
            {
                int us;
                if (state->TryGetValue(u->Project, us) && us == 1)
                {
                    List<GrideProject^>^ ring = path->GetRange(path->IndexOf(u->Project), path->Count - path->IndexOf(u->Project));
                    List<String^>^ key = gcnew List<String^>();
                    for each (GrideProject^ x in ring) key->Add(x->Name->ToLowerInvariant());
                    key->Sort(StringComparer::Ordinal);
                    if (!seen->Add(String::Join("|", key))) continue;
                    ring->Add(u->Project);
                    rings->Add("a cycle of references: " + Names(ring, " -> "));
                    if (members != nullptr) members->Add(ring);
                }
                else FindRings(u->Project, state, path, rings, seen, members);
            }
            path->RemoveAt(path->Count - 1);
            state[p] = 2;
        }
    };
}}
