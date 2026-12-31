// Black's model of a workspace of Setup 1.10.47 (the workspace design's 4.2, 4.3, 4.8 and 4.9), checked without a
// window: the four keys of a .pro read and written (a key not changed stays as the file had it), the graph's order and
// levels, a ring refused in the dependencies model with the ring in words, the model written back (a dependsOn name of
// a .pro becomes a reference with "link": false), a missing project's entry kept in the .grws and the question's Yes
// and No, the projects a reference reaches taken in when a workspace or a lone .pro opens, Remove Project taking the
// references with it, and a Visual Studio solution's ProjectReference surviving the .grws Black writes for it. And the
// toolbar's Compiler box (1.10.47): its word written to a .pro and planned by the block, and a lone file's session word
// and the settings' word taken by Black's own planner. And (1.10.48) the projects of one level built together: the
// example ws-signal built for real, Windows and the C6747, its lines marked by project, its order, a failure's skips,
// the Error List's project, the kept log, one lane, and a project of Black's own planner built alone. And (1.10.50) Black's
// own planner printing compile 1.24's console: the example c-bank (Windows and the C6747) clean, up to date, with its
// commands, with a compile error and with a link that fails, a library, and the CCS examples Hello and MathLib.
// run.cmd builds this against Black's headers into its own TEMP folder, with the tools beside it, and runs it there;
// every file it reads it writes itself, under <its folder>\case - the example it copies there.
#include "Services/BuildEngine.h"
using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace Gride::Core;
using namespace Gride::Model;
using namespace Gride::Settings;
using namespace Gride::Services;
using namespace GrideBlock;

static int checks = 0, failed = 0;
static void check(bool ok, String^ what) { ++checks; if (!ok) ++failed; Console::WriteLine((ok ? "ok    " : "FAIL  ") + what); }

ref class Case abstract sealed
{
public:
    static String^ Root;
    // a file of the case, its text with ' for " (JSON is easier to read so)
    static String^ Put(String^ rel, String^ text)
    {
        String^ path = Path::Combine(Root, rel->Replace(L'/', L'\\'));
        Directory::CreateDirectory(Path::GetDirectoryName(path));
        File::WriteAllText(path, text->Replace(L'\'', L'"'));
        return path;
    }
    static String^ At(String^ rel) { return Path::Combine(Root, rel->Replace(L'/', L'\\')); }
};

static String^ Names(List<GrideProject^>^ list) { return ProjectGraph::Names(list, ", "); }

// the design's example: app -> filters, report; filters -> fir, iir, window; report -> window (build order only)
static void PutSignal(String^ folder)
{
    Case::Put(folder + "/Signal.grws", "{ 'gride': '1.0', 'type': 'workspace', 'name': 'Signal', 'projects': [ { 'path': 'app/app.pro' }, "
              "{ 'path': 'filters/filters.pro' }, { 'path': 'filters/fir/fir.pro' }, { 'path': 'filters/iir/iir.pro' }, "
              "{ 'path': 'filters/window/window.pro' }, { 'path': 'report/report.pro' } ], 'startup': 'app', 'activeConfig': 'Debug', "
              "'activeTarget': 'Windows', 'breakpoints': {} }");
    Case::Put(folder + "/app/app.pro", "{ 'name': 'app', 'kind': 'program', 'groups': { 'Sources': ['*.cpp'] },\n"
              "  'references': [ { 'project': '../filters/filters.pro' }, '../report/report.pro' ],\n"
              "  'prebuilt': [ { 'name': 'scale', 'include': ['../prebuilt/scale/include'], 'libraries': {\n"
              "      'x86_64-windows': { 'Debug': ['../prebuilt/scale/lib/Win/scaled.lib'], 'Release': ['../prebuilt/scale/lib/Win/scale.lib'] },\n"
              "      'tms6747': ['../prebuilt/scale/lib/C6747/scale.lib'] }, 'own': 'kept' } ],\n"
              "  'build': { 'target': 'signal', 'groups': ['Sources'] }, 'toolchain': 'auto' }");
    Case::Put(folder + "/app/main.cpp", "int main() { return 0; }\n");
    Case::Put(folder + "/filters/filters.pro", "{ 'name': 'filters', 'kind': 'library', 'template': 'Static Library', 'groups': { 'Sources': ['src/*.c'], 'Headers': ['inc/*.h'] },\n"
              "  'exports': { 'include': ['inc'] }, 'references': [ { 'project': 'fir/fir.pro' }, { 'project': 'iir/iir.pro' }, { 'project': 'window/window.pro' } ], 'toolchain': 'auto' }");
    Case::Put(folder + "/filters/src/filters.c", "int filters(void) { return 1; }\n");
    Case::Put(folder + "/filters/inc/filters.h", "int filters(void);\n");
    for each (String^ n in gcnew array<String^>{ "fir", "iir", "window" })
    {
        Case::Put(folder + "/filters/" + n + "/" + n + ".pro", "{ 'name': '" + n + "', 'kind': 'library', 'template': 'Static Library', 'groups': { 'Sources': ['*.c'], 'Headers': ['*.h'] }, 'toolchain': 'auto' }");
        Case::Put(folder + "/filters/" + n + "/" + n + ".c", "int " + n + "(void) { return 2; }\n");
    }
    Case::Put(folder + "/report/report.pro", "{ 'name': 'report', 'kind': 'library', 'groups': { 'Sources': ['*.c'] },\n"
              "  'references': [ { 'project': '../filters/window/window.pro', 'link': false } ], 'toolchain': 'auto' }");
    Case::Put(folder + "/report/report.c", "int report(void) { return 3; }\n");
}

static JsonValue^ Read(String^ path) { return JsonParser::ParseFile(path); }

static void FourKeys()
{
    Console::WriteLine("-- a .pro's four keys");
    GrideProject^ app = GrideProject::Load(Case::At("Signal/app/app.pro"));
    check(app->ProjectKind == "program" && !app->IsLibrary, "app: \"kind\": \"program\" - not a library");
    check(app->References->Count == 2 && app->References[0]->Path == "../filters/filters.pro" && app->References[0]->Link, "app: its first reference, an object, linked");
    check(app->References->Count == 2 && app->References[1]->Path == "../report/report.pro" && app->References[1]->Link, "app: its second reference, a bare path, linked");
    check(PathUtil::SamePath(app->ReferencedPath(app->References[0]), Case::At("Signal/filters/filters.pro")), "a reference's path is taken from the .pro's folder");
    check(app->Prebuilt->Count == 1 && app->Prebuilt[0]->Name == "scale" && app->Prebuilt[0]->Includes->Count == 1, "app: one prebuilt library, scale, with its header folder");
    List<String^>^ wd = app->Prebuilt[0]->FilesFor(Target::Windows, "Debug");
    List<String^>^ wr = app->Prebuilt[0]->FilesFor(Target::Windows, "Release-small");
    List<String^>^ cd = app->Prebuilt[0]->FilesFor(Target::C6747, "Debug");
    List<String^>^ cr = app->Prebuilt[0]->FilesFor(Target::C6747, "Release");
    check(wd != nullptr && wd->Count == 1 && wd[0]->EndsWith("Win/scaled.lib"), "prebuilt: Windows Debug takes scaled.lib");
    check(wr != nullptr && wr->Count == 1 && wr[0]->EndsWith("Win/scale.lib"), "prebuilt: a configuration named Release-small is Release - scale.lib");
    check(cd != nullptr && cr != nullptr && cd->Count == 1 && cr->Count == 1 && cd[0] == cr[0], "prebuilt: one list for the C6747 serves Debug and Release");
    check(app->Prebuilt[0]->FilesFor(Target::Linux, "Debug") == nullptr, "prebuilt: no entry for a target - none");
    GrideProject^ filters = GrideProject::Load(Case::At("Signal/filters/filters.pro"));
    check(filters->IsLibrary && filters->ExportsSaid && filters->ExportIncludes->Count == 1 && filters->ExportIncludes[0] == "inc", "filters: a library that exports inc");
    GrideProject^ report = GrideProject::Load(Case::At("Signal/report/report.pro"));
    check(report->References->Count == 1 && !report->References[0]->Link, "report: \"link\": false read");
    check(!report->ExportsSaid && report->ExportIncludes->Count == 0, "report: no \"exports\" - not said");
    String^ t = Case::Put("kinds/t.pro", "{ 'name': 't', 'template': 'Static Library', 'groups': { 'Sources': [] } }");
    check(GrideProject::Load(t)->IsLibrary, "no \"kind\": a library where the template says Library");
    t = Case::Put("kinds/t.pro", "{ 'name': 't', 'kind': 'program', 'template': 'Static Library', 'groups': { 'Sources': [] } }");
    check(!GrideProject::Load(t)->IsLibrary, "\"kind\": \"program\" wins over the template");

    // saved with nothing of the four changed: the file keeps its own form, and a key Black does not know inside one
    app->Save();
    JsonValue^ j = Read(app->FilePath);
    check(j->Get("references")->At(1)->Kind == JsonKind::String, "saved unchanged: the bare path stays a bare path");
    check(j->Get("prebuilt")->At(0)->GetString("own", "") == "kept", "saved unchanged: a key of a prebuilt entry Black does not know is kept");
    // one reference changed: the list is written in Black's form
    app->References[1]->Link = false;
    app->Save();
    j = Read(app->FilePath);
    check(j->Get("references")->At(1)->IsObject && j->Get("references")->At(1)->GetString("project", "") == "../report/report.pro" &&
          !j->Get("references")->At(1)->GetBool("link", true), "a reference changed: written as { \"project\", \"link\": false }");
    app->References[1]->Link = true;
    app->Save();
    // a prebuilt library written: Debug and Release the same - one list
    filters->Prebuilt->Add(gcnew PrebuiltLibrary());
    filters->Prebuilt[0]->Name = "board";
    PrebuiltFiles^ f = gcnew PrebuiltFiles("tms6747");
    f->Debug->Add("$(TI_PDK)/lib/csl.lib"); f->Release->Add("$(TI_PDK)/lib/csl.lib");
    filters->Prebuilt[0]->Files->Add(f);
    filters->ExportIncludes->Clear();
    filters->Save();
    j = Read(filters->FilePath);
    check(j->Get("prebuilt") != nullptr && j->Get("prebuilt")->At(0)->GetObject("libraries")->Get("tms6747")->IsArray, "a prebuilt library written: the same files for Debug and Release are one list");
    check(j->GetObject("exports") != nullptr && j->GetObject("exports")->Get("include")->Count == 0, "an emptied \"exports\" stays said: it gives nothing");
    filters->Prebuilt->Clear();
    filters->ExportIncludes->Add("inc");
    filters->Save();
    check(!Read(filters->FilePath)->Has("prebuilt"), "the last prebuilt library removed: no \"prebuilt\" key");
}

