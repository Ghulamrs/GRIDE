// session-text - a debugging session's words read and said (src\Services\SessionText.h, and Grey's copy, GRIDE 2.0\src\
// Debug\SessionText.h) on fixed cases (WP3.2): gdb's own lines that the Debug pane drops - finish's "Run till exit from",
// a stop's address line, a place alone, a C++ name written out whole - and the program's lines it keeps (D22); the type in
// whatis's answer, and nothing for an error (D16); why there are no locals (D22); the C6747 machine F5 would start and
// the Start button's text (D22); a breakpoint's condition kept, dropped with its breakpoint and sent with it (D17,
// WP3.3). The lines marked "sim6747 1.15" are as Setup 1.10.39's sim6747 said them in a session on
// a cpp11 -g program (twice, poke, Rect::area). run.cmd builds it and runs it; it says each case that is wrong, and
// exits 1 if one is.
#using <System.dll>
#include "Services/SessionText.h"
#include "../../../../GRIDE 2.0/src/Debug/SessionText.h"
using namespace System;

static int wrong = 0, ran = 0;

static void Expect(String^ who, String^ what, String^ got, String^ want)
{
    ran++;
    if (String::Equals(got, want)) return;
    wrong++;
    Console::WriteLine("{0}: {1} gave [{2}], not [{3}]", who, what, got, want);
}

static String^ YesNo(bool b) { return b ? "echo" : "kept"; }

