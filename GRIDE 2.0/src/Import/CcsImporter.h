#pragma once
// ============================================================================
//  GRIDE 2.0 - Code Composer Studio 7.4 / 5.5 projects (Phase 11, White's
//  reading since R06)
//  A CCS project folder holds three XML files - .project (Eclipse: the name,
//  linked resources), .ccsproject (TI: the device, the compiler version, ELF or
//  COFF), .cproject (CDT: the configurations and their options). CcsReading
//  (CcsReading.h) reads them as White does; this turns the reading into a
//  GrideProject that builds as White builds one: the C6747, each
//  configuration's mapped options, its exclusions, its linker command file and
//  libraries, the program in the temporary directory - nothing is ever written
//  into the CCS folder. The project is read afresh at every open and build, and
//  GRIDE's own changes to it (CcsEdits, kept in .gride\edits.json beside it) are laid over
//  the reading (ApplyEdits); a library configuration is archived, not linked.
// ============================================================================
#include "../Toolchain/Toolchain.h"

namespace Gride
{
    // ---- GRIDE's own changes to a CCS project (2026-12-17) --------------------------------------------------------
    // What CCS's files give a configuration before GRIDE's changes: the include folders and the files left out as full
    // paths, the defines as written, the Compiler Options the reading means. A CCS 7.4 / 5.5 project's from CcsReading,
    // a CCS 3.x one's from the block's reading of the .pjt without the changes.
    public ref class CcsBaseConfig
    {
    public:
        CcsBaseConfig() { Includes = gcnew List<String^>(); Defines = gcnew List<String^>(); Excluded = gcnew List<String^>(); Libraries = gcnew List<String^>(); Options = gcnew CompilerOptionStore(); }
        property String^ Name;
        property List<String^>^ Includes;
        property List<String^>^ Defines;
        property List<String^>^ Excluded;
        // the libraries the configuration links: full paths, and a bare name (libc.a) as CCS names it
        property List<String^>^ Libraries;
        property CompilerOptionStore^ Options;
        // CCS 7.4: c.defines and cxx.defines in Compiler Options stand for the configuration's defines
        property bool DefinesInOptions;
    };

    public ref class CcsBase
    {
    public:
        CcsBase() { Files = gcnew List<String^>(); Configs = gcnew List<CcsBaseConfig^>(); Dir = String::Empty; }
        property String^ Dir;
        property List<String^>^ Files;                 // full paths
        property List<CcsBaseConfig^>^ Configs;
        CcsBaseConfig^ Config(String^ name)
        {
            for each (CcsBaseConfig^ c in Configs) if (String::Equals(c->Name, name, StringComparison::OrdinalIgnoreCase)) return c;
            return nullptr;
        }
    };

