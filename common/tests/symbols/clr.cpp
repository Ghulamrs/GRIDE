// clr - common\Symbols.h as the outlooks use it: C++/CLI, its scanner compiled as native code inside a /clr program.
// Reads cases\ through ProjectSymbols - on a background thread, as an outlook does - and asks it what the editors ask.
// run.cmd builds and runs it after symbols.exe.
#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>          // the References submenu's items (Symbols.h's FillMenu)
#include "../../Symbols.h"

using namespace System;

// the outlook's header finder, for the test: one folder
ref class Folder {
public:
    String^ dir;
    Folder(String^ d) : dir(d) {}
    String^ Find(String^, String^ name) { String^ p = IO::Path::Combine(dir, name); return IO::File::Exists(p) ? p : nullptr; }
};

ref class Wait {
public:
    System::Threading::ManualResetEvent^ done;
    Wait() { done = gcnew System::Threading::ManualResetEvent(false); }
    void Done() { done->Set(); }
};

static int failures = 0;
static void Expect(bool ok, String^ what) { Console::WriteLine((ok ? "ok    " : "FAIL  ") + what); if (!ok) ++failures; }

int main(array<String^>^)
{
    String^ dir = IO::Path::GetFullPath("cases");
    String^ calc = IO::Path::Combine(dir, "calc.c");
    String^ header = IO::Path::Combine(dir, "calc.h");
    GrideSymbols::ProjectSymbols^ s = gcnew GrideSymbols::ProjectSymbols();

    // the project's files on a thread of their own, handed over on a window's thread
    System::Windows::Forms::Form^ form = gcnew System::Windows::Forms::Form();
    IntPtr h = form->Handle;   // a handle, so the hand-over can be made
    Wait^ w = gcnew Wait();
    s->ReadFilesInBackground(gcnew array<String^>{ calc, header, IO::Path::Combine(dir, "shapes.cpp") }, form, gcnew Action(w, &Wait::Done));
    // References while they are read (the user, 2026-12-16: the menu shows at once): a note in place of the list
    String^ earlyText = IO::File::ReadAllText(calc)->Replace("\r\n", "\n");
    String^ earlyName; String^ early;
    System::Collections::Generic::List<GrideSymbols::Reference^>^ pending = s->References(earlyText, earlyText->IndexOf("total += sum"), calc, earlyName, early);
    Expect(s->Reading && pending != nullptr && pending->Count == 0 && early->StartsWith("Still indexing"), "References while the project is read: " + early);
    System::Windows::Forms::ToolStripMenuItem^ waiting = gcnew System::Windows::Forms::ToolStripMenuItem("References");
    GrideSymbols::ProjectSymbols::FillMenu(waiting, pending, early, nullptr);
    Expect(waiting->Enabled && waiting->DropDownItems->Count == 1 && !waiting->DropDownItems[0]->Enabled && waiting->DropDownItems[0]->Text == early,
           "and the submenu says so, greyed");
    DateTime until = DateTime::Now.AddSeconds(10);
    while (!w->done->WaitOne(0) && DateTime::Now < until) System::Windows::Forms::Application::DoEvents();
    Expect(w->done->WaitOne(0) && s->Files == 3 && !s->Reading, "three files read in the background: " + s->Files);

    Expect(s->Classify("sum", calc, 21) == GrideSymbols::SymbolClass::Local, "sum is a local on line 21");
    Expect(s->Classify("total", calc, 21) == GrideSymbols::SymbolClass::Global, "total is a global");
    Expect(s->Classify("mean", calc, 52) == GrideSymbols::SymbolClass::Function, "mean is a function");
    Expect(s->Classify("printf", calc, 53) == GrideSymbols::SymbolClass::None, "printf is not the project's");

    String^ file; String^ what; int line, column;
    Expect(s->Definition("add", calc, 53, false, file, line, column, what) && file == calc && line == 18 && column == 4, "add from main goes to its definition, calc.c 18:4 - " + what);
    Expect(s->Definition("add", calc, 18, false, file, line, column, what) && file == header && line == 5, "on the definition it goes to the prototype in calc.h - " + what);

    // the file as typed: a local named a moment ago
    String^ typed = IO::File::ReadAllText(calc)->Replace("int sum = a + b;", "int sum = a + b; int fresh = sum;");
    s->SetText(calc, typed);
    Expect(s->Classify("fresh", calc, 20) == GrideSymbols::SymbolClass::Local, "fresh, typed on line 20, is a local");

    // as the editors ask: a member after '->', a call, Go to Definition from a text and a character
    String^ review = IO::Path::Combine(dir, "review.c");
    s->ReadFile(review);
    String^ text = IO::File::ReadAllText(review)->Replace("\r\n", "\n");
    int at = text->IndexOf("p->count") + 3;
    Expect(s->ColourOf(text, at, "count", review, 12) == GrideSymbols::SymbolClass::None, "p->count: a member, not a global's colour");
    int call = text->IndexOf("use(&cfg)");
    Expect(s->ColourOf(text, call, "use", review, 10) == GrideSymbols::SymbolClass::Function, "use( is coloured as a call");
    String^ message;
    Expect(s->GoToDefinition(text, text->IndexOf("argv[0]"), review, file, line, column, message) && line == 18 && column == 25,
           "F12 on argv goes to its parameter, 18:25 - " + message);
    Expect(!s->GoToDefinition(text, text->IndexOf("free("), review, file, line, column, message), "free is not the project's: " + message);
    // a file not of the project, closed: forgotten
    String^ lone = IO::Path::Combine(IO::Path::GetTempPath(), "gride-symbols-lone.c");
    s->SetText(lone, "int lonely_global;\n");
    Expect(s->Classify("lonely_global", calc, 5) == GrideSymbols::SymbolClass::Global, "an open file's global colours the project while it is open");
    s->Closed(lone);
    Expect(s->Classify("lonely_global", calc, 5) == GrideSymbols::SymbolClass::None, "and not once it is closed");
    // a project file closed unsaved: its disk's text again
    s->SetText(calc, typed);
    s->Closed(calc);
    Expect(s->Classify("fresh", calc, 20) == GrideSymbols::SymbolClass::None, "a project file closed unsaved is its disk's again");
    int changes = s->Changes;
    Expect(!s->SetText(calc, IO::File::ReadAllText(calc)) && s->Changes == changes, "the same text again changes nothing");

    // Go to Declaration: on the call, the prototype in calc.h; on the prototype, the definition
    String^ calcText = IO::File::ReadAllText(calc)->Replace("\r\n", "\n");
    Expect(s->GoToDeclaration(calcText, calcText->IndexOf("add(p.x"), calc, file, line, column, message) && file == header && line == 5,
           "Ctrl+F12 on add goes to its prototype, calc.h line 5 - " + message);
    // a header the project does not list, found as the outlook finds headers (an include folder of a board's)
    String^ board = IO::Path::Combine(IO::Path::GetTempPath(), "gride-symbols-board");
    IO::Directory::CreateDirectory(board);
    IO::File::WriteAllText(IO::Path::Combine(board, "evm_board.h"), "int evm_led_toggle(int led_no);\n");
    String^ user = IO::Path::Combine(IO::Path::GetTempPath(), "gride-symbols-user.c");
    String^ userText = "#include \"evm_board.h\"\nint main(void) { return evm_led_toggle(2); }\n";
    Folder^ finder = gcnew Folder(board);
    s->FindInclude = gcnew GrideSymbols::IncludeResolver(finder, &Folder::Find);
    Expect(s->GoToDefinition(userText, userText->IndexOf("evm_led_toggle(2"), user, file, line, column, message) &&
           IO::Path::GetFileName(file) == "evm_board.h" && line == 1, "F12 reaches a board's header through its #include - " + message);
    s->Closed(user);
    // a double-click's name: the whole of set_motor_speed, underscores and all
    int nameStart, nameLength;
    Expect(GrideSymbols::ProjectSymbols::NameSpan("  set_motor_speed(3);", 8, nameStart, nameLength) && nameStart == 2 && nameLength == 15,
           "a double-click on 'motor' selects set_motor_speed");
    Expect(!GrideSymbols::ProjectSymbols::NameSpan("a + b", 2, nameStart, nameLength), "and nothing on an operator");

    // References (2026-12-16): the uses of total, the file asked from first - from what the index holds, a use typed a
    // moment ago with them; and the right-click's submenu, a row a line
    String^ name;
    System::Collections::Generic::List<GrideSymbols::Reference^>^ refs = s->References(calcText, calcText->IndexOf("total += sum"), calc, name, message);
    Expect(refs != nullptr && refs->Count == 4 && refs[0]->File == calc && refs[0]->Line == 7 && refs[0]->Definition &&
           refs[1]->Line == 21 && refs[2]->Line == 51 && refs[3]->File == header && refs[3]->Line == 4 && refs[3]->Declaration,
           "References on total: calc.c 7, 21, 51 and calc.h 4 - " + message);
    String^ more = calcText->Replace("    return sum;", "    return sum + total;");
    refs = s->References(more, more->IndexOf("total += sum"), calc, name, message);
    Expect(refs != nullptr && refs->Count == 5 && refs[2]->Line == 22 && refs[2]->Column == 17, "a use typed and not saved is one of them - " + message);
    refs = s->References(more, more->IndexOf("sum;"), calc, name, message);
    Expect(refs != nullptr && refs->Count == 3 && refs[0]->Line == 20 && refs[2]->Line == 22, "a local's are its function's - " + message);
    System::Windows::Forms::ToolStripMenuItem^ menu = gcnew System::Windows::Forms::ToolStripMenuItem("References");
    GrideSymbols::ProjectSymbols::FillMenu(menu, refs, message, nullptr);
    Expect(menu->Enabled && menu->DropDownItems->Count == 3 && menu->DropDownItems[0]->Text == "calc.c   line 20   definition",
           "the submenu: " + (menu->DropDownItems->Count > 0 ? menu->DropDownItems[0]->Text : "nothing"));
    Expect(s->References("x = 10;", 5, calc, name, message) == nullptr, "nothing in a number - " + message);
    s->SetText(calc, calcText);

    int start;
    Expect(GrideSymbols::ProjectSymbols::WordAt("  total += sum;", 4, start) == "total" && start == 2, "the name at a character");
    Expect(GrideSymbols::ProjectSymbols::WordAt("x = 10;", 5, start) == nullptr, "no name in a number");
    Console::WriteLine(failures == 0 ? "clr: as expected" : "clr: " + failures + " failed");
    return failures == 0 ? 0 : 1;
}
