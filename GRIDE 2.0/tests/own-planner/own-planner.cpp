// Grey's own planner's screen (Setup 1.10.50), checked without a window: a build compile.dll does not plan - a CCS
// project, a .pro under GRIDE_OLD_PLANNER - prints what the block prints: one line a file with its tools joined by
// U+2192 and its count ("1> account.c    c90 -> masm - 0 errors"), each error under it after the worker, "not run"
// for a link a failed compile kept from running, the last line "Success!" / "Failed!", no "[n/m]", no banner, no
// command line; and everything else in the kept log <obj>\<project>.build.log under the file's line. The example
// c-bank built for Windows and the C6747 - clean, a compile error, a failed link, up to date, four workers, Compile
// File, a dry run - beside the block's build of the same project, and the CCS examples Hello (a program) and MathLib
// (a library). run.cmd builds this against Grey's headers into a folder of its own, with the tools beside it; every
// file it builds it copies under <its folder>\case first.
#include "Build/BuildEngine.h"
#include "Import/CcsImporter.h"
using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::Text::RegularExpressions;
using namespace Gride;

static int checks = 0, failed = 0;
static void check(bool ok, String^ what) { ++checks; if (!ok) ++failed; Console::WriteLine((ok ? "ok    " : "FAIL  ") + what); }

ref class Run abstract sealed
{
public:
    static List<String^>^ Lines = gcnew List<String^>();
    static List<BuildMessage^>^ Messages = gcnew List<BuildMessage^>();
    static void OnLine(String^ s) { System::Threading::Monitor::Enter(Lines); try { Lines->Add(s); } finally { System::Threading::Monitor::Exit(Lines); } }
    static void OnMessage(BuildMessage^ m) { System::Threading::Monitor::Enter(Messages); try { Messages->Add(m); } finally { System::Threading::Monitor::Exit(Messages); } }
    static IdeSettings^ Settings;
    static String^ Case;

    // a build as the window starts one: its lines shown, set in, and handed back
    static BuildResult^ Build(GrideProject^ p, BuildAction a, String^ title)
    {
        return Build(p, a, title, nullptr, false);
    }
    static BuildResult^ Build(GrideProject^ p, BuildAction a, String^ title, String^ single, bool dryRun)
    {
        Lines->Clear(); Messages->Clear();
        BuildEngine^ e = gcnew BuildEngine(p, Settings, gcnew Action<String^>(&Run::OnLine), gcnew Action<BuildMessage^>(&Run::OnMessage), System::Threading::CancellationToken::None);
        e->SingleFile = single;
        e->DryRun = dryRun;
        BuildResult^ r = e->Execute(a);
        Console::WriteLine("---- " + title);
        for each (String^ l in Lines) Console::WriteLine("    | " + l);
        return r;
    }
    static bool Has(String^ line) { for each (String^ l in Lines) if (String::Equals(l, line)) return true; return false; }
    static bool Starts(String^ head) { for each (String^ l in Lines) if (l->StartsWith(head, StringComparison::Ordinal)) return true; return false; }
    static bool Matches(String^ re) { for each (String^ l in Lines) if (Regex::IsMatch(l, re)) return true; return false; }
    static int Index(String^ head) { for (int i = 0; i < Lines->Count; i++) if (Lines[i]->StartsWith(head, StringComparison::Ordinal)) return i; return -1; }
    // nothing the old screen had: no "[n/m]", no command line, no banner, no "$ part", no "Link skipped"
    static void Clean(String^ what)
    {
        bool counter = false, command = false, banner = false, part = false, skipped = false, old = false;
        for each (String^ l in Lines)
        {
            if (Regex::IsMatch(l, "\\[\\d+/\\d+\\]")) counter = true;
            if (l->StartsWith("> ") || Regex::IsMatch(l, "^\\d+> > ")) command = true;
            if (l->Contains(L"\x00A9") || l->Contains("G. R. Akhtar - ") || l->Contains("compilation completed")) banner = true;
            if (l->StartsWith("$ ")) part = true;
            if (l->StartsWith("Link skipped")) skipped = true;
            if (l->StartsWith("[built ") || l->StartsWith("[linked ") || l->Contains(" is up to date.")) old = true;
        }
        check(!counter, what + ": no step counter [n/m]");
        check(!command, what + ": no command line on the screen");
        check(!banner, what + ": no banner, no \"compilation completed\"");
        check(!part && !skipped && !old, what + ": none of the old lines ($ part, Link skipped, [built ...], is up to date.)");
    }
    static String^ Put(String^ path, String^ text) { Directory::CreateDirectory(Path::GetDirectoryName(path)); File::WriteAllText(path, text); return path; }
    static void CopyTree(String^ from, String^ to)
    {
        Directory::CreateDirectory(to);
        for each (String^ f in Directory::GetFiles(from)) File::Copy(f, Path::Combine(to, Path::GetFileName(f)), true);
        for each (String^ d in Directory::GetDirectories(from)) CopyTree(d, Path::Combine(to, Path::GetFileName(d)));
    }
    static GrideProject^ Pro(String^ folder, String^ target)
    {
        GrideProject^ p = GrideProject::Load(Path::Combine(folder, "c-bank.pro"));
        p->Target = target;
        p->Normalize();
        return p;
    }
};