    // The rules of the changes, the three outlooks' (common\compile\src\ccs3.cpp's applyCcsEdits): CCS's list less the
    // changes' "remove", then their "add" not already there; two paths are one entry when they name one place (case
    // aside), two defines when they are the same text. A change is kept only where it changes something: on every save
    // an "add" CCS has by now, a "remove" CCS no longer has, an option equal to CCS's and an empty object are dropped.
    // A list is of text (defines), of paths, or of libraries - paths, but a bare name (libc.a, which the linker looks
    // for in its search folders) is kept as text, and two bare names compare as text; a bare name and a path are one
    // library when the name is the project folder's file, which is linked by its path.
    public ref class CcsEditing abstract sealed
    {
    public:
        literal int Text = 0;
        literal int Paths = 1;
        literal int Libraries = 2;

        // a library named without a folder (libc.a): the linker searches for it, so it is no place in the project
        static bool Bare(String^ x)
        {
            String^ s = x == nullptr ? String::Empty : x->Trim();
            return s->Length > 0 && s->IndexOfAny(gcnew array<wchar_t>{ L'/', L'\\', L':' }) < 0;
        }
        static bool AsText(String^ x, int kind) { return kind == Text || (kind == Libraries && Bare(x)); }
        // an entry as kept in the changes, as used, and as shown and typed
        static String^ KeptAs(String^ dir, String^ x, int kind) { return AsText(x, kind) ? x->Trim() : Stored(dir, x); }
        static String^ FullAs(String^ dir, String^ x, int kind)
        {
            if (kind == Libraries && Bare(x))
            {
                String^ here = Full(dir, x);
                try { if (here->Length > 0 && File::Exists(here)) return here; } catch (Exception^) { }
            }
            return AsText(x, kind) ? x->Trim() : Full(dir, x);
        }
        static String^ ShownAs(String^ dir, String^ x, int kind) { return AsText(x, kind) ? x->Trim() : Shown(dir, x); }

        // a path as the changes keep it: '/' between the names, relative to the project's folder when inside it
        static String^ Stored(String^ dir, String^ full)
        {
            String^ f = Full(dir, full);
            try { if (PathUtil::IsStrictlyUnder(dir, f)) f = PathUtil::MakeRelative(dir, f); } catch (Exception^) { }
            return f->Replace(L'\\', L'/');
        }
        static String^ Full(String^ dir, String^ stored)
        {
            if (String::IsNullOrWhiteSpace(stored)) return String::Empty;
            try { return PathUtil::Resolve(dir, stored->Trim()->Replace(L'/', L'\\')); } catch (Exception^) { return stored->Trim(); }
        }
        // how a list's entry is shown and typed: relative to the project's folder (backslashes) when inside it
        static String^ Shown(String^ dir, String^ full) { return Stored(dir, full)->Replace(L'/', L'\\'); }

        static bool Same(String^ dir, String^ a, String^ b, int kind)
        {
            if (kind == Libraries && Bare(a) && Bare(b))
                return String::Equals(a == nullptr ? String::Empty : a->Trim(), b == nullptr ? String::Empty : b->Trim(), StringComparison::OrdinalIgnoreCase);
            bool paths = kind != Text;
            if (!paths) return String::Equals(a == nullptr ? String::Empty : a->Trim(), b == nullptr ? String::Empty : b->Trim());
            return String::Equals(Full(dir, a)->TrimEnd(L'\\'), Full(dir, b)->TrimEnd(L'\\'), StringComparison::OrdinalIgnoreCase);
        }
        static bool Has(List<String^>^ list, String^ x, String^ dir, int kind)
        {
            if (list != nullptr) for each (String^ y in list) if (Same(dir, x, y, kind)) return true;
            return false;
        }

        // CCS's list with the changes laid over it (full paths for a list of paths)
        static List<String^>^ Edited(List<String^>^ base, CcsEditList^ e, String^ dir, int kind)
        {
            List<String^>^ now = gcnew List<String^>();
            if (base != nullptr)
                for each (String^ x in base)
                    if (e == nullptr || !Has(e->Remove, x, dir, kind)) now->Add(x);
            if (e != nullptr && e->Add != nullptr)
                for each (String^ a in e->Add)
                {
                    if (String::IsNullOrWhiteSpace(a) || Has(now, a, dir, kind)) continue;
                    now->Add(FullAs(dir, a, kind));
                }
            return now;
        }
        // a "remove" CCS no longer has, said at open (it changes nothing, and the next save drops it)
        static List<String^>^ Stale(List<String^>^ base, CcsEditList^ e, String^ dir, int kind)
        {
            List<String^>^ r = gcnew List<String^>();
            if (e != nullptr && e->Remove != nullptr)
                for each (String^ x in e->Remove) if (!Has(base, x, dir, kind)) r->Add(x);
            return r;
        }
        // the change that makes `now` of CCS's `base`: what is new added, what is gone removed; nullptr for none
        static CcsEditList^ Diff(List<String^>^ base, List<String^>^ now, String^ dir, int kind)
        {
            CcsEditList^ d = gcnew CcsEditList();
            d->Add = gcnew List<String^>();
            d->Remove = gcnew List<String^>();
            for each (String^ x in now)
            {
                if (String::IsNullOrWhiteSpace(x) || Has(base, x, dir, kind)) continue;
                String^ kept = KeptAs(dir, x, kind);
                if (!Has(d->Add, kept, dir, kind)) d->Add->Add(kept);
            }
            if (base != nullptr)
                for each (String^ x in base)
                    if (!Has(now, x, dir, kind)) d->Remove->Add(kind == Text ? x : KeptAs(dir, x, kind));
            return CcsEditList::Tidy(d);
        }

        // the changes as they are kept: against what CCS gives now, nothing that changes nothing
        static CcsEdits^ Normalized(CcsEdits^ e, CcsBase^ b)
        {
            if (e == nullptr || b == nullptr) return CcsEdits::Tidy(CcsEdits::Copy(e));
            CcsEdits^ r = gcnew CcsEdits();
            List<String^>^ files = Edited(b->Files, e->Files, b->Dir, true);
            r->Files = Diff(b->Files, files, b->Dir, true);
            if (e->Configurations != nullptr)
                for each (KeyValuePair<String^, CcsConfigEdits^> kv in e->Configurations)
                {
                    CcsBaseConfig^ bc = b->Config(kv.Key);
                    if (bc == nullptr || kv.Value == nullptr) continue;          // a configuration CCS no longer has
                    CcsConfigEdits^ c = r->For(bc->Name, true);
                    c->Includes = Diff(bc->Includes, Edited(bc->Includes, kv.Value->Includes, b->Dir, true), b->Dir, true);
                    c->Defines = Diff(bc->Defines, Edited(bc->Defines, kv.Value->Defines, b->Dir, false), b->Dir, false);
                    c->Exclude = Diff(bc->Excluded, Edited(bc->Excluded, kv.Value->Exclude, b->Dir, true), b->Dir, true);
                    if (c->Exclude != nullptr)
                    {
                        Concerning(c->Exclude->Add, files, b->Dir);
                        Concerning(c->Exclude->Remove, files, b->Dir);
                        c->Exclude = CcsEditList::Tidy(c->Exclude);
                    }
                    c->Libraries = Diff(bc->Libraries, Edited(bc->Libraries, kv.Value->Libraries, b->Dir, Libraries), b->Dir, Libraries);
                    if (kv.Value->Options != nullptr)
                        for each (KeyValuePair<String^, String^> o in kv.Value->Options)
                        {
                            if (o.Value == nullptr || String::Equals(o.Value, bc->Options->Value(bc->Name, o.Key))) continue;
                            if (c->Options == nullptr) c->Options = gcnew Dictionary<String^, String^>();
                            c->Options[o.Key] = o.Value;
                        }
                }
            return CcsEdits::Tidy(r);
        }

        // the changes in a few words: "files added hello2.c; Debug: include folders added inc; Compiler Options c.opt=-O1"
        static String^ Summary(CcsEdits^ e)
        {
            if (e == nullptr || e->IsEmpty) return "none";
            List<String^>^ parts = gcnew List<String^>();
            ListParts(parts, e->Files, "files added", "files taken out of the project");
            if (e->Configurations != nullptr)
                for each (KeyValuePair<String^, CcsConfigEdits^> kv in e->Configurations)
                {
                    if (kv.Value == nullptr || kv.Value->IsEmpty) continue;
                    List<String^>^ one = ConfigParts(kv.Value);
                    parts->Add(kv.Key + ": " + String::Join("; ", one));
                }
            return String::Join("; ", parts);
        }
        static List<String^>^ ConfigParts(CcsConfigEdits^ c)
        {
            List<String^>^ one = gcnew List<String^>();
            if (c == nullptr) return one;
            ListParts(one, c->Includes, "include folders added", "include folders taken out");
            ListParts(one, c->Defines, "defines added", "defines taken out");
            if (c->Options != nullptr && c->Options->Count > 0)
            {
                List<String^>^ o = gcnew List<String^>();
                for each (KeyValuePair<String^, String^> x in c->Options) o->Add(x.Key + "=" + x.Value);
                one->Add("Compiler Options " + String::Join(", ", o));
            }
            ListParts(one, c->Exclude, "left out of the build", "built though CCS leaves them out");
            ListParts(one, c->Libraries, "libraries linked", "libraries not linked");
            return one;
        }
    private:
        // only what still concerns the project: a file it holds, or a folder holding one of its files
        static void Concerning(List<String^>^ list, List<String^>^ files, String^ dir)
        {
            if (list == nullptr) return;
            for (int i = list->Count - 1; i >= 0; i--)
            {
                String^ full = Full(dir, list[i]);
                bool holds = Has(files, full, dir, Paths);
                if (!holds) for each (String^ f in files) { try { if (PathUtil::IsStrictlyUnder(full, f)) { holds = true; break; } } catch (Exception^) { } }
                if (!holds) list->RemoveAt(i);
            }
        }
        static void ListParts(List<String^>^ parts, CcsEditList^ l, String^ added, String^ removed)
        {
            if (l == nullptr) return;
            if (l->Add != nullptr && l->Add->Count > 0) parts->Add(added + " " + String::Join(", ", l->Add));
            if (l->Remove != nullptr && l->Remove->Count > 0) parts->Add(removed + " " + String::Join(", ", l->Remove));
        }
    };

