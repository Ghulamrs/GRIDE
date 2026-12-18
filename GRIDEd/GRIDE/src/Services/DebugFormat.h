// =============================================================================
//  DebugFormat.h - the text work of the Memory, Registers and Generated assembly
//  panes, apart from the window so that a console harness tests it (WP2.8, the
//  full-scale audit's D9 with I7, and D18 with I13). Grey's Debug\DebugFormat.h
//  is this file in Grey's namespace.
//    DebugAddress   an address typed in the Memory pane: 64-bit hex with or
//                   without the ' and ` separators; the address a debugger's
//                   value begins with; digits grouped in fours
//    RegisterText   a register's value as the Registers pane shows it: cdb's 16
//                   digits grouped, rflags decoded
//    AsmLines       the line of a generated .s where a source line's code
//                   begins, by the line marks the compilers write with -g
// =============================================================================
#pragma once

namespace Gride { namespace Services {

    public ref class DebugAddress abstract sealed
    {
    public:
        // "0x000000a6'b2fffb48", "000000a6`b2fffb48", "0x11800000", "11800000": hex of at most 16 digits, a separator
        // between two of them. Without 0x the text must begin with a decimal digit, as no C name does: "face" and
        // "add" are names, which the pane gives the debugger to evaluate
        static bool Parse(System::String^ text, System::UInt64% value)
        {
            value = 0;
            if (text == nullptr) return false;
            System::String^ t = text->Trim();
            if (t->StartsWith("0x", System::StringComparison::OrdinalIgnoreCase)) t = t->Substring(2);
            else if (t->Length == 0 || t[0] < L'0' || t[0] > L'9') return false;
            int digits = 0;
            System::UInt64 v = 0;
            for (int i = 0; i < t->Length; i++)
            {
                wchar_t c = t[i];
                if (c == L'\'' || c == L'`')
                {
                    if (i == 0 || i == t->Length - 1 || t[i - 1] == L'\'' || t[i - 1] == L'`') return false;
                    continue;
                }
                int d = HexDigit(c);
                if (d < 0 || ++digits > 16) return false;
                v = (v << 4) | (System::UInt64)d;
            }
            if (digits == 0) return false;
            value = v;
            return true;
        }

        // the address a debugger's value begins with: cdb's "0x000000a6`b2fffb48" (a pointer, &x), gdb's
        // "(int *) 0x80001234 <x>"; false when the value holds none before an aggregate, a text or a character
        // ("{...}", "\"...\"", "'a'") - the 0x in those is part of the value, not its address
        static bool InValue(System::String^ said, System::UInt64% address)
        {
            address = 0;
            if (System::String::IsNullOrEmpty(said)) return false;
            int at = said->IndexOf("0x", System::StringComparison::OrdinalIgnoreCase);
            if (at < 0) return false;
            if (at > 0 && said->IndexOfAny(gcnew array<wchar_t>{ L'{', L'"', L'\'', L'=' }, 0, at) >= 0) return false;
            int end = at + 2;
            while (end < said->Length && (HexDigit(said[end]) >= 0 || ((said[end] == L'`' || said[end] == L'\'') && end + 1 < said->Length && HexDigit(said[end + 1]) >= 0))) end++;
            return Parse(said->Substring(at, end - at), address);
        }

        // hex digits in fours from the right, "000000a6b2fffb48" -> "0000'00a6'b2ff'fb48"
        static System::String^ Grouped(System::String^ digits)
        {
            System::Text::StringBuilder^ b = gcnew System::Text::StringBuilder();
            for (int i = 0; i < digits->Length; i++)
            {
                if (i > 0 && (digits->Length - i) % 4 == 0) b->Append(L'\'');
                b->Append(digits[i]);
            }
            return b->ToString();
        }

        // a Memory pane row's address: 8 digits as before where the rows stay below 4 GB (the C6747's view is
        // unchanged), 16 in fours above ("0000'00A6'B2FF'FB48")
        static System::String^ RowAddress(System::UInt64 a, bool wide)
        {
            return wide ? Grouped(a.ToString("X16")) : a.ToString("X8");
        }

        // the Memory pane's address box after a start it chose itself: 0x and the digits in fours
        static System::String^ Typed(System::UInt64 a)
        {
            return "0x" + Grouped(a <= 0xFFFFFFFFull ? a.ToString("x8") : a.ToString("x16"));
        }

        static int HexDigit(wchar_t c)
        {
            if (c >= L'0' && c <= L'9') return c - L'0';
            if (c >= L'a' && c <= L'f') return c - L'a' + 10;
            if (c >= L'A' && c <= L'F') return c - L'A' + 10;
            return -1;
        }
    };