static void Ordering()
{
    Console::WriteLine("-- the graph: order, levels, users");
    Workspace^ w = Workspace::Load(Case::At("Signal/Signal.grws"), nullptr);
    check(w->Projects->Count == 6 && w->Missing->Count == 0 && w->LoadNotes->Count == 0, "Signal.grws: six projects, none missing, none taken in");
    ProjectGraph^ g = w->Graph();
    List<GrideProject^>^ order = g->Order();
    check(Names(order) == "fir, iir, window, filters, report, app", "the order: dependencies first, references in the order written - " + Names(order));
    List<String^>^ levels = gcnew List<String^>();
    for each (GrideProject^ p in order) levels->Add(g->LevelOf(p).ToString());
    check(String::Join(",", levels) == "0,0,0,1,1,2", "levels: 0 uses nothing, else one more than the highest it uses - " + String::Join(",", levels));
    check(Names(w->BuildOrder()) == Names(order), "Workspace::BuildOrder is the graph's");
    check(Names(w->BuildOrderFor(w->FindProject("report"))) == "window, report", "a project's closure: window, report");
    check(Names(w->BuildOrderFor(w->FindProject("filters"))) == "fir, iir, window, filters", "a project's closure: fir, iir, window, filters");
    check(Names(g->UsersOf(w->FindProject("window"))) == "filters, report", "window is used by filters and report");
    check(w->FindProjectByPath(Case::At("Signal/FILTERS/fir/FIR.pro")) == w->FindProject("fir"), "FindProjectByPath: the case of the path aside");
    ProjectUse^ u = g->Use(w->FindProject("report"), w->FindProject("window"));
    check(u != nullptr && ProjectGraph::UseWord(u, "Debug") == "build order only", "report -> window: (build order only)");
    check(ProjectGraph::UseWord(g->Use(w->FindProject("app"), w->FindProject("filters")), "Debug") == "library", "app -> filters: (library)");
}

static void RingChecks()
{
    Console::WriteLine("-- rings refused in the dependencies model");
    Workspace^ w = Workspace::Load(Case::At("Signal/Signal.grws"), nullptr);
    ProjectGraph^ g = w->Graph();
    GrideProject^ fir = w->FindProject("fir"), ^filters = w->FindProject("filters"), ^app = w->FindProject("app"), ^window = w->FindProject("window");
    check(g->WouldCycle(fir, filters) == "filters already uses fir (filters -> fir): that would be a ring", "fir may not use filters: " + g->WouldCycle(fir, filters));
    check(g->WouldCycle(window, app) == "app already uses window (app -> filters -> window): that would be a ring", "window may not use app: " + g->WouldCycle(window, app));
    check(g->WouldCycle(app, fir) == nullptr, "app may use fir: no ring");
    check(g->WouldCycle(fir, fir) != nullptr, "a project may not use itself");
    check(g->Rings()->Count == 0, "the example has no ring");
    // a ring in the files: a -> b -> c -> a, opened from a.pro alone
    Case::Put("ring/a/a.pro", "{ 'name': 'a', 'groups': { 'Sources': [] }, 'references': [ '../b/b.pro' ] }");
    Case::Put("ring/b/b.pro", "{ 'name': 'b', 'kind': 'library', 'groups': { 'Sources': [] }, 'references': [ '../c/c.pro' ] }");
    Case::Put("ring/c/c.pro", "{ 'name': 'c', 'kind': 'library', 'groups': { 'Sources': [] }, 'references': [ '../a/a.pro' ] }");
    Workspace^ r = Workspace::ForSingleProject(GrideProject::Load(Case::At("ring/a/a.pro")));
    List<String^>^ rings = r->Graph()->Rings();
    check(r->Projects->Count == 3, "a ring's projects are taken in all the same");
    check(rings->Count == 1 && rings[0] == "a cycle of references: a -> b -> c -> a", "the ring in words: " + (rings->Count > 0 ? rings[0] : "none"));
    check(r->BuildOrder()->Count == 3, "the order does not go round the ring");
}

static void Written()
{
    Console::WriteLine("-- the dependencies model written back");
    Workspace^ w = Workspace::Load(Case::At("Signal/Signal.grws"), nullptr);
    ProjectGraph^ g = w->Graph();
    GrideProject^ fir = w->FindProject("fir"), ^iir = w->FindProject("iir");
    g->Set(fir, iir, true, true);
    List<GrideProject^>^ changed = g->Apply();
    check(changed->Count == 1 && changed[0] == fir && fir->IsDirty, "fir uses iir: fir alone is changed");
    check(fir->References->Count == 1 && fir->References[0]->Path == "../iir/iir.pro" && fir->References[0]->Link, "fir's reference: ../iir/iir.pro, relative to fir.pro");
    w->SaveProjects();
    check(GrideProject::Load(fir->FilePath)->References->Count == 1, "fir.pro saved with it");
    check(Names(w->BuildOrder()) == "iir, fir, window, filters, report, app", "the order follows: " + Names(w->BuildOrder()));
    g->Set(fir, iir, false, false);
    g->Apply();
    w->SaveProjects();
    check(!Read(fir->FilePath)->Has("references"), "fir no longer uses iir: no \"references\" in fir.pro");
    check(g->Apply()->Count == 0, "Apply with nothing changed changes nothing");
    // an old "dependsOn" name of a .pro: a reference with "link": false when the dialog changes that project's uses -
    // and only then: a project whose uses were left alone keeps its .pro byte for byte (1.10.47's loose end 1)
    Case::Put("old/x/x.pro", "{ 'name': 'x', 'groups': { 'Sources': [] }, 'dependsOn': ['y'] }");
    Case::Put("old/y/y.pro", "{ 'name': 'y', 'kind': 'library', 'groups': { 'Sources': [] } }");
    Case::Put("old/z/z.pro", "{ 'name': 'z', 'kind': 'library', 'groups': { 'Sources': [] } }");
    Case::Put("old/v/v.pro", "{ 'name': 'v', 'groups': { 'Sources': [] }, 'dependsOn': ['y'] }");
    array<String^>^ olds = gcnew array<String^>{ "x", "y", "z", "v" };
    Dictionary<String^, array<unsigned char>^>^ bytes = gcnew Dictionary<String^, array<unsigned char>^>();
    for each (String^ n in olds) bytes[n] = File::ReadAllBytes(Case::At("old/" + n + "/" + n + ".pro"));
    Workspace^ o = gcnew Workspace();
    o->FilePath = Case::At("old/old.grws");
    for each (String^ n in olds) o->Projects->Add(GrideProject::Load(Case::At("old/" + n + "/" + n + ".pro")));
    check(Names(o->BuildOrder()) == "y, x, z, v", "a dependsOn name orders the build: " + Names(o->BuildOrder()));
    ProjectGraph^ og = o->Graph();
    check(ProjectGraph::UseWord(og->Use(o->FindProject("x"), o->FindProject("y")), "Debug") == "build order only", "x -> y by name: (build order only)");
    GrideProject^ x = o->FindProject("x"), ^v = o->FindProject("v");
    check(og->Apply()->Count == 0 && x->DependsOn->Count == 1 && x->References->Count == 0 && !x->IsDirty && !v->IsDirty,
          "OK with nothing changed: x and v keep their dependsOn names, nothing to write");
    og->Set(x, o->FindProject("z"), true, true);
    List<GrideProject^>^ oc = og->Apply();
    check(oc->Count == 1 && oc[0] == x, "x now uses z: x alone is changed - " + Names(oc));
    for each (GrideProject^ p in oc) if (p->IsDirty && !p->IsReadOnly) p->Save();      // what the dialog's OK writes
    check(x->DependsOn->Count == 0 && x->References->Count == 2 && x->References[0]->Path == "../y/y.pro" && !x->References[0]->Link &&
          x->References[1]->Path == "../z/z.pro" && x->References[1]->Link,
          "Apply: x's dependsOn y became a reference with \"link\": false, z a linked one");
    check(!Read(x->FilePath)->Has("dependsOn") && Read(x->FilePath)->Get("references")->Count == 2, "x.pro written with the two references");
    bool same = true;
    for each (String^ n in gcnew array<String^>{ "y", "z", "v" })
    {
        array<unsigned char>^ now = File::ReadAllBytes(Case::At("old/" + n + "/" + n + ".pro"));
        if (now->Length != bytes[n]->Length) { same = false; continue; }
        for (int i = 0; i < now->Length; i++) if (now[i] != bytes[n][i]) { same = false; break; }
    }
    check(same && v->DependsOn->Count == 1 && v->DependsOn[0] == "y" && v->References->Count == 0 && !v->IsDirty,
          "y, z and v were left alone: their .pro files byte for byte as they were, v's dependsOn still a name");
    check(Names(o->BuildOrder()) == "y, z, x, v", "and the build does what it did, z added: " + Names(o->BuildOrder()));
    // a tick and an untick of the same row: nothing changed, nothing written
    og->Set(v, o->FindProject("z"), true, true);
    og->Set(v, o->FindProject("z"), false, false);
    check(og->Apply()->Count == 0 && !v->IsDirty, "v ticked and unticked again: v is not changed");
}

