// =============================================================================
//  CcsEdits.h - GRIDE's own changes to a CCS project, kept in a file beside it
//  (2026-12-17, the user's "keep changes in workspace"; 2026-12-18, "file beside the project").
//
//  A CCS 7.4 / 5.5 project (.project, .cproject, .ccsproject) or a CCS 3.x one
//  (.pjt) is never written. What the user changes of it in GRIDE - a
//  configuration's include folders, defines, libraries and Compiler Options, the
//  files of the project and which configuration builds them - is kept as
//  "edits", the same in the three outlooks and in the block (gride_compile.h's
//  projectAsPro):
//
//    "edits": {
//      "files": { "add": [...], "remove": [...] },
//      "configurations": {
//        "Debug": { "includes":  { "add": [...], "remove": [...] },
//                   "defines":   { "add": [...], "remove": [...] },
//                   "libraries": { "add": [...], "remove": [...] },
//                   "options":   { "<compiler option id>": "value" },
//                   "exclude":   { "add": [...], "remove": [...] } } } }
//
//  A path is written with '/', relative to the project folder inside it, else
//  absolute; two paths are one when they name one place, case aside; a define is
//  compared as it is written. A list is CCS's less "remove", then the "add" not
//  already there. Nothing the user has not changed is kept: the edits are what
//  the project in GRIDE differs by from the project as the CCS files alone say it
//  (GrideProject::CcsBase), worked out afresh at each save - so a value changed
//  back, or one CCS has come to say itself, leaves nothing behind.
//
//  They are kept in the project's own folder, in GRIDE's .gride folder there
//  (where it builds): .gride\edits.json, a .pjt's .gride\<name>.edits.json -
//  one file the three outlooks read at every open and write at every change,
//  and the block reads for a .pjt (compile's ccsEditsFile). No file when nothing
//  is changed. Neither the workspace nor settings.json holds them.
// =============================================================================
#pragma once
#include "GrideProject.h"
#include "../../../../common/compile/clr/Block.h"

namespace Gride { namespace Model {

    using namespace System;
    using namespace System::IO;
    using namespace System::Collections::Generic;
    using namespace Gride::Core;
    using namespace Gride::Settings;
    using namespace GrideBlock;

