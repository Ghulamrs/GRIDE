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
#include "Import/VsImporter.h"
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

// ---- Struct member alignment (2026-12-30): the .pro's "structAlignment" read and written, and -Zp<n> in the c90 and
// cpp11 commands of Grey's own planner where it is not 8 (the default: no key, no switch). The compilers here may not
// know -Zp yet: only the commands of a dry run are looked at.

static JsonValue^ ReadPro(String^ path) { return JsonParser::ParseFile(path); }

// the compile commands of a dry run, joined by a new line
static String^ DryCompiles(GrideProject^ p, String^ title)
{
    Run::Build(p, BuildAction::Rebuild, title, nullptr, true);
    List<String^>^ r = gcnew List<String^>();
    for each (String^ l in Run::Lines) if (l->Contains("c90.exe\"") || l->Contains("cpp11.exe\"")) r->Add(l);
    return String::Join("\n", r);
}

static bool Said(String^ text)
{
    for each (String^ l in Run::Lines) if (l->Contains(text)) return true;
    for each (BuildMessage^ m in Run::Messages) if (m->Text != nullptr && m->Text->Contains(text)) return true;
    return false;
}

static int Occurrences(String^ text, String^ what)
{
    int n = 0;
    for (int at = text->IndexOf(what); at >= 0; at = text->IndexOf(what, at + 1)) n++;
    return n;
}