static void MissingEntries()
{
    Console::WriteLine("-- a project of the .grws that is not there");
    Case::Put("miss/m/m.pro", "{ 'name': 'm', 'groups': { 'Sources': [] }, 'references': [ '../gone/gone.pro', '../k/k.pro' ] }");
    Case::Put("miss/k/k.pro", "{ 'name': 'k', 'kind': 'library', 'groups': { 'Sources': [] } }");
    Case::Put("miss/bad/bad.pro", "{ this is no JSON");
    String^ grws = Case::Put("miss/Miss.grws", "{ 'gride': '1.0', 'type': 'workspace', 'name': 'Miss', 'projects': [ { 'path': 'm/m.pro' }, { 'path': 'gone/gone.pro' }, "
                             "{ 'path': 'k/k.pro' }, { 'path': 'bad/bad.pro' } ], 'startup': 'm', 'activeConfig': 'Debug', 'activeTarget': 'Windows', 'breakpoints': {} }");
    Workspace^ w = Workspace::Load(grws, nullptr);
    check(w->Projects->Count == 2 && w->Missing->Count == 2, "two projects read, two entries kept");
    MissingProject^ gone = w->Missing->Count > 0 ? w->Missing[0] : nullptr;
    check(gone != nullptr && gone->NotThere && gone->Name == "gone" && gone->Written == "gone/gone.pro", "gone/gone.pro: not there, kept as written");
    check(w->Missing->Count > 1 && !w->Missing[1]->NotThere, "bad/bad.pro: there, but does not read - kept too");
    bool said = false;
    for each (String^ e in w->LoadErrors) if (e->StartsWith("bad/bad.pro") && e->EndsWith("its entry is kept")) said = true;
    check(said, "the one that does not read is said in Output, and that its entry is kept");
    check(gone != nullptr && Workspace::MissingQuestion(gone) == "This project of the workspace is no longer there:\n" + gone->FilePath + "\nRemove it from the workspace?",
          "the question names the file");
    check(!w->HasChanges(), "kept as read: nothing to save");
    // No: the entries stay where they were in the file
    w->IsDirty = true;
    w->Save();
    JsonValue^ list = Read(grws)->Get("projects");
    check(list->Count == 4 && list->At(1)->GetString("path", "") == "gone/gone.pro" && list->At(3)->GetString("path", "") == "bad/bad.pro",
          "No: the .grws still holds both entries, where they stood");
    // Yes: the entry dropped, and the reference to it taken out of m, which is named
    List<GrideProject^>^ changed = w->DropMissing(gone);
    check(changed->Count == 1 && changed[0]->Name == "m", "Yes: m had a reference to it - " + Names(changed));
    GrideProject^ m = w->FindProject("m");
    check(m->References->Count == 1 && m->References[0]->Path == "../k/k.pro", "Yes: m's reference to gone is taken out, k's stays");
    w->SaveProjects();
    w->Save();
    list = Read(grws)->Get("projects");
    check(list->Count == 3 && list->At(1)->GetString("path", "") == "k/k.pro" && list->At(2)->GetString("path", "") == "bad/bad.pro", "Yes: gone is out of the .grws, bad is still kept");
    check(Read(m->FilePath)->Get("references")->Count == 1, "Yes: m.pro written without it");
}

static void TakeIn()
{
    Console::WriteLine("-- the whole graph taken in");
    String^ grws = Case::Put("Signal/OnlyApp.grws", "{ 'gride': '1.0', 'type': 'workspace', 'name': 'OnlyApp', 'projects': [ { 'path': 'app/app.pro' } ], 'startup': 'app' }");
    Workspace^ w = Workspace::Load(grws, nullptr);
    check(w->Projects->Count == 6, "a .grws naming app alone holds the whole graph once open: " + w->Projects->Count.ToString());
    check(w->LoadNotes->Contains("filters added - app uses it") && w->LoadNotes->Contains("fir added - filters uses it") &&
          w->LoadNotes->Contains("window added - filters uses it"), "each said: " + String::Join("; ", w->LoadNotes));
    check(w->HasChanges(), "and the next save writes them into the .grws");
    Workspace^ lone = Workspace::ForSingleProject(GrideProject::Load(Case::At("Signal/app/app.pro")));
    check(lone->Projects->Count == 6 && lone->StartupName == "app" && lone->IsTemporary, "a lone app.pro opens with its graph, app active, nothing written");
    check(Names(lone->BuildOrderFor(lone->StartupProject)) == "fir, iir, window, filters, report, app", "Run builds the active project's graph: " + Names(lone->BuildOrderFor(lone->StartupProject)));
}

static void RemoveChecks()
{
    Console::WriteLine("-- Remove Project takes the references with it");
    Workspace^ w = Workspace::Load(Case::At("Signal/Signal.grws"), nullptr);
    GrideProject^ window = w->FindProject("window");
    check(ProjectGraph::NamesAnd(w->Graph()->UsersOf(window)) == "filters and report", "the question's names: filters and report use window");
    List<GrideProject^>^ users = w->RemoveProject(window);
    check(users->Count == 2 && w->Projects->Count == 5 && w->FindProject("window") == nullptr, "window removed; filters and report were its users");
    bool none = true;
    for each (GrideProject^ p in w->Projects)
        for each (ProjectReference^ r in p->References) if (r->Path->EndsWith("window.pro")) none = false;
    check(none && w->FindProject("filters")->IsDirty && w->FindProject("report")->IsDirty, "no reference to window is left; filters and report are to be saved");
}

static void Solution()
{
    Console::WriteLine("-- a Visual Studio solution's ProjectReference");
    String^ cpp = "8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942";
    String^ sln = Case::Put("sln/Two.sln", "Microsoft Visual Studio Solution File, Format Version 12.00\r\n"
        "Project(\"{" + cpp + "}\") = \"appb\", \"appb\\appb.vcxproj\", \"{22222222-2222-2222-2222-222222222222}\"\r\nEndProject\r\n"
        "Project(\"{" + cpp + "}\") = \"liba\", \"liba\\liba.vcxproj\", \"{11111111-1111-1111-1111-111111111111}\"\r\nEndProject\r\n");
    String^ head = "<?xml version='1.0' encoding='utf-8'?>\r\n<Project DefaultTargets='Build' xmlns='http://schemas.microsoft.com/developer/msbuild/2003'>\r\n"
                   "<ItemGroup><ProjectConfiguration Include='Debug|x64'><Configuration>Debug</Configuration><Platform>x64</Platform></ProjectConfiguration></ItemGroup>\r\n";
    Case::Put("sln/liba/liba.vcxproj", head + "<PropertyGroup><ConfigurationType>StaticLibrary</ConfigurationType></PropertyGroup><ItemGroup><ClCompile Include='a.cpp' /></ItemGroup>\r\n</Project>\r\n");
    Case::Put("sln/liba/a.cpp", "int a() { return 1; }\r\n");
    Case::Put("sln/appb/appb.vcxproj", head + "<ItemGroup><ClCompile Include='main.cpp' /></ItemGroup>\r\n<ItemGroup><ProjectReference Include='..\\liba\\liba.vcxproj' /></ItemGroup>\r\n</Project>\r\n");
    Case::Put("sln/appb/main.cpp", "int main() { return 0; }\r\n");
    Workspace^ w = Workspace::ForSolution(VsSolution::Read(sln));
    GrideProject^ b = w->FindProject("appb");
    check(w->Projects->Count == 2 && b != nullptr && b->DependsOn->Contains("liba"), "ForSolution: appb's ProjectReference to liba orders it after liba");
    check(Names(w->BuildOrder()) == "liba, appb", "the order: liba, appb (the solution lists appb first)");
    w->Save();
    JsonValue^ entry = Read(w->FilePath)->Get("projects")->At(0);
    check(entry->GetString("kind", "") == "vs" && entry->GetStringList("dependsOn")->Contains("liba"), "the .grws Black writes keeps it in appb's entry");
    Workspace^ again = Workspace::Load(w->FilePath, nullptr);
    GrideProject^ b2 = again->FindProject("appb");
    check(b2 != nullptr && b2->DependsOn->Contains("liba") && Names(again->BuildOrder()) == "liba, appb", "opened again from the .grws: liba, appb");
}

// ---- the Compiler box (1.10.47; the user's report of 2026-12-24: "the other two Outlooks compiler slection is not working as
// per demanded. In the top bar, cpp11 in the compilation trail c90 is shown as it is") ----

// what MainForm::OnCompilerChanged does to a .pro: the word changed only where it means another compiler, then the .pro saved
static void Choose(GrideProject^ p, String^ word)
{
    if (ToolchainRules::FromWord(p->Toolchain) == ToolchainRules::FromWord(word)) return;
    p->Toolchain = word;
    p->IsDirty = true;
    p->Save();
}

// the block's compile steps of a project: "main.c cpp11 -xc++, ..."
static String^ Compiles(String^ pro)
{
    BlockPlan^ plan = Block::Plan(pro, "Debug", "x86_64-windows", BlockAction::Rebuild, String::Empty, false, Path::GetDirectoryName(pro), false, "Black test");
    if (plan == nullptr) return "no plan: " + Block::Problem;
    List<String^>^ r = gcnew List<String^>();
    for each (BlockStep^ st in plan->Steps)
        if (st->Kind == "compile")
            r->Add(st->Shown + " " + st->Tool + (st->Arguments->Contains(" -xc++") ? " -xc++" : String::Empty));
    delete plan;
    return String::Join(", ", r);
}

ref class Lines
{
public:
    List<String^>^ all = gcnew List<String^>();
    System::Threading::ManualResetEvent^ done = gcnew System::Threading::ManualResetEvent(false);
    void Line(String^ s) { all->Add(s); }
    void Ended(BuildSummary^) { done->Set(); }
};

// a dry run of Black's own planner on a lone file, as MainForm::BuildSpace makes it (the Compiler box's session word), with
// the settings' compiler: "<part line> | <the compile command's -xc++ or not>"
static String^ LoneDry(String^ file, String^ sessionWord, String^ settingsWord, Target target)
{
    GrideSettings^ settings = GrideSettings::FromJson(JsonParser::Parse("{}"));
    settings->Env->DefaultCompiler = settingsWord;
    GrideProject^ p = gcnew GrideProject();
    p->Name = Path::GetFileNameWithoutExtension(file);
    p->FilePath = Path::Combine(Path::GetDirectoryName(file), p->Name + ".pro");
    p->Lang = Language::C90;
    p->AddNamedFile(file, "src");
    p->Toolchain = sessionWord;
    p->IsReadOnly = true;
    Workspace^ w = Workspace::ForSingleProject(p);
    BuildEngine^ engine = gcnew BuildEngine(settings);
    Lines^ out = gcnew Lines();
    engine->Output += gcnew TextLineHandler(out, &Lines::Line);
    engine->Finished += gcnew BuildFinishedHandler(out, &Lines::Ended);
    BuildRequest^ r = gcnew BuildRequest();
    r->Projects = w->BuildOrder(); r->Config = "Debug"; r->TargetKind = target; r->Action = BuildAction::Build;
    r->DryRun = true; r->WorkspaceDir = w->Directory; r->Space = w;
    if (!engine->StartAsync(r)) return "not started";
    out->done->WaitOne();
    String^ part = "no part line", ^flag = "no compile command";
    for each (String^ l in out->all)
    {
        if (l->StartsWith("$ src")) part = l;
        if (l->Contains("cpp11.exe\"") || l->Contains("c90.exe\"")) flag = l->Contains(" -xc++") ? "-xc++" : "no -xc++";
    }
    if (part == "no part line") return part + ": " + String::Join(" / ", out->all);
    return part + " | " + flag;
}