    // ---- GRIDE's changes to a CCS project, in the file beside it (the user, 2026-12-18) ----------------------------
    // One file the three outlooks read and write: <folder>\.gride\edits.json for a CCS 7.4 / 5.5 project, <folder>\.gride\
    // <name>.edits.json for a CCS 3.x .pjt - the block's (compile 1.17's ccsEditsFile, readCcsEdits, writeCcsEdits), so
    // that its shape, its checks and its .bad are the same in every outlook. CCS's own files are never written; GRIDE
    // writes only inside .gride there.
    public ref class CcsEditsStore abstract sealed
    {
    public:
        // what the block takes a project by: a CCS 7.4 project's folder, a .pjt's path; its name; "ccs7" or "ccs3"
        static String^ ProjectOf(GrideProject^ p) { return p->IsCcs3 ? p->FilePath : p->ProjectDir; }
        static String^ NameOf(GrideProject^ p) { return p->IsCcs3 ? Path::GetFileNameWithoutExtension(p->FilePath) : p->IsCcs ? p->Ccs->Name : p->Name; }
        static String^ KindOf(GrideProject^ p) { return p->IsCcs3 ? Str("ccs3") : Str("ccs7"); }
        static String^ FileOf(GrideProject^ p) { return GrideBlock::Block::CcsEditsFile(ProjectOf(p)); }

        // the changes kept for the project; nullptr for none, and nullptr with 'problem' said when the file is there and
        // cannot be taken (CCS's own values then stand)
        static CcsEdits^ Read(String^ project, String^ name, String^ kind, String^% problem)
        {
            problem = nullptr;
            String^ why = nullptr;
            String^ json = GrideBlock::Block::ReadCcsEdits(project, name, kind, why);
            if (json == nullptr)
            {
                problem = why != nullptr ? why : (GrideBlock::Block::Problem != nullptr ? GrideBlock::Block::Problem : Str("the block cannot be used"));
                return nullptr;
            }
            if (json->Trim()->Length == 0) return nullptr;
            try { return FromJson(json); }
            catch (Exception^ ex) { problem = String::Format("{0}: {1}", GrideBlock::Block::CcsEditsFile(project), ex->Message); return nullptr; }
        }
        static CcsEdits^ Read(GrideProject^ p, String^% problem) { return Read(ProjectOf(p), NameOf(p), KindOf(p), problem); }

        // written where they differ, taken away when there are none; false, with 'problem' said, when it cannot be
        // written; 'said': what was done beside the writing (a file that could not be taken kept as .bad, the file taken away)
        static bool Write(String^ project, String^ name, String^ kind, CcsEdits^ e, String^% said, String^% problem)
        {
            said = nullptr; problem = nullptr;
            String^ json = CcsEdits::ToJson(CcsEdits::Tidy(CcsEdits::Copy(e)));
            String^ done = nullptr;
            String^ why = nullptr;
            bool ok = GrideBlock::Block::WriteCcsEdits(project, name, kind, json == nullptr ? String::Empty : json, done, why);
            said = done;
            if (!ok) problem = why != nullptr ? why : (GrideBlock::Block::Problem != nullptr ? GrideBlock::Block::Problem : Str("the block cannot be used"));
            return ok;
        }
        static bool Write(GrideProject^ p, CcsEdits^ e, String^% said, String^% problem) { return Write(ProjectOf(p), NameOf(p), KindOf(p), e, said, problem); }

        // the edits' JSON as the block keeps it, read by GRIDE's own parser (the order of the keys is free)
        static CcsEdits^ FromJson(String^ json)
        {
            JsonValue^ j = JsonParser::Parse(json);
            if (j == nullptr || !j->IsObject) throw gcnew FormatException("not a JSON object");
            CcsEdits^ e = gcnew CcsEdits();
            e->Files = ListOf(j->GetObject("files"));
            JsonValue^ cfgs = j->GetObject("configurations");
            if (cfgs != nullptr)
                for each (String^ name in cfgs->KeyNames)
                {
                    JsonValue^ c = cfgs->GetObject(name);
                    if (c == nullptr) continue;
                    CcsConfigEdits^ ce = e->For(name, true);
                    ce->Includes = ListOf(c->GetObject("includes"));
                    ce->Defines = ListOf(c->GetObject("defines"));
                    ce->Exclude = ListOf(c->GetObject("exclude"));
                    ce->Libraries = ListOf(c->GetObject("libraries"));
                    JsonValue^ o = c->GetObject("options");
                    if (o != nullptr)
                        for each (String^ k in o->KeyNames)
                        {
                            JsonValue^ v = o->Get(k);
                            String^ s = v == nullptr ? nullptr : v->AsString();
                            if (s == nullptr) continue;
                            if (ce->Options == nullptr) ce->Options = gcnew Dictionary<String^, String^>();
                            ce->Options[ToolchainFile::Current->OptionName(k)] = s;
                        }
                }
            return CcsEdits::Tidy(e);
        }
    private:
        static CcsEditList^ ListOf(JsonValue^ o)
        {
            if (o == nullptr) return nullptr;
            CcsEditList^ l = gcnew CcsEditList();
            l->Add = o->GetStringList("add");
            l->Remove = o->GetStringList("remove");
            return CcsEditList::Tidy(l);
        }
    };

