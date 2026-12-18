// list-text - the lists' order and File column (src\UI\Panes\ListText.h, and Grey's copy, GRIDE 2.0\src\UI\ListText.h)
// on fixed cases: the column sorter's three kinds - text, number, line - and its ties, both ways round, as the lists use
// them (I10); the File column's path relative to the project (I10); and Grey's own two (I12): the place a line of Output
// names, a path holding "(" among them, and Find in Files' pattern with case, whole word and regular expression. No
// window is made: the sorter is tried on rows sorted as the list sorts them. run.cmd builds it and runs it; it says each
// case that is wrong, and exits 1 if one is.
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "UI/Panes/ListText.h"
#include "../../../../GRIDE 2.0/src/UI/ListText.h"
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;

static int wrong = 0, ran = 0;

static void Expect(String^ who, String^ what, String^ got, String^ want)
{
    ran++;
    if (String::Equals(got, want)) return;
    wrong++;
    Console::WriteLine("{0}: {1} gave [{2}], not [{3}]", who, what, got, want);
}

static String^ Sign(int r) { return r < 0 ? "<" : (r > 0 ? ">" : "="); }

static ListViewItem^ Row(array<String^>^ cells)
{
    ListViewItem^ it = gcnew ListViewItem(cells[0]);
    for (int i = 1; i < cells->Length; i++) it->SubItems->Add(cells[i]);
    return it;
}

// the rows' first cells (or the column asked for) in the order the sorter gives, sorted as the list sorts
template <class SORTER>
static String^ Sorted(SORTER^ s, array<ListViewItem^>^ rows, int show)
{
    array<ListViewItem^>^ a = safe_cast<array<ListViewItem^>^>(rows->Clone());
    Array::Sort(a, s);
    List<String^>^ out = gcnew List<String^>();
    for each (ListViewItem^ it in a) out->Add(SORTER::Cell(it, show));
    return String::Join(" ", out);
}