static void CompilerBox()
{
    Console::WriteLine("-- the Compiler box");
    // no tool is run: an empty file of each name beside workspace.exe stands for it, so that a dry run writes every command
    // (where run.cmd put the real tools there for the builds of Levels, they are left as they are)
    List<String^>^ fakes = gcnew List<String^>();
    for each (String^ t in gcnew array<String^>{ "c90.exe", "cpp11.exe", "masm.exe", "link.exe", "asm6x.exe", "lnk6x.exe" })
    {
        String^ at = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, t);
        if (File::Exists(at)) continue;
        File::WriteAllText(at, String::Empty);
        fakes->Add(at);
    }
    String^ pro = Case::Put("box/stats/stats.pro", "{ 'name': 'stats', 'groups': { 'Sources': ['*.c', '*.cpp'], 'Headers': ['*.h'] }, 'build': { 'target': 'stats', 'groups': ['Sources'] }, 'toolchain': 'auto' }");
    Case::Put("box/stats/main.c", "int sum(int);\nint main(void) { return sum(3); }\n");
    Case::Put("box/stats/sum.c", "int sum(int n) { return n * (n + 1) / 2; }\n");
    GrideProject^ p = GrideProject::Load(pro);
    Choose(p, ToolchainRules::Word(CompilerKind::Cpp11));
    check(Read(pro)->GetString("toolchain", "") == "cpp11", "cpp11 chosen: the .pro says \"toolchain\": \"cpp11\"");
    String^ c = Compiles(pro);
    check(c == "main.c cpp11 -xc++, sum.c cpp11 -xc++", "cpp11 chosen, a project of .c files alone: every .c to cpp11 as C++ - " + c);
    Choose(p, "auto");
    check(Read(pro)->GetString("toolchain", "") == "auto", "Automatic chosen: \"toolchain\": \"auto\"");
    c = Compiles(pro);
    check(c == "main.c c90, sum.c c90", "Automatic, a project of .c files alone: c90 - " + c);
    String^ before = File::ReadAllText(pro);
    p->Toolchain = "cxx1";
    Choose(p, "cpp11");
    check(p->Toolchain == "cxx1", "a word already meaning the compiler chosen is kept as written (cxx1 is cpp11)");
    p->Toolchain = "auto";
    Choose(p, "auto");
    check(File::ReadAllText(pro) == before, "the same compiler chosen again: the .pro is not written");
    // one C++ file binds the project to cpp11, whatever is chosen
    Case::Put("box/stats/table.cpp", "int table() { return 1; }\n");
    c = Compiles(pro);
    check(c == "main.c cpp11 -xc++, sum.c cpp11 -xc++, table.cpp cpp11", "Automatic with one .cpp: cpp11 throughout - " + c);
    Choose(p, "c90");
    c = Compiles(pro);
    check(c == "main.c cpp11 -xc++, sum.c cpp11 -xc++, table.cpp cpp11", "c90 chosen with one .cpp: cpp11 throughout - " + c);
    Choose(p, "auto");
    // a folder's "auto" is no choice of its own: the project's word reaches its files
    p = GrideProject::Load(pro);
    p->FolderToolchains["Sources"] = "auto";
    p->Toolchain = "cpp11";
    check(ToolchainRules::FromWord(p->ToolchainFor("Sources")) == CompilerKind::Cpp11, "a folder saying auto takes the project's cpp11");

    // a lone file - Black's own planner - with the Compiler box's session word, and with the settings' word
    String^ lone = Case::Put("box/lone/hello.c", "int main(void) { return 0; }\n");
    String^ l = LoneDry(lone, "cpp11", "auto", Target::Windows);
    check(l == "$ src (cpp11) | -xc++", "a lone .c, cpp11 chosen: cpp11, as C++ - " + l);
    l = LoneDry(lone, "auto", "auto", Target::Windows);
    check(l == "$ src (c90) | no -xc++", "a lone .c, Automatic: c90 - " + l);
    l = LoneDry(lone, "auto", "cpp11", Target::Windows);
    check(l == "$ src (cpp11) | -xc++", "a lone .c, Automatic, the settings name cpp11: cpp11, as C++ (as the block takes the settings' word) - " + l);
    l = LoneDry(lone, "c90", "cpp11", Target::Windows);
    check(l == "$ src (c90) | no -xc++", "a lone .c, c90 chosen: the choice wins over the settings' cpp11 - " + l);
    l = LoneDry(lone, "auto", "cl", Target::C6747);
    check(l->StartsWith("$ src (c90)"), "the settings name cl, which does not build for the C6747: the file's own c90 - " + l);
    for each (String^ t in fakes) File::Delete(t);
}

// ---- the projects of one level built together (1.10.48) ----------------------------------------------------------------
// The example ws-signal (examples\projects\ws-signal, copied into the case) built for real with the tools run.cmd puts
// beside workspace.exe: fir, iir, window and report use nothing (level 0), filters uses fir, iir and window, app uses
// filters and report.

ref class Built
{
public:
    List<String^>^ lines = gcnew List<String^>();
    List<BuildMessage^>^ messages = gcnew List<BuildMessage^>();
    BuildSummary^ summary;
    System::Threading::ManualResetEvent^ done = gcnew System::Threading::ManualResetEvent(false);
    void Line(String^ s) { System::Threading::Monitor::Enter(lines); try { lines->Add(s); } finally { System::Threading::Monitor::Exit(lines); } }
    void Listed(BuildMessage^ m) { System::Threading::Monitor::Enter(messages); try { messages->Add(m); } finally { System::Threading::Monitor::Exit(messages); } }
    void Ended(BuildSummary^ s) { summary = s; done->Set(); }
    // the first line that begins so, -1 for none
    int At(String^ start) { for (int i = 0; i < lines->Count; i++) if (lines[i]->StartsWith(start)) return i; return -1; }
    int Count(String^ start) { int n = 0; for each (String^ l in lines) if (l->StartsWith(start)) n++; return n; }
    String^ Closing() { int i = At("=========="); return i < 0 ? "no closing line" : lines[i]; }
    // a project's line in a build of several at once: the worker first where it has one, then the project's name,
    // "1> fir: fir.c ..." (compile 1.24); its project, "" for none
    static String^ ProjectOf(String^ l)
    {
        String^ r = Regex::Replace(l, "^\\d+> ", String::Empty);
        int c = r->IndexOf(": ");
        return c > 0 ? r->Substring(0, c) : String::Empty;
    }
    // the first of a project's lines that, its marks taken off, begins so; -1 for none
    int AtOf(String^ name, String^ start)
    {
        for (int i = 0; i < lines->Count; i++) if (ProjectOf(lines[i]) == name && BuildMessageParser::Unmarked(lines[i])->StartsWith(start)) return i;
        return -1;
    }
    int CountOf(String^ name, String^ start)
    {
        int n = 0;
        for each (String^ l in lines) if (ProjectOf(l) == name && BuildMessageParser::Unmarked(l)->StartsWith(start)) n++;
        return n;
    }
};

static void CopyFolder(String^ from, String^ to)
{
    Directory::CreateDirectory(to);
    for each (String^ f in Directory::GetFiles(from)) File::Copy(f, Path::Combine(to, Path::GetFileName(f)), true);
    for each (String^ d in Directory::GetDirectories(from)) CopyFolder(d, Path::Combine(to, Path::GetFileName(d)));
}

// the projects a build leaves out: those not named
ref class Names_
{
public:
    Names_(List<String^>^ keep) { this->keep = keep; }
    bool Out(GrideProject^ p) { return !keep->Contains(p->Name); }
private:
    List<String^>^ keep;
};

// a build of the workspace's projects, in its order, as Build > Rebuild Workspace starts it; `jobs` lanes; `only`: those
// projects alone (null: all)
static Built^ BuildSpace(String^ grws, Target target, BuildAction action, int jobs, List<String^>^ only)
{
    GrideSettings^ settings = GrideSettings::FromJson(JsonParser::Parse("{}"));
    settings->Env->BuildJobs = jobs;
    Workspace^ w = Workspace::Load(grws, nullptr);
    BuildEngine^ engine = gcnew BuildEngine(settings);
    Built^ b = gcnew Built();
    engine->Output += gcnew TextLineHandler(b, &Built::Line);
    engine->Message += gcnew BuildMessageHandler(b, &Built::Listed);
    engine->Finished += gcnew BuildFinishedHandler(b, &Built::Ended);
    BuildRequest^ r = gcnew BuildRequest();
    r->Projects = w->BuildOrder();
    if (only != nullptr) r->Projects->RemoveAll(gcnew Predicate<GrideProject^>(gcnew Names_(only), &Names_::Out));
    r->Config = "Debug"; r->TargetKind = target; r->Action = action;
    r->WorkspaceDir = w->Directory; r->Space = w;
    if (!engine->StartAsync(r)) { b->lines->Add("not started"); return b; }
    if (!b->done->WaitOne(180000)) b->lines->Add("did not end in 3 minutes");
    return b;
}


// each project's lines in the order one project alone gives them: its started line first, its file's line ("fir.c
// c90 \u2192 masm - 0 errors") and its library's or program's, its Success! line last - and no counter (compile 1.24)
static bool InOwnOrder(Built^ b, String^ name, String^ target)
{
    List<String^>^ own = gcnew List<String^>();
    for each (String^ l in b->lines) if (Built::ProjectOf(l) == name) own->Add(BuildMessageParser::Unmarked(l));
    if (own->Count < 4 || !own[0]->StartsWith("------ Rebuild All started: Project " + name + ", Configuration Debug | " + target + " ------")) return false;
    if (!own[own->Count - 1]->StartsWith("Success! ")) return false;
    int files = 0;
    for each (String^ l in own)
    {
        if (Regex::IsMatch(l, "^\\[\\d+/\\d+\\]")) return false;
        if (l->EndsWith(" - 0 errors")) { if (files == 0 && !l->Contains(L" \u2192 ")) return false; files++; }
    }
    return files == 2;
}

static void Show(String^ title, Built^ b);
static int Find(Built^ b, String^ pattern);
static String^ OldLine(Built^ b, bool commands);

