// =============================================================================
//  GrideProject.h - one project (.pro JSON file)
//
//  Layout on disk, as New Project asks for it:
//      Project1\Project1.pro        <- this file
//      Project1\*.c, *.h            <- every file beside the .pro (groups Sources, Headers)
//  or
//      Project1\src\*.c             <- sources, stored as "src/main.c" (group src)
//      Project1\inc\*.h             <- headers (group inc); "include": ["inc"]
//  A read-only project imported from Code Composer Studio 7.4 uses the same
//  class (Kind = "ccs7", IsReadOnly = true: its files are never written) - see
//  CcsProjectReader.h; GRIDE's own changes to it are kept beside it (CcsEdits.h).
//
//  **One .pro format for the three outlooks** (2026-10-20): White's -
//  "groups" (a folder each, a list of files or { files, toolchain }),
//  "include", "libraries", "arch", "build" { target, groups, args } - and the
//  keys only GRIDEd has beside them (configurations, excludeFromBuild,
//  dependsOn, language, template, targets), which White leaves alone. A .pro
//  GRIDEd wrote before ("folders", "folderToolchains", "programArgs") is read
//  and saved in the one format.
//  **What a project uses and gives** (Setup 1.10.47, the workspace design's 4.2):
//  "kind" (program | library), "references" (other .pro files, by relative
//  path; "link": false is build order alone), "exports" (the include folders a
//  library gives its users) and "prebuilt" (libraries already compiled, by
//  target and configuration). The three outlooks' block reads them; a key not
//  changed here is written back as the file had it.
// =============================================================================
#pragma once
#include "../Core/Json.h"
#include "../Core/PathUtil.h"
#include "../Core/LanguageTarget.h"
#include "BuildConfiguration.h"
#include "CcsReading.h"
#include "VsSolution.h"
#include "../Settings/CompilerOptions.h"
#include "../../../../common/compile/clr/Block.h"

namespace Gride { namespace Model {

    using namespace Gride::Core;

    // A named group of files shown as a folder in Project Explorer.
    // **Entries are what the .pro says, Files what that gives** (the design's 3.4, step 5b): an entry is a name or a
    // pattern - "src/*.c" - and the block, compile.dll, works out the files; Black expands no pattern itself.
    // Everything that shows or builds a project reads Files. Only the load, the save and the project's AddFile,
    // RemoveFile and RenameFile touch Entries. A project read from CCS or Visual Studio has Files alone.
    public ref class ProjectFolder
    {
    public:
        ProjectFolder(String^ name) { Name = name; Files = gcnew List<String^>(); Entries = gcnew List<String^>(); }
        property String^ Name;
        property List<String^>^ Files;      // relative paths with '/'
        property List<String^>^ Entries;    // as written: names and patterns
    };

    // Extra information read from a CCS 7.4 project
    public ref class CcsInfo
    {
    public:
        CcsInfo()
        {
            DeviceVariant = String::Empty;  DeviceFamily = String::Empty;
            CodegenVersion = String::Empty; OutputFormat = String::Empty;
            LinkerCommandFile = String::Empty; Workspace = String::Empty;
            ReportLines = gcnew List<String^>(); Reading = nullptr;
        }
        property String^ DeviceVariant;
        property String^ DeviceFamily;
        property String^ CodegenVersion;
        property String^ OutputFormat;
        property String^ LinkerCommandFile;
        property String^ Workspace;              // the CCS workspace the project is registered in, or ""
        property List<String^>^ ReportLines;     // the Messages lines for the Output pane
        property CcsReading^ Reading;            // the reading behind it, for the mapping dialog
    };

    // Extra information read from a Visual Studio project (VsProjectReader.h)
    public ref class VsInfo
    {
    public:
        VsInfo()
        {
            SolutionPath = String::Empty; SolutionFolder = String::Empty; Version = String::Empty; Toolset = String::Empty; Guid = String::Empty;
            Configurations = gcnew List<String^>(); MappedConfigs = gcnew Dictionary<String^, String^>();
            ReportLines = gcnew List<String^>(); Reading = nullptr;
        }
        property String^ SolutionPath;           // the .sln it was opened from, or ""
        property String^ SolutionFolder;         // the solution folder it sits in ("Libs/Inner"), or ""
        property String^ Version;                // "Visual Studio 2022, ToolsVersion Current, toolset v143"
        property String^ Toolset;
        property String^ Guid;
        property List<String^>^ Configurations;  // the file's own: Debug|x64 ...
        property Dictionary<String^, String^>^ MappedConfigs;   // GRIDE's Debug / Release -> the file's configuration built from
        property List<String^>^ ReportLines;     // what was read and what is not mapped, for the Output pane
        property VsProject^ Reading;             // the reading behind it, for the mapping dialog
    };

    // Which source defines main, as GRIDE 1.0 reads it (src\project.cpp, definesMain and mainFile): C and C++
    // spell it `main(` - not after a letter, digit or underscore, not a declaration ending in ';', not in a comment -
    // and Shalimar `fun <> = main()`. The first such file, in the project's order, or null.
    public ref class MainSource abstract sealed
    {
    public:
        static String^ Find(System::Collections::Generic::IEnumerable<String^>^ files)
        {
            for each (String^ f in files)
            {
                String^ ext = System::IO::Path::GetExtension(f)->ToLowerInvariant();
                bool shalimar = ext == ".shl";
                if (!shalimar && ext != ".c" && ext != ".cpp" && ext != ".cc" && ext != ".cxx") continue;
                if (!System::IO::File::Exists(f)) continue;
                bool inComment = false;
                try
                {
                    for each (String^ line in System::IO::File::ReadLines(f))
                        if (Defines(Uncommented(line, shalimar, inComment), shalimar)) return f;
                }
                catch (Exception^) { }
            }
            return nullptr;
        }

    private:
        // the line with its comments taken out, a block comment carried across lines by inComment
        static String^ Uncommented(String^ line, bool shalimar, bool% inComment)
        {
            System::Text::StringBuilder^ out = gcnew System::Text::StringBuilder();
            for (int i = 0; i < line->Length; i++)
            {
                if (inComment)
                {
                    if (i + 1 < line->Length && line[i] == L'*' && line[i + 1] == L'/') { inComment = false; i++; }
                    continue;
                }
                if (!shalimar && i + 1 < line->Length && line[i] == L'/' && line[i + 1] == L'*') { inComment = true; i++; continue; }
                if (!shalimar && i + 1 < line->Length && line[i] == L'/' && line[i + 1] == L'/') break;
                out->Append(line[i]);
            }
            return out->ToString();
        }

        static bool Defines(String^ line, bool shalimar)
        {
            int at = line->IndexOf("main", StringComparison::Ordinal);
            if (at < 0) return false;
            if (shalimar) return line->IndexOf("fun", StringComparison::Ordinal) >= 0 && String::CompareOrdinal(line, at, "main()", 0, 6) == 0;
            if (at > 0 && (Char::IsLetterOrDigit(line[at - 1]) || line[at - 1] == L'_')) return false;
            int paren = at + 4;
            while (paren < line->Length && (line[paren] == L' ' || line[paren] == L'\t')) paren++;
            if (paren >= line->Length || line[paren] != L'(') return false;
            String^ t = line->TrimEnd(gcnew array<wchar_t>{ L' ', L'\t', L'\r' });
            return t->Length == 0 || t[t->Length - 1] != L';';
        }
    };

    // **What a project uses, what it is and what it gives** (Setup 1.10.47, the workspace design's 4.2): one entry of a
    // .pro's "references" - the .pro it names as written, relative to this project's folder, '/' between folders - and
    // whether the library that project makes is linked here ("link": false is "build it before me, take nothing from it")
    public ref class ProjectReference
    {
    public:
        ProjectReference(String^ path, bool link) { Path = path; Link = link; }
        property String^ Path;
        property bool Link;
    };