template <class ORDER, class KIND, class SORTER, class PLACE>
static void Cases(String^ who)
{
    // text: case aside, digits by value, a folder's \ first, empty last
    Expect(who, "Text main2 main10", Sign(ORDER::Compare(KIND::Text, "main2.c", "main10.c")), "<");
    Expect(who, "Text Main.c main.c (case aside, then by character)", Sign(ORDER::Compare(KIND::Text, "Main.c", "main.c")), "<");
    Expect(who, "Text abc ABD", Sign(ORDER::Compare(KIND::Text, "abc", "ABD")), "<");
    Expect(who, "Text src\\b.c src.old\\a.c", Sign(ORDER::Compare(KIND::Text, "src\\b.c", "src.old\\a.c")), "<");
    Expect(who, "Text src/b.c src_x.c", Sign(ORDER::Compare(KIND::Text, "src/b.c", "src_x.c")), "<");
    Expect(who, "Text a007 a7 (zeros aside, then by character)", Sign(ORDER::Compare(KIND::Text, "a007", "a7")), "<");
    Expect(who, "Text a7 a07", Sign(ORDER::Compare(KIND::Text, "a7", "a07")), ">");
    Expect(who, "Text a a", Sign(ORDER::Compare(KIND::Text, "a", "a")), "=");
    Expect(who, "Text ab a", Sign(ORDER::Compare(KIND::Text, "ab", "a")), ">");
    Expect(who, "Text 99999999999999999999 100000000000000000000", Sign(ORDER::Compare(KIND::Text, "x99999999999999999999", "x100000000000000000000")), "<");
    Expect(who, "Text empty last", Sign(ORDER::Compare(KIND::Text, "", "zzz")), ">");
    Expect(who, "Text blank empty", Sign(ORDER::Compare(KIND::Text, "  ", "")), "=");
    // number
    Expect(who, "Number 9 10", Sign(ORDER::Compare(KIND::Number, "9", "10")), "<");
    Expect(who, "Number -3 2", Sign(ORDER::Compare(KIND::Number, "-3", "2")), "<");
    Expect(who, "Number 2.5 2.25", Sign(ORDER::Compare(KIND::Number, "2.5", "2.25")), ">");
    Expect(who, "Number 0x1F 30", Sign(ORDER::Compare(KIND::Number, "0x1F", "30")), ">");
    Expect(who, "Number 0x0000'00a6 0xa5", Sign(ORDER::Compare(KIND::Number, "0x0000'00a6", "0xa5")), ">");
    Expect(who, "Number 10 010", Sign(ORDER::Compare(KIND::Number, "10", "010")), "=");
    Expect(who, "Number ? after 5", Sign(ORDER::Compare(KIND::Number, "?", "5")), ">");
    Expect(who, "Number 0x after 5", Sign(ORDER::Compare(KIND::Number, "0x", "5")), ">");
    Expect(who, "Number empty after ?", Sign(ORDER::Compare(KIND::Number, "", "?")), ">");
    // line
    Expect(who, "Line 9 12", Sign(ORDER::Compare(KIND::Line, "9", "12")), "<");
    Expect(who, "Line 12,5 12,10", Sign(ORDER::Compare(KIND::Line, "12,5", "12,10")), "<");
    Expect(who, "Line 12:7 12,7", Sign(ORDER::Compare(KIND::Line, "12:7", "12,7")), "=");
    Expect(who, "Line 12 12,1", Sign(ORDER::Compare(KIND::Line, "12", "12,1")), "<");
    Expect(who, "Line 100 12,99", Sign(ORDER::Compare(KIND::Line, "100", "12,99")), ">");
    Expect(who, "Line 12a after 900", Sign(ORDER::Compare(KIND::Line, "12a", "900")), ">");
    Expect(who, "Line 12, after 900", Sign(ORDER::Compare(KIND::Line, "12,", "900")), ">");
    Expect(who, "Line empty last", Sign(ORDER::Compare(KIND::Line, "", "1")), ">");

    // the sorter as Find Results uses it: File (text), Line (line), Text (text); a tie by file, then line
    array<ListViewItem^>^ found = gcnew array<ListViewItem^>{
        Row(gcnew array<String^>{ "src\\main.c", "12", "int balance;" }),
        Row(gcnew array<String^>{ "lib\\main.c", "3", "balance = 0;" }),
        Row(gcnew array<String^>{ "src\\main.c", "2", "/* balance */" }),
        Row(gcnew array<String^>{ "src\\account10.c", "7", "return balance;" }),
        Row(gcnew array<String^>{ "src\\account9.c", "7", "Balance" }) };
    SORTER^ s = gcnew SORTER(gcnew array<KIND>{ KIND::Text, KIND::Line, KIND::Text }, gcnew array<int>{ 0, 1 });
    Expect(who, "Sorter column before a click", s->Column.ToString(), "-1");
    s->SortBy(0);
    Expect(who, "Sorter File up", Sorted(s, found, 1), "3 7 7 2 12");
    s->SortBy(0);
    Expect(who, "Sorter File down (lines still up)", Sorted(s, found, 1), "2 12 7 7 3");
    Expect(who, "Sorter File down said", s->Descending ? "down" : "up", "down");
    s->SortBy(1);
    Expect(who, "Sorter Line up (a tie by file)", Sorted(s, found, 0), "src\\main.c lib\\main.c src\\account9.c src\\account10.c src\\main.c");
    s->SortBy(2);
    Expect(who, "Sorter Text up", Sorted(s, found, 2), "/* balance */ Balance balance = 0; int balance; return balance;");
    s->SortBy(2);
    Expect(who, "Sorter Text down", Sorted(s, found, 2), "return balance; int balance; balance = 0; Balance /* balance */");
    Expect(who, "Sorter column 5 refused", s->SortBy(5) ? "yes" : "no", "no");
    Expect(who, "Sorter column -1 refused", s->SortBy(-1) ? "yes" : "no", "no");
    Expect(who, "Sorter kept its column", s->Column.ToString(), "2");

    // a list given the sorter (no window is made: the list has no handle): its headers clickable, no order until a
    // click, the header sorted by marked
    ListView^ lv = gcnew ListView();
    lv->Columns->Add("File"); lv->Columns->Add("Line");
    SORTER^ a = SORTER::Attach(lv, gcnew array<KIND>{ KIND::Text, KIND::Line }, nullptr);
    Expect(who, "Attach headers", lv->HeaderStyle.ToString(), "Clickable");
    Expect(who, "Attach no order yet", lv->ListViewItemSorter == nullptr ? "none" : "set", "none");
    a->SortBy(1);
    Expect(who, "Attach sorted by Line", String::Concat(lv->ListViewItemSorter == a ? "set " : "none ", lv->Columns[0]->Text, "|", lv->Columns[1]->Text), String::Concat("set File|Line", SORTER::Up));
    a->SortBy(1);
    Expect(who, "Attach Line turned round", String::Concat(lv->Columns[0]->Text, "|", lv->Columns[1]->Text), String::Concat("File|Line", SORTER::Down));
    a->SortBy(0);
    Expect(who, "Attach sorted by File", String::Concat(lv->Columns[0]->Text, "|", lv->Columns[1]->Text), String::Concat("File", SORTER::Up, "|Line"));
    delete lv;
    // the marks are the triangles U+25B2 and U+25BC after a blank, whatever the source file's code page
    Expect(who, "Up mark", String::Concat(SORTER::Up->Length, " ", ((int)SORTER::Up[0]).ToString("X4"), " ", ((int)SORTER::Up[1]).ToString("X4")), "2 0020 25B2");
    Expect(who, "Down mark", String::Concat(SORTER::Down->Length, " ", ((int)SORTER::Down[0]).ToString("X4"), " ", ((int)SORTER::Down[1]).ToString("X4")), "2 0020 25BC");

    // the Error List: a first cell with an icon and no text, a Code, a Description, a File and a Line; a None column
    array<ListViewItem^>^ errors = gcnew array<ListViewItem^>{
        Row(gcnew array<String^>{ "", "", "b", "src\\a.c", "20" }),
        Row(gcnew array<String^>{ "", "C2", "a", "", "" }),
        Row(gcnew array<String^>{ "", "", "c", "src\\a.c", "4" }),
        Row(gcnew array<String^>{ "", "C10", "d", "inc\\a.h", "9" }) };
    errors[0]->ImageKey = "warning"; errors[1]->ImageKey = "error"; errors[2]->ImageKey = "error"; errors[3]->ImageKey = "info";
    SORTER^ e = gcnew SORTER(gcnew array<KIND>{ KIND::Text, KIND::Text, KIND::None, KIND::Text, KIND::Line }, gcnew array<int>{ 3, 4, 2 });
    Expect(who, "Errors none column refused", e->SortBy(2) ? "yes" : "no", "no");
    e->SortBy(3);
    Expect(who, "Errors File up, no file last", Sorted(e, errors, 2), "d c b a");
    e->SortBy(3);
    Expect(who, "Errors File down, no file still last", Sorted(e, errors, 2), "c b d a");
    e->SortBy(1);
    Expect(who, "Errors Code up, no code last, then by file and line", Sorted(e, errors, 2), "a d c b");
    e->SortBy(0);
    Expect(who, "Errors by icon (error, info, warning)", Sorted(e, errors, 2), "c a d b");
    e->SortBy(4);
    Expect(who, "Errors Line up", Sorted(e, errors, 2), "c d b a");

    // the File column, relative to the project
    Expect(who, "Relative in", PLACE::Relative("D:\\work\\bank\\src\\main.c", "D:\\work\\bank"), "src\\main.c");
    Expect(who, "Relative folder with \\", PLACE::Relative("D:\\work\\bank\\main.c", "D:\\work\\bank\\"), "main.c");
    Expect(who, "Relative case aside", PLACE::Relative("d:\\WORK\\Bank\\Src\\main.c", "D:\\work\\bank"), "Src\\main.c");
    Expect(who, "Relative slashes", PLACE::Relative("D:/work/bank/lib/main.c", "D:\\work\\bank"), "lib\\main.c");
    Expect(who, "Relative dots", PLACE::Relative("D:\\work\\bank\\src\\..\\inc\\a.h", "D:\\work\\bank"), "inc\\a.h");
    Expect(who, "Relative bracket", PLACE::Relative("D:\\work (old)\\bank\\main.c", "D:\\work (old)\\bank"), "main.c");
    Expect(who, "Relative outside", PLACE::Relative("C:\\Program Files (x86)\\inc\\stdio.h", "D:\\work\\bank"), "C:\\Program Files (x86)\\inc\\stdio.h");
    Expect(who, "Relative a sibling, not inside", PLACE::Relative("D:\\work\\bank2\\main.c", "D:\\work\\bank"), "D:\\work\\bank2\\main.c");
    Expect(who, "Relative the folder itself", PLACE::Relative("D:\\work\\bank", "D:\\work\\bank"), "D:\\work\\bank");
    Expect(who, "Relative tools", PLACE::Relative("<tools>\\include\\stdio.h", "D:\\work\\bank"), "<tools>\\include\\stdio.h");
    Expect(who, "Relative relative path", PLACE::Relative("src\\main.c", "D:\\work\\bank"), "src\\main.c");
    Expect(who, "Relative no folder", PLACE::Relative("D:\\work\\bank\\main.c", (String^)nullptr), "D:\\work\\bank\\main.c");
    Expect(who, "Relative no path", PLACE::Relative((String^)nullptr, "D:\\work\\bank"), "");
    List<String^>^ folders = gcnew List<String^>(gcnew array<String^>{ "D:\\work", "D:\\elsewhere\\lib", "" });
    Expect(who, "Relative first folder", PLACE::Relative("D:\\work\\bank\\main.c", folders), "bank\\main.c");
    Expect(who, "Relative second folder", PLACE::Relative("D:\\elsewhere\\lib\\x.c", folders), "x.c");
    Expect(who, "Relative none of them", PLACE::Relative("E:\\x.c", folders), "E:\\x.c");
    // two main.c of two folders are told apart
    Expect(who, "Relative two main.c differ", PLACE::Relative("D:\\work\\bank\\src\\main.c", "D:\\work\\bank") + " " +
           PLACE::Relative("D:\\work\\bank\\test\\main.c", "D:\\work\\bank"), "src\\main.c test\\main.c");
}

