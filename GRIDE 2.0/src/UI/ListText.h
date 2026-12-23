// =============================================================================
//  ListText.h - the lists' order and their File column, apart from the window
//  so that a console harness tests it (WP2.10, the full-scale audit's I10).
//  Grey's copy: Black's UI\Panes\ListText.h in Grey's namespace, with Grey's
//  own two after it (WP2.10, I12).
//    ListOrder    how two cells compare: as text (case aside, the digits in a
//                 name by their value, a folder's \ before any other sign), as
//                 numbers, or as lines ("12", "12,5", "12:5"); an empty cell
//                 after every other, either way
//    ListSorter   the one column sorter every sortable list uses: a click on a
//                 header sorts by that column, a second click turns the order
//                 round; the header says which (an up or down triangle); a tie
//                 is settled by the list's own columns in turn
//    PlaceText    a path as the File column shows it: relative to the first
//                 project folder that holds it, else as written
//    OutputPlace  the place a line of Output names: the file runs to the last
//                 "(line[,col])" before the colon, so a path holding "(" opens
//    FindPattern  Find in Files' pattern: case, whole word, regular expression
// =============================================================================
#pragma once

namespace Gride
{

    // None: the header does nothing (a list whose order means something of its own)
    public enum class SortKind { None, Text, Number, Line };

    public ref class ListOrder abstract sealed
    {
    public:
        static bool Blank(System::String^ s) { return s == nullptr || s->Trim()->Length == 0; }

        // the kind's order, an empty cell last
        static int Compare(SortKind kind, System::String^ a, System::String^ b)
        {
            bool ea = Blank(a), eb = Blank(b);
            if (ea || eb) return ea == eb ? 0 : (ea ? 1 : -1);
            switch (kind)
            {
            case SortKind::Number: return Number(a, b);
            case SortKind::Line:   return Line(a, b);
            default:               return Text(a, b);
            }
        }

        // case aside; a run of digits by its value ("main2.c" before "main10.c"); \ and / before any other sign, so a
        // folder's files stay together ("src\b.c" before "src.old\a.c"); text equal so far by its characters
        static int Text(System::String^ a, System::String^ b)
        {
            int i = 0, j = 0;
            while (i < a->Length && j < b->Length)
            {
                wchar_t x = a[i], y = b[j];
                if (IsDigit(x) && IsDigit(y))
                {
                    int ei = i, ej = j;
                    while (ei < a->Length && IsDigit(a[ei])) ei++;
                    while (ej < b->Length && IsDigit(b[ej])) ej++;
                    int si = i, sj = j;
                    while (si < ei - 1 && a[si] == L'0') si++;      // the value's digits, zeros before it aside
                    while (sj < ej - 1 && b[sj] == L'0') sj++;
                    if (ei - si != ej - sj) return (ei - si) < (ej - sj) ? -1 : 1;
                    for (int k = 0; k < ei - si; k++)
                        if (a[si + k] != b[sj + k]) return a[si + k] < b[sj + k] ? -1 : 1;
                    i = ei; j = ej;
                    continue;
                }
                int rx = Rank(x), ry = Rank(y);
                if (rx != ry) return rx < ry ? -1 : 1;
                i++; j++;
            }
            if (i < a->Length || j < b->Length) return i < a->Length ? 1 : -1;
            int o = System::String::CompareOrdinal(a, b);
            return o == 0 ? 0 : (o < 0 ? -1 : 1);
        }

        // by value: whole, decimal, negative or 0x hex (' and ` between digits, as an address is shown); a cell that is no number after the numbers, by its text
        static int Number(System::String^ a, System::String^ b)
        {
            double x, y;
            bool ox = ToNumber(a, x), oy = ToNumber(b, y);
            if (ox && oy) return x < y ? -1 : (x > y ? 1 : 0);
            if (ox != oy) return ox ? -1 : 1;
            return Text(a, b);
        }

        // a line, with or without its column ("12", "12,5", "12:5"): the line, then the column; a cell that is no line
        // after the lines, by its text
        static int Line(System::String^ a, System::String^ b)
        {
            long long la, ca, lb, cb;
            bool oa = ToLine(a, la, ca), ob = ToLine(b, lb, cb);
            if (oa && ob)
            {
                if (la != lb) return la < lb ? -1 : 1;
                if (ca != cb) return ca < cb ? -1 : 1;
                return 0;
            }
            if (oa != ob) return oa ? -1 : 1;
            return Text(a, b);
        }

        static bool ToNumber(System::String^ s, double% v)
        {
            v = 0;
            System::String^ t = s->Trim()->Replace("'", "")->Replace("`", "");
            bool negative = t->StartsWith("-");
            System::String^ u = negative ? t->Substring(1) : t;
            if (u->StartsWith("0x", System::StringComparison::OrdinalIgnoreCase))
            {
                System::UInt64 h;
                if (u->Length < 3 || !System::UInt64::TryParse(u->Substring(2), System::Globalization::NumberStyles::AllowHexSpecifier,
                                                                System::Globalization::CultureInfo::InvariantCulture, h)) return false;
                v = negative ? -(double)h : (double)h;
                return true;
            }
            return System::Double::TryParse(t, System::Globalization::NumberStyles::AllowLeadingSign | System::Globalization::NumberStyles::AllowDecimalPoint,
                                            System::Globalization::CultureInfo::InvariantCulture, v);
        }

        static bool ToLine(System::String^ s, long long% line, long long% column)
        {
            line = 0; column = 0;
            System::String^ t = s->Trim();
            int i = 0;
            while (i < t->Length && IsDigit(t[i])) i++;
            if (i == 0 || i > 18) return false;
            line = System::Int64::Parse(t->Substring(0, i), System::Globalization::CultureInfo::InvariantCulture);
            if (i == t->Length) return true;
            if (t[i] != L',' && t[i] != L':') return false;
            int k = i + 1;
            while (k < t->Length && IsDigit(t[k])) k++;
            if (k == i + 1 || k != t->Length || k - i - 1 > 18) return false;
            column = System::Int64::Parse(t->Substring(i + 1), System::Globalization::CultureInfo::InvariantCulture);
            return true;
        }

    private:
        static bool IsDigit(wchar_t c) { return c >= L'0' && c <= L'9'; }
        static int Rank(wchar_t c)
        {
            if (c == L'\\' || c == L'/') return 0;
            return (int)System::Char::ToUpperInvariant(c) + 1;
        }
    };

