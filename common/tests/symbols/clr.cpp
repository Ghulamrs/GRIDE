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

// a configuration that leaves out the files whose names hold "test"
ref class LeavesOutTests {
public:
    static bool Builds(String^ path) { return IO::Path::GetFileName(path)->IndexOf("test", StringComparison::OrdinalIgnoreCase) < 0; }
};

static String^ Marks(System::Collections::Generic::List<GrideSymbols::EntryPoint^>^ m)
{
    String^ s = String::Empty;
    for each (GrideSymbols::EntryPoint^ e in m) s += (s->Length > 0 ? ", " : "") + IO::Path::GetFileName(e->File) + ":" + e->Line + (e->Built ? "" : " (not built)");
    return s->Length > 0 ? s : "none";
}

// **Which file holds main** (the project tree's mark, 2026-12-17): ProjectSymbols::EntryPoints over projects of a few
// files each, their texts given as an editor gives them - nothing on disk
static void EntryPoints()
{
    typedef System::Collections::Generic::List<GrideSymbols::EntryPoint^> Marks_t;
    String^ dir = IO::Path::Combine(IO::Path::GetTempPath(), "gride-entry");
    String^ app = IO::Path::Combine(dir, "app.c");
    String^ util = IO::Path::Combine(dir, "util.c");
    String^ util_h = IO::Path::Combine(dir, "util.h");
    String^ prog = IO::Path::Combine(dir, "prog.cpp");
    String^ test = IO::Path::Combine(dir, "test_main.c");
    String^ win = IO::Path::Combine(dir, "winapp.cpp");
    GrideSymbols::ProjectSymbols^ s = gcnew GrideSymbols::ProjectSymbols();
    s->SetText(app, "#include \"util.h\"\n\nint main(void)\n{\n    return twice(21) - 42;\n}\n");
    s->SetText(util, "#include \"util.h\"\nint twice(int x) { return 2 * x; }\n");
    s->SetText(util_h, "int main(void);\nint twice(int x);\n");

    // one main
    Marks_t^ m = s->EntryPoints(gcnew array<String^>{ app, util, util_h }, nullptr, "Debug", false);
    Expect(m->Count == 1 && m[0]->File == app && m[0]->Line == 3 && m[0]->Column == 4 && m[0]->Name == "main" && m[0]->Built &&
           m[0]->Tip == "main() at line 3 - where the program starts", "one main: " + Marks(m) + " - " + (m->Count > 0 ? m[0]->Tip : ""));
    Expect(GrideSymbols::EntryPoint::Of(m, app->Replace(L'\\', L'/')->ToUpperInvariant()) == m[0] && GrideSymbols::EntryPoint::Of(m, util) == nullptr,
           "the mark found by its file, in any case and with either slash");

    // main in a .cpp
    s->SetText(prog, "#include <cstdio>\nnamespace { int helper() { return 1; } }\n\nint main(int argc, char **argv)\n{\n    return helper();\n}\n");
    m = s->EntryPoints(gcnew array<String^>{ prog }, nullptr, "Debug", false);
    Expect(m->Count == 1 && m[0]->File == prog && m[0]->Line == 4, "main in a .cpp: " + Marks(m));

    // a declaration only - util.h's prototype - and a call are not a definition
    s->SetText(util, "#include \"util.h\"\nint twice(int x) { return 2 * x; }\nint again(void) { return main(); }\n");
    m = s->EntryPoints(gcnew array<String^>{ util, util_h }, nullptr, "Debug", false);
    Expect(m->Count == 0, "a prototype and a call, no definition: " + Marks(m));

    // two mains, both built: each marked, and the tip says the link will find two
    m = s->EntryPoints(gcnew array<String^>{ app, util, util_h, prog }, nullptr, "Debug", false);
    Expect(m->Count == 2 && m[0]->File == app && m[1]->File == prog && m[0]->Built && m[1]->Built &&
           m[0]->Tip->Contains("Debug builds 2 files") && m[0]->Tip->Contains("more than one"), "two mains: " + Marks(m) + " - " + (m->Count > 0 ? m[0]->Tip : ""));

    // a main in a file the configuration leaves out: marked too, after the one it builds, and the tips say which
    s->SetText(test, "int main(void) { return 0; }\n");
    GrideSymbols::BuiltFile^ release = gcnew GrideSymbols::BuiltFile(&LeavesOutTests::Builds);
    m = s->EntryPoints(gcnew array<String^>{ test, app, util, util_h }, release, "Release", false);
    Expect(m->Count == 2 && m[0]->File == app && m[0]->Built && m[1]->File == test && !m[1]->Built,
           "a main in a file Release leaves out: " + Marks(m));
    Expect(m->Count == 2 && m[0]->Tip == "main() at line 3 - where the program starts: of the 2 files that define an entry point, Release builds this one" &&
           m[1]->Tip == "main() at line 1 - one of 2 files that define an entry point; Release does not build this one",
           "the tips: " + (m->Count == 2 ? m[0]->Tip + " | " + m[1]->Tip : ""));
    m = s->EntryPoints(gcnew array<String^>{ test, util }, release, "Release", false);
    Expect(m->Count == 1 && !m[0]->Built && m[0]->Tip == "main() at line 1 - but Release does not build this file", "only a left-out main: " + (m->Count > 0 ? m[0]->Tip : ""));

    // a library project has no mark, whatever its files hold
    m = s->EntryPoints(gcnew array<String^>{ app, util }, nullptr, "Debug", true);
    Expect(m->Count == 0, "a library: " + Marks(m));

    // Windows' entry points; a method named main, a static main and TI's c_int00 are none
    s->SetText(win, "#include <windows.h>\nstruct App { int main(); };\nint App::main() { return 0; }\nstatic int main(void) { return 1; }\n"
                    "void c_int00(void) { }\nint WINAPI WinMain(HINSTANCE i, HINSTANCE p, LPSTR c, int n)\n{\n    return 0;\n}\n");
    m = s->EntryPoints(gcnew array<String^>{ win }, nullptr, "Debug", false);
    Expect(m->Count == 1 && m[0]->Name == "WinMain" && m[0]->Line == 6 && m[0]->Tip->StartsWith("WinMain() at line 6"), "WinMain counts, App::main, a static main and c_int00 do not: " + Marks(m));

    // a main in a file of no project (one opened on its own) is not this project's
    m = s->EntryPoints(gcnew array<String^>{ util, util_h }, nullptr, "Debug", false);
    Expect(m->Count == 0, "the project's own files only: " + Marks(m));

    // the mark follows an edit: main typed into util.c, then taken out of app.c
    Marks_t^ before = s->EntryPoints(gcnew array<String^>{ app, util, util_h }, nullptr, "Debug", false);
    int changes = s->Changes;
    Expect(s->SetText(util, "int twice(int x) { return 2 * x; }\n\nint main(void) { return twice(0); }\n") && s->Changes != changes, "main typed into util.c changes the index");
    m = s->EntryPoints(gcnew array<String^>{ app, util, util_h }, nullptr, "Debug", false);
    Expect(m->Count == 2 && !GrideSymbols::EntryPoint::Same(before, m), "and it is marked: " + Marks(m));
    s->SetText(app, "int unused(void) { return 0; }\n");
    m = s->EntryPoints(gcnew array<String^>{ app, util, util_h }, nullptr, "Debug", false);
    Expect(m->Count == 1 && m[0]->File == util && m[0]->Line == 3 && m[0]->Tip == "main() at line 3 - where the program starts", "app.c's main taken out: " + Marks(m));
    Expect(GrideSymbols::EntryPoint::Same(m, s->EntryPoints(gcnew array<String^>{ util, app }, nullptr, "Debug", false)), "asked again, the same marks");
}