// Grey's Output place: "file|line|col", or "none"
static String^ Place(String^ text, String^ baseDir)
{
    String^ f; int l, c;
    if (!Gride::OutputPlace::Find(text, baseDir, f, l, c)) return "none";
    return f + "|" + l + "|" + c;
}

static String^ Finds(String^ what, bool matchCase, bool word, bool regex, String^ line)
{
    try { return Gride::FindPattern::Column(Gride::FindPattern::Build(what, matchCase, word, regex), line).ToString(); }
    catch (ArgumentException^) { return "bad"; }
}

static void Grey()
{
    String^ who = "Grey";
    String^ base = "D:\\work\\bank";
    // the place a line of Output names: Find in Files' lines, the compilers', the linker's, paths holding "("
    Expect(who, "Place find line", Place("D:\\work\\bank\\main.c(12,5): int balance;", base), "D:\\work\\bank\\main.c|12|5");
    Expect(who, "Place find line in a folder with (", Place("D:\\work (old)\\bank\\main.c(12,5): int balance;", base), "D:\\work (old)\\bank\\main.c|12|5");
    Expect(who, "Place Program Files (x86)", Place("C:\\Program Files (x86)\\Windows Kits\\stdio.h(120): warning C4996: x", base), "C:\\Program Files (x86)\\Windows Kits\\stdio.h|120|1");
    Expect(who, "Place a (n) folder before it", Place("D:\\v(2)\\x(3)y\\a.c(4): t", base), "D:\\v(2)\\x(3)y\\a.c|4|1");
    Expect(who, "Place the last (line) before the colon", Place("D:\\a\\f(1).c(7,2): see (3): here", base), "D:\\a\\f(1).c|7|2");
    Expect(who, "Place text after holding (n):", Place("D:\\a\\b.c(9): call f(1): x", base), "D:\\a\\b.c|9|1");
    Expect(who, "Place gnu", Place("D:\\work\\bank\\account.c:11:5: error: x", base), "D:\\work\\bank\\account.c|11|5");
    Expect(who, "Place gnu line only", Place("account.c:11: note", base), "D:\\work\\bank\\account.c|11|1");
    Expect(who, "Place gnu in a folder with (", Place("D:\\work (old)\\a.c:3:1: warning: y", base), "D:\\work (old)\\a.c|3|1");
    Expect(who, "Place relative with (", Place("lib (v2)\\m.c(8): x", base), "D:\\work\\bank\\lib (v2)\\m.c|8|1");
    Expect(who, "Place leading blanks", Place("    src\\a.c(2,3): x", base), "D:\\work\\bank\\src\\a.c|2|3");
    Expect(who, "Place blanks before the colon", Place("a.c(2) : error A2008: x", base), "D:\\work\\bank\\a.c|2|1");
    Expect(who, "Place tools", Place("<tools>\\include\\stdio.h(5): x", base), "<tools>\\include\\stdio.h|5|1");
    Expect(who, "Place no base", Place("src\\a.c(2): x", nullptr), "src\\a.c|2|1");
    Expect(who, "Place none: a heading", Place("Find all \"balance\" in project c-bank", base), "none");
    Expect(who, "Place none: (x) is no line", Place("D:\\work (old)\\a.c: nothing", base), "none");
    Expect(who, "Place none: no colon after (n)", Place("D:\\a(12) b", base), "none");
    Expect(who, "Place none: line 0", Place("a.c(0): x", base), "none");
    Expect(who, "Place none: empty", Place("", base), "none");
    Expect(who, "Place none: a build line", Place("------ Build started: c-bank (Debug | Windows) ------", base), "none");
    // a long line with no place is quick (the pattern does not try every split of it)
    String^ longLine = gcnew String(L'(', 20000) + gcnew String(L' ', 20000);
    DateTime t0 = DateTime::Now;
    String^ got = Place(longLine, base);
    Expect(who, "Place none: 40000 signs, under a second", got + ((DateTime::Now - t0).TotalSeconds < 1 ? "" : " (slow)"), "none");

    // Find in Files' pattern: the column of the first match, 0 for none, "bad" for a pattern that does not parse
    Expect(who, "Find plain, case aside", Finds("balance", false, false, false, "  int Balance;"), "7");
    Expect(who, "Find match case", Finds("balance", true, false, false, "  int Balance; balance"), "16");
    Expect(who, "Find match case none", Finds("balance", true, false, false, "Balance"), "0");
    Expect(who, "Find whole word", Finds("bal", false, true, false, "balance bal_x bal"), "15");
    Expect(who, "Find whole word none", Finds("bal", false, true, false, "balance bal_x"), "0");
    Expect(who, "Find whole word sign first", Finds("->next", false, true, false, "p->next = 0"), "2");
    Expect(who, "Find whole word sign first, a longer word", Finds("->next", false, true, false, "p->nextOne"), "0");
    Expect(who, "Find text as typed: a dot", Finds("a.b", false, false, false, "axb a.b"), "5");
    Expect(who, "Find text as typed: brackets", Finds("f(1)", false, false, false, "x = f(1);"), "5");
    Expect(who, "Find regex", Finds("ba[lr]+ance", false, false, true, "x barance"), "3");
    Expect(who, "Find regex alternatives, whole word", Finds("ab|cd", false, true, true, "abc cd"), "5");
    Expect(who, "Find regex case", Finds("^Int", true, false, true, "int x"), "0");
    Expect(who, "Find regex bad", Finds("a(b", false, false, true, "a(b"), "bad");
    Expect(who, "Find said none", Gride::FindPattern::Said(false, false, false), "");
    Expect(who, "Find said all", Gride::FindPattern::Said(true, true, true), " (match case, whole word, regular expression)");
    Expect(who, "Find said word", Gride::FindPattern::Said(false, true, false), " (whole word)");
}

int main(array<String^>^ args)
{
    Cases<Gride::UI::ListOrder, Gride::UI::SortKind, Gride::UI::ListSorter, Gride::UI::PlaceText>("Black");
    Cases<Gride::ListOrder, Gride::SortKind, Gride::ListSorter, Gride::PlaceText>("Grey");
    Grey();
    Console::WriteLine("list-text: {0} of {1} cases as expected", ran - wrong, ran);
    return wrong > 0 ? 1 : 0;
}