    public ref class RegisterText abstract sealed
    {
    public:
        // x86-64's flags register, as cdb (efl), gdb (eflags) and lldb (rflags) name it
        static bool IsFlags(System::String^ name)
        {
            return System::String::Compare(name, "efl", true) == 0 || System::String::Compare(name, "eflags", true) == 0 ||
                   System::String::Compare(name, "rflags", true) == 0;
        }

        // the flags set, by their Intel names, lowest bit first: "PF ZF IF"; "-" for none
        static System::String^ Flags(System::UInt32 f)
        {
            array<System::String^>^ names = { "CF", nullptr, "PF", nullptr, "AF", nullptr, "ZF", "SF", "TF", "IF", "DF", "OF" };
            System::Text::StringBuilder^ b = gcnew System::Text::StringBuilder();
            for (int bit = 0; bit < names->Length; bit++)
                if (names[bit] != nullptr && (f & (1u << bit)) != 0) { if (b->Length > 0) b->Append(L' '); b->Append(names[bit]); }
            return b->Length > 0 ? b->ToString() : "-";
        }

        // a value as the pane shows it: cdb's 16 hex digits grouped in fours, so that a cut column is never what is
        // read ("0000'00a6'b2ff'fb48"); the flags register with the flags set after it ("00000246  PF ZF IF"); any
        // other value - the C6747's 0x... - as the debugger said it
        static System::String^ Shown(System::String^ name, System::String^ value)
        {
            if (value == nullptr) return System::String::Empty;
            System::String^ v = value->Trim();
            System::String^ digits = v->StartsWith("0x", System::StringComparison::OrdinalIgnoreCase) ? v->Substring(2) : v;
            bool hex = digits->Length > 0 && digits->Length <= 16;
            for (int i = 0; hex && i < digits->Length; i++) hex = DebugAddress::HexDigit(digits[i]) >= 0;
            if (IsFlags(name) && hex)
            {
                System::UInt64 f = 0;
                DebugAddress::Parse("0x" + digits, f);
                return v + "  " + Flags((System::UInt32)f);
            }
            if (hex && digits->Length == 16) return v->Substring(0, v->Length - digits->Length) + DebugAddress::Grouped(digits);
            return v;
        }
    };

    public ref class AsmLines abstract sealed
    {
    public:
        // The index in `lines` (a generated .s) of the line mark where the code of `source`'s line `line` begins: the
        // first mark of that line - MASM's ".LINE n, f" under ".FILE f, "path"" (c90 and cpp11 for Windows), cl6x's
        // ".dwpsn file "path",line n,..." (the C6747), gas's ".loc f n" under ".file f "path"". A line with no mark
        // of its own (a declaration, a brace) gives the nearest marked line before it, its first mark. -1 when no
        // mark is of the file. A mark is of the file when it names its whole path, or, named by a relative path or
        // by its name alone, its name.
        static int Find(array<System::String^>^ lines, System::String^ source, int line)
        {
            if (lines == nullptr || System::String::IsNullOrEmpty(source) || line <= 0) return -1;
            System::Collections::Generic::Dictionary<int, System::String^>^ files = gcnew System::Collections::Generic::Dictionary<int, System::String^>();
            int best = -1, bestLine = 0;
            for (int i = 0; i < lines->Length; i++)
            {
                System::String^ t = lines[i]->Trim();
                if (t->Length < 5 || t[0] != L'.') continue;
                System::Text::RegularExpressions::Match^ m;
                System::String^ path = nullptr;
                int n = 0;
                if ((m = Mark(t, "^\\.(?:FILE|file)\\s+(\\d+)\\s*,?\\s*\"([^\"]*)\""))->Success)
                {
                    files[System::Int32::Parse(m->Groups[1]->Value)] = m->Groups[2]->Value;
                    continue;
                }
                if ((m = Mark(t, "^\\.LINE\\s+(\\d+)\\s*,\\s*(\\d+)"))->Success)
                {
                    n = System::Int32::Parse(m->Groups[1]->Value);
                    files->TryGetValue(System::Int32::Parse(m->Groups[2]->Value), path);
                }
                else if ((m = Mark(t, "^\\.loc\\s+(\\d+)\\s+(\\d+)"))->Success)
                {
                    n = System::Int32::Parse(m->Groups[2]->Value);
                    files->TryGetValue(System::Int32::Parse(m->Groups[1]->Value), path);
                }
                else if ((m = Mark(t, "^\\.dwpsn\\s+file\\s+\"([^\"]*)\"\\s*,\\s*line\\s+(\\d+)"))->Success)
                {
                    n = System::Int32::Parse(m->Groups[2]->Value);
                    path = m->Groups[1]->Value;
                }
                else continue;
                if (path == nullptr || n <= 0 || n > line || !SameFile(path, source)) continue;
                if (n == line) return i;
                if (n > bestLine) { bestLine = n; best = i; }
            }
            return best;
        }

        // the index of the next line mark after `at` - of any line, any file - where that line's code ends; the
        // number of lines when none follows
        static int NextMark(array<System::String^>^ lines, int at)
        {
            if (lines == nullptr) return 0;
            for (int i = at + 1; i < lines->Length; i++)
            {
                System::String^ t = lines[i]->TrimStart();
                if (t->StartsWith(".LINE ") || t->StartsWith(".loc ") || t->StartsWith(".loc\t") || t->StartsWith(".dwpsn")) return i;
            }
            return lines->Length;
        }

        static bool SameFile(System::String^ named, System::String^ source)
        {
            System::String^ a = named->Replace(L'/', L'\\');
            System::String^ b = source->Replace(L'/', L'\\');
            if (System::IO::Path::IsPathRooted(a))
            {
                try { return System::String::Compare(System::IO::Path::GetFullPath(a), System::IO::Path::GetFullPath(b), true) == 0; }
                catch (System::Exception^) { return System::String::Compare(a, b, true) == 0; }
            }
            return System::String::Compare(System::IO::Path::GetFileName(a), System::IO::Path::GetFileName(b), true) == 0;
        }

    private:
        static System::Text::RegularExpressions::Match^ Mark(System::String^ text, System::String^ pattern)
        {
            return System::Text::RegularExpressions::Regex::Match(text, pattern);
        }
    };
}}