    // -------------------------------------------------------------------------
    public ref class ListSorter : public System::Collections::IComparer
    {
    public:
        // a sorter alone, for the harness and for Attach
        ListSorter(array<SortKind>^ kinds, array<int>^ then)
        {
            this->kinds = kinds;
            this->then = then == nullptr ? gcnew array<int>(0) : then;
            column = -1;
            descending = false;
            list = nullptr;
            titles = nullptr;
        }

        // The list's headers become clickable; kinds says how each column sorts (None: its header does nothing), then the
        // columns that settle a tie, in turn. Until a header is clicked the rows keep the order they were added in.
        static ListSorter^ Attach(System::Windows::Forms::ListView^ lv, array<SortKind>^ kinds, array<int>^ then)
        {
            ListSorter^ s = gcnew ListSorter(kinds, then);
            s->list = lv;
            s->titles = gcnew array<System::String^>(lv->Columns->Count);
            for (int i = 0; i < lv->Columns->Count; i++) s->titles[i] = lv->Columns[i]->Text;
            lv->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Clickable;
            lv->ColumnClick += gcnew System::Windows::Forms::ColumnClickEventHandler(s, &ListSorter::OnColumnClick);
            return s;
        }

        property int Column { int get() { return column; } }
        property bool Descending { bool get() { return descending; } }

        // a header's click: that column ascending, or the order turned round when it is the column sorted by
        bool SortBy(int c)
        {
            if (c < 0 || c >= kinds->Length || kinds[c] == SortKind::None) return false;
            descending = c == column ? !descending : false;
            column = c;
            if (list != nullptr)
            {
                System::String^ mark = descending ? Down : Up;
                for (int i = 0; i < titles->Length && i < list->Columns->Count; i++)
                    list->Columns[i]->Text = i == column ? titles[i] + mark : titles[i];
                if (list->ListViewItemSorter != this) list->ListViewItemSorter = this;     // sorts
                else list->Sort();
            }
            return true;
        }

        virtual int Compare(System::Object^ x, System::Object^ y)
        {
            System::Windows::Forms::ListViewItem^ a = dynamic_cast<System::Windows::Forms::ListViewItem^>(x);
            System::Windows::Forms::ListViewItem^ b = dynamic_cast<System::Windows::Forms::ListViewItem^>(y);
            if (a == nullptr || b == nullptr || column < 0) return 0;
            int r = One(a, b, column, descending);
            for (int i = 0; r == 0 && i < then->Length; i++)
                if (then[i] != column && then[i] >= 0 && then[i] < kinds->Length) r = One(a, b, then[i], false);
            return r;
        }

        // the cell's text; a cell beyond the row's own is empty; a first cell with an icon and no text is the icon's
        // name (the Error List's "error", "warning", "info")
        static System::String^ Cell(System::Windows::Forms::ListViewItem^ it, int c)
        {
            if (c < 0 || c >= it->SubItems->Count) return System::String::Empty;
            System::String^ s = it->SubItems[c]->Text;
            if (c == 0 && ListOrder::Blank(s) && !System::String::IsNullOrEmpty(it->ImageKey)) return it->ImageKey;
            return s == nullptr ? System::String::Empty : s;
        }

        literal System::String^ Up = L" \u25B2";        // the header of the column sorted by: ascending
        literal System::String^ Down = L" \u25BC";      // descending

    private:
        array<SortKind>^ kinds;
        array<int>^ then;
        int column;
        bool descending;
        System::Windows::Forms::ListView^ list;
        array<System::String^>^ titles;

        // one column's order; an empty cell last either way round
        int One(System::Windows::Forms::ListViewItem^ a, System::Windows::Forms::ListViewItem^ b, int c, bool down)
        {
            System::String^ x = Cell(a, c);
            System::String^ y = Cell(b, c);
            bool ex = ListOrder::Blank(x), ey = ListOrder::Blank(y);
            if (ex || ey) return ex == ey ? 0 : (ex ? 1 : -1);
            SortKind k = kinds[c] == SortKind::None ? SortKind::Text : kinds[c];
            int r = ListOrder::Compare(k, x, y);
            return down ? -r : r;
        }

        void OnColumnClick(System::Object^ sender, System::Windows::Forms::ColumnClickEventArgs^ e) { SortBy(e->Column); }
    };