static void Packing(String^ examples)
{
    Console::WriteLine("== Struct member alignment: the .pro's structAlignment and Grey's own planner's -Zp");
    String^ dir = Path::Combine(Run::Case, "pack\\c-bank");
    Run::CopyTree(Path::Combine(examples, "c-bank"), dir);
    String^ pro = Path::Combine(dir, "c-bank.pro");
    JsonValue^ j = ReadPro(pro);
    j->SetNumber("structAlignment", 4);
    JsonWriter::WriteFile(pro, j);
    GrideProject^ p = GrideProject::Load(pro);
    check(p->StructAlignment == 4, "\"structAlignment\": 4 read: " + p->StructAlignment);
    p->ProgramArgs = gcnew List<String^>(gcnew array<String^>{ "x" });
    p->Save();
    check(ReadPro(pro)->GetNumber("structAlignment", 0) == 4 && ReadPro(pro)->Get("structAlignment")->Kind == JsonKind::Number, "a save for another change keeps \"structAlignment\": 4");
    p->StructAlignment = 8;
    p->Save();
    check(!ReadPro(pro)->Has("structAlignment"), "8 (the default) chosen: the .pro has no \"structAlignment\"");
    check(GrideProject::Load(pro)->StructAlignment == 8, "a .pro with no \"structAlignment\" is 8");
    String^ said = Run::Put(Path::Combine(Run::Case, "pack\\d\\d.pro"), "{ \"name\": \"d\", \"groups\": { \"Sources\": [] }, \"structAlignment\": \"default\" }");
    GrideProject^ d = GrideProject::Load(said);
    check(d->StructAlignment == 8, "\"structAlignment\": \"default\" is read as 8");
    d->ProgramArgs = gcnew List<String^>(gcnew array<String^>{ "y" }); d->Save();
    check(!ReadPro(said)->Has("structAlignment"), "\"default\" is never written: no key after a save");
    String^ odd = Run::Put(Path::Combine(Run::Case, "pack\\odd\\odd.pro"), "{ \"name\": \"odd\", \"groups\": { \"Sources\": [] }, \"structAlignment\": 3 }");
    GrideProject^ o = GrideProject::Load(odd);
    o->ProgramArgs = gcnew List<String^>(gcnew array<String^>{ "z" }); o->Save();
    check(o->StructAlignment == 8 && ReadPro(odd)->GetNumber("structAlignment", 0) == 3, "a value that is none of 1 2 4 8 16 builds as 8 and stays in the .pro as written");
    o->StructAlignment = 16; o->Save();
    check(ReadPro(odd)->GetNumber("structAlignment", 0) == 16, "16 chosen over it: \"structAlignment\": 16");
    GrideProject^ fresh = GrideProject::Create("fresh", Path::Combine(Run::Case, "pack\\fresh"), LanguageKind::C90, TargetKind::Windows);
    Directory::CreateDirectory(Path::GetDirectoryName(fresh->FilePath));
    fresh->Save();
    check(!ReadPro(fresh->FilePath)->Has("structAlignment"), "a new project's .pro has no \"structAlignment\"");

    // Grey's own planner (GRIDE_OLD_PLANNER): -Zp4 in the c90 and the cpp11 commands, nothing for 8
    p = GrideProject::Load(pro); p->StructAlignment = 4; p->Save();
    String^ c = DryCompiles(Run::Pro(dir, "Windows"), "c-bank, structAlignment 4, Windows, dry run");
    Console::WriteLine("    c90, structAlignment 4: " + c);
    check(Occurrences(c, "c90.exe\"") == 2 && Occurrences(c, " -Zp4") == 2, "Grey's own planner: each c90 command has -Zp4");
    String^ cppDir = Path::Combine(Run::Case, "pack\\cpp");
    Run::Put(Path::Combine(cppDir, "main.cpp"), "struct s { char c; double d; };\nint main() { return (int)sizeof(s) - 12; }\n");
    String^ cppPro = Run::Put(Path::Combine(cppDir, "cpp.pro"), "{ \"name\": \"cpp\", \"groups\": { \"Sources\": [\"*.cpp\"] }, \"structAlignment\": 4 }");
    c = DryCompiles(GrideProject::Load(cppPro), "cpp, structAlignment 4, Windows, dry run");
    Console::WriteLine("    cpp11, structAlignment 4: " + c);
    check(c->Contains("cpp11.exe\"") && Occurrences(c, " -Zp4") == 1, "Grey's own planner: the cpp11 command has -Zp4");
    p = GrideProject::Load(pro); p->StructAlignment = 8; p->Save();
    c = DryCompiles(Run::Pro(dir, "Windows"), "c-bank, structAlignment 8, Windows, dry run");
    check(c->Contains("c90.exe\"") && !c->Contains("-Zp"), "8 (the default): no -Zp - " + c);
    p = GrideProject::Load(pro); p->StructAlignment = 16; p->Save();
    c = DryCompiles(Run::Pro(dir, "TMS6747"), "c-bank, structAlignment 16, C6747, dry run");
    check(c->Contains("c90.exe\"") && c->Contains(" -Zp16"), "the C6747 takes 16: -Zp16 - " + c);
    p = GrideProject::Load(pro); p->StructAlignment = 4; p->Save();
    c = DryCompiles(Run::Pro(dir, "TMS6747"), "c-bank, structAlignment 4, C6747, dry run");
    check(Said("structAlignment 4 is not supported for the C6747: its loads are aligned only") && c->Length == 0, "the C6747 with 4: the plan error, nothing compiled");
    // a value that is none of 1 2 4 8 16, and a number written as a string: refused as compile.dll refuses them, in its
    // words, nothing compiled (2026-12-31; Grey's own planner built with 8 and said nothing)
    for each (String^ v in gcnew array<String^>{ "3", "\"4\"" })
    {
        String^ badDir = Path::Combine(Run::Case, "pack\\bad");
        Run::Put(Path::Combine(badDir, "main.c"), "int main(void) { return 0; }\n");
        String^ badPro = Run::Put(Path::Combine(badDir, "bad.pro"), "{ \"name\": \"bad\", \"groups\": { \"Sources\": [\"*.c\"] }, \"structAlignment\": " + v + " }");
        GrideProject^ b = GrideProject::Load(badPro);
        String^ want = "bad.pro's \"structAlignment\" is " + v + ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)";
        check(b->StructAlignmentProblem() == want, "structAlignment " + v + ": the block's words - " + b->StructAlignmentProblem());
        c = DryCompiles(b, "bad, structAlignment " + v + ", Windows, dry run");
        check(Said(want) && c->Length == 0, "Grey's own planner refuses structAlignment " + v + ", nothing compiled");
    }
    // a real build with the default still builds (the compilers may not know -Zp yet)
    p = GrideProject::Load(pro); p->StructAlignment = 8; p->Save();
    BuildResult^ built = Run::Build(Run::Pro(dir, "Windows"), BuildAction::Rebuild, "c-bank, structAlignment 8, Windows, Rebuild");
    check(built->Success && Run::Has("1> account.c    c90" + Arrow + "masm - 0 errors"), "a build with the default alignment builds as before");

    // a Visual Studio project (Grey's own planner whatever is set): its StructMemberAlignment is the configuration's
    String^ vsDir = Path::Combine(Run::Case, "pack\\vs");
    Run::Put(Path::Combine(vsDir, "main.c"), "int main(void) { return 0; }\r\n");
    String^ vcx = Run::Put(Path::Combine(vsDir, "packed.vcxproj"),
        "<?xml version='1.0' encoding='utf-8'?>\r\n<Project DefaultTargets='Build' xmlns='http://schemas.microsoft.com/developer/msbuild/2003'>\r\n"
        "<ItemGroup><ProjectConfiguration Include='Debug|x64'><Configuration>Debug</Configuration><Platform>x64</Platform></ProjectConfiguration>"
        "<ProjectConfiguration Include='Release|x64'><Configuration>Release</Configuration><Platform>x64</Platform></ProjectConfiguration></ItemGroup>\r\n"
        "<ItemDefinitionGroup Condition=\"'$(Configuration)|$(Platform)'=='Debug|x64'\"><ClCompile><StructMemberAlignment>4Bytes</StructMemberAlignment></ClCompile></ItemDefinitionGroup>\r\n"
        "<ItemGroup><ClCompile Include='main.c' /></ItemGroup>\r\n</Project>\r\n");
    GrideProject^ v = VsImporter::Read(vcx, String::Empty);
    int debugAlign = 0, releaseAlign = 0;
    for each (BuildConfiguration^ b in v->Configurations)
    {
        if (String::Equals(b->Name, "Debug", StringComparison::OrdinalIgnoreCase)) debugAlign = v->StructAlignmentFor(b);
        if (String::Equals(b->Name, "Release", StringComparison::OrdinalIgnoreCase)) releaseAlign = v->StructAlignmentFor(b);
    }
    check(debugAlign == 4 && releaseAlign == 8, String::Format("a Visual Studio project: Debug's 4Bytes is 4, Release (not said) 8 - {0}, {1}", debugAlign, releaseAlign));
    v->ActiveConfiguration = "Debug";
    c = DryCompiles(v, "a Visual Studio project, structMemberAlignment 4Bytes, Debug, dry run");
    Console::WriteLine("    Visual Studio project, c90, Debug: " + c);
    check(c->Contains("c90.exe\"") && Occurrences(c, " -Zp4") == 1, "a Visual Studio project built by c90: -Zp4 from its StructMemberAlignment");
}