// a made-up list of references: n lines of one file
static System::Collections::Generic::List<GrideSymbols::Reference^>^ Lines(int n)
{
    System::Collections::Generic::List<GrideSymbols::Reference^>^ rows = gcnew System::Collections::Generic::List<GrideSymbols::Reference^>();
    for (int i = 0; i < n; ++i)
    {
        GrideSymbols::Reference^ r = gcnew GrideSymbols::Reference();
        r->File = "C:\\work\\long.c";
        r->Line = i + 1;
        rows->Add(r);
    }
    return rows;
}

// whether a menu's list has its scroll arrows: Windows Forms keeps that to itself, so it is read by name
static bool Scrolls(System::Windows::Forms::ToolStripDropDown^ list)
{
    Reflection::PropertyInfo^ p = System::Windows::Forms::ToolStripDropDownMenu::typeid->GetProperty("RequiresScrollButtons",
        Reflection::BindingFlags::NonPublic | Reflection::BindingFlags::Instance);
    return p != nullptr && safe_cast<bool>(p->GetValue(list, nullptr));
}

// how many handlers a control's MouseWheel holds
static int WheelHandlers(System::Windows::Forms::Control^ c)
{
    Reflection::FieldInfo^ key = System::Windows::Forms::Control::typeid->GetField("EventMouseWheel", Reflection::BindingFlags::NonPublic | Reflection::BindingFlags::Static);
    Reflection::PropertyInfo^ events = System::ComponentModel::Component::typeid->GetProperty("Events", Reflection::BindingFlags::NonPublic | Reflection::BindingFlags::Instance);
    if (key == nullptr || events == nullptr) return -1;
    Delegate^ d = safe_cast<System::ComponentModel::EventHandlerList^>(events->GetValue(c, nullptr))[key->GetValue(nullptr)];
    return d == nullptr ? 0 : d->GetInvocationList()->Length;
}