static void Levels(String^ example)
{
    Console::WriteLine("-- the projects of one level built together");
    array<String^>^ signal = gcnew array<String^>{ "fir", "iir", "window", "filters", "report", "app" };
    if (example == nullptr || !Directory::Exists(example)) { check(false, "the example ws-signal is there: " + example); return; }
    if (!File::Exists(Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "c90.exe")) ||
        (gcnew FileInfo(Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "c90.exe")))->Length == 0)
    { check(false, "the tools are beside workspace.exe (run.cmd copies them from GRIDE_TOOLS, else the tree's x64\\Release)"); return; }
    String^ ws = Case::At("ws-signal");
    CopyFolder(example, ws);
    String^ grws = Path::Combine(ws, "Signal.grws");

    // ---- Windows, Debug, four lanes: a Rebuild
    Built^ b = BuildSpace(grws, Target::Windows, BuildAction::Rebuild, 4, nullptr);
    check(b->Closing() == "========== Rebuild All: 6 succeeded, 0 failed, 0 up-to-date, 0 skipped ==========", "Rebuild of ws-signal, Windows, four lanes: " + b->Closing());
    check(b->lines->Count > 0 && b->lines[0] == "Build order: fir, iir, window, filters, report, app", "the Build order line first, as before");
    int closing = b->At("==========");
    bool marked = closing > 1;
    for (int i = 1; i < closing; i++)
    {
        bool one = false;
        for each (String^ n in signal) if (Built::ProjectOf(b->lines[i]) == n) one = true;
        if (!one) { marked = false; Console::WriteLine("      not marked: " + b->lines[i]); }
    }
    check(marked, "every line of a project names it, after the worker where it has one: \"1> fir: \"");
    bool startedOnce = true;
    for each (String^ n in signal) if (b->CountOf(n, "------ Rebuild All started: Project " + n + ", Configuration Debug | Windows ------") != 1) startedOnce = false;
    check(startedOnce, "each project's started line, once, with its mark: fir: ------ Rebuild All started: Project fir, ...");
    array<String^>^ level0 = gcnew array<String^>{ "fir", "iir", "window", "report" };
    int lastStart = -1, firstBuilt = Int32::MaxValue;
    for each (String^ n in level0)
    {
        lastStart = Math::Max(lastStart, b->AtOf(n, "------ Rebuild All started"));
        int built = b->AtOf(n, "Success! ");
        if (built >= 0) firstBuilt = Math::Min(firstBuilt, built);
    }
    check(lastStart >= 0 && lastStart < firstBuilt, "fir, iir, window and report all start before any of them is built: together");
    int filters = b->AtOf("filters", "------ Rebuild All started");
    check(filters > b->AtOf("fir", "Success! ") && filters > b->AtOf("iir", "Success! ") && filters > b->AtOf("window", "Success! "), "filters starts when fir, iir and window are built");
    int app = b->AtOf("app", "------ Rebuild All started");
    check(app > b->AtOf("filters", "Success! ") && app > b->AtOf("report", "Success! "), "app starts when filters and report are built");
    Regex^ lane = gcnew Regex("^(\\d+)> \\w+: ");
    bool inRange = true;
    HashSet<int>^ level0Lanes = gcnew HashSet<int>();
    for each (String^ l in b->lines)
    {
        Match^ m = lane->Match(l);
        if (!m->Success) continue;
        int k = Int32::Parse(m->Groups[1]->Value);
        if (k < 1 || k > 4) inRange = false;
        if (l->Contains(L" c90 \u2192 ") && Built::ProjectOf(l) != "filters" && Built::ProjectOf(l) != "app") level0Lanes->Add(k);
    }
    check(inRange, "every worker's mark is 1> .. 4>: the four are shared, no more steps run at once than four");
    check(level0Lanes->Count >= 2, "the level's compiles ran on different lanes: " + level0Lanes->Count.ToString() + " lanes");
    bool ordered = true;
    for each (String^ n in signal) if (!InOwnOrder(b, n, "Windows")) ordered = false;
    check(ordered, "each project's own lines in the order one project alone gives them");
    String^ firLog = Path::Combine(ws, "filters\\fir\\obj\\Debug\\Win\\fir.build.log");
    String^ log = File::Exists(firLog) ? File::ReadAllText(firLog) : String::Empty;
    check(log->StartsWith("GRIDE rebuild  fir ") && log->Contains("fir.c") && !log->Contains("iir.c") && !log->Contains("window.c") &&
          !log->Contains("report.c") && log->TrimEnd()->Substring(log->TrimEnd()->LastIndexOf(L'\n') + 1)->StartsWith("Success! ") &&
          log->Contains(L"c90 \u2192 masm - 0 errors") && !Regex::IsMatch(log, "\\[\\d+/\\d+\\]"),
          "fir's kept log is fir's alone, whole, with no counter, from its head to its Success! line\n" + log);
    String^ exe = Path::Combine(ws, "app\\out\\Debug\\Win\\app.exe");
    String^ said = String::Empty;
    int rc = -1;
    if (File::Exists(exe))
    {
        System::Diagnostics::ProcessStartInfo^ si = gcnew System::Diagnostics::ProcessStartInfo(exe);
        si->UseShellExecute = false; si->RedirectStandardOutput = true; si->CreateNoWindow = true;
        System::Diagnostics::Process^ p = System::Diagnostics::Process::Start(si);
        said = p->StandardOutput->ReadToEnd()->Trim();
        p->WaitForExit();
        rc = p->ExitCode;
    }
    check(rc == 0 && said == "ws-signal: 5 libraries and 1 prebuilt, checksum 16331", "app.exe, linked after its libraries, runs: " + said);

    // ---- the Output pane's reading of a marked line
    check(BuildMessageParser::Unmarked(L"1> fir: fir.c        c90 \u2192 masm - 0 errors") == L"fir.c        c90 \u2192 masm - 0 errors", "Unmarked: the worker's and the project's marks taken off");
    check(BuildMessageParser::Unmarked("app: ------ Skipped: Project app - iir failed ------") == "------ Skipped: Project app - iir failed ------", "Unmarked: a skipped line read as it is (its colour)");
    BuildMessage^ at = BuildMessageParser::TryParseLocation(BuildMessageParser::Unmarked("2> iir: iir.c:4:5: error: x"), nullptr);
    check(at != nullptr && at->File == "iir.c" && at->Line == 4 && at->Column == 5, "a marked diagnostic still names its place: iir.c:4:5");
    BuildMessage^ single = BuildMessageParser::TryParseLocation(BuildMessageParser::Unmarked("1> account.c:27:43: error: x"), nullptr);
    check(single != nullptr && single->File == "account.c" && single->Line == 27 && single->Column == 43, "a project built alone: the worker's mark alone taken off");
    check(BuildMessageParser::Unmarked("1> c-bank.exe: error: unresolved") == "c-bank.exe: error: unresolved", "a file named first is no project: its name stays");
    check(BuildMessageParser::Unmarked("      a.c:3: note: a -> b") == "      a.c:3: note: a -> b" && BuildMessageParser::Unmarked("> c90.exe -S a.c") == "> c90.exe -S a.c",
          "Unmarked leaves a tool's line and a command line as they are");

    // ---- iir does not compile: filters and app, which reach it, are skipped; fir, window and report are built
    String^ iir = Path::Combine(ws, "filters\\iir\\iir.c");
    String^ good = File::ReadAllText(iir);
    File::WriteAllText(iir, good + "\nthis is not C;\n");
    b = BuildSpace(grws, Target::Windows, BuildAction::Rebuild, 4, nullptr);
    check(b->Closing() == "========== Rebuild All: 3 succeeded, 1 failed, 0 up-to-date, 2 skipped ==========", "iir broken: " + b->Closing());
    check(b->At("filters: ------ Skipped: Project filters - iir failed ------") >= 0 && b->At("app: ------ Skipped: Project app - iir failed ------") >= 0,
          "filters and app skipped, each naming iir");
    check(b->CountOf("filters", "") == 1 && b->CountOf("app", "") == 1, "nothing of filters or app is built: one line each");
    check(b->AtOf("report", "Success! ") >= 0 && b->AtOf("fir", "Success! ") >= 0 && b->AtOf("window", "Success! ") >= 0, "report, fir and window, which do not reach iir, are built");
    int iirFile = b->AtOf("iir", "iir.c ");
    check(iirFile >= 0 && Regex::IsMatch(b->lines[iirFile], "^\\d+> iir: iir\\.c +c90 - \\d+ errors?(, \\d+ warnings?)?$") && iirFile + 1 < b->lines->Count &&
          Regex::IsMatch(b->lines[iirFile + 1], "^\\d+> iir: iir\\.c:\\d+:\\d+: (error|warning): "),
          "iir.c's line says its errors, and the first message is the line under it, after the same marks: " +
          (iirFile >= 0 ? b->lines[iirFile] + " / " + (iirFile + 1 < b->lines->Count ? b->lines[iirFile + 1] : "none") : "none"));
    bool listed = b->messages->Count > 0, iirOnly = true;
    for each (BuildMessage^ m in b->messages)
        if (m->Project != "iir") iirOnly = false;
    bool placed = false;
    for each (BuildMessage^ m in b->messages)
        if (m->Sev == Severity::Error && m->File->EndsWith("iir.c", StringComparison::OrdinalIgnoreCase) && m->Line > 0) placed = true;
    check(listed && iirOnly && placed, "the Error List: iir.c's error, its Project iir - " + b->messages->Count.ToString() + " message(s)");

    // ---- mended: a Build brings up to date what the failure left - iir built, app linked again, the rest up to date
    File::WriteAllText(iir, good);
    b = BuildSpace(grws, Target::Windows, BuildAction::Build, 4, nullptr);
    check(b->Closing() == "========== Build: 2 succeeded, 0 failed, 4 up-to-date, 0 skipped ==========", "iir mended, a Build: " + b->Closing());
    check(b->AtOf("iir", "Success! ") >= 0 && b->AtOf("app", "Success! ") >= 0 && b->AtOf("app", "------ Build started") > b->AtOf("iir", "Success! "),
          "iir built, and app linked again after it");

    // ---- one lane: one project after another, as 1.10.47 wrote it - no marks
    b = BuildSpace(grws, Target::Windows, BuildAction::Rebuild, 1, nullptr);
    check(b->Closing() == "========== Rebuild All: 6 succeeded, 0 failed, 0 up-to-date, 0 skipped ==========", "one lane: " + b->Closing());
    List<String^>^ starts = gcnew List<String^>();
    bool bare = true;
    for each (String^ l in b->lines)
    {
        if (l->StartsWith("------ Rebuild All started: Project ")) starts->Add(l->Substring(36, l->IndexOf(L',') - 36));
        for each (String^ n in signal) if (Built::ProjectOf(l) == n) bare = false;
    }
    check(bare && String::Join(", ", starts) == "fir, iir, window, filters, report, app", "one lane: in the build order, no marks - " + String::Join(", ", starts));

    // ---- the C6747, Debug, four lanes: ar6x writes the libraries, lnk6x links app.out after them
    b = BuildSpace(grws, Target::C6747, BuildAction::Rebuild, 4, nullptr);
    check(b->Closing() == "========== Rebuild All: 6 succeeded, 0 failed, 0 up-to-date, 0 skipped ==========", "Rebuild for the C6747: " + b->Closing());
    ordered = true;
    for each (String^ n in signal) if (!InOwnOrder(b, n, "TMS320C6747")) ordered = false;
    filters = b->AtOf("filters", "------ Rebuild All started");
    app = b->AtOf("app", "------ Rebuild All started");
    check(ordered && filters > b->AtOf("iir", "Success! ") && app > b->AtOf("filters", "Success! ") && app > b->AtOf("report", "Success! "),
          "the C6747: each project's lines in order, filters after its three, app after filters and report");
    int archives = 0;
    for each (String^ l in b->lines) if (Regex::IsMatch(BuildMessageParser::Unmarked(l), "^\\w+\\.lib +ar6x - 0 errors$")) archives++;
    check(archives == 5, "the C6747's five libraries written by ar6x: " + archives.ToString());
    check(File::Exists(Path::Combine(ws, "app\\out\\Debug\\C6747\\app.out")) && b->AtOf("app", "Success!      out\\Debug\\C6747\\app.out") >= 0 &&
          b->AtOf("app", "app.out      lnk6x - 0 errors") >= 0, "app.out linked by lnk6x");

    // ---- Build > Cancel while the first level builds: the projects building stop, nothing more starts
    {
        GrideSettings^ settings = GrideSettings::FromJson(JsonParser::Parse("{}"));
        settings->Env->BuildJobs = 4;
        Workspace^ w = Workspace::Load(grws, nullptr);
        BuildEngine^ engine = gcnew BuildEngine(settings);
        Built^ c = gcnew Built();
        engine->Output += gcnew TextLineHandler(c, &Built::Line);
        engine->Finished += gcnew BuildFinishedHandler(c, &Built::Ended);
        BuildRequest^ r = gcnew BuildRequest();
        r->Projects = w->BuildOrder(); r->Config = "Debug"; r->TargetKind = Target::Windows; r->Action = BuildAction::Rebuild;
        r->WorkspaceDir = w->Directory; r->Space = w;
        engine->StartAsync(r);
        for (int i = 0; i < 2000 && c->AtOf("fir", "------") < 0 && !c->done->WaitOne(0); i++) System::Threading::Thread::Sleep(5);
        engine->Cancel();
        bool ended = c->done->WaitOne(60000);
        check(ended && c->Closing() == "========== Rebuild All cancelled ==========" && c->AtOf("filters", "------ Rebuild All started") < 0 && c->AtOf("app", "------ Rebuild All started") < 0,
              "Cancel during the first level: the build ends cancelled, filters and app never start - " + c->Closing());
    }

    // ---- a project Black's own planner builds is built alone: nothing beside it (GRIDE_OLD_PLANNER: all of them)
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
    List<String^>^ libs = gcnew List<String^>(gcnew array<String^>{ "fir", "iir", "window", "report" });
    b = BuildSpace(grws, Target::Windows, BuildAction::Rebuild, 4, libs);
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", nullptr);
    check(b->Closing() == "========== Rebuild All: 4 succeeded, 0 failed, 0 up-to-date, 0 skipped ==========", "Black's own planner, the four libraries: " + b->Closing());
    bool alone = true;
    String^ last = nullptr;
    HashSet<String^>^ seen = gcnew HashSet<String^>();
    for (int i = 1; i < b->lines->Count && !b->lines[i]->StartsWith("=========="); i++)
    {
        String^ who = Built::ProjectOf(b->lines[i]);
        if (who != last) { if (seen->Contains(who)) alone = false; seen->Add(who); last = who; }
    }
    check(alone && seen->Count == 4, "built alone: each project's lines all together, one project after another");
    Show("ws-signal's four libraries, GRIDE_OLD_PLANNER, four lanes", b);
    check(Find(b, L"^[1-4]> fir: fir\\.c +c90 \u2192 masm - 0 errors$") >= 0 && b->At("fir: Success!      0 errors, 0 warnings   ") >= 0 &&
          OldLine(b, false) == nullptr, L"Black's own planner in a workspace: the worker, then the project - 1> fir: fir.c        c90 \u2192 masm - 0 errors");
}