    // one target's files of a prebuilt library: the key as written (x86_64-windows, Windows or Win) and the files of
    // Debug and of Release - a list for both is the same files in each, as the block reads it (src\project.cpp)
    public ref class PrebuiltFiles
    {
    public:
        PrebuiltFiles(String^ target) { Target = target; Debug = gcnew List<String^>(); Release = gcnew List<String^>(); }
        property String^ Target;
        property List<String^>^ Debug;
        property List<String^>^ Release;
    };

    // one entry of a .pro's "prebuilt": libraries already compiled, with their header folders (the design's 4.6)
    public ref class PrebuiltLibrary
    {
    public:
        PrebuiltLibrary() { Name = String::Empty; Includes = gcnew List<String^>(); Files = gcnew List<PrebuiltFiles^>(); }
        property String^ Name;
        property List<String^>^ Includes;
        property List<PrebuiltFiles^>^ Files;

        // a configuration is Release when its name says so ("Release-small"), else Debug - the block's rule
        static bool IsRelease(String^ config) { return config != nullptr && config->IndexOf("release", StringComparison::OrdinalIgnoreCase) >= 0; }

        // the entry for a target, by its arch, its IDE name or its folder's name; null where it names none
        PrebuiltFiles^ ForTarget(Target t)
        {
            String^ arch = t == Target::C6747 ? "tms6747" : t == Target::Linux ? "x86_64-linux" : t == Target::MacOS ? "arm64-darwin" : "x86_64-windows";
            for each (PrebuiltFiles^ f in Files)
                if (String::Compare(f->Target, arch, true) == 0 || String::Compare(f->Target, TargetInfo::Name(t), true) == 0 ||
                    String::Compare(f->Target, TargetInfo::FolderName(t), true) == 0) return f;
            return nullptr;
        }

        // the files a configuration of a target takes, as written; null where the library names none for the target
        List<String^>^ FilesFor(Target t, String^ config)
        {
            PrebuiltFiles^ f = ForTarget(t);
            if (f == nullptr) return nullptr;
            return IsRelease(config) ? f->Release : f->Debug;
        }

        static PrebuiltLibrary^ FromJson(JsonValue^ e)
        {
            PrebuiltLibrary^ b = gcnew PrebuiltLibrary();
            b->Name = e->GetString("name", String::Empty)->Trim();
            b->Includes = e->GetStringList("include");
            JsonValue^ by = e->GetObject("libraries");
            if (by != nullptr)
                for each (String^ key in by->KeyNames)
                {
                    PrebuiltFiles^ f = gcnew PrebuiltFiles(key);
                    JsonValue^ v = by->Get(key);
                    if (v != nullptr && v->IsObject)
                    {
                        bool d = v->Has("Debug"), r = v->Has("Release");
                        if (d) f->Debug = ListOf(v->Get("Debug"));
                        if (r) f->Release = ListOf(v->Get("Release"));
                        if (!d) f->Debug = gcnew List<String^>(f->Release);       // one of the two serves both
                        if (!r) f->Release = gcnew List<String^>(f->Debug);
                    }
                    else { f->Debug = ListOf(v); f->Release = gcnew List<String^>(f->Debug); }
                    b->Files->Add(f);
                }
            return b;
        }

        // a target whose Debug and Release are the same files is written as one list
        JsonValue^ ToJson()
        {
            JsonValue^ e = JsonValue::MakeObject();
            e->SetString("name", Name);
            if (Includes->Count > 0) e->SetList("include", Includes);
            JsonValue^ by = JsonValue::MakeObject();
            for each (PrebuiltFiles^ f in Files)
            {
                bool same = f->Debug->Count == f->Release->Count;
                for (int i = 0; same && i < f->Debug->Count; i++) same = String::Equals(f->Debug[i], f->Release[i]);
                if (same) by->SetList(f->Target, f->Debug);
                else if (f->Release->Count == 0) by->SetList(f->Target, f->Debug);
                else if (f->Debug->Count == 0) by->SetList(f->Target, f->Release);
                else
                {
                    JsonValue^ both = JsonValue::MakeObject();
                    both->SetList("Debug", f->Debug);
                    both->SetList("Release", f->Release);
                    by->SetValue(f->Target, both);
                }
            }
            e->SetValue("libraries", by);
            return e;
        }

        PrebuiltLibrary^ Clone() { return FromJson(ToJson()); }

    private:
        static List<String^>^ ListOf(JsonValue^ v)
        {
            if (v == nullptr) return gcnew List<String^>();
            if (v->Kind == JsonKind::String) { List<String^>^ one = gcnew List<String^>(); one->Add(v->AsString()); return one; }
            return v->ToStringList();
        }
    };