#define Arrow gcnew String(L" \x2192 ")

static void WindowsSide(String^ examples)
{
    Console::WriteLine("== c-bank, Windows, Grey's own planner (GRIDE_OLD_PLANNER), one worker");
    String^ dir = Path::Combine(Run::Case, "c-bank-win");
    Run::CopyTree(Path::Combine(examples, "c-bank"), dir);
    String^ mainC = File::ReadAllText(Path::Combine(dir, "main.c"));
    GrideProject^ p = Run::Pro(dir, "Windows");
    BuildResult^ r = Run::Build(p, BuildAction::Rebuild, "Rebuild (clean)");
    check(r->Success, "the clean build succeeds");
    check(Run::Has("[GRIDE_OLD_PLANNER is set - this build is planned by Grey's own planner, not by compile.dll]"), "the planner's own line stays");
    check(Run::Has("1> account.c    c90" + Arrow + "masm - 0 errors"), "1> account.c    c90 -> masm - 0 errors");
    check(Run::Has("1> main.c       c90" + Arrow + "masm - 0 errors"), "1> main.c       c90 -> masm - 0 errors");
    check(Run::Has("1> c-bank.exe   link - 0 errors"), "1> c-bank.exe   link - 0 errors");
    check(Run::Matches("^Success!      out\\\\Debug\\\\Win\\\\c-bank\\.exe   0 errors, 0 warnings   \\d+\\.\\d s$"), "Success!      out\\Debug\\Win\\c-bank.exe   0 errors, 0 warnings   N.N s");
    check(Run::Index("Success!") > Run::Index("1> c-bank.exe"), "Success! after the link's line");
    Run::Clean("clean build");
    String^ log = Path::Combine(dir, "obj\\Debug\\Win\\c-bank.build.log");
    check(File::Exists(log), "the kept log is written: obj\\Debug\\Win\\c-bank.build.log");
    String^ text = File::Exists(log) ? File::ReadAllText(log) : String::Empty;
    check(Regex::IsMatch(text, "1> account\\.c    c90" + Arrow + "masm - 0 errors\\r\\n(      [^>].*\\r\\n)*      > \"[^\"]*c90\\.exe\" [^\\r]*account\\.c\""),
          "the kept log: the file's line, its command and what its tools wrote under it");
    check(text->Contains("\r\n      c90: compilation completed successfully"), "the kept log keeps what the tools wrote (the screen leaves it out)");
    check(Regex::IsMatch(text, "\\r\\n      > \"[^\"]*c90\\.exe\" "), "the kept log has c90's command line");
    check(Regex::IsMatch(text, "\\r\\n      > \"[^\"]*link\\.exe\" "), "the kept log has link's command line");
    check(text->Contains("Success!      out\\Debug\\Win\\c-bank.exe") && !Regex::IsMatch(text, "\\[\\d+/\\d+\\]"), "the kept log ends Success! as the screen, no [n/m]");
    check(text->StartsWith("------ Rebuild started") && text->Contains("planner       Grey's own"), "the kept log's head: the build, the planner");
    BuildEngine^ e = gcnew BuildEngine(p, Run::Settings, nullptr, nullptr, System::Threading::CancellationToken::None);
    check(String::Equals(e->LogFile(), log, StringComparison::OrdinalIgnoreCase), "Build > Show Build Log finds Grey's own planner's log");
    Console::WriteLine("---- the kept log");
    for each (String^ l in text->Split(gcnew array<String^>{ "\r\n" }, StringSplitOptions::None)) Console::WriteLine("    : " + l);

    r = Run::Build(p, BuildAction::Build, "Build again (nothing changed)");
    check(r->Success, "the build with nothing to do succeeds");
    check(Run::Has("account.c    c90" + Arrow + "masm - up to date"), "account.c    c90 -> masm - up to date (no worker)");
    check(Run::Has("c-bank.exe   link - up to date"), "c-bank.exe   link - up to date");
    check(Run::Starts("Success!      out\\Debug\\Win\\c-bank.exe   0 errors, 0 warnings"), "Success! when up to date");
    Run::Clean("up to date");

    Run::Put(Path::Combine(dir, "main.c"), mainC->Replace("int main(", "int bad(void) { return undeclared_name; }\nint main("));
    r = Run::Build(p, BuildAction::Build, "Build with a compile error in main.c");
    check(!r->Success, "the build fails");
    check(Run::Has("1> main.c       c90 - 1 error"), "1> main.c       c90 - 1 error (only the tool that ran)");
    check(Run::Matches("^1> main\\.c:\\d+:\\d+: error: .*undeclared_name"), "1> main.c:L:C: error: ... undeclared_name (the error under its file)");
    int at = Run::Index("1> main.c       c90 - 1 error");
    check(at >= 0 && at + 1 < Run::Lines->Count && Run::Lines[at + 1]->StartsWith("1> main.c:"), "the error is right under the file's line");
    check(Run::Has("account.c    c90" + Arrow + "masm - up to date"), "account.c up to date");
    check(Run::Has("not run       c-bank.exe   link"), "not run       c-bank.exe   link");
    check(Run::Matches("^Failed!       1 error, 0 warnings   \\d+\\.\\d s$"), "Failed!       1 error, 0 warnings   N.N s");
    bool placed = false;
    for each (BuildMessage^ m in Run::Messages) if (m->Severity == "error" && m->FilePath->EndsWith("main.c") && m->Line > 0) placed = true;
    check(placed, "the Error List has the error in main.c at its line (the diagnostics reader still reads the tool)");
    check(r->FirstError != nullptr && r->FirstError->FilePath->EndsWith("main.c"), "the first error is main.c's");
    Run::Clean("compile error");

    Run::Put(Path::Combine(dir, "main.c"), mainC->Replace("int main(", "extern int broken(void);\nint main(")->Replace("return 0;", "return broken();"));
    r = Run::Build(p, BuildAction::Build, "Build with a failed link (broken() is nowhere)");
    check(!r->Success, "the build fails");
    check(Run::Has("1> main.c       c90" + Arrow + "masm - 0 errors"), "main.c compiled: 1> main.c       c90 -> masm - 0 errors");
    check(Run::Starts("1> c-bank.exe   link - ") && !Run::Has("1> c-bank.exe   link - 0 errors"), "1> c-bank.exe   link - N error(s)");
    check(Run::Matches("^1> c-bank\\.exe.*broken"), "the link's error under it names broken");
    check(Run::Starts("Failed!       "), "Failed!");
    check(r->Errors > 0, "the Error List has the link's error");
    Run::Clean("failed link");

    Run::Put(Path::Combine(dir, "main.c"), mainC);
    String^ accountC = File::ReadAllText(Path::Combine(dir, "account.c"));
    Run::Put(Path::Combine(dir, "account.c"), accountC + "\nint warn_me(int a) { if (a = 2) return 1; return 0; }\n");
    r = Run::Build(p, BuildAction::Build, "Build with a warning in account.c");
    check(r->Success, "a warning does not fail the build");
    check(Run::Has("1> account.c    c90" + Arrow + "masm - 0 errors, 1 warning"), "1> account.c    c90 -> masm - 0 errors, 1 warning");
    check(Run::Matches("^1> account\\.c:\\d+:\\d+: warning: '=' assigns"), "1> account.c:L:C: warning: '=' assigns ... under it");
    check(Run::Matches("^Success!      out\\\\Debug\\\\Win\\\\c-bank\\.exe   0 errors, 1 warning   \\d+\\.\\d s$"), "Success!      out\\Debug\\Win\\c-bank.exe   0 errors, 1 warning   N.N s");
    Run::Clean("a warning");
    Run::Put(Path::Combine(dir, "main.c"), mainC->Replace("int main(", "int two(int a) { if (a = 2) return x1; return x2; }\nint main("));
    // c90 stops at its first error: the warning before it and that error
    r = Run::Build(p, BuildAction::Build, "Build with a warning and an error in main.c");
    check(!r->Success && Run::Has("1> main.c       c90 - 1 error, 1 warning"), "1> main.c       c90 - 1 error, 1 warning");
    int w = Run::Index("1> main.c       c90 - 1 error, 1 warning");
    check(w >= 0 && w + 2 < Run::Lines->Count && Run::Lines[w + 1]->StartsWith("1> main.c:") && Run::Lines[w + 1]->Contains(": warning: ")
          && Run::Lines[w + 2]->StartsWith("1> main.c:") && Run::Lines[w + 2]->Contains(": error: 'x1'"), "the warning and the error under the line, in the order c90 wrote them");
    check(Run::Matches("^Failed!       1 error, 1 warning   \\d+\\.\\d s$"), "Failed!       1 error, 1 warning   N.N s");
    Run::Clean("a warning and an error");
    Run::Put(Path::Combine(dir, "account.c"), accountC);
    Run::Put(Path::Combine(dir, "main.c"), mainC);
    r = Run::Build(p, BuildAction::CompileFile, "Compile File account.c", Path::Combine(dir, "account.c"), false);
    check(r->Success, "Compile File succeeds");
    check(Run::Has("1> account.c    c90" + Arrow + "masm - 0 errors"), "Compile File: 1> account.c    c90 -> masm - 0 errors");
    check(Run::Matches("^Success!      0 errors, 0 warnings   \\d+\\.\\d s$"), "Compile File: Success!      0 errors, 0 warnings   N.N s");
    Run::Clean("Compile File");

    r = Run::Build(p, BuildAction::Build, "Dry run", nullptr, true);
    check(Run::Starts("DRY RUN ONLY - nothing was compiled") && Run::Starts("> "), "a dry run is written as before: its commands, \"> ...\"");
    check(!Run::Starts("1> ") && !Run::Starts("Success!"), "a dry run has no file lines and no Success!");

    Console::WriteLine("== c-bank, Windows, Grey's own planner, four workers");
    Run::Settings->BuildJobs = 4;
    r = Run::Build(p, BuildAction::Rebuild, "Rebuild, four workers");
    Run::Settings->BuildJobs = 1;
    check(r->Success, "the build succeeds");
    check(Run::Matches("^[1-4]> account\\.c    c90" + Arrow + "masm - 0 errors$") && Run::Matches("^[1-4]> main\\.c       c90" + Arrow + "masm - 0 errors$"), "each file's line after its worker, 1> .. 4>");
    check(Run::Has("1> c-bank.exe   link - 0 errors"), "the link on worker 1");
    Run::Clean("four workers");
}

