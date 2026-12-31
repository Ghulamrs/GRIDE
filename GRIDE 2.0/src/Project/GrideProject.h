#pragma once
// ============================================================================
//  GRIDE 2.0 - Project system (Phase 4)
//  A project is one JSON ".pro" file. Paths inside it are relative to the
//  folder that holds the .pro file.
//
//  **One .pro format for the three outlooks** (2026-10-20): White's
//  - "groups" (each a list of files, or { files, toolchain }),
//  "include", "libraries", "arch", "build" { target, groups, args } - with the
//  keys only GRIDE 2.0 has beside them (language, buildConfigurations,
//  activeConfiguration), which White and GRIDEd leave alone. GRIDEd's
//  "configurations" (an object, "Debug|Windows": {...}) is theirs, kept as read. Read with Json.h, which
//  takes White's // comments. A .pro of GRIDE 2.0's own form before it
//  (formatVersion, sourceFiles) is read as it was and saved in the one
//  format; one standing for a Visual Studio project keeps that form.
// ============================================================================
#include "../Settings/IdeSettings.h"
#include "../Common/Json.h"
#include "../Import/CcsReading.h"
#include "../Import/VsSolution.h"
#include "../../../common/compile/clr/Block.h"      // the bridge to compile.dll: a project's files by pattern

namespace Gride
{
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

    [DataContract(Name = "configuration", Namespace = "")]
    public ref class BuildConfiguration
    {
    public:
        literal String^ DefaultOutputDir = "out\\$(Config)\\$(TargetFolder)";
        literal String^ DefaultObjectDir = "obj\\$(Config)\\$(TargetFolder)";
        literal String^ FormerOutputDir = "build\\$(Target)\\$(Config)";
        [DataMember(Name = "name", Order = 0)]      property String^ Name;
        [DataMember(Name = "defines", Order = 1)]   property List<String^>^ Defines;
        [DataMember(Name = "flags", Order = 2)]     property String^ Flags;
        [DataMember(Name = "linkFlags", Order = 3)] property String^ LinkFlags;
        [DataMember(Name = "outputDir", Order = 4)] property String^ OutputDir;   // may use $(Target) $(Config) $(Name)
        [DataMember(Name = "asmFlags", Order = 5)]  property String^ AsmFlags;    // {asmflags}

        // ---- what a project read from another IDE carries per configuration (a CCS project's; not saved)
        property List<String^>^ IncludePathsHere;      // after the project's include folders
        property List<String^>^ LibrariesHere;         // after the project's libraries
        property List<String^>^ LibraryDirs;           // the linker's search paths ($(LibDirFlags))
        property List<String^>^ ExcludedFiles;         // full paths this configuration does not build
        property List<String^>^ LinkerCommandFiles;    // the configuration's own; nullptr: the project's .cmd files
        property Dictionary<String^, String^>^ ConfigFlagsByRole;   // a compiler role's configuration flags instead of the toolchain's (cCompiler, cppCompiler); nullptr: the toolchain's
        property String^ Optimise;                     // $(Optimise): a Visual Studio configuration's -O word (O0 .. O3); nullptr: by the configuration's kind
        property VsProjectConfig^ VsConfig;            // the Visual Studio configuration it is built from (its ClCompile settings go to cl), or nullptr

        BuildConfiguration() { Normalize(); }
        BuildConfiguration(String^ name) { Normalize(); Name = name; }

        bool Excludes(String^ full)
        {
            if (ExcludedFiles == nullptr) return false;
            for each (String^ e in ExcludedFiles)
            {
                if (PathUtil::SamePath(e, full)) return true;
                // a folder excluded - CCS excludes "tests" from Release alone - takes every file under it: the entry
                // never equalled a file of the folder, and Release compiled them (the review of 2026-12-02)
                if (String::IsNullOrEmpty(e) || String::IsNullOrEmpty(full)) continue;
                String^ dir = e->Replace(L'/', Path::DirectorySeparatorChar)->TrimEnd(Path::DirectorySeparatorChar) + Path::DirectorySeparatorChar;
                String^ file = full->Replace(L'/', Path::DirectorySeparatorChar);
                if (file->Length > dir->Length && file->StartsWith(dir, StringComparison::OrdinalIgnoreCase)) return true;
            }
            return false;
        }

        void Normalize()
        {
            if (String::IsNullOrWhiteSpace(Name)) Name = "Debug";
            if (Defines == nullptr) Defines = gcnew List<String^>();
            if (Flags == nullptr) Flags = String::Empty;
            if (LinkFlags == nullptr) LinkFlags = String::Empty;
            if (AsmFlags == nullptr) AsmFlags = String::Empty;
            // One rule for the three outlooks since 2026-11-13 (the design's D3): the program in
            // out\<Config>\<TargetFolder>, the objects in obj\<Config>\<TargetFolder>. The folder Grey gave every
            // configuration before, build\<Target>\<Config>, was never a project's own choice, and reads as the rule.
            if (String::IsNullOrWhiteSpace(OutputDir) || String::Equals(OutputDir, FormerOutputDir, StringComparison::OrdinalIgnoreCase)) OutputDir = DefaultOutputDir;
            if (IncludePathsHere == nullptr) IncludePathsHere = gcnew List<String^>();
            if (LibrariesHere == nullptr) LibrariesHere = gcnew List<String^>();
            if (LibraryDirs == nullptr) LibraryDirs = gcnew List<String^>();
            if (ExcludedFiles == nullptr) ExcludedFiles = gcnew List<String^>();
        }
    };

    // Read-only information shown for imported CCS projects (not serialized).
    public ref class CcsConfiguration
    {
    public:
        property String^ Name;
        property List<String^>^ Options;
        CcsConfiguration() { Options = gcnew List<String^>(); }
    };