// a project that names sx: Grey holds it as a compiler of its own, writes the word back, and takes it for Shalimar alone
static void Sx()
{
    Console::WriteLine("== sx, the Shalimar compiler with the matrix types");
    String^ why;
    check(String::Equals(ToolWords::ToolOfWord("sx"), ToolIds::CompilerSx) && String::Equals(ToolWords::Canonical("sx"), "sx")
          && String::Equals(ToolWords::WordOfTool(ToolIds::CompilerSx), "sx"), "the word sx is its own compiler's, and is written back as sx");
    check(Run::Settings->GetTool(ToolIds::CompilerSx) != nullptr, "the settings have the tool");
    check(String::Equals(TargetInfo::CompilerFor(".shl", Run::Settings, "sx", why), ToolIds::CompilerSx), "a project naming sx compiles .shl with it");
    check(String::Equals(TargetInfo::CompilerFor(".shl", Run::Settings, "auto", why), ToolIds::CompilerShalimar), "any other stays on shalimar");
    check(TargetInfo::CompilerFor(".c", Run::Settings, "sx", why) == nullptr && why->Length > 0, "sx refuses a C file - " + why);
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
        Sx();
        WindowsSide(examples);
        BlockSide(examples);
        Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
        C6747(examples);
        Ccs(examples);
        Environment::SetEnvironmentVariable("GRIDE_OLD_PLANNER", "1");
        Packing(examples);
    }
    catch (Exception^ ex) { check(false, "no exception: " + ex->ToString()); }
    Console::WriteLine(String::Format("{0} checks, {1} failed", checks, failed));
    return failed == 0 ? 0 : 1;
}