    public ref class CcsEdits abstract sealed
    {
    public:
        // the edits' configuration names, as CCS and the three outlooks spell them
        static array<String^>^ Names() { return gcnew array<String^>{ "Debug", "Release" }; }

        // a path as the edits keep it; a bare name (libc.a) as it is
        static String^ Spelled(GrideProject^ p, String^ s)
        {
            String^ t = s == nullptr ? String::Empty : s->Trim();
            if (IsBare(t)) return t;
            String^ abs = PathUtil::MakeAbsolute(p->ProjectDir, t);
            String^ rel = p->ToRelative(abs);
            return (Path::IsPathRooted(rel) || rel->StartsWith("..") ? abs : rel)->Replace(L'\\', L'/');
        }

        static bool IsBare(String^ s) { return s->IndexOfAny(gcnew array<wchar_t>{ L'/', L'\\', L':' }) < 0; }

        // one entry of a list, as the block's samePlace: a path by its place, a define by its text
        static bool Same(GrideProject^ p, String^ a, String^ b, bool paths)
        {
            if (!paths) return String::Equals(a->Trim(), b->Trim());
            if (IsBare(a->Trim()) && IsBare(b->Trim())) return String::Equals(a->Trim(), b->Trim(), StringComparison::OrdinalIgnoreCase);
            return String::Compare(Place(p, a), Place(p, b), true) == 0;
        }

        // where a path is: "inc", "inc/" and "inc\" are one folder, as the block's samePlace and Grey's and White's have it
        // (the review of 2026-12-17: Path::GetFullPath keeps the last separator, and inc/ typed for CCS's inc was a change)
        static String^ Place(GrideProject^ p, String^ s)
        {
            String^ abs = PathUtil::MakeAbsolute(p->ProjectDir, s->Trim());
            if (abs == nullptr) return String::Empty;
            while (abs->Length > 3 && (abs->EndsWith("\\") || abs->EndsWith("/"))) abs = abs->Substring(0, abs->Length - 1);
            return abs;
        }

        static bool Has(GrideProject^ p, List<String^>^ list, String^ s, bool paths)
        {
            for each (String^ x in list) if (Same(p, x, s, paths)) return true;
            return false;
        }

        // CCS's list with the edit laid over it
        static List<String^>^ Edited(GrideProject^ p, List<String^>^ ccs, JsonValue^ edit, bool paths)
        {
            List<String^>^ r = gcnew List<String^>();
            List<String^>^ remove = edit == nullptr ? gcnew List<String^>() : edit->GetStringList("remove");
            List<String^>^ add = edit == nullptr ? gcnew List<String^>() : edit->GetStringList("add");
            for each (String^ s in ccs) if (!Has(p, remove, s, paths)) r->Add(s);
            for each (String^ s in add) if (!Has(p, r, s, paths)) r->Add(paths ? Spelled(p, s) : s->Trim());
            return r;
        }

        // { "add", "remove" } of what `now` has and `ccs` has not, and the other way; null when they hold the same
        static JsonValue^ Difference(GrideProject^ p, List<String^>^ ccs, List<String^>^ now, bool paths)
        {
            List<String^>^ add = gcnew List<String^>();
            List<String^>^ remove = gcnew List<String^>();
            for each (String^ s in now) if (!Has(p, ccs, s, paths) && !Has(p, add, s, paths)) add->Add(paths ? Spelled(p, s) : s->Trim());
            for each (String^ s in ccs) if (!Has(p, now, s, paths) && !Has(p, remove, s, paths)) remove->Add(paths ? Spelled(p, s) : s->Trim());
            if (add->Count == 0 && remove->Count == 0) return nullptr;
            JsonValue^ o = JsonValue::MakeObject();
            if (add->Count > 0) o->SetList("add", add);
            if (remove->Count > 0) o->SetList("remove", remove);
            return o;
        }

        static BuildConfiguration^ ConfigOf(GrideProject^ p, String^ name)
        {
            for each (BuildConfiguration^ c in p->Configurations)
                if (String::Compare(c->Config, name, true) == 0) return c;
            return nullptr;
        }

        // the files a project shows that the edits speak of: a library or object is the configurations' (their libraries)
        static List<String^>^ ShownFiles(GrideProject^ p)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ f in p->AllFiles()) if (!GrideProject::IsLinkable(f)) r->Add(f);
            return r;
        }

        // **The edits of a project**: what it differs by from its CcsBase; null when nothing
        static JsonValue^ Of(GrideProject^ p)
        {
            if (p == nullptr || !p->TakesCcsEdits) return nullptr;
            GrideProject^ base = p->CcsBase;
            JsonValue^ edits = JsonValue::MakeObject();
            JsonValue^ files = Difference(p, ShownFiles(base), ShownFiles(p), true);
            if (files != nullptr) edits->SetValue("files", files);
            // what a configuration builds, of the files the project has now: one taken out of it leaves no exclusion behind
            List<String^>^ every = p->AllFiles();
            JsonValue^ configurations = JsonValue::MakeObject();
            for each (String^ name in Names())
            {
                BuildConfiguration^ b = ConfigOf(base, name);
                BuildConfiguration^ n = ConfigOf(p, name);
                if (b == nullptr || n == nullptr) continue;
                JsonValue^ one = JsonValue::MakeObject();
                JsonValue^ d;
                if ((d = Difference(p, b->IncludeDirs, n->IncludeDirs, true)) != nullptr) one->SetValue("includes", d);
                if ((d = Difference(p, b->Defines, n->Defines, false)) != nullptr) one->SetValue("defines", d);
                if ((d = Difference(p, b->Libs, n->Libs, true)) != nullptr) one->SetValue("libraries", d);
                JsonValue^ options = JsonValue::MakeObject();
                for each (String^ id in OptionIds(base, p, name))
                {
                    String^ v = p->Options->Value(name, id);
                    if (!String::Equals(v, base->Options->Value(name, id))) options->SetString(id, v);
                }
                if (options->Count > 0) one->SetValue("options", options);
                List<String^>^ add = gcnew List<String^>();
                List<String^>^ remove = gcnew List<String^>();
                for each (String^ f in every)
                {
                    bool was = base->IsExcludedIn(f, name), now = p->IsExcludedIn(f, name);
                    if (now && !was) add->Add(Spelled(p, f));
                    else if (was && !now) remove->Add(Spelled(p, f));
                }
                if (add->Count > 0 || remove->Count > 0)
                {
                    JsonValue^ x = JsonValue::MakeObject();
                    if (add->Count > 0) x->SetList("add", add);
                    if (remove->Count > 0) x->SetList("remove", remove);
                    one->SetValue("exclude", x);
                }
                if (one->Count > 0) configurations->SetValue(name, one);
            }
            if (configurations->Count > 0) edits->SetValue("configurations", configurations);
            return edits->Count > 0 ? edits : nullptr;
        }