    // what a project read from Visual Studio carries (R08; not saved)
    public ref class VsInfo
    {
    public:
        VsInfo()
        {
            SolutionPath = String::Empty; SolutionFolder = String::Empty; Version = String::Empty; Label = String::Empty; Toolset = String::Empty; Guid = String::Empty;
            Configurations = gcnew List<String^>(); MappedConfigs = gcnew Dictionary<String^, String^>(); ReportLines = gcnew List<String^>();
            FolderOf = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase); Reading = nullptr; StateFile = String::Empty;
        }
        property String^ SolutionPath;           // the .sln it was read with, or ""
        property String^ SolutionFolder;         // the solution folder it sits in ("Libs/Inner"), or ""
        property String^ Version;                // "Visual Studio 2022, ToolsVersion Current, toolset v143"
        property String^ Label;                  // "Visual Studio 2022 v143"
        property String^ Toolset;
        property String^ Guid;
        property List<String^>^ Configurations;  // the file's own: Debug|x64 ...
        property Dictionary<String^, String^>^ MappedConfigs;   // GRIDE's Debug / Release -> the file's configuration built from
        property List<String^>^ ReportLines;     // what was read and what is not mapped, for the Output pane
        property Dictionary<String^, String^>^ FolderOf;        // a file as SourceFiles has it -> the folder the tree shows it in (its filter)
        property String^ StateFile;              // the .pro naming it, which keeps GRIDE's state for it (R12), or "": the settings keep it
        property VsProject^ Reading;             // the reading behind it, for the mapping dialog
    };

    [DataContract(Name = "project", Namespace = "")]
    public ref class GrideProject
    {
    public:
        literal int CurrentFormatVersion = 2;

        [DataMember(Name = "formatVersion", Order = 0)]       property int FormatVersion;
        [DataMember(Name = "name", Order = 1)]                property String^ Name;
        [DataMember(Name = "language", Order = 2)]            property String^ Language;
        [DataMember(Name = "target", Order = 3)]              property String^ Target;
        [DataMember(Name = "outputName", Order = 4)]          property String^ OutputName;
        [DataMember(Name = "sourceFiles", Order = 5)]         property List<String^>^ SourceFiles;
        [DataMember(Name = "includePaths", Order = 6)]        property List<String^>^ IncludePaths;
        [DataMember(Name = "libraries", Order = 7)]           property List<String^>^ Libraries;
        [DataMember(Name = "activeConfiguration", Order = 8)] property String^ ActiveConfiguration;
        [DataMember(Name = "configurations", Order = 9)]      property List<BuildConfiguration^>^ Configurations;
        // the toolchain word: auto (each file's own compiler), c90 / cc1, cpp11 / cxx1, shalimar / shc
        [DataMember(Name = "toolchain", Order = 10)]          property String^ Toolchain;
        // emulateOnly: a C6747 build stops at the assembly, which vm6747 runs - no asm6x, no lnk6x, no .out (written only when true)
        [DataMember(Name = "emulateOnly", Order = 11, EmitDefaultValue = false)] property bool EmulateOnly;
        // the program's arguments for a run, each one whole (written only when there are some)
        [DataMember(Name = "programArgs", Order = 12, EmitDefaultValue = false)] property List<String^>^ ProgramArgs;

        // the Compiler Options of the project, as White's .pro has them ("options": { "debug": {...}, "release": {...} },
        // the differences from the defaults only; written only when there are some)
        [DataMember(Name = "options", Order = 13, EmitDefaultValue = false)] property Dictionary<String^, Dictionary<String^, String^>^>^ Options;
        // a Visual Studio solution or project the .pro stands for (R12, written only when there is one): the project
        // is read from it, read-only, and the .pro keeps GRIDE's state for it - the compiler, the configuration,
        // the program's arguments (GRIDEd's .grws entry of kind vs, in GRIDE 2.0's one-project form)
        [DataMember(Name = "visualStudio", Order = 14, EmitDefaultValue = false)] property String^ VisualStudio;

        // **Struct member alignment** (2026-12-30, Visual Studio's C/C++ > Code Generation > Struct Member Alignment): the
        // .pro's "structAlignment" - 1, 2, 4, 8 or 16 bytes, which c90 and cpp11 take as -Zp<n>. 8 is the default: a .pro
        // without the key (or with "default") means 8, and 8 is written as no key. Project-wide; not a member of GRIDE 2.0's
        // own form. Setting it forgets a value the file had that is none of these (kept as written until then, for the block)
        literal int DefaultStructAlignment = 8;
        property int StructAlignment
        {
            int get() { return structAlignment == 0 ? DefaultStructAlignment : structAlignment; }
            void set(int n) { structAlignment = IsStructAlignment(n) ? n : DefaultStructAlignment; structAlignmentUnread = false; structAlignmentWritten = nullptr; }
        }
        static bool IsStructAlignment(int n) { return n == 1 || n == 2 || n == 4 || n == 8 || n == 16; }
        // a .pro's "structAlignment" that is none of the values, as compile.dll refuses it (2026-12-31, the alignment study's
        // questions 1 and 2): its plan error in its words, so Grey's own planner builds nothing where the block would not;
        // nullptr for a readable value, and for a Visual Studio or CCS project, which has no such key
        String^ StructAlignmentProblem()
        {
            if (!structAlignmentUnread || IsVs || IsCcs) return nullptr;
            return String::Concat(Path::GetFileName(FilePath), "'s \"structAlignment\" is ", structAlignmentWritten == nullptr ? "?" : structAlignmentWritten,
                                  ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)");
        }
        // the key's value as the .pro has it: a number 1 2 4 8 16, "default" = 8; 0 for anything else - a number written as a
        // string ("4") too, as compile.dll reads it (2026-12-31; it was 4 here, and the block refused to plan)
        static int StructAlignmentOf(JsonValue^ v)
        {
            if (v == nullptr || v->Kind == JsonKind::Null) return DefaultStructAlignment;
            if (v->Kind == JsonKind::String && String::Equals(v->AsString()->Trim(), "default", StringComparison::OrdinalIgnoreCase)) return DefaultStructAlignment;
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
                if (String::Equals(v, n == 1 ? gcnew String("1Byte") : String::Concat(n.ToString(), "Bytes"), StringComparison::OrdinalIgnoreCase)) return n;
            return DefaultStructAlignment;
        }
        // the alignment a configuration's c90 and cpp11 compiles take: a Visual Studio project's from the configuration of its
        // own it is built from (its ClCompile StructMemberAlignment), a CCS project's the default, a .pro's its own
        int StructAlignmentFor(BuildConfiguration^ b)
        {
            if (IsCcs) return DefaultStructAlignment;
            if (!IsVs) return StructAlignment;
            String^ value;
            return b != nullptr && b->VsConfig != nullptr && b->VsConfig->ClSettings->TryGetValue("StructMemberAlignment", value) ? StructAlignmentOfVs(value) : DefaultStructAlignment;
        }
        // the C6747's loads are aligned only: 1, 2 and 4 are refused there (compile.dll's plan error, in its words)
        static String^ StructAlignmentRefusal(int n, TargetKind t)
        {
            if (t != TargetKind::TMS6747 || n == 8 || n == 16 || !IsStructAlignment(n)) return nullptr;
            return String::Concat("structAlignment ", n.ToString(), " is not supported for the C6747: its loads are aligned only");
        }

        List<String^>^ Arguments() { return ProgramArgs == nullptr ? gcnew List<String^>() : ProgramArgs; }
        CompilerOptionStore^ OptionStore() { return CompilerOptionStore::FromData(Options); }
        void SetOptionStore(CompilerOptionStore^ store) { Options = store == nullptr ? nullptr : store->ToData(); }

        // ---- the one format's groups (runtime state, written by Save in that format): the groups in order, each
        // file's group as SourceFiles names the file, a group's own compiler word, and the groups the program is
        // built from ("build" "groups"; nullptr: every one)
        property List<String^>^ Groups;
        property Dictionary<String^, String^>^ GroupOf;
        property Dictionary<String^, String^>^ GroupToolchains;
        property List<String^>^ BuildGroups;
        property bool HasGroups { bool get() { return Groups != nullptr && Groups->Count > 0; } }

        // ---- files by pattern (the design's 3.4, step 5b; runtime state, written by Save)
        // **A group's entries are what the .pro says, SourceFiles and GroupOf what that gives**: an entry is a name
        // or a pattern - "backend/*.cpp" - and the block, compile.dll, works out the files; Grey expands no pattern
        // itself. Everything that shows or builds the project reads SourceFiles. Only the load, the save and
        // AddFile, RemoveFile and RenameFile touch the entries. A project read from CCS or Visual Studio has none.
        property Dictionary<String^, List<String^>^>^ GroupEntries;
        // the .pro's "exclude": files in no group, whatever a pattern says - what Remove writes for a file a pattern gives
        property List<String^>^ Exclude;
        // one line for Output when a change of the project's files wrote something worth saying; the main window sets it
        static Action<String^>^ Said;
        property bool ByPattern { bool get() { return !IsImported && String::IsNullOrWhiteSpace(VisualStudio) && !String::IsNullOrEmpty(FilePath); } }

        // The groups a project needs before an entry can be written into one: a project read without groups, or just
        // made, gets the groups a save would give its files, each file under its name.
        void EnsureGroups()
        {
            bool fresh = GroupEntries == nullptr;
            if (Groups == nullptr) Groups = gcnew List<String^>();
            if (GroupOf == nullptr) GroupOf = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            if (GroupToolchains == nullptr) GroupToolchains = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            if (GroupEntries == nullptr) GroupEntries = gcnew Dictionary<String^, List<String^>^>(StringComparer::OrdinalIgnoreCase);
            if (Exclude == nullptr) Exclude = gcnew List<String^>();
            if (!fresh || SourceFiles == nullptr) return;
            for each (String^ rel in SourceFiles)
            {
                String^ g;
                if (!GroupOf->TryGetValue(rel, g)) { g = GroupForNew(rel); GroupOf[rel] = g; }
                if (!Groups->Contains(g)) Groups->Add(g);
                if (!GroupEntries->ContainsKey(g)) GroupEntries[g] = gcnew List<String^>();
                GroupEntries[g]->Add(rel->Replace(L'\\', L'/'));
            }
        }

        // the groups and "exclude" as this model holds them, which may be ahead of the .pro on disk
        GrideBlock::BlockEntries^ Held()
        {
            GrideBlock::BlockEntries^ h = gcnew GrideBlock::BlockEntries();
            if (Groups != nullptr)
                for each (String^ g in Groups)
                {
                    List<String^>^ entries;
                    h->Add(g, GroupEntries != nullptr && GroupEntries->TryGetValue(g, entries) ? gcnew List<String^>(entries) : gcnew List<String^>());
                }
            if (Exclude != nullptr) h->Exclude->AddRange(Exclude);
            return h;
        }

        // SourceFiles and GroupOf from the entries, asked of the block: when the project is read, after each change of
        // its entries, and when the window comes forward - a file another program put in the folder is then in the
        // project without the .pro being touched. True when the files are no longer what they were.
        bool ResolveFiles()
        {
            if (!ByPattern || GroupEntries == nullptr || Groups == nullptr) return false;
            List<GrideBlock::BlockListed^>^ listed = nullptr;
            try { listed = GrideBlock::Block::Files(FilePath, Held()); } catch (Exception^) { }
            List<String^>^ files = gcnew List<String^>();
            Dictionary<String^, String^>^ groupOf = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            if (listed == nullptr)
            {
                // without the block the names stand, and a pattern gives nothing
                for each (String^ g in Groups)
                {
                    List<String^>^ entries;
                    if (!GroupEntries->TryGetValue(g, entries)) continue;
                    for each (String^ e in entries)
                        if (!String::IsNullOrWhiteSpace(e) && e->IndexOfAny(gcnew array<wchar_t>{ L'*', L'?' }) < 0 && !groupOf->ContainsKey(e)) { files->Add(e); groupOf[e] = g; }
                }
            }
            else
                for each (GrideBlock::BlockListed^ l in listed)
                    for each (String^ f in l->Files)
                        if (!groupOf->ContainsKey(f)) { files->Add(f); groupOf[f] = l->Group; }
            bool same = SourceFiles != nullptr && GroupOf != nullptr && files->Count == SourceFiles->Count;
            for (int i = 0; same && i < files->Count; i++)
            {
                String^ g;
                same = PathUtil::SamePath(ResolvePath(files[i]), ResolvePath(SourceFiles[i])) && GroupOf->TryGetValue(SourceFiles[i], g) &&
                       String::Equals(g, groupOf[files[i]], StringComparison::OrdinalIgnoreCase);
            }
            if (same) return false;
            SourceFiles = files;
            GroupOf = groupOf;
            return true;
        }

        String^ GroupOfFile(String^ rel)
        {
            String^ g;
            if (GroupOf != nullptr && GroupOf->TryGetValue(rel, g)) return g;
            return GroupForNew(rel);
        }

        // the compiler word in force for a file: its group's own, else the project's (White's group "toolchain")
        String^ ToolchainFor(String^ full)
        {
            int i = IndexOfFile(full);
            String^ g; String^ w;
            // a group's "auto" is no choice of its own: the project's word is its, as the block reads it (1.10.47 - the
            // toolbar's Compiler box writes the project's word, which a group's "toolchain": "auto" hid). One compiler to
            // a project (compile 1.24): a group's word for C or C++ gives way to the project's; a group naming the Shalimar
            // compiler keeps it, and a CCS 3.x project is compiled as CCS compiled it.
            if (i >= 0 && GroupOf != nullptr && GroupToolchains != nullptr && GroupOf->TryGetValue(SourceFiles[i], g) &&
                GroupToolchains->TryGetValue(g, w) && !String::IsNullOrWhiteSpace(w) && String::Compare(w->Trim(), "auto", true) != 0 &&
                (IsCcs3 || String::Equals(ToolWords::ToolOfWord(w), ToolIds::CompilerShalimar))) return w;
            return Toolchain;
        }

        // a file goes into the program when its group is one the build names (every group when it names none)
        bool IsBuilt(String^ rel)
        {
            String^ g;
            if (BuildGroups == nullptr || GroupOf == nullptr || !GroupOf->TryGetValue(rel, g)) return true;
            for each (String^ b in BuildGroups) if (String::Equals(b, g, StringComparison::OrdinalIgnoreCase)) return true;
            return false;
        }

        // ---- runtime-only state (not saved)
        property String^ FilePath;
        property bool IsReadOnly;                              // true for imported CCS 7.4 projects
        property List<CcsConfiguration^>^ CcsConfigurations;
        property CcsReading^ Ccs;                              // a CCS project's reading (read afresh at every open and build), or nullptr
        property List<String^>^ CcsReportLines;                // White's Messages lines about it, for the Output pane
        property bool IsCcs { bool get() { return Ccs != nullptr; } }
        property bool CAsCpp;                                  // the project itself says its .c files are C++ (CCS's --cpp_default)
        // "Treat .c as .cpp": a .c file of a C++ project is a C++ source where the project or Options (`option`) says so
        bool TakesCAsCpp(String^ path, bool option)
        {
            if (String::IsNullOrEmpty(path) || !String::Equals(Path::GetExtension(path), ".c", StringComparison::OrdinalIgnoreCase)) return false;
            // one compiler to a project (compile 1.12, the user's rule of 2026-12-10): a C++ file in it makes its .c files C++;
            // not a CCS project, which is compiled as CCS compiles it - its .c files C unless its --cpp_default says C++.
            // Since compile 1.21 (the user's decision of 2026-12-23) whatever is selected: a group or the project naming c90
            // no longer keeps them C, and cpp11 named takes every .c as C++, in a project of .c files alone too - it was
            // refused, "cpp11 compiles C++, not C". The compiler the user selects wins.
            if (!IsCcs && !IsCcs3 && SourceFiles != nullptr && MakesCpp(SourceFiles)) return true;
            String^ named = ToolWords::ToolOfWord(ToolchainFor(path));
            if (!IsCcs && !IsCcs3 && String::Equals(named, ToolIds::CompilerCpp11)) return true;
            if (!(CAsCpp || option) || LanguageValue != LanguageKind::Cpp11) return false;
            // a file its group, or the project, gives to c90 by name is C
            return !String::Equals(named, ToolIds::CompilerC90);
        }
        // the first of the project's files that makes it C++ (MakesCpp), else nullptr; not a CCS project's
        String^ CppFile()
        {
            if (IsCcs || IsCcs3 || SourceFiles == nullptr) return nullptr;
            for each (String^ f in SourceFiles)
            {
                List<String^>^ one = gcnew List<String^>();
                one->Add(f);
                if (MakesCpp(one)) return f;
            }
            return nullptr;
        }
        property VsInfo^ Vs;                                   // a Visual Studio project's reading and report (R08), or nullptr
        // the .pro's "paths": NAME -> value, which its lists use as $(NAME); kept in the file as it is, null when it has none
        property Dictionary<String^, String^>^ Paths;
        property bool IsVs { bool get() { return Vs != nullptr; } }
        property bool IsImported { bool get() { return IsCcs || IsVs; } }   // read from another IDE: its files never written, built, its state in the settings
        // a CCS 3.x project (.pjt): the block reads it as the .pro it means and plans its builds; its .pjt never written,
        // its sources edited here. What GRIDE does not honour of it, as the block said it; null for any other project.
        property List<String^>^ Ccs3Notes;
        property bool IsCcs3 { bool get() { return Ccs3Notes != nullptr; } }
        List<String^>^ ImportReportLines() { return IsVs ? Vs->ReportLines : CcsReportLines; }

        // **GRIDE's own changes to a CCS project** (2026-12-17, "Keep changes in workspace"): a CCS 7.4 / 5.5 or a CCS 3.x
        // project takes them - its include folders, defines, Compiler Options and the files built per configuration, and the
        // files it holds - kept in the file beside it (.gride\edits.json, CcsEditsStore), never in CCS's files, and laid over
        // what those say each time they are read. A Visual Studio project does not take them.
        property bool TakesCcsEdits { bool get() { return IsCcs || IsCcs3; } }
        property CcsEdits^ Edits;                              // the changes as they are laid over now, or nullptr
        // the .pro's "template" ("CCS 3.3 Library" for a CCS 3.x library, as the block reads it), "" for none
        property String^ Template;

        // **A library has no program** (2026-12-17): a CCS 7.4 configuration that builds a static library (CcsReading's
        // IsLibrary) is archived into this file, in the configuration's output folder; nullptr for any other
        CcsConfig^ CcsLibraryConfig(String^ config)
        {
            if (!IsCcs) return nullptr;
            BuildConfiguration^ b = config == nullptr ? ActiveConfig() : FindConfig(config);
            if (b == nullptr) return nullptr;
            CcsConfig^ c = Ccs->Config(!String::Equals(b->Name, "Release", StringComparison::OrdinalIgnoreCase));
            return c != nullptr && c->IsLibrary ? c : nullptr;
        }
        String^ LibraryFile()
        {
            CcsConfig^ c = CcsLibraryConfig(nullptr);
            return c == nullptr ? nullptr : Path::Combine(OutputDirectory(), c->LibraryName);
        }
        // a project with no entry point for a configuration: its template says Library (a CCS 3.x library, as the block
        // reads it), a CCS 7.4 configuration builds a library, or the Visual Studio configuration is a StaticLibrary or
        // a DynamicLibrary
        bool IsLibraryIn(String^ config)
        {
            if (Template != nullptr && Template->IndexOf("Library", StringComparison::OrdinalIgnoreCase) >= 0) return true;
            if (CcsLibraryConfig(config) != nullptr) return true;
            BuildConfiguration^ b = config == nullptr ? ActiveConfig() : FindConfig(config);
            return IsVs && b != nullptr && b->VsConfig != nullptr && b->VsConfig->ConfigurationType != nullptr &&
                   b->VsConfig->ConfigurationType->EndsWith("Library", StringComparison::OrdinalIgnoreCase);
        }

        // where a CCS project's program goes: the temporary directory, never the CCS folder (gride-ccs-<name>)
        // By the name and by where the project is: two projects called Hello - two checkouts, or the installed example
        // and one's own - shared one folder, and the second was "up to date" with the first one's objects and ran its
        // code (the review of 2026-12-02).
        static String^ CcsBuildRoot(String^ projectName, String^ projectDir)
        {
            StringBuilder^ safe = gcnew StringBuilder();
            for each (wchar_t c in projectName) safe->Append(Char::IsLetterOrDigit(c) || c == L'-' || c == L'_' ? c : L'_');
            String^ where = (projectDir == nullptr ? String::Empty : projectDir)->Replace(L'/', L'\\')->TrimEnd(L'\\')->ToLowerInvariant();
            unsigned int h = 2166136261u;                       // FNV-1a: the same folder gives the same word every run
            for each (wchar_t c in where) { h ^= (unsigned int)c; h *= 16777619u; }
            return Path::Combine(Path::GetTempPath(), String::Format("gride-ccs-{0}-{1:x8}", safe->ToString(), h));
        }

        property LanguageKind LanguageValue { LanguageKind get() { return Names::ParseLanguage(Language); } }
        property TargetKind TargetValue     { TargetKind get()   { return Names::ParseTarget(Target); } }
        property String^ ProjectDir         { String^ get()      { return Path::GetDirectoryName(Path::GetFullPath(FilePath)); } }

        GrideProject() { Normalize(); }

        void Normalize()
        {
            FormatVersion = CurrentFormatVersion;
            if (String::IsNullOrWhiteSpace(Name)) Name = "Project";
            Language = Names::LanguageName(Names::ParseLanguage(Language));
            Target = Names::TargetName(Names::ParseTarget(Target));
            if (String::IsNullOrWhiteSpace(OutputName)) OutputName = Name;
            if (SourceFiles == nullptr) SourceFiles = gcnew List<String^>();
            if (IncludePaths == nullptr) IncludePaths = gcnew List<String^>();
            if (Libraries == nullptr) Libraries = gcnew List<String^>();
            if (Configurations == nullptr) Configurations = gcnew List<BuildConfiguration^>();
            Configurations->RemoveAll(gcnew Predicate<BuildConfiguration^>(&GrideProject::IsNullConfig));
            for each (BuildConfiguration^ c in Configurations) c->Normalize();
            if (Configurations->Count == 0)
            {
                BuildConfiguration^ dbg = gcnew BuildConfiguration("Debug");
                dbg->Defines->Add("_DEBUG");
                BuildConfiguration^ rel = gcnew BuildConfiguration("Release");
                rel->Defines->Add("NDEBUG");
                Configurations->Add(dbg);
                Configurations->Add(rel);
            }
            if (FindConfig(ActiveConfiguration) == nullptr) ActiveConfiguration = Configurations[0]->Name;
            if (CcsConfigurations == nullptr) CcsConfigurations = gcnew List<CcsConfiguration^>();
            if (CcsReportLines == nullptr) CcsReportLines = gcnew List<String^>();
            Toolchain = ToolWords::Canonical(Toolchain);
            if (ProgramArgs != nullptr && ProgramArgs->Count == 0) ProgramArgs = nullptr;
            if (Options != nullptr && Options->Count == 0) Options = nullptr;
        }

        BuildConfiguration^ FindConfig(String^ name)
        {
            if (name == nullptr || Configurations == nullptr) return nullptr;
            for each (BuildConfiguration^ c in Configurations)
                if (String::Equals(c->Name, name, StringComparison::OrdinalIgnoreCase)) return c;
            return nullptr;
        }

        BuildConfiguration^ ActiveConfig()
        {
            BuildConfiguration^ c = FindConfig(ActiveConfiguration);
            return c != nullptr ? c : Configurations[0];
        }

        String^ ResolvePath(String^ rel) { return PathUtil::Resolve(ProjectDir, rel); }
        String^ RelativePath(String^ full) { return PathUtil::MakeRelative(ProjectDir, full); }

        // the file the project brings to the front when it opens, as GRIDE 1.0 chooses it (Project::fileToOpen):
        // the one the .pro names under "open", else the first that defines main, else the first there is; null for none
        String^ FileToOpen()
        {
            String^ named = raw != nullptr && raw->IsObject ? raw->GetString("open", String::Empty) : String::Empty;
            if (!String::IsNullOrWhiteSpace(named) && File::Exists(ResolvePath(named))) return ResolvePath(named);
            List<String^>^ files = gcnew List<String^>();
            if (SourceFiles != nullptr) for each (String^ s in SourceFiles) files->Add(ResolvePath(s));
            String^ main = MainSource::Find(files);
            if (main != nullptr) return main;
            for each (String^ f in files) if (File::Exists(f)) return f;
            return nullptr;
        }

        int IndexOfFile(String^ full)
        {
            for (int i = 0; i < SourceFiles->Count; i++)
                if (PathUtil::SamePath(ResolvePath(SourceFiles[i]), full)) return i;
            return -1;
        }

        bool ContainsFile(String^ full) { return IndexOfFile(full) >= 0; }

        // A file by its name, whatever else its folder holds: the project made around one file that is built without
        // a project has that file and no other, where a pattern would take its neighbours with it.
        void AddNamedFile(String^ full)
        {
            if (!ContainsFile(full)) SourceFiles->Add(RelativePath(full));
        }

        bool AddFile(String^ full)
        {
            if (ContainsFile(full)) return false;
            String^ rel = RelativePath(full);
            if (ByPattern)
            {
                // nothing is written where a pattern already gives the file; a folder no entry covers gets its pattern;
                // else the file's name (the block's rule, the same in the three outlooks)
                EnsureGroups();
                String^ g = GroupForNew(rel);
                if (!Groups->Contains(g))
                {
                    Groups->Add(g);
                    if (BuildGroups != nullptr && IsSourceName(rel)) BuildGroups->Add(g);
                }
                if (!GroupEntries->ContainsKey(g)) GroupEntries[g] = gcnew List<String^>();
                GrideBlock::BlockEntries^ a = nullptr;
                try { a = GrideBlock::Block::WithFile(FilePath, Held(), g, full); } catch (Exception^) { }
                if (a == nullptr) { SourceFiles->Add(rel); GroupOf[rel] = g; GroupEntries[g]->Add(rel->Replace(L'\\', L'/')); }
                else if (a->Changed) Apply(a);
                else ResolveFiles();
                return true;
            }
            SourceFiles->Add(rel);
            if (HasGroups)
            {
                String^ g = GroupForNew(rel);
                if (!Groups->Contains(g))
                {
                    Groups->Add(g);
                    // a new group of sources is built, as every file a GRIDE 2.0 project is given
                    if (BuildGroups != nullptr && IsSourceName(rel)) BuildGroups->Add(g);
                }
                GroupOf[rel] = g;
            }
            return true;
        }

        bool RemoveFile(String^ full)
        {
            int i = IndexOfFile(full);
            if (i < 0) return false;
            if (ByPattern)
            {
                // a named entry is taken out; a file a pattern gives goes into "exclude"
                EnsureGroups();
                GrideBlock::BlockEntries^ a = nullptr;
                try { a = GrideBlock::Block::WithoutFile(FilePath, Held(), full); } catch (Exception^) { }
                if (a != nullptr)
                {
                    if (!a->Changed) return false;
                    Apply(a);
                    return true;
                }
                TakeEntry(SourceFiles[i], nullptr);
            }
            if (GroupOf != nullptr) GroupOf->Remove(SourceFiles[i]);
            SourceFiles->RemoveAt(i);
            return true;
        }

    private:
        // without the block: a file's own name among the entries taken out, or given its new name
        void TakeEntry(String^ rel, String^ renamed)
        {
            if (GroupEntries == nullptr) return;
            for each (KeyValuePair<String^, List<String^>^> g in GroupEntries)
                for (int k = 0; k < g.Value->Count; k++)
                    if (PathUtil::SamePath(ResolvePath(g.Value[k]), ResolvePath(rel)))
                    {
                        if (renamed == nullptr) g.Value->RemoveAt(k); else g.Value[k] = renamed->Replace(L'\\', L'/');
                        return;
                    }
        }

        // the block's answer taken: the entries as they are to be written, the files they give, its line said
        void Apply(GrideBlock::BlockEntries^ answer)
        {
            for (int g = 0; g < answer->Groups->Count; g++)
            {
                if (!Groups->Contains(answer->Groups[g])) Groups->Add(answer->Groups[g]);
                GroupEntries[answer->Groups[g]] = answer->Entries[g];
            }
            Exclude = answer->Exclude;
            ResolveFiles();
            if (!String::IsNullOrEmpty(answer->Note) && Said != nullptr) Said(String::Concat(Name, ": ", answer->Note));
        }
    public:

        bool RenameFile(String^ oldFull, String^ newFull)
        {
            if (ByPattern)
            {
                // a named entry follows the file; a file a pattern gives needs nothing written, only looking again
                EnsureGroups();
                GrideBlock::BlockEntries^ a = nullptr;
                try { a = GrideBlock::Block::Renamed(FilePath, Held(), oldFull, newFull); } catch (Exception^) { }
                if (a != nullptr)
                {
                    if (a->Changed) { Apply(a); return true; }
                    return ResolveFiles();
                }
            }
            int i = IndexOfFile(oldFull);
            if (i < 0) return false;
            if (ByPattern) TakeEntry(SourceFiles[i], RelativePath(newFull));
            String^ g;
            if (GroupOf != nullptr && GroupOf->TryGetValue(SourceFiles[i], g)) { GroupOf->Remove(SourceFiles[i]); GroupOf[RelativePath(newFull)] = g; }
            SourceFiles[i] = RelativePath(newFull);
            return true;
        }

        // the group a file with none goes into: the group of a file of its kind in its own folder, else of any
        // file of its kind, else White's own names, Sources and Headers
        String^ GroupForNew(String^ rel)
        {
            bool header = IsHeaderName(rel);
            String^ dir = DirOf(rel);
            String^ sameKind = nullptr;
            if (GroupOf != nullptr)
                for each (String^ f in SourceFiles)
                {
                    String^ g;
                    if (!GroupOf->TryGetValue(f, g) || IsHeaderName(f) != header) continue;
                    if (String::Equals(DirOf(f), dir, StringComparison::OrdinalIgnoreCase)) return g;
                    if (sameKind == nullptr) sameKind = g;
                }
            if (sameKind != nullptr) return sameKind;
            return header ? Str("Headers") : Str("Sources");
        }
        static String^ DirOf(String^ rel) { String^ d = Path::GetDirectoryName(rel->Replace(L'/', L'\\')); return d == nullptr ? String::Empty : d; }
        // by the name alone, as the one format's groups are kept (Toolchain.h's TargetInfo includes this file)
        static bool IsHeaderName(String^ rel)
        {
            String^ e = Path::GetExtension(rel)->ToLowerInvariant();
            return e == ".h" || e == ".hpp" || e == ".hh" || e == ".hxx" || e == ".inc" || e == ".inl";
        }
        static bool IsSourceName(String^ rel)
        {
            String^ e = Path::GetExtension(rel)->ToLowerInvariant();
            return e == ".c" || e == ".cpp" || e == ".cc" || e == ".cxx" || e == ".shl" || e == ".asm" || e == ".s";
        }

        // Output folder of the active configuration (absolute).
        String^ OutputDirectory()
        {
            BuildConfiguration^ c = ActiveConfig();
            return PathUtil::Resolve(ProjectDir, FolderFilled(c->OutputDir, c));
        }

        // Where the objects, the assembly and the build's log go (absolute): obj\<Config>\<TargetFolder> by the
        // rule the three outlooks share; "obj" under the output folder where a configuration names a folder of
        // its own, as Grey always kept them - and as the block reads a stored "outputDir".
        String^ ObjectDirectory()
        {
            BuildConfiguration^ c = ActiveConfig();
            if (String::Equals(c->OutputDir, BuildConfiguration::DefaultOutputDir, StringComparison::OrdinalIgnoreCase))
                return PathUtil::Resolve(ProjectDir, FolderFilled(BuildConfiguration::DefaultObjectDir, c));
            return Path::Combine(OutputDirectory(), "obj");
        }

        // the target's name in a build's folders: toolchain.json's "folder" (Win, C6747)
        String^ TargetFolder()
        {
            TargetEntry^ e = ToolchainFile::Current == nullptr ? nullptr : ToolchainFile::Current->TargetByArch(ArchOf(TargetValue));
            if (e != nullptr && !String::IsNullOrEmpty(e->Folder)) return e->Folder;
            return TargetValue == TargetKind::TMS6747 ? "C6747" : "Win";
        }

        String^ FolderFilled(String^ dir, BuildConfiguration^ c)
        {
            return dir->Replace("$(TargetFolder)", TargetFolder())->Replace("$(Target)", Target)->Replace("$(Config)", c->Name)->Replace("$(Name)", Name);
        }

        // ---------------------------------------------------------------
        static GrideProject^ Create(String^ name, String^ folder, LanguageKind lang, TargetKind target)
        {
            GrideProject^ p = gcnew GrideProject();
            p->Name = name;
            p->OutputName = name;
            p->Language = Names::LanguageName(lang);
            p->Target = Names::TargetName(target);
            p->FilePath = Path::Combine(folder, String::Concat(name, ".pro"));
            p->Normalize();
            return p;
        }

        // a new project as White starts one: the compiler and the Compiler Options the settings name (White's
        // settings.json compiler and options)
        static GrideProject^ Create(String^ name, String^ folder, LanguageKind lang, TargetKind target, IdeSettings^ s)
        {
            GrideProject^ p = Create(name, folder, lang, target);
            if (s == nullptr) return p;
            p->Toolchain = s->DefaultCompiler;
            p->SetOptionStore(s->OptionStore());
            p->Normalize();
            return p;
        }

        static GrideProject^ Load(String^ path) { return Load(path, nullptr); }
        // `edits`: GRIDE's own changes to a CCS 3.x project, laid over the .pjt by the block (compile 1.17)
        static GrideProject^ Load(String^ path, CcsEdits^ edits)
        {
            // a CCS 3.x project (.pjt) is read by the block as the .pro it means; GRIDE never writes the .pjt
            List<String^>^ ccs3 = nullptr;
            JsonValue^ j;
            if (String::Equals(Path::GetExtension(path), ".pjt", StringComparison::OrdinalIgnoreCase))
            {
                ccs3 = gcnew List<String^>();
                String^ text = GrideBlock::Block::ProjectText(path, CcsEdits::ToJson(edits), ccs3);
                if (text == nullptr) throw gcnew IOException(String::Concat("a CCS 3.x project is read by compile.dll, which cannot be used: ", GrideBlock::Block::Problem));
                j = JsonParser::Parse(text);
            }
            else j = JsonParser::ParseFile(path);
            if (j == nullptr || !j->IsObject) throw gcnew InvalidDataException("The project file is empty.");
            // GRIDE 2.0's own form before the one format, and a .pro standing for a Visual Studio project
            GrideProject^ p = j->Has("formatVersion") && !j->Has("groups") ? JsonLoad<GrideProject>(path) : FromOneFormat(j, path);
            if (p == nullptr) throw gcnew InvalidDataException("The project file is empty.");
            p->raw = j;
            // "structAlignment" (either form): a value that is none of 1 2 4 8 16 builds as 8 and stays in the file as written
            int aligned = StructAlignmentOf(j->Get("structAlignment"));
            p->StructAlignment = aligned;
            p->structAlignmentUnread = aligned == 0;
            if (aligned == 0) p->structAlignmentWritten = JsonWriter::Write(j->Get("structAlignment"))->Trim();
            p->FilePath = Path::GetFullPath(path);
            p->IsReadOnly = ccs3 != nullptr;
            p->Ccs3Notes = ccs3;
            if (ccs3 != nullptr) p->Edits = CcsEdits::Tidy(CcsEdits::Copy(edits));
            p->ResolveFiles();           // what the entries give - the files - now that the folder is known (3.4)
            // The language of a project that says none is its files', and the files are known only now: read before,
            // a project of "*.cpp" was C90, and the next save wrote that into the .pro (the review of 2026-12-02).
            if (!j->Has("language")) p->Language = Names::LanguageName(LanguageOfFiles(p->SourceFiles));
            p->Normalize();
            if (ccs3 != nullptr) p->Ccs3Exclusions();
            return p;
        }

        void Save()
        {
            if (IsReadOnly) throw gcnew InvalidOperationException("GRIDE does not write a CCS or Visual Studio project's own files; GRIDE's changes to a CCS project are kept in .gride\\edits.json beside it.");
            Normalize();
            if (!String::IsNullOrWhiteSpace(VisualStudio)) { JsonSave<GrideProject>(FilePath, this); return; }
            // A list of names is written as patterns when the names are every file of their kind in their folder:
            // nothing is lost by it at that moment, and the list no longer goes stale (3.4). Output says so.
            if (ByPattern)
            {
                EnsureGroups();
                GrideBlock::BlockEntries^ a = nullptr;
                try { a = GrideBlock::Block::AsPatterns(FilePath, Held()); } catch (Exception^) { }
                if (a != nullptr && a->Changed) Apply(a);
            }
            JsonValue^ j = ToOneFormat();
            JsonWriter::WriteFile(FilePath, j);
            raw = j;
        }

        // ---- the one format ------------------------------------------------------------------------------------
        static GrideProject^ FromOneFormat(JsonValue^ j, String^ path)
        {
            GrideProject^ p = gcnew GrideProject();
            p->Name = j->GetString("name", Path::GetFileNameWithoutExtension(path));
            p->Toolchain = j->GetString("toolchain", "auto");
            p->Template = j->GetString("template", String::Empty);
            p->Target = Names::TargetName(TargetOfArch(j->GetString("arch", String::Empty)));
            p->SourceFiles = gcnew List<String^>();
            p->Groups = gcnew List<String^>();
            p->GroupOf = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            p->GroupToolchains = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            p->GroupEntries = gcnew Dictionary<String^, List<String^>^>(StringComparer::OrdinalIgnoreCase);
            p->Exclude = j->GetStringList("exclude");
            JsonValue^ groups = j->GetObject("groups");
            if (groups != nullptr)
                for each (String^ g in groups->KeyNames)
                {
                    JsonValue^ e = groups->Get(g);
                    List<String^>^ files = e != nullptr && e->IsObject ? e->GetStringList("files") : groups->GetStringList(g);
                    if (e != nullptr && e->IsObject)
                    {
                        String^ w = e->GetString("toolchain", String::Empty);
                        if (!String::IsNullOrWhiteSpace(w) && !String::Equals(w, "auto", StringComparison::OrdinalIgnoreCase)) p->GroupToolchains[g] = w;
                    }
                    p->Groups->Add(g);
                    p->GroupEntries[g] = files;
                    for each (String^ f in files)
                    {
                        // a pattern's files are the block's to give, once the project's folder is known (Load)
                        if (String::IsNullOrWhiteSpace(f) || f->IndexOfAny(gcnew array<wchar_t>{ L'*', L'?' }) >= 0 || p->GroupOf->ContainsKey(f)) continue;
                        p->SourceFiles->Add(f);
                        p->GroupOf[f] = g;
                    }
                }
            p->IncludePaths = j->GetStringList("include");
            p->Libraries = j->GetStringList("libraries");
            JsonValue^ named = j->GetObject("paths");
            if (named != nullptr)
            {
                p->Paths = gcnew Dictionary<String^, String^>();
                for each (String^ k in named->KeyNames) p->Paths[k] = named->GetString(k, String::Empty);
            }
            p->EmulateOnly = j->GetBool("emulateOnly", false);
            JsonValue^ o = j->GetObject("options");
            if (o != nullptr)
            {
                p->Options = gcnew Dictionary<String^, Dictionary<String^, String^>^>();
                for each (String^ c in o->KeyNames)
                {
                    JsonValue^ one = o->Get(c);
                    if (one == nullptr || !one->IsObject) continue;
                    Dictionary<String^, String^>^ d = gcnew Dictionary<String^, String^>();
                    for each (String^ k in one->KeyNames) { String^ v = one->Get(k)->AsString(); if (v != nullptr) d[k] = v; }
                    p->Options[c] = d;
                }
            }
            JsonValue^ build = j->GetObject("build");
            if (build != nullptr)
            {
                p->OutputName = build->GetString("target", p->Name);
                if (build->Has("groups")) p->BuildGroups = build->GetStringList("groups");
                if (build->Has("args")) p->ProgramArgs = build->GetStringList("args");
            }
            // White's rule for a .pro with no "build" at all: its Sources group is the program
            else if (!j->Has("build") && p->Groups->Contains("Sources"))
            {
                p->BuildGroups = gcnew List<String^>();
                p->BuildGroups->Add("Sources");
            }
            // GRIDE 2.0's own, beside the one format
            p->Language = j->Has("language") ? j->GetString("language", "C90") : Names::LanguageName(LanguageOfFiles(p->SourceFiles));
            // "buildConfigurations"; a list under "configurations" is how GRIDE 2.0 wrote them before (GRIDEd's is an object)
            JsonValue^ cfgs = j->Get("buildConfigurations");
            if (cfgs == nullptr || !cfgs->IsArray) cfgs = j->Get("configurations");
            if (cfgs != nullptr && cfgs->IsArray)
            {
                p->Configurations = gcnew List<BuildConfiguration^>();
                for (int i = 0; i < cfgs->Count; i++)
                {
                    JsonValue^ c = cfgs->At(i);
                    if (c == nullptr || !c->IsObject) continue;
                    BuildConfiguration^ b = gcnew BuildConfiguration(c->GetString("name", "Debug"));
                    b->Defines = c->GetStringList("defines");
                    b->Flags = c->GetString("flags", String::Empty);
                    b->LinkFlags = c->GetString("linkFlags", String::Empty);
                    b->OutputDir = c->GetString("outputDir", String::Empty);
                    b->AsmFlags = c->GetString("asmFlags", String::Empty);
                    b->Normalize();
                    p->Configurations->Add(b);
                }
            }
            p->ActiveConfiguration = j->GetString("activeConfiguration", nullptr);
            // no groups at all: nothing to keep apart, and every file the project is given is built
            if (p->Groups->Count == 0) { p->Groups = nullptr; p->GroupOf = nullptr; p->BuildGroups = nullptr; p->GroupEntries = nullptr; }
            return p;
        }

        JsonValue^ ToOneFormat()
        {
            // the file as it was read, so what only White or a later GRIDE writes ("indent", "tabs", "open") survives
            JsonValue^ j = raw != nullptr && raw->IsObject ? raw : JsonValue::MakeObject();
            bool saidLanguage = j->Has("language"), saidActive = j->Has("activeConfiguration");
            // a list under "configurations" was GRIDE 2.0's own spelling; an object there is GRIDEd's, and stays
            JsonValue^ was = j->Get("configurations");
            if (was != nullptr && was->IsArray) j->Remove("configurations");
            // GRIDE 2.0's own spellings before the one format, said in its words below
            for each (String^ k in gcnew array<String^> { "formatVersion", "sourceFiles", "includePaths", "outputName", "programArgs", "target", "visualStudio" }) j->Remove(k);

            j->SetString("name", Name);
            j->SetString("toolchain", String::IsNullOrWhiteSpace(Toolchain) ? Str("auto") : Toolchain);
            // the platform: the arch as written while it still means this target (mathx-macos.pro stays arm64-darwin).
            // **A project that names none and has not been given another target writes none** (2026-10-21), as Black
            // and White do: to Black no arch means any target, and writing Windows here pinned it.
            String^ arch = j->GetString("arch", String::Empty);
            if (arch->Length == 0 && TargetValue == TargetKind::Windows) j->Remove("arch");
            else
            {
                if (arch->Length == 0 || TargetOfArch(arch) != TargetValue) arch = ArchOf(TargetValue);
                j->SetString("arch", arch);
            }

            List<String^>^ order = Groups != nullptr ? gcnew List<String^>(Groups) : gcnew List<String^>();
            Dictionary<String^, List<String^>^>^ members = gcnew Dictionary<String^, List<String^>^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ rel in SourceFiles)
            {
                String^ g = GroupOfFile(rel);
                if (!order->Contains(g)) order->Add(g);
                if (!members->ContainsKey(g)) members[g] = gcnew List<String^>();
                members[g]->Add(rel->Replace(L'\\', L'/'));
            }
            JsonValue^ groups = JsonValue::MakeObject();
            for each (String^ g in order)
            {
                // a group's entries as they are written - names and patterns; the files they give where it has none
                List<String^>^ files;
                if (GroupEntries == nullptr || !GroupEntries->TryGetValue(g, files))
                    files = members->ContainsKey(g) ? members[g] : gcnew List<String^>();
                String^ w;
                if (GroupToolchains != nullptr && GroupToolchains->TryGetValue(g, w))
                {
                    JsonValue^ e = JsonValue::MakeObject();
                    e->SetList("files", files);
                    e->SetString("toolchain", w);
                    groups->SetValue(g, e);
                }
                else groups->SetList(g, files);
            }
            j->SetValue("groups", groups);
            if (Exclude != nullptr && Exclude->Count > 0) j->SetList("exclude", Exclude); else j->Remove("exclude");
            if (IncludePaths->Count > 0) j->SetList("include", IncludePaths); else j->Remove("include");
            if (Libraries->Count > 0) j->SetList("libraries", Libraries); else j->Remove("libraries");
            if (EmulateOnly) j->SetBool("emulateOnly", true); else j->Remove("emulateOnly");
            // the default, 8, is no key ("default" read is never written back); a value Grey could not read stays as written
            if (StructAlignment != DefaultStructAlignment) j->SetNumber("structAlignment", StructAlignment);
            else if (!structAlignmentUnread) j->Remove("structAlignment");
            if (Options != nullptr && Options->Count > 0)
            {
                JsonValue^ o = JsonValue::MakeObject();
                for each (KeyValuePair<String^, Dictionary<String^, String^>^> c in Options)
                {
                    JsonValue^ one = JsonValue::MakeObject();
                    for each (KeyValuePair<String^, String^> kv in c.Value) one->SetString(kv.Key, kv.Value);
                    o->SetValue(c.Key, one);
                }
                j->SetValue("options", o);
            }
            else j->Remove("options");
            JsonValue^ build = JsonValue::MakeObject();
            build->SetString("target", String::IsNullOrWhiteSpace(OutputName) ? Name : OutputName->Trim());
            // the groups named, else (a project not grouped when it was read) every group with a source in it
            List<String^>^ built = HasGroups ? BuildGroups : nullptr;
            if (built == nullptr)
            {
                built = gcnew List<String^>();
                for each (String^ g in order)
                    if (members->ContainsKey(g))
                        for each (String^ f in members[g]) if (IsSourceName(f)) { built->Add(g); break; }
            }
            build->SetList("groups", built);
            if (ProgramArgs != nullptr && ProgramArgs->Count > 0) build->SetList("args", ProgramArgs);
            j->SetValue("build", build);

            // ---- GRIDE 2.0's own, which the one format has no word for; each written only when it says something
            if (saidLanguage || LanguageValue != LanguageOfFiles(SourceFiles)) j->SetString("language", Language);
            if (!DefaultConfigurations())
            {
                JsonValue^ cfgs = JsonValue::MakeArray();
                for each (BuildConfiguration^ c in Configurations)
                {
                    JsonValue^ one = JsonValue::MakeObject();
                    one->SetString("name", c->Name);
                    one->SetList("defines", c->Defines);
                    one->SetString("flags", c->Flags);
                    one->SetString("linkFlags", c->LinkFlags);
                    one->SetString("outputDir", c->OutputDir);
                    one->SetString("asmFlags", c->AsmFlags);
                    cfgs->Add(one);
                }
                j->SetValue("buildConfigurations", cfgs);
            }
            else j->Remove("buildConfigurations");
            if (saidActive || !String::Equals(ActiveConfiguration, Configurations[0]->Name, StringComparison::OrdinalIgnoreCase))
                j->SetString("activeConfiguration", ActiveConfiguration);
            return j;
        }

        // Debug with _DEBUG and Release with NDEBUG, nothing else - what Normalize makes for a project without any
        bool DefaultConfigurations()
        {
            if (Configurations->Count != 2) return false;
            array<String^>^ names = { "Debug", "Release" };
            array<String^>^ defines = { "_DEBUG", "NDEBUG" };
            for (int i = 0; i < 2; i++)
            {
                BuildConfiguration^ c = Configurations[i];
                if (!String::Equals(c->Name, names[i]) || c->Defines->Count != 1 || !String::Equals(c->Defines[0], defines[i]) ||
                    c->Flags->Length > 0 || c->LinkFlags->Length > 0 || c->AsmFlags->Length > 0 ||
                    !String::Equals(c->OutputDir, BuildConfiguration::DefaultOutputDir)) return false;
            }
            return true;
        }

        // ---- a CCS 3.x project's configurations, as the block reads the .pjt (Black's form: "Debug|tms6747") -----------
        // the entry of a configuration, or nullptr
        JsonValue^ Ccs3Entry(String^ config)
        {
            JsonValue^ cfgs = raw != nullptr && raw->IsObject ? raw->Get("configurations") : nullptr;
            if (cfgs == nullptr || !cfgs->IsObject || config == nullptr) return nullptr;
            String^ wanted = (String::Equals(config, "Release", StringComparison::OrdinalIgnoreCase) ? Str("Release") : Str("Debug")) + "|tms6747";
            for each (String^ k in cfgs->KeyNames)
                if (String::Equals(k, wanted, StringComparison::OrdinalIgnoreCase)) { JsonValue^ e = cfgs->Get(k); return e != nullptr && e->IsObject ? e : nullptr; }
            return nullptr;
        }
        // the files each configuration leaves out (the project's "excludeFromBuild" and its configuration's), as full
        // paths: the tree greys them, and main()'s mark says so (not saved: a .pjt is never written)
        void Ccs3Exclusions()
        {
            List<String^>^ everywhere = raw != nullptr && raw->IsObject ? raw->GetStringList("excludeFromBuild") : gcnew List<String^>();
            for each (BuildConfiguration^ b in Configurations)
            {
                b->ExcludedFiles = gcnew List<String^>();
                for each (String^ x in everywhere) b->ExcludedFiles->Add(ResolvePath(x));
                JsonValue^ e = Ccs3Entry(b->Name);
                if (e != nullptr) for each (String^ x in e->GetStringList("excludeFromBuild")) b->ExcludedFiles->Add(ResolvePath(x));
            }
        }

        // ---- Black's form of the configurations -------------------------------------------------------------------
        // **Black's entry for the active configuration, as the build reads it** (2026-12-16, the audit's I1). Black
        // keeps its own configurations in "configurations", an object keyed "Debug|Windows"; the block lays that
        // entry over this project's own configuration field by field (compile 1.15), so what Grey shows is not all
        // the build takes. The line says what of Black's applies, in the block's words; "" when nothing does. An
        // entry Black's Properties dialog wrote unasked (the defaults of its Config|Target alone) applies nothing.
        String^ BlackSettingsLine()
        {
            JsonValue^ cfgs = raw != nullptr && raw->IsObject ? raw->Get("configurations") : nullptr;
            if (cfgs == nullptr || !cfgs->IsObject) return String::Empty;
            String^ config = ActiveConfig()->Name;
            TargetKind t = TargetValue;
            String^ blackName = t == TargetKind::TMS6747 ? Str("TMS320C6747") : t == TargetKind::Linux ? Str("Linux") : t == TargetKind::macOS ? Str("macOS") : Str("Windows");
            String^ folder = t == TargetKind::TMS6747 ? Str("C6747") : t == TargetKind::Linux ? Str("Linux") : t == TargetKind::macOS ? Str("macOS") : Str("Win");
            String^ key = nullptr;
            JsonValue^ e = nullptr;
            for each (String^ wanted in gcnew array<String^>{ config + "|" + blackName, config + "|" + ArchOf(t) })
            {
                for each (String^ k in cfgs->KeyNames)
                    if (e == nullptr && String::Equals(k, wanted, StringComparison::OrdinalIgnoreCase)) { key = k; e = cfgs->Get(k); }
            }
            // "c6747.cmd", which Black gave every C6747 configuration unasked, is the project's only where it has the file
            bool c6747 = t == TargetKind::TMS6747;
            bool cmdThere = false;
            try { cmdThere = c6747 && File::Exists(Path::Combine(ProjectDir, "c6747.cmd")); } catch (Exception^) { }
            if (e == nullptr || !e->IsObject || BlackUnasked(e, config, folder, c6747, cmdThere)) return String::Empty;
            List<String^>^ parts = gcnew List<String^>();
            for each (String^ k in gcnew array<String^>{ "outDir", "objDir" })
            {
                String^ v = e->GetString(k, String::Empty)->Trim();
                String^ rule = (k == "outDir" ? Str("out/") : Str("obj/")) + config + "/" + folder;
                if (v->Length > 0 && !SameFolder(v, rule)) parts->Add(k + " " + v);
            }
            for each (String^ k in gcnew array<String^>{ "outputName", "compileFlags", "asmFlags", "linkFlags", "linkerCmd" })
            {
                String^ v = e->GetString(k, String::Empty)->Trim();
                if (k == "linkerCmd" && c6747 && !cmdThere && String::Equals(v, "c6747.cmd", StringComparison::OrdinalIgnoreCase)) continue;
                if (v->Length > 0) parts->Add(k + " " + v);
            }
            for each (String^ k in gcnew array<String^>{ "defines", "includeDirs", "libDirs", "libs" })
            {
                List<String^>^ v = SaidOf(e->GetStringList(k));
                if (v->Count > 0) parts->Add(k + " " + String::Join(";", v));
            }
            if (parts->Count == 0) return String::Empty;
            return "Black's settings for " + key + " also apply: " + String::Join(", ", parts);
        }

    private:
        static bool SameFolder(String^ a, String^ b)
        {
            return String::Equals(a->Trim()->Replace(L'\\', L'/')->TrimEnd(L'/'), b, StringComparison::OrdinalIgnoreCase);
        }
        // what Black's Properties dialog of Setup 1.10.36 and before wrote for a configuration nobody set (the block's rule)
        // a list's entries that say something: a blank one is none, as the block reads it
        static List<String^>^ SaidOf(List<String^>^ all)
        {
            List<String^>^ r = gcnew List<String^>();
            if (all != nullptr) for each (String^ s in all) if (!String::IsNullOrWhiteSpace(s)) r->Add(s);
            return r;
        }
        static bool BlackUnasked(JsonValue^ e, String^ config, String^ folder, bool c6747, bool cmdThere)
        {
            for each (String^ k in e->KeyNames)
                if (k != "outDir" && k != "objDir" && k != "defines" && k != "includeDirs" && k != "libDirs" && k != "libs" &&
                    k != "optimise" && k != "linkerCmd") return false;
            if (e->Has("outDir") && !SameFolder(e->GetString("outDir", String::Empty), "out/" + config + "/" + folder)) return false;
            if (e->Has("objDir") && !SameFolder(e->GetString("objDir", String::Empty), "obj/" + config + "/" + folder)) return false;
            for each (String^ k in gcnew array<String^>{ "defines", "includeDirs", "libDirs" })
                if (e->Has(k) && SaidOf(e->GetStringList(k))->Count > 0) return false;
            String^ optimise = e->GetString("optimise", String::Empty)->Trim();
            bool debug = String::Equals(config, "Debug", StringComparison::OrdinalIgnoreCase);
            if (optimise->Length > 0 && !String::Equals(optimise, debug ? Str("O0") : Str("O2"), StringComparison::OrdinalIgnoreCase)) return false;
            List<String^>^ libs = e->Has("libs") ? SaidOf(e->GetStringList("libs")) : gcnew List<String^>();
            if (libs->Count > 0 && !(c6747 && libs->Count == 1 && String::Equals(libs[0]->Trim(), "rts6x.lib", StringComparison::OrdinalIgnoreCase))) return false;
            String^ cmd = e->GetString("linkerCmd", String::Empty)->Trim();
            return cmd->Length == 0 || (c6747 && !cmdThere && String::Equals(cmd, "c6747.cmd", StringComparison::OrdinalIgnoreCase));
        }
    public:

        // "arch", as toolchain.json names the targets; this IDE runs on Windows, so another machine's host is this one's
        static TargetKind TargetOfArch(String^ arch)
        {
            if (String::IsNullOrWhiteSpace(arch)) return TargetKind::Windows;
            String^ a = arch->Trim()->ToLowerInvariant();
            if (a->Contains("6747") || a->StartsWith("tms")) return TargetKind::TMS6747;
            if (a->EndsWith("-linux")) return TargetKind::Linux;
            if (a->EndsWith("-darwin")) return TargetKind::macOS;
            if (a->EndsWith("-windows")) return TargetKind::Windows;
            return Names::ParseTarget(arch);
        }
        // every target's own word: Linux and macOS were written "x86_64-windows", so a project switched to one of them
        // was pinned to Windows in its .pro, built nothing ("builds for x86_64-windows only") and said "Succeeded"
        static String^ ArchOf(TargetKind k)
        {
            return k == TargetKind::TMS6747 ? Str("tms6747") : k == TargetKind::Linux ? Str("x86_64-linux") : k == TargetKind::macOS ? Str("arm64-darwin") : Str("x86_64-windows");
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

        static LanguageKind LanguageOfFiles(List<String^>^ files)
        {
            if (MakesCpp(files)) return LanguageKind::Cpp11;
            for each (String^ f in files) if (Path::GetExtension(f)->ToLowerInvariant() == ".shl") return LanguageKind::Shalimar;
            return LanguageKind::C90;
        }

    private:
        JsonValue^ raw;
        int structAlignment;                 // 0 until set: the default (a project read by DataContract runs no constructor)
        bool structAlignmentUnread;          // the .pro's "structAlignment" is none of the values: left as it is
        String^ structAlignmentWritten;      // and how the .pro writes it, for the plan error (StructAlignmentProblem)
        static bool IsNullConfig(BuildConfiguration^ c) { return c == nullptr; }
    };
}