    public ref class GrideProject
    {
    public:
        GrideProject()
        {
            Name = "Project";
            Lang = Language::C90;
            Template = "Empty";
            Targets = gcnew List<Target>();
            Folders = gcnew List<ProjectFolder^>();
            Configurations = gcnew List<BuildConfiguration^>();
            placed = gcnew Dictionary<String^, array<String^>^>(StringComparer::OrdinalIgnoreCase);
            DependsOn = gcnew List<String^>();
            ExcludedFiles = gcnew List<String^>();
            Exclude = gcnew List<String^>();
            ExcludedByConfig = gcnew Dictionary<String^, List<String^>^>(StringComparer::OrdinalIgnoreCase);
            Toolchain = "auto";
            structAlignment = DefaultStructAlignment;
            structAlignmentUnread = false;
            EmulateOnly = false;
            ProgramArgs = gcnew List<String^>();
            Options = gcnew CompilerOptionStore();
            FolderToolchains = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            Includes = gcnew List<String^>();
            Libraries = gcnew List<String^>();
            Paths = gcnew Dictionary<String^, String^>();
            ProjectKind = String::Empty;
            References = gcnew List<ProjectReference^>();
            ExportIncludes = gcnew List<String^>();
            ExportsSaid = false;
            Prebuilt = gcnew List<PrebuiltLibrary^>();
            loadedKeys = gcnew Dictionary<String^, String^>();
            Names = nullptr;
            BuildGroups = nullptr;
            TargetName = String::Empty;
            Kind = "gride";
            IsReadOnly = false;
            Ccs = nullptr;
            Vs = nullptr;
            CcsBase = nullptr;
            raw = nullptr;
            IsDirty = false;
            FilesEdited = false;
        }

        // ---- identity ---------------------------------------------------------
        property String^ FilePath;            // full path of the .pro (or CCS .project)
        property String^ Name;
        property Language Lang;
        property bool CAsCpp;               // the project itself says its .c files are C++ (a CCS project's --cpp_default)
        property String^ Template;
        property String^ Kind;                // "gride", "ccs7", "ccs3" or "vs"
        property bool IsReadOnly;
        property bool IsDirty;
        // the file list itself was changed since the last save (a file added, removed or renamed, a folder made): only
        // then does a save write a list of names as patterns (2026-12-16, the audit's I18)
        property bool FilesEdited;
        property CcsInfo^ Ccs;
        property VsInfo^ Vs;

        // ---- content ----------------------------------------------------------
        property List<Target>^ Targets;
        property List<ProjectFolder^>^ Folders;
        property List<BuildConfiguration^>^ Configurations;
        property List<String^>^ DependsOn;    // other project names in the workspace
        property List<String^>^ ExcludedFiles;
        // a CCS project's exclusions are per configuration (CDT's sourceEntries): configuration name -> relative files
        property Dictionary<String^, List<String^>^>^ ExcludedByConfig;
        // the compiler the project's C and C++ go to, as the .pro spells it: auto (the language
        // chooses: C to c90, C++ to cpp11, Shalimar to shalimar), c90, cpp11, shalimar, cl (msvc), c++
        property String^ Toolchain;
        // a folder (the .pro's group) naming its own compiler, which takes every file in it
        property Dictionary<String^, String^>^ FolderToolchains;
        // **Struct member alignment** (2026-12-30, Visual Studio's C/C++ > Code Generation > Struct Member Alignment): the
        // .pro's "structAlignment" - 1, 2, 4, 8 or 16 bytes, which c90 and cpp11 take as -Zp<n>. 8 is the default: a .pro
        // without the key (or with "default") means 8, and 8 is written as no key. Project-wide; setting it forgets a value
        // the file had that is none of these (kept as written until then, for the block to say)
        literal int DefaultStructAlignment = 8;
        property int StructAlignment
        {
            int get() { return structAlignment; }
            void set(int n) { structAlignment = IsStructAlignment(n) ? n : DefaultStructAlignment; structAlignmentUnread = false; structAlignmentWritten = nullptr; }
        }
        // a .pro's "structAlignment" that is none of the values, as compile.dll refuses it (2026-12-31, the alignment study's
        // questions 1 and 2): its plan error in its words, so Black's own planner builds nothing where the block would not;
        // nullptr for a readable value, and for a Visual Studio or CCS project, which has no such key
        String^ StructAlignmentProblem()
        {
            if (!structAlignmentUnread || IsVs || IsCcs) return nullptr;
            return Path::GetFileName(FilePath) + "'s \"structAlignment\" is " + (structAlignmentWritten == nullptr ? "?" : structAlignmentWritten) +
                   ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)";
        }
        static bool IsStructAlignment(int n) { return n == 1 || n == 2 || n == 4 || n == 8 || n == 16; }
        // the key's value as the .pro has it: a number 1 2 4 8 16, "default" = 8; 0 for anything else - a number written as a
        // string ("4") too, as compile.dll reads it (2026-12-31; it was 4 here, and the block refused to plan)
        static int StructAlignmentOf(JsonValue^ v)
        {
            if (v == nullptr || v->Kind == JsonKind::Null) return DefaultStructAlignment;
            if (v->Kind == JsonKind::String && String::Compare(v->AsString()->Trim(), "default", true) == 0) return DefaultStructAlignment;
            if (v->Kind != JsonKind::Number) return 0;
            double d = v->AsNumber();
            int n = (int)d;
            return n == d && IsStructAlignment(n) ? n : 0;
        }
        // Visual Studio's StructMemberAlignment (1Byte, 2Bytes, 4Bytes, 8Bytes, 16Bytes; Default, or not said, is cl's 8 on x64)
        static int StructAlignmentOfVs(String^ value)
        {
            if (String::IsNullOrWhiteSpace(value)) return DefaultStructAlignment;
            String^ v = value->Trim();
            for each (int n in gcnew array<int>{ 1, 2, 4, 8, 16 })
                if (String::Compare(v, n == 1 ? gcnew String("1Byte") : n.ToString() + "Bytes", true) == 0) return n;
            return DefaultStructAlignment;
        }
        // the alignment a configuration's c90 and cpp11 compiles take: a Visual Studio project's from the configuration of its
        // own that GRIDE's builds from (its ClCompile StructMemberAlignment), a CCS project's the default, a .pro's its own
        int StructAlignmentFor(String^ config)
        {
            if (IsCcs) return DefaultStructAlignment;
            if (!IsVs) return StructAlignment;
            String^ name;
            if (Vs == nullptr || Vs->Reading == nullptr || config == nullptr || !Vs->MappedConfigs->TryGetValue(config, name)) return DefaultStructAlignment;
            VsProjectConfig^ c = Vs->Reading->Config(name);
            String^ value;
            return c != nullptr && c->ClSettings->TryGetValue("StructMemberAlignment", value) ? StructAlignmentOfVs(value) : DefaultStructAlignment;
        }
        // the C6747's loads are aligned only: 1, 2 and 4 are refused there (compile.dll's plan error, in its words)
        static String^ StructAlignmentRefusal(int n, Target t)
        {
            if (t != Target::C6747 || n == 8 || n == 16 || !IsStructAlignment(n)) return nullptr;
            return "structAlignment " + n.ToString() + " is not supported for the C6747: its loads are aligned only";
        }
        // the .pro's emulateOnly: a tms6747 build stops at the assembly, which Run hands to vm6747; no .out is linked
        property bool EmulateOnly;
        // the .pro's build.args: what the program is given when it is run, one argument per entry, already split
        property List<String^>^ ProgramArgs;
        // the Compiler Options, per configuration (the .pro's "options"); a CCS project's stay at the defaults
        property CompilerOptionStore^ Options;
        // the one format's own: header folders and libraries for every configuration ("include", "libraries",
        // relative to the project), the folders the program is built from ("build" "groups"; nullptr: every
        // folder) and the program's name ("build" "target"; empty: the project's)
        property List<String^>^ Includes;
        property List<String^>^ Libraries;
        // the .pro's "paths": NAME -> value, which its lists use as $(NAME); kept in the file as it is
        property Dictionary<String^, String^>^ Paths;
        // the names in force for the build in progress, Paths first (BuildEngine::NamesOf); null before one
        property NamedPaths^ Names;
        property List<String^>^ BuildGroups;
        property String^ TargetName;

        // ---- the workspace design's four keys (Setup 1.10.47, 4.2) ------------------------------------------------
        // "kind" as written: "program", "library" or "" (not said - the template decides, as the block reads it)
        property String^ ProjectKind;
        // "references": the projects this one uses, by their .pro, in the order written
        property List<ProjectReference^>^ References;
        // "exports" "include": the folders a library gives whoever references it; ExportsSaid false - no "exports",
        // and the block gives the folders of the headers the library lists
        property List<String^>^ ExportIncludes;
        property bool ExportsSaid;
        // "prebuilt": libraries already compiled, by target and configuration, with their header folders
        property List<PrebuiltLibrary^>^ Prebuilt;

        // **A library or a program, in one place**: the .pro's "kind", else a library where its template says
        // Library ("Static Library", a CCS 3.x "Library") - the block's rule (src\project.cpp)
        property bool IsLibrary
        {
            bool get()
            {
                String^ k = ProjectKind == nullptr ? String::Empty : ProjectKind->Trim();
                if (String::Compare(k, "library", true) == 0) return true;
                if (String::Compare(k, "program", true) == 0) return false;
                return Template != nullptr && Template->IndexOf("Library", StringComparison::Ordinal) >= 0;
            }
        }

        // a reference's .pro as a full path: the written path from this project's folder
        String^ ReferencedPath(ProjectReference^ r) { return r == nullptr ? nullptr : ToAbsolute(r->Path); }

        // the program's name when the configuration does not give one
        String^ ProgramName() { return String::IsNullOrWhiteSpace(TargetName) ? Name : TargetName; }

        // a file goes into the program when its folder is one the build names (every folder when it names none)
        bool IsBuilt(String^ abs)
        {
            if (BuildGroups == nullptr) return true;
            String^ folder = FolderOfFile(abs);
            if (folder == nullptr) return true;
            for each (String^ g in BuildGroups)
                if (String::Compare(g, folder, true) == 0) return true;
            return false;
        }

        // the compiler word in force for a file in a folder: the folder's, else the project's
        String^ ToolchainFor(String^ folderName)
        {
            String^ w;
            // a folder's "auto" is no choice of its own: the project's word is its (1.10.47 - the toolbar's Compiler box writes
            // the project's word, which a .pro's old "folderToolchains": { "src": "auto" } hid)
            if (folderName != nullptr && FolderToolchains->TryGetValue(folderName, w) && !String::IsNullOrWhiteSpace(w) &&
                String::Compare(w->Trim(), "auto", true) != 0) return w;
            return String::IsNullOrWhiteSpace(Toolchain) ? "auto" : Toolchain;
        }

