// Black's changes to a CCS project, without a window (the review of 2026-12-17): what CcsEdits::Of keeps of a .pjt
// whose include folders are changed - nothing for a folder written with a separator at its end, the folder added,
// nothing once it is taken back. run.cmd builds this against Black's Model headers and runs it on case\t.pjt.
// And where they are kept (2026-12-18, the user's "file beside the project"): .gride\<name>.edits.json beside a
// .pjt, .gride\edits.json beside a CCS 7.4 project - checked on copies under %TEMP%, never beside case\t.pjt.
#include "Model/CcsEdits.h"
#include "Model/Workspace.h"
using namespace System;
using namespace Gride::Model;
using namespace Gride::Core;
using namespace System::IO;
using namespace GrideBlock;
static int checks = 0, failed = 0;
static void check(bool ok, String^ what) { ++checks; if (!ok) ++failed; Console::WriteLine((ok ? "ok    " : "FAIL  ") + what); }
static String^ oneLine(String^ s) { return s == nullptr ? "(null)" : s->Replace("\r", "")->Replace("\n", " "); }
static void wipe(String^ dir)
{
    if (File::Exists(dir)) { File::SetAttributes(dir, FileAttributes::Normal); File::Delete(dir); }
    if (!Directory::Exists(dir)) return;
    for each (String^ f in Directory::GetFiles(dir, "*", SearchOption::AllDirectories)) File::SetAttributes(f, FileAttributes::Normal);
    Directory::Delete(dir, true);
}
static void copyTree(String^ from, String^ to)
{
    Directory::CreateDirectory(to);
    for each (String^ f in Directory::GetFiles(from)) File::Copy(f, Path::Combine(to, Path::GetFileName(f)), true);
    for each (String^ d in Directory::GetDirectories(from))
        if (Path::GetFileName(d) != ".gride") copyTree(d, Path::Combine(to, Path::GetFileName(d)));
}
static GrideProject^ reopen(String^ pjt, String^% problem) { GrideProject^ p = GrideProject::Load(pjt); CcsEdits::Load(p, problem); return p; }
int main(array<String^>^ args)
{
    GrideProject^ p = GrideProject::Load(args[0]);
    check(p != nullptr && p->IsCcs3 && p->TakesCcsEdits, "the .pjt loads and takes changes");
    check(CcsEdits::Of(p) == nullptr, "as loaded: no changes");
    check(CcsEdits::Same(p, "inc", "inc/", true) && CcsEdits::Same(p, "inc\\", "INC", true) && CcsEdits::Same(p, "./inc/", "inc", true), "inc, inc/, inc\\ and ./inc/ are one folder");
    check(!CcsEdits::Same(p, "inc", "inc2", true) && !CcsEdits::Same(p, "A=1", "a=1", false), "inc2 is another; a define is compared as written");
    BuildConfiguration^ d = CcsEdits::ConfigOf(p, "Debug");
    check(d != nullptr && d->IncludeDirs->Count > 0, "Debug has CCS's include folder: " + (d == nullptr ? "" : String::Join(";", d->IncludeDirs)));
    int at = -1;
    for (int i = 0; i < d->IncludeDirs->Count; i++) if (CcsEdits::Same(p, d->IncludeDirs[i], "inc", true)) at = i;
    check(at >= 0, "inc is among them");
    if (at >= 0) d->IncludeDirs[at] = "inc/";
    check(CcsEdits::Of(p) == nullptr, "inc written inc/ is no change");
    d->IncludeDirs->Add("extra");
    JsonValue^ e = CcsEdits::Of(p);
    check(e != nullptr && JsonWriter::Write(e)->Contains("extra") && !JsonWriter::Write(e)->Contains("remove"), "extra added is one: " + (e == nullptr ? "" : JsonWriter::Write(e)->Replace("\r", "")->Replace("\n", " ")));
    d->IncludeDirs->Remove("extra");
    check(CcsEdits::Of(p) == nullptr, "taken back: nothing");

    // ---- the file beside the project ----
    String^ work = Path::Combine(Path::GetTempPath(), "gride-black-ccs-edits\\work");
    wipe(work);
    copyTree(Path::GetDirectoryName(Path::GetFullPath(args[0])), work);
    String^ pjt = Path::Combine(work, "t.pjt");
    String^ gride = Path::Combine(work, ".gride");
    String^ file = Path::Combine(gride, "t.edits.json");
    String^ problem;
    String^ said;
    GrideProject^ q = GrideProject::Load(pjt);
    check(CcsEdits::Load(q, problem) && problem == nullptr && CcsEdits::Of(q) == nullptr && q->CcsEditsRead, "no file: CCS's own values");
    check(String::Equals(CcsEdits::FileOf(q), file, StringComparison::OrdinalIgnoreCase), "a .pjt's file is .gride\\t.edits.json: " + CcsEdits::FileOf(q));
    check(CcsEdits::Keep(q, said, problem) && !File::Exists(file) && said->Length == 0, "nothing changed: no file");
    CcsEdits::ConfigOf(q, "Debug")->IncludeDirs->Add("extra");
    check(CcsEdits::Keep(q, said, problem) && File::Exists(file), "a change is written: " + said + oneLine(problem));
    String^ text = File::Exists(file) ? File::ReadAllText(file) : String::Empty;
    check(text->Contains("\"gride\": \"ccs-edits\"") && text->Contains("\"project\": \"t\"") && text->Contains("\"kind\": \"ccs3\"") && text->Contains("extra"),
          "the file says whose it is: " + oneLine(text));
    DateTime when = File::GetLastWriteTimeUtc(file);
    check(CcsEdits::Keep(q, said, problem) && said->Length == 0 && File::GetLastWriteTimeUtc(file) == when, "the same again is not written");
    GrideProject^ again = reopen(pjt, problem);
    check(problem == nullptr && CcsEdits::Text(again) == CcsEdits::Text(q) && CcsEdits::ConfigOf(again, "Debug")->IncludeDirs->Contains("extra"), "read back at the next open: the same changes");
    // another outlook's change - White and Grey write through the same call of the block - read by Black's model
    String^ whiteSaid;
    String^ whiteProblem;
    check(Block::WriteCcsEdits(pjt, "t", "ccs3", "{\"configurations\":{\"Release\":{\"defines\":{\"add\":[\"FROM_WHITE\"]}}}}", whiteSaid, whiteProblem),
          "another outlook writes its change: " + whiteSaid + oneLine(whiteProblem));
    GrideProject^ w = reopen(pjt, problem);
    check(CcsEdits::ConfigOf(w, "Release")->Defines->Contains("FROM_WHITE") && !CcsEdits::ConfigOf(w, "Debug")->IncludeDirs->Contains("extra"),
          "Black reads it at the next open: " + oneLine(CcsEdits::Text(w)));
    // a file that cannot be written (read-only): the change stays in the model, NOT kept is said, the next change tries again
    File::SetAttributes(file, FileAttributes::ReadOnly);
    CcsEdits::ConfigOf(w, "Debug")->Defines->Add("UNKEPT");
    check(!CcsEdits::Keep(w, said, problem) && problem != nullptr && problem->Contains("cannot be written") && problem->Contains(file) && w->CcsEditsUnkept &&
          CcsEdits::ConfigOf(w, "Debug")->Defines->Contains("UNKEPT"), "a read-only file: not kept, said where - " + oneLine(problem));
    File::SetAttributes(file, FileAttributes::Normal);
    // a .gride that cannot be made (a file in its place, as a folder that cannot be written)
    wipe(gride);
    File::WriteAllText(gride, "in the way");
    CcsEdits::ConfigOf(w, "Debug")->Defines->Add("UNKEPT2");
    check(!CcsEdits::Keep(w, said, problem) && w->CcsEditsUnkept, "a folder that cannot be written: not kept - " + oneLine(problem));
    File::Delete(gride);
    CcsEdits::ConfigOf(w, "Debug")->Defines->Add("LATER");
    text = CcsEdits::Keep(w, said, problem) && File::Exists(file) ? File::ReadAllText(file) : String::Empty;
    check(!w->CcsEditsUnkept && text->Contains("UNKEPT") && text->Contains("UNKEPT2") && text->Contains("LATER") && text->Contains("FROM_WHITE"),
          "the next change tries again and keeps them all");
    // a file that is not JSON: said, CCS's own values, and kept as .bad - never written over
    File::WriteAllText(file, "{ not json");
    GrideProject^ b = GrideProject::Load(pjt);
    check(!CcsEdits::Load(b, problem) && problem != nullptr && problem->Contains("is not JSON") && CcsEdits::Of(b) == nullptr, "not JSON: said, CCS's own values - " + oneLine(problem));
    CcsEdits::ConfigOf(b, "Debug")->Defines->Add("AFTER");
    check(CcsEdits::Keep(b, said, problem) && File::Exists(file + ".bad") && File::ReadAllText(file + ".bad") == "{ not json" && said->Contains(".bad") &&
          File::ReadAllText(file)->Contains("AFTER"), "...and the next change keeps it as .bad: " + said);
    // another project's file (a copy brought along) is not taken
    File::WriteAllText(file, File::ReadAllText(file)->Replace("\"project\": \"t\"", "\"project\": \"other\""));
    GrideProject^ o = GrideProject::Load(pjt);
    check(!CcsEdits::Load(o, problem) && problem->Contains("another project") && CcsEdits::Of(o) == nullptr, "another project's file is not taken - " + oneLine(problem));
    // every change taken back: the file goes, .gride stays
    CcsEdits::ConfigOf(b, "Debug")->Defines->Remove("AFTER");
    File::Delete(file);
    CcsEdits::ConfigOf(b, "Debug")->Defines->Add("ONE");
    CcsEdits::Keep(b, said, problem);
    CcsEdits::ConfigOf(b, "Debug")->Defines->Remove("ONE");
    check(CcsEdits::Of(b) == nullptr && CcsEdits::Keep(b, said, problem) && !File::Exists(file) && Directory::Exists(gride), "all taken back: the file is taken away, .gride stays - " + said);
    // a CCS 7.4 project: .gride\edits.json, named after its .project
    String^ mathlib = Path::GetFullPath(Path::Combine(Path::GetDirectoryName(Path::GetFullPath(args[0])), "..\\..\\..\\..\\..\\examples\\projects\\ccs\\MathLib"));
    String^ work7 = Path::Combine(Path::GetTempPath(), "gride-black-ccs-edits\\MathLib");
    wipe(work7);
    copyTree(mathlib, work7);
    // the Compiler Options a CCS 7.4 project maps are the toolchain's: GRIDE loads its definitions at the start
    ToolchainDefinitions::Current = ToolchainDefinitions::Load(Path::GetFullPath(Path::Combine(mathlib, "..\\..\\..\\..\\common\\toolchain.json")), nullptr);
    GrideProject^ m = CcsProjectReader::Read(work7, nullptr);
    check(CcsEdits::Of(m) == nullptr, "a CCS 7.4 project as read: no changes");
    check(m->TakesCcsEdits && CcsEdits::Load(m, problem) && String::Equals(CcsEdits::FileOf(m), Path::Combine(work7, ".gride\\edits.json"), StringComparison::OrdinalIgnoreCase),
          "a CCS 7.4 project's file is .gride\\edits.json: " + CcsEdits::FileOf(m));
    CcsEdits::ConfigOf(m, "Debug")->Defines->Add("SEVEN");
    text = CcsEdits::Keep(m, said, problem) && File::Exists(CcsEdits::FileOf(m)) ? File::ReadAllText(CcsEdits::FileOf(m)) : String::Empty;
    check(text->Contains("\"project\": \"MathLib\"") && text->Contains("\"kind\": \"ccs7\"") && text->Contains("SEVEN"), "...written, its name and kind said: " + oneLine(text));
    GrideProject^ m2 = CcsProjectReader::Read(work7, nullptr);
    CcsEdits::Load(m2, problem);
    check(CcsEdits::ConfigOf(m2, "Debug")->Defines->Contains("SEVEN") && CcsEdits::Text(m2) == CcsEdits::Text(m), "...and read back at the next open, the same");
    // a file written before the options had neutral names (compile 1.18), and the user's own toolchain.json with them
    String^ edits7 = CcsEdits::FileOf(m);
    text = File::ReadAllText(edits7);
    File::WriteAllText(edits7, text->Replace("\"Debug\": {", "\"Debug\": { \"options\": { \"c90.opt\": \"-O1\", \"cpp11.compress\": \"0\" },"));
    GrideProject^ m3 = CcsProjectReader::Read(work7, nullptr);
    CcsEdits::Load(m3, problem);
    check(m3->Options->Value("Debug", "c.opt") == "-O1" && m3->Options->Value("Debug", "asm.compress") == "0" && m3->Options->Value("Debug", "c90.opt") == "-O1",
          "former option names in .gride\\edits.json are read: " + m3->Options->Value("Debug", "c.opt"));
    check(CcsEdits::Text(m3)->Contains("\"c.opt\"") && !CcsEdits::Text(m3)->Contains("c90.opt"), "...and written by the names they have now: " + oneLine(CcsEdits::Text(m3)));
    File::WriteAllText(edits7, text);
    CompilerOptionStore^ pro = gcnew CompilerOptionStore();
    pro->FromJson(JsonParser::Parse("{\"debug\":{\"cpp11.opt\":\"-O2\",\"cxx.opt\":\"-O1\",\"cpp11.g\":\"0\"}}"));
    check(pro->Value("Debug", "cxx.opt") == "-O1" && pro->Value("Debug", "cxx.g") == "0", "a project's options by either name; the present one wins where it has both");
    String^ mine = Path::Combine(work7, "toolchain.user.json");
    File::WriteAllText(mine, "{\"compilerOptions\":{\"options\":{\"cpp11.opt\":{\"label\":\"Mine\"}}},\"tools\":{\"cpp11\":{\"options\":[\"cpp11.opt\",\"cpp11.g\"]}}}");
    ToolchainDefinitions^ user = ToolchainDefinitions::Load(ToolchainDefinitions::Current->ShippedFile, mine);
    check(user->CompilerOption("cxx.opt")->Label == "Mine" && user->CompilerOption("cxx.opt")->Choices->Count == 3 && user->ToolByRole("cppCompiler")->TakesOption("cxx.g") &&
              !user->ToolByRole("cppCompiler")->TakesOption("cxx.defines"), "the user's toolchain.json with the former names is laid over the present ones");
    // a shipped toolchain.json that is damaged, or not there (compile 1.20): the copy compile.dll carries stands for it -
    // every tool is still defined, and one warning says what is wrong with the file, its line and its column
    String^ damaged = Path::Combine(work7, "toolchain.damaged.json");
    String^ good = File::ReadAllText(ToolchainDefinitions::Current->ShippedFile);
    int cut = good->IndexOf("\"tools\"");
    File::WriteAllText(damaged, good->Substring(0, cut) + "oops " + good->Substring(cut));
    ToolchainDefinitions^ hurt = ToolchainDefinitions::Load(damaged, nullptr);
    String^ hurtSaid = hurt->Problems->Count > 0 ? hurt->Problems[0] : "(nothing said)";
    check(hurt->Tools->Count > 0 && hurt->Tools->Count == ToolchainDefinitions::Current->Tools->Count && hurt->ToolByRole("cppCompiler") != nullptr &&
              hurt->ShippedBuiltIn && !hurt->ShippedFound && hurt->Problems->Count == ToolchainDefinitions::Current->Problems->Count + 1 &&
              hurtSaid->StartsWith("toolchain.json is not read - " + damaged + ": JSON error at line ") && hurtSaid->Contains(", column ") &&
              hurtSaid->EndsWith(" - the built-in definitions of compile " + Block::Number + " are in use"),
          "a damaged toolchain.json: the tools are still defined (" + hurt->Tools->Count + "), one warning - " + hurtSaid);
    ToolchainDefinitions^ gone = ToolchainDefinitions::Load(Path::Combine(work7, "no-such-toolchain.json"), nullptr);
    String^ goneSaid = gone->Problems->Count > 0 ? gone->Problems[0] : "(nothing said)";
    check(gone->Tools->Count == hurt->Tools->Count && gone->ShippedBuiltIn && gone->Problems->Count == hurt->Problems->Count &&
              goneSaid->StartsWith("toolchain.json is not read - there is no ") && goneSaid->EndsWith(" are in use"),
          "...and one that is not there: " + goneSaid);
    String^ blockSays;
    check(Block::ReadCcsEdits(work7, "MathLib", "ccs7", blockSays) != nullptr && blockSays == nullptr, "the block reads Black's file");
    Console::WriteLine("{0} checks, {1} failed", checks, failed);
    return failed ? 1 : 0;
}