    // -------------------------------------------------------------------------
    public ref class PlaceText abstract sealed
    {
    public:
        // the path relative to folder when it lies in it ("src\main.c"); else as written; empty for none
        static System::String^ Relative(System::String^ path, System::String^ folder)
        {
            if (System::String::IsNullOrWhiteSpace(path)) return System::String::Empty;
            System::String^ rest;
            return Inside(path, folder, rest) ? rest : path;
        }

        // relative to the first of the folders that holds it; else as written
        static System::String^ Relative(System::String^ path, System::Collections::Generic::IEnumerable<System::String^>^ folders)
        {
            if (System::String::IsNullOrWhiteSpace(path)) return System::String::Empty;
            if (folders != nullptr)
                for each (System::String^ f in folders)
                {
                    System::String^ rest;
                    if (Inside(path, f, rest)) return rest;
                }
            return path;
        }

        // whether path lies in folder (case aside, / as \, "." and ".." read), and the rest of it after the folder
        static bool Inside(System::String^ path, System::String^ folder, System::String^% rest)
        {
            rest = nullptr;
            if (System::String::IsNullOrWhiteSpace(path) || System::String::IsNullOrWhiteSpace(folder)) return false;
            System::String^ p;
            System::String^ f;
            try
            {
                if (!System::IO::Path::IsPathRooted(path) || !System::IO::Path::IsPathRooted(folder)) return false;
                p = System::IO::Path::GetFullPath(path->Trim()->Replace(L'/', L'\\'));
                f = System::IO::Path::GetFullPath(folder->Trim()->Replace(L'/', L'\\'));
            }
            catch (System::Exception^) { return false; }      // text a path cannot hold ("<tools>\..."): as written
            if (!f->EndsWith("\\")) f = f + "\\";
            if (p->Length <= f->Length || !p->StartsWith(f, System::StringComparison::OrdinalIgnoreCase)) return false;
            rest = p->Substring(f->Length);
            return true;
        }
    };

    // -------------------------------------------------------------------------
    //  Grey's own: the place an Output line names, and Find in Files' pattern
    // -------------------------------------------------------------------------