        void SetFolderToolchain(String^ folderName, String^ word)
        {
            if (String::IsNullOrWhiteSpace(word) || String::Compare(word->Trim(), "auto", true) == 0) FolderToolchains->Remove(folderName);
            else FolderToolchains[folderName] = word->Trim();
            IsDirty = true;
        }

        property String^ ProjectDir
        {
            String^ get() { return String::IsNullOrEmpty(FilePath) ? String::Empty : Path::GetDirectoryName(FilePath); }
        }
        property bool IsCcs { bool get() { return Kind == "ccs7"; } }
        property bool IsVs { bool get() { return Kind == "vs"; } }
        // a CCS 3.x project (.pjt): the block reads it as the .pro it means and plans its builds; never written
        property bool IsCcs3 { bool get() { return Kind == "ccs3"; } }
        property List<String^>^ Ccs3Notes;    // what GRIDE does not honour of the .pjt, as the block said it
        // a project read from another IDE's files, shown and built but never written (CCS, Visual Studio)
        property bool IsImported { bool get() { return IsCcs || IsVs; } }
        // **A CCS project's own changes** (2026-12-17, the user's "keep changes in workspace"): the project as the CCS files
        // alone say it, read beside this one. Its include folders, defines, libraries, Compiler Options, files and their
        // exclusions are changed here, in this model; what differs from CcsBase is kept in .gride\edits.json beside it
        // (CcsEdits.h) and laid over the CCS files at the next open. Null for every other project.
        property GrideProject^ CcsBase;
        property bool TakesCcsEdits { bool get() { return (IsCcs || IsCcs3) && CcsBase != nullptr; } }
        // the file beside it has been read into this model (CcsEdits::Load)
        property bool CcsEditsRead;
        // its changes could not be written to that file: they are this model's alone until GRIDE closes, and a reload
        // carries them over in place of the file's
        property bool CcsEditsUnkept;
        // a CCS 7.4/5.5 configuration that makes a library (artifactExtension "lib", or a ...staticLib artefact): the
        // .lib its objects are archived into; null for one that makes a program
        String^ CcsLibraryName(String^ config)
        {
            if (!IsCcs || Ccs == nullptr || Ccs->Reading == nullptr) return nullptr;
            CcsConfig^ c = Ccs->Reading->Config(String::Compare(config, "Release", true) != 0);
            return c != nullptr && c->IsLibrary ? c->LibraryName : nullptr;
        }
        // the folder a CCS project shows a file under: CCS 7.4's by where it lies, a .pjt's Sources
        String^ CcsFolderFor(String^ abs)
        {
            if (IsCcs3) return "Sources";
            String^ rel = ToRelative(abs);
            if (Path::IsPathRooted(rel) || rel->StartsWith("..")) return "(linked)";
            String^ folder = Path::GetDirectoryName(rel->Replace(L'/', L'\\'));
            return String::IsNullOrEmpty(folder) ? "(project root)" : folder->Replace(L'\\', L'/');
        }
        static bool IsLinkable(String^ path)
        {
            return PathUtil::HasExtension(path, ".lib") || PathUtil::HasExtension(path, ".a") || PathUtil::HasExtension(path, ".obj");
        }
        // a CCS project's file left out of one configuration, or built there again
        void SetExcludedIn(String^ abs, String^ configName, bool excluded)
        {
            String^ rel = ToRelative(abs)->Replace(L'/', L'\\');
            List<String^>^ own;
            if (!ExcludedByConfig->TryGetValue(configName, own)) { own = gcnew List<String^>(); ExcludedByConfig[configName] = own; }
            if (excluded) { if (!IsExcludedIn(abs, configName)) own->Add(rel); }
            else
            {
                // left out everywhere: built here, and still left out of the others
                if (IsExcluded(abs))
                {
                    SetExcluded(abs, false);
                    for each (BuildConfiguration^ c in Configurations)
                        if (String::Compare(c->Config, configName, true) != 0) SetExcludedIn(abs, c->Config, true);
                }
                for (int i = own->Count - 1; i >= 0; i--)
                    if (String::Compare(own[i]->Replace(L'/', L'\\'), rel, true) == 0) own->RemoveAt(i);
            }
            IsDirty = true;
        }
        // the report lines of an imported project, for the Output pane
        List<String^>^ ImportReportLines()
        {
            if (IsCcs && Ccs != nullptr) return Ccs->ReportLines;
            if (IsVs && Vs != nullptr) return Vs->ReportLines;
            if (IsCcs3 && Ccs3Notes != nullptr)
            {
                List<String^>^ r = gcnew List<String^>();
                for each (String^ n in Ccs3Notes) r->Add(Name + ".pjt: " + n);
                return r;
            }
            return gcnew List<String^>();
        }

        // ---- paths ------------------------------------------------------------
        String^ ToAbsolute(String^ rel) { return PathUtil::MakeAbsolute(ProjectDir, Names == nullptr ? rel : Names->Expand(rel)); }
        String^ ToRelative(String^ abs) { return PathUtil::MakeRelative(ProjectDir, abs); }

        // every file of the project as an absolute path
        List<String^>^ AllFiles()
        {
            List<String^>^ r = gcnew List<String^>();
            for each (ProjectFolder^ f in Folders)
                for each (String^ rel in f->Files) r->Add(ToAbsolute(rel));
            return r;
        }

        // the file the project brings to the front when it opens, as GRIDE 1.0 chooses it (Project::fileToOpen):
        // the one the .pro names under "open", else the first that defines main, else the first there is; null for none
        String^ FileToOpen()
        {
            String^ named = raw != nullptr && raw->IsObject ? raw->GetString("open", String::Empty) : String::Empty;
            if (!String::IsNullOrWhiteSpace(named) && File::Exists(ToAbsolute(named))) return ToAbsolute(named);
            List<String^>^ files = AllFiles();
            String^ main = MainSource::Find(files);
            if (main != nullptr) return main;
            for each (String^ f in files) if (File::Exists(f)) return f;
            return nullptr;
        }

        bool ContainsFile(String^ abs)
        {
            for each (String^ f in AllFiles())
                if (PathUtil::SamePath(f, abs)) return true;
            return false;
        }

        bool IsExcluded(String^ abs)
        {
            String^ rel = ToRelative(abs);
            for each (String^ e in ExcludedFiles)
                if (String::Compare(e, rel, true) == 0) return true;
            return false;
        }

        // excluded for a configuration: by the project's list, or by the configuration's own (a CCS project)
        bool IsExcludedIn(String^ abs, String^ configName)
        {
            if (IsExcluded(abs)) return true;
            List<String^>^ own;
            if (configName == nullptr || !ExcludedByConfig->TryGetValue(configName, own)) return false;
            String^ rel = ToRelative(abs)->Replace(L'/', L'\\');
            for each (String^ e in own)
            {
                String^ x = e->Replace(L'/', L'\\');
                if (String::Compare(x, rel, true) == 0) return true;
                if (rel->Length > x->Length && rel->StartsWith(x, StringComparison::OrdinalIgnoreCase) && rel[x->Length] == L'\\') return true;
            }
            return false;
        }

        void SetExcluded(String^ abs, bool excluded)
        {
            String^ rel = ToRelative(abs);
            for (int i = ExcludedFiles->Count - 1; i >= 0; i--)
                if (String::Compare(ExcludedFiles[i], rel, true) == 0) ExcludedFiles->RemoveAt(i);
            if (excluded) ExcludedFiles->Add(rel);
            IsDirty = true;
        }

        ProjectFolder^ FindFolder(String^ name)
        {
            for each (ProjectFolder^ f in Folders)
                if (String::Compare(f->Name, name, true) == 0) return f;
            return nullptr;
        }

        ProjectFolder^ GetOrAddFolder(String^ name)
        {
            ProjectFolder^ f = FindFolder(name);
            if (f == nullptr)
            {
                f = gcnew ProjectFolder(name); Folders->Add(f); IsDirty = true; FilesEdited = true;
                // a folder made here is built, as every folder of a GRIDEd project is
                if (BuildGroups != nullptr) BuildGroups->Add(name);
            }
            return f;
        }