static void BlockSide(String^ examples)
{
    Console::WriteLine("== c-bank, planned by compile.dll and by Grey's own planner: the same lines (the format the own planner copies)");
    String^ mainC = File::ReadAllText(Path::Combine(examples, "c-bank\\main.c"));
    array<String^>^ cases = gcnew array<String^>{ "clean", "a compile error", "a failed link" };
    array<String^>^ mains = gcnew array<String^>{ mainC, mainC->Replace("int main(", "int bad(void) { return undeclared_name; }\nint main("),
                                                  mainC->Replace("int main(", "extern int broken(void);\nint main(")->Replace("return 0;", "return broken();") };
    for each (String^ target in gcnew array<String^>{ "Windows", "TMS6747" })
        for (int k = 0; k < cases->Length; k++)
        {
            array<String^>^ shown = gcnew array<String^>(2);
            for (int own = 0; own < 2; own++)
            {
                String^ dir = Path::Combine(Run::Case, String::Format("same-{0}-{1}-{2}", target, k, own == 0 ? "block" : "own"));
                Run::CopyTree(Path::Combine(examples, "c-bank"), dir);
                Run::Put(Path::Combine(dir, "main.c"), mains[k]);
                Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", own == 0 ? (String^)nullptr : gcnew String("1"));
                Run::Build(Run::Pro(dir, target), BuildAction::Rebuild, String::Format("{0}, {1}, {2}", target, cases[k], own == 0 ? "the block" : "Grey's own planner"));
                // the file lines, the messages under them, "not run" and the last line without its time. Where main.c's
                // compile fails, the block has run account.c's compile only (its compiles come first, its assembles in
                // the wave after, which the failure stops: "1> account.c    c90 - 0 errors"), where Grey's own planner
                // compiles and assembles each file in turn - each says the tools that ran; account.c's line is left out.
                List<String^>^ kept = gcnew List<String^>();
                for each (String^ l in Run::Lines)
                    if (Regex::IsMatch(l, "^(\\d+> |not run |Success! |Failed! )") && !(k == 1 && l->StartsWith("1> account.c ")))
                        kept->Add(Regex::Replace(l, "   \\d+\\.\\d s$", "   N.N s"));
                shown[own] = String::Join("\n", kept);
            }
            check(shown[0]->Length > 0 && shown[0] == shown[1], String::Format("{0}, {1}: the own planner's screen is the block's", target, cases[k]));
            if (shown[0] != shown[1]) Console::WriteLine("      block:\n" + shown[0] + "\n      own:\n" + shown[1]);
        }
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
}