        // the edits as the block takes them ("" for none): the plan of a .pjt lays them over the .pjt (Block::Plan)
        static String^ Text(GrideProject^ p)
        {
            JsonValue^ e = Of(p);
            return e == nullptr ? String::Empty : JsonWriter::Write(e);
        }

        // **The edits laid over a project**: it becomes its CcsBase, then what the edits change. Laying the same edits
        // twice gives the same project.
        static void Apply(GrideProject^ p, JsonValue^ edits)
        {
            if (p == nullptr || !p->TakesCcsEdits) return;
            GrideProject^ base = p->CcsBase;
            // the CCS files' own
            p->Folders->Clear();
            for each (ProjectFolder^ f in base->Folders)
            {
                ProjectFolder^ copy = gcnew ProjectFolder(f->Name);
                copy->Files->AddRange(f->Files);
                copy->Entries->AddRange(f->Entries);
                p->Folders->Add(copy);
            }
            p->Configurations->Clear();
            for each (BuildConfiguration^ c in base->Configurations) p->Configurations->Add(c->Clone());
            p->Options->CopyFrom(base->Options);
            p->ExcludedFiles = gcnew List<String^>(base->ExcludedFiles);
            p->ExcludedByConfig->Clear();
            for each (KeyValuePair<String^, List<String^>^> kv in base->ExcludedByConfig) p->ExcludedByConfig[kv.Key] = gcnew List<String^>(kv.Value);
            if (edits != nullptr && edits->IsObject)
            {
                JsonValue^ files = edits->GetObject("files");
                if (files != nullptr)
                {
                    for each (String^ s in files->GetStringList("remove")) p->RemoveCcsFile(PathUtil::MakeAbsolute(p->ProjectDir, s));
                    for each (String^ s in files->GetStringList("add"))
                    {
                        String^ abs = PathUtil::MakeAbsolute(p->ProjectDir, s);
                        if (p->ContainsFile(abs)) continue;
                        ProjectFolder^ f = p->GetOrAddFolder(p->CcsFolderFor(abs));
                        f->Files->Add(Spelled(p, s));
                        if (p->IsCcs3) f->Entries->Add(Spelled(p, s));
                    }
                }
                JsonValue^ configurations = edits->GetObject("configurations");
                if (configurations != nullptr)
                    for each (String^ name in Names())
                    {
                        JsonValue^ one = configurations->GetObject(name);
                        BuildConfiguration^ c = ConfigOf(p, name);
                        if (one == nullptr || c == nullptr) continue;
                        c->IncludeDirs = Edited(p, c->IncludeDirs, one->GetObject("includes"), true);
                        c->Defines = Edited(p, c->Defines, one->GetObject("defines"), false);
                        c->Libs = Edited(p, c->Libs, one->GetObject("libraries"), true);
                        JsonValue^ options = one->GetObject("options");
                        if (options != nullptr)
                            for each (String^ id in options->KeyNames)
                                if (ToolchainDefinitions::Current->CompilerOption(id) != nullptr) p->Options->Set(name, id, options->GetString(id, String::Empty));
                        JsonValue^ exclude = one->GetObject("exclude");
                        if (exclude != nullptr)
                        {
                            for each (String^ s in exclude->GetStringList("add")) p->SetExcludedIn(PathUtil::MakeAbsolute(p->ProjectDir, s), name, true);
                            for each (String^ s in exclude->GetStringList("remove")) p->SetExcludedIn(PathUtil::MakeAbsolute(p->ProjectDir, s), name, false);
                        }
                        // a library added that lies on this machine is shown with the files
                        JsonValue^ libraries = one->GetObject("libraries");
                        if (libraries != nullptr)
                            for each (String^ s in libraries->GetStringList("add"))
                            {
                                if (IsBare(s->Trim())) continue;
                                String^ abs = PathUtil::MakeAbsolute(p->ProjectDir, s);
                                if (File::Exists(abs) && !p->ContainsFile(abs)) p->GetOrAddFolder(p->CcsFolderFor(abs))->Files->Add(Spelled(p, s));
                            }
                    }
            }
            p->IsDirty = false;
            p->FilesEdited = false;
        }