        // default logical folder for a file, decided by its extension
        static String^ DefaultFolderFor(String^ path)
        {
            String^ e = Path::GetExtension(path)->ToLowerInvariant();
            if (e == ".h" || e == ".hpp" || e == ".hh" || e == ".inc") return "inc";
            if (e == ".lib" || e == ".a" || e == ".obj") return "lib";
            if (e == ".cmd" || e == ".ld") return "linker";
            return "src";
        }

        // ---- files by pattern (the design's 3.4) ---------------------------------
        // The .pro's "exclude": files that are in no group, whatever a pattern says - what Remove from project
        // writes for a file a pattern gives.
        property List<String^>^ Exclude;
        // One line for Output when a change of a project's files wrote something worth saying (a pattern that
        // brought more files with it, a file put into "exclude", names written as patterns). The main window sets it.
        static Action<String^>^ Said;

        // the groups and "exclude" as this model holds them, which may be ahead of the .pro on disk
        GrideBlock::BlockEntries^ Held()
        {
            GrideBlock::BlockEntries^ h = gcnew GrideBlock::BlockEntries();
            for each (ProjectFolder^ f in Folders) h->Add(f->Name, gcnew List<String^>(f->Entries));
            h->Exclude->AddRange(Exclude);
            return h;
        }

        // Every folder's Files from its Entries, asked of the block: when the project is read, after each change of
        // its entries, and when the window comes forward - a file another program put in the folder is then in
        // the project without the .pro being touched. True when a folder's files are no longer what they were.
        bool ResolveFiles()
        {
            if (IsImported || String::IsNullOrEmpty(FilePath)) return false;
            List<GrideBlock::BlockListed^>^ listed = nullptr;
            try { listed = GrideBlock::Block::Files(FilePath, Held()); } catch (Exception^) { }
            bool changed = false;
            for each (ProjectFolder^ f in Folders)
            {
                List<String^>^ now = gcnew List<String^>();
                if (listed == nullptr)
                {
                    // without the block the names stand, and a pattern gives nothing
                    for each (String^ e in f->Entries) if (e->IndexOfAny(gcnew array<wchar_t>{ L'*', L'?' }) < 0) now->Add(e);
                }
                else
                    for each (GrideBlock::BlockListed^ l in listed)
                        if (String::Compare(l->Group, f->Name, true) == 0) now->AddRange(l->Files);
                bool same = now->Count == f->Files->Count;
                for (int i = 0; same && i < now->Count; i++) same = String::Equals(now[i], f->Files[i]);
                if (!same) { f->Files = now; changed = true; }
            }
            return changed;
        }

        // A file by its name, whatever else its folder holds: the project made around one file that is built without
        // a project has that file and no other, where a pattern would take its neighbours with it.
        void AddNamedFile(String^ abs, String^ folderName)
        {
            ProjectFolder^ f = GetOrAddFolder(folderName);
            String^ rel = ToRelative(abs);
            f->Entries->Add(rel);
            f->Files->Add(rel);
            FilesEdited = true;
        }

        bool AddFile(String^ abs, String^ folderName)
        {
            if (TakesCcsEdits) return AddCcsFile(abs);
            if (IsReadOnly || ContainsFile(abs)) return false;
            if (String::IsNullOrEmpty(folderName)) folderName = DefaultFolderFor(abs);
            ProjectFolder^ f = GetOrAddFolder(folderName);
            // nothing is written where a pattern already gives the file; a folder no entry covers gets its pattern;
            // else the file's name (the block's rule, the same in the three outlooks)
            GrideBlock::BlockEntries^ a = nullptr;
            try { a = GrideBlock::Block::WithFile(FilePath, Held(), folderName, abs); } catch (Exception^) { }
            if (a == nullptr) { String^ rel = ToRelative(abs); f->Entries->Add(rel); f->Files->Add(rel); }
            else if (a->Changed) Apply(a);
            else ResolveFiles();
            IsDirty = true;
            FilesEdited = true;
            return true;
        }

        // a CCS project's file added here: shown where CCS would show it; a library or object is linked by every
        // configuration besides (its Libraries), as CCS links one lying in the project
        bool AddCcsFile(String^ abs)
        {
            bool added = false;
            if (IsLinkable(abs))
                for each (BuildConfiguration^ c in Configurations)
                {
                    bool there = false;
                    for each (String^ l in c->Libs) if (PathUtil::SamePath(ToAbsolute(l), abs)) there = true;
                    if (!there) { c->Libs->Add(ToRelative(abs)->Replace(L'\\', L'/')); added = true; }
                }
            if (!ContainsFile(abs))
            {
                ProjectFolder^ f = GetOrAddFolder(CcsFolderFor(abs));
                String^ rel = ToRelative(abs)->Replace(L'\\', L'/');
                f->Files->Add(rel);
                if (IsCcs3) f->Entries->Add(rel);
                added = true;
            }
            if (added) IsDirty = true;
            return added;
        }

        bool RemoveCcsFile(String^ abs)
        {
            bool removed = false;
            for each (ProjectFolder^ f in Folders)
            {
                for (int i = f->Files->Count - 1; i >= 0; i--)
                    if (PathUtil::SamePath(ToAbsolute(f->Files[i]), abs)) { f->Files->RemoveAt(i); removed = true; }
                for (int i = f->Entries->Count - 1; i >= 0; i--)
                    if (PathUtil::SamePath(ToAbsolute(f->Entries[i]), abs)) f->Entries->RemoveAt(i);
            }
            if (IsLinkable(abs))
                for each (BuildConfiguration^ c in Configurations)
                    for (int i = c->Libs->Count - 1; i >= 0; i--)
                        if (PathUtil::SamePath(ToAbsolute(c->Libs[i]), abs)) { c->Libs->RemoveAt(i); removed = true; }
            if (removed) IsDirty = true;
            return removed;
        }

        bool RemoveFile(String^ abs)
        {
            if (TakesCcsEdits) return RemoveCcsFile(abs);
            if (IsReadOnly) return false;
            // a named entry is taken out; a file a pattern gives goes into "exclude"
            GrideBlock::BlockEntries^ a = nullptr;
            try { a = GrideBlock::Block::WithoutFile(FilePath, Held(), abs); } catch (Exception^) { }
            if (a != nullptr)
            {
                if (!a->Changed) return false;
                Apply(a);
                return true;
            }
            for each (ProjectFolder^ f in Folders)
                for (int i = 0; i < f->Entries->Count; i++)
                    if (PathUtil::SamePath(ToAbsolute(f->Entries[i]), abs))
                    {
                        f->Files->Remove(f->Entries[i]);
                        f->Entries->RemoveAt(i);
                        IsDirty = true;
                        FilesEdited = true;
                        return true;
                    }
            return false;
        }

        bool RenameFile(String^ oldAbs, String^ newAbs)
        {
            // a named entry follows the file; a file a pattern gives needs nothing written, only looking again
            GrideBlock::BlockEntries^ a = nullptr;
            try { a = GrideBlock::Block::Renamed(FilePath, Held(), oldAbs, newAbs); } catch (Exception^) { }
            if (a != nullptr)
            {
                if (a->Changed) { Apply(a); return true; }
                return ResolveFiles();
            }
            for each (ProjectFolder^ f in Folders)
                for (int i = 0; i < f->Entries->Count; i++)
                    if (PathUtil::SamePath(ToAbsolute(f->Entries[i]), oldAbs))
                    {
                        int at = f->Files->IndexOf(f->Entries[i]);
                        f->Entries[i] = ToRelative(newAbs);
                        if (at >= 0) f->Files[at] = f->Entries[i];
                        IsDirty = true;
                        FilesEdited = true;
                        return true;
                    }
            return false;
        }

