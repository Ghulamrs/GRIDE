// =============================================================================
//  SessionText.h - the words of a debugging session read and said apart from
//  the window, so that a console harness tests them (WP3.2, the full-scale
//  audit's D16, D22 and the toolbar's text). Grey's Debug\SessionText.h is this
//  file in Grey's namespace.
//    GdbLines        what a gdb-shaped session (sim6747 --run --debug, vm6747
//                    --debug, gdb) says of its own between the program's lines -
//                    finish's "Run till exit from ...", a stop's address line, a
//                    place alone - which the Debug pane does not show; the type
//                    whatis answers; why there are no locals to show
//    C6747Session    which of the C6747's machines a session would start on, and
//                    the Start button's text for it
//    BreakConditions a breakpoint's condition (WP3.3, D17): kept by file and
//                    line beside the breakpoints, dropped with its breakpoint,
//                    and the command that sends it with the breakpoint
// =============================================================================
#pragma once

namespace Gride { namespace Services {

    public ref class GdbLines abstract sealed
    {
    public:
        // a line of the debugger's own in a move's answer, which is not the program's (the full-scale audit's D22):
        //   "Run till exit from #0  twice () at main.cpp:3"        finish's echo
        //   "Value returned is $1 = 18"                            gdb's, after a finish
        //   "0xc1110bb2 in main () at main.c:17"                   a stop's address line, a stop not at a line's start
        //   "0xc0001234 in ?? ()"                                  the same where there is no source
        //   "#2  0x... in main () at main.c:53", "#1  <interrupt>" a frame line; "#0  nog ()" one with no source (two
        //                                                          spaces after the number, as gdb writes them)
        //   "poke () at D:/My Documents/p/main.c:8"                 a place alone, the path with its spaces
        //   "Rect::area() const () at main.cpp:2"                  the same with a C++ name as written out whole
        // The source line a step echoes ("17\t    int t = ...") and the stop lines ("Breakpoint 1, ...") are read
        // elsewhere. A program's own line in these shapes is very unlikely: a place needs a source's name with an
        // extension and a line number after " at ".
        static bool Echo(System::String^ line)
        {
            if (line == nullptr) return false;
            System::String^ bare = line->Trim();
            if (bare->Length == 0) return false;
            if (bare->StartsWith("Run till exit from ")) return true;
            if (bare->StartsWith("Value returned is $")) return true;
            if (Matches(bare, "^#\\d+\\s+<[^>]*>$")) return true;
            if (Matches(bare, "^#\\d+  \\S.* \\(.*\\)$")) return true;
            if (Matches(bare, "^#\\d+\\s+0x[0-9a-fA-F]+ in .+ \\(.*\\)( at .+:\\d+)?$")) return true;
            if (Matches(bare, "^(#\\d+\\s+)?\\S.* \\(.*\\) at .+\\.\\w+:\\d+$")) return true;
            if (Matches(bare, "^0x[0-9a-fA-F]+ in .+ \\(.*\\)( at .+:\\d+)?$")) return true;
            return false;
        }

        // the type in whatis's answer ("type = const struct Rect *"), the text as it is - a C++ type the shell
        // writes out whole ("std::vector<int>") too; "" for anything else: an error ("No symbol \"x\" in current
        // context."), an empty answer, a session that has gone. The prompt ("(gdb) ") and the marker line are
        // passed over.
        static System::String^ TypeIn(System::String^ said, System::String^ marker)
        {
            if (System::String::IsNullOrEmpty(said)) return System::String::Empty;
            for each (System::String^ raw in said->Split(L'\n'))
            {
                System::String^ line = raw->Trim();
                while (line->StartsWith("(gdb)")) line = line->Substring(5)->TrimStart();
                if (line->Length == 0 || (!System::String::IsNullOrEmpty(marker) && line == marker)) continue;
                if (line->StartsWith("type = ")) return line->Substring(7)->Trim();
                if (line == "type =") return System::String::Empty;
            }
            return System::String::Empty;
        }

        // why the Locals pane is empty, from what "info locals" said: the function has no variable information (code
        // built without -g - the runtime's, or another compiler's, cl6x's); "" when it has, but nothing is in scope
        // (the pane says that itself). backend: the session's machine (sim6747, vm6747) or debugger (gdb)
        static System::String^ NoLocalsWhy(System::String^ localsSaid, System::String^ backend)
        {
            if (System::String::IsNullOrEmpty(localsSaid) || !localsSaid->Contains("No symbol table info available")) return System::String::Empty;
            System::String^ who = System::String::IsNullOrEmpty(backend) ? "the debugger" : backend;
            return "no locals: " + who + " has no variable information for this function - its code was built without -g (the runtime's, or another compiler's)";
        }

    private:
        static bool Matches(System::String^ text, System::String^ pattern)
        {
            return System::Text::RegularExpressions::Regex::IsMatch(text, pattern);
        }
    };