        // whether GRIDE has changed one list of a configuration ("includes", "defines", "libraries"), for Properties
        static bool Changed(GrideProject^ p, String^ name, String^ what)
        {
            if (p == nullptr || !p->TakesCcsEdits) return false;
            BuildConfiguration^ b = ConfigOf(p->CcsBase, name);
            BuildConfiguration^ n = ConfigOf(p, name);
            if (b == nullptr || n == nullptr) return false;
            if (what == "includes") return Difference(p, b->IncludeDirs, n->IncludeDirs, true) != nullptr;
            if (what == "defines") return Difference(p, b->Defines, n->Defines, false) != nullptr;
            if (what == "libraries") return Difference(p, b->Libs, n->Libs, true) != nullptr;
            return false;
        }

        // what was changed in GRIDE, one line each, for Properties and the Output pane; empty when nothing
        static List<String^>^ Lines(GrideProject^ p)
        {
            List<String^>^ r = gcnew List<String^>();
            JsonValue^ e = Of(p);
            if (e == nullptr) return r;
            JsonValue^ files = e->GetObject("files");
            if (files != nullptr)
            {
                for each (String^ s in files->GetStringList("add")) r->Add("file added: " + s);
                for each (String^ s in files->GetStringList("remove")) r->Add("file taken out: " + s);
            }
            JsonValue^ configurations = e->GetObject("configurations");
            if (configurations != nullptr)
                for each (String^ name in configurations->KeyNames)
                {
                    JsonValue^ one = configurations->GetObject(name);
                    array<String^>^ keys = gcnew array<String^>{ "includes", "defines", "libraries", "exclude" };
                    array<String^>^ added = gcnew array<String^>{ "include folder added", "define added", "library linked", "left out of the build" };
                    array<String^>^ taken = gcnew array<String^>{ "CCS's include folder taken out", "CCS's define taken out", "CCS's library not linked", "built (CCS leaves it out)" };
                    for (int i = 0; i < keys->Length; i++)
                    {
                        JsonValue^ x = one->GetObject(keys[i]);
                        if (x == nullptr) continue;
                        for each (String^ s in x->GetStringList("add")) r->Add(name + ": " + added[i] + ": " + s);
                        for each (String^ s in x->GetStringList("remove")) r->Add(name + ": " + taken[i] + ": " + s);
                    }
                    JsonValue^ options = one->GetObject("options");
                    if (options != nullptr)
                        for each (String^ id in options->KeyNames) r->Add(name + ": Compiler Option " + id + " = " + options->GetString(id, String::Empty));
                }
            return r;
        }

        // ---- the file beside the project (2026-12-18, the user's "file beside the project") ----
        static String^ Location(GrideProject^ p) { return p->IsCcs3 ? p->FilePath : p->ProjectDir; }
        static String^ Kind(GrideProject^ p) { return p->IsCcs3 ? "ccs3" : "ccs7"; }
        // the name the file says it is of: a CCS 7.4 project's own (.project), a .pjt's file name
        static String^ OwnName(GrideProject^ p) { return p->IsCcs3 ? Path::GetFileNameWithoutExtension(p->FilePath) : p->Name; }
        static String^ FileOf(GrideProject^ p) { return p == nullptr || !p->TakesCcsEdits ? nullptr : Block::CcsEditsFile(Location(p)); }

        // **The file's edits laid over the project**, at every open and reload: CCS's own values where there is no file,
        // and where it cannot be taken - not JSON, not GRIDE's, another project's - with `problem` saying so
        static bool Load(GrideProject^ p, String^% problem)
        {
            problem = nullptr;
            if (p == nullptr || !p->TakesCcsEdits) return true;
            String^ text = Block::ReadCcsEdits(Location(p), OwnName(p), Kind(p), problem);
            JsonValue^ edits = nullptr;
            if (!String::IsNullOrEmpty(text))
                try { edits = JsonParser::Parse(text); }
                catch (Exception^ ex) { problem = FileOf(p) + ": " + ex->Message + " - CCS's own values stand"; edits = nullptr; }
            if (edits != nullptr || CcsEdits::Of(p) != nullptr) Apply(p, edits);       // a model read afresh is CCS's already
            p->CcsEditsRead = true;
            p->CcsEditsUnkept = false;
            return problem == nullptr;
        }