    private:
        // the block's answer taken: the entries as they are to be written, the files they give, its line said
        void Apply(GrideBlock::BlockEntries^ answer)
        {
            for (int g = 0; g < answer->Groups->Count; g++) GetOrAddFolder(answer->Groups[g])->Entries = answer->Entries[g];
            Exclude = answer->Exclude;
            IsDirty = true;
            FilesEdited = true;
            ResolveFiles();
            if (!String::IsNullOrEmpty(answer->Note) && Said != nullptr) Said(Name + ": " + answer->Note);
        }
    public:

        String^ FolderOfFile(String^ abs)
        {
            for each (ProjectFolder^ f in Folders)
                for each (String^ rel in f->Files)
                    if (PathUtil::SamePath(ToAbsolute(rel), abs)) return f->Name;
            return nullptr;
        }

        bool SupportsTarget(Target t)
        {
            return Targets->Count == 0 || Targets->Contains(t);
        }

        // the project's own configuration, or nullptr where it stores none
        BuildConfiguration^ FindConfiguration(String^ config, Target t)
        {
            String^ key = ConfigName::Make(config, t);
            for each (BuildConfiguration^ c in Configurations)
                if (String::Compare(c->Key, key, true) == 0) return c;
            return nullptr;
        }

        // **The configuration in force: the project's own, else the defaults, made and not kept** (2026-12-16, the
        // audit's I1). This created the default one, added it and marked the project changed - from a build, a run,
        // a debug session and Properties - so the next save wrote an entry nobody had set, and that entry hid
        // Grey's configuration from the build. An entry is added only where the user edits one (Properties).
        //
        // **Its folders are the ones the block builds in** (the approval review of WP1.3, F1). The block lays Black's
        // entry over Grey's "buildConfigurations" (compile 1.15), so where Grey names an output folder and Black's
        // entry does not, the program is built there - and Run, Debug, Map File, Preprocess File and the Disassembly
        // pane, which all ask here, looked in out\<Config>\<Target>: "build it first", or an older program run. What is
        // handed out is a copy with the plan's two folders, so Black's own planner builds in them too. The stored
        // entry is not touched: the Properties dialog shows and writes Black's own form.
        BuildConfiguration^ ConfigurationFor(String^ config, Target t)
        {
            BuildConfiguration^ own = FindConfiguration(config, t);
            BuildConfiguration^ c = own != nullptr ? own->Clone() : gcnew BuildConfiguration(config, t);
            PlaceByBlock(c);
            return c;
        }

    private:
        // The output and object folders of a configuration as the block plans them, asked once for a .pro as it is on
        // disk (its time is in the key). Nothing where the block does not read the project - a CCS 7.4 or Visual Studio
        // project, a lone file's, compile.dll missing - or plans nothing for the target: Black's own folders stand.
        void PlaceByBlock(BuildConfiguration^ c)
        {
            if (IsImported || String::IsNullOrEmpty(FilePath)) return;
            try
            {
                if (!String::IsNullOrEmpty(GrideBlock::Block::Problem) || !File::Exists(FilePath)) return;
                String^ key = c->Key + "|" + File::GetLastWriteTimeUtc(FilePath).Ticks.ToString();
                array<String^>^ where = nullptr;
                System::Threading::Monitor::Enter(placed);
                try { if (!placed->TryGetValue(key, where)) where = nullptr; }
                finally { System::Threading::Monitor::Exit(placed); }
                if (where == nullptr)
                {
                    GrideBlock::BlockPlan^ plan = GrideBlock::Block::Plan(FilePath, c->Config, ArchOf(c->TargetKind), GrideBlock::BlockAction::Build,
                                                                          String::Empty, false, String::Empty, false, "Black");
                    where = gcnew array<String^>{ plan == nullptr || plan->OutputFolder == nullptr ? String::Empty : plan->OutputFolder,
                                                  plan == nullptr || plan->ObjectFolder == nullptr ? String::Empty : plan->ObjectFolder };
                    System::Threading::Monitor::Enter(placed);
                    try { if (placed->Count > 64) placed->Clear(); placed[key] = where; }
                    finally { System::Threading::Monitor::Exit(placed); }
                }
                if (where[0]->Length > 0) c->OutDir = where[0];
                if (where[1]->Length > 0) c->ObjDir = where[1];
            }
            catch (Exception^) { }
        }
        Dictionary<String^, array<String^>^>^ placed;   // "Debug|Windows|<the .pro's time>" -> output folder, object folder
    public:

        // ---- load / save --------------------------------------------------------
        static GrideProject^ Load(String^ path)
        {
            GrideProject^ p = LoadOne(path);
            // a .pjt's changes made in GRIDE are measured against the project as the .pjt alone says it
            if (p->IsCcs3) p->CcsBase = LoadOne(path);
            return p;
        }

