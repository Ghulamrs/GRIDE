#pragma once
// ============================================================================
//  GRIDE 2.0 - Build system, error parsing, run & convert (Phases 7, 8, 9, 10)
//
//  Pipeline per source file:   compile (C90 / C++11 / Shalimar -> target asm)
//                              -> assemble (MASM / ASM6x / as) -> object
//  Then:                       link (LINK / LNK6x / ld) objects + libs (+RTS6747)
//  Incremental: a file is rebuilt only when it, a project header, or the
//  build settings changed since its object file was made.
//  The build's rules: a part per compiler with its "$ group (compiler)" line, a
//  Shalimar program compiled as one, a Windows Debug build's CodeView written
//  by the compilers for GRIDE's masm and link /DEBUG (clang and Microsoft's
//  link.exe /DEBUG for one that cannot), GRIDE's C runtime or Microsoft's on
//  the Windows link, the C6747 program through asm6x and lnk6x
//  against RTS6x, the environment the compilers read, Visual Studio's folders
//  found without cmd.exe, the native question, and the refusals.
// ============================================================================
#include "../Toolchain/Toolchain.h"
#include "../../../common/compile/clr/Block.h"      // the bridge to compile.dll, which Black and Grey share

namespace Gride
{
    public ref class BuildMessage
    {
    public:
        property String^ Severity;      // "error", "warning", "info"
        property String^ FilePath;
        property int Line;
        property int Column;
        property String^ Code;
        property String^ Text;
        property String^ Tool;
    };