        // **The edits into the file**, at every change: written only when they differ from what it holds, taken away
        // when there are none (the .gride folder stays); one there that cannot be taken is kept as .bad first, never
        // written over. `said`: what was done, "" for nothing. False, with `problem` said, when the folder cannot be
        // written: the change stays in this model (CcsEditsUnkept) until GRIDE closes, and the next change tries again.
        static bool Keep(GrideProject^ p, String^% said, String^% problem)
        {
            said = String::Empty;
            problem = nullptr;
            if (p == nullptr || !p->TakesCcsEdits) return true;
            String^ done = String::Empty;
            String^ why = nullptr;
            bool ok = Block::WriteCcsEdits(Location(p), OwnName(p), Kind(p), Text(p), done, why);
            said = done == nullptr ? String::Empty : done;
            problem = why;
            p->CcsEditsUnkept = !ok;
            return ok;
        }

    private:
        // every option id either store holds a value of for a configuration
        static List<String^>^ OptionIds(GrideProject^ a, GrideProject^ b, String^ name)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (GrideProject^ p in gcnew array<GrideProject^>{ a, b })
            {
                JsonValue^ one = p->Options->ToJson()->GetObject(CompilerOptionStore::ConfigKey(name));
                if (one != nullptr) for each (String^ id in one->KeyNames) if (!r->Contains(id)) r->Add(id);
            }
            return r;
        }
    };

    // ---- the archive check (2026-12-17) ----------------------------------------------------------------------------
    // lnk6x refuses a COFF library and names the member (toolchain\TI\LNK6x\src\archive.cpp): a library a program is to
    // link is looked at when it is named, and one whose first object is not TI ELF is said at once.
    public ref class LibraryArchive abstract sealed
    {
    public:
        // the member that is not ELF, or null: a file that is not an archive, or one whose first object is ELF
        static String^ NotElfMember(String^ path)
        {
            try
            {
                if (!File::Exists(path)) return nullptr;
                array<unsigned char>^ b = File::ReadAllBytes(path);
                if (b->Length < 8 || System::Text::Encoding::ASCII->GetString(b, 0, 8) != "!<arch>\n") return nullptr;
                String^ longNames = nullptr;
                int at = 8;
                while (at + 60 <= b->Length)
                {
                    String^ name = System::Text::Encoding::ASCII->GetString(b, at, 16)->TrimEnd();
                    int size = 0;
                    Int32::TryParse(System::Text::Encoding::ASCII->GetString(b, at + 48, 10)->Trim(), size);
                    int data = at + 60;
                    if (size < 0 || data + size > b->Length) return nullptr;
                    if (name == "//") longNames = System::Text::Encoding::ASCII->GetString(b, data, size);
                    else if (name != "/" && name != "/SYM64/" && !name->StartsWith("__.SYMDEF"))
                    {
                        if (name->StartsWith("/") && longNames != nullptr)
                        {
                            int offset = 0;
                            if (Int32::TryParse(name->Substring(1), offset) && offset < longNames->Length)
                            {
                                int end = longNames->IndexOfAny(gcnew array<wchar_t>{ L'/', L'\n' }, offset);
                                name = end < 0 ? longNames->Substring(offset) : longNames->Substring(offset, end - offset);
                            }
                        }
                        else name = name->TrimEnd(L'/');
                        bool elf = size >= 4 && b[data] == 0x7F && b[data + 1] == 'E' && b[data + 2] == 'L' && b[data + 3] == 'F';
                        return elf ? nullptr : name;
                    }
                    at = data + size + (size & 1);
                }
            }
            catch (Exception^) { }
            return nullptr;
        }

        // one line for each library of the list that lnk6x would refuse
        static List<String^>^ Problems(GrideProject^ p, List<String^>^ libraries)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ l in libraries)
            {
                if (!PathUtil::HasExtension(l, ".lib") && !PathUtil::HasExtension(l, ".a")) continue;
                String^ member = NotElfMember(p->ToAbsolute(l));
                if (member != nullptr)
                    r->Add(l + ": its member " + member + " is not TI ELF (a COFF library?) - lnk6x refuses it; rebuild it with cl6x --abi=eabi or from its sources");
            }
            return r;
        }
    };
}}