// ---- Black's own planner prints the console of compile 1.24 (Setup 1.10.50) ---------------------------------------------
// A CCS project, a Visual Studio project, a changed toolchain page or GRIDE_OLD_PLANNER: the build is Black's own planner's,
// and its screen is the block's - one line a file ("1> account.c    c90 -> masm - 0 errors"), the link's or the archive's
// line by the file it writes, the tools' errors under it after the same worker, "not run" for what the build did not
// reach, "Success!" / "Failed!" last; no counter, no banner, no "$ ..." / "[LINK]" / "[built ...]", commands only when
// asked. Each build's lines are written out, so that the run shows them.

// one project built alone, as Build > Rebuild Project starts it
static Built^ BuildAlone(GrideProject^ p, Target target, BuildAction action, int jobs, bool commands)
{
    GrideSettings^ settings = GrideSettings::FromJson(JsonParser::Parse("{}"));
    settings->Env->BuildJobs = jobs;
    settings->Env->ShowCommandLines = commands;
    Workspace^ w = Workspace::ForSingleProject(p);
    BuildEngine^ engine = gcnew BuildEngine(settings);
    Built^ b = gcnew Built();
    engine->Output += gcnew TextLineHandler(b, &Built::Line);
    engine->Message += gcnew BuildMessageHandler(b, &Built::Listed);
    engine->Finished += gcnew BuildFinishedHandler(b, &Built::Ended);
    BuildRequest^ r = gcnew BuildRequest();
    r->Projects = w->BuildOrder(); r->Config = "Debug"; r->TargetKind = target; r->Action = action;
    r->WorkspaceDir = w->Directory; r->Space = w;
    if (!engine->StartAsync(r)) { b->lines->Add("not started"); return b; }
    if (!b->done->WaitOne(180000)) b->lines->Add("did not end in 3 minutes");
    return b;
}

static void Show(String^ title, Built^ b)
{
    Console::WriteLine("      ---- " + title);
    for each (String^ l in b->lines) Console::WriteLine("      | " + l);
}

static int Find(Built^ b, String^ pattern)
{
    for (int i = 0; i < b->lines->Count; i++) if (Regex::IsMatch(b->lines[i], pattern)) return i;
    return -1;
}

// none of the old planner's lines: no counter, no banner, no "$ group" / "[tool]  a.c  ->  ..." / "[LINK]" / "[built ...]"
// / "[linked ...]" / "[archived ...]" / "------ built" line, no "tool returned n" line, no command unless asked
static String^ OldLine(Built^ b, bool commands)
{
    for each (String^ l in b->lines)
    {
        String^ u = BuildMessageParser::Unmarked(l);
        if (Regex::IsMatch(u, "\\[\\d+/\\d+\\]") || u->Contains(L"\u00A9") || u->StartsWith("$ ") || Regex::IsMatch(u, "^\\[[\\w.-]+\\]  ") ||
            u->StartsWith("[LINK]") || u->StartsWith("[built ") || u->StartsWith("[linked ") || u->StartsWith("[archived ") ||
            u->StartsWith("------ built") || u->Contains(" returned ") || u->Contains("did not link it") || u->Contains("did not archive them") ||
            (!commands && u->StartsWith("> ")))
            return l;
    }
    return nullptr;
}

static String^ LastLine(Built^ b)
{
    int closing = b->At("==========");
    return closing > 0 ? b->lines[closing - 1] : "none";
}

