// =============================================================================
//  BuildEngine.h - turns projects into programs with the configured toolchain
//
//    source (.c/.cpp/.shl) --compile--> .s --assemble--> .obj --link--> program
//    source (.asm)                      ------assemble--> .obj
//
//  Every step is a command template from ToolchainSettings (its defaults from
//  toolchain.json), expanded by MacroExpander and run by ToolRunner on a worker
//  thread. The rules: a
//  compiler per folder, a Shalimar program compiled as one, a Debug build's
//  CodeView through clang and Microsoft's link.exe, the C6747 program through
//  asm6x and lnk6x against RTS6x with GRIDE's own linker command file, the
//  environment the compilers read, the native-tools question, and the refusals
//  (a cross target only reaches assembly, a directory that cannot be written to).
//  A part given to cl is Microsoft's: cl writes the object, a Visual Studio
//  project's own cl settings go with it (toolchain.json's projectSettings), no
//  installation header directory stands in front of Visual Studio's, and
//  Microsoft's link.exe links the objects. The Output pane shows the block's
//  console (compile 1.24, Setup 1.10.50) whichever planner built: one line a file
//  after its worker, "1> account.c    c90 -> masm - 0 errors", the link's or the
//  archive's by the file it writes, the tools' errors and warnings under it,
//  "not run" for what a failure left, and "Success!" / "Failed!" last. Each tool's
//  whole command line follows its file's line when Tools > Options asks for it, and
//  always goes to the project build's log (<obj folder>\<project>.build.log) with
//  the folder, variables, all the tool wrote and its exit code.
//  Missing tools give a clear error in the Output pane instead of a crash.
//  **Several projects** (Setup 1.10.47, the workspace design's 4.3 and 4.8): the request's projects come in the
//  graph's order; one "Build order:" line says it first; the block's check of the graph (a ring, a reference not
//  there, two projects of one name, a library not built for the target) goes to the Error List and stops the build;
//  a project one of whose references failed is skipped by name; each project the block plans is planned knowing
//  that the projects it references are built in this run before it (withReferences).
//  **Projects at the same time** (Setup 1.10.48, the design's decision U5 taken up): a Build or Rebuild of several
//  projects starts a project as soon as every project it uses is done, so the projects of one level build together;
//  each runs in an engine of its own (BuildTogether), all of them drawing their workers from one pool of Jobs() lanes,
//  so the machine runs no more steps at once than for one project. Each of their lines in the Output pane begins with
//  the project's name, "fir> ", before the lane's "1> ".
// =============================================================================
#pragma once
#include "MacroExpander.h"
#include "ToolRunner.h"
#include "VisualStudio.h"
#include "../Model/Workspace.h"
#include "../Settings/GrideSettings.h"
#include "../../../../common/compile/clr/Block.h"

namespace Gride { namespace Services {

    using namespace Gride::Core;
    using namespace Gride::Model;
    using namespace Gride::Settings;
    using namespace GrideBlock;          // the bridge to compile.dll, shared with Grey (common\compile\clr)

    public enum class BuildAction { Build, Rebuild, Clean, CompileFile, AssembleOnly, LinkOnly };

    public ref class BuildRequest
    {
    public:
        BuildRequest()
        {
            Projects = gcnew List<GrideProject^>();
            Config = "Debug"; TargetKind = Target::Windows;
            Action = BuildAction::Build; SingleFile = nullptr; WorkspaceDir = String::Empty; DryRun = false;
        }
        // Build > Dry Run: every command the build would run is written into the Output pane and none is run;
        // nothing is cleaned, written or logged (common\Common_Compilation_Design.md 5.2)
        property bool DryRun;
        property List<GrideProject^>^ Projects;   // already in build order
        property String^ Config;
        property Target TargetKind;
        property BuildAction Action;
        property String^ SingleFile;               // for CompileFile
        property String^ WorkspaceDir;
        // the workspace the projects are of: who uses whom (ProjectGraph); null - each project alone, as before
        property Workspace^ Space;
        // Rebuild Project (4.3): this project is rebuilt from nothing, the projects it references only brought up to date
        property GrideProject^ RebuildOnly;

        BuildRequest^ With(BuildAction action)
        {
            BuildRequest^ r = gcnew BuildRequest();
            r->Projects = Projects; r->Config = Config; r->TargetKind = TargetKind; r->Action = action; r->SingleFile = SingleFile;
            r->WorkspaceDir = WorkspaceDir; r->DryRun = DryRun; r->Space = Space; r->RebuildOnly = RebuildOnly;
            return r;
        }
    };

    public ref class BuildSummary
    {
    public:
        BuildSummary()
        {
            Succeeded = 0; Failed = 0; UpToDate = 0; Skipped = 0; errors = 0; warnings = 0;
            Cancelled = false; Action = BuildAction::Build; Program = String::Empty;
        }
        property int Succeeded;
        property int Failed;
        property int UpToDate;
        property int Skipped;
        property int Errors { int get() { return errors; } }
        property int Warnings { int get() { return warnings; } }
        property bool Cancelled;
        property bool DryRun;          // a dry run: nothing was built, nothing is to follow it
        property TimeSpan Elapsed;
        property BuildAction Action;
        property String^ Program;      // the last program built (or linked), for a run
        property bool Ok { bool get() { return Failed == 0 && !Cancelled; } }
        // the first error of the build, where the caret goes (an error in a file nothing has opened opens it)
        property BuildMessage^ FirstError { BuildMessage^ get() { return firstError; } }

        // called from the tool output threads (stdout and stderr run in parallel)
        void Count(Severity s)
        {
            if (s == Severity::Error) System::Threading::Interlocked::Increment(errors);
            else if (s == Severity::Warning) System::Threading::Interlocked::Increment(warnings);
        }

        void Count(BuildMessage^ m)
        {
            Count(m->Sev);
            if (m->Sev == Severity::Error && m->Line > 0 && !String::IsNullOrEmpty(m->File))
                System::Threading::Interlocked::CompareExchange<BuildMessage^>(firstError, m, nullptr);
        }

        // what a project built beside others counted for itself, added to the build's when it ends (1.10.48)
        void Add(BuildSummary^ part)
        {
            System::Threading::Interlocked::Add(errors, part->errors);
            System::Threading::Interlocked::Add(warnings, part->warnings);
            if (part->firstError != nullptr) System::Threading::Interlocked::CompareExchange<BuildMessage^>(firstError, part->firstError, nullptr);
        }

    private:
        int errors;
        int warnings;
        BuildMessage^ firstError;
    };

    public delegate void BuildFinishedHandler(BuildSummary^ s);
    // the front end's answer to a yes/no question asked from the build thread (the native-tools question)
    public delegate bool BuildQuestionHandler(String^ question);

    public ref class BuildEngine
    {
    public:
        BuildEngine(GrideSettings^ settings)
        {
            this->settings = settings;
            runner = gcnew ToolRunner();
            runner->Line += gcnew TextLineHandler(this, &BuildEngine::OnToolLine);
            workers = gcnew List<ToolRunner^>();
            stepDone = gcnew System::Threading::AutoResetEvent(false);
            projectLines = gcnew List<String^>();
            busy = false;
            Asker = nullptr;
            logPath = nullptr;
            logWriter = nullptr;
            logLock = gcnew Object();
            lanes = nullptr;
            children = gcnew List<BuildEngine^>();
            outLock = gcnew Object();
            projectDone = gcnew System::Threading::AutoResetEvent(false);
        }

        event TextLineHandler^ Output;            // worker thread
        event BuildMessageHandler^ Message;       // worker thread
        event BuildFinishedHandler^ Finished;     // worker thread

        // who answers the native-tools question; null means nothing here can ask, and the build stands
        property BuildQuestionHandler^ Asker;

        property bool IsBuilding { bool get() { return busy; } }
        property GrideSettings^ CurrentSettings { GrideSettings^ get() { return settings; } void set(GrideSettings^ s) { settings = s; } }

        // ---- public API -----------------------------------------------------------
        bool StartAsync(BuildRequest^ r)
        {
            List<BuildRequest^>^ one = gcnew List<BuildRequest^>();
            one->Add(r);
            return StartBatchAsync(one);
        }

        // several requests (Build > Batch Build) run one after another
        bool StartBatchAsync(List<BuildRequest^>^ requests)
        {
            if (busy || requests == nullptr || requests->Count == 0) return false;
            busy = true;
            pending = InGraphOrder(requests);
            System::Threading::Thread^ t = gcnew System::Threading::Thread(
                gcnew System::Threading::ThreadStart(this, &BuildEngine::ThreadMain));
            t->IsBackground = true;
            t->Name = "GRIDE build";
            t->Start();
            return true;
        }

        // **a batch in the graph's order** (Build > Batch Build): its requests of one project each, of one configuration
        // and target, run in the order of the workspace's graph (Workspace::BuildOrder) - a library before what uses it -
        // and the groups of one configuration and target in the order their first rows came. A request of several
        // projects, or one with no workspace, keeps its place.
        static List<BuildRequest^>^ InGraphOrder(List<BuildRequest^>^ requests)
        {
            if (requests->Count < 2) return requests;
            List<String^>^ keys = gcnew List<String^>();
            Dictionary<String^, List<BuildRequest^>^>^ groups = gcnew Dictionary<String^, List<BuildRequest^>^>();
            for each (BuildRequest^ r in requests)
            {
                String^ k = BatchKey(r);
                if (!groups->ContainsKey(k)) { keys->Add(k); groups[k] = gcnew List<BuildRequest^>(); }
                groups[k]->Add(r);
            }
            List<BuildRequest^>^ ordered = gcnew List<BuildRequest^>();
            for each (String^ k in keys)
            {
                List<BuildRequest^>^ g = groups[k];
                bool single = true;
                for each (BuildRequest^ r in g) if (r->Space == nullptr || r->Projects->Count != 1 || r->Space != g[0]->Space) single = false;
                if (!single || g->Count < 2) { ordered->AddRange(g); continue; }
                List<GrideProject^>^ order = g[0]->Space->BuildOrder();
                // a stable sort: by the project's place in the graph's order, one the order lacks (a ring) after, as listed
                array<BuildRequest^>^ a = g->ToArray();
                array<int>^ at = gcnew array<int>(a->Length);
                for (int i = 0; i < a->Length; i++)
                {
                    int j = order->IndexOf(a[i]->Projects[0]);
                    at[i] = (j < 0 ? order->Count + i : j) * (a->Length + 1) + i;
                }
                Array::Sort(at, a);
                ordered->AddRange(a);
            }
            return ordered;
        }

        // the requests of a batch that share what failed: one workspace, configuration and target
        static String^ BatchKey(BuildRequest^ r)
        {
            return (r->Space == nullptr ? String::Empty : r->Space->Directory) + L"|" + r->Config + L"|" + ((int)r->TargetKind).ToString();
        }

        void Cancel()
        {
            runner->Cancel();
            StopWorkers();
            // and every project building beside the others (BuildTogether)
            System::Threading::Monitor::Enter(children);
            try { for each (BuildEngine^ c in children) c->Cancel(); }
            finally { System::Threading::Monitor::Exit(children); }
        }

        // the mark of a project's lines when several build at once: its name, a blank, '>' or ':' in it as '_' (so that
        // BuildMessageParser::Unmarked can always take it off), then ": " - after the worker that ran the line's step,
        // "1> c-bank: account.c ..." (compile 1.24, the user: the worker's number first on every line)
        static String^ MarkOf(GrideProject^ p)
        {
            StringBuilder^ b = gcnew StringBuilder();
            for each (wchar_t c in p->Name) b->Append(Char::IsWhiteSpace(c) || c == L'>' || c == L':' ? L'_' : c);
            if (b->Length == 0) b->Append(L'_');
            BuildMessageParser::MarksProject(b->ToString());
            return b->ToString() + ": ";
        }

        // a project's line with its mark: after the line's worker, where it has one
        static String^ Marked(String^ mark, String^ line)
        {
            Match^ m = Regex::Match(line == nullptr ? String::Empty : line, "^\\d+> ");
            return m->Success ? m->Value + mark + line->Substring(m->Length) : mark + line;
        }

        // full path of the linked program for a project/config/target
        static String^ ProgramPath(GrideProject^ p, BuildConfiguration^ cfg)
        {
            String^ name = String::IsNullOrEmpty(cfg->OutputName) ? p->ProgramName() : cfg->OutputName;
            return Path::Combine(p->ToAbsolute(cfg->OutDir), name + TargetInfo::ProgramExtension(cfg->TargetKind));
        }

        // **The linker command file of a build by Black's own planner** (Link Only, Assemble Only, a changed Toolchains
        // page): the configuration's, else - as the block takes it (plan.cpp, projectCmds_) - the first .cmd among the
        // files the project builds that speaks of MEMORY or SECTIONS; "" for GRIDE's own flat memory. Until the audit's
        // I2 every C6747 configuration named "c6747.cmd", so the file Black's template writes was linked here by that
        // name; with no name given it was not, and Link Only linked another memory than Build (the approval review of
        // WP1.3, F2).
        static String^ LinkerCmdOf(GrideProject^ p, BuildConfiguration^ cfg)
        {
            if (!String::IsNullOrEmpty(cfg->LinkerCmd)) return p->ToAbsolute(cfg->LinkerCmd);
            if (cfg->TargetKind != Target::C6747 || p->IsImported) return String::Empty;
            for each (String^ f in p->AllFiles())
            {
                try
                {
                    if (!PathUtil::HasExtension(f, ".cmd") || !p->IsBuilt(f) || p->IsExcludedIn(f, cfg->Config) || !File::Exists(f)) continue;
                    String^ text = File::ReadAllText(f);
                    if (text->Contains("MEMORY") || text->Contains("SECTIONS")) return f;
                }
                catch (Exception^) { }
            }
            return String::Empty;
        }

        // **A library among the files the project builds goes to the linker** (compile 1.21, the user, 2026-12-23: ".cmd
        // and .asm inside a .c project or .cpp project, would be acceptable to all of the options other than shalimar",
        // "along with a .lib file going directly to linker"): a .lib, and a .a where the target is not Windows, whatever
        // compiler is selected - as the block links it. Only a CCS project's was linked (AddCcsFile writes it into Libs); a
        // group of a .pro could hold one, and the link never took it. A Shalimar build links as it did: none.
        List<String^>^ LibraryFiles(GrideProject^ p, BuildConfiguration^ cfg)
        {
            List<String^>^ r = gcnew List<String^>();
            if (p->IsImported) return r;
            for each (String^ f in p->AllFiles())
            {
                if (!p->IsBuilt(f) || p->IsExcludedIn(f, cfg->Config)) continue;
                if (!IsHeader(f) && SourceLanguage(p, f) == Language::Shalimar) return gcnew List<String^>();
                bool lib = PathUtil::HasExtension(f, ".lib") || (cfg->TargetKind != Target::Windows && PathUtil::HasExtension(f, ".a"));
                if (!lib || !File::Exists(f) || ToolchainRules::IsShalimar(ToolchainRules::FromWord(p->ToolchainFor(p->FolderOfFile(f))))) continue;
                if (!r->Contains(f)) r->Add(f);
            }
            return r;
        }

        // **A source in the project's folders that no group takes** (compile 1.21, the user's case of 2026-12-23: b.c
        // renamed b.cpp outside GRIDE under "Sources": ["*.c"], left out of the build without a word, and the link missed
        // its functions): a C, C++ or assembly file - on the C6747 a .cmd of MEMORY or SECTIONS - in a folder the
        // project's own entries reach, that no group takes and nothing excludes, said once as a warning, as the block
        // says it. Not a header, a library, the output or object folders, or a CCS project's files.
        String^ UnlistedSources(GrideProject^ p, BuildConfiguration^ cfg)
        {
            if (p->IsImported) return String::Empty;
            HashSet<String^>^ taken = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ f in p->AllFiles()) taken->Add(Path::GetFullPath(f));
            List<String^>^ never = gcnew List<String^>();
            never->Add(Path::GetFullPath(p->ToAbsolute(cfg->OutDir))->TrimEnd(L'\\'));
            never->Add(Path::GetFullPath(p->ToAbsolute(cfg->ObjDir))->TrimEnd(L'\\'));
            List<String^>^ folders = gcnew List<String^>();
            for each (ProjectFolder^ g in p->Folders)
                for each (String^ e in g->Entries)
                {
                    String^ entry = e->Replace(L'/', L'\\');
                    int slash = entry->LastIndexOf(L'\\');
                    String^ sub = slash < 0 ? String::Empty : entry->Substring(0, slash);
                    if (sub->IndexOfAny(gcnew array<wchar_t>{ L'*', L'?' }) >= 0) continue;
                    String^ folder;
                    try { folder = Path::GetFullPath(Path::Combine(p->ProjectDir, sub))->TrimEnd(L'\\'); }
                    catch (Exception^) { continue; }
                    bool refused = false;
                    for each (String^ n in never)
                        if (String::Compare(folder, n, true) == 0 || folder->StartsWith(n + "\\", StringComparison::OrdinalIgnoreCase)) refused = true;
                    bool there = false;
                    for each (String^ d in folders) if (String::Compare(d, folder, true) == 0) there = true;
                    if (!refused && !there) folders->Add(folder);
                }
            List<String^>^ found = gcnew List<String^>();
            for each (String^ folder in folders)
            {
                array<String^>^ names;
                try { names = Directory::GetFiles(folder); }
                catch (Exception^) { continue; }
                Array::Sort(names, StringComparer::OrdinalIgnoreCase);
                for each (String^ f in names)
                {
                    if (taken->Contains(f) || IsHeader(f) || String::Compare(f, Path::GetFullPath(p->FilePath), true) == 0) continue;
                    String^ e = Path::GetExtension(f)->ToLowerInvariant();
                    bool source = e == ".c" || e == ".cpp" || e == ".cc" || e == ".cxx" || e == ".c++" || e == ".s" || e == ".asm";
                    if (!source && e == ".cmd" && cfg->TargetKind == Target::C6747)
                    {
                        try { String^ text = File::ReadAllText(f); source = text->Contains("MEMORY") || text->Contains("SECTIONS"); }
                        catch (Exception^) { }
                    }
                    if (!source || p->IsExcludedIn(f, "Debug") || p->IsExcludedIn(f, "Release") || p->IsExcludedIn(f, cfg->Config)) continue;
                    String^ rel = p->ToRelative(f)->Replace(L'\\', L'/');
                    bool dropped = false;
                    for each (String^ x in p->Exclude) if (EntryTakes(x, rel)) dropped = true;
                    if (dropped) continue;
                    found->Add(p->ToRelative(f)->Replace(L'\\', L'/'));
                }
            }
            if (found->Count == 0) return String::Empty;
            int shown = found->Count > 4 ? 3 : found->Count;
            String^ names = String::Empty;
            for (int i = 0; i < shown; ++i) names += gcnew String(i == 0 ? "" : i + 1 == found->Count ? " and " : ", ") + found[i];
            if (shown < found->Count) names += " and " + (found->Count - shown).ToString() + " more";
            return found->Count == 1 ? names + " is in the project's folder and no group takes it, so it is not built - add it to a group (Add to Project)"
                                     : names + " are in the project's folders and no group takes them, so they are not built - add them to a group (Add to Project)";
        }

        // whether an entry of the .pro (a name, or a pattern whose last part takes * and ?) takes a project-relative path
        static bool EntryTakes(String^ entry, String^ rel)
        {
            String^ e = entry->Trim()->Replace(L'\\', L'/');
            if (e->StartsWith("./")) e = e->Substring(2);
            String^ re = "^" + System::Text::RegularExpressions::Regex::Escape(e)->Replace("\\*", "[^/]*")->Replace("\\?", "[^/]") + "$";
            return System::Text::RegularExpressions::Regex::IsMatch(rel->Replace(L'\\', L'/'), re, System::Text::RegularExpressions::RegexOptions::IgnoreCase);
        }

        // include files are never compiled or assembled ( .inc is an assembler include )
        static bool IsHeader(String^ path)
        {
            String^ e = Path::GetExtension(path)->ToLowerInvariant();
            return e == ".h" || e == ".hpp" || e == ".hh" || e == ".hxx" || e == ".inc" || e == ".inl";
        }

        // source files that take part in a build (compiled languages + assembly), from the folders the .pro's "build"
        // names; a CCS project's exclusions are per configuration
        List<String^>^ BuildableFiles(GrideProject^ p) { return BuildableFiles(p, nullptr); }
        List<String^>^ BuildableFiles(GrideProject^ p, String^ configName)
        {
            List<String^>^ r = gcnew List<String^>();
            HashSet<String^>^ seen = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ f in p->AllFiles())
            {
                if (p->IsExcludedIn(f, configName) || IsHeader(f) || !p->IsBuilt(f)) continue;
                Language l = SourceLanguage(p, f);
                if ((LanguageInfo::IsCompiled(l) || l == Language::Assembly) && seen->Add(f)) r->Add(f);
            }
            return r;
        }