    // The shapes a tool's lines take, read as White's parseDiagnostic reads a build's output
    // (compile.cpp): the toolchain's own pattern first, then the built-in ones - GNU's
    // file:line:col: error: message (c90, cpp11), MSVC's and MASM's file(line,col): error CODE:,
    // TI's "file", line N: error, asm6x's "file", ERROR! at line N:, LINK's, GRIDE's masm's
    // file: line N: message - then shalimar's one diagnostic "Error: line N: message", which names
    // no file and is filed under the source being compiled, and c90's two-line preprocessor
    // diagnostic (the directive line, then a caret line carrying the message; the column is where
    // the caret points past the "file:line: " prefix). A compiler announcing itself, or saying it is
    // done, is output, never a message; a line a tool writes about itself ("c90.exe: -g asks where
    // each line of C went...") is an error with no place.
    public ref class ErrorParser
    {
    public:
        ErrorParser()
        {
            RegexOptions o = RegexOptions::IgnoreCase | RegexOptions::CultureInvariant;
            // A line's leading blanks are taken whole - (?>\s*) - and never shared with the file group that follows:
            // a compiler's caret line is a thousand blanks and a '^' (cpp11 under a long source line), and blanks
            // two parts of a pattern can both take are tried every way between them, which took LINK's shape
            // 8 s a line (cubic) and held a build 50 s. The file is trimmed after, so it loses nothing.
            custom = gcnew Dictionary<String^, Regex^>();
            builtIn = gcnew array<Regex^>{
                // TI asm6x:   "main.asm", ERROR!   at line 5: [E0002] Illegal mnemonic specified
                gcnew Regex(R"RX(^\s*"(?<file>[^"]+)",\s*(?<sev>ERROR|WARNING|REMARK)!\s+at\s+(?:EOF|line\s+(?<line>\d+))\s*:\s*(?:\[(?<code>\w+)\])?\s*(?<msg>.*)$)RX", o),
                // TI:   "main.c", line 12: error #20: identifier "x" is undefined
                gcnew Regex(R"RX(^\s*"(?<file>[^"]+)",\s*line\s+(?<line>\d+)(?:\s*\(col\.\s*(?<col>\d+)\))?\s*:\s*(?<sev>fatal error|error|warning|remark)\s*(?:#(?<code>[\w-]+))?\s*:?\s*(?<msg>.*)$)RX", o),
                // MSVC / MASM:   C:\src\a.asm(12) : error A2008: syntax error
                // The file may hold a bracket of its own ("C:\Program Files (x86)\...\stdio.h(12): warning"): it runs to the
                // bracketed number the severity follows, where it stopped at the first bracket and LINK's shape took the
                // line with no line number.
                gcnew Regex(R"RX(^(?>\s*)(?<file>(?:[A-Za-z]:)?[^:]+?)\((?<line>\d+)(?:,(?<col>\d+))?\)\s*:\s*(?<sev>fatal error|error|warning|note)\s*(?<code>[A-Za-z]+\d+)?\s*:\s*(?<msg>.*)$)RX", o),
                // GCC / Clang style:   src/a.c:12:5: error: expected ';'
                gcnew Regex(R"RX(^(?>\s*)(?<file>(?:[A-Za-z]:)?[^:]+):(?<line>\d+):(?:(?<col>\d+):)?\s*(?<sev>fatal error|error|warning|note)\s*:\s*(?<msg>.*)$)RX", o),
                // LINK : fatal error LNK1104: cannot open file 'x.lib'   (the blanks before the colon go to the file, trimmed after)
                gcnew Regex(R"RX(^(?>\s*)(?<file>(?:[A-Za-z]:)?[^:]*):\s*(?<sev>fatal error|error|warning)\s+(?<code>[A-Za-z]+\d+)\s*:\s*(?<msg>.*)$)RX", o),
                // GRIDE's masm:   bad.s: line 3: unknown instruction 'BOGUS'   and asm6x's   a.s: line 4: warning: the constant ...
                gcnew Regex(R"RX(^(?>\s*)(?<file>(?:[A-Za-z]:)?[^:]+\.(?:s|asm)):\s+line\s+(?<line>\d+):\s*(?:(?<sev>warning|error):\s*)?(?<msg>.*)$)RX", o),
                // error: something / warning #10247-D: something
                gcnew Regex(R"RX(^(?>\s*>*\s*)(?<sev>fatal error|error|warning)\s*(?<code>#?[\w-]*)\s*:\s*(?<msg>.*)$)RX", o)
            };
            shalimar = gcnew Regex(R"RX(^Error: line (?<line>\d+):\s*(?<msg>.*)$)RX", RegexOptions::CultureInvariant);
            // shalimar compiling a program's other files names each one ("shalimar: also compiled linalg.shl"): output too
            banner = gcnew Regex(R"RX(^(c90|cpp11|shalimar|shc|cc1|cxx1): (compilation completed successfully|also compiled |.+ - 0 errors\b))RX", o);
        }

        // a compiler announcing itself, naming the other files it compiled, or saying it is done: output, never a message
        bool IsBanner(String^ line)
        {
            if (String::IsNullOrEmpty(line)) return false;
            String^ t = line->Trim();
            return t->Contains("G. R. Akhtar - ") || banner->IsMatch(t);
        }

        // shalimar's "Error: line N: message", on stdout, naming no file: filed under the source being compiled
        BuildMessage^ ParseShalimar(String^ line, String^ source)
        {
            if (String::IsNullOrEmpty(line)) return nullptr;
            Match^ m = shalimar->Match(line);
            if (!m->Success) return nullptr;
            BuildMessage^ b = gcnew BuildMessage();
            b->Severity = "error";
            b->FilePath = source == nullptr ? String::Empty : source;
            b->Line = Int32::Parse(m->Groups["line"]->Value);
            b->Column = 1;
            b->Code = String::Empty;
            b->Text = m->Groups["msg"]->Value->Trim();
            return b;
        }

        // c90's preprocessor: "file:line: <the directive>", then "        ^ message" - the column is where the
        // caret points past the "file:line: " prefix; a caret with nothing after it is somebody underlining
        BuildMessage^ ParseCaret(String^ previous, String^ line, String^ baseDir)
        {
            if (String::IsNullOrEmpty(previous) || String::IsNullOrEmpty(line)) return nullptr;
            int caret = line->IndexOf(L'^');
            if (caret < 0) return nullptr;
            for (int i = 0; i < caret; i++) if (line[i] != L' ' && line[i] != L'\t') return nullptr;
            String^ message = line->Substring(caret + 1)->Trim();
            if (message->Length == 0) return nullptr;
            // the line is the first ":digits: " of the text - the last ": " may be the directive's own
            // ("#error stop: here"), and the diagnostic was lost
            int after = -1;
            for (int i = previous->IndexOf(L':'); i >= 0 && after < 0; i = previous->IndexOf(L':', i + 1))
            {
                int q = i + 1;
                while (q < previous->Length && previous[q] >= L'0' && previous[q] <= L'9') q++;
                if (q > i + 1 && q + 1 < previous->Length && previous[q] == L':' && previous[q + 1] == L' ') after = q;
            }
            if (after <= 0) return nullptr;
            String^ where = previous->Substring(0, after);
            int lineAt = where->LastIndexOf(L':');
            if (lineAt <= 0 || lineAt + 1 >= where->Length) return nullptr;
            int lineNo;
            if (!Int32::TryParse(where->Substring(lineAt + 1), lineNo) || lineNo <= 0) return nullptr;
            // "^ warning: '#pragma DATA_SECTION' is TI's ..." is a warning: listed as an error it stood in the errors' count
            bool warns = message->StartsWith("warning: ");
            if (warns) message = message->Substring(9)->Trim();
            BuildMessage^ b = gcnew BuildMessage();
            b->Severity = warns ? "warning" : "error";
            b->FilePath = Absolute(where->Substring(0, lineAt), baseDir);
            b->Line = lineNo;
            int prefix = after + 2;
            b->Column = caret >= prefix ? caret - prefix + 1 : 1;
            b->Code = String::Empty;
            b->Text = message;
            return b;
        }

        // "<tool>: message" or "<path>\<tool>.exe: message": the tool about itself, an error with no place
        BuildMessage^ ParseOwnLine(String^ line, String^ toolName)
        {
            if (String::IsNullOrEmpty(toolName) || String::IsNullOrEmpty(line)) return nullptr;
            int at = line->IndexOf(": ");
            if (at <= 0) return nullptr;
            // a compiler echoing the source line it stopped on ("class D : virtual public B<C, Tr> {") names no
            // tool: text a path cannot hold is not one, where Path::GetFileName threw and the build stopped there
            String^ head = line->Substring(0, at)->Trim();
            if (head->IndexOfAny(Path::GetInvalidPathChars()) >= 0) return nullptr;
            String^ who = Path::GetFileName(head)->ToLowerInvariant();
            String^ name = toolName->ToLowerInvariant();
            if (who != name && who != String::Concat(name, ".exe")) return nullptr;
            String^ text = line->Substring(at + 2)->Trim();
            if (text->Length == 0) return nullptr;
            BuildMessage^ b = gcnew BuildMessage();
            b->Severity = "error";
            // The word after the tool's name says what the line is, as Black reads it (2026-12-16): "lnk6x: warning: b.cmd is
            // not read ..." and "lnk6x: note: the map ... says what the link had reached" were errors here - and an error
            // counted is a build that failed, so a link that ended with 0 and one warning was no success.
            if (text->StartsWith("warning:", StringComparison::OrdinalIgnoreCase)) { b->Severity = "warning"; text = text->Substring(8)->Trim(); }
            else if (text->StartsWith("note:", StringComparison::OrdinalIgnoreCase)) { b->Severity = "info"; text = text->Substring(5)->Trim(); }
            if (text->Length == 0) return nullptr;
            b->FilePath = String::Empty;
            b->Line = 0; b->Column = 0;
            b->Code = String::Empty;
            b->Text = text;
            return b;
        }

        // A line naming a place with no severity word, for a double-click or Enter on the Output pane (White's whereIs_),
        // is read by UI\ListText.h's OutputPlace (WP2.10, I12), which a console harness tests.

        // White's reading of one line of a tool's output, every rule in White's order; previous is the
        // line before (the caret rule), source the file being compiled (shalimar's rule), toolName the
        // tool's own name (its own lines)
        BuildMessage^ ParseIn(String^ line, Regex^ customRegex, String^ baseDir, String^ previous, String^ source, String^ toolName)
        {
            if (IsBanner(line)) return nullptr;
            // shalimar's line before the general shapes: "Error: line 4: ..." would otherwise read as an error named "line 4: ..."
            BuildMessage^ m = source == nullptr ? nullptr : ParseShalimar(line, source);
            if (m == nullptr) m = Parse(line, customRegex, baseDir);
            if (m == nullptr) m = ParseCaret(previous, line, baseDir);
            if (m == nullptr) m = ParseOwnLine(line, toolName);
            return m;
        }

        // Compiles a tool's custom pattern (named groups file, line, col, sev, code, msg).
        // Returns nullptr when empty or invalid. Thread-safe.
        Regex^ Compile(String^ pattern)
        {
            if (String::IsNullOrWhiteSpace(pattern)) return nullptr;
            System::Threading::Monitor::Enter(custom);
            try { return GetCustom(pattern); }
            finally { System::Threading::Monitor::Exit(custom); }
        }

        BuildMessage^ Parse(String^ line, String^ customPattern, String^ baseDir)
        {
            return Parse(line, Compile(customPattern), baseDir);
        }

        // Safe to call from several threads at once (Regex matching is thread-safe).
        BuildMessage^ Parse(String^ line, Regex^ customRegex, String^ baseDir)
        {
            if (String::IsNullOrWhiteSpace(line)) return nullptr;
            Match^ m = nullptr;
            if (customRegex != nullptr)
            {
                Match^ t = customRegex->Match(line);
                if (t->Success) m = t;
            }
            if (m == nullptr)
            {
                for each (Regex^ r in builtIn)
                {
                    Match^ t = r->Match(line);
                    if (t->Success) { m = t; break; }
                }
            }
            if (m == nullptr) return nullptr;

            BuildMessage^ b = gcnew BuildMessage();
            String^ sev = m->Groups["sev"]->Success ? m->Groups["sev"]->Value->ToLowerInvariant() : Str("error");
            b->Severity = sev->Contains("error") ? Str("error") : (String::Equals(sev, "warning") ? Str("warning") : Str("info"));
            b->Code = m->Groups["code"]->Success ? m->Groups["code"]->Value : String::Empty;
            b->Text = m->Groups["msg"]->Success ? m->Groups["msg"]->Value->Trim() : line->Trim();
            int n = 0;
            if (m->Groups["line"]->Success && Int32::TryParse(m->Groups["line"]->Value, n)) b->Line = n;
            n = 0;
            if (m->Groups["col"]->Success && Int32::TryParse(m->Groups["col"]->Value, n)) b->Column = n;
            b->FilePath = String::Empty;
            if (m->Groups["file"]->Success)
            {
                String^ f = m->Groups["file"]->Value->Trim();
                // "LINK : fatal error ..." - a tool name, not a file. Text a path cannot hold (the log's "<tools>\...")
                // is kept as written - Path::HasExtension throws on it - and the window finds the file.
                if (f->Length > 0 && f->IndexOfAny(Path::GetInvalidPathChars()) < 0 && !Path::HasExtension(f) && f->IndexOfAny(gcnew array<wchar_t>{ L'\\', L'/' }) < 0) f = String::Empty;
                if (f->Length > 0)
                {
                    try
                    {
                        b->FilePath = Path::IsPathRooted(f) || String::IsNullOrEmpty(baseDir)
                            ? f : Path::GetFullPath(Path::Combine(baseDir, f));
                    }
                    catch (Exception^) { b->FilePath = f; }
                }
            }
            return b;
        }

    private:
        array<Regex^>^ builtIn;
        Dictionary<String^, Regex^>^ custom;
        Regex^ shalimar;
        Regex^ banner;

        static String^ Absolute(String^ file, String^ baseDir)
        {
            try
            {
                if (file->Length > 0 && !Path::IsPathRooted(file) && !String::IsNullOrEmpty(baseDir)) return Path::GetFullPath(Path::Combine(baseDir, file));
            }
            catch (Exception^) { }
            return file;
        }

        Regex^ GetCustom(String^ pattern)
        {
            Regex^ r = nullptr;
            if (custom->TryGetValue(pattern, r)) return r;
            try { r = gcnew Regex(pattern, RegexOptions::IgnoreCase | RegexOptions::CultureInvariant); }
            catch (ArgumentException^) { r = nullptr; }
            custom[pattern] = r;
            return r;
        }
    };

    public enum class BuildAction { Build, Rebuild, Clean, CompileFile };

    public ref class BuildResult
    {
    public:
        property bool Success;
        property bool Cancelled;
        property String^ OutputFile;
        property int Errors;
        property int Warnings;
        property TimeSpan Elapsed;
        property BuildMessage^ FirstError;      // where the caret goes after a failed build: the first error
        property bool Native;                   // built again with the vendor's assembler and linker, as the native question asked
        property bool DryRun;                   // a dry run: nothing was built, nothing is to follow it
    };

    // The build, by White's rules: a part per compiler, a Shalimar
    // program compiled as one, a Debug build's CodeView through clang and Microsoft's link.exe /DEBUG,
    // the C6747 program through asm6x and lnk6x against RTS6x with GRIDE's own linker command file, the
    // environment the compilers read, Visual Studio's INCLUDE / LIB / PATH found without cmd.exe, the
    // native question, and the refusals (another machine's target only reaches assembly; a folder that
    // cannot be written to). Every tool, name and argument comes from the settings' entries, which come
    // from toolchain.json.
    public ref class BuildEngine
    {
    public:
        literal String^ StampFileName = ".gride-buildstamp";
        literal String^ LinkStampFileName = ".gride-linkstamp";

        // For BuildAction::CompileFile: the one file to compile (full path).
        property String^ SingleFile;
        // who answers the native question (White's askNative), on the window's thread; nullptr: nothing here
        // can ask, and the build stands
        property Func<String^, bool>^ Asker;
        // Build > Dry Run: Execute writes the build's commands and runs none (ExecuteDry)
        property bool DryRun;

        BuildEngine(GrideProject^ project, IdeSettings^ settings, Action<String^>^ output,
                    Action<BuildMessage^>^ message, CancellationToken token)
        {
            this->project = project;
            this->settings = settings;
            this->output = output;
            this->message = message;
            this->token = token;
            parser = gcnew ErrorParser();
            target = TargetInfo::Get(project->TargetValue);
            config = project->ActiveConfig();
            projectDir = project->ProjectDir;
            outDir = project->OutputDirectory();
            objDir = project->ObjectDirectory();
            exePath = OutputFileOf(project);
            library = project->LibraryFile() != nullptr;
            lines = gcnew List<String^>();
            failedStep = String::Empty;
            optionStore = project->OptionStore();
            names = NamesOf();
            clSettingsSaid = false; installHeadersSaid = false; noCrtList = false;
            clangChecked = false; clangMissing = false;
            ownPdb = false; crtLibs = nullptr; crtChosen = String::Empty;
            planning = nullptr;
            stepDone = gcnew System::Threading::AutoResetEvent(false);
            kept = nullptr; envSaid = gcnew List<String^>(); item = nullptr; shownErrors = 0; shownWarnings = 0;
        }

        // The program the block built last, by project, configuration and target. A .pro that also holds Black's
        // "configurations" entry is built from that entry - its outDir, its outputName - and Run and Debug looked where
        // Grey's own configuration puts the program: "no out\Debug\Win\p.exe - build it first", or an older exe left
        // there (the review of 2026-12-02). What the build said it made is what is run.
        static Dictionary<String^, String^>^ blockPrograms = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
        static String^ ProgramKey(GrideProject^ p)
        {
            BuildConfiguration^ c = p->ActiveConfig();
            return String::Concat(p->FilePath, "|", c == nullptr ? String::Empty : c->Name, "|", p->TargetValue.ToString());
        }
        static void RememberProgram(GrideProject^ p, String^ program)
        {
            if (p == nullptr || String::IsNullOrEmpty(p->FilePath)) return;
            System::Threading::Monitor::Enter(blockPrograms);
            try
            {
                if (String::IsNullOrEmpty(program)) blockPrograms->Remove(ProgramKey(p));
                else blockPrograms[ProgramKey(p)] = program;
            }
            finally { System::Threading::Monitor::Exit(blockPrograms); }
        }

        static String^ OutputFileOf(GrideProject^ p)
        {
            // a CCS library configuration's .lib, archived where its program would go (2026-12-17)
            String^ lib = p->LibraryFile();
            if (lib != nullptr) return lib;
            TargetInfo^ t = TargetInfo::Get(p->TargetValue);
            String^ name = String::IsNullOrWhiteSpace(p->OutputName) ? p->Name : p->OutputName->Trim();
            String^ own = Path::Combine(p->OutputDirectory(), String::Concat(name, t->ExeExt));
            if (!String::IsNullOrEmpty(p->FilePath))
            {
                String^ built = nullptr;
                System::Threading::Monitor::Enter(blockPrograms);
                try { blockPrograms->TryGetValue(ProgramKey(p), built); }
                finally { System::Threading::Monitor::Exit(blockPrograms); }
                try { if (!String::IsNullOrEmpty(built) && File::Exists(built)) return built; } catch (Exception^) { }
            }
            return own;
        }

        // the configuration: Debug unless the name says Release
        static bool IsDebugConfig(String^ name)
        {
            return name == nullptr || name->IndexOf("release", StringComparison::OrdinalIgnoreCase) < 0;
        }

        // the refusal before any tool runs: the program's folder must take a file (a probe written and
        // removed); nullptr when it does, else the sentence
        static String^ Unwritable(String^ dir)
        {
            try
            {
                Directory::CreateDirectory(dir);
                String^ probe = Path::Combine(dir, ".gride-writes-here");
                File::WriteAllText(probe, String::Empty);
                File::Delete(probe);
                return nullptr;
            }
            catch (Exception^)
            {
                return String::Concat(dir, " cannot be written to, and the program would go there - copy the project to a folder of your own, such as Documents, and build it there");
            }
        }

        BuildResult^ Execute(BuildAction action)
        {
            if (DryRun) return ExecuteDry();
            System::Diagnostics::Stopwatch^ sw = System::Diagnostics::Stopwatch::StartNew();
            BuildResult^ res = gcnew BuildResult();
            res->OutputFile = exePath;
            String^ verb = "Build";
            if (action == BuildAction::Clean) verb = "Clean";
            else if (action == BuildAction::Rebuild) verb = "Rebuild";
            else if (action == BuildAction::CompileFile) verb = "Compile";
            kept = gcnew StringBuilder();
            Out(String::Format("------ {0} started: Project: {1}, Configuration: {2}, Target: {3} ------",
                               verb, project->Name, config->Name, project->Target));
            bool ok = true;
            bool own = false;           // Grey's own planner built it: its kept log is written
            try
            {
                // Since 2026-11-13 the block, compile.dll, plans the build of a GRIDE project (the design's step 4);
                // Grey's own planner below still builds what the block does not plan yet, and says so.
                String^ whyNot = WhyNotBlock();
                usingBlock = whyNot == nullptr;
                if (usingBlock)
                {
                    ok = BuildByBlock(action, false, res);
                    if (!ok && !token.IsCancellationRequested && (action == BuildAction::Build || action == BuildAction::Rebuild))
                        ok = NativeFallback(action == BuildAction::Rebuild);
                    if (ok && blockProgram != nullptr && blockProgram->Length > 0) res->OutputFile = blockProgram;
                    if (ok) RememberProgram(project, blockProgram);
                }
                else
                {
                RememberProgram(project, nullptr);       // Grey's own planner builds where Grey's own configuration says
                own = action != BuildAction::Clean;
                if (whyNot->Length > 0) Out(String::Concat("[", whyNot, " - this build is planned by Grey's own planner, not by compile.dll]"));
                if (own) KeptHead(verb, whyNot);
                if (action != BuildAction::Clean) ok = NamesKnown();
                if (ok && (action == BuildAction::Clean || action == BuildAction::Rebuild)) ok = Clean();
                if (ok && action == BuildAction::CompileFile) ok = OwnEnd(DoCompileFile(), sw, false);
                else if (ok && action != BuildAction::Clean)
                {
                    ok = OwnEnd(DoBuild(action == BuildAction::Rebuild), sw, true);
                    if (!ok && !token.IsCancellationRequested) ok = NativeFallback(action == BuildAction::Rebuild);
                }
                else if (!ok && own && !token.IsCancellationRequested) OwnEnd(false, sw, false);
                }
            }
            catch (Exception^ ex)
            {
                AddMessage("error", String::Format("Internal build error: {0}", ex->Message), nullptr, 0);
                ok = false;
            }
            sw->Stop();
            res->Cancelled = token.IsCancellationRequested;
            res->Success = ok && !res->Cancelled && errors == 0;
            res->Errors = errors;
            res->Warnings = warnings;
            res->Elapsed = sw->Elapsed;
            res->FirstError = firstError;
            res->Native = native;
            Out(String::Format("{0} - {1} error(s), {2} warning(s)  [{3:0.0} s]",
                               res->Cancelled ? Str("Cancelled") : (res->Success ? Str("Succeeded") : Str("Failed")),
                               errors, warnings, sw->Elapsed.TotalSeconds));
            Out(String::Format("========== {0}: {1} succeeded, {2} failed ==========",
                               verb, res->Success ? 1 : 0, res->Success ? 0 : 1));
            if (own) SaveKept();
            kept = nullptr;
            return res;
        }

        // ---------------------------------------------------------------- run (Phase 9)
        static int RunOutput(GrideProject^ p, IdeSettings^ s, Action<String^>^ out, CancellationToken token)
        {
            TargetInfo^ t = TargetInfo::Get(p->TargetValue);
            String^ exe = OutputFileOf(p);
            // White's whyNotRun before a run of another machine's target
            if (!t->RunsHere && t->CrossOnly)
            {
                out->Invoke(String::Format("error: {0}", TargetInfo::WhyNotRun(p->TargetValue)));
                return -1;
            }
            if (!File::Exists(exe))
            {
                out->Invoke(String::Format("error: output '{0}' not found. Build the project first.", exe));
                return -1;
            }
            if (t->RunsNatively)
            {
                // New console window that stays open after the program ends.
                ProcessStartInfo^ psi = gcnew ProcessStartInfo("cmd.exe",
                    String::Format("/c \"\"{0}\" & echo. & pause\"", exe));
                psi->UseShellExecute = false;
                psi->CreateNoWindow = false;
                psi->WorkingDirectory = Path::GetDirectoryName(exe);
                try
                {
                    Process::Start(psi);
                    out->Invoke(String::Format("Started {0} in a new console window.", Path::GetFileName(exe)));
                    return 0;
                }
                catch (Exception^ ex)
                {
                    out->Invoke(String::Format("error: could not start program: {0}", ex->Message));
                    return -1;
                }
            }
            ToolDefinition^ runner = s->GetTool(t->RunnerId);
            String^ runnerExe = runner != nullptr ? runner->ResolvedPath() : nullptr;
            if (runnerExe == nullptr)
            {
                out->Invoke(String::Format("error: {0} is not configured or not found. Set it in Tools > Options > Toolchains.",
                                           runner != nullptr ? runner->DisplayName : t->RunnerId));
                return -1;
            }
            Dictionary<String^, String^>^ v = gcnew Dictionary<String^, String^>();
            v["exe"] = exe; v["Program"] = exe;
            v["outdir"] = Path::GetDirectoryName(exe); v["OutDir"] = Path::GetDirectoryName(exe);
            v["asmdir"] = p->ObjectDirectory();
            v["projectdir"] = p->ProjectDir; v["ProjectDir"] = p->ProjectDir; v["WorkspaceDir"] = p->ProjectDir;
            v["name"] = p->Name; v["Name"] = p->Name; v["ProjectName"] = p->Name;
            v["target"] = t->Arch; v["arch"] = t->Arch; v["Arch"] = t->Arch; v["Target"] = p->Target;
            v["args"] = String::Empty; v["Arguments"] = String::Empty; v["ShalimarRuntimeDir"] = String::Empty;
            String^ args = ToolRunner::Expand(runner->Arguments, v);
            out->Invoke(String::Format("> {0} {1}", PathUtil::Quote(runnerExe), args));
            int rc = ToolRunner::Run(runnerExe, args, p->ProjectDir, out, token, runner);
            out->Invoke(String::Format("Program exited with code {0}.", rc));
            return rc;
        }

        // ---------------------------------------------------------------- convert (Phase 10)
        static int RunConversion(ToolDefinition^ tool, String^ input, String^ outputPath, String^ workDir,
                                 Action<String^>^ out, CancellationToken token)
        {
            String^ exe = tool->ResolvedPath();
            if (exe == nullptr)
            {
                out->Invoke(String::Format("error: {0} is not configured or not found.", tool->DisplayName));
                return -1;
            }
            Dictionary<String^, String^>^ v = gcnew Dictionary<String^, String^>();
            v["in"] = input; v["Source"] = input;
            v["out"] = outputPath; v["Output"] = outputPath;
            v["includes"] = String::Empty;
            v["defines"] = String::Empty;
            v["flags"] = String::Empty;
            String^ args = ToolRunner::Expand(tool->Arguments, v);
            out->Invoke(String::Format("------ Convert: {0} -> {1} ------", Path::GetFileName(input), Path::GetFileName(outputPath)));
            out->Invoke(String::Format("> {0} {1}", PathUtil::Quote(exe), args));
            try { if (File::Exists(outputPath)) File::Delete(outputPath); } catch (Exception^) {}
            int rc = ToolRunner::Run(exe, args, workDir, out, token, tool);
            if (rc == 0 && !File::Exists(outputPath))
            {
                out->Invoke("error: the converter finished but did not create the output file.");
                rc = -1;
            }
            out->Invoke(rc == 0 ? Str("Conversion succeeded.") : String::Format("Conversion failed (code {0}).", rc));
            return rc;
        }

        // the printed name of a tool: the file's name for it while the entry runs one of its programs
        // (link.exe is "link" as GRIDE's linker and "link.exe" as Microsoft's), else the program's own
        static String^ ToolName(ToolDefinition^ t)
        {
            if (t == nullptr) return String::Empty;
            ToolEntry^ e = ToolchainFile::Current->Tool(t->Definition);
            if (e != nullptr && (String::IsNullOrWhiteSpace(t->ExecutablePath) || e->HasName(t->ExecutablePath))) return e->Name;
            String^ x = t->ExecutablePath->Trim()->Trim(L'"');
            try { return Path::GetFileNameWithoutExtension(x); }
            catch (ArgumentException^) { return x; }
        }

    private:
        GrideProject^ project;
        IdeSettings^ settings;
        Action<String^>^ output;
        Action<BuildMessage^>^ message;
        CancellationToken token;
        ErrorParser^ parser;
        TargetInfo^ target;
        BuildConfiguration^ config;
        String^ projectDir;
        String^ outDir;
        String^ objDir;
        String^ exePath;
        int errors;
        int warnings;
        BuildMessage^ firstError;
        // tool currently running (read by the output callback)
        String^ currentTool;
        String^ currentToolName;    // the program's own name, for its lines about itself
        Regex^ currentRegex;        // pre-compiled custom error pattern of the running tool
        String^ currentDir;
        String^ currentSource;      // the file being compiled (shalimar's diagnostic names none)
        String^ previousLine;       // the line before (c90's preprocessor caret)
        // the build's rules
        List<String^>^ lines;       // the build's output, which the native question looks through
        String^ failedStep;         // compile / assemble / link: where the build failed
        bool placedError;           // an error naming a file and a line was seen: a fault in the source
        bool native;                // the vendor's assembler and linker, as the native question asked
        bool dry;                   // a dry run is being written: no tool runs, nothing is cleaned, written or stamped
        List<String^>^ dryEnvironment;      // the variables said so far in a dry run, each once
        bool usingBlock;            // this build is planned by compile.dll (the native question's second build is too)
        bool library;               // a CCS library configuration: archived with ar6x, not linked (2026-12-17)
        String^ blockProgram;       // what the block's link wrote: the program the result names
        bool codeViewWarned;        // the missing clang is said once
        bool clangChecked;          // NoClang has looked
        bool clangMissing;          // and found no clang for this Debug build
        String^ lastPart;           // the part whose "$ group (compiler)" line was said last
        String^ envAssembler;       // what C90_AS ... name (worked out once a build)
        String^ envLinker;
        CompilerOptionStore^ optionStore;   // the project's Compiler Options (White's options.cpp)
        NamedPaths^ names;                  // what the project's lists, the shared lists and the defines may name
        String^ tiRuntimeDir;       // TI's lib, when the C6747 links against TI's runtime (the link's $(RuntimeDir))
        String^ tiExtraDir;         // the second directory TI's runtime is looked for in (White's tilib)
        bool romModelForTi;         // TI's linker given --rom_model where the project names no model
        bool clSettingsSaid;        // a Visual Studio project's own settings for cl were named (once a build)
        bool installHeadersSaid;    // an installation header directory kept from cl was named (once)
        bool noCrtList;             // every object cl's: they name their own C runtime, no CRT list is added
        bool ownPdb;                // every compiled file wrote its own CodeView: GRIDE's link /DEBUG writes the PDB
        String^ crtLibs;            // the link's $(CrtLibs) once the Windows C runtime is chosen (ChooseCrt); nullptr before
        String^ crtChosen;          // "grt" / "msvc" once chosen, "" where the target has no choice (the Shalimar runtime follows it)
        // Grey's own planner's screen in compile.dll's form (Setup 1.10.50): one line a file, the kept log under it
        StringBuilder^ kept;        // the kept log's text (<obj>\<project>.build.log), nullptr where none is kept
        List<String^>^ envSaid;     // the variables the kept log has given a command, each once
        ref class OwnItem
        {
        public:
            OwnItem(String^ what, int lane) { What = what; Lane = lane; Tools = gcnew List<String^>(); Said = gcnew List<String^>(); Details = gcnew List<String^>(); Errors = 0; Warnings = 0; }
            String^ What;               // the file: the source's name, or what a link or an archive writes
            int Lane;                   // the worker that ran it: its lines begin "1> "
            List<String^>^ Tools;       // the tools that ran, "c90", "masm"
            List<String^>^ Said;        // each error and warning they wrote, for under the line
            List<String^>^ Details;     // the kept log's, under the line: commands, all they wrote, exit codes
            int Errors;
            int Warnings;
        };
        OwnItem^ item;            // the file whose line is being made: its tools, counts, messages and details
        int shownErrors;            // what the screen's lines counted: the last line's count
        int shownWarnings;

        // Microsoft's runtime libraries, each refused to a link with GRIDE's runtime (docs\Runtime_Design.md 13.4)
        // =====================================================================================================
        //  The block (compile.dll, common\Common_Compilation_Design.md, step 4): it plans Build, Rebuild, Clean
        //  and Compile File of a GRIDE project; Grey runs its steps and prints its log, the text Black prints.
        //  The planner further down is Grey's own, which still builds what the block does not plan yet - a CCS
        //  project, a Visual Studio project - and any build while a tool under Tools > Options is changed from
        //  toolchain.json's (the block reads no tool from settings.json: design D5).
        // =====================================================================================================

        // null when compile.dll plans this project's builds; else why not ("" for what needs no saying)
        String^ WhyNotBlock()
        {
            if (project->IsImported || (project->IsReadOnly && !project->IsCcs3)) return String::Empty;
            if (String::IsNullOrEmpty(project->FilePath) || !File::Exists(project->FilePath)) return String::Empty;
            if (!String::IsNullOrEmpty(System::Environment::GetEnvironmentVariable("GRIDE_OLD_PLANNER"))) return "GRIDE_OLD_PLANNER is set";
            if (GrideBlock::Block::Problem != nullptr) return GrideBlock::Block::Problem;
            if (settings->Tools != nullptr)
                for each (ToolDefinition^ t in settings->Tools)
                    if (t != nullptr && t->Custom) return String::Concat("the tool ", t->DisplayName, " under Tools > Options > Toolchains is changed from toolchain.json's");
            return nullptr;
        }

        GrideBlock::BlockPlan^ PlanByBlock(BuildAction action, bool nativeTools)
        {
            GrideBlock::BlockAction a = action == BuildAction::Rebuild ? GrideBlock::BlockAction::Rebuild : action == BuildAction::Clean ? GrideBlock::BlockAction::Clean
                                      : action == BuildAction::CompileFile ? GrideBlock::BlockAction::CompileFile : GrideBlock::BlockAction::Build;
            return GrideBlock::Block::Plan(project->FilePath, config->Name, target->Arch, a,
                                           String::IsNullOrEmpty(SingleFile) ? String::Empty : Path::GetFullPath(SingleFile), nativeTools,
                                           projectDir, false, String::Concat("Grey ", AppInfo::Version),     // one line a file (1.10.47); a failed step shows its command
                                           // a .pjt's changes as held (kept or not): "{}" for none, "" would have the block read the file
                                           project->IsCcs3 && project->Edits == nullptr ? Str("{}") : CcsEdits::ToJson(project->Edits));
        }

        // one step of a plan on a worker: its tool run, everything it wrote kept
        ref class BlockWorker
        {
        public:
            BlockWorker(BuildEngine^ engine, GrideBlock::BlockStep^ step) { this->engine = engine; this->step = step; text = gcnew StringBuilder(); Code = 0; Done = false; Started = false; }
            property int Code;
            property double Seconds;
            property bool Started;
            property int Lane;          // the worker it was given, 1 .. Jobs(): its lines begin "1> " (compile 1.22)
            volatile bool Done;
            property String^ Text { String^ get() { System::Threading::Monitor::Enter(text); try { return text->ToString(); } finally { System::Threading::Monitor::Exit(text); } } }
            void Run()
            {
                try
                {
                    ToolDefinition^ how = gcnew ToolDefinition();        // only what the runner reads of a tool: how its output is spelled
                    how->OutputCodePage = step->Utf8 ? 65001 : 0;
                    System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
                    Code = ToolRunner::Run(step->Program, step->Arguments, step->Directory, gcnew Action<String^>(this, &BlockWorker::OnLine), engine->token, how, step->Environment);
                    Seconds = took->Elapsed.TotalSeconds;
                }
                catch (Exception^ ex) { OnLine(String::Concat("error: ", ex->Message)); Code = ToolRunner::ExitStartFailed; }
                finally
                {
                    Done = true;
                    engine->stepDone->Set();
                }
            }
        private:
            BuildEngine^ engine;
            GrideBlock::BlockStep^ step;
            StringBuilder^ text;
            void OnLine(String^ line) { System::Threading::Monitor::Enter(text); try { text->AppendLine(line); } finally { System::Threading::Monitor::Exit(text); } }
        };

        // a step's own lines through the diagnostics reader, for the Error List, the counts and the first error
        void ReadDiagnostics(GrideBlock::BlockStep^ step, String^ text)
        {
            currentTool = step->Tool;
            currentToolName = Path::GetFileNameWithoutExtension(step->Program);
            currentRegex = nullptr;
            currentDir = projectDir;
            currentSource = step->Kind == "link" || step->Kind == "archive" || String::IsNullOrEmpty(step->Source) ? nullptr : step->Source;
            previousLine = nullptr;
            for each (String^ raw in text->Split(gcnew array<wchar_t>{ L'\n' }))
            {
                String^ line = raw->TrimEnd(L'\r');
                if (line->Length == 0) continue;
                BuildMessage^ m = parser->ParseIn(line, currentRegex, currentDir, previousLine, currentSource, currentToolName);
                if (!parser->IsBanner(line)) previousLine = line;     // a banner, from the other stream, is not the line before a message
                if (m == nullptr) continue;
                m->Tool = currentTool;
                Count(m);
                if (message != nullptr) message->Invoke(m);
            }
        }

        void SayLog(List<String^>^ lines) { for each (String^ s in lines) Out(s); }

        // true when the build stands (built, or up to date); false when a step failed, the plan has an error, or
        // the build was cancelled
        bool BuildByBlock(BuildAction action, bool nativeTools, BuildResult^ res)
        {
            GrideBlock::BlockPlan^ plan = PlanByBlock(action, nativeTools);
            if (plan == nullptr) { AddMessage("error", GrideBlock::Block::Problem, nullptr, 0); return false; }
            try
            {
                // what the block found: into the Error List here; the log's head prints the same lines
                for each (GrideBlock::BlockProblem^ pr in plan->Problems)
                {
                    if (pr->Severity == "note") continue;
                    BuildMessage^ m = gcnew BuildMessage();
                    m->Severity = pr->Severity; m->Text = pr->Text; m->FilePath = pr->File == nullptr ? String::Empty : pr->File;
                    m->Line = 0; m->Code = String::Empty; m->Tool = "GRIDE";
                    Count(m);
                    if (message != nullptr) message->Invoke(m);
                }
                if (!plan->Runnable) { SayLog(plan->Begin()); SayLog(plan->End(0)); failedStep = "plan"; return false; }
                if (plan->Steps->Count == 0 && plan->Cleans->Count == 0 && plan->CleanFiles->Count == 0) { SayLog(plan->Begin()); return true; }
                for each (String^ dir in plan->Cleans)
                {
                    if (!Directory::Exists(dir)) continue;
                    try { Directory::Delete(dir, true); Out(String::Format("Deleted {0}", dir)); }
                    catch (Exception^ ex) { AddMessage("error", String::Format("Clean failed: {0}", ex->Message), nullptr, 0); return false; }
                }
                // the project's own files in a folder another project shares (compile 1.27): the folder stays
                for each (String^ f in plan->CleanFiles)
                {
                    if (!File::Exists(f)) continue;
                    try { File::Delete(f); Out(String::Format("Deleted {0}", f)); }
                    catch (Exception^ ex) { AddMessage("error", String::Format("Clean failed: {0}", ex->Message), nullptr, 0); return false; }
                }
                if (action == BuildAction::Clean) return true;

                System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
                plan->WriteFiles();
                SayLog(plan->Begin());
                bool ok = RunBlockSteps(plan);
                plan->SaveStamps();
                if (token.IsCancellationRequested) return false;
                SayLog(plan->End(took->Elapsed.TotalSeconds));
                if (ok) blockProgram = plan->Program;
                return ok && errors == 0;
            }
            finally { delete plan; }
        }

        // The steps wave by wave: within a wave, Jobs() at a time; each step asked whether it is up to date when its
        // wave begins - the wave before has by then rewritten what it reads - and read back in the plan's order, so
        // the Output pane, the Error List and the log are what one tool after another gave. The first step to fail
        // stops the rest: those running end, no more start.
        bool RunBlockSteps(GrideBlock::BlockPlan^ plan)
        {
            int n = plan->Steps->Count, jobs = Jobs(), at = 0;
            array<bool>^ busy = gcnew array<bool>(jobs + 2);      // the workers' numbers in use, 1 .. jobs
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
                            GrideBlock::BlockStep^ step = plan->Steps[read];
                            String^ text = w->Text;
                            int errorsBefore = errors;
                            ReadDiagnostics(step, text);
                            // A step that failed with nothing the list could read - a compiler that crashed - still gets its
                            // row, as Grey's own planner gives it one: the build said "failed (0 error(s))" over an empty list.
                            if (w->Code != 0 && w->Code != ToolRunner::ExitCancelled && w->Code != ToolRunner::ExitStartFailed && errors == errorsBefore)
                                AddMessage("error", String::Format("{0} exited with code {1} and no message the list could place - the Output pane has what it said.", step->Tool, w->Code),
                                           String::IsNullOrEmpty(step->Source) ? nullptr : step->Source, 0);
                            if (w->Code == ToolRunner::ExitStartFailed)
                            {
                                text = String::Concat(text, step->Tool, " could not be run: ", step->Program, "\r\n");
                                AddMessage("error", String::Concat(step->Tool, " could not be run: ", step->Program), nullptr, 0);
                            }
                            plan->Ran(read, w->Code == 0);
                            SayLog(plan->Finished(read, w->Code, text, w->Seconds, w->Lane));
                            if (w->Code != 0)
                            {
                                failed = true;
                                failedStep = step->Kind;
                                for each (String^ o in step->Outputs) TryDelete(o);       // half an object would look up to date
                            }
                        }
                        read++;
                    }
                    int running = 0;
                    for each (BlockWorker^ w in workers) if (w != nullptr && w->Started && !w->Done) running++;
                    for (int b = 1; b < busy->Length; b++) busy[b] = false;
                    for each (BlockWorker^ w in workers) if (w != nullptr && w->Started && !w->Done && w->Lane > 0 && w->Lane < busy->Length) busy[w->Lane] = true;
                    if (failed || token.IsCancellationRequested)
                    {
                        if (running == 0) return false;
                    }
                    else
                    {
                        if (read == end) break;
                        while (running < jobs && started < end)
                        {
                            BlockWorker^ next = workers[started++ - at];
                            if (next == nullptr) continue;
                            next->Started = true;
                            int lane = 1;
                            while (lane < busy->Length - 1 && busy[lane]) lane++;
                            busy[lane] = true;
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
            return true;
        }

        // ---- the dry run (Build > Dry Run; the design's 5.2) ---------------------------------------------------
        // The project's build as a script, and nothing run: "DRY RUN ONLY", every command of a full build written
        // whole, "DRY RUN ONLY - end". A project the block plans gets the block's text, the text Black shows. A
        // CCS project, a Visual Studio project and a build with a changed tool are planned by Grey's own planner
        // with `dry` set: it goes through the whole build, and where it would run a tool, clean a folder or write
        // a file, it says so instead.
        BuildResult^ ExecuteDry()
        {
            BuildResult^ res = gcnew BuildResult();
            res->OutputFile = exePath;
            res->DryRun = true;
            res->Success = true;
            try
            {
                String^ whyNot = WhyNotBlock();
                GrideBlock::BlockPlan^ plan = whyNot == nullptr ? PlanByBlock(BuildAction::Build, false) : nullptr;
                if (plan != nullptr)
                {
                    try { for each (String^ line in plan->DryRun()->Split(gcnew array<String^>{ "\r\n" }, StringSplitOptions::RemoveEmptyEntries)) Out(line); }
                    finally { delete plan; }
                }
                else
                {
                    if (whyNot == nullptr) whyNot = GrideBlock::Block::Problem;
                    String^ kind = project->IsCcs ? "a CCS project" : project->IsVs ? "a Visual Studio project" : whyNot;
                    dry = true;
                    dryEnvironment = gcnew List<String^>();
                    Out("DRY RUN ONLY - nothing was compiled, assembled or linked: these are the commands a full build would run");
                    Out(String::Format("GRIDE build   {0}   {1}   {2}   {3:dd-MM-yyyy HH:mm:ss}   Grey {4}", project->Name, config->Name, target->Arch, DateTime::Now, AppInfo::Version));
                    Out(String::Concat("planner       Grey's own: ", kind, project->IsImported ? " is read from its own files, which compile.dll does not plan yet" : String::Empty));
                    Out(String::Concat("project       ", String::IsNullOrEmpty(project->FilePath) ? projectDir : project->FilePath));
                    Out(String::Concat("folder        ", projectDir, "   (every command runs here)"));
                    bool ok = NamesKnown() && DoBuild(true);
                    if (!ok) Out("not runnable  the errors above stand in the way of this build");
                    Out("DRY RUN ONLY - end");
                }
            }
            catch (Exception^ ex) { Out(String::Concat("error         ", ex->Message)); Out("DRY RUN ONLY - end"); }
            finally { dry = false; }
            Out("========== DRY RUN ONLY: nothing was built ==========");
            return res;
        }

        // the variables a command of a dry run is given, each said once (again when its value changes)
        void DryEnvironment(List<String^>^ env)
        {
            if (env == nullptr) return;
            for each (String^ v in env)
            {
                if (dryEnvironment->Contains(v)) continue;
                dryEnvironment->Add(v);
                Out(String::Concat("      set ", v));
            }
        }

        // a file a build would write for a tool (the C6747's linker command file): named, and its lines shown
        void DryFile(String^ file, String^ text)
        {
            Out(String::Concat("writes        ", file));
            for each (String^ line in text->Replace("\r", String::Empty)->TrimEnd(L'\n')->Split(L'\n')) Out(String::Concat("      | ", line));
        }

    public:
        // where the block keeps the log of this project's builds, for Build > Show Build Log; null where the
        // block does not plan the project
        String^ LogFile()
        {
            if (WhyNotBlock() != nullptr) return KeptFile();       // Grey's own planner keeps its own (Setup 1.10.50)
            GrideBlock::BlockPlan^ plan = PlanByBlock(BuildAction::Build, false);
            if (plan == nullptr) return nullptr;
            try { return plan->LogFile; }
            finally { delete plan; }
        }

    private:
        literal String^ MicrosoftRuntimeRefused =
            " /NODEFAULTLIB:libcmt /NODEFAULTLIB:libcmtd /NODEFAULTLIB:msvcrt /NODEFAULTLIB:msvcrtd"
            " /NODEFAULTLIB:libucrt /NODEFAULTLIB:libucrtd /NODEFAULTLIB:ucrt /NODEFAULTLIB:ucrtd"
            " /NODEFAULTLIB:libvcruntime /NODEFAULTLIB:libvcruntimed /NODEFAULTLIB:vcruntime /NODEFAULTLIB:vcruntimed"
            " /NODEFAULTLIB:libcpmt /NODEFAULTLIB:libcpmtd /NODEFAULTLIB:msvcprt /NODEFAULTLIB:msvcprtd"
            " /NODEFAULTLIB:oldnames /NODEFAULTLIB:legacy_stdio_definitions";

        void Out(String^ s)
        {
            if (planning != nullptr) { planning->Items->Add(s); return; }
            if (output != nullptr) output->Invoke(s);
            Seen(s);
            Keep(s);
        }

        // a line the build's output holds, which the native question looks through
        void Seen(String^ s)
        {
            System::Threading::Monitor::Enter(lines);
            try { lines->Add(s); }
            finally { System::Threading::Monitor::Exit(lines); }
        }

        // ---- the screen in compile.dll's form (compile 1.24, Setup 1.10.50) ------------------------------------
        // Grey's own planner - a CCS project, a Visual Studio project, a build with a changed tool, GRIDE_OLD_PLANNER -
        // prints what the block prints (common\compile\src\log.cpp, its rules, not its code): one line a file, the
        // worker that ran it first, its tools joined by an arrow and what came of it,
        //     1> account.c    c90 -> masm - 0 errors       (the arrow U+2192, a space each side)
        // a link or an archive by the file it writes ("1> c-bank.exe   link - 0 errors"), each error and warning the
        // tools wrote under it after the same worker, "not run" for a link a failed compile kept from running, and the
        // last line "Success!" or "Failed!". Everything else - each command, all a tool wrote, its exit code, the
        // variables it was given - goes to the kept log, <obj>\<project>.build.log, under the file's line. Grey shows
        // no command lines on the screen (the block is asked for none either). A dry run is written as it was.

        // a line of the kept log alone: under the file whose line is being made, else in its place
        void Keep(String^ s)
        {
            if (item != nullptr) { item->Details->Add(String::Concat("      ", s)); return; }
            if (kept != nullptr) kept->Append(s)->Append("\r\n");
        }

        // a line of the build that is not for the screen: the command, what a tool wrote, "$ linking with link"; a dry
        // run says it, as it said it before
        void Detail(String^ s)
        {
            if (dry) { Out(s); return; }
            if (planning != nullptr) { planning->Items->Add(gcnew DetailLine(s)); return; }
            Seen(s);
            Keep(s);
        }

        // a line for the screen that the kept log has in another form (the messages under a file's line)
        void Screen(String^ s)
        {
            if (output != nullptr) output->Invoke(s);
            Seen(s);
        }

        ref class DetailLine
        {
        public:
            DetailLine(String^ text) { Text = text; }
            String^ Text;
        };

        static String^ Padded(String^ s, int width) { return s->Length + 2 > width ? String::Concat(s, "  ") : s->PadRight(width); }

        // "1> ", "12> ": the worker that ran a step; nothing where none did
        static String^ LaneMark(int lane) { return lane <= 0 ? String::Empty : String::Concat(lane.ToString(), "> "); }

        static String^ Brief(String^ what, List<String^>^ tools) { return String::Concat(Padded(what, 13), String::Join(L" \x2192 ", tools->ToArray())); }

        static String^ Counted(int errors, int warnings)
        {
            String^ r = String::Concat(errors.ToString(), errors == 1 ? Str(" error") : Str(" errors"));
            if (warnings > 0) r = String::Concat(r, ", ", warnings.ToString(), warnings == 1 ? Str(" warning") : Str(" warnings"));
            return r;
        }

        static bool WordAt(String^ l, int at, String^ w) { return at >= 0 && at + w->Length <= l->Length && String::CompareOrdinal(l, at, w, 0, w->Length) == 0; }

        // whether a tool's line is an error (or a warning) for the screen - log.cpp's counts: the word before a colon or
        // after one; a line set in from the margin only where the word begins it (TI's " error #10234-D: ...", the
        // preprocessor's "   ^ warning: ...")
        static int Says(String^ line, String^ word)
        {
            String^ l = line->ToLowerInvariant();
            if (l->Length > 0 && (l[0] == L' ' || l[0] == L'\t'))
            {
                int at = 0;
                while (at < l->Length && (l[at] == L' ' || l[at] == L'\t' || l[at] == L'>')) at++;
                if (at < l->Length && l[at] == L'^') { at++; while (at < l->Length && (l[at] == L' ' || l[at] == L'\t')) at++; }
                if (at >= l->Length) return 0;
                if (!WordAt(l, at, word) && !(WordAt(l, at, "fatal ") && WordAt(l, at + 6, word))) return 0;
            }
            for (int at = l->IndexOf(word, StringComparison::Ordinal); at >= 0; at = l->IndexOf(word, at + 1, StringComparison::Ordinal))
            {
                bool before = at == 0 || l[at - 1] == L' ' || l[at - 1] == L':' || l[at - 1] == L'\t';
                int end = at + word->Length;
                bool after = end < l->Length && (l[end] == L':' || l[end] == L' ');
                if (before && after && (l->IndexOf(L':', end) >= 0 || (at > 0 && l->LastIndexOf(L':', at) >= 0))) return 1;
            }
            return 0;
        }

        // what a tool that failed said, where no line of it reads as an error (log.cpp's toldOf): one message a line,
        // without the tool's name before it, and a line ending in ':' with each line set in under it
        static List<String^>^ ToldOf(array<String^>^ lines, String^ tool)
        {
            List<String^>^ r = gcnew List<String^>();
            for (int k = 0; k < lines->Length; ++k)
            {
                String^ l = lines[k]->TrimEnd(L'\r');
                if (l->Length == 0 || l[0] == L' ' || l[0] == L'\t') continue;
                String^ t = l->Trim();
                if (t->StartsWith(L"\x00A9")) continue;                                        // the (c) line
                String^ named = String::Concat(tool, ": ");
                if (t->Length > named->Length && t->StartsWith(named, StringComparison::OrdinalIgnoreCase)) t = t->Substring(named->Length);
                if (t->StartsWith("note: ") || t->Length == 0) continue;
                if (t[t->Length - 1] != L':') { r->Add(t); continue; }
                bool any = false;
                for (int n = k + 1; n < lines->Length; ++n)
                {
                    String^ u = lines[n]->TrimEnd(L'\r');
                    if (u->Length == 0 || (u[0] != L' ' && u[0] != L'\t')) break;
                    r->Add(String::Concat(t, " ", u->Trim()));
                    any = true;
                }
                if (!any) r->Add(t->Substring(0, t->Length - 1));
            }
            return r;
        }

        // a program that crashed ends with a Windows status, not a code of its own: what stopped it, else nullptr
        static String^ CrashOf(int code)
        {
            unsigned int status = static_cast<unsigned int>(code);
            if (status == 0xC00000FDu) return "a stack overflow";
            if (status == 0xC0000005u) return "an access violation";
            if (status == 0xC0000409u) return "a stack buffer overrun";
            if (status == 0xC000001Du) return "an illegal instruction";
            if (status == 0xC0000094u) return "an integer division by zero";
            if (status == 0xC000013Au) return "Ctrl+C";
            if ((status & 0xF0000000u) == 0xC0000000u) return "a Windows exception";
            return nullptr;
        }

        // a path in a line from the project's folder, where it begins (log.cpp's shownPath)
        String^ ScreenPath(String^ s)
        {
            if (String::IsNullOrEmpty(s) || String::IsNullOrEmpty(projectDir)) return s;
            String^ dir = projectDir->TrimEnd(gcnew array<wchar_t>{ L'\\', L'/' });
            for each (String^ d in gcnew array<String^>{ dir + "\\", dir->Replace(L'\\', L'/') + "/" })
            {
                int at = s->IndexOf(d, StringComparison::OrdinalIgnoreCase);
                if (at >= 0) return String::Concat(s->Substring(0, at), s->Substring(at + d->Length));
            }
            return s;
        }

        // the file's line begins: what comes from here until Release is under it in the kept log
        void Open(String^ what, int lane)
        {
            if (!dry && item == nullptr) item = gcnew OwnItem(what, lane);
        }

        // the file's line, the messages under it, and the kept log's lines under it there
        void Release()
        {
            OwnItem^ it = item;
            if (it == nullptr) return;
            item = nullptr;
            String^ mark = LaneMark(it->Lane);
            String^ line = String::Concat(mark, Brief(it->What, it->Tools), " - ", Counted(it->Errors, it->Warnings));
            Screen(line);
            if (kept != nullptr)
            {
                kept->Append(line)->Append("\r\n");
                for each (String^ d in it->Details) kept->Append(d)->Append("\r\n");
            }
            for each (String^ s in it->Said) Screen(String::Concat(mark, s));
            shownErrors += it->Errors;
            shownWarnings += it->Warnings;
        }

        // a file that needs nothing done: "main.c       c90 -> masm - up to date"
        void UpToDateLine(String^ what, List<String^>^ tools) { Out(String::Concat(Brief(what, tools), " - up to date")); }

        // what a tool wrote, once it has ended: each line to the kept log and to the diagnostics reader (the Error List,
        // the counts, the first error), each error and warning under the file's line; a tool that failed and said no
        // error is said in its own words, or as failed or crashed
        void ReadLines(ToolDefinition^ ran, int code, array<String^>^ got)
        {
            if (item == nullptr) Open(ToolName(ran), 1);
            String^ tool = ToolName(ran);
            item->Tools->Add(tool);
            int before = item->Errors;
            for each (String^ raw in got)
            {
                String^ line = raw == nullptr ? String::Empty : raw->TrimEnd(L'\r');
                Detail(Shown(line));
                BuildMessage^ m = parser->ParseIn(line, currentRegex, currentDir, previousLine, currentSource, currentToolName);
                if (!parser->IsBanner(line)) previousLine = line;     // a banner, from the other stream, is not the line before a message
                if (m != nullptr)
                {
                    m->Tool = currentTool;
                    Count(m);
                    if (message != nullptr) message->Invoke(m);
                }
                int e = Says(line, "error"), w = Says(line, "warning");
                item->Errors += e;
                item->Warnings += w;
                if (e != 0 || w != 0) item->Said->Add(ScreenPath(line)->Trim());
            }
            if (code == 0 || code == ToolRunner::ExitCancelled) return;
            String^ crash = CrashOf(code);
            Detail(crash == nullptr ? String::Format("exit code {0}", code)
                                    : String::Format("exit code {0} (0x{1:X8}: {2} stopped the program - it crashed)", code, static_cast<unsigned int>(code), crash));
            if (item->Errors != before) return;
            List<String^>^ told = crash != nullptr ? gcnew List<String^>() : ToldOf(got, tool);
            for each (String^ t in told) item->Said->Add(String::Concat(item->What, ": error: ", t));
            item->Errors += told->Count == 0 ? 1 : told->Count;
            if (told->Count == 0)
                item->Said->Add(String::Concat(item->What, ": error: ", tool, crash != nullptr ? String::Concat(" crashed - ", crash, " stopped it") : Str(" failed")));
        }

        // a step's error of GRIDE's own after its tool ran - "c90 did not produce '...'" - under the file's line
        void ItemError(String^ text, String^ file)
        {
            BuildMessage^ m = gcnew BuildMessage();
            m->Severity = "error"; m->Text = text; m->FilePath = file == nullptr ? String::Empty : file;
            m->Line = 0; m->Code = String::Empty; m->Tool = "GRIDE";
            if (item == nullptr) { Tell(m); return; }
            Listed(m);
            item->Said->Add(String::Concat(item->What, ": error: ", text));
            item->Errors++;
        }

        // a message for the Error List and the counts whose words the screen gives in its own form
        void Listed(BuildMessage^ m)
        {
            Count(m);
            if (message != nullptr) message->Invoke(m);
        }

        // the program as the last line names it: from the project's folder where it is under it
        String^ ShownProgram(String^ file)
        {
            String^ dir = projectDir == nullptr ? String::Empty : projectDir->TrimEnd(gcnew array<wchar_t>{ L'\\', L'/' });
            if (dir->Length > 0 && file->StartsWith(dir + "\\", StringComparison::OrdinalIgnoreCase)) return file->Substring(dir->Length + 1);
            return file;
        }

        // the last line of Grey's own planner's build: "Success!      out\Debug\Win\c-bank.exe   0 errors, 0 warnings   0.1 s",
        // "Failed!       1 error, 0 warnings   0.0 s"; none for a cancelled build. ok as given.
        bool OwnEnd(bool ok, System::Diagnostics::Stopwatch^ took, bool program)
        {
            if (dry || token.IsCancellationRequested) return ok;
            Release();
            String^ count = String::Format("{0} error{1}, {2} warning{3}   {4:0.0} s", shownErrors, shownErrors == 1 ? String::Empty : Str("s"),
                                           shownWarnings, shownWarnings == 1 ? String::Empty : Str("s"), took->Elapsed.TotalSeconds);
            bool built = program && !target->CrossOnly && !(target->Emulated && project->EmulateOnly && !library);
            if (ok && errors == 0) Out(String::Concat(Padded("Success!", 14), built ? String::Concat(ShownProgram(exePath), "   ") : String::Empty, count));
            else Out(String::Concat(Padded("Failed!", 14), count));
            return ok;
        }

        // where Grey's own planner keeps the log of a build: <obj>\<project>.build.log
        String^ KeptFile()
        {
            try { return Path::Combine(objDir, String::Concat(project->Name, ".build.log")); }
            catch (Exception^) { return nullptr; }
        }

        // the kept log's head: what was built, by which planner, where every command runs
        void KeptHead(String^ verb, String^ whyNot)
        {
            if (kept == nullptr) return;
            String^ kind = project->IsCcs ? Str("a CCS project") : project->IsVs ? Str("a Visual Studio project") : whyNot;
            kept->Append(String::Format("GRIDE {0}   {1}   {2}   {3}   {4:dd-MM-yyyy HH:mm:ss}   Grey {5}\r\n", verb->ToLowerInvariant(), project->Name, config->Name, target->Arch, DateTime::Now, AppInfo::Version));
            kept->Append(String::Concat(Padded("planner", 14), "Grey's own", String::IsNullOrEmpty(kind) ? String::Empty : String::Concat(": ", kind), "\r\n"));
            kept->Append(String::Concat(Padded("project", 14), String::IsNullOrEmpty(project->FilePath) ? projectDir : project->FilePath, "\r\n"));
            kept->Append(String::Concat(Padded("folder", 14), projectDir, "   (every command runs here)\r\n"));
        }

        // the kept log written, the one before kept as <project>.build.previous.log
        void SaveKept()
        {
            String^ file = KeptFile();
            if (kept == nullptr || file == nullptr) return;
            try
            {
                Directory::CreateDirectory(Path::GetDirectoryName(file));
                String^ previous = String::Concat(file->Substring(0, file->Length - 4), ".previous.log");
                if (File::Exists(file)) File::Copy(file, previous, true);
                File::WriteAllText(file, kept->ToString(), gcnew UTF8Encoding(false));
            }
            catch (Exception^) { }
        }

        bool OutputHas(String^ part)
        {
            System::Threading::Monitor::Enter(lines);
            try { for each (String^ l in lines) if (l != nullptr && l->IndexOf(part, StringComparison::OrdinalIgnoreCase) >= 0) return true; }
            finally { System::Threading::Monitor::Exit(lines); }
            return false;
        }

        void AddMessage(String^ sev, String^ text, String^ file, int line)
        {
            BuildMessage^ m = gcnew BuildMessage();
            m->Severity = sev; m->Text = text; m->FilePath = file == nullptr ? String::Empty : file;
            m->Line = line; m->Code = String::Empty; m->Tool = "GRIDE";
            if (planning != nullptr) planning->Items->Add(m);
            else Tell(m);
        }

        void Tell(BuildMessage^ m)
        {
            if (dry) { Out(String::Format("{0,-13} {1}", m->Severity, m->Text)); return; }
            Count(m);
            Out(String::Format("{0}: {1}", m->Severity, m->Text));
            if (String::Equals(m->Severity, "error")) shownErrors++;            // the last line counts what the screen said
            else if (String::Equals(m->Severity, "warning")) shownWarnings++;
            if (message != nullptr) message->Invoke(m);
        }

        // the first error is where the caret goes: one with a place in the source beats one without
        // (a tool's own line on the other stream can arrive first)
        void Count(BuildMessage^ m)
        {
            if (String::Equals(m->Severity, "error"))
            {
                System::Threading::Interlocked::Increment(errors);
                System::Threading::Monitor::Enter(this);
                try
                {
                    bool placed = !String::IsNullOrEmpty(m->FilePath) && m->Line > 0;
                    bool firstPlaced = firstError != nullptr && !String::IsNullOrEmpty(firstError->FilePath) && firstError->Line > 0;
                    if (firstError == nullptr || (placed && !firstPlaced)) firstError = m;
                    if (placed) placedError = true;
                }
                finally { System::Threading::Monitor::Exit(this); }
            }
            else if (String::Equals(m->Severity, "warning")) System::Threading::Interlocked::Increment(warnings);
        }

        // a tool's line as the Output pane shows it: a file of the project named by its full path ("C:\...\proj\src\a.c:7:5:
        // error: ...") from the project's folder ("src\a.c:7:5: error: ..."), so the message stays in view; the Error
        // List keeps the full path, which double-click navigation uses
        String^ Shown(String^ line)
        {
            if (String::IsNullOrEmpty(line) || String::IsNullOrEmpty(projectDir)) return line;
            String^ dir = projectDir->TrimEnd(gcnew array<wchar_t>{ L'\\', L'/' });
            String^ t = line->TrimStart();
            String^ lead = line->Substring(0, line->Length - t->Length);
            for each (String^ d in gcnew array<String^>{ dir + "\\", dir->Replace(L'\\', L'/') + "/" })
                if (t->StartsWith(d, StringComparison::OrdinalIgnoreCase) && t->Length > d->Length) return lead + t->Substring(d->Length);
            return line;
        }


        // ---------------------------------------------------------------- clean
        bool Clean()
        {
            if (!Directory::Exists(outDir)) { Out("Nothing to clean."); return true; }
            // a CCS project's program goes to the temporary directory (gride-ccs-<name>), which Clean may empty too
            bool ccsScratch = project->IsCcs && PathUtil::IsStrictlyUnder(GrideProject::CcsBuildRoot(project->Name, project->Ccs->Dir), outDir);
            if (!PathUtil::IsStrictlyUnder(projectDir, outDir) && !ccsScratch)
            {
                AddMessage("error", String::Format("Refusing to clean '{0}': it is not inside the project folder.", outDir), nullptr, 0);
                return false;
            }
            try
            {
                Directory::Delete(outDir, true);
                Out(String::Format("Deleted {0}", outDir));
                // the objects' folder, where it is not under the program's (the rule's obj\<Config>\<Target>)
                if (Directory::Exists(objDir) && PathUtil::IsStrictlyUnder(projectDir, objDir))
                {
                    Directory::Delete(objDir, true);
                    Out(String::Format("Deleted {0}", objDir));
                }
                return true;
            }
            catch (Exception^ ex)
            {
                AddMessage("error", String::Format("Clean failed: {0}", ex->Message), nullptr, 0);
                return false;
            }
        }

        // ---------------------------------------------------------------- tools
        ToolDefinition^ RequireTool(String^ id)
        {
            ToolDefinition^ t = id == nullptr ? nullptr : settings->GetTool(id);
            if (t == nullptr)
            {
                AddMessage("error", String::Format("Unknown tool '{0}'.", id), nullptr, 0);
                return nullptr;
            }
            if (!t->IsConfigured())
            {
                AddMessage("error", String::Format("{0} is not configured. Set its path in Tools > Options > Toolchains.", t->DisplayName), nullptr, 0);
                return nullptr;
            }
            if (t->ResolvedPath() == nullptr)
            {
                AddMessage("error", t->IsBareName()
                           ? String::Format("{0} not found: '{1}' - looked in {2}.", t->DisplayName, t->ExecutablePath, t->LookedIn())
                           : String::Format("{0} not found: '{1}'.", t->DisplayName, t->ExecutablePath), nullptr, 0);
                return nullptr;
            }
            return t;
        }

        // an entry that is there to be used: configured, and found
        ToolDefinition^ Usable(String^ id)
        {
            ToolDefinition^ t = id == nullptr ? nullptr : settings->GetTool(id);
            return t != nullptr && t->IsConfigured() && t->ResolvedPath() != nullptr ? t : nullptr;
        }

        static String^ LookedInPart(ToolDefinition^ t)
        {
            return t->IsBareName() ? String::Format(" (looked in {0})", t->LookedIn()) : String::Empty;
        }

        // the assembler of a step: the vendor's when the native question said so, the CodeView path's for
        // a Debug build of compiled code on a target carrying CodeView (the target's own, with a warning,
        // when it is not there), else the target's
        ToolDefinition^ AssemblerFor(bool codeView)
        {
            if (native && Usable(target->NativeAssemblerId) != nullptr) return settings->GetTool(target->NativeAssemblerId);
            if (codeView && target->DebugAssemblerId != nullptr)
            {
                ToolDefinition^ d = settings->GetTool(target->DebugAssemblerId);
                if (d != nullptr && d->IsConfigured())
                {
                    if (d->ResolvedPath() != nullptr) return d;
                    if (!codeViewWarned)
                    {
                        codeViewWarned = true;
                        AddMessage("warning", String::Format("{0} not found: '{1}' - a Debug build's CodeView goes through it; assembled with {2} instead, so the debugger will see no lines{3}",
                                                             ToolName(d), d->ExecutablePath, ToolName(settings->GetTool(target->AssemblerId)), LookedInPart(d)), nullptr, 0);
                    }
                }
            }
            return RequireTool(target->AssemblerId);
        }

        // the assembler AssemblerFor would give, asked of the settings with nothing said or counted (an up-to-date line)
        ToolDefinition^ QuietAssembler(bool codeView)
        {
            if (native && Usable(target->NativeAssemblerId) != nullptr) return settings->GetTool(target->NativeAssemblerId);
            ToolDefinition^ d = codeView && target->DebugAssemblerId != nullptr ? Usable(target->DebugAssemblerId) : nullptr;
            return d != nullptr ? d : settings->GetTool(target->AssemblerId);
        }

        // the tool that would link (or archive) the build, asked with nothing said: a "not run" line's
        ToolDefinition^ QuietLinker(bool clObjects)
        {
            if (library) return settings->GetTool(ToolIds::TmsArchiver);
            if (clObjects && target->Host)
            {
                ToolDefinition^ ms = Usable(target->DebugLinkerId);
                if (ms == nullptr) ms = Usable(target->NativeLinkerId);
                if (ms != nullptr) return ms;
            }
            if (native && Usable(target->NativeLinkerId) != nullptr) return settings->GetTool(target->NativeLinkerId);
            if (target->Emulated && Usable(target->LinkerId) == nullptr && Usable(target->NativeLinkerId) != nullptr) return settings->GetTool(target->NativeLinkerId);
            if (!clObjects && IsDebugConfig(config->Name) && target->CodeView && clangChecked && !clangMissing && NeedsClang() && Usable(target->DebugLinkerId) != nullptr)
                return settings->GetTool(target->DebugLinkerId);
            return settings->GetTool(target->LinkerId);
        }

        // the linker of the build: the vendor's when asked, Microsoft's link.exe /DEBUG for a Debug build
        // on a target carrying CodeView (the PDB), else the target's
        ToolDefinition^ LinkerFor(bool codeView)
        {
            if (native && Usable(target->NativeLinkerId) != nullptr) return settings->GetTool(target->NativeLinkerId);
            // on the emulated target TI's lnk6x stands in for a linker that is not there (White's tilinker, TI's bin)
            if (target->Emulated && Usable(target->LinkerId) == nullptr && Usable(target->NativeLinkerId) != nullptr)
            {
                ToolDefinition^ ti = settings->GetTool(target->NativeLinkerId);
                Out(String::Format("[{0} is not there - linking with {1}, {2}]", ToolName(settings->GetTool(target->LinkerId)), FileToolName(ti), ti->ResolvedPath()));
                return ti;
            }
            if (codeView && target->DebugLinkerId != nullptr)
            {
                ToolDefinition^ d = settings->GetTool(target->DebugLinkerId);
                if (d != nullptr && d->IsConfigured())
                {
                    if (d->ResolvedPath() != nullptr) return d;
                    AddMessage("warning", String::Format("Microsoft's {0} not found: '{1}' - a Debug build's PDB needs it; linked with {2} instead, so the debugger will see no lines{3}",
                                                         ToolName(d), d->ExecutablePath, ToolName(settings->GetTool(target->LinkerId)), LookedInPart(d)), nullptr, 0);
                }
            }
            return RequireTool(target->LinkerId);
        }

        String^ JoinSwitch(String^ sw, List<String^>^ items, bool resolvePaths)
        {
            if (String::IsNullOrEmpty(sw) || items == nullptr) return String::Empty;
            StringBuilder^ sb = gcnew StringBuilder();
            for each (String^ i in items)
            {
                if (String::IsNullOrWhiteSpace(i)) continue;
                String^ v = resolvePaths ? PathUtil::Quote(PathUtil::Resolve(projectDir, i)) : i->Trim();
                sb->Append(sw)->Append(v)->Append(L' ');
            }
            return sb->ToString()->Trim();
        }

        // the names a project's lists may use (NamedPaths): the .pro's "paths", settings.json's, read afresh for each
        // build, then GRIDE's own - the project's folder (the workspace's too: GRIDE 2.0 has one project), Config, Arch,
        // the installation's folders, and each library of toolchain.json under its key, the folder it is found in
        NamedPaths^ NamesOf()
        {
            NamedPaths^ n = gcnew NamedPaths();
            if (project->Paths != nullptr)
                for each (KeyValuePair<String^, String^> kv in project->Paths) n->Add(kv.Key, kv.Value);
            try
            {
                String^ file = IdeSettings::SettingsPath();
                JsonValue^ doc = File::Exists(file) ? JsonParser::ParseFile(file) : nullptr;
                JsonValue^ named = doc == nullptr ? nullptr : doc->GetObject("paths");
                if (named != nullptr) for each (String^ k in named->KeyNames) n->Add(k, named->GetString(k, String::Empty));
            }
            catch (Exception^) { /* an unreadable file: its other keys say so where they are read */ }
            String^ root = IdeSettingsPaths::InstallRootDir();
            if (root == nullptr) root = AppDomain::CurrentDomain->BaseDirectory;
            InstallationEntry^ inst = ToolchainFile::Current->Installation;
            n->AddFolder("ProjectDir", projectDir);
            n->AddFolder("WorkspaceDir", projectDir);
            n->Add("Config", IsDebugConfig(config->Name) ? Str("Debug") : Str("Release"));
            n->Add("Arch", target->Arch);
            n->AddFolder("GrideRoot", root);
            if (!String::IsNullOrWhiteSpace(IdeSettingsPaths::InstallationIncludeDir)) n->AddFolder("GrideInclude", PathUtil::Resolve(root, IdeSettingsPaths::InstallationIncludeDir));
            n->AddFolder("GrideInclude", Path::Combine(root, inst->IncludeDir));
            if (!String::IsNullOrWhiteSpace(IdeSettingsPaths::InstallationLibDir)) n->AddFolder("GrideLib", PathUtil::Resolve(root, IdeSettingsPaths::InstallationLibDir));
            n->AddFolder("GrideLib", Path::Combine(root, inst->LibDir));
            for each (LibraryEntry^ l in ToolchainFile::Current->Libraries) n->AddFolder(l->Id, IdeSettingsPaths::FindLibraryDir(l));
            return n;
        }

        // every name the lists use is known, or the build stops here, naming it and the entry: a compiler given a
        // $(NAME) says something far stranger. A CCS or Visual Studio project's $(...) are its own, and stay.
        bool NamesKnown()
        {
            names->Unknown = nullptr;
            for each (List<String^>^ list in gcnew array<List<String^>^>{ project->IncludePaths, project->Libraries, config->IncludePathsHere, config->LibrariesHere,
                     config->LibraryDirs, config->Defines, settings->SharedIncludes, settings->SharedLibraries })
                names->ExpandAll(list);
            for each (String^ role in gcnew array<String^>{ "cCompiler", "cppCompiler" })
                CompilerOptionRules::Flags(optionStore, ToolchainFile::Current->ToolByRole(role), IsDebugConfig(config->Name) ? "Debug" : "Release", target->Entry, names);
            if (names->Unknown == nullptr || project->IsImported) return true;
            AddMessage("error", String::Format("$({0}) in \"{1}\" is not a known name, or names itself: name it under \"paths\" in the .pro or in settings.json", names->Unknown, names->UnknownIn), project->FilePath, 0);
            return false;
        }

        // the defines, each after the tool's switch as White's options.cpp writes them (quoted()): one holding a space,
        // a tab or a quote is quoted whole, an inner quote escaped, so a CCS project's "GREETING=hi there" reaches the
        // compiler as one argument (-D"GREETING=hi there"); -DNAME and -DNAME=1 as they are - the Compiler Options' rule
        static String^ DefineArgument(String^ d) { return CompilerOptionRules::Argument(d->Trim()); }

        static String^ JoinDefines(String^ sw, List<String^>^ items)
        {
            if (String::IsNullOrEmpty(sw) || items == nullptr) return String::Empty;
            StringBuilder^ sb = gcnew StringBuilder();
            for each (String^ i in items)
                if (!String::IsNullOrWhiteSpace(i)) sb->Append(sw)->Append(DefineArgument(i))->Append(L' ');
            return sb->ToString()->Trim();
        }

        // the values of the placeholders, under GRIDE's names ({in}, {configflags} ...) and under
        // toolchain.json's ($(Source), $(ConfigFlags) ...); the step's own files are set by the caller
        Dictionary<String^, String^>^ Vars(ToolDefinition^ tool)
        {
            Dictionary<String^, String^>^ d = gcnew Dictionary<String^, String^>();
            ToolEntry^ e = ToolchainFile::Current->Tool(tool->Definition);
            bool debug = IsDebugConfig(config->Name);
            String^ configFlags = ConfigFlags(tool);
            // the project's include folders, then the installation's a compiler is given (White's includeFlags:
            // lib for c90, include for cpp11; none for shalimar, which takes no -I)
            List<String^>^ includeDirs = gcnew List<String^>(project->IncludePaths);
            includeDirs->AddRange(config->IncludePathsHere);
            includeDirs->AddRange(settings->SharedIncludes);
            includeDirs->AddRange(IdeSettingsPaths::InstallIncludeDirs(e));
            includeDirs = names->ExpandAll(includeDirs);
            // the machine's own compiler (cl) reads Visual Studio's INCLUDE: the installation's header directories would stand in front of it
            if (IsHostCompiler(tool)) KeepInstallHeadersFrom(includeDirs);
            String^ includes = JoinSwitch(tool->IncludeSwitch, includeDirs, true);
            String^ defines = JoinDefines(tool->DefineSwitch, names->ExpandAll(config->Defines));
            String^ crt = CrtLibraries();
            String^ rt = RuntimePath();
            String^ runtime = rt == nullptr ? String::Empty : rt;
            String^ runtimeDir = rt == nullptr ? String::Empty : Path::GetDirectoryName(rt);
            d["target"] = target->Arch;
            d["arch"] = target->Arch;
            d["config"] = config->Name;
            d["configflags"] = configFlags;
            d["name"] = project->Name;
            d["projectdir"] = projectDir;
            d["outdir"] = outDir;
            d["objdir"] = objDir;
            d["asmdir"] = objDir;
            d["exe"] = exePath;
            d["map"] = Path::ChangeExtension(exePath, ".map");
            d["flags"] = config->Flags;
            d["linkflags"] = config->LinkFlags;
            d["asmflags"] = config->AsmFlags;
            d["includes"] = includes;
            d["defines"] = defines;
            d["crtlibs"] = crt;
            d["args"] = String::Empty;
            d["runtime"] = runtime;
            d["runtimedir"] = runtimeDir;
            d["Target"] = project->Target;
            d["Arch"] = target->Arch;
            d["ArchFlag"] = e == nullptr ? String::Empty : e->ArchFlag->Replace("$(Arch)", target->Arch);
            d["Config"] = debug ? Str("Debug") : Str("Release");
            d["ConfigFlags"] = configFlags;
            d["Name"] = project->Name;
            d["ProjectName"] = project->Name;
            d["ProjectDir"] = projectDir;
            d["WorkspaceDir"] = projectDir;
            d["OutDir"] = outDir;
            d["ObjDir"] = objDir;
            d["Output"] = exePath;
            d["Program"] = exePath;
            d["CompileFlags"] = config->Flags;
            d["LinkFlags"] = config->LinkFlags;
            d["AsmFlags"] = config->AsmFlags;
            d["IncludeFlags"] = includes;
            d["DefineFlags"] = defines;
            d["CrtLibs"] = crt;
            d["Arguments"] = String::Empty;
            d["Runtime"] = runtime;
            d["RuntimeDir"] = runtimeDir;
            // set by the step, or given a meaning by a later revision
            for each (String^ later in gcnew array<String^>{ "LibDirFlags", "AsmSyntaxFlag", "LangFlags", "ShalimarRuntimeDir", "ToolDir",
                                                          "Source", "Sources", "SourceDir", "AsmFile", "AsmFiles", "ObjFile", "Objects", "LibFlags", "LinkerCmd" })
                d[later] = String::Empty;
            // the configuration's -O word: a Visual Studio configuration's own (R08), else by its kind
            d["Optimise"] = !String::IsNullOrEmpty(config->Optimise) ? config->Optimise : debug ? Str("O0") : Str("O2");
            return d;
        }

        // a Debug build on a target carrying CodeView with no clang to assemble it (a Visual Studio without
        // its "C++ Clang tools"): made the Release way - no -g, the MASM spelling, masm and the target's
        // linker - and said once, rather than masm being handed clang's assembly (the user, 2026-10-21)
        bool NoClang()
        {
            if (clangChecked) return clangMissing;
            clangChecked = true;
            if (native || !IsDebugConfig(config->Name) || !target->CodeView || target->DebugAssemblerId == nullptr) return false;
            if (!NeedsClang()) return false;
            ToolDefinition^ d = settings->GetTool(target->DebugAssemblerId);
            if (d != nullptr && d->IsConfigured() && d->ResolvedPath() != nullptr) return false;
            clangMissing = true;
            codeViewWarned = true;
            AddMessage("warning", String::Format("{0} not found - this Debug build has no source line table: {1} and {2} make the program, the debugger shows no lines (Visual Studio's \"C++ Clang tools for Windows\" add it){3}",
                                                 d != nullptr ? ToolName(d) : "clang", ToolName(settings->GetTool(target->AssemblerId)),
                                                 ToolName(settings->GetTool(target->LinkerId)), d != nullptr ? LookedInPart(d) : String::Empty), nullptr, 0);
            return true;
        }

        // a Debug build of a compiler that writes its CodeView in the MASM spelling itself (toolchain.json's
        // asmSyntaxFlags.ownCodeView: c90, shalimar, cpp11 from 1.29): GRIDE's masm carries it and GRIDE's
        // link /DEBUG writes the PDB - no clang, no Microsoft link.exe
        bool OwnCodeView(ToolDefinition^ compiler)
        {
            if (native || compiler == nullptr || !IsDebugConfig(config->Name) || !target->CodeView) return false;
            ToolEntry^ e = ToolchainFile::Current->Tool(compiler->Definition);
            return e != nullptr && !String::IsNullOrEmpty(e->AsmSyntaxFlag("ownCodeView"));
        }

        // whether a Debug build has a file whose compiler cannot write its own CodeView, which clang must then carry
        bool NeedsClang()
        {
            for each (String^ rel in project->SourceFiles)
            {
                String^ src = project->ResolvePath(rel);
                if (!project->IsBuilt(rel) || config->Excludes(src)) continue;
                String^ why;
                String^ id = TargetInfo::CompilerFor(AsCpp(src) ? Str(".cpp") : Path::GetExtension(src), settings, WordFor(src), why);
                ToolDefinition^ c = id == nullptr ? nullptr : settings->GetTool(id);
                if (c == nullptr || WritesObject(c)) continue;
                if (!OwnCodeView(c)) return true;
            }
            return false;
        }

        static String^ WithoutDashG(String^ flags)
        {
            List<String^>^ kept = gcnew List<String^>();
            for each (String^ f in flags->Split(gcnew array<wchar_t>{ L' ' }, StringSplitOptions::RemoveEmptyEntries))
                if (!String::Equals(f, "-g")) kept->Add(f);
            return String::Join(" ", kept);
        }

        // **Struct member alignment** (2026-12-30): -Zp<n> to c90 and cpp11 where the project's is not the default 8 - a .pro's
        // "structAlignment", a Visual Studio project's StructMemberAlignment. Nothing to cl (toolchain.json's projectSettings
        // map gives it /Zp) or to any other tool; "" for those and for 8
        String^ PackingFlag(ToolDefinition^ compiler)
        {
            if (compiler == nullptr || (!String::Equals(compiler->Id, ToolIds::CompilerC90) && !String::Equals(compiler->Id, ToolIds::CompilerCpp11))) return String::Empty;
            int n = project->StructAlignmentFor(config);
            return n == GrideProject::DefaultStructAlignment ? String::Empty : String::Concat("-Zp", n.ToString());
        }

        // the tool's flags for the configuration, as toolchain.json gives them (configFlags, with the
        // target's exception in configFlagsByTarget: shalimar's --debug off the C6747), without -g where
        // the target carries no debug information (emitsDebugInfo), or where no clang assembles it (NoClang)
        String^ ConfigFlags(ToolDefinition^ tool)
        {
            ToolEntry^ e = ToolchainFile::Current->Tool(tool->Definition);
            if (e == nullptr) return String::Empty;
            String^ own;
            if (config->ConfigFlagsByRole != nullptr && config->ConfigFlagsByRole->TryGetValue(e->Role, own)) return own;
            bool debug = IsDebugConfig(config->Name);
            // a compiler writing its own CodeView keeps -g with no clang to carry it
            bool clangCompiler = (e->Role == "cCompiler" || e->Role == "cppCompiler" || e->Role == "shalimarCompiler") && !OwnCodeView(tool);
            // the Compiler Options: a compiler listing options takes the project's (the defaults where it set none)
            if (CompilerOptionRules::Governs(e))
            {
                String^ chosen = CompilerOptionRules::Flags(optionStore, e, debug ? "Debug" : "Release", target->Entry, names);
                return debug && clangCompiler && NoClang() ? WithoutDashG(chosen) : chosen;
            }
            String^ flags = e->ConfigFlagsFor(debug ? "Debug" : "Release", target->Arch);
            if (!debug) return flags;
            if (!target->EmitsDebugInfo || (clangCompiler && NoClang())) return WithoutDashG(flags);
            return flags;
        }

        // the compiler's assembler spelling (White's assemblerFlag, the compiler's asmSyntaxFlags): ownCodeView's
        // for a Debug build of a compiler writing its own CodeView, codeview's for one carrying CodeView through
        // clang, assemblerNamed's for the host target when an assembler is named, else none
        String^ AsmSyntaxFlag(ToolDefinition^ compiler, bool codeView)
        {
            ToolEntry^ e = ToolchainFile::Current->Tool(compiler->Definition);
            if (e == nullptr) return String::Empty;
            if (OwnCodeView(compiler)) return e->AsmSyntaxFlag("ownCodeView");
            if (codeView) return e->AsmSyntaxFlag("codeview");
            ToolDefinition^ as = settings->GetTool(target->AssemblerId);
            return target->Host && as != nullptr && as->IsConfigured() ? e->AsmSyntaxFlag("assemblerNamed") : String::Empty;
        }

        // the C runtime the host link names for the configuration (the target's hostCrt library); the one
        // ChooseCrt took once the link is near
        String^ CrtLibraries()
        {
            if (crtLibs != nullptr) return crtLibs;
            LibraryEntry^ l = target->RuntimeLibrary;
            if (l == nullptr || !String::Equals(l->Kind, "hostCrt")) return String::Empty;
            return l->FileFor(IsDebugConfig(config->Name));
        }

        // The Windows C runtime a link takes: "grt" (GRIDE's) or "msvc" (Microsoft's). Tools > Options says which;
        // automatic is Microsoft's only where Visual Studio is found and cl's objects are among the inputs - they
        // name its libraries themselves - and GRIDE's otherwise, always where there is no Visual Studio.
        String^ WindowsRuntime(bool clObjects)
        {
            String^ choice = settings->EffectiveWindowsRuntime();
            if (choice != "auto") return choice;
            return clObjects && VisualStudio::Find() != nullptr ? Str("msvc") : Str("grt");
        }

        // a host C runtime's libraries as the link takes them: where the entry names a directory (GRIDE's, lib
        // beside GRIDE) each file by its full path, so no LIB is read for them; else the names, found through LIB
        // (Microsoft's). Null where the entry's directory or one of its files is not there.
        String^ CrtFiles(String^ crt, bool debug)
        {
            LibraryEntry^ lib = ToolchainFile::Current->LibraryByKind(target->Arch, "hostCrt", crt);
            if (lib == nullptr) return String::Empty;
            if (String::IsNullOrEmpty(lib->Directory)) return lib->FileFor(debug);
            String^ dir = IdeSettingsPaths::FindLibraryDir(lib);
            if (dir == nullptr) return nullptr;
            List<String^>^ paths = gcnew List<String^>();
            for each (String^ f in lib->FileFor(debug)->Split(gcnew array<wchar_t>{ L' ' }, StringSplitOptions::RemoveEmptyEntries))
            {
                String^ full = Path::Combine(dir, f);
                if (!File::Exists(full)) return nullptr;
                paths->Add(PathUtil::Quote(full));
            }
            return String::Join(" ", paths);
        }

        // the Windows C runtime of the link, where the target has GRIDE's beside Microsoft's: its libraries into
        // $(CrtLibs), said once; false, with the error, where GRIDE's is chosen and not there
        bool ChooseCrt(bool clObjects)
        {
            LibraryEntry^ grt = ToolchainFile::Current->LibraryByKind(target->Arch, "hostCrt", "grt");
            if (grt == nullptr || !String::Equals(grt->Crt, "grt", StringComparison::OrdinalIgnoreCase)) return true;
            bool debug = IsDebugConfig(config->Name);
            bool said = crtLibs != nullptr;
            String^ dir = IdeSettingsPaths::FindLibraryDir(grt);
            String^ where = dir == nullptr ? grt->Directory : dir;
            crtChosen = WindowsRuntime(clObjects);
            String^ libs = CrtFiles(crtChosen, debug);
            if (libs == nullptr && settings->EffectiveWindowsRuntime() == "auto" && VisualStudio::Find() != nullptr)
            {
                if (!said) Out(String::Format("[GRIDE's C runtime is not in {0} - Microsoft's (Visual Studio's) is linked instead]", where));
                crtChosen = "msvc";
                libs = CrtFiles(crtChosen, debug);
            }
            if (libs == nullptr)
            {
                AddMessage("error", String::Format("GRIDE's C runtime is not there: grtstart.lib, grtcompat.lib, grtcxx.lib, grtc.lib, grtwin.lib and kernel32.lib are looked for in {0} "
                                                   "beside GRIDE (Setup installs them; Build Solution writes them into x64\\<Configuration>\\lib)", where), nullptr, 0);
                failedStep = "link";
                return false;
            }
            // a library cl built names Microsoft's runtime by /DEFAULTLIB (libcmt, oldnames ...): with GRIDE's
            // runtime those names are refused, and what cl's code calls beyond the C library is grtcompat's
            if (crtChosen == "grt") libs += MicrosoftRuntimeRefused;
            crtLibs = libs;
            if (said) return true;
            if (crtChosen == "grt" && clObjects)
                AddMessage("warning", "cl's objects name Microsoft's C runtime, and GRIDE's runtime is chosen (Tools > Options > GRIDE Paths, Windows C runtime): they may not link", nullptr, 0);
            Out(crtChosen == "grt" ? String::Format("[GRIDE's C runtime: grtstart, grtcompat, grtcxx, grtc, grtwin and kernel32.lib from {0} - no Visual Studio or Windows SDK library]", where)
                                   : String::Format("[Microsoft's C runtime: {0}, found through LIB]", libs));
            return true;
        }

        // the runtime library of the configuration: the library's Debug file (rts6xd.lib) beside the found one for a Debug build
        String^ RuntimePath()
        {
            if (target->RuntimeId == nullptr) return nullptr;
            ToolDefinition^ rt = settings->GetTool(target->RuntimeId);
            String^ found = rt != nullptr ? rt->ResolvedPath() : nullptr;
            if (found == nullptr || !IsDebugConfig(config->Name)) return found;
            // A project read from CCS links the optimized library in both configurations, as CCS links its one rts6740
            // library in both: its linker command file is a board's memory, sized for that (with rts6xd.lib the Debug
            // program of ccsSampleExt asked 339 KB of the 256 KB its C6747.cmd gives).
            if (project->IsCcs) return found;
            LibraryEntry^ l = target->RuntimeLibrary;
            String^ debugName = l == nullptr ? String::Empty : l->FileFor(true);
            if (debugName->Length == 0) return found;
            String^ debugOne = Path::Combine(Path::GetDirectoryName(found), debugName);
            return File::Exists(debugOne) ? debugOne : found;
        }

        // ---------------------------------------------------------------- the environment
        // what every tool of the host target runs with: Visual Studio's INCLUDE, LIB and PATH, found
        // without cmd.exe (VendorTools.h), unless the tool has a setup script of its own, which sets them
        List<String^>^ ToolEnvironment(ToolDefinition^ tool)
        {
            List<String^>^ env = gcnew List<String^>();
            if (target->Host && String::IsNullOrWhiteSpace(tool->SetupScript)) env->AddRange(VisualStudio::EnvironmentLines());
            return env;
        }

        // the environment set before a compiler runs (White's prepareFor): each compiler's *_AS and *_LD
        // name the project's assembler and linker - empty for a Debug build carrying CodeView, which clang
        // and link.exe take; the variables are the compilers' own (toolchain.json's environment)
        List<String^>^ CompileEnvironment(ToolDefinition^ compiler, bool codeView)
        {
            List<String^>^ env = ToolEnvironment(compiler);
            if (envAssembler == nullptr)
            {
                ToolDefinition^ as = Usable(target->AssemblerId);
                ToolDefinition^ ld = Usable(target->LinkerId);
                envAssembler = as == nullptr ? String::Empty : as->ResolvedPath();
                envLinker = ld == nullptr ? String::Empty : ld->ResolvedPath();
            }
            ToolEntry^ own = ToolchainFile::Current->Tool(compiler->Definition);
            if (CompilerOptionRules::Governs(own)) env->AddRange(CompilerOptionRules::Environment(optionStore, own, config->Name));
            for each (ToolEntry^ e in ToolchainFile::Current->Tools)
            {
                if (ToolIds::CompilerOfRole(e->Role) == nullptr) continue;
                for each (KeyValuePair<String^, String^> kv in e->Environment)
                {
                    if (kv.Key->EndsWith("_AS")) env->Add(String::Concat(kv.Key, "=", codeView ? String::Empty : envAssembler));
                    else if (kv.Key->EndsWith("_LD")) env->Add(String::Concat(kv.Key, "=", codeView ? String::Empty : envLinker));
                }
            }
            return env;
        }

        // one tool run: a compile step's is decided before any tool runs, and run here when the build runs one step
        // at a time, else on a worker with its lines kept, which are read back in the project's order
        ref class ToolPass
        {
        public:
            ToolPass() { Removed = gcnew array<String^>(0); Lines = gcnew List<String^>(); Code = 0; Made = false; }
            ToolDefinition^ Tool;
            String^ Exe;
            String^ Args;
            List<String^>^ Env;
            Regex^ Pattern;
            String^ Source;             // {in}: shalimar's diagnostic and "did not produce" are filed under it
            array<String^>^ Removed;    // removed before it runs, so an old one is not taken for its work
            String^ Writes;             // removed when it fails: half an object would look up to date
            String^ Step;               // compile / assemble: the failedStep when it fails
            String^ Refused;            // said after it fails, or nullptr
            List<String^>^ Lines;
            int Code;
            bool Made;                  // it succeeded and Writes is there
        };

        // a tool that makes a file of its own - a link, an archive, an assembly of the Shalimar runtime: run, and its line
        // said ("1> c-bank.exe   link - 0 errors") with its messages under it. A tool that ended well and did not write
        // `writes` failed (1). A dry run says its command and runs nothing.
        int RunItem(ToolDefinition^ tool, Dictionary<String^, String^>^ vars, List<String^>^ env, String^ what, String^ writes)
        {
            ToolPass^ p = Pass(tool, vars, env);
            if (dry)
            {
                int b = BeginPass(p);
                p->Code = 0;
                EndPass(p, b);
                return 0;
            }
            Open(what, 1);
            int before = BeginPass(p);
            p->Code = ToolRunner::Run(p->Exe, p->Args, projectDir, gcnew Action<String^>(gcnew LineKeeper(p->Lines), &LineKeeper::Keep), token, tool, env);
            ReadLines(tool, p->Code, LineKeeper::Kept(p->Lines));
            EndPass(p, before);
            if (p->Code == ToolRunner::ExitCancelled) { Drop(); return p->Code; }
            if (p->Code == 0 && writes != nullptr && !File::Exists(writes))
            {
                ItemError(String::Format("{0} did not produce '{1}'.", tool->DisplayName, writes), nullptr);
                p->Code = 1;
            }
            Release();
            return p->Code;
        }

        // a file's line given up (the build was cancelled): what it has for the kept log is kept, no line is said
        void Drop()
        {
            OwnItem^ it = item;
            item = nullptr;
            if (it != nullptr && kept != nullptr) for each (String^ d in it->Details) kept->Append(d)->Append("\r\n");
        }

        // a tool's run as its command line, environment and reader, decided before it runs
        ToolPass^ Pass(ToolDefinition^ tool, Dictionary<String^, String^>^ vars, List<String^>^ env)
        {
            ToolPass^ p = gcnew ToolPass();
            p->Tool = tool;
            p->Exe = tool->ResolvedPath();
            p->Args = ToolRunner::Expand(tool->Arguments, vars);
            p->Env = env;
            p->Pattern = parser->Compile(tool->ErrorPattern);      // compiled before output threads start
            String^ in;
            p->Source = vars->TryGetValue("in", in) ? in : nullptr;
            return p;
        }

        // the "> program arguments" line and the reader set for the run's lines; the errors counted before them
        int BeginPass(ToolPass^ p)
        {
            if (dry) DryEnvironment(p->Env);
            else if (p->Env != nullptr)
                for each (String^ v in p->Env)          // the kept log gives each variable once (again when its value changes)
                {
                    if (envSaid->Contains(v)) continue;
                    envSaid->Add(v);
                    Detail(String::Concat("set ", v));
                }
            Detail(String::Format("> {0} {1}", PathUtil::Quote(p->Exe), p->Args));
            currentTool = p->Tool->DisplayName;
            currentToolName = Path::GetFileNameWithoutExtension(p->Exe);
            currentRegex = p->Pattern;
            currentDir = projectDir;
            currentSource = p->Source;
            previousLine = nullptr;
            return errors;
        }

        void EndPass(ToolPass^ p, int errorsBefore)
        {
            if (p->Code == 0 || p->Code == ToolRunner::ExitCancelled || errors != errorsBefore) return;
            // the Error List's row; the screen says it under the file's line, in the words the tool used
            BuildMessage^ m = gcnew BuildMessage();
            m->Severity = "error"; m->Text = String::Format("{0} exited with code {1}.", p->Tool->DisplayName, p->Code);
            m->FilePath = String::Empty; m->Line = 0; m->Code = String::Empty; m->Tool = "GRIDE";
            if (dry) Tell(m);
            else Listed(m);
        }

        // Fingerprint of everything that should force a full rebuild when changed.
        String^ BuildStamp()
        {
            StringBuilder^ sb = gcnew StringBuilder();
            sb->AppendLine(project->Target)->AppendLine(config->Name)->AppendLine(config->Flags)
              ->AppendLine(config->AsmFlags)
              ->AppendLine(PathUtil::JoinList(names->ExpandAll(config->Defines)))->AppendLine(PathUtil::JoinList(names->ExpandAll(project->IncludePaths)))
              ->AppendLine(native ? "the vendor's assembler" : "the project's assembler")
              ->AppendLine(IsDebugConfig(config->Name) && target->CodeView && !NeedsClang() ? "the compilers' own CodeView" : String::Empty);
            array<String^>^ ids = gcnew array<String^>{ ToolIds::CompilerC90, ToolIds::CompilerCpp11, ToolIds::CompilerShalimar,
                                                        target->AssemblerId, target->DebugAssemblerId, target->NativeAssemblerId };
            for each (String^ id in ids)
            {
                ToolDefinition^ t = id == nullptr ? nullptr : settings->GetTool(id);
                if (t != nullptr) sb->AppendLine(t->ExecutablePath)->AppendLine(t->Arguments)->AppendLine(t->IncludeSwitch)
                                    ->AppendLine(t->DefineSwitch)->AppendLine(t->Environment)->AppendLine(t->SetupScript);
                // The flags the tool is given for this configuration - a CCS project's level, -g and --no_compress, the
                // Compiler Options of a lone file - and the tool itself by its time: none of them was in the stamp, so a
                // changed option, a .cproject edited in CCS or a compiler replaced by Setup built nothing (the review of
                // 2026-12-02).
                if (t != nullptr)
                {
                    try { sb->AppendLine(ConfigFlags(t)); } catch (Exception^) { }
                    // the struct member alignment: a line only where it gives -Zp, so a stamp of 8 is the stamp it was
                    if (PackingFlag(t)->Length > 0) sb->AppendLine(PackingFlag(t));
                    try { String^ exe = t->ResolvedPath(); if (!String::IsNullOrEmpty(exe) && File::Exists(exe)) sb->AppendLine(File::GetLastWriteTimeUtc(exe).Ticks.ToString()); } catch (Exception^) { }
                }
            }
            // the include folders of this configuration (a CCS project's are its own), the project's compiler word, and
            // whether a .c file is C++ here
            if (config->IncludePathsHere != nullptr) sb->AppendLine(String::Join("|", config->IncludePathsHere->ToArray()));
            sb->AppendLine(project->Toolchain)->AppendLine(project->CAsCpp || settings->TreatCAsCpp ? "c as c++" : String::Empty);
            return sb->ToString();
        }

        // Everything the link step depends on besides the object files.
        String^ LinkStamp(ToolDefinition^ linker, List<String^>^ libs, List<String^>^ cmdFiles)
        {
            StringBuilder^ sb = gcnew StringBuilder();
            sb->AppendLine(exePath)->AppendLine(config->LinkFlags)
              ->AppendLine(linker->ExecutablePath)->AppendLine(linker->Arguments)->AppendLine(linker->LibrarySwitch)
              ->AppendLine(linker->Environment)->AppendLine(linker->SetupScript)
              ->AppendLine(String::Join("|", libs->ToArray()))->AppendLine(String::Join("|", cmdFiles->ToArray()))
              ->AppendLine(String::Join("|", config->LibraryDirs->ToArray()))
              ->AppendLine(crtLibs == nullptr ? String::Empty : crtLibs)->AppendLine(ownPdb ? "/DEBUG" : String::Empty);
            // a command file edited: its time is part of what the link reads
            for each (String^ c in cmdFiles) { try { if (File::Exists(c)) sb->AppendLine(File::GetLastWriteTimeUtc(c).Ticks.ToString()); } catch (Exception^) { } }
            return sb->ToString();
        }

        static DateTime TimeOf(String^ f)
        {
            return File::Exists(f) ? File::GetLastWriteTimeUtc(f) : DateTime::MinValue;
        }

        static void TryDelete(String^ f)
        {
            try { if (File::Exists(f)) File::Delete(f); } catch (Exception^) {}
        }

        // **The libraries among the project's files** (compile 1.21, the user, 2026-12-23: ".cmd and .asm inside a .c
        // project or .cpp project, would be acceptable to all of the options other than shalimar", "along with a .lib
        // file going directly to linker"): a .lib, and a .a where the target is not Windows, of a group the build takes,
        // linked whatever compiler is selected - as the block links it. A group could hold one, and the link never took
        // it. A Shalimar build links as it did: none. A project read from CCS or Visual Studio gives its own.
        List<String^>^ LibraryFiles()
        {
            List<String^>^ r = gcnew List<String^>();
            if (project->IsImported || project->SourceFiles == nullptr) return r;
            for each (String^ rel in project->SourceFiles)
            {
                String^ full = project->ResolvePath(rel);
                String^ ext = Path::GetExtension(full)->ToLowerInvariant();
                if (!project->IsBuilt(rel) || config->Excludes(full)) continue;
                if (settings->IsShalimarExtension(ext)) return gcnew List<String^>();
                bool lib = ext == ".lib" || (ext == ".a" && target->Kind != TargetKind::Windows);
                if (!lib || !File::Exists(full) || String::Equals(ToolWords::ToolOfWord(project->ToolchainFor(full)), ToolIds::CompilerShalimar)) continue;
                if (!r->Contains(full)) r->Add(full);
            }
            return r;
        }

        // whether an entry of the .pro (a name, or a pattern whose last part takes * and ?) takes a project-relative path
        static bool EntryTakes(String^ entry, String^ rel)
        {
            String^ e = entry->Trim()->Replace(L'\\', L'/');
            if (e->StartsWith("./")) e = e->Substring(2);
            String^ re = "^" + System::Text::RegularExpressions::Regex::Escape(e)->Replace("\\*", "[^/]*")->Replace("\\?", "[^/]") + "$";
            return System::Text::RegularExpressions::Regex::IsMatch(rel->Replace(L'\\', L'/'), re, System::Text::RegularExpressions::RegexOptions::IgnoreCase);
        }

        // **A source in the project's folders that no group takes** (compile 1.21, the user's case of 2026-12-23: b.c
        // renamed b.cpp outside GRIDE under "Sources": ["*.c"] was left out of the build without a word, and the link
        // missed its functions): a C, C++ or assembly file - on the C6747 a .cmd of MEMORY or SECTIONS - in a folder the
        // project's own entries reach, that no group takes and nothing excludes; said once as a warning, in the block's
        // words. Not a header, a library, the output or object folders, or a project read from CCS or Visual Studio.
        String^ UnlistedSources()
        {
            if (!project->ByPattern || project->GroupEntries == nullptr) return String::Empty;
            HashSet<String^>^ taken = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            if (project->SourceFiles != nullptr) for each (String^ rel in project->SourceFiles) taken->Add(Path::GetFullPath(project->ResolvePath(rel)));
            array<String^>^ never = gcnew array<String^>{ Path::GetFullPath(outDir)->TrimEnd(L'\\'), Path::GetFullPath(objDir)->TrimEnd(L'\\') };
            List<String^>^ folders = gcnew List<String^>();
            for each (KeyValuePair<String^, List<String^>^> g in project->GroupEntries)
                for each (String^ e in g.Value)
                {
                    String^ entry = e->Replace(L'/', L'\\');
                    int slash = entry->LastIndexOf(L'\\');
                    String^ sub = slash < 0 ? String::Empty : entry->Substring(0, slash);
                    if (sub->IndexOfAny(gcnew array<wchar_t>{ L'*', L'?' }) >= 0) continue;
                    String^ folder;
                    try { folder = Path::GetFullPath(Path::Combine(projectDir, sub))->TrimEnd(L'\\'); }
                    catch (Exception^) { continue; }
                    bool refused = false, there = false;
                    for each (String^ n in never)
                        if (String::Compare(folder, n, true) == 0 || folder->StartsWith(n + "\\", StringComparison::OrdinalIgnoreCase)) refused = true;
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
                    String^ ext = Path::GetExtension(f)->ToLowerInvariant();
                    if (taken->Contains(f) || TargetInfo::IsHeader(ext) || PathUtil::SamePath(f, project->FilePath)) continue;
                    bool source = ext == ".c" || ext == ".cpp" || ext == ".cc" || ext == ".cxx" || ext == ".c++" || TargetInfo::IsAssemblySource(ext);
                    if (!source && TargetInfo::IsLinkerCommandFile(ext, target->Kind))
                    {
                        try { String^ text = File::ReadAllText(f); source = text->Contains("MEMORY") || text->Contains("SECTIONS"); }
                        catch (Exception^) { }
                    }
                    if (!source || config->Excludes(f)) continue;
                    bool dropped = false;
                    if (project->Configurations != nullptr) for each (BuildConfiguration^ c in project->Configurations) if (c != nullptr && c->Excludes(f)) dropped = true;
                    String^ rel = project->RelativePath(f)->Replace(L'\\', L'/');
                    if (project->Exclude != nullptr) for each (String^ x in project->Exclude) if (EntryTakes(x, rel)) dropped = true;
                    if (!dropped) found->Add(rel);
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

        // Newest project header and the TMS linker command files.
        void ScanProjectFiles(DateTime% newestHeader, List<String^>^ cmdFiles)
        {
            newestHeader = DateTime::MinValue;
            for each (String^ rel in project->SourceFiles)
            {
                String^ full = project->ResolvePath(rel);
                String^ ext = Path::GetExtension(full);
                if (TargetInfo::IsHeader(ext))
                {
                    DateTime t = TimeOf(full);
                    if (t > newestHeader) newestHeader = t;
                }
                else if (TargetInfo::IsLinkerCommandFile(ext, target->Kind) && config->LinkerCommandFiles == nullptr && !config->Excludes(full))
                    cmdFiles->Add(full);
            }
            // a configuration that names its own command files (a CCS configuration's, exclusions applied) links with those
            if (config->LinkerCommandFiles != nullptr)
                for each (String^ c in config->LinkerCommandFiles) if (File::Exists(c)) cmdFiles->Add(c);
        }

        // ---------------------------------------------------------------- compile steps
        // Result of compiling one step.
        enum class StepResult { Skipped, UpToDate, Built, Failed, Cancelled };

        // one compile step: a source of its own, or a Shalimar program's sources together (shalimar
        // compiles a program as one command, its assembly and object named after the program)
        ref class Unit
        {
        public:
            Unit() { Sources = gcnew List<String^>(); }
            List<String^>^ Sources;     // full paths; the first one is $(Source)
            String^ CompilerId;         // nullptr: an assembly source, assembled as it is
            String^ Stem;
            String^ AsmFile;            // what the compiler writes (the source itself for an assembly source; cl's listing)
            String^ ObjFile;
            bool WritesObject;          // the compiler writes the object itself (cl): nothing is assembled after it
        };

        // a compile step as it is said and run: in order, the lines said (String^), the messages added
        // (BuildMessage^) and the tool runs (ToolPass^)
        ref class CompileStep
        {
        public:
            CompileStep() { Items = gcnew List<Object^>(); Planned = StepResult::Built; Result = StepResult::Skipped; Size = 0; SharedPdb = false; Started = false; Done = false;
                            What = String::Empty; Tools = gcnew List<String^>(); Lane = 0; }
            List<Object^>^ Items;
            String^ What;               // its file on the screen's line: the source's name (a Shalimar program's, each)
            List<String^>^ Tools;       // the tools an up-to-date step would have run, for its "up to date" line
            int Lane;                   // the worker that ran it, 1 .. Jobs(); 0 where no tool ran
            StepResult Planned;         // what it comes to when every tool run succeeds
            StepResult Result;
            Int64 Size;                 // its sources' bytes: the largest start first, so the longest does not start last
            bool SharedPdb;             // cl writing the build's one PDB: two at once cannot share it (C1041), so never beside another
            bool Started;
            volatile bool Done;
        };

        CompileStep^ planning;          // the step being planned: what Out and AddMessage say goes into it
        System::Threading::AutoResetEvent^ stepDone;

        // The compiler word a file is given (1.10.47): its group's, else the project's, else the settings' (Tools > Options >
        // Default compiler) - the block's wordFor. Grey's own planner read the project's word alone, so a lone file and an
        // imported project built otherwise than the block builds a .pro. The settings' word is the compiler of a project that
        // names none where it can be, not a rule over every project: one that does not build for the target, or does not
        // take the file, leaves the file to its own compiler (the block's choose).
        String^ WordFor(String^ src)
        {
            String^ word = project->ToolchainFor(src);
            if (ToolWords::ToolOfWord(word) != nullptr) return word;
            String^ named = ToolWords::ToolOfWord(settings->DefaultCompiler);
            ToolEntry^ e = named == nullptr ? nullptr : ToolIds::EntryOf(named);
            if (e == nullptr || target == nullptr || !e->ServesTarget(target->Arch)) return word;
            String^ own = TargetInfo::CompilerFor(AsCpp(src) ? Str(".cpp") : Path::GetExtension(src), settings);
            String^ lang = own == nullptr ? String::Empty : ToolWords::LanguageOfTool(own);
            if (lang->Length > 0 && e->CompilesLanguage(lang)) return settings->DefaultCompiler;
            // c90 there, where a C++ file binds the project to cpp11: it gives way to it, as c90 named does (said once)
            if (String::Equals(named, ToolIds::CompilerC90) && String::Equals(own, ToolIds::CompilerCpp11) && project->CppFile() != nullptr) return settings->DefaultCompiler;
            return word;
        }

        // whether a .c file is compiled as C++ (-xc++): Treat .c as .cpp, a C++ file in the project, or cpp11 named
        // (GrideProject::TakesCAsCpp) - and cpp11 named by the settings where the project names no compiler, as the block's
        // asCpp; not in a CCS project, which is compiled as CCS compiles it. c90 named by the settings keeps a .c C under
        // Treat .c as .cpp, as a group naming it does, where no C++ file binds the project.
        bool AsCpp(String^ src)
        {
            bool own = project->TakesCAsCpp(src, settings->TreatCAsCpp);
            if (project->IsCcs || project->IsCcs3 || ToolWords::ToolOfWord(project->ToolchainFor(src)) != nullptr ||
                !String::Equals(Path::GetExtension(src), ".c", StringComparison::OrdinalIgnoreCase)) return own;
            String^ named = ToolWords::ToolOfWord(settings->DefaultCompiler);
            ToolEntry^ e = named == nullptr ? nullptr : ToolIds::EntryOf(named);
            if (e == nullptr || target == nullptr || !e->ServesTarget(target->Arch)) return own;
            if (String::Equals(named, ToolIds::CompilerCpp11)) return true;
            if (own && String::Equals(named, ToolIds::CompilerC90) && project->CppFile() == nullptr) return false;
            return own;
        }

        // Object file names for every source entry, in project order (stable across builds).
        Dictionary<String^, String^>^ StemMap()
        {
            Dictionary<String^, String^>^ map = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            HashSet<String^>^ used = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (String^ rel in project->SourceFiles)
            {
                String^ full = project->ResolvePath(rel);
                // a file of a group the .pro's "build" does not name is not built
                if (!TargetInfo::IsSource(Path::GetExtension(full), settings) || map->ContainsKey(full) || !project->IsBuilt(rel)) continue;
                map[full] = MakeStem(rel, used);
            }
            return map;
        }

        // a packing of 1, 2 or 4 for the C6747's c90 or cpp11: compile.dll's plan error, said once, nothing built
        // - and a "structAlignment" that is none of the values, refused as compile.dll refuses it (2026-12-31)
        bool PackingTaken(List<Unit^>^ units)
        {
            String^ unread = project->StructAlignmentProblem();
            if (unread != nullptr) { AddMessage("error", unread, nullptr, 0); return false; }
            for each (Unit^ u in units)
            {
                if (PackingFlag(u->CompilerId == nullptr ? nullptr : settings->GetTool(u->CompilerId))->Length == 0) continue;
                String^ why = GrideProject::StructAlignmentRefusal(project->StructAlignmentFor(config), target->Kind);
                if (why == nullptr) return true;
                AddMessage("error", why, nullptr, 0);
                return false;
            }
            return true;
        }

        // the build's compile steps in project order (single: the one file of Compile File, which a
        // Shalimar file takes alone); nullptr with the refusal when the project's toolchain word names a
        // compiler that does not take a file
        List<Unit^>^ Units(Dictionary<String^, String^>^ stems, String^ single, String^% refusal, String^% refusedFile)
        {
            refusal = nullptr; refusedFile = nullptr;
            List<String^>^ files = gcnew List<String^>();
            if (single != nullptr) files->Add(single);
            else
                for each (String^ rel in project->SourceFiles)
                {
                    String^ src = project->ResolvePath(rel);
                    if (stems->ContainsKey(src) && !files->Contains(src)) files->Add(src);
                }
            Dictionary<String^, String^>^ compilers = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            int shalimarFiles = 0;
            bool boundSaid = false;
            for each (String^ src in files)
            {
                String^ ext = Path::GetExtension(src);
                if (AsCpp(src)) ext = ".cpp";      // Treat .c as .cpp, or cpp11 selected: the C++ compiler's
                String^ why;
                String^ compilerId = TargetInfo::CompilerFor(ext, settings, WordFor(src), why);
                // a compiler of C alone named in a project a C++ file binds to cpp11 gives way to it, said once (compile 1.21,
                // the user's rule: "if only one .cpp file exist in a project, you find yourself bound to use cpp11")
                String^ named = ToolWords::ToolOfWord(WordFor(src));
                String^ cppFile = compilerId == nullptr && why->Length > 0 && String::Equals(named, ToolIds::CompilerC90) ? project->CppFile() : nullptr;
                if (cppFile != nullptr && String::Equals(TargetInfo::CompilerFor(ext, settings), ToolIds::CompilerCpp11))
                {
                    compilerId = ToolIds::CompilerCpp11;
                    String^ text = "c90 is selected, but " + Path::GetFileName(cppFile) + " is C++, so the whole project is compiled by cpp11, its .c files as C++";
                    if (!boundSaid) Out(dry ? String::Format("{0,-13} {1}", "note", text) : "note: " + text);
                    boundSaid = true;
                }
                if (compilerId == nullptr && why->Length > 0) { refusal = why; refusedFile = src; return nullptr; }   // the refusal
                if (compilerId == nullptr && !TargetInfo::IsAssemblySource(ext)) continue;
                if (config->Excludes(src)) continue;                 // excluded in this configuration (a CCS project's sourceEntries)
                if (compilerId != nullptr && target->Emulated && String::Equals(ToolIds::RoleOfCompiler(compilerId), "hostCompiler"))
                {
                    // White's whyNotRun: the machine's own compiler builds for the machine it is on
                    refusal = String::Format("{0} has no {1} target - it is c90's, cpp11's and shalimar's", ToolWords::WordOfTool(compilerId) == "msvc" ? Str("cl") : ToolWords::WordOfTool(compilerId), target->Arch);
                    refusedFile = src;
                    return nullptr;
                }
                compilers[src] = compilerId;
                if (String::Equals(compilerId, ToolIds::CompilerShalimar)) shalimarFiles++;
            }
            List<Unit^>^ units = gcnew List<Unit^>();
            Unit^ program = nullptr;
            for each (String^ src in files)
            {
                if (!compilers->ContainsKey(src)) continue;
                String^ compilerId = compilers[src];
                Unit^ u = gcnew Unit();
                u->CompilerId = compilerId;
                if (shalimarFiles > 1 && String::Equals(compilerId, ToolIds::CompilerShalimar))
                {
                    if (program != nullptr) { program->Sources->Add(src); continue; }
                    program = u;
                    u->Stem = ProgramStem(stems, compilers);
                }
                else u->Stem = stems[src];
                u->Sources->Add(src);
                bool writesObject = compilerId != nullptr && WritesObject(settings->GetTool(compilerId));
                u->AsmFile = compilerId == nullptr ? src : Path::Combine(objDir, String::Concat(u->Stem, writesObject ? Str(".asm") : target->AsmExt));
                // an assembly source of the project's own on the emulated target: the emulator runs the assembly in the
                // objects' folder, and a file written by hand is not there - a line that brings it in is, as the block
                // writes one (compile 1.7) and Black's planner does
                if (compilerId == nullptr && target->Emulated)
                {
                    try
                    {
                        String^ stub = Path::Combine(objDir, Path::GetFileName(src));
                        String^ text = String::Concat("; written by GRIDE for the emulator, which runs the assembly in this folder: the project's own source\r\n        .copy \"", Path::GetFullPath(src), "\"\r\n");
                        if (String::Compare(Path::GetFullPath(stub), Path::GetFullPath(src), true) != 0 &&
                            (!File::Exists(stub) || File::ReadAllText(stub) != text)) { Directory::CreateDirectory(objDir); File::WriteAllText(stub, text); }
                    }
                    catch (Exception^) { }
                }
                u->WritesObject = writesObject;
                u->ObjFile = Path::Combine(objDir, String::Concat(u->Stem, target->ObjExt));
                units->Add(u);
            }
            return units;
        }

        // a Shalimar program's name: the program's, kept apart from the other files' object names
        String^ ProgramStem(Dictionary<String^, String^>^ stems, Dictionary<String^, String^>^ compilers)
        {
            HashSet<String^>^ used = gcnew HashSet<String^>(StringComparer::OrdinalIgnoreCase);
            for each (KeyValuePair<String^, String^> kv in stems)
            {
                String^ c;
                if (!compilers->TryGetValue(kv.Key, c) || !String::Equals(c, ToolIds::CompilerShalimar)) used->Add(kv.Value);
            }
            return MakeStem(Path::GetFileNameWithoutExtension(exePath), used);
        }

        // the parts: the files one compiler takes go together, the compilers in the order they first appear
        static List<Unit^>^ InParts(List<Unit^>^ units)
        {
            List<String^>^ order = gcnew List<String^>();
            for each (Unit^ u in units)
            {
                String^ k = u->CompilerId == nullptr ? String::Empty : u->CompilerId;
                if (!order->Contains(k)) order->Add(k);
            }
            List<Unit^>^ r = gcnew List<Unit^>();
            for each (String^ k in order)
                for each (Unit^ u in units)
                    if (String::Equals(u->CompilerId == nullptr ? String::Empty : u->CompilerId, k)) r->Add(u);
            return r;
        }

        // one step decided as it was compiled and assembled one after another, before any tool runs - what it says
        // goes into it (Out and AddMessage while it is planned); stopAtAssembly: another machine's target, or the
        // C6747 with emulateOnly - the assembly is what the build makes
        CompileStep^ PlanUnit(Unit^ u, bool force, DateTime newestHeader, bool stopAtAssembly)
        {
            CompileStep^ step = gcnew CompileStep();
            planning = step;
            try { step->Planned = Plan(step, u, force, newestHeader, stopAtAssembly); }
            finally { planning = nullptr; }
            for each (String^ s in u->Sources) if (File::Exists(s)) step->Size += (gcnew FileInfo(s))->Length;
            bool runs = false;
            for each (Object^ item in step->Items) if (dynamic_cast<ToolPass^>(item) != nullptr) runs = true;
            if (!runs) { step->Started = true; step->Done = true; }
            return step;
        }

        StepResult Plan(CompileStep^ step, Unit^ u, bool force, DateTime newestHeader, bool stopAtAssembly)
        {
            bool isAsm = u->CompilerId == nullptr;
            if (isAsm && stopAtAssembly) return StepResult::Skipped;      // assembly already: nothing here assembles it
            DateTime newestSource = DateTime::MinValue;
            for each (String^ s in u->Sources)
            {
                if (!File::Exists(s))
                {
                    AddMessage("error", String::Format("Source file not found: {0}", s), s, 0);
                    return StepResult::Failed;
                }
                if (TimeOf(s) > newestSource) newestSource = TimeOf(s);
            }
            String^ made = stopAtAssembly && !u->WritesObject ? u->AsmFile : u->ObjFile;
            DateTime madeTime = TimeOf(made);
            List<String^>^ names = gcnew List<String^>();
            for each (String^ s in u->Sources) names->Add(Path::GetFileName(s));
            step->What = String::Join(" ", names);
            if (!force && madeTime != DateTime::MinValue && madeTime >= newestSource && madeTime >= newestHeader)
            {
                // the tools it would have run, for its "up to date" line - asked of the settings, nothing said
                if (!isAsm) step->Tools->Add(ToolName(settings->GetTool(u->CompilerId)));
                if (isAsm || !(u->WritesObject || stopAtAssembly))
                    step->Tools->Add(ToolName(QuietAssembler(!isAsm && IsDebugConfig(config->Name) && target->CodeView && !OwnCodeView(settings->GetTool(u->CompilerId)))));
                return StepResult::UpToDate;
            }

            // a Debug build of compiled code on a target carrying CodeView (White's debugsWithCodeView) through clang -
            // not for a compiler writing its own CodeView, which GRIDE's masm carries
            bool codeView = !isAsm && IsDebugConfig(config->Name) && target->CodeView && !OwnCodeView(settings->GetTool(u->CompilerId)) && !NoClang();
            if (!isAsm)
            {
                ToolDefinition^ compiler = RequireTool(u->CompilerId);
                if (compiler == nullptr) return StepResult::Failed;
                // the "$ group (compiler)" line as each part starts; the project is GRIDE 2.0's one group
                String^ word = ToolWords::WordOfTool(u->CompilerId);
                String^ part = String::Format("{0} ({1})", project->Name, String::Equals(word, ToolWords::Auto) ? ToolName(compiler) : word);
                if (u->WritesObject) part = String::Format("{0} ({1})", project->Name, FileToolName(compiler));     // the compiler's own name (cl)
                if (!String::Equals(part, lastPart)) { Detail(String::Concat("$ ", part)); lastPart = part; }
                if (dry) Out(String::Join(" ", names));             // a build's line names the file already
                String^ first = u->Sources[0];
                StringBuilder^ quoted = gcnew StringBuilder();
                for each (String^ s in u->Sources) quoted->Append(PathUtil::Quote(s))->Append(L' ');
                Dictionary<String^, String^>^ v = Vars(compiler);
                v["in"] = first;
                v["out"] = u->AsmFile;
                v["Source"] = first; v["Sources"] = quoted->ToString()->Trim(); v["SourceDir"] = Path::GetDirectoryName(first);
                v["AsmFile"] = u->AsmFile; v["ObjFile"] = u->ObjFile; v["Name"] = u->Stem;
                v["AsmSyntaxFlag"] = AsmSyntaxFlag(compiler, codeView);
                bool cAsCpp = AsCpp(first);
                v["LangFlags"] = LanguageFlagsFor(compiler, cAsCpp ? Path::ChangeExtension(first, ".cpp") : first);
                // cpp11 goes by the name unless told: -xc++ with its configuration flags
                if (cAsCpp && String::Equals(compiler->Id, ToolIds::CompilerCpp11) && v->ContainsKey("ConfigFlags")) v["ConfigFlags"] = String::Concat(v["ConfigFlags"], " -xc++")->Trim();
                // the project's struct member alignment: -Zp<n> to c90 and cpp11 after their configuration flags, where not 8
                String^ packing = PackingFlag(compiler);
                if (packing->Length > 0)
                    for each (String^ k in gcnew array<String^>{ "ConfigFlags", "configflags" })
                        if (v->ContainsKey(k)) v[k] = String::Concat(v[k], " ", packing)->Trim();
                if (IsHostCompiler(compiler))
                {
                    // a Visual Studio project's own settings go to cl after the configuration's flags (/W4 /permissive- /EHsc /MT ...)
                    String^ own = ProjectToolFlags(compiler);
                    String^ flags = String::Concat(config->Flags, " ", own)->Trim();
                    v["CompileFlags"] = flags; v["flags"] = flags;
                }
                ToolPass^ compile = Pass(compiler, v, CompileEnvironment(compiler, codeView));
                compile->Removed = u->WritesObject ? gcnew array<String^>{ u->AsmFile, u->ObjFile } : gcnew array<String^>{ u->AsmFile };
                compile->Writes = u->WritesObject ? u->ObjFile : u->AsmFile;
                compile->Step = "compile";
                step->Items->Add(compile);
                step->SharedPdb = u->WritesObject && WritesSharedPdb(compile->Args);
                // the compiler writes the object itself: nothing is assembled after it
                if (u->WritesObject || stopAtAssembly) return StepResult::Built;
            }
            else if (dry) Out(String::Join(" ", names));

            // hand-written assembly is the target assembler's own spelling: the CodeView path is the compilers'
            ToolDefinition^ assembler = AssemblerFor(codeView);
            if (assembler == nullptr) return StepResult::Failed;
            Dictionary<String^, String^>^ va = Vars(assembler);
            va["in"] = u->AsmFile;
            va["out"] = u->ObjFile;
            va["AsmFile"] = u->AsmFile; va["ObjFile"] = u->ObjFile; va["Name"] = u->Stem;
            ToolPass^ assemble = Pass(assembler, va, ToolEnvironment(assembler));
            // compact instructions off is the assembler's to honour (cpp11 -S only passes the word to an asm6x it runs)
            if (target->Emulated && ConfigFlags(settings->GetTool(ToolIds::CompilerCpp11))->Contains("--no_compress")) assemble->Args = String::Concat(assemble->Args, " --no_compress");
            assemble->Removed = gcnew array<String^>{ u->ObjFile };
            assemble->Writes = u->ObjFile;
            assemble->Step = "assemble";
            if (target->Emulated) assemble->Refused = String::Format("{0} refused the assembly - the emulator would run it, but it is not a TI program", ToolName(assembler));
            step->Items->Add(assemble);
            return StepResult::Built;
        }

        // cl puts a /Zi build's debug information into one PDB for every file (toolchain.json's /Fd), which two cl's
        // at once cannot write unless /FS says so
        static bool WritesSharedPdb(String^ args)
        {
            return Regex::IsMatch(args, R"RX((^|\s)[/-]Z[iI](\s|$))RX") && !Regex::IsMatch(args, R"RX((^|\s)[/-]FS(\s|$))RX");
        }

        // a step said and run as one tool after another said and ran it: its lines and messages in their place, each
        // tool run here (live) or its kept lines read back as they came, and what the tool made checked
        // (1.10.50) Its tools' lines are read once each has ended, and the file is one line on the screen with its errors
        // and warnings under it - "1> account.c    c90 -> masm - 0 errors"; all the rest goes to the kept log under it.
        StepResult Walk(CompileStep^ step, bool live)
        {
            bool runs = false;
            for each (Object^ o in step->Items) if (dynamic_cast<ToolPass^>(o) != nullptr) runs = true;
            if (runs) Open(step->What, step->Lane);
            for each (Object^ o in step->Items)
            {
                ToolPass^ p = dynamic_cast<ToolPass^>(o);
                if (p == nullptr)
                {
                    BuildMessage^ m = dynamic_cast<BuildMessage^>(o);
                    DetailLine^ d = dynamic_cast<DetailLine^>(o);
                    if (m != nullptr) Tell(m);
                    else if (d != nullptr) Detail(d->Text);
                    else Out(safe_cast<String^>(o));
                    continue;
                }
                int before = BeginPass(p);
                if (live) RunPass(p, gcnew Action<String^>(gcnew LineKeeper(p->Lines), &LineKeeper::Keep));
                if (!dry) ReadLines(p->Tool, p->Code, LineKeeper::Kept(p->Lines));
                EndPass(p, before);
                if (p->Code == ToolRunner::ExitCancelled) { Drop(); return StepResult::Cancelled; }
                if (p->Code != 0)
                {
                    failedStep = p->Step;
                    Release();
                    if (p->Refused != nullptr) Out(p->Refused);
                    return StepResult::Failed;
                }
                if (!p->Made)
                {
                    ItemError(String::Format("{0} did not produce '{1}'.", p->Tool->DisplayName, p->Writes), p->Source);
                    failedStep = p->Step;
                    Release();
                    return StepResult::Failed;
                }
            }
            Release();
            if (step->Planned == StepResult::UpToDate && !dry) UpToDateLine(step->What, step->Tools);
            return step->Planned;
        }

        void RunPass(ToolPass^ p, Action<String^>^ onLine)
        {
            if (dry) { p->Code = 0; p->Made = true; return; }        // a dry run: the command was said, nothing runs
            for each (String^ f in p->Removed) TryDelete(f);
            p->Code = ToolRunner::Run(p->Exe, p->Args, projectDir, onLine, token, p->Tool, p->Env);
            if (p->Code != 0) TryDelete(p->Writes);
            else p->Made = File::Exists(p->Writes);
        }

        // a tool's lines as it writes them, kept for the step's reading back
        ref class LineKeeper
        {
        public:
            LineKeeper(List<String^>^ lines) { this->lines = lines; }
            void Keep(String^ line)
            {
                System::Threading::Monitor::Enter(lines);
                try { lines->Add(line); }
                finally { System::Threading::Monitor::Exit(lines); }
            }
            static array<String^>^ Kept(List<String^>^ lines)
            {
                System::Threading::Monitor::Enter(lines);
                try { return lines->ToArray(); }
                finally { System::Threading::Monitor::Exit(lines); }
            }
        private:
            List<String^>^ lines;
        };

        ref class StepWorker
        {
        public:
            StepWorker(BuildEngine^ engine, CompileStep^ step) { this->engine = engine; this->step = step; }

            void Run()
            {
                ToolPass^ running = nullptr;
                try
                {
                    for each (Object^ item in step->Items)
                    {
                        running = dynamic_cast<ToolPass^>(item);
                        if (running == nullptr) continue;
                        engine->RunPass(running, gcnew Action<String^>(gcnew LineKeeper(running->Lines), &LineKeeper::Keep));
                        if (!running->Made) break;
                    }
                }
                catch (Exception^ ex)
                {
                    if (running != nullptr)
                    {
                        running->Lines->Add(String::Concat("error: ", ex->Message));
                        running->Code = ToolRunner::ExitStartFailed;
                    }
                }
                finally
                {
                    step->Done = true;
                    engine->stepDone->Set();
                }
            }

        private:
            BuildEngine^ engine;
            CompileStep^ step;
        };

        // how many compile steps run at once (Tools > Options > General): 0 is one per processor
        int Jobs()
        {
            int n = settings->BuildJobs;
            return n > 0 ? n : Math::Max(1, System::Environment::ProcessorCount);
        }

        static int LargerFirst(CompileStep^ a, CompileStep^ b) { return b->Size.CompareTo(a->Size); }

        // The steps Jobs() at a time: one at a time on this thread, each tool's lines as it writes them; else on
        // workers, the largest first, each read back in the project's order once it and those before it are done -
        // so the Output pane, the Error List and the first error are what one step after another gave. A step that
        // fails stops none of the others, as it stopped none before; Cancel stops every tool running (the token is
        // theirs too) and starts no more, and the build ends at the first step it stopped. False then.
        bool RunSteps(List<CompileStep^>^ steps)
        {
            int jobs = Jobs();
            if (jobs == 1)
            {
                for each (CompileStep^ s in steps)
                {
                    if (token.IsCancellationRequested) return false;
                    if (!s->Done) s->Lane = 1;          // one worker: every line "1> "
                    s->Result = Walk(s, true);
                    if (s->Result == StepResult::Cancelled) return false;
                }
                return true;
            }
            List<CompileStep^>^ order = gcnew List<CompileStep^>(steps);
            order->Sort(gcnew Comparison<CompileStep^>(&BuildEngine::LargerFirst));
            int read = 0;
            bool cancelled = false;
            for (;;)
            {
                int running = 0;
                bool pdbTaken = false;
                for each (CompileStep^ s in steps)
                    if (s->Started && !s->Done) { running++; if (s->SharedPdb) pdbTaken = true; }
                while (!cancelled && read < steps->Count && steps[read]->Done)
                {
                    CompileStep^ s = steps[read++];
                    s->Result = Walk(s, false);
                    if (s->Result == StepResult::Cancelled) cancelled = true;
                }
                if (cancelled || token.IsCancellationRequested)
                {
                    if (running == 0) return false;
                }
                else
                {
                    if (read == steps->Count) return true;
                    for each (CompileStep^ s in order)
                    {
                        if (running >= jobs) break;
                        if (s->Started || (s->SharedPdb && pdbTaken)) continue;
                        s->Started = true;
                        if (s->SharedPdb) pdbTaken = true;
                        // the lowest worker's number not in use: its lines begin "N> " (compile 1.22's lanes)
                        int lane = 1;
                        for (bool taken = true; taken; )
                        {
                            taken = false;
                            for each (CompileStep^ o in steps) if (o != s && o->Started && !o->Done && o->Lane == lane) taken = true;
                            if (taken) lane++;
                        }
                        s->Lane = lane;
                        System::Threading::Thread^ t = gcnew System::Threading::Thread(
                            gcnew System::Threading::ThreadStart(gcnew StepWorker(this, s), &StepWorker::Run));
                        t->IsBackground = true;
                        t->Name = "GRIDE compile";
                        t->Start();
                        running++;
                    }
                }
                stepDone->WaitOne(100);
            }
        }

        // Ctrl+F7: compile + assemble just one file (no link).
        bool DoCompileFile()
        {
            if (String::IsNullOrEmpty(SingleFile))
            {
                AddMessage("error", "No file selected to compile.", nullptr, 0);
                return false;
            }
            Dictionary<String^, String^>^ stems = StemMap();
            String^ full = Path::GetFullPath(SingleFile);
            if (!stems->ContainsKey(full))
            {
                AddMessage("error", String::Format("{0} is not a source file of this project.", Path::GetFileName(SingleFile)), SingleFile, 0);
                return false;
            }
            String^ why = dry ? nullptr : Unwritable(objDir);
            if (why != nullptr) { AddMessage("error", why, nullptr, 0); return false; }
            String^ refusal;
            String^ refused;
            List<Unit^>^ units = Units(stems, full, refusal, refused);
            if (units == nullptr) { AddMessage("error", refusal, refused, 0); return false; }
            if (!PackingTaken(units)) return false;
            if (units->Count == 0) return false;
            bool stopAtAssembly = target->CrossOnly || (target->Emulated && project->EmulateOnly);
            CompileStep^ one = PlanUnit(units[0], true, DateTime::MinValue, stopAtAssembly);
            if (!one->Done) one->Lane = 1;
            StepResult r = Walk(one, true);
            if (r == StepResult::Skipped) Out(String::Format("{0} is assembly already - nothing here assembles it", Path::GetFileName(full)));
            return r == StepResult::Built || r == StepResult::Skipped;
        }

        bool DoBuild(bool rebuild)
        {
            // a build whose program could not be written where it would go is refused, before anything runs
            for each (String^ dir in gcnew array<String^>{ outDir, objDir })
            {
                String^ why = dry ? nullptr : Unwritable(dir);       // the probe makes the folder: not in a dry run
                if (why != nullptr) { AddMessage("error", why, nullptr, 0); return false; }
            }

            // Full rebuild when compile settings changed since last time (and for the vendor's tools).
            String^ stampPath = Path::Combine(objDir, StampFileName);
            String^ stamp = BuildStamp();
            String^ oldStamp = File::Exists(stampPath) ? File::ReadAllText(stampPath) : String::Empty;
            bool forceAll = dry || rebuild || native || !String::Equals(stamp, oldStamp);
            if (forceAll && !dry && !rebuild && !native && oldStamp->Length > 0) Out("Build settings changed - rebuilding all files.");

            // Any change to a project header rebuilds every source file.
            // (Headers found only through include paths are not tracked - use Rebuild.)
            DateTime newestHeader;
            List<String^>^ cmdFiles = gcnew List<String^>();
            ScanProjectFiles(newestHeader, cmdFiles);
            String^ unlisted = UnlistedSources();       // compile 1.21: a source no group takes, said once
            if (unlisted->Length > 0) AddMessage("warning", unlisted, nullptr, 0);

            String^ refusal;
            String^ refused;
            List<Unit^>^ units = Units(StemMap(), nullptr, refusal, refused);
            if (units == nullptr) { AddMessage("error", refusal, refused, 0); return false; }
            if (!PackingTaken(units)) return false;
            if (units->Count == 0)
            {
                AddMessage("error", "The project has no source files to build.", nullptr, 0);
                return false;
            }

            bool emulateOnly = target->Emulated && project->EmulateOnly && !library;     // a library is archived from its objects
            bool stopAtAssembly = target->CrossOnly || emulateOnly;
            bool anyFailed = false;
            bool anyBuilt = false;
            bool shalimarProgram = false;
            int compiledCount = 0;
            lastPart = nullptr;
            // every step decided here, in the project's order, before any tool runs; RunSteps runs them Jobs() at a time
            List<CompileStep^>^ steps = gcnew List<CompileStep^>();
            for each (Unit^ u in InParts(units))
            {
                if (token.IsCancellationRequested) return false;
                if (String::Equals(u->CompilerId, ToolIds::CompilerShalimar)) shalimarProgram = true;
                steps->Add(PlanUnit(u, forceAll, newestHeader, stopAtAssembly));
            }
            if (!RunSteps(steps)) return false;
            for each (CompileStep^ s in steps)
            {
                if (s->Result == StepResult::Failed) anyFailed = true;
                if (s->Result == StepResult::Built) { anyBuilt = true; compiledCount++; }
            }

            if (anyFailed || errors > 0)
            {
                // the link a failed compile kept from running: "not run       c-bank.exe   link" (the kept log has the words)
                Detail("Link skipped because of earlier errors.");
                if (!dry && !stopAtAssembly)
                {
                    bool clObjects = false;
                    for each (Unit^ u in units) if (u->WritesObject) clObjects = true;
                    List<String^>^ tool = gcnew List<String^>();
                    tool->Add(ToolName(QuietLinker(clObjects)));
                    Out(String::Concat(Padded("not run", 14), Brief(Path::GetFileName(exePath), tool)));
                }
                return false;
            }
            if (!dry) File::WriteAllText(stampPath, stamp);
            if (compiledCount == 0) Detail("All source files are up to date.");

            if (target->CrossOnly)
            {
                // another machine's target only reaches assembly here (White's whyNotRun)
                Out(TargetInfo::WhyNotRun(target->Kind));
                Out(String::Format("[assembly written to {0} - nothing here assembles or links it]", project->RelativePath(objDir)));
                return true;
            }
            if (emulateOnly)
            {
                Out(String::Format("[no {0}: the project says emulateOnly - Run is Emulate on {1}]", target->ExeExt, RoleName("emulator")));
                return true;
            }

            // A Shalimar program that calls C or C++ has a bridge for each function, written beside its assembly: the
            // block's plan assembles and links them with the C and C++, and this planner has no step for them
            for each (Unit^ u in units)
                if (String::Equals(u->CompilerId, ToolIds::CompilerShalimar) && NamesBridges(u->AsmFile))
                {
                    AddMessage("error", String::Concat(Path::GetFileName(u->Sources[0]), " calls C or C++ functions (uses <...> = name(...)): such a program is built ",
                                                       "from a project, by compile.dll's plan - Grey's own planner, which builds this, does not link them"), u->Sources[0], 0);
                    return false;
                }

            List<String^>^ objs = gcnew List<String^>();
            bool clObjects = false, otherObjects = false, ownObjects = false;
            for each (Unit^ u in units)
            {
                objs->Add(u->ObjFile);
                if (u->WritesObject) clObjects = true; else otherObjects = true;
                if (u->CompilerId != nullptr && OwnCodeView(settings->GetTool(u->CompilerId))) ownObjects = true;
            }
            if (library) return Archive(objs, forceAll || anyBuilt);
            // a Debug build whose CodeView clang carried links with Microsoft's link.exe /DEBUG (the PDB); so do cl's
            // objects in either configuration (they are Microsoft's, with its CRT). One whose compilers all wrote
            // their own CodeView links with the target's linker, GRIDE's link, given /DEBUG for the PDB
            bool clangCodeView = IsDebugConfig(config->Name) && target->CodeView && NeedsClang() && !NoClang();
            ToolDefinition^ linker = clObjects && target->Host ? ClLinker() : LinkerFor(clangCodeView);
            if (linker == nullptr) return false;
            ownPdb = ownObjects && !clangCodeView && linker == settings->GetTool(target->LinkerId);
            noCrtList = clObjects && !otherObjects && target->Host && linker != settings->GetTool(target->LinkerId);
            if (noCrtList) Out(String::Format("[cl's objects name their own C runtime - {0} takes it from them, no CRT list is added]", FileToolName(linker)));
            else if (target->Host && !ChooseCrt(clObjects)) return false;
            return target->Emulated ? TiLink(linker, objs, cmdFiles, shalimarProgram, forceAll || anyBuilt)
                                    : HostLink(linker, objs, shalimarProgram, forceAll || anyBuilt);
        }

        // shalimar -S begins a program's assembly with a line "; bridge <file>" for each C or C++ function it calls
        static bool NamesBridges(String^ assembly)
        {
            String^ first = nullptr;
            try
            {
                if (assembly == nullptr || !File::Exists(assembly)) return false;
                System::IO::StreamReader^ reader = gcnew System::IO::StreamReader(assembly);
                try { first = reader->ReadLine(); }
                finally { delete reader; }
            }
            catch (Exception^) { }
            return first != nullptr && first->StartsWith("; bridge ", StringComparison::Ordinal);
        }

        // ---------------------------------------------------------------- cl (R12)
        // a compile template naming $(ObjFile) has the compiler write the object (cl): nothing is assembled after it
        static bool WritesObject(ToolDefinition^ t)
        {
            return t != nullptr && t->Arguments->IndexOf("$(ObjFile)", StringComparison::OrdinalIgnoreCase) >= 0;
        }

        // the machine's own compiler (the role hostCompiler: cl)
        static bool IsHostCompiler(ToolDefinition^ t)
        {
            ToolEntry^ e = t == nullptr ? nullptr : ToolchainFile::Current->Tool(t->Definition);
            return e != nullptr && String::Equals(e->Role, "hostCompiler");
        }

        // the compiler's language switch for the file (languageFlags: cl's /TC, /TP /EHsc /std:c++14)
        static String^ LanguageFlagsFor(ToolDefinition^ t, String^ source)
        {
            ToolEntry^ e = t == nullptr ? nullptr : ToolchainFile::Current->Tool(t->Definition);
            if (e == nullptr || e->LanguageFlags->Count == 0) return String::Empty;
            String^ lang = String::Equals(Path::GetExtension(source), ".c", StringComparison::OrdinalIgnoreCase) ? Str("C") : Str("C++");
            String^ f;
            return e->LanguageFlags->TryGetValue(lang, f) ? f : String::Empty;
        }

        // a Visual Studio project's own cl settings (its configuration's ClCompile values) as the switches cl's
        // projectSettings name, in the table's order, then the file's additional options; named once a build,
        // with the settings the table does not name. Empty for any other project.
        String^ ProjectToolFlags(ToolDefinition^ compiler)
        {
            VsProjectConfig^ c = config->VsConfig;
            ToolEntry^ e = ToolchainFile::Current->Tool(compiler->Definition);
            if (c == nullptr || e == nullptr) return String::Empty;
            List<String^>^ flags = gcnew List<String^>();
            for each (String^ setting in e->ProjectSettingOrder)
            {
                String^ value;
                if (!c->ClSettings->TryGetValue(setting, value)) continue;
                String^ f = e->ProjectSettingFlag(setting, value);
                if (!String::IsNullOrWhiteSpace(f)) flags->Add(f->Trim());
            }
            List<String^>^ unmapped = gcnew List<String^>();
            for each (KeyValuePair<String^, String^> kv in c->ClSettings)
                if (e->ProjectSettingFlag(kv.Key, kv.Value) == nullptr) unmapped->Add(String::Concat(kv.Key, " ", kv.Value));
            if (c->AdditionalOptions->Length > 0) flags->Add(c->AdditionalOptions);
            String^ own = String::Join(" ", flags);
            if (!clSettingsSaid && (own->Length > 0 || unmapped->Count > 0))
            {
                clSettingsSaid = true;
                if (own->Length > 0) Out(String::Format("[the project's own settings give cl: {0}]", own));
                if (unmapped->Count > 0) Out(String::Format("[not given to cl - toolchain.json's projectSettings names no switch for: {0}]", String::Join("; ", unmapped)));
            }
            return own;
        }

        // takes the installation's header directories (its include and lib, named or found) out of a host
        // compiler's list, and says so once
        void KeepInstallHeadersFrom(List<String^>^ inc)
        {
            List<String^>^ installDirs = gcnew List<String^>();
            for each (String^ role in gcnew array<String^>{ "cCompiler", "cppCompiler" })
                for each (String^ d in IdeSettingsPaths::InstallIncludeDirs(ToolchainFile::Current->ToolByRole(role))) installDirs->Add(d);
            List<String^>^ kept = gcnew List<String^>();
            for (int i = inc->Count - 1; i >= 0; i--)
            {
                String^ full;
                try { full = PathUtil::Resolve(projectDir, inc[i]); } catch (Exception^) { continue; }
                bool theirs = false;
                for each (String^ d in installDirs) if (PathUtil::SamePath(full, d)) theirs = true;
                if (!theirs) continue;
                if (!kept->Contains(full)) kept->Insert(0, full);
                inc->RemoveAt(i);
            }
            if (kept->Count == 0 || installHeadersSaid) return;
            installHeadersSaid = true;
            Out(String::Format("[{0} {1} not given to cl: the installation's headers would stand in front of Visual Studio's]", String::Join(" and ", kept), kept->Count == 1 ? Str("is") : Str("are")));
        }

        // the linker of cl's objects: Microsoft's link.exe (the Debug linker's entry, else the native one), else
        // - with a warning - the target's own
        ToolDefinition^ ClLinker()
        {
            ToolDefinition^ d = Usable(target->DebugLinkerId);
            if (d != nullptr) return d;
            d = Usable(target->NativeLinkerId);
            if (d != nullptr) return d;
            AddMessage("warning", String::Format("Microsoft's link.exe not found - cl's objects are linked with {0}", ToolName(settings->GetTool(target->LinkerId))), nullptr, 0);
            return RequireTool(target->LinkerId);
        }

        // the name of the tool the target's roles give a role (the file's name for it)
        String^ RoleName(String^ role)
        {
            ToolEntry^ e = target->Entry == nullptr ? nullptr : ToolchainFile::Current->Tool(target->Entry->ToolIdFor(role));
            return e == nullptr ? role : e->Name;
        }

        // ---------------------------------------------------------------- link
        // the project's libraries: a bare name (kernel32.lib) as it is, a path resolved; on a target with a
        // runtime library (RTS6x) every name a project may give it - libc.a, rts6740*, rts6x.lib ... - is
        // the configuration's file, which is linked when the project names none (White's makeTiProgram)
        List<String^>^ ProjectLibraries(ToolDefinition^ linker, String^ runtime)
        {
            List<String^>^ libs = gcnew List<String^>();
            LibraryEntry^ rl = target->RuntimeLibrary;
            bool runtimeNamed = false;
            List<String^>^ named = gcnew List<String^>(project->Libraries);
            named->AddRange(config->LibrariesHere);
            int projectNamed = named->Count;                                     // the project's own, before the shared ones
            if (target->Host) named->AddRange(settings->SharedLibraries);      // the shared libraries, on every host link
            List<String^>^ own = nullptr;
            for (int i = 0; i < named->Count; i++)
            {
                String^ l = named[i];
                if (String::IsNullOrWhiteSpace(l)) continue;
                String^ lp = names->Expand(l->Trim());
                if (runtime != nullptr && rl != nullptr && (rl->IsAlias(lp) || IsTiRuntimeName(lp))) { lp = runtime; runtimeNamed = true; }
                else if (lp->IndexOf(L'\\') >= 0 || lp->IndexOf(L'/') >= 0 || File::Exists(Path::Combine(projectDir, lp)))
                    lp = PathUtil::Resolve(projectDir, lp);
                else if (i < projectNamed && l->IndexOf("$(") < 0 && lp->IndexOf(L':') < 0)
                {
                    // **A bare name of the project's not in its folder is GRIDE's, from its own library folders**
                    // (compile 1.21, the user's report of 2026-12-23: "In 1.10.45, I'd to give the project the
                    // complete/absolute library path of GRIDE/lib"): by its full path, from the folders toolchain.json
                    // names for the target's libraries (of the C runtime in force on Windows). Found nowhere, the name
                    // goes to the linker as before - its own search path may hold it (kernel32.lib through LIB) - and
                    // where it was looked for is said.
                    if (own == nullptr) own = OwnLibraryDirs();
                    String^ there = nullptr;
                    for each (String^ d in own) if (File::Exists(Path::Combine(d, lp))) { there = Path::Combine(d, lp); break; }
                    if (there != nullptr) Out(String::Format("[{0} is GRIDE's, from {1} - it is not in the project's folder]", lp, Path::GetDirectoryName(there)));
                    else Out(String::Format("[{0} is not in the project's folder ({1}) or in GRIDE's library folders for {2} ({3}) - {4} looks for it on its own search path]",
                                            lp, projectDir, target->Arch, own->Count == 0 ? "none" : String::Join("; ", own), linker->DisplayName));
                    if (there != nullptr) lp = there;
                }
                if (!libs->Contains(lp)) libs->Add(lp);
            }
            // a library among the files the project builds (compile 1.21), after its own named ones
            for each (String^ l in LibraryFiles()) if (!libs->Contains(l)) libs->Add(l);
            // added once: here, or through the linker's own {runtime}
            bool argsUseRuntime = linker->Arguments->IndexOf("{runtime}", StringComparison::OrdinalIgnoreCase) >= 0 ||
                                  linker->Arguments->IndexOf("$(Runtime)", StringComparison::OrdinalIgnoreCase) >= 0;
            if (runtime != nullptr && !runtimeNamed && !argsUseRuntime) libs->Add(runtime);
            return libs;
        }

        // GRIDE's own library folders of the target, in toolchain.json's order: on Windows those of the C runtime in force
        // and of none (compile 1.21)
        List<String^>^ OwnLibraryDirs()
        {
            List<String^>^ dirs = gcnew List<String^>();
            for each (LibraryEntry^ l in ToolchainFile::Current->Libraries)
            {
                if (!String::Equals(l->Target, target->Arch, StringComparison::OrdinalIgnoreCase) || String::IsNullOrEmpty(l->Directory)) continue;
                if (!String::IsNullOrEmpty(crtChosen) && !String::IsNullOrEmpty(l->Crt) && !String::Equals(l->Crt, crtChosen, StringComparison::OrdinalIgnoreCase)) continue;
                String^ dir = IdeSettingsPaths::FindLibraryDir(l);
                if (dir != nullptr && Path::IsPathRooted(dir) && !dirs->Contains(dir)) dirs->Add(dir);
            }
            return dirs;
        }

        // TI's names for the C runtime (toolchain.json's ccs.tiRuntime: libc.a, rts6740_elf_eh.lib, rts6740_elf.lib)
        static bool IsTiRuntimeName(String^ lib)
        {
            CcsEntry^ cd = ToolchainFile::Current->Ccs;
            String^ leaf = Path::GetFileName(lib);
            for each (String^ n in gcnew array<String^>{ cd->RuntimeIndex, cd->RuntimeLibrary, cd->RuntimeFallback })
                if (!String::IsNullOrEmpty(n) && String::Equals(leaf, n, StringComparison::OrdinalIgnoreCase)) return true;
            return false;
        }

        // the link's inputs and whether it must run (it is up to date when nothing it reads changed)
        bool NeedLink(ToolDefinition^ linker, List<String^>^ objs, List<String^>^ libs, List<String^>^ cmdFiles, bool changed, String^% linkStamp)
        {
            String^ linkStampPath = Path::Combine(objDir, LinkStampFileName);
            linkStamp = LinkStamp(linker, libs, cmdFiles);
            String^ oldLinkStamp = File::Exists(linkStampPath) ? File::ReadAllText(linkStampPath) : String::Empty;
            DateTime exeTime = TimeOf(exePath);
            if (dry || changed || exeTime == DateTime::MinValue || !String::Equals(linkStamp, oldLinkStamp)) return true;
            for each (String^ o in objs) if (TimeOf(o) > exeTime) return true;
            for each (String^ l in libs) if (File::Exists(l) && TimeOf(l) > exeTime) return true;
            for each (String^ c in cmdFiles) if (TimeOf(c) > exeTime) return true;
            List<String^>^ tool = gcnew List<String^>();
            tool->Add(ToolName(linker));
            UpToDateLine(Path::GetFileName(exePath), tool);         // "c-bank.exe   link - up to date"
            return false;
        }

        bool RunLink(ToolDefinition^ linker, List<String^>^ objs, List<String^>^ libs, List<String^>^ cmdFiles, String^ linkStamp)
        {
            StringBuilder^ objList = gcnew StringBuilder();
            for each (String^ o in objs) objList->Append(PathUtil::Quote(o))->Append(L' ');
            StringBuilder^ libList = gcnew StringBuilder();
            for each (String^ l in libs) libList->Append(linker->LibrarySwitch)->Append(PathUtil::Quote(l))->Append(L' ');
            StringBuilder^ cmdList = gcnew StringBuilder();
            for each (String^ c in cmdFiles) cmdList->Append(PathUtil::Quote(c))->Append(L' ');

            String^ linkStampPath = Path::Combine(objDir, LinkStampFileName);
            if (!dry)
            {
                Directory::CreateDirectory(outDir);
                TryDelete(exePath);
                TryDelete(linkStampPath);
            }
            Dictionary<String^, String^>^ vl = Vars(linker);
            vl["out"] = exePath; vl["Output"] = exePath;
            vl["objs"] = objList->ToString()->Trim(); vl["Objects"] = vl["objs"];
            vl["libs"] = libList->ToString()->Trim(); vl["LibFlags"] = vl["libs"];
            vl["cmdfiles"] = cmdList->ToString()->Trim();
            vl["LinkerCmd"] = cmdFiles->Count > 0 ? cmdFiles[0] : String::Empty;
            vl["LibDirFlags"] = LibraryDirFlags(false);
            if (noCrtList) { vl["CrtLibs"] = String::Empty; vl["crtlibs"] = String::Empty; }
            if (tiRuntimeDir != nullptr) { vl["RuntimeDir"] = tiRuntimeDir; vl["runtimedir"] = tiRuntimeDir; }     // the link's -i "$(RuntimeDir)" is TI's lib then
            if (romModelForTi)
            {
                String^ more = (config->LinkFlags + " --rom_model")->Trim();
                vl["LinkFlags"] = more; vl["linkflags"] = more;
            }
            // the PDB of GRIDE's own link: /DEBUG, which it writes beside the program
            String^ flags = vl["LinkFlags"] == nullptr ? String::Empty : vl["LinkFlags"];
            if (ownPdb && flags->IndexOf("/DEBUG", StringComparison::OrdinalIgnoreCase) < 0)
            {
                String^ more = (flags + " /DEBUG")->Trim();
                vl["LinkFlags"] = more; vl["linkflags"] = more;
            }
            int lrc = RunItem(linker, vl, ToolEnvironment(linker), Path::GetFileName(exePath), exePath);
            if (lrc == ToolRunner::ExitCancelled) return false;
            if (lrc != 0) { failedStep = "link"; return false; }
            if (dry) { Out(String::Concat("would build   ", exePath)); return true; }
            if (!File::Exists(exePath))
            {
                AddMessage("error", String::Format("{0} did not produce '{1}'.", linker->DisplayName, exePath), nullptr, 0);
                failedStep = "link";
                return false;
            }
            File::WriteAllText(linkStampPath, linkStamp);
            return true;
        }

        // the configuration's library search paths that are on this machine, as the target's libraryDirFlag
        // spells them; one that is not is left out, and said when `say` (White's makeTiProgram)
        String^ LibraryDirFlags(bool say)
        {
            StringBuilder^ sb = gcnew StringBuilder();
            String^ flag = target->Entry == nullptr ? String::Empty : target->Entry->LibraryDirFlag;
            if (tiExtraDir != nullptr) sb->Append(flag)->Append(PathUtil::Quote(tiExtraDir))->Append(L' ');
            for each (String^ d in config->LibraryDirs)
            {
                String^ abs = PathUtil::Resolve(projectDir, names->Expand(d));
                if (!Directory::Exists(abs)) { if (say) Out(String::Format("[library search path not on this machine, left out: {0}]", d)); continue; }
                sb->Append(flag)->Append(PathUtil::Quote(abs))->Append(L' ');
            }
            return sb->ToString()->Trim();
        }

        // **A CCS library** (2026-12-17): its objects archived with ar6x (toolchain.json's "archiver", operation "archive":
        // -r "$(Output)" $(Objects)) into the configuration's .lib, written afresh; no link, no linker command file
        bool Archive(List<String^>^ objs, bool changed)
        {
            ToolDefinition^ ar = RequireTool(ToolIds::TmsArchiver);
            if (ar == nullptr) return false;
            // up to date only with the same objects: a source taken out of the project or out of the configuration (GRIDE's
            // changes) leaves the archive to be made again, without that source's object
            String^ stampPath = Path::Combine(objDir, LinkStampFileName);
            String^ stamp = String::Concat(LinkStamp(ar, gcnew List<String^>(), gcnew List<String^>()), "\narchived: ", String::Join("|", objs));
            String^ oldStamp = File::Exists(stampPath) ? File::ReadAllText(stampPath) : String::Empty;
            DateTime libTime = TimeOf(exePath);
            bool need = dry || changed || libTime == DateTime::MinValue || !String::Equals(stamp, oldStamp);
            if (!need) for each (String^ o in objs) if (TimeOf(o) > libTime) need = true;
            if (!need)
            {
                List<String^>^ tool = gcnew List<String^>();
                tool->Add(ToolName(ar));
                UpToDateLine(Path::GetFileName(exePath), tool);     // "fir.lib      ar6x - up to date"
                return true;
            }
            StringBuilder^ objList = gcnew StringBuilder();
            for each (String^ o in objs) objList->Append(PathUtil::Quote(o))->Append(L' ');
            if (!dry)
            {
                Directory::CreateDirectory(Path::GetDirectoryName(exePath));
                TryDelete(exePath);
                TryDelete(stampPath);
            }
            Dictionary<String^, String^>^ v = Vars(ar);
            v["out"] = exePath; v["Output"] = exePath;
            v["objs"] = objList->ToString()->Trim(); v["Objects"] = v["objs"];
            String^ name = ToolName(ar);
            Open(Path::GetFileName(exePath), 1);                     // "1> fir.lib      ar6x - 0 errors", the lines below under it
            Detail(String::Format("$ {0} {1} objects -o {2}", name, objs->Count, Path::GetFileName(exePath)));
            int rc = RunItem(ar, v, ToolEnvironment(ar), Path::GetFileName(exePath), exePath);
            if (rc == ToolRunner::ExitCancelled) return false;
            if (rc != 0)
            {
                failedStep = "archive";
                if (!token.IsCancellationRequested) Detail(String::Concat(name, " did not archive them - see its messages above"));
                return false;
            }
            if (dry) { Out(String::Concat("would build   ", exePath)); return true; }
            if (!File::Exists(exePath))
            {
                AddMessage("error", String::Format("{0} did not produce '{1}'.", ar->DisplayName, exePath), nullptr, 0);
                failedStep = "archive";
                return false;
            }
            File::WriteAllText(stampPath, stamp);
            Detail(String::Format("[archived {0} - a library: link it into a program, nothing runs it]", exePath));
            return true;
        }

        // the host link (White's linkRecipe): "$ linking with <linker>", then "[built <program>]"; a Shalimar
        // program takes the target's Shalimar runtime library first, the configuration's - the Debug one
        // carries the program's own session (R09: in White shalimar links it itself; here the objects are linked)
        bool HostLink(ToolDefinition^ linker, List<String^>^ objs, bool shalimarProgram, bool changed)
        {
            List<String^>^ libs = ProjectLibraries(linker, nullptr);
            if (shalimarProgram)
            {
                bool debug = IsDebugConfig(config->Name);
                // the Shalimar runtime built for the C runtime in force (lib\x86_64-windows\shmrt.lib over GRIDE's, msvc\shmrt.lib over Microsoft's)
                LibraryEntry^ shm = String::IsNullOrEmpty(crtChosen) ? ToolchainFile::Current->LibraryByKind(target->Arch, "shalimarRuntime")
                                                                     : ToolchainFile::Current->LibraryByKind(target->Arch, "shalimarRuntime", crtChosen);
                String^ found = IdeSettingsPaths::FindLibraryFile(shm, debug);
                if (found != nullptr)
                {
                    libs->Insert(0, found);
                    Out(String::Format("[{0} linked first: the Shalimar runtime]", Path::GetFileName(found)));
                }
                else if (shm != nullptr)
                    Out(String::Format("[{0} is not beside GRIDE ({1}) - the link may miss the Shalimar runtime]", shm->FileFor(debug), shm->Directory));
            }
            List<String^>^ none = gcnew List<String^>();
            String^ linkStamp;
            if (!NeedLink(linker, objs, libs, none, changed, linkStamp)) return true;
            LibraryDirFlags(true);
            Open(Path::GetFileName(exePath), 1);                     // "1> c-bank.exe   link - 0 errors", the lines below under it
            Detail(String::Concat("$ linking with ", ToolName(linker)));
            if (!RunLink(linker, objs, libs, none, linkStamp)) return false;
            if (!dry) Detail(String::Format("[built {0}]", exePath));
            return true;
        }

        // the C6747 program (White's makeTiProgram): lnk6x against RTS6x - the configuration's library for
        // every name the project gives it, and alone when it names none - the Shalimar runtime's library
        // before it for a Shalimar program (its assembly copied in and assembled here where no library is
        // packed), the project's linker command files, else GRIDE's own written into the object folder
        bool TiLink(ToolDefinition^ linker, List<String^>^ objs, List<String^>^ cmdFiles, bool shalimarProgram, bool changed)
        {
            bool debug = IsDebugConfig(config->Name);
            CcsEntry^ cd = ToolchainFile::Current->Ccs;
            // RTS6x unless TI's own compiler directory is named under Tools: then, or when RTS6x is
            // not here, TI's runtime from the compiler directory's lib (and the second library directory, White's
            // tilib), the exception-handling build where there is one (White's makeTiProgram)
            String^ rt = RuntimePath();
            bool tiNamed = TiCompiler::Named();
            bool rts6x = !tiNamed && rt != nullptr;
            tiRuntimeDir = nullptr; tiExtraDir = nullptr; romModelForTi = false;
            String^ made = String::Format("[{0} TI objects made] no {1}: ", objs->Count, target->ExeExt);
            LibraryEntry^ rl = target->RuntimeLibrary;
            if (!rts6x)
            {
                String^ tiDir = TiCompiler::Dir();
                if (tiDir == nullptr)
                {
                    AddMessage("error", String::Concat(made, String::Format("a {0} build links against {1} in {2} beside GRIDE, or TI's runtime when its compiler directory is named under Tools > Options > GRIDE Paths, and neither is here",
                                                                            target->Arch, rl == nullptr ? Str("its runtime") : rl->Name, rl == nullptr ? String::Empty : rl->Directory)), nullptr, 0);
                    return false;
                }
                tiRuntimeDir = TiCompiler::Lib();
                String^ extra = IdeSettingsPaths::TiLibDir;
                if (!String::IsNullOrWhiteSpace(extra))
                {
                    String^ x = System::Environment::ExpandEnvironmentVariables(extra->Trim()->Trim(L'"'));
                    if (Directory::Exists(x)) tiExtraDir = Path::GetFullPath(x);
                }
                bool eh = File::Exists(Path::Combine(tiRuntimeDir, cd->RuntimeLibrary)) || (tiExtraDir != nullptr && File::Exists(Path::Combine(tiExtraDir, cd->RuntimeLibrary)));
                if (!eh && !tiNamed)
                {
                    AddMessage("error", String::Concat(made, String::Format("{0} has only {1} - these objects need {2}, named under Tools > Options > GRIDE Paths (TI library directory)", tiDir, cd->RuntimeFallback, cd->RuntimeLibrary)), nullptr, 0);
                    return false;
                }
                rt = eh ? cd->RuntimeLibrary : cd->RuntimeFallback;          // found through -i: TI's lib, the second directory
            }
            List<String^>^ libs = ProjectLibraries(linker, rt);
            if (shalimarProgram)
            {
                LibraryEntry^ shm = ToolchainFile::Current->LibraryByKind(target->Arch, "shalimarRuntime");
                String^ packedName = shm == nullptr ? String::Empty : shm->FileFor(debug);
                String^ packed = packedName->Length > 0 && rts6x ? Path::Combine(Path::GetDirectoryName(rt), packedName) : nullptr;
                if (packed != nullptr && File::Exists(packed)) { libs->Remove(packed); libs->Insert(0, packed); }
                else if (shm != nullptr && !AssembleShalimarRuntime(shm, debug, objs)) return false;
            }
            // the linker command file: the project's, else the one toolchain.json writes (ti-link.cmd)
            bool ownCmd = cmdFiles->Count > 0;
            if (!ownCmd && target->Entry != nullptr)
            {
                LinkerCommandFileEntry^ f = ToolchainFile::Current->LinkerCommandFile(target->Entry->LinkerCommandFile);
                if (f != nullptr)
                {
                    String^ path = Path::Combine(objDir, f->Name);
                    String^ text = f->Text();
                    if (dry) DryFile(path, text);
                    else if (!File::Exists(path) || !String::Equals(File::ReadAllText(path), text)) File::WriteAllText(path, text, gcnew UTF8Encoding(false));
                    cmdFiles->Add(path);
                }
            }
            // TI's linker takes c_int00 from the library only under --rom_model, the model CCS defaults to
            bool tiLinker = target->NativeLinkerId != nullptr && linker == settings->GetTool(target->NativeLinkerId);
            romModelForTi = !rts6x && tiLinker && !ownCmd && config->LinkFlags->IndexOf("_model") < 0;
            String^ linkStamp;
            if (!NeedLink(linker, objs, libs, cmdFiles, changed, linkStamp)) return true;
            LibraryDirFlags(true);
            // "$ lnk6x N objects, shmrt6xd.lib, rts6xd.lib, c6747.cmd -o prog.out"
            List<String^>^ shown = gcnew List<String^>();
            for each (String^ l in libs) shown->Add(Path::GetFileName(l));
            if (ownCmd) for each (String^ c in cmdFiles) shown->Add(Path::GetFileName(c));
            String^ name = ToolName(linker);
            Open(Path::GetFileName(exePath), 1);                     // "1> c-bank.out   lnk6x - 0 errors", the lines below under it
            Detail(String::Format("$ {0} {1} objects{2} -o {3}", name, objs->Count, shown->Count > 0 ? String::Concat(", ", String::Join(", ", shown)) : String::Empty, Path::GetFileName(exePath)));
            if (!RunLink(linker, objs, libs, cmdFiles, linkStamp))
            {
                if (!token.IsCancellationRequested) Detail(String::Concat(name, " did not link it - see its messages above"));
                return false;
            }
            if (!dry) Detail(String::Format("[linked {0}]", exePath));
            return true;
        }

        // a Shalimar program on the C6747 with no packed runtime library: the runtime's assembly (its
        // variable, else lib\tms6747\shmrt[-debug] under the installation) copied into obj\shmrt and
        // assembled there, its objects linked with the program's
        bool AssembleShalimarRuntime(LibraryEntry^ shm, bool debug, List<String^>^ objs)
        {
            String^ theirs = IdeSettingsPaths::FindShalimarRuntimeAsm(shm, debug);
            if (theirs == nullptr)
            {
                AddMessage("warning", String::Format("the Shalimar runtime is not here - no {0} beside {1}, no {2} under the installation: the link will miss it",
                                                     shm->FileFor(debug), target->RuntimeLibrary == nullptr ? Str("the runtime") : target->RuntimeLibrary->Name, shm->AssemblyDirectoryFor(debug)), nullptr, 0);
                return true;
            }
            String^ into = Path::Combine(objDir, "shmrt");
            if (!dry) Directory::CreateDirectory(into);
            ToolDefinition^ assembler = AssemblerFor(false);
            if (assembler == nullptr) return false;
            array<String^>^ files = Directory::GetFiles(theirs, String::Concat("*", target->AsmExt));
            Array::Sort<String^>(files, StringComparer::OrdinalIgnoreCase);
            for each (String^ s in files)
            {
                String^ copy = Path::Combine(into, Path::GetFileName(s));
                String^ obj = Path::ChangeExtension(copy, target->ObjExt);
                if (!dry && TimeOf(copy) != TimeOf(s)) File::Copy(s, copy, true);
                if (dry || TimeOf(obj) < TimeOf(copy))
                {
                    Dictionary<String^, String^>^ va = Vars(assembler);
                    va["in"] = copy; va["out"] = obj;
                    va["AsmFile"] = copy; va["ObjFile"] = obj; va["Name"] = Path::GetFileNameWithoutExtension(copy);
                    int rc = RunItem(assembler, va, ToolEnvironment(assembler), Path::GetFileName(copy), obj);
                    if (rc != 0 || (!dry && !File::Exists(obj)))
                    {
                        if (rc != ToolRunner::ExitCancelled) Out(String::Format("cannot assemble the Shalimar runtime's {0}", Path::GetFileName(s)));
                        return false;
                    }
                }
                objs->Add(obj);
            }
            return true;
        }

        // ---------------------------------------------------------------- the native question
        // White's nativeFallbackWanted: a failed build the vendor's tools might make - the project's own
        // assembler or linker failed, the compilers named no fault in the source, nothing in the output
        // names an unresolved or duplicate symbol, and the settings say to ask (askNative). Yes builds
        // again with the target's nativeAssembler / nativeLinker; no, or nobody to ask, and the build stands.
        bool NativeFallback(bool rebuild)
        {
            if (!settings->AskNativeTools || native) return false;
            bool emulated = target->Emulated;
            if (!String::Equals(failedStep, "link") && (emulated || !String::Equals(failedStep, "assemble"))) return false;
            if (placedError) return false;
            // lnk6x says "unresolved symbol(s)" and TI's linker "unresolved symbols remain": neither was among these, and a
            // name missing from the project's own libraries offered TI's linker, which misses it the same (2026-12-16)
            for each (String^ fault in gcnew array<String^>{ "unresolved external", "undefined symbol", "unresolved symbol", "no symbol index", "LNK2001", "LNK2019", "LNK1120",
                                                             "LNK2005", "already defined", "multiply defined", "redefined" })
                if (OutputHas(fault)) return false;
            // A C6747 build the block plans is linked by GRIDE's lnk6x whatever is asked (compile.dll: TI's linker wants TI's
            // runtime, which the block does not carry), so a yes built the same again; and Grey's own planner links RTS6x
            // unless TI's compiler directory is named, where TI's linker always stops on __TI_STACK_END (seen 2026-12-16 in
            // Black, a CCS project with TI 8.5.0). The offer stands only where TI's runtime goes with TI's linker.
            if (emulated && (usingBlock || !TiCompiler::Named())) return false;
            ToolDefinition^ nas = emulated || target->NativeAssemblerId == nullptr ? nullptr : settings->GetTool(target->NativeAssemblerId);
            ToolDefinition^ nld = target->NativeLinkerId == nullptr ? nullptr : settings->GetTool(target->NativeLinkerId);
            ToolDefinition^ ownAs = settings->GetTool(target->AssemblerId);
            ToolDefinition^ ownLd = settings->GetTool(target->LinkerId);
            bool as = nas != nullptr && nas->IsConfigured() && ownAs != nullptr && ownAs->IsConfigured();
            bool ld = nld != nullptr && nld->IsConfigured() && ownLd != nullptr && ownLd->IsConfigured();
            if (!as && !ld) return false;
            String^ ours = as && ld ? String::Concat(ToolName(ownAs), " and ", ToolName(ownLd)) : as ? ToolName(ownAs) : ToolName(ownLd);
            String^ nasName = as ? FileToolName(nas) : String::Empty;
            String^ nldName = ld ? FileToolName(nld) : String::Empty;
            String^ theirs = emulated ? nldName
                           : as && ld ? String::Concat("Visual Studio's ", nasName, " and ", nldName)
                           : as ? String::Concat("Visual Studio's ", nasName) : String::Concat("Microsoft's ", nldName);
            bool available = (!as || nas->ResolvedPath() != nullptr) && (!ld || nld->ResolvedPath() != nullptr);
            if (!available)
            {
                Out(String::Concat("The project's own ", ours, " did not build it, and ", theirs,
                                   emulated ? " is not on this machine - Tools names TI's C6000 compiler directory" : " are not on this machine - no Visual Studio was found"));
                return false;
            }
            String^ question = String::Concat("The project's own ", ours, " did not build it. Use ", theirs, " for this build instead?");
            if (Asker == nullptr)
            {
                Out(String::Concat(question, " (nothing here can ask - the build stands)"));
                return false;
            }
            if (!Asker->Invoke(question)) return false;
            Out(String::Concat("building again with ", theirs, " in place of the project's ", ours, ", as asked"));
            // the retry's outcome is the build's: the first attempt's errors stand in the output above
            errors = 0; firstError = nullptr; placedError = false; failedStep = String::Empty;
            shownErrors = 0; shownWarnings = 0;
            native = true;
            System::Diagnostics::Stopwatch^ took = System::Diagnostics::Stopwatch::StartNew();
            bool again = (usingBlock ? BuildByBlock(rebuild ? BuildAction::Rebuild : BuildAction::Build, true, nullptr)
                                     : OwnEnd(DoBuild(rebuild), took, true)) && errors == 0;
            Out(again ? String::Concat("[built with ", theirs, ", not GRIDE's ", ours, "]") : String::Concat("[not built: ", theirs, " failed as well]"));
            return again;
        }

        // the file's name for the tool an entry follows (ml64, link.exe, TI's lnk6x), else the program's
        static String^ FileToolName(ToolDefinition^ t)
        {
            ToolEntry^ e = ToolchainFile::Current->Tool(t->Definition);
            return e != nullptr ? e->Name : ToolName(t);
        }

        // src\drivers\uart.c -> src_drivers_uart (unique within this build)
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
    };
}
