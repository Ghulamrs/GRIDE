// Black's model of a workspace of Setup 1.10.47 (the workspace design's 4.2, 4.3, 4.8 and 4.9), checked without a
// window: the four keys of a .pro read and written (a key not changed stays as the file had it), the graph's order and
// levels, a ring refused in the dependencies model with the ring in words, the model written back (a dependsOn name of
// a .pro becomes a reference with "link": false), a missing project's entry kept in the .grws and the question's Yes
// and No, the projects a reference reaches taken in when a workspace or a lone .pro opens, Remove Project taking the
// references with it, and a Visual Studio solution's ProjectReference surviving the .grws Black writes for it. And the
// toolbar's Compiler box (1.10.47): its word written to a .pro and planned by the block, and a lone file's session word
// and the settings' word taken by Black's own planner.
// run.cmd builds this against Black's headers into its own TEMP folder and runs it there; every file it reads it
// writes itself, under <its folder>\case.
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
    array<String^>^ fakes = gcnew array<String^>{ "c90.exe", "cpp11.exe", "masm.exe", "link.exe", "asm6x.exe", "lnk6x.exe" };
    for each (String^ t in fakes) File::WriteAllText(Path::Combine(AppDomain::CurrentDomain->BaseDirectory, t), String::Empty);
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
    for each (String^ t in fakes) File::Delete(Path::Combine(AppDomain::CurrentDomain->BaseDirectory, t));
}

int main()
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
    }
    catch (Exception^ ex) { check(false, "no exception: " + ex->ToString()); }
    Console::WriteLine(String::Format("{0} checks, {1} failed", checks, failed));
    return failed == 0 ? 0 : 1;
}