        // object / assembly file names: the base name of the source when it is unique
        // in the build, else a name made from its project-relative path
        // (src\a.c -> src_a, lib\a.c -> lib_a), so two a.c never share one a.obj
        static Dictionary<String^, String^>^ StemMap(GrideProject^ p, List<String^>^ sources)
        {
            Dictionary<String^, int>^ count = gcnew Dictionary<String^, int>(StringComparer::OrdinalIgnoreCase);
            HashSet<String^>^ distinct = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ s in sources)
            {
                if (!distinct->Add(s)) continue;
                String^ n = Path::GetFileNameWithoutExtension(s);
                int c = 0;
                count->TryGetValue(n, c);
                count[n] = c + 1;
            }
            Dictionary<String^, String^>^ map = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            HashSet<String^>^ used = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ s in sources)
            {
                String^ n = Path::GetFileNameWithoutExtension(s);
                if (count[n] == 1 && !map->ContainsKey(s)) { map[s] = n; used->Add(n); }
            }
            for each (String^ s in sources)
                if (!map->ContainsKey(s)) map[s] = MakeStem(p->ToRelative(s), used);
            return map;
        }

        // src/drivers/uart.c -> src_drivers_uart (unique within this build)
        static String^ MakeStem(String^ rel, HashSet<String^>^ used)
        {
            String^ r = rel->Replace(L'/', L'\\');
            if (Path::IsPathRooted(r)) r = Path::GetFileName(r);
            String^ noExt = Path::Combine(Path::GetDirectoryName(r), Path::GetFileNameWithoutExtension(r));
            StringBuilder^ sb = gcnew StringBuilder();
            for each (wchar_t c in noExt)
                sb->Append(Char::IsLetterOrDigit(c) || c == L'-' ? c : L'_');
            String^ stem = sb->ToString()->TrimStart(L'_');
            if (stem->Length == 0) stem = "file";
            String^ unique = stem;
            for (int i = 2; used->Contains(unique); i++) unique = String::Format("{0}_{1}", stem, i);
            used->Add(unique);
            return unique;
        }

        // the .asm the compiler writes for a source file (the Generated assembly pane); a Shalimar program's is one file named after the program
        String^ AsmFileFor(GrideProject^ p, BuildConfiguration^ cfg, String^ src)
        {
            String^ full = Path::GetFullPath(src);
            List<String^>^ files = BuildableFiles(p);
            if (!files->Contains(full)) files->Add(full);
            String^ stem;
            if (settings->DetectLanguage(full, p->Lang, p->CAsCpp) == Language::Shalimar && ShalimarUnit(p, files)->Count > 1) stem = ProgramStem(p, cfg);
            else if (!StemMap(p, files)->TryGetValue(full, stem)) stem = Path::GetFileNameWithoutExtension(full);
            return Path::Combine(p->ToAbsolute(cfg->ObjDir), stem + settings->Toolchain(cfg->TargetKind)->AsmExt);
        }

        // the Shalimar files of a build: shalimar compiles a program as one (the file with main() and the files it calls into)
        List<String^>^ ShalimarUnit(GrideProject^ p, List<String^>^ sources)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ s in sources) if (settings->DetectLanguage(s, p->Lang, p->CAsCpp) == Language::Shalimar) r->Add(s);
            return r;
        }

        static String^ ProgramStem(GrideProject^ p, BuildConfiguration^ cfg)
        {
            return String::IsNullOrEmpty(cfg->OutputName) ? p->ProgramName() : cfg->OutputName;
        }

        // the refusal before any compiler runs: the program's directory must take a file
        static String^ Unwritable(String^ dir)
        {
            try
            {
                PathUtil::EnsureDirectory(dir);
                String^ probe = Path::Combine(dir, ".gride-writes-here");
                File::WriteAllText(probe, String::Empty);
                File::Delete(probe);
                return nullptr;
            }
            catch (Exception^)
            {
                return dir + " cannot be written to, and the program would go there - copy the project to a folder of your own, such as Documents, and build it there";
            }
        }

    private:
        GrideSettings^ settings;
        ToolRunner^ runner;
        List<ToolRunner^>^ workers;     // the runners of the compile steps running now, which Cancel stops too
        System::Threading::AutoResetEvent^ stepDone;
        List<BuildRequest^>^ pending;
        BuildSummary^ summary;
        GrideProject^ currentProject;
        bool currentWithReferences;  // the projects the current one references are built in this run, before it
        List<String^>^ referenceIncludes;   // Black's own planner: the header folders the current project's libraries give it
        String^ currentWorkDir;
        Regex^ currentPattern;      // custom error pattern of the current toolchain (compiled before tools start)
        DiagnosticReader^ reader;   // reads the running tool's lines; one per tool run
        List<String^>^ projectLines; // every line of the current project's build, for the native-tools question
        String^ failedStep;          // compile / assemble / link, when the project failed
        bool placedError;            // a diagnostic naming a file and line was seen: a fault in the source
        bool codeViewWarned;
        bool codeViewMissing;        // a Debug build with no clang: built the Release way (MASM, masm, the linker), no line table
        bool ownCodeView;            // a file of this build wrote its own CodeView: GRIDE's link /DEBUG writes the PDB

        // whether a Debug build has a file whose compiler cannot write its own CodeView, which clang must then carry
        bool NeedsClang(GrideProject^ p, BuildConfiguration^ cfg, Target t)
        {
            for each (String^ src in BuildableFiles(p, cfg->Config))
            {
                Language lang = SourceLanguage(p, src);
                if (lang == Language::Assembly) continue;
                CompilerKind tool = CompilerOf(p, src, lang);
                if (ToolchainRules::DebugsWithCodeView(tool, t, true) && !ToolchainRules::OwnCodeView(tool, t, true)) return true;
            }
            return false;
        }
        int toolLines;               // lines the tool being read wrote
        int toolHidden;              // of them, the ones past MaxToolLines: errors still listed, warnings for a while
        List<String^>^ capture;      // what the tool RunTool runs writes, kept until it has ended (its two streams, so locked)
        literal int MaxToolLines = 40;
        // Black's own planner's screen (compile 1.24, Setup 1.10.50): its counts and its last line, as the block's BuildLog
        int projectErrors;           // the errors and warnings of the project's build: its files' lines and its own reports
        int projectWarnings;
        String^ shownProgram;        // what the build wrote, for its "Success!" line: the program, the library, or nothing
        bool endSaid;                // the "Success!" / "Failed!" line was said: the kept log ends with it
        bool quietTools;             // a tool's name is only looked up (an "up to date" or "not run" line): nothing reported
        bool clSettingsSaid;         // the project's own cl settings were named (once a project build)
        bool installHeadersSaid;     // an installation header directory kept from cl was named (once)
        bool crtSaid;                // the Windows C runtime of the link was named (once a project build)
        bool busy;
        bool dry;                    // a dry run is being written: no tool runs, nothing is cleaned, written or logged
        Target planTarget;           // the target of the project Black's own planner is building: whether the settings' compiler builds for it
        List<String^>^ dryEnvironment;      // the variables the command before was given, so each is written once
        String^ logPath;             // the project build's log, opened when its first tool runs; null: none
        StreamWriter^ logWriter;
        Object^ logLock;             // a tool's stdout and stderr are read on two threads
        DateTime logStart;
        List<String^>^ loggedEnvironment;   // the variables the command logged before was given

        // ---- the lanes: the workers a build has, 1 .. Jobs(), shared by the projects building at once (1.10.48) ----
        // A step takes the lowest lane that is free and gives it back when its tool has ended; with none free it waits.
        // Each lane is one tool running, so the projects of a level together run no more steps than one project would,
        // and a step's "1> " names its lane among all of them.
        ref class LanePool
        {
        public:
            LanePool(int jobs) { busy = gcnew array<bool>(Math::Max(1, jobs) + 1); waiting = gcnew List<System::Threading::AutoResetEvent^>(); }
            // the lowest free lane, taken; 0 when every lane is busy
            int Take()
            {
                System::Threading::Monitor::Enter(busy);
                try { for (int lane = 1; lane < busy->Length; lane++) if (!busy[lane]) { busy[lane] = true; return lane; } return 0; }
                finally { System::Threading::Monitor::Exit(busy); }
            }
            // a lane given back: every engine waiting for one is woken
            void Give(int lane)
            {
                array<System::Threading::AutoResetEvent^>^ wake;
                System::Threading::Monitor::Enter(busy);
                try { if (lane > 0 && lane < busy->Length) busy[lane] = false; wake = waiting->ToArray(); }
                finally { System::Threading::Monitor::Exit(busy); }
                for each (System::Threading::AutoResetEvent^ e in wake) e->Set();
            }
            void Watch(System::Threading::AutoResetEvent^ e)
            {
                System::Threading::Monitor::Enter(busy);
                try { if (!waiting->Contains(e)) waiting->Add(e); }
                finally { System::Threading::Monitor::Exit(busy); }
            }
            void Unwatch(System::Threading::AutoResetEvent^ e)
            {
                System::Threading::Monitor::Enter(busy);
                try { waiting->Remove(e); }
                finally { System::Threading::Monitor::Exit(busy); }
            }
        private:
            array<bool>^ busy;
            List<System::Threading::AutoResetEvent^>^ waiting;
        };
        LanePool^ lanes;                    // this build's; a project building beside others has its parent's
        List<BuildEngine^>^ children;       // the projects building now (BuildTogether), which Cancel stops too
        Object^ outLock;                    // their lines reach Output and Message one at a time
        System::Threading::AutoResetEvent^ projectDone;     // a project building beside others has ended

        // The Windows C runtime a link takes: "grt" (GRIDE's) or "msvc" (Microsoft's). Tools > Options says which;
        // automatic is Microsoft's only where Visual Studio is found and the link has cl's objects or a library that
        // names Microsoft's runtime by /DEFAULTLIB - both name its libraries themselves - and GRIDE's otherwise,
        // always where there is no Visual Studio (docs\Runtime_Design.md 13.1).
        String^ WindowsRuntime(bool clObjects, bool microsoftLibrary)
        {
            String^ choice = settings->Env->EffectiveWindowsRuntime();
            if (choice != "auto") return choice;
            return (clObjects || microsoftLibrary) && VisualStudio::Find() != nullptr ? "msvc" : "grt";
        }

        // Whether the archive or object at path names Microsoft's C runtime by /DEFAULTLIB (or -defaultlib:), as a
        // library cl built does: its objects' directives read from its bytes, as link reads them
        static bool NamesMicrosoftRuntime(String^ path)
        {
            array<String^>^ runtimes = gcnew array<String^>{ "libcmt", "libcmtd", "msvcrt", "msvcrtd", "libucrt", "libucrtd",
                "ucrt", "ucrtd", "libvcruntime", "libvcruntimed", "vcruntime", "vcruntimed", "libcpmt", "libcpmtd", "msvcprt", "msvcprtd" };
            try
            {
                FileInfo^ f = gcnew FileInfo(path);
                if (!f->Exists || f->Length > 64LL * 1024 * 1024) return false;
                String^ text = System::Text::Encoding::GetEncoding(28591)->GetString(File::ReadAllBytes(path))->ToLowerInvariant();
                for (int at = text->IndexOf("defaultlib:"); at >= 0; at = text->IndexOf("defaultlib:", at + 11))
                {
                    if (at == 0 || (text[at - 1] != '/' && text[at - 1] != '-')) continue;
                    int i = at + 11;
                    if (i < text->Length && text[i] == '"') i++;
                    int start = i;
                    while (i < text->Length && text[i] != '"' && text[i] != ' ' && text[i] > ' ') i++;
                    String^ name = text->Substring(start, i - start);
                    if (name->EndsWith(".lib", StringComparison::OrdinalIgnoreCase)) name = name->Substring(0, name->Length - 4);   // RTS.LIB as rts.lib
                    if (Array::IndexOf(runtimes, name) >= 0) return true;
                }
            }
            catch (Exception^) { }
            return false;
        }

        // Whether a library this host link takes - the configuration's (found as the link finds them, in the project
        // folder and its library folders), the .pro's, the shared ones - names Microsoft's C runtime
        bool LinksMicrosoftLibrary(GrideProject^ p, BuildConfiguration^ cfg)
        {
            List<String^>^ dirs = gcnew List<String^>();
            dirs->Add(p->ProjectDir);
            for each (String^ d in cfg->LibDirs) dirs->Add(p->ToAbsolute(d));
            List<String^>^ named = Filled(p, cfg->Libs);
            for each (String^ l in p->Libraries) named->Add(p->ToAbsolute(l));
            for each (String^ l in settings->Env->SharedLibraries) named->Add(Filled(p, l));
            for each (String^ l in named)
            {
                if (String::IsNullOrWhiteSpace(l)) continue;
                String^ name = l->Trim();
                String^ path = nullptr;
                if (Path::IsPathRooted(name)) path = name;
                else for each (String^ d in dirs) if (File::Exists(Path::Combine(d, name))) { path = Path::Combine(d, name); break; }
                if (path != nullptr && NamesMicrosoftRuntime(path)) return true;
            }
            return false;
        }

        // Microsoft's runtime libraries, each refused to a link with GRIDE's runtime (docs\Runtime_Design.md 13.4)
        literal String^ MicrosoftRuntimeRefused =
            " /NODEFAULTLIB:libcmt /NODEFAULTLIB:libcmtd /NODEFAULTLIB:msvcrt /NODEFAULTLIB:msvcrtd"
            " /NODEFAULTLIB:libucrt /NODEFAULTLIB:libucrtd /NODEFAULTLIB:ucrt /NODEFAULTLIB:ucrtd"
            " /NODEFAULTLIB:libvcruntime /NODEFAULTLIB:libvcruntimed /NODEFAULTLIB:vcruntime /NODEFAULTLIB:vcruntimed"
            " /NODEFAULTLIB:libcpmt /NODEFAULTLIB:libcpmtd /NODEFAULTLIB:msvcprt /NODEFAULTLIB:msvcprtd"
            " /NODEFAULTLIB:oldnames /NODEFAULTLIB:legacy_stdio_definitions";

        void Say(String^ s) { Output(s); Keep(s); }

        void Keep(String^ s)
        {
            System::Threading::Monitor::Enter(projectLines);
            try { projectLines->Add(s); }
            finally { System::Threading::Monitor::Exit(projectLines); }
            Log(s);
        }

        // ---- the project build's log, <obj folder>\<project>.build.log, whatever the Output pane shows ----------
        // The lines of the build, each tool's command line as it ran (> ...), the folder it ran in, the setup script
        // it ran after, the variables GRIDE set for it, all it wrote (the Output pane shows a tool's first
        // MaxToolLines) and its exit code. It is opened when the first tool runs, so a build with nothing to do keeps
        // the last one's; a log that cannot be written is let go - it never stops a build.
        void PrepareLog(GrideProject^ p, String^ objDir)
        {
            if (logPath != nullptr) return;     // the native tools' build again: the same log goes on
            logPath = Path::Combine(objDir, p->Name + ".build.log");
            logStart = DateTime::Now;
            loggedEnvironment = gcnew List<String^>();
        }

        void OpenLog()
        {
            if (logWriter != nullptr || logPath == nullptr) return;
            array<String^>^ before;
            System::Threading::Monitor::Enter(projectLines);
            try { before = projectLines->ToArray(); }
            finally { System::Threading::Monitor::Exit(projectLines); }
            System::Threading::Monitor::Enter(logLock);
            try
            {
                logWriter = gcnew StreamWriter(logPath, false, gcnew UTF8Encoding(false));
                logWriter->AutoFlush = true;
                logWriter->WriteLine(String::Format("GRIDE build log, {0:yyyy-MM-dd HH:mm:ss}", logStart));
                logWriter->WriteLine("Each tool's command line as GRIDE ran it (> ...), the folder it ran in, the variables GRIDE set for it, all it wrote, its exit code.");
                logWriter->WriteLine();
                for each (String^ s in before) logWriter->WriteLine(s);
            }
            catch (Exception^) { logWriter = nullptr; logPath = nullptr; }
            finally { System::Threading::Monitor::Exit(logLock); }
        }

        void Log(String^ s)
        {
            if (logWriter == nullptr) return;
            System::Threading::Monitor::Enter(logLock);
            try { if (logWriter != nullptr) logWriter->WriteLine(s); }
            catch (Exception^) { }
            finally { System::Threading::Monitor::Exit(logLock); }
        }

        // a tool's command line in the log, always - with the variables GRIDE sets that differ from the command before's,
        // the others named (the Output pane has it after the file's line when Tools > Options asks for it: ShowItem)
        void LogCommand(String^ command, String^ workDir, ToolRunOptions^ options)
        {
            OpenLog();
            if (logWriter == nullptr) return;
            Log("> " + command);
            Log("  in " + workDir);
            if (options != nullptr && !String::IsNullOrWhiteSpace(options->SetupScript))
                Log("  through cmd.exe, after: call " + options->SetupScript->Trim());
            List<String^>^ env = options == nullptr ? gcnew List<String^>() : options->Environment;
            List<String^>^ same = gcnew List<String^>();
            for each (String^ v in env)
            {
                int eq = v->IndexOf(L'=');
                if (!loggedEnvironment->Contains(v)) Log("  set " + v);
                else same->Add(eq > 0 ? v->Substring(0, eq) : v);
            }
            if (same->Count > 0) Log("  set as before: " + String::Join(", ", same));
            loggedEnvironment = gcnew List<String^>(env);
        }

        void LogExit(int rc, TimeSpan took)
        {
            String^ what = rc == ToolRunner::ExitStartFailed ? " - not started" : rc == ToolRunner::ExitCancelled ? " - cancelled" : String::Empty;
            Log(String::Format("  exit code {0}{1} ({2:0.00} s)", rc, what, took.TotalSeconds));
        }

        // the project build's last line in its log, which is then closed: the "Success!" / "Failed!" line where Black's
        // own planner said one (as on the screen), else how it ended (cancelled, skipped)
        void EndLog(int result)
        {
            if (logWriter != nullptr && !endSaid)
            {
                String^ how = result > 0 ? "built" : result == 0 ? "up to date" : result == -2 ? "skipped" : runner->Cancelled ? "cancelled" : "failed";
                Log(String::Format("------ {0}, {1:0.00} s ------", how, (DateTime::Now - logStart).TotalSeconds));
            }
            System::Threading::Monitor::Enter(logLock);
            try { if (logWriter != nullptr) logWriter->Close(); }
            catch (Exception^) { }
            finally { logWriter = nullptr; logPath = nullptr; System::Threading::Monitor::Exit(logLock); }
        }

        bool OutputHas(String^ part)
        {
            System::Threading::Monitor::Enter(projectLines);
            try { for each (String^ l in projectLines) if (l != nullptr && l->IndexOf(part, StringComparison::OrdinalIgnoreCase) >= 0) return true; }
            finally { System::Threading::Monitor::Exit(projectLines); }
            return false;
        }

        // a tool's line as the Output pane shows it: a file of the project named by its full path ("C:\...\proj\src\a.c:7:5:
        // error: ...", "\"C:\...\proj\a.c\", line 5: error ...") from the project's folder ("src\a.c:7:5: error: ..."), as
        // the block's log shortens it (shownPath), so the message stays in view; the Error List keeps the full path
        String^ Shown(String^ line)
        {
            if (String::IsNullOrEmpty(line) || String::IsNullOrEmpty(currentWorkDir)) return line;
            String^ dir = currentWorkDir->TrimEnd(gcnew array<wchar_t>{ L'\\', L'/' });
            for each (String^ d in gcnew array<String^>{ dir + "\\", dir->Replace(L'\\', L'/') + "/" })
            {
                int at = line->IndexOf(d, StringComparison::OrdinalIgnoreCase);
                if (at >= 0 && line->Length > at + d->Length) return line->Substring(0, at) + line->Substring(at + d->Length);
            }
            return line;
        }

        // ---- the screen of Black's own planner: compile 1.24's (common\compile\src\log.cpp), its rules taken over ----
        //     1> account.c    c90 -> masm - 0 errors
        //     1> c-bank.exe   link - 0 errors
        //     Success!      out\Debug\Win\c-bank.exe   0 errors, 0 warnings   0.1 s
        // One line a file - its compile and the assemble of what it wrote - after the worker that ran it; a link or an
        // archive by the file it writes; each error and warning the tools wrote under it after the same worker, and
        // nothing else of what they wrote (the kept log has it all); "not run" for what a failure left; the last line.

        static String^ Padded(String^ s, int width) { return s->Length + 2 > width ? s + "  " : s->PadRight(width); }

        // the worker that ran a step, "1> "; nothing where none did
        static String^ LaneMark(int lane) { return lane > 0 ? lane.ToString() + "> " : String::Empty; }

        static String^ Counted(int errors, int warnings)
        {
            String^ r = errors.ToString() + (errors == 1 ? " error" : " errors");
            if (warnings > 0) r += ", " + warnings.ToString() + (warnings == 1 ? " warning" : " warnings");
            return r;
        }

        literal String^ Arrow = L" \u2192 ";

        static bool WordAt(String^ l, int at, String^ w) { return at >= 0 && at + w->Length <= l->Length && String::CompareOrdinal(l, at, w, 0, w->Length) == 0; }

        static int NotOf(String^ l, String^ chars, int from)
        {
            for (int i = from; i < l->Length; i++) if (chars->IndexOf(l[i]) < 0) return i;
            return -1;
        }

        // whether a tool's line says "error" (or "warning") the way the tools' dialects all do, before a colon or after one
        // (log.cpp's counts): a line set in from the margin is a message only where the word begins it
        static int Counts(String^ line, String^ word)
        {
            if (String::IsNullOrEmpty(line)) return 0;
            String^ l = line->ToLowerInvariant();
            if (l[0] == L' ' || l[0] == L'\t')
            {
                int at = NotOf(l, " \t>", 0);
                if (at >= 0 && l[at] == L'^') at = NotOf(l, " \t", at + 1);
                if (at < 0) return 0;
                if (!WordAt(l, at, word) && !(WordAt(l, at, "fatal ") && WordAt(l, at + 6, word))) return 0;
            }
            for (int at = l->IndexOf(word, StringComparison::Ordinal); at >= 0; at = at + 1 < l->Length ? l->IndexOf(word, at + 1, StringComparison::Ordinal) : -1)
            {
                bool before = at == 0 || l[at - 1] == L' ' || l[at - 1] == L':' || l[at - 1] == L'\t';
                int end = at + word->Length;
                bool after = end < l->Length && (l[end] == L':' || l[end] == L' ');
                if (before && after && (l->IndexOf(L':', end) >= 0 || (at > 0 && l->LastIndexOf(L':', at) >= 0))) return 1;
            }
            return 0;
        }

        // what a tool that failed said, where no line of it reads as an error: one message a line, without the tool's name
        // before it - "unresolved symbol: broken" (lnk6x), and a line ending in ':' with each line set in under it,
        // "unresolved external symbol: broken" (link); its banner and its notes are left to the kept log (log.cpp's toldOf)
        static List<String^>^ ToldOf(List<String^>^ lines, String^ tool)
        {
            List<String^>^ r = gcnew List<String^>();
            for (int k = 0; k < lines->Count; k++)
            {
                String^ l = lines[k];
                if (String::IsNullOrEmpty(l) || l[0] == L' ' || l[0] == L'\t') continue;
                String^ t = l->Trim();
                if (t->StartsWith(L"\u00A9")) continue;
                if (t->Length > tool->Length + 2 && String::Compare(t->Substring(0, tool->Length + 2), tool + ": ", true) == 0) t = t->Substring(tool->Length + 2);
                if (t->Length == 0 || t->StartsWith("note: ")) continue;
                if (t[t->Length - 1] != L':') { r->Add(t); continue; }
                bool any = false;
                for (int n = k + 1; n < lines->Count && !String::IsNullOrEmpty(lines[n]) && (lines[n][0] == L' ' || lines[n][0] == L'\t'); n++)
                {
                    r->Add(t + " " + lines[n]->Trim());
                    any = true;
                }
                if (!any) r->Add(t->Substring(0, t->Length - 1));
            }
            return r;
        }

        // a program that crashed ends with a Windows status, not a code of its own: what stopped it; null for a code
        static String^ CrashOf(int code)
        {
            unsigned int s = static_cast<unsigned int>(code);
            if (s == 0xC00000FDu) return "a stack overflow";
            if (s == 0xC0000005u) return "an access violation";
            if (s == 0xC0000409u) return "a stack buffer overrun";
            if (s == 0xC000001Du) return "an illegal instruction";
            if (s == 0xC0000094u) return "an integer division by zero";
            if (s == 0xC000013Au) return "Ctrl+C";
            if ((s & 0xF0000000u) == 0xC0000000u) return "a Windows exception";
            return nullptr;
        }

        // **One file's line** (or a link's, an archive's): the passes that ran, read. On the screen the line, the commands
        // when Tools > Options asks for them, then each error and warning the tools wrote after the same worker - and a
        // tool that failed saying none, what it said as errors ("1> c-bank.exe: error: unresolved external symbol:
        // broken"), or that it failed or crashed. In the kept log the same line, then each pass's command, folder,
        // variables, all it wrote and its exit code. Every line goes through the diagnostics reader for the Error List,
        // and a tool that failed with nothing the list could read still gets its row. The pass that failed, or null.
        ref class ToolPass;
        ToolPass^ ShowItem(String^ what, List<ToolPass^>^ passes, int lane, String^ workDir)
        {
            String^ mark = LaneMark(lane);
            int errors = 0, warnings = 0;
            List<String^>^ tools = gcnew List<String^>();
            List<String^>^ said = gcnew List<String^>();
            List<ToolPass^>^ ran = gcnew List<ToolPass^>();
            ToolPass^ failedPass = nullptr;
            for each (ToolPass^ pass in passes)
            {
                if (!pass->Ran) break;
                ran->Add(pass);
                tools->Add(pass->ToolName);
                int before = errors;
                for each (String^ line in pass->Lines)
                {
                    int e = Counts(line, "error"), w = Counts(line, "warning");
                    errors += e;
                    warnings += w;
                    if (e + w > 0) said->Add(Shown(line)->Trim());
                }
                if (pass->Code == 0) continue;
                failedPass = pass;
                // a step that failed is an error, whether or not it said so
                if (errors == before && pass->Code != ToolRunner::ExitCancelled)
                {
                    String^ crash = CrashOf(pass->Code);
                    List<String^>^ told = crash != nullptr ? gcnew List<String^>() : ToldOf(pass->Lines, pass->ToolName);
                    for each (String^ t in told) said->Add(what + ": error: " + t);
                    errors += told->Count == 0 ? 1 : told->Count;
                    if (told->Count == 0)
                        said->Add(what + ": error: " + pass->ToolName + (crash != nullptr ? " crashed - " + crash + " stopped it" : " failed") +
                                  (logPath != nullptr ? " (all it wrote is in " + Path::GetFileName(logPath) + ")" : String::Empty));
                }
                break;
            }
            // the Error List: every line through the reader, as the tool wrote it
            for each (ToolPass^ pass in ran)
            {
                BeginTool(pass->Source, pass->ToolName);
                for each (String^ line in pass->Lines) ListLine(line);
                if (pass->Code == ToolRunner::ExitStartFailed)
                    Listed(Severity::Error, pass->Source, pass->ToolName + " could not be run - name it under Tools > Options > Toolchains > " + pass->TargetName + ", or put it on PATH");
                // A tool that failed and said nothing the list could read ("cannot open ...", a crash): the build failed with
                // "0 error(s)" and an empty Error List. It gets a row, under the file it was given.
                else if (pass->Code != 0 && pass->Code != ToolRunner::ExitCancelled && reader != nullptr && reader->First == nullptr)
                    Listed(Severity::Error, pass->Source, String::Format("{0} stopped with code {1} and no message the list could place - the Output pane has what it said", pass->ToolName, pass->Code));
            }
            // a tool Build > Cancel stopped has no count of its own to give
            bool cancelled = failedPass != nullptr && failedPass->Code == ToolRunner::ExitCancelled;
            String^ head = mark + Padded(what, 13) + String::Join(Arrow, tools) + " - " + (cancelled ? gcnew String("cancelled") : Counted(errors, warnings));
            OpenLog();
            Say(head);
            for each (ToolPass^ pass in ran)
            {
                LogCommand(pass->Command, workDir, pass->Options);
                for each (String^ line in pass->Lines) Keep(line);
                LogExit(pass->Code, pass->Took);
            }
            if (settings->Env->ShowCommandLines) for each (ToolPass^ pass in ran) Output("> " + pass->Command);
            int shown = 0;
            for each (String^ s in said)
                if (++shown <= MaxToolLines) Output(mark + s);
            if (shown > MaxToolLines)
                Output(mark + String::Format("[{0} more message(s) not shown - {1} has them all]", shown - MaxToolLines,
                                             logPath != nullptr ? Path::GetFileName(logPath) : "the build log"));
            projectErrors += errors;
            projectWarnings += warnings;
            return failedPass;
        }

        // a line of what the build did not reach: "not run       main.c       c90 -> masm"
        void NotRun(String^ what, String^ tools) { Say(Padded("not run", 14) + Padded(what, 13) + tools); }

        // the project's last line: "Success!      out\Debug\Win\c-bank.exe   0 errors, 0 warnings   0.1 s", or
        // "Failed!       1 error, 0 warnings   0.0 s"
        void EndLine(bool ok, double seconds)
        {
            String^ count = String::Format(System::Globalization::CultureInfo::InvariantCulture, "{0} error{1}, {2} warning{3}   {4:0.0} s",
                                           projectErrors, projectErrors == 1 ? "" : "s", projectWarnings, projectWarnings == 1 ? "" : "s", seconds);
            if (ok) Say(Padded("Success!", 14) + (String::IsNullOrEmpty(shownProgram) ? String::Empty : Shown(shownProgram) + "   ") + count);
            else Say(Padded("Failed!", 14) + count);
            endSaid = true;
        }

        // the reader for the next tool: its diagnostics are filed under `source` when they name no file
        void BeginTool(String^ source, String^ toolName)
        {
            reader = gcnew DiagnosticReader(currentWorkDir, currentPattern, source, toolName);
            toolLines = 0;
            toolHidden = 0;
        }

        // the toolchain's own compilers write UTF-8 (their banner's first character shows it), so their lines are read
        // as UTF-8 unless the toolchain names a code page; the rest write the console's
        static ToolRunOptions^ ToolOptions(ToolRunOptions^ options, bool ownCompiler)
        {
            if (!ownCompiler || options == nullptr || options->OutputCodePage != 0) return options;
            ToolRunOptions^ o = gcnew ToolRunOptions();
            o->SetupScript = options->SetupScript;
            o->Environment = options->Environment;
            o->OutputCodePage = 65001;
            return o;
        }

        // Runs one tool of the build thread (a link, an archive) on the worker `lane` names, what it writes kept until it
        // has ended; then its line, "1> c-bank.exe   link - 0 errors", as a file's (ShowItem). A tool that could not be
        // started gets the hint.
        int RunTool(String^ command, String^ workDir, ToolRunOptions^ options, String^ source, String^ toolName, String^ targetName, bool ownCompiler,
                    String^ what, int lane)
        {
            if (dry) { DryCommand(command, workDir, ToolOptions(options, ownCompiler)); return 0; }
            ToolPass^ pass = gcnew ToolPass();
            pass->Command = command; pass->Options = ToolOptions(options, ownCompiler);
            pass->Source = source; pass->ToolName = toolName; pass->TargetName = targetName;
            capture = pass->Lines;
            System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
            try { pass->Code = runner->Run(command, workDir, pass->Options); }
            finally { capture = nullptr; }
            pass->Took = took->Elapsed;
            pass->Ran = true;
            List<ToolPass^>^ one = gcnew List<ToolPass^>();
            one->Add(pass);
            ShowItem(what, one, lane, workDir);
            return pass->Code;
        }

        // one tool run of a compile step: decided before any tool runs, run on a worker, read back in project order
        ref class ToolPass
        {
        public:
            ToolPass() { Before = gcnew List<String^>(); Lines = gcnew List<String^>(); Code = 0; Ran = false; }
            List<String^>^ Before;      // said before it in a dry run: the part's "$ group (compiler)" line, "[cpp11]  a.cpp  ->  obj\a.s"
            String^ Command;
            ToolRunOptions^ Options;
            String^ Source;             // the file its diagnostics are filed under when they name none
            String^ ToolName;
            String^ TargetName;         // the toolchain the hint names when it cannot be started
            String^ Writes;             // the file it writes, removed when it fails: half an object would look up to date
            String^ Step;               // compile / assemble, the failedStep when it fails
            String^ Refused;            // said after it fails (asm6x refusing assembly on the emulated target), or null
            List<String^>^ Lines;       // what it wrote, in order
            int Code;
            bool Ran;
            TimeSpan Took;
        };

        // a source's compile and the assembly of what it wrote, one after the other on a worker - one line on the screen
        ref class CompileStep
        {
        public:
            CompileStep() { Passes = gcnew List<ToolPass^>(); Size = 0; Started = false; Done = false; UpToDate = false; Lane = 0; }
            List<ToolPass^>^ Passes;
            Int64 Size;                 // its sources' bytes: the largest start first, so the longest compile does not start last
            String^ What;               // the file its line names: "account.c" (a Shalimar program's files, each named)
            String^ Tools;              // an up-to-date file's tools, "c90 -> masm", for its line
            bool UpToDate;              // nothing to run: its line says so
            int Lane;                   // the worker it was given, 1 .. Jobs(): its line begins "1> "
            bool Started;
            volatile bool Done;

            // its tools, "c90 -> masm"
            String^ ToolsShown()
            {
                if (UpToDate) return Tools;
                List<String^>^ names = gcnew List<String^>();
                for each (ToolPass^ p in Passes) names->Add(p->ToolName);
                return String::Join(Arrow, names);
            }
            // it ran to its end, and was not stopped
            bool Finished()
            {
                if (!Done || UpToDate || Passes->Count == 0) return false;
                for each (ToolPass^ p in Passes) if (p->Code == ToolRunner::ExitCancelled) return false;
                return Passes[0]->Ran;
            }
        };

        ref class StepWorker
        {
        public:
            StepWorker(BuildEngine^ engine, CompileStep^ step, String^ workDir) { this->engine = engine; this->step = step; this->workDir = workDir; into = nullptr; }

            void Run()
            {
                ToolRunner^ r = gcnew ToolRunner();
                r->Line += gcnew TextLineHandler(this, &StepWorker::OnLine);
                engine->Enlist(r);
                try
                {
                    for each (ToolPass^ pass in step->Passes)
                    {
                        into = pass->Lines;
                        System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
                        pass->Code = r->Run(pass->Command, workDir, pass->Options);
                        pass->Took = took->Elapsed;
                        pass->Ran = true;
                        if (pass->Code != 0) { RemoveFile(pass->Writes); break; }
                    }
                }
                catch (Exception^ ex)
                {
                    for each (ToolPass^ pass in step->Passes)
                        if (!pass->Ran) { pass->Lines->Add("error: " + ex->Message); pass->Code = ToolRunner::ExitStartFailed; pass->Ran = true; break; }
                }
                finally
                {
                    engine->lanes->Give(step->Lane);
                    engine->Dismiss(r);
                    step->Done = true;
                    engine->stepDone->Set();
                }
            }

        private:
            BuildEngine^ engine;
            CompileStep^ step;
            String^ workDir;
            List<String^>^ into;

            // a ToolRunner hands over its two streams one line at a time
            void OnLine(String^ line) { into->Add(line); }
        };

        void Enlist(ToolRunner^ r)
        {
            System::Threading::Monitor::Enter(workers);
            try { workers->Add(r); if (runner->Cancelled) r->Cancel(); }
            finally { System::Threading::Monitor::Exit(workers); }
        }

        void Dismiss(ToolRunner^ r)
        {
            System::Threading::Monitor::Enter(workers);
            try { workers->Remove(r); }
            finally { System::Threading::Monitor::Exit(workers); }
        }

        void StopWorkers()
        {
            System::Threading::Monitor::Enter(workers);
            try { for each (ToolRunner^ r in workers) r->Cancel(); }
            finally { System::Threading::Monitor::Exit(workers); }
        }

        static bool Empty(CompileStep^ s) { return s->Passes->Count == 0 && !s->UpToDate; }

        // shalimar -S begins a program's assembly with a line "; bridge <file>" for each C or C++ function it calls
        static bool NamesBridges(String^ assembly)
        {
            String^ first = nullptr;
            try
            {
                if (assembly == nullptr || !File::Exists(assembly)) return false;
                StreamReader^ reader = gcnew StreamReader(assembly);
                try { first = reader->ReadLine(); }
                finally { delete reader; }
            }
            catch (Exception^) { }
            return first != nullptr && first->StartsWith("; bridge ", StringComparison::Ordinal);
        }

        static void RemoveFile(String^ path)
        {
            try { if (!String::IsNullOrEmpty(path) && File::Exists(path)) File::Delete(path); } catch (Exception^) { }
        }

        // how many compile steps run at once (Tools > Options > Environment > General): 0 is one per processor
        int Jobs()
        {
            int n = settings->Env->BuildJobs;
            return n > 0 ? n : Math::Max(1, Environment::ProcessorCount);
        }

        // The compile steps on workers, Jobs() at a time, the largest first, each read back in project order once it
        // and those before it are done - so the Output pane, the Error List, the first error and the native question
        // are what one tool after another gave. The first step to fail stops the others (those running are stopped,
        // the rest never start), as the build stopped at it before. -1 when one failed or the build was cancelled, else 0.
        // A step starts when it takes a lane (LanePool) - the build's, shared with the projects building beside this one,
        // as the block's steps take them - and its line begins with that lane, "1> " (1.10.50). After a failure, a step
        // that ended on its own is shown as it ended, the others "not run", as the block's log ends (log.cpp's end).
        int RunSteps(List<CompileStep^>^ steps, String^ workDir)
        {
            if (dry)
            {
                for each (CompileStep^ step in steps)
                    for each (ToolPass^ pass in step->Passes)
                    {
                        for each (String^ s in pass->Before) Say(s);
                        DryCommand(pass->Command, workDir, pass->Options);
                    }
                return 0;
            }
            if (lanes == nullptr) lanes = gcnew LanePool(Jobs());
            List<CompileStep^>^ order = gcnew List<CompileStep^>(steps);
            order->Sort(gcnew Comparison<CompileStep^>(&BuildEngine::LargerFirst));
            int started = 0, read = 0;
            bool failed = false;
            for (;;)
            {
                while (!failed && read < steps->Count && steps[read]->Done)
                    if (ReadBack(steps[read++], workDir) != 0) { failed = true; StopWorkers(); }
                int running = 0;
                for each (CompileStep^ s in steps) if (s->Started && !s->Done) running++;
                if (failed || runner->Cancelled)
                {
                    if (running > 0) { stepDone->WaitOne(100); continue; }
                    if (!runner->Cancelled)
                        for (int i = read; i < steps->Count; i++)
                        {
                            CompileStep^ s = steps[i];
                            if (s->Finished()) ShowItem(s->What, s->Passes, s->Lane, workDir);
                            else NotRun(s->What, s->ToolsShown());
                        }
                    return -1;
                }
                if (read == steps->Count) return 0;
                while (started < order->Count)
                {
                    CompileStep^ next = order[started];
                    if (next->Started) { started++; continue; }        // an up-to-date file: nothing to run
                    int lane = lanes->Take();
                    if (lane == 0) break;           // every lane busy, with this project's steps or another's
                    started++;
                    next->Started = true;
                    next->Lane = lane;
                    System::Threading::Thread^ t = gcnew System::Threading::Thread(
                        gcnew System::Threading::ThreadStart(gcnew StepWorker(this, next, workDir), &StepWorker::Run));
                    t->IsBackground = true;
                    t->Name = "GRIDE compile";
                    t->Start();
                }
                stepDone->WaitOne(100);
            }
        }

        static int LargerFirst(CompileStep^ a, CompileStep^ b) { return b->Size.CompareTo(a->Size); }

        // a finished step read back: its line (ShowItem), or its "up to date" line; 0, or -1 with failedStep where it failed
        int ReadBack(CompileStep^ step, String^ workDir)
        {
            if (step->UpToDate) { Say(Padded(step->What, 13) + step->Tools + " - up to date"); return 0; }
            ToolPass^ failedPass = ShowItem(step->What, step->Passes, step->Lane, workDir);
            if (failedPass == nullptr)
            {
                for each (ToolPass^ pass in step->Passes) if (!pass->Ran) return -1;
                return 0;
            }
            failedStep = failedPass->Step;
            if (failedPass->Refused != nullptr) Say(failedPass->Refused);
            return -1;
        }

        // the build thread's tool (RunTool) hands over its two streams one line at a time: kept until it has ended
        void OnToolLine(String^ line)
        {
            List<String^>^ into = capture;
            if (into == nullptr) return;
            System::Threading::Monitor::Enter(into);
            try { into->Add(line); }
            finally { System::Threading::Monitor::Exit(into); }
        }

        // a tool's line through the diagnostics reader, into the Error List and the counts. A tool failing on every line
        // (an assembler handed a file it cannot read) would bury the list: past its first MaxToolLines lines the errors
        // are still listed, the warnings for the next few hundred lines (a file of many TI #pragma warnings and one real
        // error showed "1 error(s)" and no error row - the review of 2026-12-02); all are counted.
        void ListLine(String^ line)
        {
            DiagnosticReader^ r = reader;
            BuildMessage^ m = r != nullptr ? r->Feed(line) : BuildMessageParser::TryParse(line, currentWorkDir, currentPattern);
            if (++toolLines > MaxToolLines) toolHidden++;
            if (m == nullptr) return;
            if (currentProject != nullptr) m->Project = currentProject->Name;
            if (m->Sev == Severity::Error && m->Line > 0 && !String::IsNullOrEmpty(m->File)) placedError = true;
            summary->Count(m);
            if (toolHidden == 0 || m->Sev == Severity::Error || toolHidden <= 400) Message(m);
        }

        // a row of the Error List the screen already says in its own words (a file's line): listed and counted, not said
        void Listed(Severity sev, String^ file, String^ text)
        {
            BuildMessage^ m = gcnew BuildMessage();
            m->Sev = sev; m->File = file == nullptr ? String::Empty : file; m->Text = text;
            m->Project = currentProject != nullptr ? currentProject->Name : String::Empty;
            summary->Count(sev);
            Message(m);
        }

        void Report(Severity sev, String^ file, String^ text)
        {
            if (dry) { Say((sev == Severity::Error ? "error         " : sev == Severity::Warning ? "warning       " : "note          ") + text); return; }
            BuildMessage^ m = gcnew BuildMessage();
            m->Sev = sev; m->File = file == nullptr ? String::Empty : file; m->Text = text;
            m->Project = currentProject != nullptr ? currentProject->Name : String::Empty;
            summary->Count(sev);
            String^ prefix = "info";
            if (sev == Severity::Error) { prefix = "error"; projectErrors++; }
            else if (sev == Severity::Warning) { prefix = "warning"; projectWarnings++; }
            Say(prefix + ": " + text);
            Message(m);
        }

        void ThreadMain()
        {
            List<BuildRequest^>^ requests = pending;
            BuildRequest^ first = requests[0];
            summary = gcnew BuildSummary();
            summary->Action = first->Action;
            DateTime start = DateTime::Now;
            runner->Reset();
            // what failed, and what was skipped for it, kept across the requests of a batch of one workspace,
            // configuration and target: a project of a later row is not built when a library it uses failed (F3)
            Dictionary<String^, HashSet<GrideProject^>^>^ failedIn = gcnew Dictionary<String^, HashSet<GrideProject^>^>();
            Dictionary<String^, Dictionary<GrideProject^, String^>^>^ blameIn = gcnew Dictionary<String^, Dictionary<GrideProject^, String^>^>();
            try
            {
                for each (BuildRequest^ r in requests)
                {
                    dry = r->DryRun;
                    lanes = gcnew LanePool(Jobs());
                    if (r->Projects->Count > 1 && (r->Action == BuildAction::Build || r->Action == BuildAction::Rebuild || r->Action == BuildAction::Clean))
                    {
                        List<String^>^ names = gcnew List<String^>();
                        for each (GrideProject^ p in r->Projects) names->Add(p->Name);
                        Say("Build order: " + String::Join(", ", names));
                    }
                    if (!GraphUsable(r)) continue;
                    ProjectGraph^ graph = r->Space == nullptr ? nullptr : r->Space->Graph();
                    if (Together(r)) { BuildTogether(r, graph); continue; }
                    String^ key = BatchKey(r);
                    if (!failedIn->ContainsKey(key)) { failedIn[key] = gcnew HashSet<GrideProject^>(); blameIn[key] = gcnew Dictionary<GrideProject^, String^>(); }
                    HashSet<GrideProject^>^ failedHere = failedIn[key];
                    Dictionary<GrideProject^, String^>^ blame = blameIn[key];
                    for each (GrideProject^ p in r->Projects)
                    {
                        if (runner->Cancelled) break;
                        // **a failure stops what depends on it** (4.3): a project whose reference failed, or was skipped for
                        // one that failed, is not started
                        String^ who = r->DryRun ? nullptr : Blamed(graph, p, failedHere, blame);
                        if (who != nullptr)
                        {
                            Say(SkippedLine(p, who));
                            blame[p] = who;
                            summary->Skipped++;
                            continue;
                        }
                        int result = RunProject(p, r);
                        if (result > 0) summary->Succeeded++;
                        else if (result == 0) summary->UpToDate++;
                        else if (result == -2) summary->Skipped++;
                        else { summary->Failed++; failedHere->Add(p); }
                    }
                }
            }
            catch (Exception^ ex)
            {
                Report(Severity::Error, nullptr, "internal build error: " + ex->Message);
                EndLog(-1);
                summary->Failed++;
            }
            summary->Cancelled = runner->Cancelled;
            summary->Elapsed = DateTime::Now - start;
            currentProject = nullptr;

            summary->DryRun = first->DryRun;
            dry = false;
            if (first->DryRun)
            {
                Say("========== DRY RUN ONLY: nothing was built ==========");
                busy = false;
                Finished(summary);
                return;
            }
            String^ verb = "Build";
            if (first->Action == BuildAction::Clean) verb = "Clean";
            else if (first->Action == BuildAction::Rebuild) verb = "Rebuild All";
            if (summary->Cancelled) Say("========== " + verb + " cancelled ==========");
            else Say(String::Format("========== {0}: {1} succeeded, {2} failed, {3} up-to-date, {4} skipped ==========",
                                    verb, summary->Succeeded, summary->Failed, summary->UpToDate, summary->Skipped));
            Say(String::Format("Elapsed {0:0.00} s", summary->Elapsed.TotalSeconds));
            busy = false;
            Finished(summary);
        }

        // ---- one project of a request; several at once (1.10.48) ---------------------------------------------------

        // one project's build - Black's own planner or the block's, the native tools' question after a failure - and its
        // log closed: 1 built, 0 up to date, -1 failed, -2 skipped
        int RunProject(GrideProject^ p, BuildRequest^ r)
        {
            currentProject = p;
            currentWithReferences = WithReferences(p, r);
            projectLines->Clear();
            endSaid = false;
            failedStep = String::Empty;
            placedError = false;
            codeViewWarned = false;
            clSettingsSaid = false;
            installHeadersSaid = false;
            crtSaid = false;
            dry = r->DryRun;
            // Rebuild Project: the project itself from nothing, what it references brought up to date
            BuildRequest^ own = Own(p, r);
            int result = dry ? DryOne(p, own) : BuildOne(p, own, false);
            if (result == -1 && !runner->Cancelled && !dry) result = NativeFallback(p, own);
            EndLog(result);
            return result;
        }

        static BuildRequest^ Own(GrideProject^ p, BuildRequest^ r)
        {
            return r->RebuildOnly != nullptr && r->Action == BuildAction::Rebuild && p != r->RebuildOnly ? r->With(BuildAction::Build) : r;
        }

        static String^ SkippedLine(GrideProject^ p, String^ who) { return "------ Skipped: Project " + p->Name + " - " + who + " failed ------"; }

        // **a failure stops what depends on it** (4.3): the project whose failure p is not built for - one p uses that
        // failed, or the one a use of p was skipped for; null when there is none
        static String^ Blamed(ProjectGraph^ graph, GrideProject^ p, HashSet<GrideProject^>^ failed, Dictionary<GrideProject^, String^>^ blame)
        {
            if (graph == nullptr) return nullptr;
            for each (ProjectUse^ u in graph->UsesOf(p))
            {
                if (failed->Contains(u->Project)) return u->Project->Name;
                String^ who = nullptr;
                if (blame->TryGetValue(u->Project, who)) return who;
            }
            return nullptr;
        }

        // whether a request's projects build at the same time: a Build or Rebuild of several, with more than one lane. A
        // dry run stays each project's text as it is alone, one after another; a Clean only removes folders.
        bool Together(BuildRequest^ r)
        {
            return !r->DryRun && r->Projects->Count > 1 && (r->Action == BuildAction::Build || r->Action == BuildAction::Rebuild) && Jobs() > 1;
        }

        // one project of BuildTogether: what it waits for, and its own engine once it has started
        ref class ProjectRun
        {
        public:
            ProjectRun(BuildEngine^ parent, GrideProject^ p, BuildRequest^ r)
            {
                this->parent = parent; Project = p; Request = r; Waits = gcnew List<ProjectRun^>();
                Started = false; Ended = false; Done = false; Result = -1;
            }
            GrideProject^ Project;
            BuildRequest^ Request;
            BuildEngine^ Engine;            // its own, from the moment it starts
            List<ProjectRun^>^ Waits;       // the projects before it in the order that it uses: it starts when they have ended
            String^ Mark;                   // "fir: ", after the line's worker (Marked)
            bool Alone;                     // built by Black's own planner: nothing builds beside it
            bool Started;
            bool Ended;                     // built, failed or skipped - and counted
            volatile bool Done;             // its thread has ended
            int Result;

            void Run()
            {
                try { Result = Engine->RunProject(Project, Request); }
                catch (Exception^ ex)
                {
                    try { Engine->Report(Severity::Error, nullptr, "internal build error: " + ex->Message); Engine->EndLog(-1); }
                    catch (Exception^) { }
                    Result = -1;
                }
                finally
                {
                    Done = true;
                    parent->projectDone->Set();
                }
            }
            // its lines with its mark to the Output pane, its messages to the Error List - the build's, one at a time
            void Line(String^ s) { parent->Relay(Marked(Mark, s)); }
            void Listed(BuildMessage^ m) { parent->RelayMessage(m); }

        private:
            BuildEngine^ parent;
        };

        void Relay(String^ s)
        {
            System::Threading::Monitor::Enter(outLock);
            try { Output(s); }
            finally { System::Threading::Monitor::Exit(outLock); }
        }

        void RelayMessage(BuildMessage^ m)
        {
            System::Threading::Monitor::Enter(outLock);
            try { Message(m); }
            finally { System::Threading::Monitor::Exit(outLock); }
        }

        // **Projects of one level at once** (1.10.48; the workspace design's decision U5 taken up). A project starts as soon
        // as every project before it in the order that it uses has ended - in ws-signal fir, iir, window and report start
        // together, filters when fir, iir and window are built, app when filters and report are. Each builds in an engine
        // of its own (its tool runner, its log, its diagnostics reader, its flags) on a thread of its own, its steps on
        // the lanes of this build, so no more tools run at once than for one project. Its lines reach the Output pane
        // with its name before them ("fir> "), its messages the Error List under its name, its kept log is its own. A
        // project one of whose uses failed is skipped as before, and the projects that do not reach the failure go on; a
        // project Black's own planner builds (a CCS or Visual Studio project, a toolchain changed from its defaults)
        // builds alone, as every project did in 1.10.47. The counts are the projects', as before; the build's program is
        // the one the last project in the order wrote.
        void BuildTogether(BuildRequest^ r, ProjectGraph^ graph)
        {
            int n = r->Projects->Count;
            array<ProjectRun^>^ runs = gcnew array<ProjectRun^>(n);
            Dictionary<GrideProject^, ProjectRun^>^ before = gcnew Dictionary<GrideProject^, ProjectRun^>();
            for (int i = 0; i < n; i++)
            {
                GrideProject^ p = r->Projects[i];
                ProjectRun^ run = gcnew ProjectRun(this, p, r);
                run->Mark = MarkOf(p);
                run->Alone = WhyNotBlock(p, Own(p, r)) != nullptr;
                if (graph != nullptr)
                    for each (ProjectUse^ u in graph->UsesOf(p))
                    {
                        ProjectRun^ w = nullptr;
                        if (before->TryGetValue(u->Project, w) && !run->Waits->Contains(w)) run->Waits->Add(w);
                    }
                runs[i] = run;
                if (!before->ContainsKey(p)) before[p] = run;
            }
            HashSet<GrideProject^>^ failedHere = gcnew HashSet<GrideProject^>();
            Dictionary<GrideProject^, String^>^ blame = gcnew Dictionary<GrideProject^, String^>();
            array<String^>^ programs = gcnew array<String^>(n);
            int ended = 0;
            try
            {
                for (;;)
                {
                    // the projects that have ended, counted
                    int running = 0;
                    bool alone = false;
                    for (int i = 0; i < n; i++)
                    {
                        ProjectRun^ run = runs[i];
                        if (!run->Started || run->Ended) continue;
                        if (!run->Done) { running++; if (run->Alone) alone = true; continue; }
                        run->Ended = true;
                        ended++;
                        Leave(run->Engine);
                        summary->Add(run->Engine->summary);
                        programs[i] = run->Engine->summary->Program;
                        if (run->Result > 0) summary->Succeeded++;
                        else if (run->Result == 0) summary->UpToDate++;
                        else if (run->Result == -2) summary->Skipped++;
                        else { summary->Failed++; failedHere->Add(run->Project); }
                    }
                    if (runner->Cancelled)
                    {
                        if (running == 0) break;          // what had not started is not counted, as one after another
                    }
                    else
                    {
                        // those that can start, in the order: their uses have ended - or one failed, and they are skipped
                        for (int i = 0; i < n && !alone; i++)
                        {
                            ProjectRun^ run = runs[i];
                            if (run->Started || run->Ended) continue;
                            String^ who = Blamed(graph, run->Project, failedHere, blame);
                            if (who != nullptr)
                            {
                                Relay(run->Mark + SkippedLine(run->Project, who));
                                blame[run->Project] = who;
                                summary->Skipped++;
                                run->Ended = true;
                                ended++;
                                continue;
                            }
                            bool ready = true;
                            for each (ProjectRun^ w in run->Waits) if (!w->Ended) { ready = false; break; }
                            if (!ready) continue;
                            if (run->Alone && running > 0) break;     // it waits for the others to end; nothing after it starts first
                            Start(run);
                            running++;
                            if (run->Alone) alone = true;
                        }
                        if (ended == n) break;
                    }
                    projectDone->WaitOne(100);
                }
            }
            catch (Exception^)
            {
                // nothing may go on building once the build has ended: what runs is stopped and waited for
                for each (ProjectRun^ run in runs) if (run->Started && !run->Done) run->Engine->Cancel();
                for each (ProjectRun^ run in runs) while (run->Started && !run->Done) projectDone->WaitOne(100);
                for each (ProjectRun^ run in runs) if (run->Started) Leave(run->Engine);
                throw;
            }
            for (int i = 0; i < n; i++) if (programs[i] != nullptr) summary->Program = programs[i];
        }

        // a project of BuildTogether started: its engine, sharing this build's settings, lanes and question, counting
        // for itself (added to the build's when it ends), its lines and messages relayed
        void Start(ProjectRun^ run)
        {
            BuildEngine^ e = gcnew BuildEngine(settings);
            e->lanes = lanes;
            e->summary = gcnew BuildSummary();
            e->summary->Action = summary->Action;
            e->summary->Program = nullptr;          // set only where the project's build names its program
            e->Asker = Asker;
            e->Output += gcnew TextLineHandler(run, &ProjectRun::Line);
            e->Message += gcnew BuildMessageHandler(run, &ProjectRun::Listed);
            lanes->Watch(e->stepDone);
            run->Engine = e;
            run->Started = true;
            System::Threading::Monitor::Enter(children);
            try { children->Add(e); }
            finally { System::Threading::Monitor::Exit(children); }
            if (runner->Cancelled) e->Cancel();
            System::Threading::Thread^ t = gcnew System::Threading::Thread(gcnew System::Threading::ThreadStart(run, &ProjectRun::Run));
            t->IsBackground = true;
            t->Name = "GRIDE build " + run->Project->Name;
            t->Start();
        }

        void Leave(BuildEngine^ e)
        {
            lanes->Unwatch(e->stepDone);
            System::Threading::Monitor::Enter(children);
            try { children->Remove(e); }
            finally { System::Threading::Monitor::Exit(children); }
        }

        // ---- the native-tools question (White's nativeFallbackWanted) -----------------------------
        // A failed build the vendor's tools might make: one of the project's own assembler/linker
        // failed, the compilers found no fault in the source, nothing in the output names an
        // unresolved or duplicate symbol, and the settings say to ask. Yes builds again with the
        // target's nativeAssembler / nativeLinker; no, or nobody to ask, and the build stands.
        int NativeFallback(GrideProject^ p, BuildRequest^ r)
        {
            if (!settings->Env->AskNativeTools) return -1;
            if (failedStep != "assemble" && failedStep != "link") return -1;
            if (placedError) return -1;
            // lnk6x says "unresolved symbol(s)" and TI's linker "unresolved symbols remain": neither was among these, and a
            // name missing from the project's own libraries offered TI's linker, which misses it the same (2026-12-16)
            for each (String^ fault in gcnew array<String^>{ "unresolved external", "undefined symbol", "unresolved symbol", "no symbol index", "LNK2001", "LNK2019", "LNK1120",
                                                             "LNK2005", "already defined", "multiply defined", "redefined" })
                if (OutputHas(fault)) return -1;
            // A C6747 build the block plans is linked by GRIDE's lnk6x whatever is asked (compile.dll: TI's linker wants TI's
            // runtime, which the block does not carry), so a yes built the same again; and Black's own planner links RTS6x
            // unless TI's compiler directory is named, where TI's linker always stops on __TI_STACK_END (seen 2026-12-16, a
            // CCS project with TI 8.5.0). The offer stands only where TI's runtime goes with TI's linker.
            if (ToolchainRules::IsEmulated(r->TargetKind) && (WhyNotBlock(p, r) == nullptr || !ToolchainRules::TiNamed())) return -1;
            Target t = r->TargetKind;
            ToolchainDefinitions^ defs = ToolchainDefinitions::Current;
            ToolchainSettings^ tc = settings->Toolchain(t);
            bool emulated = ToolchainRules::IsEmulated(t);
            ToolDefinition^ nas = emulated ? nullptr : defs->ToolFor(t, "nativeAssembler");
            ToolDefinition^ nld = defs->ToolFor(t, "nativeLinker");
            bool as = nas != nullptr && !String::IsNullOrWhiteSpace(tc->Assembler);
            bool ld = nld != nullptr && !String::IsNullOrWhiteSpace(tc->Linker);
            if (!as && !ld) return -1;
            String^ ours = as && ld ? RoleName(t, "assembler", tc->Assembler) + " and " + RoleName(t, "linker", tc->Linker)
                                    : as ? RoleName(t, "assembler", tc->Assembler) : RoleName(t, "linker", tc->Linker);
            String^ theirs = emulated ? nld->Name : as && ld ? "Visual Studio's " + nas->Name + " and " + nld->Name : as ? "Visual Studio's " + nas->Name : "Microsoft's " + nld->Name;
            String^ nasPath = as ? tc->ResolveFor("nativeAssembler", nas->Exe) : nullptr;
            String^ nldPath = ld ? tc->ResolveFor("nativeLinker", nld->Exe) : nullptr;
            bool available = (!as || (nasPath != nullptr && File::Exists(nasPath))) && (!ld || (nldPath != nullptr && File::Exists(nldPath)));
            if (!available)
            {
                Say("The project's own " + ours + " did not build it, and " + theirs +
                    (emulated ? " is not on this machine - Tools names TI's C6000 compiler directory" : " are not on this machine - no Visual Studio was found"));
                return -1;
            }
            String^ question = "The project's own " + ours + " did not build it. Use " + theirs + " for this build instead?";
            if (Asker == nullptr)
            {
                Say(question + " (nothing here can ask - the build stands)");
                return -1;
            }
            if (!Asker(question)) return -1;
            Say("building again with " + theirs + " in place of the project's " + ours + ", as asked");
            failedStep = String::Empty;
            int again = BuildOne(p, r, true);
            Say(again > 0 ? "[built with " + theirs + ", not GRIDE's " + ours + "]" : "[not built: " + theirs + " failed as well]");
            return again;
        }

        // the printed name of a tool the settings name (masm for masm.exe)
        static String^ ToolName(String^ tool)
        {
            ToolDefinition^ d = ToolchainDefinitions::Current->ToolByName(tool);
            return d != nullptr ? d->Name : Path::GetFileNameWithoutExtension(tool);
        }

        // the printed name of the tool a role names, when the setting still names it (link.exe is
        // "link" as GRIDE's linker and "link.exe" as the Debug linker, Microsoft's)
        static String^ RoleName(Target t, String^ role, String^ tool)
        {
            ToolDefinition^ d = ToolchainDefinitions::Current->ToolFor(t, role);
            if (d != nullptr && d->HasName(tool)) return d->Name;
            return ToolName(tool);
        }

        // the definition of the program a compile runs: the chosen compiler's when the program is its own,
        // the tool's the definitions know the program as (cl.exe named in the C++ slot is cl), else null
        static ToolDefinition^ ProgramDefinition(CompilerKind tool, String^ program)
        {
            ToolDefinition^ own = ToolchainRules::Definition(tool);
            if (own != nullptr && own->HasName(program)) return own;
            return String::IsNullOrEmpty(program) ? nullptr : ToolchainDefinitions::Current->ToolByName(program);
        }

        // which compilers the build's sources go to: cl, or anything else (another compiler, an assembly file)
        void PartsOf(GrideProject^ p, List<String^>^ sources, bool% cl, bool% other)
        {
            cl = false; other = false;
            for each (String^ src in sources)
            {
                Language lang = SourceLanguage(p, src);
                if (lang != Language::Assembly && CompilerOf(p, src, lang) == CompilerKind::Cl) cl = true;
                else other = true;
            }
        }

        // a Visual Studio project's own cl settings (its ClCompile values) as the switches the tool's
        // projectSettings name, in the table's order, then the file's additional options; a setting the
        // table does not name goes to `unmapped`. Empty for any other project.
        static String^ ProjectToolFlags(GrideProject^ p, BuildConfiguration^ cfg, ToolDefinition^ d, List<String^>^ unmapped)
        {
            if (p == nullptr || !p->IsVs || p->Vs == nullptr || p->Vs->Reading == nullptr || d == nullptr) return String::Empty;
            String^ name;
            if (!p->Vs->MappedConfigs->TryGetValue(cfg->Config, name)) return String::Empty;
            VsProjectConfig^ c = p->Vs->Reading->Config(name);
            if (c == nullptr) return String::Empty;
            List<String^>^ flags = gcnew List<String^>();
            for each (String^ setting in d->ProjectSettingOrder)
            {
                String^ value;
                if (!c->ClSettings->TryGetValue(setting, value)) continue;
                String^ f = d->ProjectSettingFlag(setting, value);
                if (!String::IsNullOrWhiteSpace(f)) flags->Add(f->Trim());
            }
            if (unmapped != nullptr)
                for each (KeyValuePair<String^, String^> kv in c->ClSettings)
                    if (d->ProjectSettingFlag(kv.Key, kv.Value) == nullptr) unmapped->Add(kv.Key + " " + kv.Value);
            if (c->AdditionalOptions->Length > 0) flags->Add(c->AdditionalOptions);
            return String::Join(" ", flags);
        }

        // ---- one step's tool: the path, the template and the name, chosen by the rules --------------
        ref class Step
        {
        public:
            String^ Path; String^ Cmd; String^ Name; String^ Macro; String^ Role;
        };

        // the assembler of a step: the vendor's when asked, the CodeView path for a Debug build on a
        // target carrying CodeView (clang; the target's own when clang is not there, with a warning), else the target's
        Step^ AssemblerFor(ToolchainSettings^ tc, Target t, bool debug, bool native, CompilerKind tool)
        {
            ToolchainDefinitions^ defs = ToolchainDefinitions::Current;
            Step^ s = gcnew Step();
            if (native && !ToolchainRules::IsEmulated(t))
            {
                ToolDefinition^ d = defs->ToolFor(t, "nativeAssembler");
                if (d != nullptr)
                {
                    s->Path = tc->ResolveFor("nativeAssembler", d->Exe); s->Name = d->Name; s->Macro = "NativeAssembler"; s->Role = "nativeAssembler";
                    s->Cmd = "\"$(NativeAssembler)\" " + d->OperationArgs("assemble");
                    return s;
                }
            }
            if (!codeViewMissing && ToolchainRules::DebugsWithCodeView(tool, t, debug) && !ToolchainRules::OwnCodeView(tool, t, debug) &&
                !String::IsNullOrWhiteSpace(tc->DebugAssembler) && !String::IsNullOrWhiteSpace(tc->DebugAssembleCmd))
            {
                String^ path = tc->ResolveFor("debugAssembler", tc->DebugAssembler);
                if (File::Exists(path))
                {
                    s->Path = path; s->Name = RoleName(t, "debugAssembler", tc->DebugAssembler); s->Macro = "DebugAssembler"; s->Role = "debugAssembler"; s->Cmd = tc->DebugAssembleCmd;
                    return s;
                }
                if (!codeViewWarned && !quietTools)
                {
                    codeViewWarned = true;
                    Report(Severity::Warning, nullptr, RoleName(t, "debugAssembler", tc->DebugAssembler) + " not found: " + path + " - a Debug build's CodeView goes through it; assembled with " +
                           RoleName(t, "assembler", tc->Assembler) + " instead, so the debugger will see no lines (looked in " + tc->LookedIn(tc->DebugAssembler) + ")");
                }
            }
            s->Path = tc->ResolveFor("assembler", tc->Assembler); s->Name = RoleName(t, "assembler", tc->Assembler); s->Macro = "Assembler"; s->Role = "assembler"; s->Cmd = tc->AssembleCmd;
            return s;
        }

        // the linker of the build: the vendor's when asked; Microsoft's link.exe for cl's objects (the Debug
        // linker's, else the vendor's - cl's objects want its CRT); link.exe /DEBUG for a CodeView Debug build; else the target's
        Step^ LinkerFor(ToolchainSettings^ tc, Target t, bool debug, bool native, bool codeView, bool microsoft)
        {
            ToolchainDefinitions^ defs = ToolchainDefinitions::Current;
            Step^ s = gcnew Step();
            if (native)
            {
                ToolDefinition^ d = defs->ToolFor(t, "nativeLinker");
                if (d != nullptr)
                {
                    s->Path = tc->ResolveFor("nativeLinker", d->Exe); s->Name = d->Name; s->Macro = "NativeLinker"; s->Role = "nativeLinker";
                    s->Cmd = "\"$(NativeLinker)\" " + d->OperationArgs("link");
                    return s;
                }
            }
            TargetDefinition^ td = defs->TargetOf(t);
            if (microsoft && td != nullptr && td->Host)
            {
                if (!String::IsNullOrWhiteSpace(tc->DebugLinker) && !String::IsNullOrWhiteSpace(tc->DebugLinkCmd))
                {
                    String^ path = tc->ResolveFor("debugLinker", tc->DebugLinker);
                    if (File::Exists(path))
                    {
                        s->Path = path; s->Name = RoleName(t, "debugLinker", tc->DebugLinker); s->Macro = "DebugLinker"; s->Role = "debugLinker"; s->Cmd = tc->DebugLinkCmd;
                        return s;
                    }
                }
                ToolDefinition^ d = defs->ToolFor(t, "nativeLinker");
                String^ theirs = d == nullptr ? nullptr : tc->ResolveFor("nativeLinker", d->Exe);
                if (theirs != nullptr && File::Exists(theirs))
                {
                    s->Path = theirs; s->Name = d->Name; s->Macro = "NativeLinker"; s->Role = "nativeLinker";
                    s->Cmd = "\"$(NativeLinker)\" " + d->OperationArgs("link");
                    return s;
                }
                if (!quietTools)
                    Report(Severity::Warning, nullptr, "Microsoft's link.exe not found - cl's objects are linked with it; linked with " + RoleName(t, "linker", tc->Linker) +
                       " instead (looked in " + tc->LookedIn(String::IsNullOrWhiteSpace(tc->DebugLinker) ? (d == nullptr ? String::Empty : d->Exe) : tc->DebugLinker) + ")");
            }
            if (codeView && !String::IsNullOrWhiteSpace(tc->DebugLinker) && !String::IsNullOrWhiteSpace(tc->DebugLinkCmd))
            {
                String^ path = tc->ResolveFor("debugLinker", tc->DebugLinker);
                if (File::Exists(path))
                {
                    s->Path = path; s->Name = RoleName(t, "debugLinker", tc->DebugLinker); s->Macro = "DebugLinker"; s->Role = "debugLinker"; s->Cmd = tc->DebugLinkCmd;
                    return s;
                }
                if (!quietTools)
                    Report(Severity::Warning, nullptr, "Microsoft's " + RoleName(t, "debugLinker", tc->DebugLinker) + " not found: " + path + " - a Debug build's PDB needs it; linked with " +
                       RoleName(t, "linker", tc->Linker) + " instead, so the debugger will see no lines (looked in " + tc->LookedIn(tc->DebugLinker) + ")");
            }
            s->Path = tc->ResolveFor("linker", tc->Linker); s->Name = RoleName(t, "linker", tc->Linker); s->Macro = "Linker"; s->Role = "linker"; s->Cmd = tc->LinkCmd;
            return s;
        }

        // ---- per project -------------------------------------------------------------
        // =====================================================================================================
        //  The block (compile.dll, common\Common_Compilation_Design.md): since 2026-11-13 it plans Build, Rebuild,
        //  Clean and Compile File of a GRIDE project, and Black runs its steps and prints its log. What follows is
        //  the running; BuildProject below is Black's own planner, which still builds what the block does not plan
        //  yet - CCS and Visual Studio projects, Assemble Only, Link Only - and any target whose toolchain page is
        //  changed from its defaults (the block reads no template from settings.json: design D5).
        // =====================================================================================================

        // Black's own planner or the block's: one project of one request
        int BuildOne(GrideProject^ p, BuildRequest^ r, bool native)
        {
            projectErrors = 0;
            projectWarnings = 0;
            String^ why = WhyNotBlock(p, r);
            if (why == nullptr) return BuildByBlock(p, r, native);
            if (why->Length > 0) Say("[" + why + " - this build is planned by Black's own planner, not by compile.dll]");
            // a reference's library is linked by the block's plan alone: Black's own planner says so and goes on
            String^ unlinked = UnlinkedReferences(p, r);
            if (unlinked != nullptr) Report(Severity::Warning, nullptr, unlinked);
            return BuildProject(p, r, native);
        }

        // **the header folders of a project's libraries, for Black's own planner** (F6), by the block's rule (plan.cpp
        // references()): every library reached through references that link, through any depth of libraries; of each,
        // its "exports" "include" folders, or - it says no "exports" - the folders of the headers it lists
        List<String^>^ ReferencedIncludes(GrideProject^ p, BuildRequest^ r)
        {
            List<String^>^ given = gcnew List<String^>();
            if (r->Space == nullptr || p->References->Count == 0) return given;
            ProjectGraph^ g = r->Space->Graph();
            HashSet<GrideProject^>^ seen = gcnew HashSet<GrideProject^>();
            seen->Add(p);
            List<GrideProject^>^ todo = gcnew List<GrideProject^>();
            todo->Add(p);
            for (int i = 0; i < todo->Count; i++)
                for each (ProjectUse^ u in g->UsesOf(todo[i]))
                {
                    GrideProject^ q = u->Project;
                    if (u->ByName || !u->Link || !ProjectGraph::IsLibrary(q, r->Config) || !seen->Add(q)) continue;
                    todo->Add(q);
                    if (q->ExportsSaid)
                    {
                        for each (String^ e in q->ExportIncludes)
                            if (!String::IsNullOrWhiteSpace(e))
                            {
                                String^ d = Path::GetFullPath(q->ToAbsolute(Filled(q, e->Trim())));
                                if (!given->Contains(d)) given->Add(d);
                            }
                    }
                    else
                        for each (String^ f in q->AllFiles())
                            if (IsHeader(f) && File::Exists(f))
                            {
                                String^ d = Path::GetDirectoryName(Path::GetFullPath(f));
                                if (!given->Contains(d)) given->Add(d);
                            }
                }
            return given;
        }

        // "app's references are linked only when compile.dll plans the build - filters is not linked"; null where the
        // project links no project's library (a library links nothing: the program that uses it links what it uses)
        String^ UnlinkedReferences(GrideProject^ p, BuildRequest^ r)
        {
            if (r->Space == nullptr || (r->Action != BuildAction::Build && r->Action != BuildAction::Rebuild)) return nullptr;
            if (ProjectGraph::IsLibrary(p, r->Config)) return nullptr;
            List<GrideProject^>^ libraries = gcnew List<GrideProject^>();
            for each (ProjectUse^ u in r->Space->Graph()->UsesOf(p))
                if (!u->ByName && u->Link && ProjectGraph::IsLibrary(u->Project, r->Config)) libraries->Add(u->Project);
            if (libraries->Count == 0) return nullptr;
            return p->Name + "'s references are linked only when compile.dll plans the build - " + ProjectGraph::NamesAnd(libraries) +
                   (libraries->Count == 1 ? " is" : " are") + " not linked";
        }

        // the projects a project reaches are all built in this run, before it: the block plans it knowing their libraries
        // are not there yet in a dry run (compile 1.22's withReferences); else a library not built is the block's error
        bool WithReferences(GrideProject^ p, BuildRequest^ r)
        {
            if (r->Space == nullptr || p->References->Count == 0) return false;
            List<GrideProject^>^ reached = r->Space->Graph()->Order(p);
            int at = r->Projects->IndexOf(p);
            for each (GrideProject^ q in reached)
            {
                if (q == p) continue;
                int i = r->Projects->IndexOf(q);
                if (i < 0 || i > at) return false;
            }
            // and every reference names a project of the workspace: one that is not there is the block's error to say
            return ProjectGraph::Unresolved(r->Space->Projects, p)->Count == 0;
        }

        // **The graph checked before anything is built** (4.3, 4.8): the block reads the .pro files of the request's
        // projects it plans; a ring, a reference that is not there, two projects of one name, a library linked that
        // does not build for the target go to the Error List under the project whose .pro holds them, and nothing of
        // the request is built - those projects count as failed, the others as skipped. False then.
        bool GraphUsable(BuildRequest^ r)
        {
            if (r->Action != BuildAction::Build && r->Action != BuildAction::Rebuild) return true;
            if (!RingFree(r)) return false;
            if (Block::Problem != nullptr) return true;
            List<String^>^ roots = gcnew List<String^>();
            bool references = false;
            for each (GrideProject^ p in r->Projects)
            {
                if (WhyNotBlock(p, r) != nullptr) continue;
                roots->Add(p->FilePath);
                if (p->References->Count > 0) references = true;
            }
            if (!references) return true;
            BlockGraph^ g = Block::Graph(roots, r->Config, ToolchainRules::Arch(r->TargetKind), r->WorkspaceDir);
            if (g == nullptr) return true;
            HashSet<GrideProject^>^ named = gcnew HashSet<GrideProject^>();
            for each (BlockProblem^ pr in g->Problems)
            {
                if (pr->Severity == "note") continue;
                GrideProject^ owner = ProjectGraph::FindByPath(r->Projects, pr->File);
                if (owner == nullptr && r->Space != nullptr) owner = r->Space->FindProjectByPath(pr->File);
                currentProject = owner;
                Report(pr->Severity == "error" ? Severity::Error : Severity::Warning, String::IsNullOrEmpty(pr->File) ? nullptr : pr->File, pr->Text);
                if (pr->Severity == "error" && owner != nullptr) named->Add(owner);
            }
            currentProject = nullptr;
            if (g->Usable) return true;
            Say("------ The references of these projects do not make a graph that can be built: nothing is built ------");
            for each (GrideProject^ p in r->Projects)
            {
                if (named->Contains(p)) summary->Failed = summary->Failed + 1;
                else summary->Skipped = summary->Skipped + 1;
            }
            if (named->Count == 0) summary->Failed = summary->Failed + 1;
            return false;
        }

        // **a ring of uses refused whichever planner builds** (F4): the block reads a .pro's references alone, but the
        // workspace's graph also holds the dependsOn names - a .pro's, a Visual Studio solution's order, a CCS project's
        // entry. A ring there that a project of the request is in is said as the Build Order dialog says it, under the
        // ring's first project, and nothing of the request is built: the ring's projects count as failed, the others
        // as skipped. False then.
        bool RingFree(BuildRequest^ r)
        {
            if (r->Space == nullptr) return true;
            HashSet<GrideProject^>^ asked = gcnew HashSet<GrideProject^>(r->Projects);
            HashSet<GrideProject^>^ ringed = gcnew HashSet<GrideProject^>();
            List<List<GrideProject^>^>^ rings = r->Space->Graph()->RingProjects();
            bool any = false;
            for each (List<GrideProject^>^ ring in rings)
            {
                bool ours = false;
                for each (GrideProject^ p in ring) if (asked->Contains(p)) ours = true;
                if (!ours) continue;
                any = true;
                List<String^>^ names = gcnew List<String^>();
                for each (GrideProject^ p in ring) { names->Add(p->Name); ringed->Add(p); }
                currentProject = ring[0];
                Report(Severity::Error, String::IsNullOrEmpty(ring[0]->FilePath) ? nullptr : ring[0]->FilePath,
                       "a cycle of references: " + String::Join(" -> ", names) + " - none of these is built");
            }
            currentProject = nullptr;
            if (!any) return true;
            Say("------ The references of these projects do not make a graph that can be built: nothing is built ------");
            for each (GrideProject^ p in r->Projects)
            {
                if (ringed->Contains(p)) summary->Failed = summary->Failed + 1;
                else summary->Skipped = summary->Skipped + 1;
            }
            return false;
        }

        // null when the block plans this build; else why not ("" for what needs no saying)
        String^ WhyNotBlock(GrideProject^ p, BuildRequest^ r)
        {
            if (r->Action != BuildAction::Build && r->Action != BuildAction::Rebuild && r->Action != BuildAction::Clean &&
                r->Action != BuildAction::CompileFile) return String::Empty;
            if (p->IsImported || (p->IsReadOnly && !p->IsCcs3)) return String::Empty;   // CCS 7.4, Visual Studio: the design's step 8
            if (String::IsNullOrEmpty(p->FilePath) || !File::Exists(p->FilePath)) return String::Empty;   // a lone file's project is never written
            if (!String::IsNullOrEmpty(Environment::GetEnvironmentVariable("GRIDE_OLD_PLANNER"))) return "GRIDE_OLD_PLANNER is set";
            if (Block::Problem != nullptr) return Block::Problem;
            ToolchainSettings^ tc = settings->Toolchain(r->TargetKind);
            if (!String::Equals(JsonWriter::Write(tc->ToJson()), JsonWriter::Write(tc->Defaults()->ToJson())))
                return "Tools > Options > Toolchains > " + tc->Name + " is changed from its defaults";
            return nullptr;
        }

        static String^ OutlookWord()
        {
            try { return "Black " + System::Reflection::Assembly::GetEntryAssembly()->GetName()->Version->ToString(3); }
            catch (Exception^) { return "Black"; }
        }

        BlockPlan^ PlanByBlock(GrideProject^ p, BuildRequest^ r, bool native)
        {
            BlockAction action = r->Action == BuildAction::Rebuild ? BlockAction::Rebuild : r->Action == BuildAction::Clean ? BlockAction::Clean
                               : r->Action == BuildAction::CompileFile ? BlockAction::CompileFile : BlockAction::Build;
            return Block::Plan(p->FilePath, r->Config, ToolchainRules::Arch(r->TargetKind), action,
                               r->SingleFile == nullptr ? String::Empty : Path::GetFullPath(r->SingleFile), native,
                               r->WorkspaceDir, settings->Env->ShowCommandLines, OutlookWord(), CcsEdits::Text(p)->Length > 0 ? CcsEdits::Text(p) : "{}",   // a .pjt's changes as this model holds them ("{}" none: not the file's)
                               currentWithReferences && p == currentProject);
        }

        // one step of a plan on a worker: its tool run, everything it wrote kept
        ref class BlockWorker
        {
        public:
            BlockWorker(BuildEngine^ engine, BlockStep^ step) { this->engine = engine; this->step = step; text = gcnew StringBuilder(); Code = 0; Done = false; Started = false; }
            property int Code;
            property double Seconds;
            property bool Started;
            property int Lane;          // the worker it was given, 1 .. Jobs(): its lines begin "1> " (compile 1.22)
            volatile bool Done;
            property String^ Text { String^ get() { return text->ToString(); } }
            void Run()
            {
                ToolRunner^ r = gcnew ToolRunner();
                r->Line += gcnew TextLineHandler(this, &BlockWorker::OnLine);
                engine->Enlist(r);
                try
                {
                    ToolRunOptions^ o = gcnew ToolRunOptions();
                    o->Environment = step->Environment;
                    o->OutputCodePage = step->Utf8 ? 65001 : 0;
                    System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
                    Code = r->Run(step->CommandLine, step->Directory, o);
                    Seconds = took->Elapsed.TotalSeconds;
                }
                catch (Exception^ ex) { text->AppendLine("error: " + ex->Message); Code = ToolRunner::ExitStartFailed; }
                finally
                {
                    engine->lanes->Give(Lane);
                    engine->Dismiss(r);
                    Done = true;
                    engine->stepDone->Set();
                }
            }
        private:
            BuildEngine^ engine;
            BlockStep^ step;
            StringBuilder^ text;
            void OnLine(String^ line) { System::Threading::Monitor::Enter(text); try { text->AppendLine(line); } finally { System::Threading::Monitor::Exit(text); } }
        };

        // the block's lines in the Output pane, as they are; a tool that wrote very much is cut on the screen (its
        // lines are whole in the log)
        void SayLog(List<String^>^ lines)
        {
            int shown = 0;
            for each (String^ s in lines)
            {
                if (++shown > MaxToolLines + 4) continue;
                Say(s);
            }
            if (shown > MaxToolLines + 4) Say(String::Format("      [{0} more line(s): Build > Show Build Log has them all]", shown - MaxToolLines - 4));
        }

        // a step's own lines through the diagnostics reader, for the Error List and the counts
        bool ReadDiagnostics(BlockStep^ step, String^ text)
        {
            String^ source = step->Kind == "link" || step->Kind == "archive" || String::IsNullOrEmpty(step->Source) ? nullptr : step->Source;
            DiagnosticReader^ r = gcnew DiagnosticReader(currentWorkDir, currentPattern, source, step->Tool);
            for each (String^ line in text->Split(gcnew array<wchar_t>{ L'\n' }))
            {
                String^ l = line->TrimEnd(L'\r');
                if (l->Length == 0) continue;
                BuildMessage^ m = r->Feed(l);
                if (m == nullptr) continue;
                if (currentProject != nullptr) m->Project = currentProject->Name;
                if (m->Sev == Severity::Error && m->Line > 0 && !String::IsNullOrEmpty(m->File)) placedError = true;
                summary->Count(m);
                Message(m);
            }
            return r->First != nullptr;
        }

        // returns 1 = built, 0 = up to date, -1 = failed, -2 = skipped - as BuildProject
        int BuildByBlock(GrideProject^ p, BuildRequest^ r, bool native)
        {
            Target t = r->TargetKind;
            String^ actionName = r->Action == BuildAction::Clean ? "Clean" : r->Action == BuildAction::Rebuild ? "Rebuild All" : "Build";
            Say(String::Format("------ {0} started: Project {1}, Configuration {2} | {3} ------", actionName, p->Name, r->Config, TargetInfo::Name(t)));
            currentWorkDir = p->ProjectDir;
            currentPattern = nullptr;
            BlockPlan^ plan = PlanByBlock(p, r, native);
            if (plan == nullptr) { Report(Severity::Error, nullptr, Block::Problem); return -1; }
            try
            {
                // what the block found: into the Error List here; the log's head prints the same lines
                for each (BlockProblem^ pr in plan->Problems)
                {
                    if (pr->Severity == "note") continue;
                    BuildMessage^ m = gcnew BuildMessage();
                    m->Sev = pr->Severity == "error" ? Severity::Error : Severity::Warning;
                    m->File = pr->File; m->Text = pr->Text; m->Project = p->Name;
                    summary->Count(m->Sev);
                    Message(m);
                }
                if (!plan->Runnable) { SayLog(plan->Begin()); SayLog(plan->End(0)); failedStep = "plan"; return -1; }
                if (plan->Steps->Count == 0 && plan->Cleans->Count == 0 && plan->CleanFiles->Count == 0)
                {
                    // nothing to do: a project that builds for another target, a library, an emulateOnly project
                    for each (String^ s in plan->Begin()) Say(s);
                    return plan->Problems->Count > 0 ? -2 : 1;
                }
                for each (String^ dir in plan->Cleans) CleanDir(dir);
                CleanFiles(plan->CleanFiles);
                if (r->Action == BuildAction::Clean) return 1;

                System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
                plan->WriteFiles();
                SayLog(plan->Begin());
                int result = RunBlockSteps(plan);
                plan->SaveStamps();
                if (runner->Cancelled) return -1;
                SayLog(plan->End(took->Elapsed.TotalSeconds));
                if (result < 0) return -1;
                summary->Program = plan->Program;
                return result;
            }
            finally { delete plan; }
        }

        // The steps wave by wave: within a wave, Jobs() at a time; each step asked whether it is up to date when its
        // wave begins - the wave before has by then rewritten what it reads - and read back in the plan's order, so
        // the Output pane, the Error List and the log are what one tool after another gave. The first step to fail
        // stops the rest. 1 when something ran, 0 when every step was up to date, -1 when one failed or was cancelled.
        // A step starts when it takes a lane (LanePool): the lanes are the build's, shared with the projects building beside
        // this one (1.10.48).
        int RunBlockSteps(BlockPlan^ plan)
        {
            int n = plan->Steps->Count, at = 0;
            if (lanes == nullptr) lanes = gcnew LanePool(Jobs());
            bool anyRan = false;
            while (at < n)
            {
                int end = at;
                while (end < n && plan->Steps[end]->Wave == plan->Steps[at]->Wave) end++;
                array<BlockWorker^>^ workers = gcnew array<BlockWorker^>(end - at);
                for (int i = at; i < end; i++)
                    workers[i - at] = plan->IsUpToDate(i) ? nullptr : gcnew BlockWorker(this, plan->Steps[i]);
                int read = at, started = at;
                bool failed = false;
                for (;;)
                {
                    while (!failed && read < end && (workers[read - at] == nullptr || workers[read - at]->Done))
                    {
                        BlockWorker^ w = workers[read - at];
                        if (w == nullptr) SayLog(plan->UpToDate(read));
                        else
                        {
                            anyRan = true;
                            BlockStep^ step = plan->Steps[read];
                            String^ text = w->Text;
                            bool placed = ReadDiagnostics(step, text);
                            // as ShowItem: a step that failed with nothing the list could read still gets its row
                            if (w->Code != 0 && w->Code != ToolRunner::ExitCancelled && w->Code != ToolRunner::ExitStartFailed && !placed)
                                Report(Severity::Error, String::IsNullOrEmpty(step->Source) ? nullptr : step->Source,
                                       String::Format("{0} stopped with code {1} and no message the list could place - the Output pane has what it said", step->Tool, w->Code));
                            if (w->Code == ToolRunner::ExitStartFailed)
                            {
                                text += step->Tool + " could not be run: " + step->Program + "\r\n";
                                // and in the Error List, as Black's own planner says it: the log alone had it
                                Report(Severity::Error, String::IsNullOrEmpty(step->Source) ? nullptr : step->Source,
                                       step->Tool + " could not be run: " + step->Program);
                            }
                            plan->Ran(read, w->Code == 0);
                            SayLog(plan->Finished(read, w->Code, text, w->Seconds, w->Lane));
                            if (w->Code != 0)
                            {
                                failed = true;
                                failedStep = step->Kind;
                                for each (String^ o in step->Outputs) RemoveFile(o);      // half an object would look up to date
                                StopWorkers();
                            }
                        }
                        read++;
                    }
                    int running = 0;
                    for each (BlockWorker^ w in workers) if (w != nullptr && w->Started && !w->Done) running++;
                    if (failed || runner->Cancelled)
                    {
                        if (running == 0) return -1;
                    }
                    else
                    {
                        if (read == end) break;
                        while (started < end)
                        {
                            BlockWorker^ next = workers[started - at];
                            if (next == nullptr) { started++; continue; }
                            int lane = lanes->Take();
                            if (lane == 0) break;           // every lane busy, with this project's steps or another's
                            started++;
                            next->Started = true;
                            next->Lane = lane;
                            System::Threading::Thread^ th = gcnew System::Threading::Thread(gcnew System::Threading::ThreadStart(next, &BlockWorker::Run));
                            th->IsBackground = true;
                            th->Name = "GRIDE build step";
                            th->Start();
                            running++;
                        }
                    }
                    stepDone->WaitOne(100);
                }
                at = end;
            }
            return anyRan ? 1 : 0;
        }

        // ---- the dry run (Build > Dry Run; the design's 5.2) ---------------------------------------------------
        // One project's build as a script, and nothing run: "DRY RUN ONLY", every command of a full build written
        // whole, "DRY RUN ONLY - end". A project the block plans gets the block's text. Any other - a CCS project,
        // a Visual Studio project, a file built without a project, a target whose toolchain page is changed - is
        // planned by Black's own planner with `dry` set: it goes through the whole build, and where it would run a
        // tool, clean a folder or write a file, it says so instead. Returns 1; -1 when the plan has an error.
        int DryOne(GrideProject^ p, BuildRequest^ r)
        {
            currentWorkDir = p->ProjectDir;
            dryEnvironment = gcnew List<String^>();
            BuildRequest^ full = gcnew BuildRequest();
            full->Projects = r->Projects; full->Config = r->Config; full->TargetKind = r->TargetKind;
            full->WorkspaceDir = r->WorkspaceDir; full->DryRun = true;
            full->Action = BuildAction::Build;
            String^ why = WhyNotBlock(p, full);
            if (why == nullptr)
            {
                BlockPlan^ plan = PlanByBlock(p, full, false);
                if (plan != nullptr)
                {
                    try
                    {
                        for each (String^ line in plan->DryRun()->Split(gcnew array<String^>{ "\r\n" }, StringSplitOptions::RemoveEmptyEntries)) Say(line);
                        return plan->Runnable ? 1 : -1;
                    }
                    finally { delete plan; }
                }
                why = Block::Problem;
            }
            // Black's own planner: every step, whatever is up to date - a Rebuild that cleans nothing
            full->Action = BuildAction::Rebuild;
            String^ kind = p->IsCcs ? "a CCS project" : p->IsVs ? "a Visual Studio project"
                         : (String::IsNullOrEmpty(p->FilePath) || !File::Exists(p->FilePath)) ? "a file built without a project" : why;
            Say("DRY RUN ONLY - nothing was compiled, assembled or linked: these are the commands a full build would run");
            Say(String::Format("GRIDE build   {0}   {1}   {2}   {3:dd-MM-yyyy HH:mm:ss}   {4}", p->Name, r->Config, ToolchainRules::Arch(r->TargetKind), DateTime::Now, OutlookWord()));
            Say("planner       Black's own: " + kind + (p->IsImported ? " is read from its own files, which compile.dll does not plan yet" : String::Empty));
            Say("project       " + (String::IsNullOrEmpty(p->FilePath) ? p->ProjectDir : p->FilePath));
            Say("folder        " + p->ProjectDir + "   (every command runs here)");
            int result;
            try { result = BuildProject(p, full, false); }
            catch (Exception^ ex) { Say("error         " + ex->Message); result = -1; }
            if (result == -2) Say("nothing       this project is not built for " + TargetInfo::Name(r->TargetKind));
            else if (result < 0) Say("not runnable  the errors above stand in the way of this build");
            Say("DRY RUN ONLY - end");
            return result < 0 && result != -2 ? -1 : 1;
        }

        // a command of a dry run, written whole: each variable it is given said once (again when its value changes),
        // then the line
        void DryCommand(String^ command, String^ workDir, ToolRunOptions^ options)
        {
            if (options != nullptr && !String::IsNullOrWhiteSpace(options->SetupScript))
                Say("      through cmd.exe, after: call " + options->SetupScript->Trim());
            List<String^>^ env = options == nullptr || options->Environment == nullptr ? gcnew List<String^>() : options->Environment;
            for each (String^ v in env)
            {
                if (dryEnvironment->Contains(v)) continue;       // said before, with this value
                dryEnvironment->Add(v);
                Say("      set " + v);
            }
            Say("      " + command);
        }

        // a file a build would write for a tool (the C6747's linker command file): named, and its lines shown
        void DryFile(String^ file, String^ text)
        {
            Say("writes        " + file);
            for each (String^ line in text->Replace("\r", String::Empty)->TrimEnd(L'\n')->Split(L'\n')) Say("      | " + line);
        }

    public:
        // where the block keeps the log of a project's builds (obj\<Config>\<Target>\<project>.build.log), for
        // Build > Show Build Log; null where the block does not plan the project
        String^ LogFileOf(GrideProject^ p, String^ config, Target target, String^ workspaceDir)
        {
            BuildRequest^ r = gcnew BuildRequest();
            r->Config = config; r->TargetKind = target; r->Action = BuildAction::Build; r->WorkspaceDir = workspaceDir;
            if (WhyNotBlock(p, r) != nullptr) return nullptr;
            BlockPlan^ plan = PlanByBlock(p, r, false);
            if (plan == nullptr) return nullptr;
            try { return plan->LogFile; }
            finally { delete plan; }
        }

        // the names a project's lists may use - $(GrideLib), a "paths" name ... - as a build of it would know them: the
        // tree's and the Prebuilt Library dialog's look for a prebuilt library's files (1.10.47)
        NamedPaths^ NamesFor(GrideProject^ p, String^ config, Target target, String^ workspaceDir)
        {
            BuildRequest^ r = gcnew BuildRequest();
            r->Config = config; r->TargetKind = target; r->Action = BuildAction::Build; r->WorkspaceDir = workspaceDir;
            return NamesOf(p, gcnew BuildConfiguration(config, target), settings->Toolchain(target), r);
        }

        // the folders a prebuilt library's path may be written under by name (the Prebuilt Library dialog): GRIDE's lib
        // folder as GrideLib, then each name of the .pro's "paths" and of settings.json's, filled in
        Dictionary<String^, String^>^ NamedFolders(GrideProject^ p, String^ config, Target target, String^ workspaceDir)
        {
            NamedPaths^ n = NamesFor(p, config, target, workspaceDir);
            Dictionary<String^, String^>^ r = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            String^ lib = n->Expand("$(GrideLib)");
            if (!lib->Contains("$(")) r["GrideLib"] = lib;
            for each (KeyValuePair<String^, String^> kv in p->Paths)
                if (!r->ContainsKey(kv.Key)) r[kv.Key] = n->Expand(kv.Value);
            try
            {
                JsonValue^ doc = File::Exists(settings->FilePath) ? JsonParser::ParseFile(settings->FilePath) : nullptr;
                JsonValue^ named = doc == nullptr ? nullptr : doc->GetObject("paths");
                if (named != nullptr)
                    for each (String^ k in named->KeyNames)
                        if (!r->ContainsKey(k)) r[k] = n->Expand(named->GetString(k, String::Empty));
            }
            catch (Exception^) { }
            for each (String^ k in gcnew List<String^>(r->Keys))
                if (r[k] == nullptr || r[k]->Contains("$(") || !Path::IsPathRooted(r[k])) r->Remove(k);
            return r;
        }

    private:
        // **Black's own planner**: returns 1 = built, 0 = up to date, -1 = failed, -2 = skipped. Its screen is the
        // block's (compile 1.24, Setup 1.10.50): a line a file, the link's or archive's line, and last "Success!" with what
        // it wrote and the counts, or "Failed!" - not after a Clean, a dry run, a project not built for the target, or a
        // cancelled build, which the block's log does not end so either.
        int BuildProject(GrideProject^ p, BuildRequest^ r, bool native)
        {
            System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
            shownProgram = nullptr;
            referenceIncludes = ReferencedIncludes(p, r);
            int result = PlanAndBuild(p, r, native);
            if (!dry && result != -2 && r->Action != BuildAction::Clean && !runner->Cancelled) EndLine(result >= 0, took->Elapsed.TotalSeconds);
            return result;
        }

        // an up-to-date file's tools, "c90 -> masm", as its build would run them - only looked up, nothing reported
        String^ ToolsOf(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, Target t, Language lang, CompilerKind tool, bool crossOnly,
                        bool debug, bool native, BuildAction action)
        {
            List<String^>^ tools = gcnew List<String^>();
            bool writesObject = false;
            if (lang != Language::Assembly && action != BuildAction::AssembleOnly)
            {
                String^ compiler = tc->ResolveFor(ToolchainRules::RoleOf(tool), tc->CompilerFor(tool));
                String^ templ = tc->CompileCmd;
                if (tool == CompilerKind::Cl || tool == CompilerKind::HostCxx) { if (!String::IsNullOrWhiteSpace(tc->CompileCmdCl)) templ = tc->CompileCmdCl; }
                else if (ToolchainRules::IsShalimar(tool) && !String::IsNullOrWhiteSpace(tc->CompileCmdShalimar)) templ = tc->CompileCmdShalimar;
                writesObject = templ != nullptr && templ->Contains("$(ObjFile)");
                ToolDefinition^ ran = ProgramDefinition(tool, compiler);
                tools->Add(ran != nullptr ? ran->Name : Path::GetFileNameWithoutExtension(compiler));
            }
            bool emulated = ToolchainRules::IsEmulated(t);
            if (!writesObject && !crossOnly && !(emulated && p->EmulateOnly && p->CcsLibraryName(cfg->Config) == nullptr) && !String::IsNullOrEmpty(tc->AssembleCmd))
            {
                quietTools = true;
                try { tools->Add(AssemblerFor(tc, t, debug, native, tool)->Name); }
                finally { quietTools = false; }
            }
            return String::Join(Arrow, tools);
        }

        // the linker a link of this build takes, by name ("link", "lnk6x"), for an "up to date" or "not run" line - only
        // looked up, nothing reported
        String^ LinkerName(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, Target t, List<String^>^ sources, bool debug, bool native, bool codeView)
        {
            bool emulated = ToolchainRules::IsEmulated(t);
            bool clObjects = false, otherObjects = false;
            PartsOf(p, sources, clObjects, otherObjects);
            bool clangCodeView = codeView || (debug && !emulated && !native && !codeViewMissing && !ownCodeView && NeedsClang(p, cfg, t) &&
                                              ToolchainRules::DebugsWithCodeView(CompilerKind::C90, t, debug));
            quietTools = true;
            try { return LinkerFor(tc, t, debug, native, clangCodeView, clObjects && !emulated)->Name; }
            finally { quietTools = false; }
        }

        int PlanAndBuild(GrideProject^ p, BuildRequest^ r, bool native)
        {
            Target t = r->TargetKind;
            planTarget = t;
            String^ actionName = "Build";
            if (r->Action == BuildAction::Clean) actionName = "Clean";
            else if (r->Action == BuildAction::Rebuild) actionName = "Rebuild All";
            if (!dry) Say(String::Format("------ {0} started: Project {1}, Configuration {2} | {3} ------",
                               actionName, p->Name, r->Config, TargetInfo::Name(t)));

            if (!p->SupportsTarget(t))
            {
                Say("Project " + p->Name + " does not list target " + TargetInfo::Name(t) + " - skipped.");
                return -2;
            }

            // A CCS project holding only one of Debug / Release has no other to build. GRIDE's default configuration was built
            // in its place - none of the project's include paths, defines or exclusions, GRIDE's flat memory - and written
            // into the CCS folder, with no word (the review of 2026-12-02).
            if (p->IsCcs && p->Ccs != nullptr && p->Ccs->Reading != nullptr && p->Ccs->Reading->Configs->Count > 0 && r->Action != BuildAction::Clean)
            {
                bool wantsDebug = String::Compare(r->Config, "Debug", true) == 0;
                bool has = false;
                for each (CcsConfig^ c in p->Ccs->Reading->Configs) if (c->IsDebug == wantsDebug) has = true;
                if (!has)
                {
                    Report(Severity::Error, nullptr, "the CCS project " + p->Name + " has no " + r->Config + " configuration - choose " +
                           (wantsDebug ? "Release" : "Debug") + " on the toolbar");
                    return -1;
                }
            }

            ToolchainSettings^ tc = settings->Toolchain(t);
            BuildConfiguration^ cfg = p->ConfigurationFor(r->Config, t);
            p->Names = NamesOf(p, cfg, tc, r);
            if (r->Action != BuildAction::Clean && !NamesKnown(p, cfg, tc)) return -1;
            String^ objDir = p->ToAbsolute(cfg->ObjDir);
            String^ outDir = p->ToAbsolute(cfg->OutDir);
            bool debug = cfg->IsDebug;
            bool emulated = ToolchainRules::IsEmulated(t);
            currentWorkDir = p->ProjectDir;
            currentPattern = BuildMessageParser::Compile(tc->ErrorPattern);
            if (currentPattern == nullptr && !String::IsNullOrWhiteSpace(tc->ErrorPattern))
                Report(Severity::Warning, nullptr, "the error pattern of toolchain " + tc->Name + " is not a valid regular expression and is ignored");
            ToolRunOptions^ run = RunOptions(tc, t);
            bool viaSetup = !String::IsNullOrWhiteSpace(tc->SetupScript);   // tools may then come from the script's PATH

            // a Debug build's line table goes through clang (Visual Studio's C++ Clang tools); without it the
            // compilers write MASM and masm and the linker make the program - said once, before anything runs,
            // so masm is never handed clang's assembly
            codeViewMissing = false;
            ownCodeView = false;
            if (debug && !native && !emulated && !viaSetup && r->Action != BuildAction::Clean && ToolchainRules::DebugsWithCodeView(CompilerKind::C90, t, true) &&
                NeedsClang(p, cfg, t))
            {
                String^ clang = String::IsNullOrWhiteSpace(tc->DebugAssembler) ? String::Empty : tc->ResolveFor("debugAssembler", tc->DebugAssembler);
                if (clang->Length == 0 || !File::Exists(clang) || String::IsNullOrWhiteSpace(tc->DebugAssembleCmd))
                {
                    codeViewMissing = true;
                    codeViewWarned = true;
                    Report(Severity::Warning, nullptr, RoleName(t, "debugAssembler", tc->DebugAssembler) + " not found - this Debug build has no source line table: " +
                           RoleName(t, "assembler", tc->Assembler) + " and " + RoleName(t, "linker", tc->Linker) + " make the program, the debugger shows no lines " +
                           "(Visual Studio's \"C++ Clang tools for Windows\" add it; looked in " + tc->LookedIn(tc->DebugAssembler) + ")");
                }
            }

            if (r->Action == BuildAction::Clean || r->Action == BuildAction::Rebuild)
            {
                // OutDir "." or "..\" would otherwise empty the project (or a parent) folder
                if (!CanClean(p, objDir, "object") || !CanClean(p, outDir, "output")) return -1;
                if (!dry)
                {
                    CleanDir(objDir);
                    if (!PathUtil::SamePath(objDir, outDir)) CleanDir(outDir);
                }
                if (r->Action == BuildAction::Clean) return 1;
            }

            // a build whose program could not be written where it would go is refused
            for each (String^ dir in gcnew array<String^>{ outDir, objDir })
            {
                String^ why = dry ? nullptr : Unwritable(dir);       // the probe makes the folder: not in a dry run
                if (why != nullptr) { Report(Severity::Error, nullptr, why); return -1; }
            }
            if (!dry) PrepareLog(p, objDir);

            MacroExpander^ mx = BaseMacros(p, cfg, tc, r);
            List<String^>^ objects = gcnew List<String^>();
            bool anyWork = false;
            DateTime newestHeader = NewestHeader(p);

            List<String^>^ sources = BuildableFiles(p, cfg->Config);
            List<String^>^ named = sources;      // the file set object names are chosen from
            if (r->Action != BuildAction::CompileFile)
            {
                String^ unlisted = UnlistedSources(p, cfg);         // compile 1.21: a source no group takes, said once
                if (unlisted->Length > 0) Report(Severity::Warning, nullptr, unlisted);
            }
            if (r->Action == BuildAction::CompileFile)
            {
                sources = gcnew List<String^>();
                if (r->SingleFile != nullptr)
                {
                    String^ single = Path::GetFullPath(r->SingleFile);
                    sources->Add(single);
                    if (!named->Contains(single)) named->Add(single);
                }
            }
            Dictionary<String^, String^>^ stems = StemMap(p, named);
            // a Shalimar program is one compilation of every .shl (Compile File takes the one file alone)
            List<String^>^ unit = r->Action == BuildAction::CompileFile ? gcnew List<String^>() : ShalimarUnit(p, sources);
            bool unitDone = false;
            bool shalimarProgram = false;
            String^ shalimarSource = nullptr;       // the Shalimar program's file, and the assembly its compiler writes
            String^ shalimarAssembly = nullptr;
            bool boundSaid = false;         // c90 selected, and a C++ file binds the project to cpp11: said once (compile 1.21)
            bool crossTarget = false;
            CompilerKind crossTool = CompilerKind::C90;
            bool codeView = false;
            String^ lastFolder = nullptr;

            // A Debug program's objects carry their own CodeView whether this run compiled them or not: the link is told
            // /DEBUG by what the sources are, not by what was compiled now. Link Only, and a build that only linked again,
            // wrote no PDB - the debugger bound no breakpoint and the program ran to its end (the review of 2026-12-02).
            for each (String^ src in sources)
            {
                Language srcLang = SourceLanguage(p, src);
                if (srcLang == Language::Assembly) continue;
                CompilerKind srcTool = CompilerOf(p, src, srcLang);
                String^ srcTempl = tc->CompileCmd;
                if (srcTool == CompilerKind::Cl || srcTool == CompilerKind::HostCxx) { if (!String::IsNullOrWhiteSpace(tc->CompileCmdCl)) srcTempl = tc->CompileCmdCl; }
                else if (ToolchainRules::IsShalimar(srcTool) && !String::IsNullOrWhiteSpace(tc->CompileCmdShalimar)) srcTempl = tc->CompileCmdShalimar;
                if (srcTempl != nullptr && !srcTempl->Contains("$(ObjFile)") && ToolchainRules::OwnCodeView(srcTool, t, debug)) ownCodeView = true;
            }

            // ---- compile + assemble each source: every step decided here, in project order, before any tool
            // runs; then RunSteps runs them Jobs() at a time ----
            if (r->Action != BuildAction::LinkOnly)
            {
                List<CompileStep^>^ steps = gcnew List<CompileStep^>();
                for each (String^ src in sources)
                {
                    if (runner->Cancelled) return -1;
                    Language lang = SourceLanguage(p, src);
                    String^ name = stems[src];
                    List<String^>^ group = nullptr;
                    if (lang == Language::Shalimar && unit->Count > 1)
                    {
                        if (unitDone) continue;
                        unitDone = true;
                        group = unit;
                        name = ProgramStem(p, cfg);
                    }
                    String^ asmFile = lang == Language::Assembly ? src : Path::Combine(objDir, name + tc->AsmExt);
                    String^ objFile = Path::Combine(objDir, name + tc->ObjExt);
                    objects->Add(objFile);
                    // an assembly source of the project's own on the emulated target: the emulator runs the assembly in
                    // the objects' folder, and a file written by hand is not there - a line that brings it in is, as the
                    // block writes one (compile 1.7)
                    if (lang == Language::Assembly && ToolchainRules::IsEmulated(t))
                    {
                        try
                        {
                            String^ stub = Path::Combine(objDir, Path::GetFileName(src));
                            String^ text = "; written by GRIDE for the emulator, which runs the assembly in this folder: the project's own source\r\n        .copy \"" + Path::GetFullPath(src) + "\"\r\n";
                            if (String::Compare(Path::GetFullPath(stub), Path::GetFullPath(src), true) != 0 &&
                                (!File::Exists(stub) || File::ReadAllText(stub) != text)) { Directory::CreateDirectory(objDir); File::WriteAllText(stub, text); }
                        }
                        catch (Exception^) { }
                    }

                    // which compiler takes the file: the folder's word, else the project's, else the language (White's resolve);
                    // c90 named in a project a C++ file binds to cpp11 gives way to it, and the build says so once (compile 1.21)
                    CompilerKind tool = CompilerOf(p, src, lang);
                    CompilerKind named = NamedCompiler(p, src);
                    if (lang != Language::Assembly && named != CompilerKind::Auto && tool != named && !ToolchainRules::CanCompile(named, lang) && !boundSaid)
                    {
                        boundSaid = true;
                        String^ cppFile = GrideProject::CppFileOf(p->Folders);
                        Report(Severity::Info, String::Empty, ToolchainRules::Name(named) + " is selected, but " + (cppFile == nullptr ? "the project has a C++ file" : Path::GetFileName(cppFile) + " is C++") +
                               ", so the whole project is compiled by " + ToolchainRules::Name(tool) + ", its .c files as C++");
                    }
                    if (lang != Language::Assembly && !ToolchainRules::CanCompile(tool, lang))
                    {
                        Report(Severity::Error, src, ToolchainRules::Refusal(tool, lang));
                        return -1;
                    }
                    // a packing of 1, 2 or 4 for the C6747's c90 or cpp11: the block's plan error, said once, nothing built
                    // - and a "structAlignment" that is none of the values, refused as compile.dll refuses it (2026-12-31)
                    String^ packingRefused = p->StructAlignmentProblem();
                    if (packingRefused == nullptr)
                        packingRefused = lang == Language::Assembly || (tool != CompilerKind::C90 && tool != CompilerKind::Cpp11) ? nullptr :
                                         GrideProject::StructAlignmentRefusal(p->StructAlignmentFor(cfg->Config), t);
                    if (packingRefused != nullptr)
                    {
                        Report(Severity::Error, nullptr, packingRefused);
                        return -1;
                    }
                    if (lang == Language::Shalimar) { shalimarProgram = true; shalimarSource = src; shalimarAssembly = asmFile; }
                    // a cross host target only reaches assembly on this machine (whyNotRun)
                    bool crossOnly = lang != Language::Assembly && !ToolchainRules::RunsHere(tool, t);
                    if (crossOnly) { crossTarget = true; crossTool = tool; }

                    DateTime newestSource = File::GetLastWriteTime(src);
                    if (group != nullptr) for each (String^ g in group) if (File::GetLastWriteTime(g) > newestSource) newestSource = File::GetLastWriteTime(g);
                    String^ made = crossOnly ? asmFile : objFile;
                    // what the compile depends on beside the source and the headers, kept beside what it makes
                    String^ signature = lang == Language::Assembly ? gcnew String("assembly") : CompileSignature(p, cfg, tc, tool, lang, t, debug);
                    String^ signatureFile = made + ".sig";
                    bool sameSignature = false;
                    try { sameSignature = File::Exists(signatureFile) && File::ReadAllText(signatureFile) == signature; } catch (Exception^) { }
                    bool upToDate = r->Action == BuildAction::Build && File::Exists(made) && sameSignature &&
                                    File::GetLastWriteTime(made) >= newestSource &&
                                    File::GetLastWriteTime(made) >= newestHeader;
                    String^ what = group != nullptr ? String::Join(" ", Leaves(group)) : Path::GetFileName(src);
                    if (upToDate)
                    {
                        // its line says so, in its place: "account.c    c90 -> masm - up to date"
                        CompileStep^ same = gcnew CompileStep();
                        same->What = what;
                        same->UpToDate = true;
                        same->Tools = ToolsOf(p, cfg, tc, t, lang, tool, crossOnly, debug, native, r->Action);
                        same->Started = true;
                        same->Done = true;
                        steps->Add(same);
                        continue;
                    }
                    anyWork = true;
                    if (!dry) { try { File::WriteAllText(signatureFile, signature); } catch (Exception^) { } }

                    mx->Set("Source", src);
                    mx->Set("Sources", group != nullptr ? MacroExpander::JoinQuoted(group) : MacroExpander::JoinQuoted(gcnew array<String^>{ src }));
                    mx->Set("SourceDir", Path::GetDirectoryName(src));
                    mx->Set("Name", name);
                    mx->Set("AsmFile", asmFile);
                    mx->Set("ObjFile", objFile);
                    SetCompilerMacros(mx, tool, lang, p, cfg, tc);
                    CompileStep^ step = gcnew CompileStep();
                    step->What = what;
                    for each (String^ f in group != nullptr ? group : gcnew List<String^>(gcnew array<String^>{ src }))
                        if (File::Exists(f)) step->Size += (gcnew FileInfo(f))->Length;
                    steps->Add(step);

                    if (lang != Language::Assembly && r->Action != BuildAction::AssembleOnly)
                    {
                        ToolPass^ compile = gcnew ToolPass();
                        // the "$ group (compiler)" line as each part starts
                        String^ folder = p->FolderOfFile(src);
                        String^ heading = (String::IsNullOrEmpty(folder) ? p->Name : folder) + " (" + ToolchainRules::Name(tool) + ")";
                        if (heading != lastFolder) { compile->Before->Add("$ " + heading); lastFolder = heading; }

                        String^ compiler = tc->ResolveFor(ToolchainRules::RoleOf(tool), tc->CompilerFor(tool));
                        if (!File::Exists(compiler) && !viaSetup)
                        {
                            Report(Severity::Error, src, ToolchainRules::Name(tool) + " not found: " + compiler +
                                   "  (looked in " + tc->LookedIn(tc->CompilerFor(tool)) + "; set it in Tools > Options > Toolchains > " + tc->Name + ")");
                            return -1;
                        }
                        mx->Set("Compiler", compiler);
                        String^ templ = tc->CompileCmd;
                        if (tool == CompilerKind::Cl || tool == CompilerKind::HostCxx) { if (!String::IsNullOrWhiteSpace(tc->CompileCmdCl)) templ = tc->CompileCmdCl; }
                        else if (ToolchainRules::IsShalimar(tool) && !String::IsNullOrWhiteSpace(tc->CompileCmdShalimar)) templ = tc->CompileCmdShalimar;
                        // the line names the program that runs and the file it writes: a template naming $(ObjFile)
                        // has the compiler write the object itself (cl, or cl.exe named in the C++ slot), else the assembly
                        bool writesObject = templ->Contains("$(ObjFile)");
                        ToolDefinition^ ran = ProgramDefinition(tool, compiler);
                        String^ ranName = ran != nullptr ? ran->Name : Path::GetFileNameWithoutExtension(compiler);
                        String^ shownSources = group != nullptr ? String::Join(" ", Leaves(group)) : Path::GetFileName(src);
                        compile->Before->Add(String::Format("[{0}]  {1}  ->  {2}", ranName, shownSources, PathUtil::MakeRelative(p->ProjectDir, writesObject ? objFile : asmFile)));
                        bool own = !writesObject && ToolchainRules::OwnCodeView(tool, t, debug);
                        bool cv = !writesObject && !own && !codeViewMissing && ToolchainRules::DebugsWithCodeView(tool, t, debug);
                        if (own) ownCodeView = true;
                        List<String^>^ optionEnv = ToolchainRules::OptionEnvironment(p->Options, ToolchainRules::Definition(tool), cfg->Config);
                        // the toolchain's own compilers write UTF-8; a program the definitions know is read as they say
                        bool utf8 = ran != nullptr ? String::Compare(ran->OutputEncoding, "utf-8", true) == 0 : tool != CompilerKind::Cl && tool != CompilerKind::HostCxx;
                        compile->Command = mx->Expand(templ);
                        compile->Options = ToolOptions(CompileOptions(run, tc, cv, optionEnv), utf8);
                        compile->Source = src; compile->ToolName = ranName; compile->TargetName = tc->Name;
                        compile->Writes = writesObject ? objFile : asmFile;
                        compile->Step = "compile";
                        step->Passes->Add(compile);
                        if (writesObject) continue;      // the compiler writes the object itself: nothing to assemble
                        if (cv) codeView = true;
                    }

                    if (crossOnly) continue;
                    // the assembly is the program: vm6747 runs it - but a CCS library's objects are what ar6x archives (the review
                    // of 2026-12-17: with emulateOnly set nothing was assembled, and ar6x was handed objects that were not there)
                    if (emulated && p->EmulateOnly && p->CcsLibraryName(cfg->Config) == nullptr) continue;
                    if (String::IsNullOrEmpty(tc->AssembleCmd)) continue;
                    Step^ as = AssemblerFor(tc, t, debug, native, tool);
                    if (!File::Exists(as->Path) && !viaSetup)
                    {
                        Report(Severity::Error, src, as->Name + " not found: " + as->Path +
                               "  (looked in " + tc->LookedIn(as->Role == "assembler" ? tc->Assembler : as->Path) + "; set it in Tools > Options > Toolchains > " + tc->Name + ")");
                        return -1;
                    }
                    mx->Set(as->Macro, as->Path);
                    ToolPass^ assemble = gcnew ToolPass();
                    assemble->Before->Add(String::Format("[{0}]  {1}  ->  {2}", as->Name, Path::GetFileName(asmFile), PathUtil::MakeRelative(p->ProjectDir, objFile)));
                    assemble->Command = mx->Expand(as->Cmd);
                    // compact instructions off is the assembler's to honour (cpp11 -S only passes the word to an asm6x it runs)
                    if (emulated && p->Options != nullptr && p->Options->Value(cfg->Config, "asm.compress") == "0") assemble->Command += " --no_compress";
                    assemble->Options = run;
                    assemble->Source = asmFile; assemble->ToolName = as->Name; assemble->TargetName = tc->Name;
                    assemble->Writes = objFile;
                    assemble->Step = "assemble";
                    if (emulated) assemble->Refused = as->Name + " refused the assembly - the emulator would run it, but it is not a TI program";
                    step->Passes->Add(assemble);
                }
                steps->RemoveAll(gcnew Predicate<CompileStep^>(&BuildEngine::Empty));
                if (RunSteps(steps, p->ProjectDir) != 0)
                {
                    // the archive or the link the failure did not reach: "not run       c-bank.exe   link"
                    if (!dry && !runner->Cancelled && !crossTarget && (r->Action == BuildAction::Build || r->Action == BuildAction::Rebuild))
                    {
                        String^ library = p->CcsLibraryName(cfg->Config);
                        if (library != nullptr) NotRun(library, "ar6x");
                        else if (!(emulated && p->EmulateOnly) && !p->IsLibrary && objects->Count > 0)
                            NotRun(Path::GetFileName(BuildEngine::ProgramPath(p, cfg)), LinkerName(p, cfg, tc, t, sources, debug, native, codeView));
                    }
                    return -1;
                }
            }
            else
            {
                for each (String^ src in sources)
                    objects->Add(Path::Combine(objDir, stems[src] + tc->ObjExt));
                if (unit->Count > 1)
                {
                    for each (String^ s in unit) objects->Remove(Path::Combine(objDir, stems[s] + tc->ObjExt));
                    objects->Add(Path::Combine(objDir, ProgramStem(p, cfg) + tc->ObjExt));
                    shalimarProgram = true;
                }
            }

            if (crossTarget)
            {
                Say(ToolchainRules::WhyNotRun(crossTool, t));
                Say("[assembly written to " + PathUtil::MakeRelative(p->ProjectDir, objDir) + " - nothing here assembles or links it]");
                return 1;
            }
            if (r->Action == BuildAction::CompileFile || r->Action == BuildAction::AssembleOnly) return 1;
            // A Shalimar program that calls C or C++ has a bridge for each function, written beside its assembly: the
            // block's plan assembles and links them with the C and C++, and this planner has no step for them
            if (NamesBridges(shalimarAssembly))
            {
                Report(Severity::Error, shalimarSource, Path::GetFileName(shalimarSource) + " calls C or C++ functions (uses <...> = name(...)): such a program is built " +
                       "from a project, by compile.dll's plan - Black's own planner, which builds this, does not link them");
                return -1;
            }
            // **A CCS library** (2026-12-17): its objects archived with ar6x into the configuration's .lib, written afresh -
            // no link, no linker command file, nothing to run
            String^ libraryName = p->CcsLibraryName(cfg->Config);
            if (libraryName != nullptr)
            {
                summary->Program = String::Empty;
                if (objects->Count == 0) { Report(Severity::Warning, nullptr, "library " + p->Name + " has no source files to archive"); return 1; }
                String^ library = Path::Combine(p->ToAbsolute(cfg->OutDir), libraryName);
                String^ archiver = tc->ResolveFor("archiver", "ar6x");
                String^ signature = String::Join("\n", objects);
                String^ signatureFile = library + ".sig";
                bool same = false;
                try { same = File::Exists(signatureFile) && File::ReadAllText(signatureFile) == signature; } catch (Exception^) { }
                bool upToDate = !anyWork && same && r->Action == BuildAction::Build && File::Exists(library);
                if (upToDate)
                    for each (String^ o in objects)
                        if (File::Exists(o) && File::GetLastWriteTime(o) > File::GetLastWriteTime(library)) upToDate = false;
                shownProgram = library;
                if (upToDate) { Say(Padded(libraryName, 13) + "ar6x - up to date"); return 0; }
                if (!dry)
                {
                    PathUtil::EnsureDirectory(Path::GetDirectoryName(library));
                    try { if (File::Exists(library)) File::Delete(library); } catch (Exception^) { }
                }
                if (dry) Say("$ ar6x " + objects->Count + " objects -o " + libraryName);
                // its line, "1> MathLib.lib  ar6x - 0 errors", what it said under it
                if (RunTool(PathUtil::Quote(archiver) + " -r " + PathUtil::Quote(library) + " " + MacroExpander::JoinQuoted(objects), p->ProjectDir, run, nullptr, "ar6x", tc->Name, false,
                            libraryName, 1) != 0)
                    return -1;
                if (!dry) { try { File::WriteAllText(signatureFile, signature); } catch (Exception^) { } }
                if (dry) Say("would build   " + library);
                // archived: a build that succeeded (0 is "up to date" to the summary, which counted MathLib's first build so)
                return dry ? 0 : 1;
            }
            if (emulated && p->EmulateOnly)
            {
                Say("[no .out: the project says emulateOnly - Run is Emulate on vm6747]");
                summary->Program = String::Empty;
                return 1;
            }
            if (objects->Count == 0)
            {
                Report(Severity::Warning, nullptr, "project " + p->Name + " has no source files to build");
                return 1;
            }
            if (p->IsLibrary)
            {
                Say("Library project: objects are kept in " + PathUtil::MakeRelative(p->ProjectDir, objDir));
                return anyWork ? 1 : 0;
            }

            // ---- link ----
            String^ program = BuildEngine::ProgramPath(p, cfg);
            // What the link depends on beside the objects' times: which objects they are, the command file and its time,
            // the libraries and the flags. A source taken out of the project, an edited .cmd or another heap size linked
            // nothing, and the program still held the old (the review of 2026-12-02).
            List<String^>^ linkParts = gcnew List<String^>(objects);
            String^ ownCmd = LinkerCmdOf(p, cfg);
            linkParts->Add(ownCmd);
            try { if (ownCmd->Length > 0 && File::Exists(ownCmd)) linkParts->Add(File::GetLastWriteTimeUtc(ownCmd).Ticks.ToString()); } catch (Exception^) { }
            if (cfg->Libs != nullptr) linkParts->Add(String::Join(";", cfg->Libs));
            if (cfg->LibDirs != nullptr) linkParts->Add(String::Join(";", cfg->LibDirs));
            linkParts->Add(cfg->ExtraLinkFlags == nullptr ? String::Empty : cfg->ExtraLinkFlags);
            String^ linkSignature = String::Join("\n", linkParts);
            String^ linkSignatureFile = program + ".sig";
            bool sameLink = false;
            try { sameLink = File::Exists(linkSignatureFile) && File::ReadAllText(linkSignatureFile) == linkSignature; } catch (Exception^) { }
            bool linkUpToDate = !anyWork && sameLink && r->Action == BuildAction::Build && File::Exists(program);
            if (linkUpToDate)
            {
                for each (String^ o in objects)
                    if (File::Exists(o) && File::GetLastWriteTime(o) > File::GetLastWriteTime(program)) linkUpToDate = false;
            }
            if (linkUpToDate)
            {
                Say(Padded(Path::GetFileName(program), 13) + LinkerName(p, cfg, tc, t, sources, debug, native, codeView) + " - up to date");
                summary->Program = program;
                shownProgram = program;
                return 0;
            }
            if (!dry) { try { PathUtil::EnsureDirectory(Path::GetDirectoryName(linkSignatureFile)); File::WriteAllText(linkSignatureFile, linkSignature); } catch (Exception^) { } }

            // cl's objects (a part the project or a folder gives to cl) are Microsoft's: its link.exe links them
            bool clObjects = false, otherObjects = false;
            PartsOf(p, sources, clObjects, otherObjects);
            bool clangCodeView = codeView || (debug && !emulated && !native && !codeViewMissing && !ownCodeView && NeedsClang(p, cfg, t) &&
                                              ToolchainRules::DebugsWithCodeView(CompilerKind::C90, t, debug));
            Step^ ld = LinkerFor(tc, t, debug, native, clangCodeView, clObjects && !emulated);
            // the PDB of GRIDE's own link: /DEBUG, which it writes beside the program
            if (ownCodeView && !clangCodeView && !emulated && ld->Role == "linker")
            {
                String^ flags;
                if (!mx->Values->TryGetValue("LinkFlags", flags)) flags = String::Empty;
                if (flags->IndexOf("/DEBUG", StringComparison::OrdinalIgnoreCase) < 0) mx->Set("LinkFlags", (flags + " /DEBUG")->Trim());
            }
            // tms6747 with the named linker gone: TI's stands in, and the console says so (White's tiLinker)
            if (emulated && !native && !viaSetup && !File::Exists(ld->Path))
            {
                Step^ theirs = LinkerFor(tc, t, debug, true, false, false);
                if (theirs->Role == "nativeLinker" && File::Exists(theirs->Path))
                {
                    Say("[" + ld->Path + " is not there - linking with TI's " + theirs->Path + "]");
                    ld = theirs;
                }
            }
            if (!File::Exists(ld->Path) && !viaSetup)
            {
                Report(Severity::Error, nullptr, ld->Name + " not found: " + ld->Path + "  (looked in " + tc->LookedIn(ld->Role == "linker" ? tc->Linker : ld->Path) +
                       "; set it in Tools > Options > Toolchains > " + tc->Name + ")");
                return -1;
            }
            mx->Set(ld->Macro, ld->Path);
            // the Windows C runtime: GRIDE's own (its five layered libraries and kernel32.lib, by their paths - no LIB, no Visual
            // Studio) or Microsoft's (libcmt and the UCRT, through LIB)
            String^ crt = String::Empty;
            if (!emulated && ToolchainRules::HostCrt(t, "grt") != nullptr)
            {
                bool microsoftLibrary = LinksMicrosoftLibrary(p, cfg);
                crt = WindowsRuntime(clObjects, microsoftLibrary);
                if (crt == "msvc" && microsoftLibrary && !clObjects && settings->Env->EffectiveWindowsRuntime() == "auto")
                    Say("[a library this link takes names Microsoft's C runtime by /DEFAULTLIB - Microsoft's is linked]");
                String^ libs = ToolchainRules::CrtLibraries(t, debug, crt, tc->ToolDir, ToolchainSettings::InstallationRoot);
                String^ where = ToolchainRules::CrtDirectory(t, "grt", tc->ToolDir, ToolchainSettings::InstallationRoot);
                // a Debug build links the Debug variants (grtstartd.lib ...), as a Debug build on Microsoft's links libcmtd
                String^ layers = debug ? "grtstartd, grtcompatd, grtcxxd, grtcd, grtwind" : "grtstart, grtcompat, grtcxx, grtc, grtwin";
                if (libs == nullptr && settings->Env->EffectiveWindowsRuntime() == "auto" && VisualStudio::Find() != nullptr)
                {
                    Say("[GRIDE's C runtime is not in " + where + " - Microsoft's (Visual Studio's) is linked instead]");
                    crt = "msvc";
                    libs = ToolchainRules::CrtLibraries(t, debug, crt, tc->ToolDir, ToolchainSettings::InstallationRoot);
                }
                if (libs == nullptr)
                {
                    Report(Severity::Error, nullptr, "GRIDE's C runtime is not there: " + layers + " and kernel32.lib are looked for in " + where +
                           " beside GRIDE (Setup installs them; Build Solution writes them into x64\\<Configuration>\\lib)");
                    failedStep = "link";
                    return -1;
                }
                // a library cl built names Microsoft's runtime by /DEFAULTLIB (libcmt, oldnames ...): with GRIDE's
                // runtime those names are refused, and what cl's code calls beyond the C library is grtcompat's
                if (crt == "grt") libs += MicrosoftRuntimeRefused;
                mx->Set("CrtLibs", libs);
                if (crt == "grt" && clObjects)
                    Report(Severity::Warning, nullptr, "cl's objects name Microsoft's C runtime, and GRIDE's runtime is chosen (Tools > Options > Projects > GRIDE Paths, Windows C runtime): they may not link");
                if (!crtSaid)
                {
                    crtSaid = true;
                    Say(crt == "grt" ? "[GRIDE's C runtime: " + layers + " and kernel32.lib from " + where + " - no Visual Studio or Windows SDK library]"
                                     : "[Microsoft's C runtime: " + ToolchainRules::CrtLibraries(t, debug, crt, tc->ToolDir, ToolchainSettings::InstallationRoot) + ", found through LIB]");
                }
            }
            // every object cl's: they name their own C runtime (/DEFAULTLIB from /MT, /MTd, /MD ...), so no CRT list is added to theirs
            if (!emulated && clObjects && !otherObjects && ld->Role != "linker")
            {
                mx->Set("CrtLibs", String::Empty);
                Say("[cl's objects name their own C runtime - " + ld->Name + " takes it from them, no CRT list is added]");
            }
            // the libraries again, a bare name of the .pro's in GRIDE's folder of the runtime chosen (compile 1.21)
            if (!emulated) mx->Set("LibFlags", MacroExpander::JoinFlags(tc->LibFlag, LinkLibraries(p, cfg, tc, crt, true)));
            int linked = emulated ? TiLink(p, cfg, tc, mx, run, ld, objects, program, debug, shalimarProgram, native)
                                  : HostLink(p, tc, mx, run, ld, objects, program, shalimarProgram || unit->Count > 0, debug, crt);
            if (linked != 0) { failedStep = "link"; return -1; }
            summary->Program = program;
            shownProgram = program;
            return 1;
        }

        // the host link: its line, "1> c-bank.exe   link - 0 errors" (a dry run: "$ linking with link.exe", the command,
        // "would build <program>"); a Shalimar program takes its
        // runtime library first (shalimar, making a program, links it itself; here the objects are linked), the
        // configuration's one - the Debug runtime is the one with the session in it
        int HostLink(GrideProject^ p, ToolchainSettings^ tc, MacroExpander^ mx, ToolRunOptions^ run, Step^ ld, List<String^>^ objects, String^ program, bool shalimarProgram, bool debug,
                     String^ crt)
        {
            if (shalimarProgram)
            {
                // the Shalimar runtime built for the C runtime in force (lib\x86_64-windows\shmrt.lib over GRIDE's, msvc\shmrt.lib over Microsoft's)
                LibraryDefinition^ lib = ToolchainDefinitions::Current->LibraryByKind(ToolchainRules::Arch(tc->TargetKind), "shalimarRuntime", crt);
                String^ shm = ToolchainRules::HostShalimarRuntime(tc->TargetKind, debug, tc->ToolDir, ToolchainSettings::InstallationRoot, crt);
                if (shm != nullptr)
                {
                    String^ libs;
                    if (!mx->Values->TryGetValue("LibFlags", libs)) libs = String::Empty;
                    mx->Set("LibFlags", (ToolchainRules::Quote(shm) + " " + libs)->Trim());
                    Say("[" + Path::GetFileName(shm) + " linked first: the Shalimar runtime]");
                }
                else if (lib != nullptr)
                    Say("[" + lib->FileFor(debug) + " is not beside GRIDE (" + lib->Directory + ") - the link may miss the Shalimar runtime]");
            }
            mx->Set("Objects", MacroExpander::JoinQuoted(objects));
            if (dry)
            {
                Say("$ linking with " + ld->Name);
                Say(String::Format("[LINK] {0}", PathUtil::MakeRelative(p->ProjectDir, program)));
            }
            if (RunTool(mx->Expand(ld->Cmd), p->ProjectDir, run, nullptr, ld->Name, tc->Name, false, Path::GetFileName(program), 1) != 0) return -1;
            if (dry) Say("would build   " + program);
            return 0;
        }

        // the C6747 program (White's makeTiProgram): lnk6x against RTS6x - the configuration's library
        // for every alias the project names (and the C runtime alone when it names none), the Shalimar
        // runtime's library before it for a Shalimar program (its assembly, assembled here, where no
        // library is packed), the project's linker command file where it is on disk, else GRIDE's own
        // written into the object folder; a search path not on this machine is left out and said so
        int TiLink(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, MacroExpander^ mx, ToolRunOptions^ run, Step^ ld,
                   List<String^>^ objects, String^ program, bool debug, bool shalimarProgram, bool native)
        {
            String^ objDir = p->ToAbsolute(cfg->ObjDir);
            String^ runtimeDir = tc->ResolveRuntimeDir();
            // RTS6x unless TI's own compiler directory is named under Tools: then, or when
            // RTS6x is not here, TI's runtime from the compiler directory's lib (and the second library
            // directory), the exception-handling build where there is one
            CcsDefinition^ cd = ToolchainDefinitions::Current->Ccs;
            bool tiNamed = ToolchainRules::TiNamed();
            bool rts6x = !tiNamed && !String::IsNullOrEmpty(runtimeDir) && Directory::Exists(runtimeDir);
            String^ tiDir = rts6x ? nullptr : ToolchainRules::TiDir();
            String^ made = String::Format("[{0} TI objects made] no .out: ", objects->Count);
            if (!rts6x && tiDir == nullptr)
            {
                LibraryDefinition^ rtsLib = ToolchainDefinitions::Current->RuntimeOf(cfg->TargetKind);
                Report(Severity::Error, nullptr, made + "a tms6747 build links against RTS6x in " + (rtsLib == nullptr ? "its directory" : rtsLib->Directory) +
                       " beside GRIDE, or TI's runtime when its compiler directory is named under Tools > Options > Projects > GRIDE Paths, and neither is here");
                return -1;
            }
            String^ tiLib = rts6x ? nullptr : Path::Combine(tiDir, cd->TiLib);
            String^ tiExtra = rts6x || String::IsNullOrWhiteSpace(ToolchainRules::TiLibDir) ? nullptr : Environment::ExpandEnvironmentVariables(ToolchainRules::TiLibDir->Trim());
            if (tiExtra != nullptr && !Directory::Exists(tiExtra)) tiExtra = nullptr;
            bool eh = rts6x || File::Exists(Path::Combine(tiLib, cd->RuntimeLibrary)) || (tiExtra != nullptr && File::Exists(Path::Combine(tiExtra, cd->RuntimeLibrary)));
            if (!eh && !tiNamed)
            {
                Report(Severity::Error, nullptr, made + tiDir + " has only " + cd->RuntimeFallback + " - these objects need " + cd->RuntimeLibrary +
                       ", named under Tools > Options > Projects > GRIDE Paths (TI library directory)");
                return -1;
            }
            // the C runtime in force, which every name a project has for it (libc.a, rts6740*, rts6x.lib ...) is read as
            List<String^>^ libs = gcnew List<String^>();
            // A project read from CCS links RTS6x's optimized library in both configurations, as CCS links its one
            // rts6740 library in both: the project's linker command file is a board's memory, sized for that. With
            // rts6xd.lib the Debug program of ccsSampleExt asked 339 KB of the 256 KB its C6747.cmd gives.
            String^ rts = rts6x ? ToolchainRules::RtsLibrary(debug && !p->IsCcs) : eh ? cd->RuntimeLibrary : cd->RuntimeFallback;
            bool namedRts = false;
            for each (String^ lib in Filled(p, cfg->Libs))
            {
                if (String::IsNullOrWhiteSpace(lib)) continue;
                String^ l = lib->Trim();
                if (ToolchainRules::IsRtsAlias(l) || String::Compare(l, cd->RuntimeIndex, true) == 0 || String::Compare(l, cd->RuntimeLibrary, true) == 0 || String::Compare(l, cd->RuntimeFallback, true) == 0)
                {
                    l = rts; namedRts = true;
                }
                if (!libs->Contains(l)) libs->Add(l);
            }
            // The runtime is linked whether the configuration names it or not: one that named its own libraries alone (a
            // board library, a DSP library) was linked without it, and every printf and _c_int00 was unresolved (the review
            // of 2026-12-02). It goes last - a library is searched for what is still wanted, so a project's own come first.
            if (!namedRts && rts->Length > 0) { libs->Add(rts); namedRts = true; }
            // the .pro's "libraries", for every configuration - a bare name not in the project's folder is GRIDE's, from
            // lib\tms6747, by its full path (compile 1.21)
            List<String^>^ own = OwnLibraryDirs(tc, cfg->TargetKind, String::Empty);
            for each (String^ l in p->Libraries)
            {
                if (String::IsNullOrWhiteSpace(l)) continue;
                String^ lib = ProjectLibrary(p, l, ToolchainRules::Arch(cfg->TargetKind), own, true);
                if (!libs->Contains(lib)) libs->Add(lib);
            }
            // a library among the files it builds (compile 1.21)
            if (!shalimarProgram) for each (String^ l in LibraryFiles(p, cfg)) if (!libs->Contains(l)) libs->Add(l);
            if (shalimarProgram)
            {
                String^ shm = ToolchainRules::ShalimarRtsLibrary(debug);
                bool packed = shm->Length > 0 && !String::IsNullOrEmpty(runtimeDir) && File::Exists(Path::Combine(runtimeDir, shm));
                if (packed) { libs->Remove(shm); libs->Insert(0, shm); }
                else
                {
                    // the runtime's assembly, copied in and assembled here rather than beside the editor
                    String^ theirs = ToolchainRules::FindShalimarRuntimeDir(tc->ToolDir, ToolchainSettings::InstallationRoot, debug);
                    if (!String::IsNullOrEmpty(theirs))
                    {
                        String^ into = Path::Combine(objDir, "shmrt");
                        if (!dry) PathUtil::EnsureDirectory(into);
                        Step^ as = AssemblerFor(tc, cfg->TargetKind, debug, native, CompilerKind::Shalimar);
                        mx->Set(as->Macro, as->Path);
                        for each (String^ s in Directory::GetFiles(theirs, "*" + tc->AsmExt))
                        {
                            String^ copy = Path::Combine(into, Path::GetFileName(s));
                            String^ obj = Path::ChangeExtension(copy, tc->ObjExt);
                            if (dry) Say("copies        " + s + "  ->  " + copy); else File::Copy(s, copy, true);
                            mx->Set("AsmFile", copy); mx->Set("ObjFile", obj);
                            if (RunTool(mx->Expand(as->Cmd), p->ProjectDir, run, copy, as->Name, tc->Name, false, Path::GetFileName(copy), 1) != 0)
                            {
                                Say("cannot assemble the Shalimar runtime's " + Path::GetFileName(s));
                                return -1;
                            }
                            objects->Add(obj);
                        }
                    }
                }
            }
            // the linker command file: the project's where it is there, else GRIDE's flat memory map
            String^ cmdFile = LinkerCmdOf(p, cfg);
            bool ownCmd = cmdFile->Length > 0 && File::Exists(cmdFile);
            if (!ownCmd)
            {
                String^ text = ToolchainRules::TiLinkCmd();
                String^ name = ToolchainRules::TiLinkCmdName();
                if (text->Length > 0 && name->Length > 0)
                {
                    cmdFile = Path::Combine(objDir, name);
                    if (dry) DryFile(cmdFile, text); else File::WriteAllText(cmdFile, text);
                }
            }
            mx->Set("LinkerCmd", cmdFile);
            List<String^>^ libDirs = gcnew List<String^>();
            if (tiLib != nullptr) mx->Set("RuntimeDir", tiLib);      // the link template's -i "$(RuntimeDir)" is TI's lib then
            if (tiExtra != nullptr) libDirs->Add(tiExtra);
            for each (String^ d in cfg->LibDirs)
            {
                String^ abs = p->ToAbsolute(d);
                if (Directory::Exists(abs)) libDirs->Add(abs);
                else Say("[library search path not on this machine, left out: " + d + "]");
            }
            libDirs->AddRange(Filled(p, tc->LibDirs));
            mx->Set("LibDirFlags", MacroExpander::JoinFlags(tc->LibDirFlag, libDirs));
            // TI's linker takes c_int00 from the library only under --rom_model, the model CCS defaults to
            if (!rts6x && ld->Role == "nativeLinker" && !ownCmd && cfg->ExtraLinkFlags->IndexOf("_model") < 0)
                mx->Set("LinkFlags", (cfg->ExtraLinkFlags + " --rom_model")->Trim());
            mx->Set("LibFlags", MacroExpander::JoinFlags(tc->LibFlag, libs));
            mx->Set("Objects", MacroExpander::JoinQuoted(objects));
            if (dry)
                Say("$ " + ld->Name + " " + objects->Count + " objects, " + String::Join(", ", libs) + (ownCmd ? ", " + Path::GetFileName(cmdFile) : String::Empty) +
                    " -o " + Path::GetFileName(program));
            // its line, "1> c-bank.out   lnk6x - 0 errors", what it said under it; the libraries and the command file are
            // in the command (the kept log, and the screen when Tools > Options shows command lines)
            if (RunTool(mx->Expand(ld->Cmd), p->ProjectDir, run, nullptr, ld->Name, tc->Name, false, Path::GetFileName(program), 1) != 0) return -1;
            if (dry) Say("would build   " + program);
            return 0;
        }

        static List<String^>^ Leaves(List<String^>^ files)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ f in files) r->Add(Path::GetFileName(f));
            return r;
        }

        // the options every tool of the target runs with: the setup script, the user's variables,
        // and on the host target Visual Studio's directories (INCLUDE, LIB, PATH) found without cmd.exe
        static ToolRunOptions^ RunOptions(ToolchainSettings^ tc, Target t)
        {
            ToolRunOptions^ o = gcnew ToolRunOptions();
            o->SetupScript = tc->SetupScript == nullptr ? String::Empty : tc->SetupScript;
            if (tc->EnvironmentVars != nullptr) o->Environment = gcnew List<String^>(tc->EnvironmentVars);
            TargetDefinition^ td = ToolchainDefinitions::Current->TargetOf(t);
            if (td != nullptr && td->Host && String::IsNullOrWhiteSpace(o->SetupScript)) o->Environment->AddRange(VisualStudio::EnvironmentLines());
            o->OutputCodePage = tc->OutputCodePage;
            return o;
        }

        // the environment set before a compiler runs (White's prepareFor): each compiler's *_AS and *_LD
        // name the project's assembler and linker, empty for a Debug build carrying CodeView (clang and
        // link.exe take that build); the variables' names are the tools' own (toolchain.json environment)
        static ToolRunOptions^ CompileOptions(ToolRunOptions^ base, ToolchainSettings^ tc, bool codeView, List<String^>^ optionEnvironment)
        {
            ToolRunOptions^ o = gcnew ToolRunOptions();
            o->SetupScript = base->SetupScript;
            o->Environment = gcnew List<String^>(base->Environment);
            if (optionEnvironment != nullptr) o->Environment->AddRange(optionEnvironment);   // the Compiler Options' variables (CPP11_DECLINES)
            o->OutputCodePage = base->OutputCodePage;
            String^ as = codeView || String::IsNullOrWhiteSpace(tc->Assembler) ? String::Empty : tc->ResolveFor("assembler", tc->Assembler);
            String^ ld = codeView || String::IsNullOrWhiteSpace(tc->Linker) ? String::Empty : tc->ResolveFor("linker", tc->Linker);
            for each (ToolDefinition^ d in ToolchainDefinitions::Current->Tools)
            {
                if (d->Role != "cCompiler" && d->Role != "cppCompiler" && d->Role != "shalimarCompiler" && d->Role != "sxCompiler") continue;
                for each (KeyValuePair<String^, String^> kv in d->Environment)
                {
                    if (kv.Key->EndsWith("_AS")) o->Environment->Add(kv.Key + "=" + as);
                    else if (kv.Key->EndsWith("_LD")) o->Environment->Add(kv.Key + "=" + ld);
                }
            }
            return o;
        }

        // the macros that depend on the compiler a file goes to: the target flag as that compiler
        // spells it, the configuration flags from the project's Compiler Options, -masm, cl's language
        // switches, and the include and define flags in the compiler's own spelling - the project's
        // directories, the target's, the shared ones of the settings, then the installation's headers
        // the compiler reads (White's includeFlags)
        // What a compile depends on beside the source and the project's headers: the compiler and its time, its flags, the
        // folders and the names it is given. Black's own planner compared times alone, so a changed define, option or
        // include folder, a .cproject edited and refreshed, a new compiler or "Treat .c as .cpp" built nothing, and the
        // old program was run (the review of 2026-12-02).
        String^ CompileSignature(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, CompilerKind tool, Language lang, Target t, bool debug)
        {
            String^ compiler = String::Empty;
            String^ when = String::Empty;
            try
            {
                compiler = tc->ResolveFor(ToolchainRules::RoleOf(tool), tc->CompilerFor(tool));
                if (File::Exists(compiler)) when = File::GetLastWriteTimeUtc(compiler).Ticks.ToString();
            }
            catch (Exception^) { }
            return String::Join("\n", gcnew array<String^>{
                ToolchainRules::Name(tool), compiler, when, lang.ToString(),
                ToolchainRules::ConfigFlags(tool, debug, t, p->Options, p->Names) + (PackingFlag(tool, p, cfg)->Length > 0 ? " " + PackingFlag(tool, p, cfg) : String::Empty),
                cfg->IncludeDirs == nullptr ? String::Empty : String::Join(";", cfg->IncludeDirs),
                cfg->Defines == nullptr ? String::Empty : String::Join(";", cfg->Defines),
                cfg->ExtraCompileFlags == nullptr ? String::Empty : cfg->ExtraCompileFlags });
        }

        // The language a source is compiled as: the settings' reading of it, except that a .c file its folder or its
        // project gives to c90 by name stays C under "Treat .c as .cpp" - the build was refused, "c90 does not compile C++".
        // And the compiler the user selects wins (compile 1.21, the user's decision of 2026-12-23): cpp11 named by the
        // folder or the project compiles every .c as C++, in a project of .c files alone too - it was refused, "cpp11
        // compiles C++, not C"; one C++ file binds the whole project to cpp11, so c90 named keeps .c files C only where no
        // C++ file does. A CCS project is compiled as CCS compiles it.
        Language SourceLanguage(GrideProject^ p, String^ src)
        {
            Language lang = settings->DetectLanguage(src, p->Lang, p->CAsCpp);
            const bool c = PathUtil::HasExtension(src, ".c"), cppProject = CppProject(p);
            const CompilerKind named = NamedCompiler(p, src);
            // one compiler to a project (compile 1.12, the user's rule of 2026-12-10): a C++ file in it makes its .c files C++;
            // not a CCS project, which is compiled as CCS compiles it - its .c files C unless its --cpp_default says C++
            if (lang == Language::C90 && c && cppProject) lang = Language::Cpp11;
            if (lang == Language::C90 && c && !p->IsCcs && !p->IsCcs3 && named == CompilerKind::Cpp11) lang = Language::Cpp11;
            if (lang == Language::Cpp11 && c && !cppProject && named == CompilerKind::C90) lang = Language::C90;
            return lang;
        }

        // a project a C++ file binds to cpp11 (compile 1.12); not a CCS project
        static bool CppProject(GrideProject^ p)
        {
            return !p->IsCcs && !p->IsCcs3 && p->Folders != nullptr && GrideProject::LanguageOfFiles(p->Folders) == Language::Cpp11;
        }

        // The compiler named for a file: its folder's word (the Shalimar compiler's alone since compile 1.24), else the project's, else the settings' (Tools > Options >
        // Environment's compiler) - the block's wordFor (1.10.47: Black's own planner never read the settings' word, so a
        // lone file and an imported project built otherwise than the block builds a .pro). The settings' word is the
        // compiler of a project that names none where it can be, not a rule over every project: one that does not build
        // for the target, or does not take the file - cpp11 takes a .c as C++, but not in a CCS project, which is compiled
        // as CCS compiles it - leaves the file to its own compiler (the block's choose).
        // One compiler to a project (compile 1.24): a folder's word for C or C++ gives way to the project's; a folder naming
        // the Shalimar compiler keeps it, and a CCS 3.x project is compiled as CCS compiled it.
        CompilerKind NamedCompiler(GrideProject^ p, String^ src)
        {
            CompilerKind named = ToolchainRules::FromWord(p->ToolchainFor(p->FolderOfFile(src)));
            if (named != CompilerKind::Auto && !ToolchainRules::IsShalimar(named) && !p->IsCcs3) named = ToolchainRules::FromWord(p->Toolchain);
            if (named != CompilerKind::Auto) return named;
            CompilerKind s = ToolchainRules::FromWord(settings->Env->DefaultCompiler);
            ToolDefinition^ d = s == CompilerKind::Auto ? nullptr : ToolchainRules::Definition(s);
            if (d == nullptr || !d->ServesTarget(ToolchainRules::Arch(planTarget))) return CompilerKind::Auto;
            // the file's language as the settings' word would have it: a .c is C++ in a project a C++ file binds, and to cpp11
            // outside a CCS project; to a compiler of C it is C, Treat .c as .cpp aside (the block's asCpp)
            Language lang = settings->DetectLanguage(src, p->Lang, p->CAsCpp);
            if (PathUtil::HasExtension(src, ".c"))
            {
                if (CppProject(p) || (s == CompilerKind::Cpp11 && !p->IsCcs && !p->IsCcs3)) lang = Language::Cpp11;
                else if (ToolchainRules::CanCompile(s, Language::C90)) lang = Language::C90;
            }
            return ToolchainRules::CanCompile(s, lang) || (s == CompilerKind::C90 && lang == Language::Cpp11 && CppProject(p)) ? s : CompilerKind::Auto;
        }

        // which compiler takes a file: the folder's word, else the project's, else the settings', else the language (White's
        // resolve) - except that a compiler of C alone named in a project a C++ file binds to cpp11 gives way to it (compile 1.21)
        CompilerKind CompilerOf(GrideProject^ p, String^ src, Language lang)
        {
            CompilerKind named = NamedCompiler(p, src);
            if (lang == Language::Cpp11 && named != CompilerKind::Auto && !ToolchainRules::CanCompile(named, lang) &&
                ToolchainRules::CanCompile(named, Language::C90) && CppProject(p)) return ToolchainRules::Resolve(CompilerKind::Auto, lang);
            return ToolchainRules::Resolve(named, lang);
        }

        // **Struct member alignment** (2026-12-30): -Zp<n> to c90 and cpp11 where the project's is not the default 8 - a .pro's
        // "structAlignment", a Visual Studio project's StructMemberAlignment. Nothing to cl (toolchain.json's projectSettings
        // map gives it /Zp) or to TI's cl6x (no such switch); "" for those and for 8
        static String^ PackingFlag(CompilerKind tool, GrideProject^ p, BuildConfiguration^ cfg)
        {
            if (tool != CompilerKind::C90 && tool != CompilerKind::Cpp11) return String::Empty;
            int n = p->StructAlignmentFor(cfg->Config);
            return n == GrideProject::DefaultStructAlignment ? String::Empty : "-Zp" + n.ToString();
        }

        void SetCompilerMacros(MacroExpander^ mx, CompilerKind tool, Language lang, GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc)
        {
            bool debug = cfg->IsDebug;
            // no clang: the Release spelling (-masm=masm) and no -g, which only clang's assembly carries
            bool noLineTable = debug && codeViewMissing && ToolchainRules::DebugsWithCodeView(tool, cfg->TargetKind, true) &&
                               !ToolchainRules::OwnCodeView(tool, cfg->TargetKind, true);
            String^ flags = ToolchainRules::ConfigFlags(tool, debug, cfg->TargetKind, p->Options, p->Names);
            if (noLineTable)
            {
                List<String^>^ kept = gcnew List<String^>();
                for each (String^ f in flags->Split(gcnew array<wchar_t>{ L' ' }, StringSplitOptions::RemoveEmptyEntries)) if (f != "-g") kept->Add(f);
                flags = String::Join(" ", kept);
            }
            mx->Set("ArchFlag", ToolchainRules::ArchFlag(tool, cfg->TargetKind));
            // a .c that is C++ here (Treat .c as .cpp, or the project's --cpp_default): cpp11 goes by the name unless told
            if (tool == CompilerKind::Cpp11 && lang == Language::Cpp11 && PathUtil::HasExtension(mx->Get("Source"), ".c")) flags = (flags + " -xc++")->Trim();
            String^ packing = PackingFlag(tool, p, cfg);
            if (packing->Length > 0) flags = (flags + " " + packing)->Trim();
            mx->Set("ConfigFlags", flags);
            mx->Set("AsmSyntaxFlag", ToolchainRules::AssemblerFlag(tool, cfg->TargetKind, debug && !noLineTable, !String::IsNullOrWhiteSpace(tc->Assembler)));
            mx->Set("LangFlags", ToolchainRules::LanguageFlags(tool, lang));
            // the compiler's own spellings; the target's settings stand for the C compiler's family,
            // and a compiler with no include flag (shalimar) takes no -I and no -D
            String^ ownInclude = ToolchainRules::IncludeFlagOf(tool);
            String^ ownDefine = ToolchainRules::DefineFlagOf(tool);
            bool hostTool = tool == CompilerKind::Cl || tool == CompilerKind::HostCxx;
            String^ includeFlag = hostTool ? ownInclude : tc->IncludeFlag;
            String^ defineFlag = hostTool ? ownDefine : tc->DefineFlag;
            List<String^>^ inc = gcnew List<String^>();
            for each (String^ d in cfg->IncludeDirs) inc->Add(p->ToAbsolute(d));
            // the .pro's "include", for every configuration
            for each (String^ d in p->Includes) if (!String::IsNullOrWhiteSpace(d)) inc->Add(p->ToAbsolute(d->Trim()));
            // and the header folders of the libraries it references (F6), as the block gives them
            if (referenceIncludes != nullptr) for each (String^ d in referenceIncludes) if (!inc->Contains(d)) inc->Add(d);
            inc->AddRange(Filled(p, tc->IncludeDirs));
            for each (String^ d in settings->Env->SharedIncludes)
                if (!String::IsNullOrWhiteSpace(d)) inc->Add(Filled(p, d->Trim()));
            for each (String^ d in ToolchainRules::InstallIncludeDirs(tool, ToolchainSettings::InstallationRoot, settings->Env->InstallationIncludeDir, settings->Env->InstallationLibDir))
                if (!inc->Contains(d)) inc->Add(d);
            // the host's compiler reads its own headers (Visual Studio's INCLUDE): an installation's header
            // directory, however it came (shared includes, the target's), would stand in front of them
            if (hostTool) KeepInstallHeadersFrom(inc);
            mx->Set("IncludeFlags", String::IsNullOrEmpty(ownInclude) ? String::Empty : MacroExpander::JoinFlags(includeFlag, inc));
            mx->Set("DefineFlags", String::IsNullOrEmpty(ownDefine) ? String::Empty : MacroExpander::JoinDefines(defineFlag, Filled(p, cfg->Defines)));
            // a Visual Studio project's own cl settings go to cl after the configuration's flags (/W4 /permissive- /EHsc /MT ...)
            String^ own = String::Empty;
            if (tool == CompilerKind::Cl && lang != Language::Assembly)
            {
                List<String^>^ unmapped = gcnew List<String^>();
                own = ProjectToolFlags(p, cfg, ToolchainRules::Definition(tool), unmapped);
                if (!clSettingsSaid && (own->Length > 0 || unmapped->Count > 0))
                {
                    clSettingsSaid = true;
                    if (own->Length > 0) Say("[the project's own settings give cl: " + own + "]");
                    if (unmapped->Count > 0) Say("[not given to cl - toolchain.json's projectSettings names no switch for: " + String::Join("; ", unmapped) + "]");
                }
            }
            mx->Set("CompileFlags", (cfg->ExtraCompileFlags + " " + own)->Trim());
        }

        // takes the installation's header directories (its include and lib) out of a host compiler's list, and says so once
        void KeepInstallHeadersFrom(List<String^>^ inc)
        {
            InstallationDefinition^ inst = ToolchainDefinitions::Current->Installation;
            List<String^>^ installHeaders = gcnew List<String^>();
            for each (String^ d in gcnew array<String^>{ ToolchainRules::InstallDir(ToolchainSettings::InstallationRoot, inst->IncludeDir, settings->Env->InstallationIncludeDir),
                                                         ToolchainRules::InstallDir(ToolchainSettings::InstallationRoot, inst->LibDir, settings->Env->InstallationLibDir) })
                if (!String::IsNullOrEmpty(d)) installHeaders->Add(d);
            List<String^>^ kept = gcnew List<String^>();
            for (int i = inc->Count - 1; i >= 0; i--)
            {
                bool theirs = false;
                for each (String^ d in installHeaders) if (PathUtil::SamePath(inc[i], d)) theirs = true;
                if (!theirs) continue;
                if (!kept->Contains(inc[i])) kept->Insert(0, inc[i]);
                inc->RemoveAt(i);
            }
            if (kept->Count == 0 || installHeadersSaid) return;
            installHeadersSaid = true;
            Say("[" + String::Join(" and ", kept) + (kept->Count == 1 ? " is" : " are") + " not given to cl: the installation's headers would stand in front of Visual Studio's]");
        }

        // the names a project's lists may use (NamedPaths): the .pro's "paths", settings.json's, read afresh for each
        // build, then GRIDE's own - the project's and workspace's folders, Config, Arch, the installation's folders,
        // and each library of toolchain.json under its key, the folder it is found in. Folders end in a backslash.
        NamedPaths^ NamesOf(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, BuildRequest^ r)
        {
            NamedPaths^ n = gcnew NamedPaths();
            for each (KeyValuePair<String^, String^> kv in p->Paths) n->Add(kv.Key, kv.Value);
            try
            {
                JsonValue^ doc = File::Exists(settings->FilePath) ? JsonParser::ParseFile(settings->FilePath) : nullptr;
                JsonValue^ named = doc == nullptr ? nullptr : doc->GetObject("paths");
                if (named != nullptr) for each (String^ k in named->KeyNames) n->Add(k, named->GetString(k, String::Empty));
            }
            catch (Exception^) { /* an unreadable file: its other keys say so where they are read */ }
            String^ root = ToolchainSettings::InstallationRoot;
            InstallationDefinition^ inst = ToolchainDefinitions::Current->Installation;
            n->Add("ProjectDir", PathUtil::WithTrailingSlash(p->ProjectDir));
            n->Add("WorkspaceDir", PathUtil::WithTrailingSlash(String::IsNullOrEmpty(r->WorkspaceDir) ? p->ProjectDir : r->WorkspaceDir));
            n->Add("Config", cfg->Config);
            n->Add("Arch", ToolchainRules::Arch(cfg->TargetKind));
            n->Add("GrideRoot", PathUtil::WithTrailingSlash(ToolchainRules::InstallRoot(root)));
            n->Add("GrideRoot", PathUtil::WithTrailingSlash(PathUtil::AppDirectory()));
            n->Add("GrideInclude", PathUtil::WithTrailingSlash(ToolchainRules::InstallDir(root, inst->IncludeDir, settings->Env->InstallationIncludeDir)));
            n->Add("GrideInclude", PathUtil::WithTrailingSlash(Path::Combine(PathUtil::AppDirectory(), inst->IncludeDir)));
            n->Add("GrideLib", PathUtil::WithTrailingSlash(ToolchainRules::InstallDir(root, inst->LibDir, settings->Env->InstallationLibDir)));
            n->Add("GrideLib", PathUtil::WithTrailingSlash(Path::Combine(PathUtil::AppDirectory(), inst->LibDir)));
            for each (LibraryDefinition^ l in ToolchainDefinitions::Current->Libraries)
                n->Add(l->Id, PathUtil::WithTrailingSlash(ToolchainRules::FindLibraryDir(l, tc->ToolDir, root)));
            return n;
        }

        // every name the lists use is known, or the build stops here, naming it and the entry: a compiler given a
        // $(NAME) says something far stranger. A CCS or Visual Studio project's $(...) are its own, and stay.
        bool NamesKnown(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc)
        {
            NamedPaths^ n = p->Names;
            n->Unknown = nullptr;
            for each (IEnumerable<String^>^ list in gcnew array<IEnumerable<String^>^>{ p->Includes, p->Libraries, cfg->IncludeDirs, cfg->LibDirs, cfg->Libs,
                     cfg->Defines, tc->IncludeDirs, tc->LibDirs, settings->Env->SharedIncludes, settings->Env->SharedLibraries })
                n->ExpandAll(list);
            for each (CompilerKind t in ToolchainRules::Compilers()) ToolchainRules::ConfigFlags(t, cfg->IsDebug, cfg->TargetKind, p->Options, n);
            if (n->Unknown == nullptr || p->IsReadOnly) return true;
            Report(Severity::Error, p->FilePath, "$(" + n->Unknown + ") in \"" + n->UnknownIn + "\" is not a known name, or names itself: name it under \"paths\" in the .pro or in settings.json");
            return false;
        }

        // an entry, or a list, of a project or of Tools > Options with its names filled in
        static String^ Filled(GrideProject^ p, String^ s) { return p->Names == nullptr ? Environment::ExpandEnvironmentVariables(s) : p->Names->Expand(s); }

        static List<String^>^ Filled(GrideProject^ p, IEnumerable<String^>^ list)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ s in list) r->Add(Filled(p, s));
            return r;
        }

        MacroExpander^ BaseMacros(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, BuildRequest^ r)
        {
            MacroExpander^ mx = gcnew MacroExpander();
            mx->Set("ToolDir", tc->ToolDir);
            mx->Set("Assembler", tc->ResolveFor("assembler", tc->Assembler));
            mx->Set("Linker", tc->ResolveFor("linker", tc->Linker));
            mx->Set("DebugAssembler", tc->ResolveFor("debugAssembler", tc->DebugAssembler));
            mx->Set("DebugLinker", tc->ResolveFor("debugLinker", tc->DebugLinker));
            mx->Set("Runtime", tc->Resolve(tc->Runtime));
            mx->Set("RuntimeDir", tc->ResolveRuntimeDir());
            mx->Set("Simulator", tc->ResolveFor("simulator", tc->Simulator));
            mx->Set("Emulator", tc->ResolveFor("emulator", tc->Emulator));
            mx->Set("Debugger", tc->ResolveFor("debugger", tc->Debugger));
            mx->Set("Arch", ToolchainRules::Arch(cfg->TargetKind));
            mx->Set("ArchFlag", ToolchainRules::ArchFlag(CompilerKind::C90, cfg->TargetKind));
            mx->Set("ConfigFlags", ToolchainRules::ConfigFlags(CompilerKind::C90, cfg->IsDebug, cfg->TargetKind, p->Options, p->Names));
            mx->Set("CrtLibs", ToolchainRules::CrtLibraries(cfg->TargetKind, cfg->IsDebug));
            mx->Set("Config", cfg->Config);
            mx->Set("Target", TargetInfo::Name(cfg->TargetKind));
            mx->Set("ProjectDir", p->ProjectDir);
            mx->Set("ProjectName", p->Name);
            mx->Set("WorkspaceDir", r->WorkspaceDir);
            mx->Set("ObjDir", p->ToAbsolute(cfg->ObjDir));
            mx->Set("OutDir", p->ToAbsolute(cfg->OutDir));
            String^ program = BuildEngine::ProgramPath(p, cfg);
            mx->Set("Output", program);
            mx->Set("Program", program);
            mx->Set("CompileFlags", cfg->ExtraCompileFlags);
            mx->Set("LinkFlags", cfg->ExtraLinkFlags);
            // toolchain.json's assembler line ends in $(AsmFlags) since compile 1.15 (WP1.3): left unset here, asm6x was handed
            // "$(AsmFlags)" as a second output name and refused every assembly Black's own planner made - a CCS 7.4 project's
            mx->Set("AsmFlags", cfg->AsmFlags == nullptr ? String::Empty : cfg->AsmFlags);
            mx->Set("LinkerCmd", LinkerCmdOf(p, cfg));

            List<String^>^ inc = gcnew List<String^>();
            for each (String^ d in cfg->IncludeDirs) inc->Add(p->ToAbsolute(d));
            // the .pro's "include", for every configuration
            for each (String^ d in p->Includes) if (!String::IsNullOrWhiteSpace(d)) inc->Add(p->ToAbsolute(d->Trim()));
            // and the header folders of the libraries it references (F6), as the block gives them
            if (referenceIncludes != nullptr) for each (String^ d in referenceIncludes) if (!inc->Contains(d)) inc->Add(d);
            inc->AddRange(Filled(p, tc->IncludeDirs));
            mx->Set("IncludeFlags", MacroExpander::JoinFlags(tc->IncludeFlag, inc));
            mx->Set("DefineFlags", MacroExpander::JoinDefines(tc->DefineFlag, Filled(p, cfg->Defines)));

            List<String^>^ libDirs = gcnew List<String^>();
            for each (String^ d in cfg->LibDirs) libDirs->Add(p->ToAbsolute(d));
            libDirs->AddRange(Filled(p, tc->LibDirs));
            mx->Set("LibDirFlags", MacroExpander::JoinFlags(tc->LibDirFlag, libDirs));
            // the link's libraries; a host link sets them again once its C runtime is chosen (Link)
            String^ choice = settings->Env->EffectiveWindowsRuntime();
            mx->Set("LibFlags", MacroExpander::JoinFlags(tc->LibFlag, LinkLibraries(p, cfg, tc, choice == "auto" ? String::Empty : choice, false)));
            return mx;
        }

        // the project's libraries, then the shared ones every host link takes (settings.json "libraries"); `crt`: the
        // Windows C runtime in force, whose folder a bare name of the .pro's is looked for in ("" every one)
        List<String^>^ LinkLibraries(GrideProject^ p, BuildConfiguration^ cfg, ToolchainSettings^ tc, String^ crt, bool say)
        {
            List<String^>^ libs = Filled(p, cfg->Libs);
            // the .pro's "libraries", for every configuration - a bare name found in GRIDE's own folders too (compile 1.21)
            List<String^>^ own = OwnLibraryDirs(tc, cfg->TargetKind, crt);
            for each (String^ l in p->Libraries) if (!String::IsNullOrWhiteSpace(l)) libs->Add(ProjectLibrary(p, l, ToolchainRules::Arch(cfg->TargetKind), own, say));
            // a library among the files it builds (compile 1.21)
            for each (String^ l in LibraryFiles(p, cfg)) if (!libs->Contains(l)) libs->Add(l);
            if (!ToolchainRules::IsEmulated(cfg->TargetKind))
                for each (String^ l in settings->Env->SharedLibraries)
                    if (!String::IsNullOrWhiteSpace(l) && !libs->Contains(l->Trim())) libs->Add(Filled(p, l->Trim()));
            return libs;
        }

        // **A library the .pro's "libraries" names by its file name alone is found in GRIDE's own library folders**
        // (compile 1.21, the user's report of 2026-12-23: "In 1.10.45, I'd to give the project the complete/absolute
        // library path of GRIDE/lib"). A bare name was made the project folder's, so printf6x.lib was looked for there
        // and lnk6x failed unless the whole path to GRIDE's lib\tms6747 was typed. Now: the project's folder first (its
        // own copy wins, as before), then the folders toolchain.json names for the target's libraries, found beside GRIDE
        // (on Windows those of the C runtime in force), by the full path; found nowhere, as before, and said with where
        // it was looked for. A name with a folder in it, absolute or relative, or a $(NAME), is as written.
        List<String^>^ OwnLibraryDirs(ToolchainSettings^ tc, Target target, String^ crt)
        {
            List<String^>^ dirs = gcnew List<String^>();
            String^ arch = ToolchainRules::Arch(target);
            for each (LibraryDefinition^ l in ToolchainDefinitions::Current->Libraries)
            {
                if (!String::Equals(l->Target, arch, StringComparison::OrdinalIgnoreCase) || String::IsNullOrEmpty(l->Directory)) continue;
                if (!String::IsNullOrEmpty(crt) && !String::IsNullOrEmpty(l->Crt) && !String::Equals(l->Crt, crt, StringComparison::OrdinalIgnoreCase)) continue;
                String^ dir = ToolchainRules::FindLibraryDir(l, tc->ToolDir, ToolchainSettings::InstallationRoot);
                // always absolute, as ResolveRuntimeDir is (d0f3d2c): never the current directory's lib\tms6747
                if (dir != nullptr && !Path::IsPathRooted(dir))
                {
                    String^ ide = ToolchainRules::IdeDirectory();
                    dir = ide == nullptr ? nullptr : Path::Combine(ide, l->Directory);
                    if (dir != nullptr && !Directory::Exists(dir)) dir = nullptr;
                }
                if (dir != nullptr && !dirs->Contains(dir)) dirs->Add(dir);
            }
            return dirs;
        }

        String^ ProjectLibrary(GrideProject^ p, String^ entry, String^ arch, List<String^>^ gride, bool say)
        {
            String^ name = entry->Trim();
            String^ own = p->ToAbsolute(name);
            bool bare = name->IndexOfAny(gcnew array<wchar_t>{ L'\\', L'/', L':' }) < 0 && name->IndexOf("$(") < 0;
            if (!bare || File::Exists(own)) return own;
            for each (String^ dir in gride)
            {
                String^ there = Path::Combine(dir, name);
                if (!File::Exists(there)) continue;
                if (say) Say("[" + name + " is GRIDE's, from " + dir + " - it is not in the project's folder]");
                return there;
            }
            if (say)
                Report(Severity::Warning, p->FilePath, "the project's library " + name + " is not in its folder (" + p->ProjectDir + ")" +
                       (gride->Count == 0 ? " and GRIDE has no library folder for " + arch
                                          : " or in GRIDE's library folders for " + arch + " (" + String::Join("; ", gride) + ")") + " - the link is given " + own);
            return own;
        }

        DateTime NewestHeader(GrideProject^ p)
        {
            DateTime newest = DateTime::MinValue;
            for each (String^ f in p->AllFiles())
            {
                if (!IsHeader(f)) continue;
                if (File::Exists(f))
                {
                    DateTime t = File::GetLastWriteTime(f);
                    if (t > newest) newest = t;
                }
            }
            return newest;
        }

        // Clean deletes every file in the folder, so it must lie strictly inside the project folder
        bool CanClean(GrideProject^ p, String^ dir, String^ what)
        {
            if (!Directory::Exists(dir) || PathUtil::IsStrictlyUnder(p->ProjectDir, dir)) return true;
            Report(Severity::Error, nullptr, String::Format(
                "Clean refused: the {0} folder '{1}' is not a sub-folder of the project folder '{2}'. "
                "Nothing was deleted. Change it in Project > Properties.", what, dir, p->ProjectDir));
            return false;
        }

        // the project's own files in a folder another project shares (compile 1.27): the folder is not emptied
        void CleanFiles(List<String^>^ files)
        {
            if (files == nullptr || files->Count == 0) return;
            int n = 0;
            String^ where = nullptr;
            for each (String^ f in files)
            {
                if (where == nullptr) where = Path::GetDirectoryName(f);
                try { if (File::Exists(f)) { File::Delete(f); n++; } } catch (Exception^) { }
            }
            Say(String::Format("Cleaned {0} file(s) of the project's own in {1}, a folder another project shares", n, where));
        }

        void CleanDir(String^ dir)
        {
            if (!Directory::Exists(dir)) return;
            int n = 0;
            for each (String^ f in Directory::GetFiles(dir))
            {
                try { File::Delete(f); n++; } catch (Exception^) { }
            }
            Say(String::Format("Cleaned {0} file(s) in {1}", n, dir));
        }
    };
}}