template <class GL, class CS, class BC>
static void Cases(String^ who)
{
    // ---- the debugger's own lines (D22): dropped ----
    array<String^>^ echoes = gcnew array<String^>{
        "Run till exit from #0  _ZL5twicei () at main.cpp:3",                          // sim6747 1.15, finish
        "Run till exit from #0  timer_isr () at main.c:32",
        "Run till exit from #0  _ZNK4Rect4areaEv () at main.cpp:2",                    // sim6747 1.15
        "0xc111036e in main () at main.cpp:17",                                         // sim6747 1.15, the stop after finish
        "0xc11103a6 in main () at main.cpp:18",
        "0xc0001234 in ?? ()",                                                          // no function, no source
        "0xc1110bb2 in main () at D:\\My Documents\\GRIDE3\\examples\\projects\\timer\\main.c:53",
        "_ZL5twicei () at main.cpp:3",                                                  // sim6747 1.15, step into
        "_Z4pokePii () at main.cpp:6",
        "poke () at main.c:8",
        "poke () at D:/My Documents/p/main.c:8",                                        // the path with its spaces
        "Rect::area() const () at main.cpp:2",                                          // a C++ name written out whole
        "twice(int) () at main.cpp:3",
        "biggest<int>(std::vector<int, std::allocator<int> > const&) () at main.cpp:20",
        "twice (v=9) at main.cpp:14",                                                   // gdb's own shape, with arguments
        "#0  main () at main.c:53",
        "#2  0xc1110354 in main () at main.c:53",
        "#3  0xc1100020 in __rts6x_start () at D:\\gra\\My Documents\\GRIDE3\\toolchain\\TI\\RTS6x\\src\\boot\\Startup.cpp:50",
        "#4  0xc1100020 in __rts6x_start ()",
        "#1  <interrupt>",
        "#0  nog ()",                                                                   // sim6747 1.15, a function built without -g
        "Run till exit from #0  nog ()",                                                // sim6747 1.15
        "#0  Rect::area() const ()",
        "Value returned is $1 = 18",                                                    // gdb's after a finish
        "  Run till exit from #0  put () at main.c:8  ",                                // spaces round it
    };
    for each (String^ e in echoes) Expect(who, "Echo [" + e + "]", YesNo(GL::Echo(e)), "echo");
    // ---- the program's lines: kept ----
    array<String^>^ kept = gcnew array<String^>{
        "10 10 2.5 bob 9",                                                              // sim6747 1.15, the program's printf
        "name? ",
        "tick 3",
        "caught too big",
        "Timer0 interrupts every 700 clocks, 10 times",
        "x = 5 (ok)",
        "#3 apples (red)",                                                              // a number sign, a bracket, no place
        "#3 apples (red) at the shop",
        "#1 entry (first) at the top",
        "0x1f",
        "0xc0001234",                                                                   // a pointer printed alone
        "0xc0001234 is the address",
        "Run the tests (3) at once",
        "result (x) at line 5",                                                         // no source's name with an extension
        "a (b) at c:5",
        "Running till exit",
        "",
        "   ",
    };
    for each (String^ k in kept) Expect(who, "Echo [" + k + "]", YesNo(GL::Echo(k)), "kept");
    Expect(who, "Echo nullptr", YesNo(GL::Echo(nullptr)), "kept");

    // ---- whatis's answer (D16): the type as it is, nothing for an error ----
    String^ m = "<<gride-done>>";
    Expect(who, "TypeIn int", GL::TypeIn("type = int\n" + m + "\n", m), "int");                                  // sim6747 1.15
    Expect(who, "TypeIn double CRLF", GL::TypeIn("type = double\r\n" + m + "\r\n", m), "double");
    Expect(who, "TypeIn char [8]", GL::TypeIn("type = char [8]\n" + m, m), "char [8]");                            // sim6747 1.15
    Expect(who, "TypeIn struct", GL::TypeIn("type = struct Rect\n", m), "struct Rect");                          // sim6747 1.15
    Expect(who, "TypeIn pointer", GL::TypeIn("type = int *\n", m), "int *");                                     // sim6747 1.15
    Expect(who, "TypeIn const pointer", GL::TypeIn("type = const struct Rect *\n", m), "const struct Rect *");   // sim6747 1.15
    Expect(who, "TypeIn a C++ type", GL::TypeIn("type = std::vector<int, std::allocator<int> >\n", m), "std::vector<int, std::allocator<int> >");
    Expect(who, "TypeIn a reference", GL::TypeIn("type = const Rect &\n", m), "const Rect &");
    Expect(who, "TypeIn with the prompt", GL::TypeIn("(gdb) type = unsigned int\n(gdb) " + m + "\n", m), "unsigned int");
    Expect(who, "TypeIn after a warning", GL::TypeIn("warning: the frame is not the stop's\ntype = long\n", m), "long");
    Expect(who, "TypeIn no symbol", GL::TypeIn("No symbol \"nosuch\" in current context.\n" + m + "\n", m), "");   // sim6747 1.15
    Expect(who, "TypeIn no name", GL::TypeIn("No symbol \"\" in current context.\n", m), "");                       // sim6747 1.15
    Expect(who, "TypeIn undefined", GL::TypeIn("Undefined command: \"whatis\".  Try \"help\".\n", m), "");
    Expect(who, "TypeIn no frame", GL::TypeIn("No frame selected.\n", m), "");
    Expect(who, "TypeIn empty type", GL::TypeIn("type = \n", m), "");
    Expect(who, "TypeIn the marker alone", GL::TypeIn(m + "\n", m), "");
    Expect(who, "TypeIn nothing", GL::TypeIn("", m), "");
    Expect(who, "TypeIn nullptr", GL::TypeIn(nullptr, m), "");
    Expect(who, "TypeIn no marker given", GL::TypeIn("type = int\n", nullptr), "int");

    // ---- why there are no locals (D22) ----
    String^ none = "no locals: sim6747 has no variable information for this function - its code was built without -g (the runtime's, or another compiler's)";
    Expect(who, "NoLocalsWhy no info", GL::NoLocalsWhy("No symbol table info available.\n" + m + "\n", "sim6747"), none);
    Expect(who, "NoLocalsWhy vm6747", GL::NoLocalsWhy("No symbol table info available.\n", "vm6747"),
           "no locals: vm6747 has no variable information for this function - its code was built without -g (the runtime's, or another compiler's)");
    Expect(who, "NoLocalsWhy no backend", GL::NoLocalsWhy("No symbol table info available.\n", nullptr)->StartsWith("no locals: the debugger has") ? "yes" : "no", "yes");
    Expect(who, "NoLocalsWhy No locals.", GL::NoLocalsWhy("No locals.\n" + m + "\n", "sim6747"), "");
    Expect(who, "NoLocalsWhy some", GL::NoLocalsWhy("a = 5\nd = 2.5\n", "sim6747"), "");
    Expect(who, "NoLocalsWhy nothing", GL::NoLocalsWhy("", "sim6747"), "");
    Expect(who, "NoLocalsWhy nullptr", GL::NoLocalsWhy(nullptr, "sim6747"), "");
    Expect(who, "NoLocalsWhy no emulator words", GL::NoLocalsWhy("No symbol table info available.\n", "sim6747")->Contains("the emulator has none") ? "yes" : "no", "no");

    // ---- the C6747 machine F5 would start, and the Start button (D22) ----
    Expect(who, "Backend auto, simulator here", CS::Backend("auto", true, "sim6747", "vm6747"), "sim6747");
    Expect(who, "Backend auto, no simulator", CS::Backend("auto", false, "sim6747", "vm6747"), "vm6747");
    Expect(who, "Backend sim6747, here", CS::Backend("sim6747", true, "sim6747", "vm6747"), "sim6747");
    Expect(who, "Backend sim6747, not here", CS::Backend("sim6747", false, "sim6747", "vm6747"), "vm6747");
    Expect(who, "Backend vm6747, simulator here", CS::Backend("vm6747", true, "sim6747", "vm6747"), "vm6747");
    Expect(who, "Backend VM6747 spaced", CS::Backend(" VM6747 ", true, "sim6747", "vm6747"), "vm6747");
    Expect(who, "Backend no names", CS::Backend(nullptr, true, nullptr, nullptr), "sim6747");
    Expect(who, "Backend no names, no simulator", CS::Backend("", false, "", ""), "vm6747");
    Expect(who, "StartText Windows", CS::StartText(false, false, nullptr, nullptr), "Start");
    Expect(who, "StartText Windows at a stop", CS::StartText(false, true, nullptr, nullptr), "Continue");
    Expect(who, "StartText C6747 next sim6747", CS::StartText(true, false, nullptr, "sim6747"), "Start (sim6747)");
    Expect(who, "StartText C6747 next vm6747", CS::StartText(true, false, nullptr, "vm6747"), "Start (vm6747)");
    Expect(who, "StartText C6747 running vm6747", CS::StartText(true, false, "vm6747", "sim6747"), "Start (vm6747)");
    Expect(who, "StartText C6747 running sim6747", CS::StartText(true, false, "sim6747", "vm6747"), "Start (sim6747)");
    Expect(who, "StartText C6747 at a stop", CS::StartText(true, true, "sim6747", nullptr), "Continue");
    Expect(who, "StartText C6747 nothing known", CS::StartText(true, false, nullptr, nullptr), "Start");

    // ---- a breakpoint's condition (D17, WP3.3) ----
    String^ main = "D:\\p\\c-bank\\main.c";
    Expect(who, "Key", BC::Key(main, 22), "D:\\p\\c-bank\\main.c|22");
    Expect(who, "Key no file", BC::Key(nullptr, 3), "|3");
    String^ file; int line;
    Expect(who, "Split", BC::Split(BC::Key(main, 22), file, line) ? file + "@" + line : "no", main + "@22");
    Expect(who, "Split a path with a bar", BC::Split("a|b.c|7", file, line) ? file + "@" + line : "no", "a|b.c@7");
    Expect(who, "Split no line", BC::Split("main.c|", file, line) ? "yes" : "no", "no");
    Expect(who, "Split line 0", BC::Split("main.c|0", file, line) ? "yes" : "no", "no");
    Expect(who, "Split a sign", BC::Split("main.c|+5", file, line) ? "yes" : "no", "no");
    Expect(who, "Split no file", BC::Split("|5", file, line) ? "yes" : "no", "no");
    Expect(who, "Split nullptr", BC::Split(nullptr, file, line) ? "yes" : "no", "no");
    Expect(who, "Clean", BC::Clean("  i == 7 "), "i == 7");
    Expect(who, "Clean lines", BC::Clean("i == 7 &&\r\n\tj > 2"), "i == 7 &&   j > 2");
    Expect(who, "Clean blank", BC::Clean(" \t "), "");
    Expect(who, "Clean nullptr", BC::Clean(nullptr), "");
    auto conditions = BC::Make();
    Expect(who, "Of none", BC::Of(conditions, main, 22), "");
    Expect(who, "Put", BC::Put(conditions, main, 22, " i == 7 ") ? "changed" : "same", "changed");
    Expect(who, "Of", BC::Of(conditions, main, 22), "i == 7");
    Expect(who, "Of the path in another case", BC::Of(conditions, "d:\\P\\C-BANK\\MAIN.C", 22), "i == 7");
    Expect(who, "Of another line", BC::Of(conditions, main, 23), "");
    Expect(who, "Cell", BC::Cell(conditions, main, 22), "i == 7");
    Expect(who, "Put the same", BC::Put(conditions, main, 22, "i == 7") ? "changed" : "same", "same");
    Expect(who, "Put another", BC::Put(conditions, main, 22, "alice.balance > 100.0") ? "changed" : "same", "changed");
    Expect(who, "Of another", BC::Of(conditions, main, 22), "alice.balance > 100.0");
    Expect(who, "Put none", BC::Put(conditions, main, 22, "  ") ? "changed" : "same", "changed");
    Expect(who, "Of taken away", BC::Of(conditions, main, 22), "");
    Expect(who, "Put none again", BC::Put(conditions, main, 22, nullptr) ? "changed" : "same", "same");
    Expect(who, "Put no map", BC::Put(nullptr, main, 22, "i") ? "changed" : "same", "same");
    Expect(who, "Of no map", BC::Of(nullptr, main, 22), "");
    // Prune: a condition goes with its breakpoint
    auto bps = gcnew System::Collections::Generic::Dictionary<String^, System::Collections::Generic::SortedSet<int>^>(StringComparer::OrdinalIgnoreCase);
    bps[main] = gcnew System::Collections::Generic::SortedSet<int>();
    bps[main]->Add(22); bps[main]->Add(30);
    BC::Put(conditions, main, 22, "i == 7");
    BC::Put(conditions, main, 30, "n > 1");
    BC::Put(conditions, main, 40, "stale");
    BC::Put(conditions, "D:\\p\\gone.c", 5, "x");
    Expect(who, "Prune", BC::Prune(conditions, bps).ToString(), "2");
    Expect(who, "Prune kept 22", BC::Of(conditions, main, 22), "i == 7");
    Expect(who, "Prune kept 30", BC::Of(conditions, main, 30), "n > 1");
    Expect(who, "Prune dropped 40", BC::Of(conditions, main, 40), "");
    bps[main]->Remove(30);
    Expect(who, "Prune after a toggle off", BC::Prune(conditions, bps).ToString(), "1");
    Expect(who, "Prune 30 gone", BC::Of(conditions, main, 30), "");
    bps[main]->Add(30);
    Expect(who, "Prune a breakpoint set again starts with none", BC::Of(conditions, main, 30), "");
    Expect(who, "Prune a path in another case", (BC::Put(conditions, "d:\\p\\c-bank\\MAIN.c", 30, "k"), BC::Prune(conditions, bps)).ToString(), "0");
    Expect(who, "Prune no breakpoints", BC::Prune(conditions, nullptr).ToString(), "2");
    Expect(who, "Prune no map", BC::Prune(nullptr, bps).ToString(), "0");
    // a file renamed takes its conditions with it
    auto moved = BC::Make();
    BC::Put(moved, main, 22, "i == 7");
    BC::Put(moved, main, 30, "n > 1");
    BC::Put(moved, "D:\\p\\other.c", 4, "k");
    Expect(who, "Rename", BC::Rename(moved, "d:\\p\\C-BANK\\main.c", "D:\\p\\c-bank\\bank.c").ToString(), "2");
    Expect(who, "Rename moved 22", BC::Of(moved, "D:\\p\\c-bank\\bank.c", 22), "i == 7");
    Expect(who, "Rename moved 30", BC::Of(moved, "D:\\p\\c-bank\\bank.c", 30), "n > 1");
    Expect(who, "Rename left the old name", BC::Of(moved, main, 22), "");
    Expect(who, "Rename left another file", BC::Of(moved, "D:\\p\\other.c", 4), "k");
    Expect(who, "Rename nothing of that name", BC::Rename(moved, "D:\\p\\none.c", "D:\\p\\x.c").ToString(), "0");
    Expect(who, "Rename no map", BC::Rename(nullptr, main, "x.c").ToString(), "0");
    // the command sent: toolchain.json's break and breakIf, filled with the file and line
    Expect(who, "Command none", BC::Command("bp `" + main + ":22`", "bp `" + main + ":22` if $(Condition)", ""), "bp `" + main + ":22`");
    Expect(who, "Command gride-dbg", BC::Command("bp `" + main + ":22`", "bp `" + main + ":22` if $(Condition)", "i == 7"), "bp `" + main + ":22` if i == 7");
    Expect(who, "Command sim6747", BC::Command("break " + main + ":22", "break " + main + ":22 if $(Condition)", " a == 25\n"), "break " + main + ":22 if a == 25");
    Expect(who, "Command gdb", BC::Command("break main.c:22", "break main.c:22 if $(Condition)", "(char)x == 'A'"), "break main.c:22 if (char)x == 'A'");
    Expect(who, "Command no breakIf", BC::Command("bp `main.c:22`", nullptr, "i == 7") == nullptr ? "none" : "some", "none");
    Expect(who, "Command no breakIf, no condition", BC::Command("bp `main.c:22`", "", "  "), "bp `main.c:22`");
    Expect(who, "Command a condition naming $(Line)", BC::Command("break m.c:5", "break m.c:5 if $(Condition)", "x == 1"), "break m.c:5 if x == 1");
}

int main(array<String^>^ args)
{
    Cases<Gride::Services::GdbLines, Gride::Services::C6747Session, Gride::Services::BreakConditions>("Black");
    Cases<Gride::GdbLines, Gride::C6747Session, Gride::BreakConditions>("Grey");
    Console::WriteLine("session-text: {0} of {1} cases as expected", ran - wrong, ran);
    return wrong > 0 ? 1 : 0;
}