static void Wheel(System::Windows::Forms::ToolStripDropDown^ list, int delta)
{
    GrideSymbols::ProjectSymbols::OnMenuWheel(list, gcnew System::Windows::Forms::MouseEventArgs(System::Windows::Forms::MouseButtons::None, 0, 0, 0, delta));
}

// **A long list of references** (the user, 2026-12-23: one longer than the screen "showed it statically, may show a
// scroll-able list, showing all the occurences"): every line has its row up to MaxMenuRows, the submenu is held to a
// part of the screen's height so that it has the menu's scroll arrows, and the mouse wheel moves it - as far as its
// ends, and not at all where the list fits. The list is given a handle and laid out; it is never shown.
static void LongList()
{
    System::Windows::Forms::ToolStripMenuItem^ menu = gcnew System::Windows::Forms::ToolStripMenuItem("References");
    GrideSymbols::ProjectSymbols::FillMenu(menu, Lines(500), "long: 500 lines in 1 file", nullptr);
    System::Windows::Forms::ToolStripItemCollection^ rows = menu->DropDownItems;
    int enabled = 0;
    for each (System::Windows::Forms::ToolStripItem^ i in rows) if (i->Enabled) ++enabled;
    Expect(rows->Count == 500 && enabled == 500 && rows[499]->Text == "long.c   line 500", "500 lines: " + enabled + " rows, the last " + rows[rows->Count - 1]->Text);

    System::Windows::Forms::ToolStripDropDown^ list = menu->DropDown;
    int screen = System::Windows::Forms::Screen::FromPoint(System::Windows::Forms::Cursor::Position)->WorkingArea.Height;
    System::Drawing::Size most = list->MaximumSize;
    Expect(most.Width == 0 && most.Height > 0 && most.Height < screen, "the list is held to " + most.Height + " of the screen's " + screen + " pixels");
    IntPtr h = list->Handle;
    list->PerformLayout();
    Expect(!list->Visible && list->Height > 0 && list->Height <= most.Height && Scrolls(list), "laid out it is " + list->Height + " high, with the menu's scroll arrows");

    // the wheel: Windows' count of rows a notch, back again, and no further than the top
    int row = rows[1]->Bounds.Top - rows[0]->Bounds.Top, top = rows[0]->Bounds.Top;
    int lines = System::Windows::Forms::SystemInformation::MouseWheelScrollLines;
    if (lines < 1 || lines > 20) lines = 3;
    Wheel(list, -120);
    Expect(row > 0 && rows[0]->Bounds.Top == top - lines * row, "a notch of the wheel moves it " + lines + " rows: the first row from " + top + " to " + rows[0]->Bounds.Top);
    Wheel(list, 120);
    int back = rows[0]->Bounds.Top;
    Wheel(list, 120);
    Expect(back == top && rows[0]->Bounds.Top == top, "a notch back and it is at the top, where another leaves it");
    // a touchpad's parts of a notch add up to rows
    for (int i = 0; i < 12; ++i) Wheel(list, -10);
    Expect(rows[0]->Bounds.Top == top - lines * row, "twelve twelfths of a notch, one after another, are a notch: " + rows[0]->Bounds.Top);

    // the same parent filled again: at its top again, the wheel's handler there once; and the wheel stops at the end
    GrideSymbols::ProjectSymbols::FillMenu(menu, Lines(100), "long: 100 lines in 1 file", nullptr);
    list->PerformLayout();
    Expect(WheelHandlers(list) == 1, "filled twice, the list holds the wheel's handler once: " + WheelHandlers(list));
    Expect(rows->Count == 100 && rows[0]->Bounds.Top == top && Scrolls(list), "filled again it starts at its top: " + rows[0]->Bounds.Top);
    for (int i = 0; i < 100; ++i) Wheel(list, -120);
    System::Drawing::Rectangle seen = list->DisplayRectangle, last = rows[99]->Bounds;
    Expect(last.Top >= seen.Top && last.Bottom <= seen.Bottom && last.Bottom > seen.Bottom - 2 * row,
           "the wheel stops at the end, the last row the lowest in sight: " + last.Top + " to " + last.Bottom + " of " + seen.Top + " to " + seen.Bottom);

    // a list that fits has no arrows and the wheel leaves it alone
    GrideSymbols::ProjectSymbols::FillMenu(menu, Lines(5), "long: 5 lines in 1 file", nullptr);
    list->PerformLayout();
    int still = rows[0]->Bounds.Top;
    Wheel(list, -120);
    Expect(rows->Count == 5 && !Scrolls(list) && rows[0]->Bounds.Top == still && list->Height < most.Height, "5 lines: no arrows, and the wheel moves nothing");

    // more than MaxMenuRows: the rest in one greyed line; and filled in a moment (a row at a time laid out, 2,000 rows
    // took over a minute)
    System::Diagnostics::Stopwatch^ time = System::Diagnostics::Stopwatch::StartNew();
    GrideSymbols::ProjectSymbols::FillMenu(menu, Lines(2100), "long: 2100 lines in 1 file", nullptr);
    long long ms = time->ElapsedMilliseconds;
    Expect(GrideSymbols::ProjectSymbols::MaxMenuRows == 2000 && rows->Count == 2001 && rows[1999]->Enabled && rows[1999]->Text == "long.c   line 2000" &&
           !rows[2000]->Enabled && rows[2000]->Text == "... and 100 more lines", "2,100 lines: 2,000 rows and \"" + rows[rows->Count - 1]->Text + "\", greyed");
    Expect(ms < 5000, "and filled in " + ms + " ms");
    delete menu;
}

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
    // a keyword is no name: the right-click menus offer Go to Definition, Declaration and References on none (2026-12-22)
    Expect(GrideSymbols::ProjectSymbols::NameAt("    return total;", 6, start) == nullptr, "return is a keyword, no name");
    Expect(GrideSymbols::ProjectSymbols::NameAt("    return total;", 13, start) == "total", "total after return is a name");
    Expect(GrideSymbols::ProjectSymbols::NameAt("unsigned int sizeof_x;", 3, start) == nullptr &&
           GrideSymbols::ProjectSymbols::NameAt("unsigned int sizeof_x;", 15, start) == "sizeof_x", "unsigned no name, sizeof_x one");
    Expect(GrideSymbols::ProjectSymbols::IsKeyword("while") && GrideSymbols::ProjectSymbols::IsKeyword("struct") &&
           GrideSymbols::ProjectSymbols::IsKeyword("nullptr") && !GrideSymbols::ProjectSymbols::IsKeyword("main"), "the keywords");
    {
        String^ f; int l, c; String^ why;
        String^ t = "int main(void) { return 0; }";
        Expect(!s->GoToDefinition(t, t->IndexOf("return") + 2, calc, f, l, c, why) && why->Contains("keyword"), "F12 on return: " + why);
    }
    LongList();
    EntryPoints();
    Console::WriteLine(failures == 0 ? "clr: as expected" : "clr: " + failures + " failed");
    return failures == 0 ? 0 : 1;
}