    private:
        static GrideProject^ LoadOne(String^ path)
        {
            // a CCS 3.x project (.pjt) is read by the block as the .pro it means, and is opened read-only
            List<String^>^ ccs3 = nullptr;
            JsonValue^ j;
            if (PathUtil::HasExtension(path, ".pjt"))
            {
                ccs3 = gcnew List<String^>();
                String^ text = GrideBlock::Block::ProjectText(path, ccs3);
                if (text == nullptr) throw gcnew IOException("a CCS 3.x project is read by compile.dll, which cannot be used: " + GrideBlock::Block::Problem);
                j = JsonParser::Parse(text);
            }
            else j = JsonParser::ParseFile(path);
            GrideProject^ p = gcnew GrideProject();
            p->FilePath = Path::GetFullPath(path);
            p->raw = j;
            p->Name = j->GetString("name", Path::GetFileNameWithoutExtension(path));
            p->Template = j->GetString("template", "Empty");

            for each (String^ t in j->GetStringList("targets")) p->Targets->Add(TargetInfo::Parse(t));
            // the one format's "arch" is the platform built for (White's Target menu)
            String^ arch = j->GetString("arch", String::Empty);
            if (!String::IsNullOrWhiteSpace(arch) && !p->Targets->Contains(TargetOfArch(arch))) p->Targets->Insert(0, TargetOfArch(arch));

            // the folders: the one format's "groups" - a list of files, or { "files", "toolchain" } for a group
            // with its own compiler - else the "folders" GRIDEd wrote before it
            JsonValue^ groups = j->GetObject("groups");
            if (groups != nullptr)
                for each (String^ name in groups->KeyNames)
                {
                    ProjectFolder^ f = gcnew ProjectFolder(name);
                    JsonValue^ g = groups->Get(name);
                    if (g != nullptr && g->IsObject)
                    {
                        f->Entries = g->GetStringList("files");
                        String^ w = g->GetString("toolchain", String::Empty);
                        if (!String::IsNullOrWhiteSpace(w) && String::Compare(w, "auto", true) != 0) p->FolderToolchains[name] = w;
                    }
                    else f->Entries = groups->GetStringList(name);
                    p->Folders->Add(f);
                }
            JsonValue^ folders = groups == nullptr ? j->GetObject("folders") : nullptr;
            if (folders != nullptr)
                for each (String^ name in folders->KeyNames)
                {
                    ProjectFolder^ f = gcnew ProjectFolder(name);
                    f->Entries = folders->GetStringList(name);
                    p->Folders->Add(f);
                }
            // what the entries give - the files - before anything below asks about them (3.4)
            p->Exclude = j->GetStringList("exclude");
            p->ResolveFiles();
            // the language a .pro of the one format does not say, from its files
            p->Lang = j->Has("language") ? LanguageInfo::Parse(j->GetString("language", "C90")) : LanguageOfFiles(p->Folders);
            p->Includes = j->GetStringList("include");
            p->Libraries = j->GetStringList("libraries");
            JsonValue^ named = j->GetObject("paths");
            if (named != nullptr) for each (String^ k in named->KeyNames) p->Paths[k] = named->GetString(k, String::Empty);
            p->ReadWorkspaceKeys(j);

            // an entry the Properties dialog of Setup 1.10.36 and before wrote unasked is not the project's: it is dropped,
            // and the next save takes it out of the file (BuildConfiguration::IsUnasked)
            JsonValue^ cfgs = j->GetObject("configurations");
            if (cfgs != nullptr)
                for each (String^ key in cfgs->KeyNames)
                    if (!BuildConfiguration::IsUnasked(key, cfgs->Get(key), p->ProjectDir))
                        p->Configurations->Add(BuildConfiguration::FromJson(key, cfgs->Get(key)));

            p->DependsOn = j->GetStringList("dependsOn");
            p->ExcludedFiles = j->GetStringList("excludeFromBuild");
            p->Toolchain = j->GetString("toolchain", "auto");
            // "structAlignment": a value that is none of 1 2 4 8 16 builds as 8 here and stays in the file as written
            int aligned = StructAlignmentOf(j->Get("structAlignment"));
            p->StructAlignment = aligned;
            p->structAlignmentUnread = aligned == 0;
            if (aligned == 0) p->structAlignmentWritten = JsonWriter::Write(j->Get("structAlignment"))->Trim();
            p->EmulateOnly = j->GetBool("emulateOnly", false);
            if (j->Has("programArgs")) p->ProgramArgs = j->GetStringList("programArgs");
            // "build": the program's name, the groups it is built from and its arguments
            JsonValue^ build = j->GetObject("build");
            if (build != nullptr)
            {
                p->TargetName = build->GetString("target", String::Empty);
                if (build->Has("groups")) p->BuildGroups = build->GetStringList("groups");
                if (build->Has("args")) p->ProgramArgs = build->GetStringList("args");
            }
            // White's rule for a .pro of the one format with no "build" at all: its Sources group is the program
            else if (groups != nullptr && !j->Has("build") && p->FindFolder("Sources") != nullptr)
            {
                p->BuildGroups = gcnew List<String^>();
                p->BuildGroups->Add(p->FindFolder("Sources")->Name);
            }
            p->Options->FromJson(j->GetObject("options"));
            if (ccs3 != nullptr)
            {
                p->Kind = "ccs3"; p->IsReadOnly = true; p->Ccs3Notes = ccs3;
                // its per-configuration exclusions, and its own libraries as every configuration's: the Libraries field edits
                // what a configuration links (CcsEdits.h), as a CCS 7.4 project's
                for each (BuildConfiguration^ c in p->Configurations)
                {
                    JsonValue^ e = cfgs == nullptr ? nullptr : cfgs->GetObject(c->Key);
                    if (e != nullptr && e->Has("excludeFromBuild")) p->ExcludedByConfig[c->Config] = e->GetStringList("excludeFromBuild");
                    c->Libs->InsertRange(0, p->Libraries);
                }
                p->Libraries->Clear();
            }
            JsonValue^ ft = j->GetObject("folderToolchains");
            if (ft != nullptr)
                for each (String^ name in ft->KeyNames)
                {
                    String^ w = ft->GetString(name, String::Empty);
                    if (!String::IsNullOrWhiteSpace(w)) p->FolderToolchains[name] = w;
                }
            p->IsDirty = false;
            p->FilesEdited = false;
            return p;
        }

        // the four keys of 4.2 as the .pro has them; an entry of "references" may be the bare path
        void ReadWorkspaceKeys(JsonValue^ j)
        {
            String^ kind = j->GetString("kind", String::Empty)->Trim();
            ProjectKind = String::Compare(kind, "program", true) == 0 ? "program" : String::Compare(kind, "library", true) == 0 ? "library" : kind;
            References->Clear();
            JsonValue^ refs = j->Get("references");
            if (refs != nullptr && refs->IsArray)
                for (int i = 0; i < refs->Count; i++)
                {
                    JsonValue^ e = refs->At(i);
                    String^ path = e->IsObject ? e->GetString("project", String::Empty) : e->AsString();
                    bool link = !e->IsObject || !e->Has("link") || e->Get("link")->Kind != JsonKind::Bool || e->GetBool("link", true);
                    if (!String::IsNullOrWhiteSpace(path)) References->Add(gcnew ProjectReference(path->Trim(), link));
                }
            ExportsSaid = j->Has("exports");
            JsonValue^ exports = j->GetObject("exports");
            ExportIncludes = exports == nullptr ? gcnew List<String^>() : exports->GetStringList("include");
            Prebuilt->Clear();
            JsonValue^ pre = j->Get("prebuilt");
            if (pre != nullptr && pre->IsArray)
                for (int i = 0; i < pre->Count; i++)
                    if (pre->At(i)->IsObject) Prebuilt->Add(PrebuiltLibrary::FromJson(pre->At(i)));
            for each (String^ k in WorkspaceKeys()) loadedKeys[k] = WorkspaceKeyText(k);
        }

        static array<String^>^ WorkspaceKeys() { return gcnew array<String^>{ "kind", "references", "exports", "prebuilt" }; }

        // a key of 4.2 as this model would write it, null for none - to tell whether it changed since it was read
        String^ WorkspaceKeyText(String^ key)
        {
            JsonValue^ v = WorkspaceKeyValue(key);
            return v == nullptr ? nullptr : JsonWriter::Write(v);
        }

        JsonValue^ WorkspaceKeyValue(String^ key)
        {
            if (key == "kind") return String::IsNullOrWhiteSpace(ProjectKind) ? nullptr : JsonValue::FromString(ProjectKind);
            if (key == "references")
            {
                if (References->Count == 0) return nullptr;
                JsonValue^ a = JsonValue::MakeArray();
                for each (ProjectReference^ r in References)
                {
                    JsonValue^ e = JsonValue::MakeObject();
                    e->SetString("project", r->Path->Replace(L'\\', L'/'));
                    if (!r->Link) e->SetBool("link", false);
                    a->Add(e);
                }
                return a;
            }
            if (key == "exports")
            {
                if (!ExportsSaid) return nullptr;
                JsonValue^ e = JsonValue::MakeObject();
                e->SetList("include", ExportIncludes);
                return e;
            }
            if (Prebuilt->Count == 0) return nullptr;
            JsonValue^ a = JsonValue::MakeArray();
            for each (PrebuiltLibrary^ b in Prebuilt) a->Add(b->ToJson());
            return a;
        }