static void OwnPlanner(String^ example)
{
    Console::WriteLine("-- Black's own planner prints the console of compile 1.24");
    if (example == nullptr) { check(false, "the examples are there"); return; }
    String^ examples = Path::GetDirectoryName(Path::GetFullPath(example)->TrimEnd(L'\\'));
    String^ bank = Case::At("own\\c-bank");
    CopyFolder(Path::Combine(examples, "c-bank"), bank);
    String^ account = Path::Combine(bank, "account.c"), ^main = Path::Combine(bank, "main.c");
    String^ goodAccount = File::ReadAllText(account), ^goodMain = File::ReadAllText(main);
    String^ arrow = L" \u2192 ";
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
    try
    {
        for each (Target t in gcnew array<Target>{ Target::Windows, Target::C6747 })
        {
            bool win = t == Target::Windows;
            String^ tw = win ? "Windows" : "C6747";
            String^ as = win ? "masm" : "asm6x";
            String^ ld = win ? "link" : "lnk6x";
            String^ program = win ? "c-bank.exe" : "c-bank.out";
            String^ out = win ? "out\\\\Debug\\\\Win\\\\" : "out\\\\Debug\\\\C6747\\\\";

            // a clean build
            Built^ b = BuildAlone(GrideProject::Load(Path::Combine(bank, "c-bank.pro")), t, BuildAction::Rebuild, 2, false);
            Show("c-bank, " + tw + ", Rebuild, GRIDE_OLD_PLANNER", b);
            check(b->At("[GRIDE_OLD_PLANNER is set - this build is planned by Black's own planner, not by compile.dll]") >= 0, tw + ": Black's own planner built it, and says so");
            check(Find(b, "^[12]> account\\.c +c90" + arrow + as + " - 0 errors$") >= 0 && Find(b, "^[12]> main\\.c +c90" + arrow + as + " - 0 errors$") >= 0,
                  tw + ": one line a file, its worker first: N> account.c    c90" + arrow + as + " - 0 errors");
            check(Find(b, "^1> " + Regex::Escape(program) + " +" + ld + " - 0 errors$") >= 0, tw + ": the link's line by the file it writes: 1> " + program + "   " + ld + " - 0 errors");
            check(Regex::IsMatch(LastLine(b), "^Success!      " + out + Regex::Escape(program) + "   0 errors, 0 warnings   \\d+\\.\\d s$"), tw + ": the last line - " + LastLine(b));
            String^ old = OldLine(b, false);
            check(old == nullptr, tw + ": none of the old planner's lines, no command - " + (old == nullptr ? "none" : old));
            if (win)
            {
                String^ log = Path::Combine(bank, "obj\\Debug\\Win\\c-bank.build.log");
                String^ text = File::Exists(log) ? File::ReadAllText(log) : String::Empty;
                array<String^>^ kept = text->Replace("\r", String::Empty)->TrimEnd(L'\n')->Split(L'\n');
                check(Regex::IsMatch(text, "(?m)^[12]> account\\.c +c90" + arrow + "masm - 0 errors\\r?$") && text->Contains("\n> ") && !Regex::IsMatch(text, "\\[\\d+/\\d+\\]") &&
                      kept[kept->Length - 1]->StartsWith("Success!      out\\Debug\\Win\\c-bank.exe   0 errors, 0 warnings   "),
                      "the kept log: the file's line as on the screen, the commands under it, no counter, Success! last\n" + text);

                // up to date
                b = BuildAlone(GrideProject::Load(Path::Combine(bank, "c-bank.pro")), t, BuildAction::Build, 2, false);
                Show("c-bank, Windows, Build again", b);
                check(b->At("account.c    c90" + arrow + "masm - up to date") >= 0 && b->At("c-bank.exe   link - up to date") >= 0 &&
                      LastLine(b)->StartsWith("Success!      out\\Debug\\Win\\c-bank.exe   0 errors, 0 warnings   "),
                      "a Build with nothing to do: each file up to date, the link up to date, Success!");

                // the commands, when asked
                b = BuildAlone(GrideProject::Load(Path::Combine(bank, "c-bank.pro")), t, BuildAction::Rebuild, 1, true);
                Show("c-bank, Windows, Rebuild, show command lines", b);
                int file = Find(b, "^1> account\\.c +c90" + arrow + "masm - 0 errors$");
                check(file >= 0 && file + 2 < b->lines->Count && b->lines[file + 1]->StartsWith("> ") && b->lines[file + 1]->Contains("c90") &&
                      b->lines[file + 2]->StartsWith("> ") && b->lines[file + 2]->Contains("masm") && OldLine(b, true) == nullptr,
                      "show command lines: each command after its file's line");
            }

            // a compile error: the file's line with its errors, the message under it, what was not reached, Failed!
            File::WriteAllText(account, goodAccount + "\nthis is not C;\n");
            b = BuildAlone(GrideProject::Load(Path::Combine(bank, "c-bank.pro")), t, BuildAction::Rebuild, 1, false);
            File::WriteAllText(account, goodAccount);
            Show("c-bank, " + tw + ", account.c broken", b);
            int bad = Find(b, "^1> account\\.c +c90 - \\d+ errors?(, \\d+ warnings?)?$");
            check(bad >= 0 && bad + 1 < b->lines->Count && Regex::IsMatch(b->lines[bad + 1], "^1> account\\.c:\\d+:\\d+: (error|warning): "),
                  tw + ": account.c's line with only the tool that ran, its first message under it - " + (bad >= 0 && bad + 1 < b->lines->Count ? b->lines[bad + 1] : "none"));
            check(b->At("not run       main.c       c90" + arrow + as) >= 0 && b->At("not run       " + program + "   " + ld) >= 0,
                  tw + ": not run       main.c       c90" + arrow + as + " / not run       " + program + "   " + ld);
            check(Regex::IsMatch(LastLine(b), "^Failed!       [1-9]\\d* errors?, \\d+ warnings?   \\d+\\.\\d s$"), tw + ": Failed! last - " + LastLine(b));
            bool placed = false;
            for each (BuildMessage^ m in b->messages) if (m->Sev == Severity::Error && m->File->EndsWith("account.c", StringComparison::OrdinalIgnoreCase) && m->Line > 0) placed = true;
            check(placed, tw + ": the Error List still has account.c's error with its line");
            check(OldLine(b, false) == nullptr, tw + ": none of the old lines in a failed build");

            // a failed link: a name nothing defines
            File::WriteAllText(main, goodMain + "\nvoid broken(void);\nvoid call_broken(void) { broken(); }\n");
            b = BuildAlone(GrideProject::Load(Path::Combine(bank, "c-bank.pro")), t, BuildAction::Rebuild, 2, false);
            File::WriteAllText(main, goodMain);
            Show("c-bank, " + tw + ", a link that fails", b);
            int link = Find(b, "^1> " + Regex::Escape(program) + " +" + ld + " - [1-9]\\d* errors?(, \\d+ warnings?)?$");
            check(link >= 0 && link + 1 < b->lines->Count && b->lines[link + 1]->StartsWith("1> ") && b->lines[link + 1]->Contains("error") &&
                  b->lines[link + 1]->Contains("broken"), tw + ": the link's line with its errors, what it said under it - " + (link >= 0 && link + 1 < b->lines->Count ? b->lines[link + 1] : "none"));
            check(Regex::IsMatch(LastLine(b), "^Failed!       [1-9]\\d* errors?, \\d+ warnings?   \\d+\\.\\d s$") && OldLine(b, false) == nullptr,
                  tw + ": Failed! last, none of the old lines - " + LastLine(b));
        }

        // a library, Windows: the objects kept (Black's own planner archives a CCS library only)
        GrideProject^ fir = GrideProject::Load(Case::At("ws-signal\\filters\\fir\\fir.pro"));
        Built^ b = BuildAlone(fir, Target::Windows, BuildAction::Rebuild, 2, false);
        Show("fir (a library), Windows, Rebuild, GRIDE_OLD_PLANNER", b);
        check(Find(b, "^1> fir\\.c +c90" + arrow + "masm - 0 errors$") >= 0 && Regex::IsMatch(LastLine(b), "^Success!      0 errors, 0 warnings   \\d+\\.\\d s$") &&
              OldLine(b, false) == nullptr, "a library on Windows: its file's line, Success! with no program - " + LastLine(b));
    }
    finally { Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", nullptr); }

    // the CCS examples, which Black's own planner builds whatever is set: a program and a library
    String^ hello = Case::At("own\\ccs\\Hello"), ^mathlib = Case::At("own\\ccs\\MathLib");
    CopyFolder(Path::Combine(examples, "ccs\\Hello"), hello);
    CopyFolder(Path::Combine(examples, "ccs\\MathLib"), mathlib);
    Built^ b = BuildAlone(CcsProjectReader::Read(hello, String::Empty), Target::C6747, BuildAction::Rebuild, 2, false);
    Show("the CCS example Hello, C6747, Rebuild", b);
    check(Find(b, "^1> hello\\.c +c90" + arrow + "asm6x - 0 errors$") >= 0 && Find(b, "^1> Hello\\.out +lnk6x - 0 errors$") >= 0 &&
          Regex::IsMatch(LastLine(b), "^Success!      \\S*Hello\\.out   0 errors, 0 warnings   \\d+\\.\\d s$") && OldLine(b, false) == nullptr,
          "the CCS program Hello: hello.c's line, Hello.out's by lnk6x, Success! - " + LastLine(b));
    b = BuildAlone(CcsProjectReader::Read(mathlib, String::Empty), Target::C6747, BuildAction::Rebuild, 2, false);
    Show("the CCS example MathLib (a library), C6747, Rebuild", b);
    check(Find(b, "^[12]> mathlib\\.c +c90" + arrow + "asm6x - 0 errors$") >= 0 && Find(b, "^1> MathLib\\.lib +ar6x - 0 errors$") >= 0 &&
          Regex::IsMatch(LastLine(b), "^Success!      \\S*MathLib\\.lib   0 errors, 0 warnings   \\d+\\.\\d s$") && OldLine(b, false) == nullptr,
          "the CCS library MathLib: its files' lines, MathLib.lib's by ar6x, Success! - " + LastLine(b));
    String^ stats = Path::Combine(mathlib, "stats.c");
    File::AppendAllText(stats, "\nint stats_broken(void) { return undeclared_name; }\n");
    b = BuildAlone(CcsProjectReader::Read(mathlib, String::Empty), Target::C6747, BuildAction::Build, 1, false);
    Show("the CCS example MathLib, stats.c broken, C6747, Build", b);
    int bad = Find(b, "^1> stats\\.c +c90 - [1-9]\\d* errors?(, \\d+ warnings?)?$");
    check(bad >= 0 && bad + 1 < b->lines->Count && Regex::IsMatch(b->lines[bad + 1], "^1> stats\\.c:\\d+:\\d+: error: ") &&
          b->At("mathlib.c    c90" + arrow + "asm6x - up to date") >= 0 && b->At("not run       MathLib.lib  ar6x") >= 0 &&
          Regex::IsMatch(LastLine(b), "^Failed!       [1-9]\\d* errors?, \\d+ warnings?   \\d+\\.\\d s$"),
          "the CCS library with an error: mathlib.c up to date, stats.c's errors, MathLib.lib not run, Failed! - " + LastLine(b));
}

// ---- Struct member alignment (2026-12-30): the .pro's "structAlignment", Project > Properties' row, Black's own planner's
// -Zp<n> to c90 and cpp11 (8 the default: no key, no switch). The compilers here may not know -Zp yet: only the commands
// of a dry run are looked at.

// the compile commands of a dry run of Black's own planner, "" when it named none; `lines` gets every line it wrote
static String^ OwnDryCompiles(GrideProject^ p, Target target, List<String^>^% lines)
{
    GrideSettings^ settings = GrideSettings::FromJson(JsonParser::Parse("{}"));
    Workspace^ w = Workspace::ForSingleProject(p);
    BuildEngine^ engine = gcnew BuildEngine(settings);
    Built^ b = gcnew Built();
    engine->Output += gcnew TextLineHandler(b, &Built::Line);
    engine->Message += gcnew BuildMessageHandler(b, &Built::Listed);
    engine->Finished += gcnew BuildFinishedHandler(b, &Built::Ended);
    BuildRequest^ r = gcnew BuildRequest();
    r->Projects = w->BuildOrder(); r->Config = "Debug"; r->TargetKind = target; r->Action = BuildAction::Rebuild;
    r->DryRun = true; r->WorkspaceDir = w->Directory; r->Space = w;
    lines = b->lines;
    if (!engine->StartAsync(r)) { b->lines->Add("not started"); return String::Empty; }
    if (!b->done->WaitOne(60000)) b->lines->Add("did not end in a minute");
    List<String^>^ r2 = gcnew List<String^>();
    for each (String^ l in b->lines) if (l->Contains("c90.exe\"") || l->Contains("cpp11.exe\"")) r2->Add(l);
    return String::Join("\n", r2);
}

static int Occurrences(String^ text, String^ what)
{
    int n = 0;
    for (int at = text->IndexOf(what); at >= 0; at = text->IndexOf(what, at + 1)) n++;
    return n;
}

static void Packing()
{
    Console::WriteLine("-- Struct member alignment: the .pro's structAlignment and Black's own planner's -Zp");
    // the model: read, kept on a write, no key for 8 ("default" read is 8, never written), a value Black cannot read left as written
    String^ pro = Case::Put("pack/p4/p4.pro", "{ 'name': 'p4', 'groups': { 'Sources': ['*.c'] }, 'structAlignment': 4, 'toolchain': 'auto' }");
    Case::Put("pack/p4/main.c", "struct s { char c; double d; };\nint main(void) { return (int)sizeof(struct s) - 12; }\n");
    GrideProject^ p = GrideProject::Load(pro);
    check(p->StructAlignment == 4, "\"structAlignment\": 4 read: " + p->StructAlignment);
    p->ProgramArgs->Add("x");
    p->IsDirty = true;
    p->Save();
    check(Read(pro)->Get("structAlignment") != nullptr && Read(pro)->GetInt("structAlignment", 0) == 4 && Read(pro)->Get("structAlignment")->Kind == JsonKind::Number,
          "a save for another change keeps \"structAlignment\": 4 - " + File::ReadAllText(pro));
    p->StructAlignment = 8;
    p->Save();
    check(!Read(pro)->Has("structAlignment"), "8 (the default) chosen: the .pro has no \"structAlignment\" - " + File::ReadAllText(pro));
    check(GrideProject::Load(pro)->StructAlignment == 8, "a .pro with no \"structAlignment\" is 8");
    String^ said = Case::Put("pack/d/d.pro", "{ 'name': 'd', 'groups': { 'Sources': [] }, 'structAlignment': 'default' }");
    GrideProject^ d = GrideProject::Load(said);
    check(d->StructAlignment == 8, "\"structAlignment\": \"default\" is read as 8");
    d->ProgramArgs->Add("y"); d->Save();
    check(!Read(said)->Has("structAlignment"), "\"default\" is never written: no key after a save");
    String^ odd = Case::Put("pack/odd/odd.pro", "{ 'name': 'odd', 'groups': { 'Sources': [] }, 'structAlignment': 3 }");
    GrideProject^ o = GrideProject::Load(odd);
    o->ProgramArgs->Add("z"); o->Save();
    check(o->StructAlignment == 8 && Read(odd)->GetInt("structAlignment", 0) == 3, "a value that is none of 1 2 4 8 16 builds as 8 and stays in the .pro as written");
    o->StructAlignment = 16; o->Save();
    check(Read(odd)->GetInt("structAlignment", 0) == 16, "16 chosen over it: \"structAlignment\": 16");
    List<Target>^ win = gcnew List<Target>(); win->Add(Target::Windows);
    GrideProject^ fresh = GrideProject::CreateNew(Case::At("pack"), "fresh", Language::C90, "Empty", win);
    fresh->Save();
    check(!Read(fresh->FilePath)->Has("structAlignment"), "a new project's .pro has no \"structAlignment\"");
    check(String::Join(",", gcnew array<String^>{ GrideProject::StructAlignmentRefusal(1, Target::C6747), GrideProject::StructAlignmentRefusal(8, Target::C6747) == nullptr ? "-" : "?",
                                                  GrideProject::StructAlignmentRefusal(2, Target::Windows) == nullptr ? "-" : "?" }) ==
          "structAlignment 1 is not supported for the C6747: its loads are aligned only,-,-", "the C6747 refuses 1, 2 and 4, takes 8 and 16; Windows takes all");

    // Black's own planner (GRIDE_OLD_PLANNER): -Zp4 in the c90 and the cpp11 commands, nothing for 8
    List<String^>^ fakes = gcnew List<String^>();
    for each (String^ t in gcnew array<String^>{ "c90.exe", "cpp11.exe", "masm.exe", "link.exe", "asm6x.exe", "lnk6x.exe" })
    {
        String^ at = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, t);
        if (File::Exists(at)) continue;
        File::WriteAllText(at, String::Empty);
        fakes->Add(at);
    }
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
    try
    {
        List<String^>^ lines;
        p = GrideProject::Load(pro);
        p->StructAlignment = 4; p->Save();
        String^ c = OwnDryCompiles(GrideProject::Load(pro), Target::Windows, lines);
        Console::WriteLine("      c90, structAlignment 4: " + c);
        check(c->Contains("c90.exe\"") && Occurrences(c, " -Zp4") == 1, "Black's own planner: the c90 command has -Zp4");
        String^ cpp = Case::Put("pack/cpp/cpp.pro", "{ 'name': 'cpp', 'groups': { 'Sources': ['*.cpp'] }, 'structAlignment': 4 }");
        Case::Put("pack/cpp/main.cpp", "struct s { char c; double d; };\nint main() { return (int)sizeof(s) - 12; }\n");
        c = OwnDryCompiles(GrideProject::Load(cpp), Target::Windows, lines);
        Console::WriteLine("      cpp11, structAlignment 4: " + c);
        check(c->Contains("cpp11.exe\"") && Occurrences(c, " -Zp4") == 1, "Black's own planner: the cpp11 command has -Zp4");
        p = GrideProject::Load(pro); p->StructAlignment = 8; p->Save();
        c = OwnDryCompiles(GrideProject::Load(pro), Target::Windows, lines);
        check(c->Contains("c90.exe\"") && !c->Contains("-Zp"), "8 (the default): no -Zp - " + c);
        p = GrideProject::Load(pro); p->StructAlignment = 16; p->Save();
        c = OwnDryCompiles(GrideProject::Load(pro), Target::C6747, lines);
        check(c->Contains("c90.exe\"") && c->Contains(" -Zp16"), "the C6747 takes 16: -Zp16 - " + c);
        p = GrideProject::Load(pro); p->StructAlignment = 4; p->Save();
        c = OwnDryCompiles(GrideProject::Load(pro), Target::C6747, lines);
        bool refused = false;
        for each (String^ l in lines) if (l->Contains("structAlignment 4 is not supported for the C6747: its loads are aligned only")) refused = true;
        check(refused && c->Length == 0, "the C6747 with 4: the plan error, nothing compiled - " + String::Join(" / ", lines));
        // a value that is none of 1 2 4 8 16, and a number written as a string: refused as compile.dll refuses them, in its
        // words, nothing compiled (2026-12-31; Black's own planner built with 8 and said nothing)
        for each (String^ v in gcnew array<String^>{ "3", "'4'" })
        {
            String^ bad = Case::Put("pack/bad/bad.pro", "{ 'name': 'bad', 'groups': { 'Sources': ['*.c'] }, 'structAlignment': " + v + " }");
            Case::Put("pack/bad/main.c", "int main(void) { return 0; }\n");
            GrideProject^ b = GrideProject::Load(bad);
            String^ want = "bad.pro's \"structAlignment\" is " + v->Replace("'", "\"") + ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)";
            check(b->StructAlignmentProblem() == want, "structAlignment " + v + ": the block's words - " + b->StructAlignmentProblem());
            c = OwnDryCompiles(b, Target::Windows, lines);
            bool said = false;
            for each (String^ l in lines) if (l->Contains(want)) said = true;
            check(said && c->Length == 0, "Black's own planner refuses structAlignment " + v + ", nothing compiled - " + String::Join(" / ", lines));
        }
    }
    finally { Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", nullptr); }

    // a Visual Studio project (Black's own planner whatever is set): its StructMemberAlignment is the configuration's
    String^ head = "<?xml version='1.0' encoding='utf-8'?>\r\n<Project DefaultTargets='Build' xmlns='http://schemas.microsoft.com/developer/msbuild/2003'>\r\n"
                   "<ItemGroup><ProjectConfiguration Include='Debug|x64'><Configuration>Debug</Configuration><Platform>x64</Platform></ProjectConfiguration>"
                   "<ProjectConfiguration Include='Release|x64'><Configuration>Release</Configuration><Platform>x64</Platform></ProjectConfiguration></ItemGroup>\r\n";
    // written as it is (Case::Put would turn the condition's ' into ")
    Case::Put("pack/vs/main.c", "int main(void) { return 0; }\r\n");
    String^ vcx = Case::At("pack/vs/packed.vcxproj");
    File::WriteAllText(vcx, head + "<ItemDefinitionGroup Condition=\"'$(Configuration)|$(Platform)'=='Debug|x64'\"><ClCompile><StructMemberAlignment>4Bytes</StructMemberAlignment></ClCompile></ItemDefinitionGroup>\r\n"
                            "<ItemGroup><ClCompile Include='main.c' /></ItemGroup>\r\n</Project>\r\n");
    GrideProject^ v = VsProjectReader::Read(vcx, String::Empty);
    check(v->StructAlignmentFor("Debug") == 4 && v->StructAlignmentFor("Release") == 8, "a Visual Studio project: Debug's 4Bytes is 4, Release (not said) 8");
    List<String^>^ vl;
    String^ vc = OwnDryCompiles(v, Target::Windows, vl);
    Console::WriteLine("      Visual Studio project, c90, Debug: " + vc);
    check(vc->Contains("c90.exe\"") && Occurrences(vc, " -Zp4") == 1, "a Visual Studio project built by c90: -Zp4 from its StructMemberAlignment");
    for each (String^ t in fakes) File::Delete(t);
}

int main(array<String^>^ args)
{
    Case::Root = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "case");
    if (Directory::Exists(Case::Root)) Directory::Delete(Case::Root, true);
    Directory::CreateDirectory(Case::Root);
    if (!String::IsNullOrEmpty(GrideBlock::Block::Problem)) { Console::WriteLine("compile.dll cannot be used: " + GrideBlock::Block::Problem); return 2; }
    PutSignal("Signal");
    try
    {
        FourKeys();
        Ordering();
        RingChecks();
        Written();
        MissingEntries();
        TakeIn();
        RemoveChecks();
        Solution();
        CompilerBox();
        Packing();
        Levels(args->Length > 0 ? args[0] : nullptr);
        OwnPlanner(args->Length > 0 ? args[0] : nullptr);
    }
    catch (Exception^ ex) { check(false, "no exception: " + ex->ToString()); }
    Console::WriteLine(String::Format("{0} checks, {1} failed", checks, failed));
    return failed == 0 ? 0 : 1;
}