static void C6747(String^ examples)
{
    Console::WriteLine("== c-bank, tms6747, Grey's own planner");
    String^ dir = Path::Combine(Run::Case, "c-bank-c6747");
    Run::CopyTree(Path::Combine(examples, "c-bank"), dir);
    String^ mainC = File::ReadAllText(Path::Combine(dir, "main.c"));
    GrideProject^ p = Run::Pro(dir, "TMS6747");
    BuildResult^ r = Run::Build(p, BuildAction::Rebuild, "Rebuild (clean), tms6747");
    check(r->Success, "the clean build succeeds");
    check(Run::Has("1> account.c    c90" + Arrow + "asm6x - 0 errors"), "1> account.c    c90 -> asm6x - 0 errors");
    check(Run::Has("1> main.c       c90" + Arrow + "asm6x - 0 errors"), "1> main.c       c90 -> asm6x - 0 errors");
    check(Run::Has("1> c-bank.out   lnk6x - 0 errors"), "1> c-bank.out   lnk6x - 0 errors");
    check(Run::Matches("^Success!      out\\\\Debug\\\\C6747\\\\c-bank\\.out   0 errors, 0 warnings   \\d+\\.\\d s$"), "Success!      out\\Debug\\C6747\\c-bank.out   0 errors, 0 warnings   N.N s");
    Run::Clean("tms6747 clean build");

    Run::Put(Path::Combine(dir, "main.c"), mainC->Replace("int main(", "int bad(void) { return undeclared_name; }\nint main("));
    r = Run::Build(p, BuildAction::Build, "Build with a compile error, tms6747");
    check(!r->Success && Run::Has("1> main.c       c90 - 1 error") && Run::Matches("^1> main\\.c:\\d+:\\d+: error: "), "1> main.c       c90 - 1 error, its error under it");
    check(Run::Has("not run       c-bank.out   lnk6x"), "not run       c-bank.out   lnk6x");
    check(Run::Starts("Failed!       1 error, 0 warnings"), "Failed!       1 error, 0 warnings");
    Run::Clean("tms6747 compile error");

    Run::Put(Path::Combine(dir, "main.c"), mainC->Replace("int main(", "extern int broken(void);\nint main(")->Replace("return 0;", "return broken();"));
    r = Run::Build(p, BuildAction::Build, "Build with a failed link, tms6747");
    check(!r->Success && Run::Starts("1> c-bank.out   lnk6x - ") && !Run::Has("1> c-bank.out   lnk6x - 0 errors"), "1> c-bank.out   lnk6x - N error(s)");
    check(Run::Matches("^1> c-bank\\.out.*broken"), "the link's error under it names broken");
    check(Run::Starts("Failed!       "), "Failed!");
    Run::Clean("tms6747 failed link");
    Run::Put(Path::Combine(dir, "main.c"), mainC);
}