    // The place a line of Grey's Output names, for a double-click or Enter on it (White's whereIs_): "file:line[:col]:" or
    // "file(line[,col]):", a diagnostic's or a Find in Files line's. The file runs to the last "(line[,col])" before the
    // colon, so a folder with a bracket of its own - "D:\work (old)\a.c(12,5):", "C:\Program Files (x86)\...\stdio.h(12):"
    // - is part of it, where the pattern stopped at the first "(" (I12). A relative file is taken from baseDir.
    public ref class OutputPlace abstract sealed
    {
    public:
        static bool Find(System::String^ text, System::String^ baseDir, System::String^% file, int% line, int% column)
        {
            file = System::String::Empty; line = 0; column = 0;
            if (System::String::IsNullOrEmpty(text)) return false;
            System::Text::RegularExpressions::Match^ m = pattern->Match(text);
            if (!m->Success) return false;
            System::String^ f = m->Groups["file"]->Value->Trim();
            int n;
            if (f->Length == 0 || !System::Int32::TryParse(m->Groups["line"]->Value, n) || n <= 0) return false;
            line = n;
            column = m->Groups["col"]->Success && System::Int32::TryParse(m->Groups["col"]->Value, n) && n > 0 ? n : 1;
            file = Absolute(f, baseDir);
            return true;
        }

        // as written when rooted, or when it is no path ("<tools>\...", which the window finds); else in baseDir
        static System::String^ Absolute(System::String^ file, System::String^ baseDir)
        {
            try
            {
                if (file->Length > 0 && !System::String::IsNullOrEmpty(baseDir) && !System::IO::Path::IsPathRooted(file))
                    return System::IO::Path::GetFullPath(System::IO::Path::Combine(baseDir, file));
            }
            catch (System::Exception^) { }
            return file;
        }

    private:
        // the leading blanks taken whole (?>\s*); the file the shortest text with no ':' after an optional drive, so it
        // ends at the first place a "(line[,col])" or ":line[:col]" is followed by its colon
        static initonly System::Text::RegularExpressions::Regex^ pattern = gcnew System::Text::RegularExpressions::Regex(
            "^(?>\\s*)(?<file>(?:[A-Za-z]:)?[^:]*?)(?::(?<line>\\d+)(?::(?<col>\\d+))?:|\\((?<line>\\d+)(?:,(?<col>\\d+))?\\)\\s*:)",
            System::Text::RegularExpressions::RegexOptions::CultureInvariant);
    };

    // What Find in Files looks for: the text as typed, or a regular expression; the case as asked or aside; a whole word
    // not part of a longer one - no letter, digit or _ just before or after it; text as typed that begins or ends with a
    // sign ("->next") is held only at its word end. Build throws ArgumentException for a regular expression that does
    // not parse, with .NET's reason.
    public ref class FindPattern abstract sealed
    {
    public:
        static System::Text::RegularExpressions::Regex^ Build(System::String^ what, bool matchCase, bool wholeWord, bool regex)
        {
            System::String^ p = regex ? what : System::Text::RegularExpressions::Regex::Escape(what);
            if (wholeWord && what->Length > 0)
            {
                bool head = regex || IsWord(what[0]), tail = regex || IsWord(what[what->Length - 1]);
                System::String^ before = "(?<!\\w)";
                System::String^ after = "(?!\\w)";
                p = System::String::Concat(head ? before : System::String::Empty, "(?:", p, System::String::Concat(")", tail ? after : System::String::Empty));
            }
            System::Text::RegularExpressions::RegexOptions o = System::Text::RegularExpressions::RegexOptions::CultureInvariant;
            if (!matchCase) o = o | System::Text::RegularExpressions::RegexOptions::IgnoreCase;
            return gcnew System::Text::RegularExpressions::Regex(p, o);
        }

        // the column (from 1) of the line's first match, 0 for none
        static int Column(System::Text::RegularExpressions::Regex^ re, System::String^ line)
        {
            System::Text::RegularExpressions::Match^ m = re->Match(line);
            return m->Success ? m->Index + 1 : 0;
        }

        static bool IsWord(wchar_t c) { return System::Char::IsLetterOrDigit(c) || c == L'_'; }

        // the options as the Find Results header says them after the text: "", or " (match case, whole word, regular expression)"
        static System::String^ Said(bool matchCase, bool wholeWord, bool regex)
        {
            System::Collections::Generic::List<System::String^>^ w = gcnew System::Collections::Generic::List<System::String^>();
            if (matchCase) w->Add("match case");
            if (wholeWord) w->Add("whole word");
            if (regex) w->Add("regular expression");
            return w->Count == 0 ? System::String::Empty : System::String::Concat(" (", System::String::Join(", ", w), ")");
        }
    };
}