    public ref class C6747Session abstract sealed
    {
    public:
        // the machine F5 starts a C6747 session on, as far as it is known before the build: the setting (Tools >
        // Options, TMS320C6747 debugger: auto, sim6747, vm6747; GRIDE_DEBUG_* over it), then whether the simulator is
        // beside GRIDE. A build that leaves no .out, or one without lines, still falls back to the emulator at F5
        // (DebuggerChoice::C6xBackend says why in the Debug pane)
        static System::String^ Backend(System::String^ setting, bool simulatorHere, System::String^ simName, System::String^ vmName)
        {
            System::String^ sim = System::String::IsNullOrEmpty(simName) ? "sim6747" : simName;
            System::String^ vm = System::String::IsNullOrEmpty(vmName) ? "vm6747" : vmName;
            System::String^ s = setting == nullptr ? System::String::Empty : setting->Trim();
            if (System::String::Compare(s, vm, true) == 0 || System::String::Compare(s, "vm6747", true) == 0) return vm;
            return simulatorHere ? sim : vm;
        }

        // the Start button: "Continue" at a stop; "Start" for a target that runs here; for the C6747 "Start (sim6747)"
        // or "Start (vm6747)" - the machine of the session running, or else the one F5 would start (Backend)
        static System::String^ StartText(bool c6747, bool inBreak, System::String^ running, System::String^ next)
        {
            if (inBreak) return "Continue";
            if (!c6747) return "Start";
            System::String^ machine = !System::String::IsNullOrEmpty(running) ? running : next;
            return System::String::IsNullOrEmpty(machine) ? "Start" : "Start (" + machine + ")";
        }
    };