static void Ccs(String^ examples)
{
    Console::WriteLine("== the CCS examples, Grey's own planner (a CCS project is read from its own files)");
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", nullptr);
    String^ hello = Path::Combine(Run::Case, "ccs\\Hello");
    Run::CopyTree(Path::Combine(examples, "ccs\\Hello"), hello);
    GrideProject^ p = CcsImporter::Import(hello);
    BuildResult^ r = Run::Build(p, BuildAction::Rebuild, "CCS Hello, Rebuild");
    check(r->Success, "CCS Hello builds");
    check(Run::Matches("^1> hello\\.c      c90" + Arrow + "asm6x - 0 errors$"), "1> hello.c      c90 -> asm6x - 0 errors");
    check(Run::Matches("^1> Hello\\.out    lnk6x - 0 errors$"), "1> Hello.out    lnk6x - 0 errors");
    check(Run::Starts("Success!      ") && Run::Matches("Hello\\.out   0 errors, 0 warnings   \\d+\\.\\d s$"), "Success! names Hello.out");
    Run::Clean("CCS Hello");
    r = Run::Build(p, BuildAction::Build, "CCS Hello, Build again");
    check(r->Success && Run::Has("hello.c      c90" + Arrow + "asm6x - up to date"), "CCS Hello up to date: hello.c      c90 -> asm6x - up to date");

    String^ text = File::ReadAllText(Path::Combine(hello, "hello.c"));
    Run::Put(Path::Combine(hello, "hello.c"), text + "\nint broken_here(void) { return nowhere_declared; }\n");
    p = CcsImporter::Import(hello);
    r = Run::Build(p, BuildAction::Build, "CCS Hello, a compile error");
    check(!r->Success && Run::Has("1> hello.c      c90 - 1 error") && Run::Matches("^1> hello\\.c:\\d+:\\d+: error: .*nowhere_declared"), "CCS: 1> hello.c      c90 - 1 error, the error under it");
    check(Run::Has("not run       Hello.out    lnk6x"), "CCS: not run       Hello.out    lnk6x");
    check(Run::Starts("Failed!       1 error, 0 warnings"), "CCS: Failed!       1 error, 0 warnings");
    Run::Clean("CCS compile error");
    Run::Put(Path::Combine(hello, "hello.c"), text);

    String^ lib = Path::Combine(Run::Case, "ccs\\MathLib");
    Run::CopyTree(Path::Combine(examples, "ccs\\MathLib"), lib);
    p = CcsImporter::Import(lib);
    r = Run::Build(p, BuildAction::Rebuild, "CCS MathLib (a library), Rebuild");
    check(r->Success, "CCS MathLib builds");
    check(Run::Matches("^1> mathlib\\.c    c90" + Arrow + "asm6x - 0 errors$") && Run::Matches("^1> stats\\.c      c90" + Arrow + "asm6x - 0 errors$"), "1> mathlib.c / stats.c    c90 -> asm6x - 0 errors");
    check(Run::Matches("^1> MathLib\\.lib  ar6x - 0 errors$"), "1> MathLib.lib  ar6x - 0 errors");
    check(Run::Starts("Success!      ") && Run::Matches("MathLib\\.lib   0 errors, 0 warnings   \\d+\\.\\d s$"), "Success! names MathLib.lib");
    Run::Clean("CCS library");
}

int main(array<String^>^ args)
{
    String^ examples = args->Length > 0 ? Path::GetFullPath(args[0]) : nullptr;
    if (examples == nullptr || !Directory::Exists(examples)) { Console::WriteLine("usage: own-planner <examples\\projects>"); return 2; }
    Run::Case = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "case");
    if (Directory::Exists(Run::Case)) Directory::Delete(Run::Case, true);
    Directory::CreateDirectory(Run::Case);
    String^ warning;
    Run::Settings = IdeSettings::Load(warning);
    Run::Settings->BuildJobs = 1;
    Run::Settings->AskNativeTools = false;
    GrideBlock::Block::SettingsFile = IdeSettings::SettingsPath();
    Console::WriteLine("block: " + (GrideBlock::Block::Problem == nullptr ? "compile.dll is here" : GrideBlock::Block::Problem));
    Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
    try
    {
        WindowsSide(examples);
        BlockSide(examples);
        Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
        C6747(examples);
        Ccs(examples);
    }
    catch (Exception^ ex) { check(false, "no exception: " + ex->ToString()); }
    Console::WriteLine(String::Format("{0} checks, {1} failed", checks, failed));
    return failed == 0 ? 0 : 1;
}