    public:
        JsonValue^ ToJson()
        {
            // start from the file we loaded so unknown keys survive a save (White's "indent", "tabs", "open")
            JsonValue^ j = raw != nullptr ? raw : JsonValue::MakeObject();
            bool saidLanguage = j->Has("language");
            // GRIDEd's own spellings before the one format, said in its words below
            for each (String^ k in gcnew array<String^> { "gride", "type", "folders", "folderToolchains", "programArgs" }) j->Remove(k);

            // ---- the one format: White's keys, in White's order
            j->SetString("name", Name);
            j->SetString("toolchain", String::IsNullOrWhiteSpace(Toolchain) ? "auto" : Toolchain);
            if (Targets->Count > 0) j->SetString("arch", ArchOf(Targets[0]));
            JsonValue^ groups = JsonValue::MakeObject();
            for each (ProjectFolder^ f in Folders)
            {
                String^ w;
                if (FolderToolchains->TryGetValue(f->Name, w) && !String::IsNullOrWhiteSpace(w))
                {
                    JsonValue^ g = JsonValue::MakeObject();
                    g->SetList("files", f->Entries);
                    g->SetString("toolchain", w);
                    groups->SetValue(f->Name, g);
                }
                else groups->SetList(f->Name, f->Entries);
            }
            j->SetValue("groups", groups);
            if (Exclude->Count > 0) j->SetList("exclude", Exclude); else j->Remove("exclude");
            if (Includes->Count > 0) j->SetList("include", Includes); else j->Remove("include");
            if (Libraries->Count > 0) j->SetList("libraries", Libraries); else j->Remove("libraries");
            if (EmulateOnly) j->SetBool("emulateOnly", true);
            else j->Remove("emulateOnly");
            // the default, 8, is no key ("default" read is never written back); a value Black could not read stays as written
            if (StructAlignment != DefaultStructAlignment) j->SetNumber("structAlignment", StructAlignment);
            else if (!structAlignmentUnread) j->Remove("structAlignment");
            if (!Options->Empty) j->SetValue("options", Options->ToJson());
            else j->Remove("options");
            JsonValue^ build = JsonValue::MakeObject();
            build->SetString("target", ProgramName());
            List<String^>^ built = BuildGroups;
            if (built == nullptr) { built = gcnew List<String^>(); for each (ProjectFolder^ f in Folders) built->Add(f->Name); }
            build->SetList("groups", built);
            if (ProgramArgs->Count > 0) build->SetList("args", ProgramArgs);
            j->SetValue("build", build);

            // ---- GRIDEd's own, which the one format has no word for; each written only when it says something
            if (saidLanguage || Lang != LanguageOfFiles(Folders)) j->SetString("language", LanguageInfo::Name(Lang));
            if (!String::IsNullOrEmpty(Template) && Template != "Empty") j->SetString("template", Template); else j->Remove("template");
            if (Targets->Count > 1)
            {
                List<String^>^ t = gcnew List<String^>();
                for each (Target x in Targets) t->Add(TargetInfo::Name(x));
                j->SetList("targets", t);
            }
            else j->Remove("targets");
            if (Configurations->Count > 0)
            {
                JsonValue^ cfgs = JsonValue::MakeObject();
                for each (BuildConfiguration^ c in Configurations) cfgs->SetValue(c->Key, c->ToJson());
                j->SetValue("configurations", cfgs);
            }
            else j->Remove("configurations");
            if (ExcludedFiles->Count > 0) j->SetList("excludeFromBuild", ExcludedFiles); else j->Remove("excludeFromBuild");
            if (DependsOn->Count > 0) j->SetList("dependsOn", DependsOn); else j->Remove("dependsOn");
            // the workspace design's four keys: a key not changed since it was read is left as the file has it (a bare
            // path in "references", the key's own spelling, keys of it Black does not know), one changed is written
            for each (String^ k in WorkspaceKeys())
            {
                String^ now = WorkspaceKeyText(k), ^was;
                if (j == raw && loadedKeys->TryGetValue(k, was) && String::Equals(now, was)) continue;
                JsonValue^ v = WorkspaceKeyValue(k);
                if (v == nullptr) j->Remove(k); else j->SetValue(k, v);
            }
            return j;
        }

        // ---- the one format's words for what GRIDEd holds otherwise
        // "arch", as toolchain.json names the four targets
        static String^ ArchOf(Target t)
        {
            switch (t)
            {
            case Target::Linux:  return "x86_64-linux";
            case Target::MacOS:  return "arm64-darwin";
            case Target::C6747:  return "tms6747";
            default:             return "x86_64-windows";
            }
        }
        static Target TargetOfArch(String^ arch)
        {
            String^ a = arch->Trim()->ToLowerInvariant();
            if (a->EndsWith("-linux")) return Target::Linux;
            if (a->EndsWith("-darwin")) return Target::MacOS;
            if (a->Contains("6747") || a->StartsWith("tms")) return Target::C6747;
            if (a->EndsWith("-windows")) return Target::Windows;
            return TargetInfo::Parse(arch);
        }
        // the language of a project that does not say one: C++ when a file is C++, else Shalimar when one is, else C

        // **One rule for "a C++ project"** (compile 1.14, the review of 2026-12-14): the block's - a C++ source by
        // toolchain.json, or a .hpp .hh .hxx .h++ header - and, where compile.dll cannot be used, the same list here
        static bool MakesCpp(System::Collections::Generic::IEnumerable<String^>^ files)
        {
            if (files == nullptr) return false;
            if (String::IsNullOrEmpty(GrideBlock::Block::Problem)) return GrideBlock::Block::CppFileOf(files) != nullptr;
            for each (String^ f in files)
            {
                String^ e = Path::GetExtension(f)->ToLowerInvariant();
                if (e == ".cpp" || e == ".cc" || e == ".cxx" || e == ".c++" || e == ".hpp" || e == ".hh" || e == ".hxx" || e == ".h++") return true;
            }
            return false;
        }

        static Language LanguageOfFiles(List<ProjectFolder^>^ folders)
        {
            bool shalimar = false;
            List<String^>^ all = gcnew List<String^>();
            for each (ProjectFolder^ f in folders)
                for each (String^ rel in f->Files)
                {
                    all->Add(rel);
                    if (Path::GetExtension(rel)->ToLowerInvariant() == ".shl") shalimar = true;
                }
            if (MakesCpp(all)) return Language::Cpp11;
            return shalimar ? Language::Shalimar : Language::C90;
        }

        // the first file of the folders that makes the project C++, by the rule above; nullptr in a C project - the
        // file a build names where c90 selected gives way to cpp11 (compile 1.21)
        static String^ CppFileOf(List<ProjectFolder^>^ folders)
        {
            if (folders == nullptr) return nullptr;
            for each (ProjectFolder^ f in folders)
                for each (String^ rel in f->Files)
                {
                    List<String^>^ one = gcnew List<String^>();
                    one->Add(rel);
                    if (MakesCpp(one)) return rel;
                }
            return nullptr;
        }

        void Save()
        {
            if (IsReadOnly) return;
            // A list of names is written as patterns when the names are every file of their kind in their folder:
            // nothing is lost by it at that moment, and the list no longer goes stale (3.4). Output says so. Only on a
            // save that writes a change of the file list (2026-12-16, the audit's I18): Properties' OK turned
            // ["main.c", "vectors.asm"] into ["*.c", "*.asm"] on a save the user did not connect with the files.
            if (!IsImported && FilesEdited)
            {
                GrideBlock::BlockEntries^ a = nullptr;
                try { a = GrideBlock::Block::AsPatterns(FilePath, Held()); } catch (Exception^) { }
                if (a != nullptr && a->Changed) Apply(a);
            }
            JsonValue^ j = ToJson();
            JsonWriter::WriteFile(FilePath, j);
            raw = j;
            for each (String^ k in WorkspaceKeys()) loadedKeys[k] = WorkspaceKeyText(k);
            IsDirty = false;
            FilesEdited = false;
        }

        // Creates the folder skeleton + .pro for File > New > Project
        static GrideProject^ CreateNew(String^ parentDir, String^ name, Language lang, String^ templ, List<Target>^ targets)
        {
            // the project's folder alone: its groups and sub-folders are the layout New Project asked for, which
            // ProjectTemplates::Populate makes (src\ and inc\, or every file beside the .pro)
            String^ dir = Path::Combine(parentDir, name);
            PathUtil::EnsureDirectory(dir);

            GrideProject^ p = gcnew GrideProject();
            p->FilePath = Path::Combine(dir, name + ".pro");
            p->Name = name;
            p->Lang = lang;
            p->Template = templ;
            // New Project's "Static Library" is a library by its "kind" too (1.10.47), which the block reads first
            if (templ == "Static Library") p->ProjectKind = "library";
            p->Targets->AddRange(targets);
            // no configuration is stored for it: the defaults are what a project without one has (2026-12-16)
            return p;
        }

    private:
        JsonValue^ raw;
        Dictionary<String^, String^>^ loadedKeys;   // each key of 4.2 as it was read (or last saved), null for none
        int structAlignment;
        bool structAlignmentUnread;                 // the .pro's "structAlignment" is none of the values: left as it is
        String^ structAlignmentWritten;             // and how the .pro writes it, for the plan error (StructAlignmentProblem)
    };
}}