    // A breakpoint's condition (WP3.3, the full-scale audit's D17): kept beside the breakpoints - which stay file ->
    // lines - by file and line, shown in the Breakpoints pane's Condition column, and sent with the breakpoint when
    // the session sets it: the session's breakIf command ("bp `$(Path):$(Line)` if $(Condition)" for gride-dbg,
    // "break $(Path):$(Line) if $(Condition)" for sim6747, vm6747 and gdb) in place of its break.
    public ref class BreakConditions abstract sealed
    {
    public:
        typedef System::Collections::Generic::Dictionary<System::String^, System::String^> Map;
        typedef System::Collections::Generic::Dictionary<System::String^, System::Collections::Generic::SortedSet<int>^> Breakpoints;

        // a map for them: a file's path in any case, as the breakpoints' map takes it
        static Map^ Make() { return gcnew Map(System::StringComparer::OrdinalIgnoreCase); }

        // the key a condition is kept under: the file's path, "|", the line
        static System::String^ Key(System::String^ file, int line)
        {
            return (file == nullptr ? System::String::Empty : file) + "|" + line.ToString();
        }

        // the file and the line of a key; false for a key not of Key's making
        static bool Split(System::String^ key, System::String^% file, int% line)
        {
            file = System::String::Empty; line = 0;
            if (key == nullptr) return false;
            int bar = key->LastIndexOf(L'|');
            int n = 0;
            if (bar <= 0 || !System::Int32::TryParse(key->Substring(bar + 1), System::Globalization::NumberStyles::None,
                                                    System::Globalization::CultureInfo::InvariantCulture, n) || n <= 0) return false;
            file = key->Substring(0, bar);
            line = n;
            return true;
        }

        // a condition as typed, made one line: line breaks and tabs made spaces, the blanks round it gone; "" for none
        static System::String^ Clean(System::String^ condition)
        {
            if (condition == nullptr) return System::String::Empty;
            System::Text::StringBuilder^ b = gcnew System::Text::StringBuilder();
            for each (wchar_t c in condition) b->Append(c == L'\r' || c == L'\n' || c == L'\t' ? L' ' : c);
            return b->ToString()->Trim();
        }

        // the condition of the breakpoint at file:line, or ""
        static System::String^ Of(Map^ conditions, System::String^ file, int line)
        {
            System::String^ c = nullptr;
            if (conditions == nullptr || !conditions->TryGetValue(Key(file, line), c) || c == nullptr) return System::String::Empty;
            return c;
        }

        // the condition given (Clean's), or - with none - taken away; whether it changed
        static bool Put(Map^ conditions, System::String^ file, int line, System::String^ condition)
        {
            if (conditions == nullptr) return false;
            System::String^ key = Key(file, line);
            System::String^ now = Clean(condition);
            System::String^ was = Of(conditions, file, line);
            if (now->Length == 0) { conditions->Remove(key); return was->Length > 0; }
            conditions[key] = now;
            return !System::String::Equals(was, now);
        }

        // the conditions of lines with no breakpoint now taken away (a breakpoint toggled off or deleted takes its
        // condition with it, and one set there again later starts with none); how many went
        static int Prune(Map^ conditions, Breakpoints^ breakpoints)
        {
            if (conditions == nullptr) return 0;
            System::Collections::Generic::List<System::String^>^ gone = gcnew System::Collections::Generic::List<System::String^>();
            for each (System::String^ key in conditions->Keys)
            {
                System::String^ file; int line;
                System::Collections::Generic::SortedSet<int>^ lines = nullptr;
                if (!Split(key, file, line) || breakpoints == nullptr || !breakpoints->TryGetValue(file, lines) || lines == nullptr || !lines->Contains(line))
                    gone->Add(key);
            }
            for each (System::String^ key in gone) conditions->Remove(key);
            return gone->Count;
        }

        // a file renamed: its conditions go with it, as its breakpoints do; how many moved
        static int Rename(Map^ conditions, System::String^ oldFile, System::String^ newFile)
        {
            if (conditions == nullptr || System::String::IsNullOrEmpty(oldFile) || System::String::IsNullOrEmpty(newFile)) return 0;
            System::Collections::Generic::List<System::String^>^ moving = gcnew System::Collections::Generic::List<System::String^>();
            for each (System::String^ key in conditions->Keys)
            {
                System::String^ file; int line;
                if (Split(key, file, line) && System::String::Compare(file, oldFile, System::StringComparison::OrdinalIgnoreCase) == 0) moving->Add(key);
            }
            for each (System::String^ key in moving)
            {
                System::String^ file; int line;
                Split(key, file, line);
                System::String^ c = conditions[key];
                conditions->Remove(key);
                conditions[Key(newFile, line)] = c;
            }
            return moving->Count;
        }

        // the command that sets a breakpoint, break and breakIf already filled with its file and line: break's for one
        // with no condition; breakIf's with the condition for one that has one; nullptr when the session has no breakIf
        // (the debugger is not asked for conditions: cdb, the Shalimar runtime's) - the caller sets it without, and says so
        static System::String^ Command(System::String^ breakFilled, System::String^ breakIfFilled, System::String^ condition)
        {
            System::String^ c = Clean(condition);
            if (c->Length == 0) return breakFilled;
            if (System::String::IsNullOrEmpty(breakIfFilled)) return nullptr;
            return breakIfFilled->Replace("$(Condition)", c);
        }

        // the Breakpoints pane's Condition cell: the condition, or "" for none
        static System::String^ Cell(Map^ conditions, System::String^ file, int line) { return Of(conditions, file, line); }
    };
}}