    // ---- A library lnk6x cannot take (2026-12-17) -----------------------------------------------------------------
    // The C6747 links TI ELF (EABI) objects; a library of COFF objects - CCS 3.x's, and CCS 7.4's built --abi=coffabi -
    // is refused by lnk6x at the end of a build. Said where the library is named instead: each existing .lib / .a is
    // read as an archive ("!<arch>\n"), the symbol tables ("/", "//") are passed over, and the first object member
    // that does not begin with ELF's 0x7F 'E' 'L' 'F' is named. Nothing is refused: the names are kept as typed.
    public ref class LibraryArchives abstract sealed
    {
    public:
        // a warning line for each library of the list that holds a member lnk6x refuses; dir: the project's folder
        static List<String^>^ Problems(IEnumerable<String^>^ libraries, String^ dir)
        {
            List<String^>^ said = gcnew List<String^>();
            if (libraries == nullptr) return said;
            for each (String^ one in libraries)
            {
                if (String::IsNullOrWhiteSpace(one)) continue;
                String^ ext = String::Empty;
                String^ full = nullptr;
                try
                {
                    ext = Path::GetExtension(one->Trim())->ToLowerInvariant();
                    full = Path::IsPathRooted(one->Trim()) ? one->Trim() : Path::Combine(dir == nullptr ? String::Empty : dir, one->Trim());
                }
                catch (Exception^) { continue; }
                if ((ext != ".lib" && ext != ".a") || !File::Exists(full)) continue;
                String^ member = NotElf(full);
                if (member != nullptr)
                    said->Add(String::Format("{0}: its member {1} is not TI ELF (a COFF library?) - lnk6x refuses it; rebuild it with cl6x --abi=eabi or from its sources",
                                             one->Trim(), member));
            }
            return said;
        }

        // the first object member that is not ELF, or nullptr (not an archive, unreadable, or ELF throughout its first)
        static String^ NotElf(String^ path)
        {
            try
            {
                FileStream^ s = gcnew FileStream(path, FileMode::Open, FileAccess::Read, FileShare::ReadWrite);
                try
                {
                    array<Byte>^ magic = Read(s, 8);
                    if (magic == nullptr || Encoding::ASCII->GetString(magic) != "!<arch>\n") return nullptr;
                    array<Byte>^ longNames = nullptr;
                    while (s->Position + 60 <= s->Length)
                    {
                        array<Byte>^ h = Read(s, 60);
                        if (h == nullptr || h[58] != (Byte)L'`' || h[59] != (Byte)L'\n') return nullptr;
                        String^ name = Encoding::ASCII->GetString(h, 0, 16)->TrimEnd();
                        Int64 size = 0;
                        if (!Int64::TryParse(Encoding::ASCII->GetString(h, 48, 10)->Trim(), size) || size < 0) return nullptr;
                        Int64 next = s->Position + size + (size & 1);
                        if (name == "/" || name == "/SYM64/" || name == "__.SYMDEF" || name == "__.SYMDEF SORTED")
                        {
                            s->Position = next;
                            continue;
                        }
                        if (name == "//")
                        {
                            longNames = Read(s, (int)Math::Min(size, (Int64)(1 << 20)));
                            s->Position = next;
                            continue;
                        }
                        // the member's name: GNU "name/" or "/offset" into the long names, BSD "#1/length" before the data
                        Int64 start = s->Position;
                        if (name->StartsWith("#1/"))
                        {
                            int n = 0;
                            Int32::TryParse(name->Substring(3), n);
                            array<Byte>^ bsd = n > 0 && n < 4096 ? Read(s, n) : nullptr;
                            if (bsd != nullptr) name = Encoding::ASCII->GetString(bsd)->TrimEnd(L'\0');
                            start = s->Position;
                        }
                        else if (name->Length > 1 && name[0] == L'/' && Char::IsDigit(name[1]) && longNames != nullptr)
                        {
                            int at = 0;
                            if (Int32::TryParse(name->Substring(1), at) && at >= 0 && at < longNames->Length)
                            {
                                int end = at;
                                while (end < longNames->Length && longNames[end] != (Byte)L'\n') end++;
                                name = Encoding::ASCII->GetString(longNames, at, end - at);
                            }
                        }
                        name = name->TrimEnd(L'/');
                        s->Position = start;
                        array<Byte>^ head = Read(s, 4);
                        if (head == nullptr) return nullptr;
                        if (head[0] == 0x7F && head[1] == (Byte)L'E' && head[2] == (Byte)L'L' && head[3] == (Byte)L'F') return nullptr;
                        return name->Length > 0 ? name : Str("(unnamed)");
                    }
                    return nullptr;
                }
                finally { s->Close(); }
            }
            catch (Exception^) { return nullptr; }
        }
    private:
        static array<Byte>^ Read(FileStream^ s, int n)
        {
            array<Byte>^ b = gcnew array<Byte>(n);
            int got = 0;
            while (got < n)
            {
                int r = s->Read(b, got, n - got);
                if (r <= 0) return nullptr;
                got += r;
            }
            return b;
        }
    };

    public ref class CcsImporter abstract sealed
    {
    public:
        // .project, .ccsproject or .cproject: each opens its folder (as in White)
        static bool IsProjectFile(String^ path) { return CcsReading::IsProjectFile(path); }

        // path = the project folder or one of its three files. A workspace folder is refused with a
        // sentence naming its projects; White's refusals of a project are notes, and the reading goes on.
        static GrideProject^ Import(String^ path)
        {
            String^ full = Path::GetFullPath(path);
            String^ dir = Directory::Exists(full) ? full : Path::GetDirectoryName(full);
            if (!CcsReading::IsProject(dir) && CcsWorkspace::IsWorkspace(dir))
            {
                String^ error;
                CcsWorkspace^ ws = CcsWorkspace::Read(dir, error);
                List<String^>^ names = gcnew List<String^>();
                if (ws != nullptr) for each (CcsWorkspaceMember^ m in ws->Projects) names->Add(m->Name);
                throw gcnew IOException(String::Format("{0} is a CCS workspace, not a project - open one of its projects: {1}",
                                                       Path::GetFileName(dir->TrimEnd(L'\\', L'/')), names->Count == 0 ? Str("(none registered)") : String::Join(", ", names)));
            }
            // the workspace the folder is registered in gives WORKSPACE_LOC, the path variables and the build macros
            CcsWorkspace^ ws = nullptr;
            String^ wsDir = CcsWorkspace::WorkspaceOf(dir);
            if (wsDir->Length > 0) { String^ error; ws = CcsWorkspace::Read(wsDir, error); }
            // settings.json's "paths", read again for each project: a name added there is taken at the next open
            try { CcsReading::UserNames = GrideBlock::Block::UserNames(); } catch (Exception^) { CcsReading::UserNames = nullptr; }
            CcsReading^ r = CcsReading::Read(dir, CompilerRoot(), ws);
            return FromReading(r);
        }

        // what ${CG_TOOL_ROOT} is found from, in White's order: the CCS installation named under Tools > Options
        // (ccs.root: the project's compiler version under its tools\compiler), else TI's compiler directory -
        // named there (ti), else the newest one found under the ccs section's roots
        static String^ CompilerRoot()
        {
            String^ root = IdeSettingsPaths::CcsRoot;
            if (!String::IsNullOrWhiteSpace(root)) return System::Environment::ExpandEnvironmentVariables(root->Trim()->Trim(L'"'));
            String^ ti = TiCompiler::Dir();
            return ti == nullptr ? String::Empty : ti;
        }

        // the reading as a GRIDE project
        static GrideProject^ FromReading(CcsReading^ r)
        {
            String^ dir = r->Dir->Replace(L'/', L'\\');
            GrideProject^ p = gcnew GrideProject();
            p->Name = r->Name;
            p->OutputName = r->Name;
            p->Target = Names::TargetName(TargetKind::TMS6747);
            p->FilePath = Path::Combine(dir, ".project");
            p->Configurations = gcnew List<BuildConfiguration^>();

            // the files: every configuration's sources and command files, the folder's headers, the kinds GRIDE
            // does not build, and an excluded file all the same (shown, not built)
            List<String^>^ all = gcnew List<String^>();
            for each (CcsConfig^ c in r->Configs)
            {
                for each (String^ s in c->Sources) AddUnique(all, s);
                for each (String^ s in c->Link->CmdFiles) AddUnique(all, s);
                for each (String^ e in c->Excluded) { String^ abs = r->Dir + "/" + e; if (File::Exists(Native(abs))) AddUnique(all, abs); }
            }
            for each (String^ h in r->Headers) AddUnique(all, r->Dir + "/" + h);
            for each (String^ n in r->NotBuilt) AddUnique(all, r->PlaceOf(n));
            bool cpp = false;
            for each (String^ f in all)
            {
                p->AddFile(Native(f));
                String^ ext = Path::GetExtension(f)->ToLowerInvariant();
                if (ext == ".cpp" || ext == ".cc" || ext == ".cxx" || ext == ".c++") cpp = true;
            }
            // --cpp_default ("Treat C files as C++ files") in a configuration: the project's .c files are C++, all of them
            for each (CcsConfig^ c in r->Configs) if (c->CppDefault) p->CAsCpp = true;
            p->Language = Names::LanguageName(cpp || p->CAsCpp ? LanguageKind::Cpp11 : LanguageKind::C90);

            // the configurations as GRIDE builds them: White's mapping into the fields the engine reads
            for each (CcsConfig^ c in r->Configs)
            {
                BuildConfiguration^ b = gcnew BuildConfiguration(c->IsDebug ? "Debug" : "Release");
                b->Defines->AddRange(c->Defines);
                // the compilers' configuration flags: CCS's optimisation (GRIDE's default where it stored none:
                // -O2 for Release, nothing for Debug; -O0 is never written) and -g as CCS says (GRIDE's default
                // where it did not); --no_compress is cpp11's (the option asm.compress)
                List<String^>^ flags = gcnew List<String^>();
                String^ opt = c->Opt->Length > 0 ? c->Opt : (c->IsDebug ? String::Empty : Str("-O2"));
                if (opt->Length > 0 && opt != "-O0") flags->Add(opt);
                if (c->DebugSaid ? c->Debug : c->IsDebug) flags->Add("-g");
                String^ common = String::Join(" ", flags);
                b->ConfigFlagsByRole = gcnew Dictionary<String^, String^>();
                b->ConfigFlagsByRole["cCompiler"] = common;
                b->ConfigFlagsByRole["cppCompiler"] = c->NoCompress ? (common->Length > 0 ? common + " --no_compress" : Str("--no_compress")) : common;
                List<String^>^ extra = gcnew List<String^>();
                for each (String^ u in c->Undefines) extra->Add("-U" + u);
                b->Flags = String::Join(" ", extra);
                List<String^>^ link = gcnew List<String^>();
                if (c->Link->Heap->Length > 0) link->Add("--heap_size=" + c->Link->Heap);
                if (c->Link->Stack->Length > 0) link->Add("--stack_size=" + c->Link->Stack);
                for each (String^ d in c->Link->Defines) link->Add("--define=" + d);    // the command files' #ifdef names (OMAPL137.cmd: DSP_CORE)
                if (c->Link->RomModel == 1) link->Add("--rom_model");
                else if (c->Link->RomModel == 0) link->Add("--ram_model");
                b->LinkFlags = String::Join(" ", link);
                b->OutputDir = Path::Combine(GrideProject::CcsBuildRoot(r->Name, r->Dir), b->Name);
                for each (String^ i in c->Includes) b->IncludePathsHere->Add(Native(i));
                for each (String^ s in c->Link->SearchPaths) b->LibraryDirs->Add(Native(s));
                // The libraries and objects lying in the project, as CCS hands them to its linker (CcsReading::LinkInputs;
                // 2026-12-16: they were shown and linked by none, and a project whose code was in its own libraries stopped
                // at lnk6x): before the options' libraries, so before the runtime a CCS project always names (libc.a), and
                // its .a files after them. They were added after, by a test that missed an excluded folder, dropped the
                // second of two files of one name and read a linked resource's name as a path under the project.
                List<String^>^ before = gcnew List<String^>();
                List<String^>^ after = gcnew List<String^>();
                r->LinkInputs(c, before, after);
                for each (String^ a in before) b->LibrariesHere->Add(Native(a));
                b->LibrariesHere->AddRange(c->Link->Libraries);
                for each (String^ a in after) b->LibrariesHere->Add(Native(a));
                for each (String^ e in c->Excluded) b->ExcludedFiles->Add(Native(r->Dir + "/" + e));
                // A source another configuration builds and this one does not is excluded here by where it is: CCS names
                // a linked file by its name in the project, and such a file excluded from one configuration was built
                // there all the same (the review of 2026-12-02).
                for each (CcsConfig^ other in r->Configs)
                    for each (String^ s in other->Sources)
                        if (!c->Sources->Contains(s) && !b->ExcludedFiles->Contains(Native(s))) b->ExcludedFiles->Add(Native(s));
                b->LinkerCommandFiles = gcnew List<String^>();
                for each (String^ cmd in c->Link->CmdFiles) b->LinkerCommandFiles->Add(Native(cmd));
                p->Configurations->Add(b);

                // what the tree shows under the project: the mapping of this configuration
                CcsConfiguration^ shown = gcnew CcsConfiguration();
                shown->Name = c->Name;
                shown->Options->AddRange(c->Mapped);
                for each (String^ cmd in c->Link->CmdFiles) shown->Options->Add("linker command file: " + cmd);
                for each (String^ m in c->Missing) shown->Options->Add("WARNING, not on this machine: " + m);
                for each (String^ u in c->Unsupported) shown->Options->Add("not supported, GRIDE's default instead: " + u);
                for each (String^ o in c->OwnInstead) shown->Options->Add("GRIDE's own instead of: " + o);
                for each (String^ e in c->Excluded) shown->Options->Add("excluded from the build: " + e);
                if (c->IsLibrary) shown->Options->Add("a library: archived with ar6x into " + Path::Combine(b->OutputDir, c->LibraryName));
                p->CcsConfigurations->Add(shown);
            }
            // no Debug or Release configuration read (White refuses that, noted): GRIDE's two, still built in the temporary directory
            if (p->Configurations->Count == 0)
                for each (String^ name in gcnew array<String^>{ "Debug", "Release" })
                {
                    BuildConfiguration^ b = gcnew BuildConfiguration(name);
                    b->OutputDir = Path::Combine(GrideProject::CcsBuildRoot(r->Name, r->Dir), name);
                    b->LinkerCommandFiles = gcnew List<String^>();
                    p->Configurations->Add(b);
                }
            p->Normalize();
            p->IsReadOnly = true;
            p->Ccs = r;

            // the lines the Output pane shows at open (White's Messages and the sources line)
            for each (CcsConfig^ c in r->Configs) p->CcsReportLines->Add(r->Report(c->IsDebug));
            // a library says so at open, and where its .lib goes: nothing is linked, nothing runs
            for each (BuildConfiguration^ b in p->Configurations)
            {
                CcsConfig^ c = r->Config(!String::Equals(b->Name, "Release", StringComparison::OrdinalIgnoreCase));
                if (c != nullptr && c->IsLibrary)
                    p->CcsReportLines->Add(String::Format("CCS project {0} ({1}): a library - GRIDE compiles it and archives the objects with ar6x into {2}; nothing is linked and nothing runs",
                                                         r->Name, c->Name, Path::Combine(b->OutputDir, c->LibraryName)));
            }
            String^ sources = r->SourceReport();
            if (sources->Length > 0) p->CcsReportLines->Add(sources);
            for each (String^ refusal in r->Refusals)
                p->CcsReportLines->Add(String::Format("CCS project {0}: GRIDE would refuse it - {1}; read all the same, the build stands on what was read", r->Name, refusal));
            return p;
        }

        // ---- GRIDE's own changes (2026-12-17) ----------------------------------------------------------------------
        // The Compiler Options a CCS configuration means, as the reading maps it (FromReading's flags): the optimisation,
        // -g, cpp11's --no_compress, and the defines and undefines (c90's and cpp11's alike)
        static CompilerOptionStore^ BaseOptions(CcsConfig^ c, String^ config)
        {
            CompilerOptionStore^ s = gcnew CompilerOptionStore();
            if (c == nullptr) return s;
            String^ opt = c->Opt->Length > 0 ? c->Opt : (c->IsDebug ? Str("-O0") : Str("-O2"));
            String^ g = (c->DebugSaid ? c->Debug : c->IsDebug) ? Str("1") : Str("0");
            for each (String^ lang in gcnew array<String^>{ "c", "cxx" })
            {
                s->Set(config, lang + ".opt", opt);
                s->Set(config, lang + ".g", g);
                s->Set(config, lang + ".defines", String::Join(";", c->Defines));
                s->Set(config, lang + ".undefines", String::Join(";", c->Undefines));
            }
            s->Set(config, "asm.compress", c->NoCompress ? Str("0") : Str("1"));
            return s;
        }

        // what CCS gives the project before GRIDE's changes: a CCS 7.4 / 5.5 project's reading as it was at open (the
        // project open is read afresh for every build), a CCS 3.x project's .pjt read again by the block
        static CcsBase^ BaseOf(GrideProject^ p)
        {
            if (p == nullptr) return nullptr;
            if (p->IsCcs) return BaseOf(p->Ccs);
            if (p->IsCcs3) return BaseOfPjt(p->FilePath);
            return nullptr;
        }
        static CcsBase^ BaseOf(CcsReading^ r)
        {
            GrideProject^ fresh = FromReading(r);
            CcsBase^ b = gcnew CcsBase();
            b->Dir = fresh->ProjectDir;
            for each (String^ f in fresh->SourceFiles) b->Files->Add(fresh->ResolvePath(f));
            for each (BuildConfiguration^ bc in fresh->Configurations)
            {
                CcsBaseConfig^ c = gcnew CcsBaseConfig();
                c->Name = bc->Name;
                c->Includes->AddRange(bc->IncludePathsHere);
                c->Defines->AddRange(bc->Defines);
                c->Excluded->AddRange(bc->ExcludedFiles);
                c->Libraries->AddRange(bc->LibrariesHere);
                CcsConfig^ cc = r->Config(!String::Equals(bc->Name, "Release", StringComparison::OrdinalIgnoreCase));
                c->Options = BaseOptions(cc, bc->Name);
                c->DefinesInOptions = cc != nullptr;
                b->Configs->Add(c);
            }
            return b;
        }
        static CcsBase^ BaseOfPjt(String^ pjt)
        {
            List<String^>^ notes = gcnew List<String^>();
            String^ text = GrideBlock::Block::ProjectText(pjt, nullptr, notes);
            if (text == nullptr) return nullptr;
            JsonValue^ j = JsonParser::Parse(text);
            if (j == nullptr || !j->IsObject) return nullptr;
            CcsBase^ b = gcnew CcsBase();
            b->Dir = Path::GetDirectoryName(Path::GetFullPath(pjt));
            JsonValue^ groups = j->GetObject("groups");
            if (groups != nullptr)
                for each (String^ g in groups->KeyNames)
                    for each (String^ f in groups->GetStringList(g)) b->Files->Add(CcsEditing::Full(b->Dir, f));
            for each (String^ f in j->GetStringList("libraries")) b->Files->Add(CcsEditing::Full(b->Dir, f));
            List<String^>^ everywhere = j->GetStringList("excludeFromBuild");
            JsonValue^ cfgs = j->GetObject("configurations");
            JsonValue^ o = j->GetObject("options");
            for each (String^ name in gcnew array<String^>{ "Debug", "Release" })
            {
                CcsBaseConfig^ c = gcnew CcsBaseConfig();
                c->Name = name;
                JsonValue^ e = nullptr;
                if (cfgs != nullptr)
                    for each (String^ k in cfgs->KeyNames)
                        if (String::Equals(k, name + "|tms6747", StringComparison::OrdinalIgnoreCase)) e = cfgs->Get(k);
                if (e != nullptr && e->IsObject)
                {
                    for each (String^ i in e->GetStringList("includeDirs")) c->Includes->Add(CcsEditing::Full(b->Dir, i));
                    c->Defines->AddRange(e->GetStringList("defines"));
                    for each (String^ x in e->GetStringList("excludeFromBuild")) c->Excluded->Add(CcsEditing::Full(b->Dir, x));
                    for each (String^ l in e->GetStringList("libs")) c->Libraries->Add(CcsEditing::FullAs(b->Dir, l, CcsEditing::Libraries));
                }
                // the project's own libraries (its Source lines), which every configuration links
                for each (String^ l in j->GetStringList("libraries"))
                    if (!CcsEditing::Has(c->Libraries, l, b->Dir, CcsEditing::Libraries)) c->Libraries->Add(CcsEditing::FullAs(b->Dir, l, CcsEditing::Libraries));
                for each (String^ x in everywhere) if (!CcsEditing::Has(c->Excluded, x, b->Dir, true)) c->Excluded->Add(CcsEditing::Full(b->Dir, x));
                JsonValue^ mine = o == nullptr ? nullptr : o->GetObject(name->ToLowerInvariant());
                if (mine != nullptr)
                    for each (String^ k in mine->KeyNames) { String^ v = mine->Get(k)->AsString(); if (v != nullptr) c->Options->Set(name, k, v); }
                b->Configs->Add(c);
            }
            return b;
        }

        // GRIDE's changes laid over a CCS 7.4 / 5.5 project just read (FromReading): the files it holds, and per
        // configuration its include folders, defines, files left out and Compiler Options. What is not changed stays as
        // the CCS files say. A "remove" CCS no longer has is said in the Output pane at open.
        static void ApplyEdits(GrideProject^ p, CcsEdits^ edits)
        {
            p->Edits = CcsEdits::Tidy(CcsEdits::Copy(edits));
            CcsEdits^ e = p->Edits;
            if (e == nullptr || !p->IsCcs) return;
            String^ dir = p->ProjectDir;
            List<String^>^ stale = gcnew List<String^>();

            // the files: out of the project, or into it and built in every configuration (unless one leaves it out)
            List<String^>^ was = gcnew List<String^>();
            for each (String^ f in p->SourceFiles) was->Add(p->ResolvePath(f));
            List<String^>^ now = CcsEditing::Edited(was, e->Files, dir, true);
            for each (String^ s in CcsEditing::Stale(was, e->Files, dir, true)) stale->Add("the file " + s);
            for each (String^ f in was)
            {
                if (CcsEditing::Has(now, f, dir, true)) continue;
                int i = p->IndexOfFile(f);
                if (i >= 0) p->SourceFiles->RemoveAt(i);
                for each (BuildConfiguration^ b in p->Configurations)
                {
                    if (b->LinkerCommandFiles != nullptr) RemoveSame(b->LinkerCommandFiles, f, dir);
                    RemoveSame(b->LibrariesHere, f, dir);
                }
            }
            for each (String^ f in now)
            {
                if (CcsEditing::Has(was, f, dir, true)) continue;
                p->AddFile(f);
                String^ ext = Path::GetExtension(f)->ToLowerInvariant();
                for each (BuildConfiguration^ b in p->Configurations)
                {
                    RemoveSame(b->ExcludedFiles, f, dir);
                    if (ext == ".cmd" && b->LinkerCommandFiles != nullptr && !CcsEditing::Has(b->LinkerCommandFiles, f, dir, true)) b->LinkerCommandFiles->Add(f);
                    if ((ext == ".lib" || ext == ".a") && !CcsEditing::Has(b->LibrariesHere, f, dir, true)) b->LibrariesHere->Add(f);
                }
            }

            // per configuration
            CompilerOptionStore^ chosen = gcnew CompilerOptionStore();
            for (int k = 0; k < p->Configurations->Count; k++)
            {
                BuildConfiguration^ b = p->Configurations[k];
                CcsConfigEdits^ c = e->For(b->Name, false);
                if (c == nullptr) continue;
                for each (String^ s in CcsEditing::Stale(b->IncludePathsHere, c->Includes, dir, true)) stale->Add(b->Name + "'s include folder " + s);
                for each (String^ s in CcsEditing::Stale(b->Defines, c->Defines, dir, false)) stale->Add(b->Name + "'s define " + s);
                for each (String^ s in CcsEditing::Stale(b->ExcludedFiles, c->Exclude, dir, true)) stale->Add(b->Name + "'s file left out " + s);
                for each (String^ s in CcsEditing::Stale(b->LibrariesHere, c->Libraries, dir, CcsEditing::Libraries)) stale->Add(b->Name + "'s library " + s);
                b->LibrariesHere = CcsEditing::Edited(b->LibrariesHere, c->Libraries, dir, CcsEditing::Libraries);
                b->IncludePathsHere = CcsEditing::Edited(b->IncludePathsHere, c->Includes, dir, true);
                b->Defines = CcsEditing::Edited(b->Defines, c->Defines, dir, false);
                b->ExcludedFiles = CcsEditing::Edited(b->ExcludedFiles, c->Exclude, dir, true);
                if (c->Options != nullptr && c->Options->Count > 0)
                {
                    // the compilers' flags made again from the options: CCS's, with GRIDE's changes over them. The defines
                    // stay the configuration's own list ($(DefineFlags)); the undefines are the options' now.
                    CcsConfig^ cc = p->Ccs->Config(!String::Equals(b->Name, "Release", StringComparison::OrdinalIgnoreCase));
                    CompilerOptionStore^ s = BaseOptions(cc, b->Name);
                    for each (KeyValuePair<String^, String^> o in c->Options)
                    {
                        s->Set(b->Name, o.Key, o.Value);
                        chosen->Set(b->Name, o.Key, o.Value);
                    }
                    for each (String^ id in gcnew array<String^>{ "c.defines", "cxx.defines" })
                        if (!c->Options->ContainsKey(id)) s->Set(b->Name, id, String::Empty);
                    b->Flags = String::Empty;
                    TargetEntry^ te = ToolIds::TargetEntryOf(TargetKind::TMS6747);
                    if (b->ConfigFlagsByRole == nullptr) b->ConfigFlagsByRole = gcnew Dictionary<String^, String^>();
                    for each (String^ role in gcnew array<String^>{ "cCompiler", "cppCompiler" })
                        b->ConfigFlagsByRole[role] = CompilerOptionRules::Flags(s, ToolchainFile::Current->ToolByRole(role), b->Name, te);
                }
                // the tree's lines under the configuration say what GRIDE changed
                if (k < p->CcsConfigurations->Count)
                    for each (String^ part in CcsEditing::ConfigParts(c)) p->CcsConfigurations[k]->Options->Add("changed in GRIDE: " + part);
            }
            // what the options GRIDE changed give beside the flags (cpp11's CPP11_DECLINES)
            if (!chosen->Empty) p->SetOptionStore(chosen);
            p->CcsReportLines->Add(String::Format("CCS project {0}: GRIDE's own changes, kept in .gride\\edits.json beside it (the CCS files are not written): {1}",
                                                  p->Name, CcsEditing::Summary(e)));
            if (stale->Count > 0)
                p->CcsReportLines->Add(String::Format("CCS project {0}: GRIDE's changes take out what the CCS project no longer has - {1}; they change nothing, and are dropped at the next change",
                                                      p->Name, String::Join(", ", stale)));
        }

    private:
        static void RemoveSame(List<String^>^ list, String^ f, String^ dir)
        {
            if (list == nullptr) return;
            for (int i = list->Count - 1; i >= 0; i--) if (CcsEditing::Same(dir, list[i], f, CcsEditing::Paths)) list->RemoveAt(i);
        }
        static String^ Native(String^ p) { return p->Replace(L'/', L'\\'); }
        static bool Rooted(String^ p) { return p->Length > 1 && (p[1] == L':' || p[0] == L'/' || p[0] == L'\\'); }
        static void AddUnique(List<String^>^ into, String^ one)
        {
            for each (String^ x in into) if (String::Equals(x, one, StringComparison::OrdinalIgnoreCase)) return;
            into->Add(one);
        }
    };
}
