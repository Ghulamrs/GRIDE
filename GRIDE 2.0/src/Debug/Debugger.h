#pragma once
// ============================================================================
//  GRIDE 2.0 - the debugger (R09: White's src/debugger.cpp through GRIDEd's
//  Services\Debugger.h and GdbDebugger.h, ported into GRIDE's single
//  translation unit)
//    DebugEngine      the contract between the window and any debugger: the moves,
//                     where it stopped, the frames (one looked at), the variables,
//                     watches, registers, memory, setting a variable, the
//                     breakpoints shared with the editors, the program's output
//    DebuggerKind     lldb, gdb, cdb, and the C6x kind: vm6747 --debug and sim6747
//                     --run --debug, which speak gdb's words and answer in gdb's
//                     shapes; Shalimar: the program itself (ShalimarSession.h)
//    DebugTranscript  what a debugger said, read: where it stopped, the variables,
//                     the frames, a value, a type, an address, the program's output
//    ElfImage         whether a linked C6747 image carries a .debug_line with rows in
//                     the program's code (what sim6747 --run --debug stops on)
//    DebuggerChoice   which engine debugs a build, which backend, the command line -
//                     from toolchain.json's debuggers and their sessions, the
//                     settings' tools and the C6747 debugger setting
//    ProcessDebugger  the engine: a debugger on a pipe (or a pseudo-console),
//                     asked one command at a time with a marker after it; the moves
//                     on a worker thread
//  The spellings of the commands come from the tool's session in toolchain.json;
//  the shapes read are the dialect's (gdb / lldb / cdb). The sentences are White's.
// ============================================================================
#include "DebugProcess.h"
#include "SessionText.h"

namespace Gride
{
    using namespace System::Threading;

    public delegate void TextLineHandler(String^ line);

    public enum class DebugState { Idle, Running, Break, Terminated };

    public ref class StopInfo
    {
    public:
        StopInfo(String^ file, int line, String^ reason) { File = file; Line = line; Reason = reason; Function = String::Empty; Fault = String::Empty; }
        StopInfo(String^ file, int line, String^ reason, String^ function) { File = file; Line = line; Reason = reason; Function = function == nullptr ? String::Empty : function; Fault = String::Empty; }
        property String^ File;
        property int Line;          // 1-based
        property String^ Reason;    // "breakpoint", "step", ..., "fault"
        property String^ Function;  // the function it stopped in, when the engine says ("main"); "" for a Shalimar stop
        // a "fault" stop: the exception or signal it stopped on, in the debugger's words ("Access violation (code
        // c0000005)", "SIGSEGV, Segmentation fault: a 4-byte store at 0x00000000, ..."); File is "" and Line 0 when
        // the program has no source where it stopped (a crash stop); "" for any other stop
        property String^ Fault;
        property bool IsFault { bool get() { return !String::IsNullOrEmpty(Fault); } }
    };

    public ref class RegisterValue
    {
    public:
        RegisterValue(String^ n, String^ v) { Name = n; Value = v; }
        property String^ Name;
        property String^ Value;
    };

    public ref class DebugFrame
    {
    public:
        DebugFrame(String^ fn, String^ file, int line) { Function = fn; File = file; Line = line; Number = -1; }
        // the frame's number as the debugger counts it, frames without source among them (gdb's #N, the row of
        // cdb's k); -1 when it is the frame's place in the list
        property int Number;
        property String^ Function;
        property String^ File;
        property int Line;
    };

    public ref class DebugVariable
    {
    public:
        DebugVariable(String^ n, String^ v, String^ t) { Name = n; Value = v; Type = t; Address = String::Empty; }
        DebugVariable(String^ n, String^ v, String^ t, String^ a) { Name = n; Value = v; Type = t; Address = a == nullptr ? String::Empty : a; }
        property String^ Name;
        property String^ Value;
        property String^ Type;
        property String^ Address;     // "0x..." where the variable lives, "" in a register or unknown (White's Variable)
    };

    // White's Watch: an expression read again at every stop and frame change
    public ref class DebugWatch
    {
    public:
        DebugWatch(String^ expression) { Expression = expression; Value = String::Empty; Type = String::Empty; Address = String::Empty; Ok = false; }
        property String^ Expression;
        property String^ Value;       // the value, or what the debugger said when it could not answer
        property String^ Type;
        property String^ Address;
        property bool Ok;
    };

    public delegate void DebugStateHandler(DebugState s);
    public delegate void DebugStopHandler(StopInfo^ info);

    // -------------------------------------------------------------------------
    //  DebugEngine - the contract between the IDE and any debugger
    // -------------------------------------------------------------------------
    public ref class DebugEngine abstract
    {
    public:
        event DebugStateHandler^ StateChanged;
        event DebugStopHandler^ Stopped;
        event TextLineHandler^ Output;           // the engine's own lines (the Output pane's Debug source)
        event TextLineHandler^ ProgramOutput;    // the program's own lines, as heard through the debugger (White's console)

        property DebugState State { DebugState get() { return state; } }
        property bool IsActive { bool get() { return state == DebugState::Running || state == DebugState::Break; } }
        property StopInfo^ Location { StopInfo^ get() { return location; } }

        property String^ Name { virtual String^ get() abstract; }
        // the program behind the engine (vm6747 / sim6747 for the C6x), and why that one when another was not chosen
        property String^ Backend { virtual String^ get() { return Name; } }
        property String^ BackendWhy { virtual String^ get() { return String::Empty; } }
        // the frame the variables belong to (0 = where it stopped), and the status when the program ended
        property int CurrentFrame { int get() { return currentFrame; } }
        property int ExitStatus { int get() { return exitStatus; } }
        // how the session ended, as the Debug pane said it ("the program was ended by its Access violation (code
        // c0000005) - exit code ..."), for the status bar; "" while it runs and when it was stopped
        property String^ EndText { String^ get() { return endText; } }
        property bool Exited { bool get() { return exited; } }

        // program = linked output, entryFile/entryLine = where main() starts
        virtual bool Start(String^ program, TargetKind target, String^ entryFile, int entryLine) abstract;
        // F10 / F11 started the session: Start stops at main's first line, as Visual Studio does (F5 runs on
        // to a breakpoint or the end)
        property bool StopAtEntry;
        virtual void Stop() abstract;
        virtual void Continue() abstract;
        virtual void BreakAll() abstract;
        virtual void StepInto() abstract;
        virtual void StepOver() abstract;
        virtual void StepOut() abstract;
        virtual void RunToCursor(String^ file, int line) abstract;

        virtual List<RegisterValue^>^ Registers() abstract;
        virtual List<DebugFrame^>^ CallStack() abstract;
        virtual List<DebugVariable^>^ Locals() abstract;
        virtual String^ Evaluate(String^ expression) abstract;
        // 64-bit: every address of a Windows x64 program is above 4 GB (WP2.8, the full-scale audit's D9)
        virtual array<Byte>^ ReadMemory(UInt64 address, int length) abstract;

        // ---- what a real engine adds (White's Debugger); an engine without them answers as below ----
        // the frame looked at: its variables are then what Locals answers (White's selectFrame)
        virtual bool SelectFrame(int index) { return false; }
        // a value, with whether the engine could answer; said is the complaint when it could not
        virtual String^ Evaluate(String^ expression, bool% ok) { ok = true; return Evaluate(expression); }
        virtual String^ AddressOf(String^ expression) { return String::Empty; }
        virtual String^ TypeOf(String^ expression) { return String::Empty; }
        virtual bool SetVariable(String^ name, String^ value, String^% said) { said = "this debugger cannot set a value"; return false; }
        // the watches: read again at every stop and frame change
        virtual List<DebugWatch^>^ Watches() { return watches; }
        virtual void AddWatch(String^ expression) { if (!String::IsNullOrWhiteSpace(expression)) { watches->Add(gcnew DebugWatch(expression->Trim())); ReadWatches(); } }
        virtual void SetWatch(int index, String^ expression)
        {
            if (index < 0 || index >= watches->Count) return;
            if (String::IsNullOrWhiteSpace(expression)) { watches->RemoveAt(index); return; }
            watches[index] = gcnew DebugWatch(expression->Trim());
            ReadWatches();
        }
        virtual void RemoveWatch(int index) { if (index >= 0 && index < watches->Count) watches->RemoveAt(index); }
        virtual void ReadWatches()
        {
            for each (DebugWatch^ w in watches)
            {
                if (state != DebugState::Break) { w->Value = "not running"; w->Ok = false; w->Type = String::Empty; w->Address = String::Empty; continue; }
                bool ok;
                w->Value = Evaluate(w->Expression, ok);
                w->Ok = ok;
                w->Address = ok ? AddressOf(w->Expression) : String::Empty;
                w->Type = ok ? TypeOf(w->Expression) : String::Empty;
            }
        }
        // the breakpoints changed while the session runs: an engine that must be told resends them
        virtual void BreakpointsChanged() { }
        // why there are no locals to show, when the engine has none to give (White's reasons)
        virtual String^ WhyNoLocals() { return String::Empty; }
        // why another frame cannot be looked at, when the engine walks no stack (White's saysHowDeepOnly)
        virtual String^ WhyNoStackWalk() { return String::Empty; }
        // the program's own input: whether a line typed for it reaches it, and the line handed over (the
        // program's console echoes it, so it comes back among the program's lines)
        property bool TakesInput { virtual bool get() { return false; } }
        virtual bool SendInput(String^ line) { return false; }

        // a program line that goes on with the line before it, told unfinished ("Enter n: " at a stop, then
        // "5" once typed): the rest, after the engine's mark; false for a line of its own
        literal String^ ContinuedMark = "<<more>>";
        static bool Continues(String^ line, String^% rest)
        {
            rest = line;
            if (line == nullptr || !line->StartsWith(ContinuedMark)) return false;
            rest = line->Substring(ContinuedMark->Length);
            return true;
        }

        // breakpoints: full path -> 1-based lines (shared with the editors, read by the engine)
        void SetBreakpoints(Dictionary<String^, SortedSet<int>^>^ bps) { if (bps != nullptr) breakpoints = bps; }
        // their conditions: SessionText.h's BreakConditions::Key(file, line) -> the condition (WP3.3, shared with the
        // Breakpoints pane, read when the engine sets the breakpoints)
        void SetBreakpointConditions(Dictionary<String^, String^>^ c) { if (c != nullptr) breakConditions = c; }
        // the files of the program, so a leaf name the debugger says can be opened
        void SetSourceFiles(IEnumerable<String^>^ files) { sources->Clear(); if (files != nullptr) for each (String^ f in files) sources->Add(f); }

        // how many names two paths share counted from their ends, whatever the case and the slashes: 0 where
        // the files' own names differ
        static int SharedTail(String^ a, String^ b)
        {
            array<wchar_t>^ slashes = gcnew array<wchar_t>{ L'\\', L'/' };
            array<String^>^ x = a->Split(slashes, StringSplitOptions::RemoveEmptyEntries);
            array<String^>^ y = b->Split(slashes, StringSplitOptions::RemoveEmptyEntries);
            int n = 0;
            while (n < x->Length && n < y->Length && String::Compare(x[x->Length - 1 - n], y[y->Length - 1 - n], true) == 0) n++;
            return n;
        }

        // a file as the debugger named it (a leaf, or a path) to the project's own
        String^ ResolveFile(String^ named)
        {
            if (String::IsNullOrEmpty(named)) return named;
            try
            {
                if (Path::IsPathRooted(named) && File::Exists(named)) return Path::GetFullPath(named);
                // of the files of its name, the one that shares the most of its path: a\util.c is not b\util.c
                String^ best = nullptr;
                int most = 0;
                for each (String^ f in sources) { int n = SharedTail(f, named); if (n > most) { most = n; best = f; } }
                for each (String^ f in breakpoints->Keys) { int n = SharedTail(f, named); if (n > most) { most = n; best = f; } }
                if (best != nullptr) return best;
            }
            catch (Exception^) { }
            return named;
        }

    protected:
        DebugEngine()
        {
            state = DebugState::Idle;
            location = nullptr;
            breakpoints = gcnew Dictionary<String^, SortedSet<int>^>(StringComparer::OrdinalIgnoreCase);
            breakConditions = gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            sources = gcnew List<String^>();
            watches = gcnew List<DebugWatch^>();
            currentFrame = 0; exitStatus = 0; exited = false; endText = String::Empty;
            StopAtEntry = false;
        }

        DebugState state;
        StopInfo^ location;
        Dictionary<String^, SortedSet<int>^>^ breakpoints;
        Dictionary<String^, String^>^ breakConditions;
        List<String^>^ sources;
        List<DebugWatch^>^ watches;
        int currentFrame;
        int exitStatus;
        bool exited;
        String^ endText;

        void SetState(DebugState s) { state = s; StateChanged(s); }
        void Print(String^ s) { Output(s); }
        void PrintProgram(String^ s) { ProgramOutput(s); }
        void StopAt(String^ file, int line, String^ reason) { StopAt(file, line, reason, String::Empty); }
        void StopAt(String^ file, int line, String^ reason, String^ function) { StopAt(gcnew StopInfo(file, line, reason, function), 0); }
        // a stop whose place is an outer frame's (a fault shown where the program's own code is): that frame looked at
        void StopAt(StopInfo^ info, int frame)
        {
            location = info;
            currentFrame = frame < 0 ? 0 : frame;
            state = DebugState::Break;
            // as in White: a watch is read again at every stop - here, once stopped (GRIDEd read them just before, while
            // still running, so a watch added before the stop said "not running" at it; found on the way in R10)
            ReadWatches();
            StateChanged(state);
            Stopped(location);
        }
    };

    // the engines; Shalimar is no debugger but the program itself, which stops itself (ShalimarSession)
    public enum class DebuggerKind { None, Lldb, Gdb, Cdb, C6x, Shalimar };

    // White's Stop: what a move ended in
    public ref class DebugStop
    {
    public:
        DebugStop() { Stopped = false; Exited = false; Status = 0; File = String::Empty; Line = 0; Function = String::Empty; Said = String::Empty; Fault = String::Empty; Frame = 0; Fatal = false; Paused = false; }
        property bool Stopped;
        property bool Exited;
        property int Status;
        property String^ File;
        property int Line;
        property String^ Function;
        property String^ Said;
        // why the program stopped when it was not a breakpoint or a step: an exception or a signal, as the debugger
        // said it ("Access violation (code c0000005)", "SIGSEGV, Segmentation fault: a 4-byte store at ..."); of an
        // end, what ended the program ("signal SIGSEGV, Segmentation fault"); "" for none
        property String^ Fault;
        // the frame the place is of, when the debugger showed an outer one (gdb's "#1  0x... in main () at main.c:12")
        property int Frame;
        // the fault ends the program: the next move goes no further (cdb's second chance, gdb's signal)
        property bool Fatal;
        // Break All stopped it (WP2.8): gride-dbg 1.7's "... code 80000003 (first chance) - paused", sim6747 1.15's and
        // vm6747 1.10's SIGINT - no fault, and going on goes on
        property bool Paused;
    };

    // ---- reading what a debugger said -----------------------------------------------------------
    public ref class DebugTranscript abstract sealed
    {
    public:
        static bool GdbLike(DebuggerKind k) { return k == DebuggerKind::Gdb || k == DebuggerKind::C6x; }

        static DebuggerKind DialectOf(String^ dialect)
        {
            if (String::Compare(dialect, "lldb", true) == 0) return DebuggerKind::Lldb;
            if (String::Compare(dialect, "cdb", true) == 0) return DebuggerKind::Cdb;
            if (String::Compare(dialect, "gdb", true) == 0) return DebuggerKind::Gdb;
            return DebuggerKind::None;
        }

        static array<String^>^ Lines(String^ text)
        {
            if (String::IsNullOrEmpty(text)) return gcnew array<String^>(0);
            List<String^>^ r = gcnew List<String^>();
            for each (String^ l in text->Split(L'\n')) r->Add(l->TrimEnd(L'\r'));
            if (r->Count > 0 && r[r->Count - 1]->Length == 0) r->RemoveAt(r->Count - 1);
            return r->ToArray();
        }

        // the prompts off the front of a line: "(gdb) ", "(lldb) ", cdb's "0:000> " (and several in a row)
        static String^ WithoutPrompt(String^ line)
        {
            String^ out = line;
            for (;;)
            {
                int at = 0;
                if (out->StartsWith("(gdb) ")) at = 6;
                else if (out->StartsWith("(lldb) ")) at = 7;
                else
                {
                    int i = 0;
                    while (i < out->Length && Char::IsDigit(out[i])) i++;
                    if (i == 0 || i >= out->Length || out[i] != L':') break;
                    int j = i + 1;
                    while (j < out->Length && IsHex(out[j])) j++;
                    if (j == i + 1 || j >= out->Length || out[j] != L'>') break;
                    at = j + 1;
                    if (at < out->Length && out[at] == L' ') at++;
                }
                out = out->Substring(at);
            }
            return out;
        }

        static DebuggerKind PromptOn(String^ line)
        {
            if (line->StartsWith("(gdb)")) return DebuggerKind::Gdb;
            if (line->StartsWith("(lldb)")) return DebuggerKind::Lldb;
            int i = 0;
            while (i < line->Length && Char::IsDigit(line[i])) i++;
            if (i == 0 || i >= line->Length || line[i] != L':') return DebuggerKind::None;
            int j = i + 1;
            while (j < line->Length && IsHex(line[j])) j++;
            if (j == i + 1 || j >= line->Length || line[j] != L'>') return DebuggerKind::None;
            return DebuggerKind::Cdb;
        }

        // ---- where it stopped (dbg_readStop) ----
        static DebugStop^ ReadStop(DebuggerKind kind, String^ said)
        {
            if (kind == DebuggerKind::Cdb) return ReadCdbStop(said);
            DebugStop^ stop = gcnew DebugStop();
            stop->Said = said;
            array<String^>^ all = Lines(said);
            for each (String^ raw in all)
            {
                String^ line = WithoutPrompt(raw);
                if (line->Contains("exited with status") || line->Contains("exited with code") || line->Contains("exited normally"))
                {
                    stop->Exited = true;
                    stop->Status = 0;
                    int at = line->IndexOf("status = ");
                    int base = 10;
                    if (at >= 0) at += 9;
                    else { at = line->IndexOf("code "); if (at >= 0) { at += 5; base = 8; } }
                    if (at >= 0) stop->Status = ParseInt(line->Substring(at), base);
                    continue;
                }
                // gdb's stop on a signal (sim6747 1.13, vm6747 1.8): the reason, then the frame line as its place; SIGINT is
                // Break All's (sim6747 1.15, vm6747 1.10): a pause, not a fault
                String^ signal = GdbSignal(line);
                if (signal->StartsWith("SIGINT")) { stop->Paused = true; continue; }
                if (signal->Length > 0) { if (stop->Fault->Length == 0) { stop->Fault = signal; stop->Fatal = true; } continue; }
                // and the end that going on from it gives: "Program terminated with signal SIGSEGV, Segmentation fault."
                String^ ended = GdbEndSignal(line);
                if (ended->Length > 0)
                {
                    stop->Exited = true;
                    stop->Stopped = false;
                    stop->Fault = "signal " + ended;
                    stop->Status = SignalStatus(ended);
                    continue;
                }
                if (line->StartsWith("Run till exit from")) continue;
                bool interesting = kind == DebuggerKind::Lldb ? line->Contains("frame #0:") : line->Contains(" at ");
                if (!interesting || stop->Stopped || stop->Exited) continue;
                String^ file; int ln; String^ fn;
                if (!PlaceIn(line, file, ln, fn)) continue;
                stop->File = file; stop->Line = ln; stop->Function = fn; stop->Stopped = true;
                stop->Frame = GdbFrameNumber(line);
            }
            if (!stop->Stopped && !stop->Exited)
                for each (String^ raw in all)
                {
                    // a step within the function answers the source echo alone: "19\t    printf(...)"
                    String^ line = WithoutPrompt(raw);
                    int tab = line->IndexOf(L'\t');
                    if (tab <= 0 || !Digits(line->Substring(0, tab))) continue;
                    stop->Line = ParseInt(line->Substring(0, tab), 10);
                    stop->Stopped = true;
                    break;
                }
            return stop;
        }

        static DebugStop^ ReadCdbStop(String^ said)
        {
            DebugStop^ stop = gcnew DebugStop();
            stop->Said = said;
            array<String^>^ all = Lines(said);
            for (int i = 0; i < all->Length; i++)
            {
                String^ line = WithoutPrompt(all[i])->Trim();
                // the event line of an exception is not the end, whatever the program's own text in it says
                int ended = CdbExceptionEvent(line) ? -1 : line->IndexOf("Exit process");
                if (ended >= 0)
                {
                    stop->Exited = true; stop->Stopped = false;
                    int code = line->IndexOf("code ", ended);
                    if (code >= 0) stop->Status = ParseInt(line->Substring(code + 5), 16);
                    continue;
                }
                if (line->Contains("No runnable debuggees")) { stop->Exited = true; continue; }
                if (CdbPaused(line)) { stop->Paused = true; continue; }
                // WinDbg's event line (gride-dbg 1.4): "(pid.tid): Access violation - code c0000005 (!!! second chance !!!)"
                bool unhandled;
                String^ fault = CdbFault(line, unhandled);
                if (fault->Length > 0) { if (stop->Fault->Length == 0) { stop->Fault = fault; stop->Fatal = unhandled; } continue; }
                if (stop->Stopped || stop->Exited) continue;
                int open = line->LastIndexOf(L'(');
                if (open <= 0) continue;
                int close = line->IndexOf(L')', open);
                if (close < 0) continue;
                String^ number = line->Substring(open + 1, close - open - 1);
                if (!Digits(number)) continue;
                // ln says "path\file.c(9)" or "path\file.c(9)+0x2c"; the program's own "greet(4) is 10" is not a place
                String^ after = line->Substring(close + 1);
                if (after->Length > 0 && !after->StartsWith("+0x")) continue;
                // a source has an extension, or is a standard header named by its full path (include\string)
                String^ named = line->Substring(0, open);
                if (!Path::HasExtension(named) && !Path::IsPathRooted(named)) continue;
                stop->File = named;
                stop->Line = ParseInt(number, 10);
                stop->Stopped = true;
                for (int j = i + 1; j < all->Length && stop->Function->Length == 0; j++)
                {
                    String^ under = WithoutPrompt(all[j]);
                    int bang = under->IndexOf(L'!');
                    if (bang < 0) continue;
                    String^ rest = under->Substring(bang + 1);
                    int end = rest->IndexOfAny(gcnew array<wchar_t>{ L'+', L' ', L'\t', L'|', L'(' });
                    stop->Function = (end < 0 ? rest : rest->Substring(0, end))->Trim();
                }
            }
            return stop;
        }

        // ---- why it stopped, when it was not a breakpoint or a step ----
        // WinDbg's event line, as gride-dbg 1.4 says it at an exception: "(pid.tid): <name> - code <8 hex> (first chance)"
        // or "(!!! second chance !!!)", and for a C++ exception " - thrown: <type>[, what(): "<text>"]" after it. The
        // reason in White's words: "unhandled C++ exception std::runtime_error, what(): "too big"", "Access violation (code
        // c0000005)"; unhandled: a second chance, which nothing in the program catches. "" for any other line, and for
        // the breakpoint and single-step events (80000003, 80000004), which are stops of the debugger's own
        static String^ CdbFault(String^ line, bool% unhandled)
        {
            unhandled = false;
            System::Text::RegularExpressions::Match^ m = System::Text::RegularExpressions::Regex::Match(line, "^\\([0-9a-fA-F]+\\.[0-9a-fA-F]+\\): (.+?) - code ([0-9a-fA-F]{8}) \\((first chance|!!! second chance !!!)\\)(?: - thrown: (.*))?$");
            if (!m->Success) return String::Empty;
            String^ name = m->Groups[1]->Value->Trim();
            String^ code = m->Groups[2]->Value->ToLowerInvariant();
            if (code == "80000003" || code == "80000004") return String::Empty;
            unhandled = m->Groups[3]->Value->StartsWith("!!!");
            String^ thrown = m->Groups[4]->Success ? m->Groups[4]->Value->Trim() : String::Empty;
            if (code == "e06d7363")
                return (unhandled ? "unhandled C++ exception" : "C++ exception") + (thrown->Length > 0 ? " " + thrown : String::Empty) +
                       (unhandled ? String::Empty : " (first chance)");
            return name + " (code " + code + (unhandled ? ")" : ", first chance)");
        }
        // gride-dbg's exception event, as a move says it ("(pid.tid): <name> - code <8 hex> (... chance)...") and as
        // .lastevent repeats it ("Last event: pid.tid: <name> - code ..."). What follows the chance is the program's own
        // text - the thrown type, its what() - and is never read for the debugger's words: a what() of "Exit process
        // 0:1, code 0" is not the program's end (the review of WP1.4, N8; the review of WP1.6, F2)
        static bool CdbExceptionEvent(String^ line)
        {
            return System::Text::RegularExpressions::Regex::IsMatch(line->Trim(),
                "^(?:Last event: [0-9a-fA-F]+\\.[0-9a-fA-F]+: |\\([0-9a-fA-F]+\\.[0-9a-fA-F]+\\): ).+? - code [0-9a-fA-F]{8} \\((?:first chance|!!! second chance !!!)\\)");
        }
        // Break All's stop as gride-dbg 1.7 says it, after a move and in .lastevent's answer: "(pid.tid): Break instruction
        // exception - code 80000003 (first chance) - paused"
        static bool CdbPaused(String^ line)
        {
            return System::Text::RegularExpressions::Regex::IsMatch(line->Trim(),
                "^(?:Last event: [0-9a-fA-F]+\\.[0-9a-fA-F]+: |\\([0-9a-fA-F]+\\.[0-9a-fA-F]+\\): )Break instruction exception - code 80000003 \\(first chance\\) - paused$");
        }
        // .lastevent's answer says the program ended: "Last event: pid.tid: Exit process 0:pid, code N"
        static bool CdbSaysExit(String^ said)
        {
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Contains("Exit process") && !CdbExceptionEvent(line)) return true;
            }
            return false;
        }
        // a row of cdb's k, a frame with a symbol or with none: "<Child-SP> <RetAddr> <call site>", the two addresses as
        // 00000000`0014f8a0 (cdb's own k has the row's number before them); .frame N counts every such row
        static bool CdbStackRow(String^ line)
        {
            return System::Text::RegularExpressions::Regex::IsMatch(line, "^(?:[0-9a-fA-F]+ )?[0-9a-fA-F]{8}`[0-9a-fA-F]{8} [0-9a-fA-F]{8}`[0-9a-fA-F]{8}(?:\\s|$)");
        }
        // gdb's "Program received signal SIGSEGV, Segmentation fault: a 4-byte store at 0x00000000, where the C6747 has no
        // memory." -> what follows "signal ", without the full stop; "" for any other line
        static String^ GdbSignal(String^ line)
        {
            String^ bare = line->Trim();
            if (!bare->StartsWith("Program received signal ")) return String::Empty;
            return bare->Substring(24)->Trim()->TrimEnd(L'.');
        }
        // "Program terminated with signal SIGSEGV, Segmentation fault." -> "SIGSEGV, Segmentation fault"
        static String^ GdbEndSignal(String^ line)
        {
            String^ bare = line->Trim();
            if (!bare->StartsWith("Program terminated with signal ")) return String::Empty;
            return bare->Substring(31)->Trim()->TrimEnd(L'.');
        }
        // the session's status when a signal ended the program, as sim6747 and vm6747 give it: 134 for SIGABRT, 70 else
        static int SignalStatus(String^ signal) { return signal->StartsWith("SIGABRT") ? 134 : 70; }
        // "#5  0x... in parse () at main.cpp:9" -> 5; 0 for a line without gdb's frame number
        static int GdbFrameNumber(String^ line)
        {
            String^ bare = line->Trim();
            if (bare->Length < 2 || bare[0] != L'#') return 0;
            int i = 1;
            while (i < bare->Length && Char::IsDigit(bare[i])) i++;
            return i == 1 ? 0 : ParseInt(bare->Substring(1, i - 1), 10);
        }
        // lldb's "  frame #2: 0x... a.out`main at main.c:12" -> 2; -1 without one
        static int LldbFrameNumber(String^ line)
        {
            int at = line->IndexOf("frame #");
            if (at < 0) return -1;
            int i = at + 7, from = i;
            while (i < line->Length && Char::IsDigit(line[i])) i++;
            return i == from ? -1 : ParseInt(line->Substring(from, i - from), 10);
        }
        // a fault stop as the Debug pane says it: "stopped: Access violation (code c0000005) - main.c:17 in main"
        // Break All's stop, as the Debug pane says it
        static String^ PauseLine(String^ file, int line, String^ function)
        {
            if (String::IsNullOrEmpty(file) || line <= 0) return "paused (Break All) - where there is no source to show; Continue goes on";
            return "paused (Break All) at " + Path::GetFileName(file) + ":" + line + (String::IsNullOrEmpty(function) ? String::Empty : " in " + function);
        }
        static String^ FaultLine(String^ fault, String^ file, int line, String^ function)
        {
            if (String::IsNullOrEmpty(file) || line <= 0) return "stopped: " + fault + " - where there is no source to show";
            return "stopped: " + fault + " - " + Path::GetFileName(file) + ":" + line + (String::IsNullOrEmpty(function) ? String::Empty : " in " + function);
        }
        // an exit status as said: a Windows exception's code in hex beside it ("-1073741819 (0xC0000005)")
        static String^ StatusText(int status)
        {
            if (status < 0 || status > 0xFFFF) return status + " (0x" + ((UInt32)status).ToString("X8") + ")";
            return status.ToString();
        }
        // the end of the program as the Debug pane says it; endedBy: the fault it stopped on, or the signal that ended it
        static String^ EndLine(int status, String^ endedBy)
        {
            if (String::IsNullOrEmpty(endedBy)) return "the program ran to the end and returned " + StatusText(status);
            return "the program was ended by its " + endedBy + " - exit code " + StatusText(status);
        }

        // "... in main () at file.c:11[:col]" -> file, line (never the column), function (White's placeIn)
        static bool PlaceIn(String^ line, String^% file, int% ln, String^% function)
        {
            file = String::Empty; ln = 0; function = String::Empty;
            int at = line->LastIndexOf(" at ");
            if (at < 0) return false;
            String^ where = line->Substring(at + 4)->Trim();
            int colon = where->LastIndexOf(L':');
            if (colon < 0) return false;
            String^ tail = where->Substring(colon + 1);
            String^ head = where->Substring(0, colon);
            if (!Digits(tail)) return false;
            int second = head->LastIndexOf(L':');
            if (second >= 0 && Digits(head->Substring(second + 1)))
            {
                tail = head->Substring(second + 1);
                head = head->Substring(0, second);
            }
            file = head;
            ln = ParseInt(tail, 10);
            String^ front = line->Substring(0, at);
            int tick = front->LastIndexOf(L'`');
            if (tick >= 0) front = front->Substring(tick + 1);
            int bracket = front->IndexOf(L'(');
            if (bracket >= 0) front = front->Substring(0, bracket);
            int comma = front->LastIndexOf(L',');
            if (comma >= 0) front = front->Substring(comma + 1);
            int in = front->LastIndexOf(" in ");
            if (in >= 0) front = front->Substring(in + 4);
            function = front->Trim();
            return true;
        }

        // a step that did not go anywhere (lldb and cdb): the same place at a higher address, not a breakpoint
        static bool WentNowhere(DebuggerKind kind, DebugStop^ before, DebugStop^ after)
        {
            if (kind != DebuggerKind::Lldb && kind != DebuggerKind::Cdb) return false;
            if (before == nullptr || after == nullptr || !before->Stopped || !after->Stopped || after->Exited) return false;
            if (after->Fault->Length > 0) return false;     // a fault on the line is a stop of its own: a step more would end the program
            if (after->Paused) return false;                // and Break All's is the user's (WP2.8)
            if (after->File->Length == 0 || after->Function->Length == 0 || after->Line == 0) return false;
            if (after->File != before->File || after->Line != before->Line) return false;
            if (after->Function != before->Function) return false;
            if (after->Said->Contains("stop reason = breakpoint")) return false;
            if (kind == DebuggerKind::Cdb)
            {
                if (after->Said->Contains("Breakpoint ") && after->Said->Contains(" hit")) return false;
                UInt64 was = CdbStopAddress(before->Said), now = CdbStopAddress(after->Said);
                return was != 0 && now > was;
            }
            UInt64 w = LldbFrameAddress(before->Said), n = LldbFrameAddress(after->Said);
            return w != 0 && n > w;
        }

        // ---- the variables (dbg_readVariables) ----
        static List<DebugVariable^>^ ReadVariables(DebuggerKind kind, String^ said, String^ marker)
        {
            List<DebugVariable^>^ found = gcnew List<DebugVariable^>();
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker) continue;
                String^ type = String::Empty;
                String^ address = String::Empty;
                if (kind == DebuggerKind::Lldb && line->StartsWith("0x"))
                {
                    int colon = line->IndexOf(": ");
                    if (colon < 0) continue;
                    address = line->Substring(0, colon);
                    line = line->Substring(colon + 2)->Trim();
                }
                if (kind == DebuggerKind::Lldb)
                {
                    if (line->Length == 0 || line[0] != L'(') continue;
                    int close = line->IndexOf(L')');
                    if (close < 0) continue;
                    type = line->Substring(1, close - 1);
                    line = line->Substring(close + 1)->Trim();
                }
                int equals = line->IndexOf(" = ");
                if (equals < 0) continue;
                String^ name = line->Substring(0, equals)->Trim();
                String^ value = line->Substring(equals + 3)->Trim();
                if (kind == DebuggerKind::Cdb && name->Contains(" "))
                {
                    // dv /t /V: "<address> <where> <type> <name> = value", the type free to hold spaces
                    String^ left = name;
                    int space = left->LastIndexOfAny(gcnew array<wchar_t>{ L' ', L'\t' });
                    name = left->Substring(space + 1);
                    String^ rest = left->Substring(0, space)->Trim();
                    int first = rest->IndexOfAny(gcnew array<wchar_t>{ L' ', L'\t' });
                    String^ at = first < 0 ? rest : rest->Substring(0, first);
                    rest = first < 0 ? String::Empty : rest->Substring(first)->Trim();
                    int second = rest->IndexOfAny(gcnew array<wchar_t>{ L' ', L'\t' });
                    type = second < 0 ? String::Empty : rest->Substring(second)->Trim();
                    address = at->Contains("@") ? String::Empty : AddressIn("0x" + at);
                }
                if (kind == DebuggerKind::Cdb && value->StartsWith("0n")) value = value->Substring(2);
                if (name->Length == 0 || name->Contains(" ")) continue;
                found->Add(gcnew DebugVariable(name, value, type, address));
            }
            return found;
        }

        // ---- the frames (dbg_readFrames): reading stops at main ----
        static List<DebugFrame^>^ ReadFrames(DebuggerKind kind, String^ said, String^ marker)
        {
            List<DebugFrame^>^ found = gcnew List<DebugFrame^>();
            int row = -1;       // cdb's k numbers no rows: the row a frame is, those without source or symbol counted
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker) continue;
                String^ file; int ln; String^ fn;
                int number;
                if (kind == DebuggerKind::Cdb)
                {
                    if (CdbStackRow(line)) row++;
                    if (!CdbFrameIn(line, file, ln, fn)) continue;
                    number = row;
                }
                else
                {
                    String^ rest = AfterFrameNumber(kind, line);
                    if (rest->Length == 0 || !PlaceIn(rest, file, ln, fn)) continue;
                    number = kind == DebuggerKind::Lldb ? LldbFrameNumber(line) : GdbFrameNumber(line);
                }
                DebugFrame^ frame = gcnew DebugFrame(fn, file, ln);
                frame->Number = number;
                found->Add(frame);
                if (fn == "main") break;
            }
            return found;
        }

        // ---- a value, a type, an address ----
        static String^ ReadValue(DebuggerKind kind, String^ said, String^ marker)
        {
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker) continue;
                if (kind == DebuggerKind::Cdb)
                {
                    if (line[0] == L'?') continue;
                    if (CdbRefused(line)) return String::Empty;
                    int at = CdbValueAt(line);
                    if (at <= 0 || at >= line->Length) continue;
                    String^ value = line->Substring(at);
                    if (value->StartsWith("0n")) value = value->Substring(2);
                    if (!CdbValue(value)) continue;
                    return value;
                }
                int dollar = line->IndexOf(L'$');
                if (dollar < 0) continue;
                int equals = line->IndexOf(" = ", dollar);
                if (equals < 0) continue;
                return line->Substring(equals + 3)->Trim();
            }
            return String::Empty;
        }

        static String^ ReadType(DebuggerKind kind, String^ said, String^ marker)
        {
            // whatis's "type = int"; an error, or no answer, is no type (WP3.2)
            if (GdbLike(kind)) return GdbLines::TypeIn(said, marker);
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker) continue;
                if (kind == DebuggerKind::Cdb)
                {
                    if (line[0] == L'?') continue;
                    if (CdbRefused(line)) return String::Empty;
                    int at = CdbValueAt(line);
                    if (at <= 0) continue;
                    if (!CdbValue(line->Substring(at))) continue;
                    return line->Substring(0, at)->Trim();
                }
                if (line[0] == L'(')
                {
                    int close = line->IndexOf(L')');
                    if (close > 0 && line->IndexOf(" = ", close) >= 0) return line->Substring(1, close - 1);
                }
            }
            return String::Empty;
        }

        // the first "0x..." in an answer, cdb's backtick taken out, or ""
        static String^ AddressIn(String^ said)
        {
            if (said == nullptr) return String::Empty;
            int at = said->IndexOf("0x");
            if (at < 0) return String::Empty;
            StringBuilder^ found = gcnew StringBuilder("0x");
            for (int i = at + 2; i < said->Length; i++)
            {
                wchar_t c = said[i];
                if (c == L'`') continue;
                if (!IsHex(c)) break;
                found->Append(c);
            }
            return found->Length > 2 ? found->ToString() : String::Empty;
        }

        // where the value starts in cdb's answer to "?? x", after the type: the last word, or the whole of a
        // quoted text or a braced list ending the line, which may hold spaces ("char [12] "Alice Smith"",
        // "int[] {5, 7, 13}"); -1 when there is no type before it
        static int CdbValueAt(String^ line)
        {
            wchar_t last = line->Length > 0 ? line[line->Length - 1] : L'\0';
            if (last == L'"' || last == L'}')
            {
                wchar_t open = last == L'"' ? L'"' : L'{';
                for (int i = 1; i < line->Length; i++) if (line[i] == open && line[i - 1] == L' ') return i;
            }
            int space = line->LastIndexOf(L' ');
            return space < 0 ? -1 : space + 1;
        }

        // whether the words after the type are a value: a number, true or false, a quoted text, a braced list
        static bool CdbValue(String^ value)
        {
            return HasDigit(value) || value == "true" || value == "false" ||
                   (value->Length >= 2 && ((value[0] == L'"' && value->EndsWith("\"")) || (value[0] == L'{' && value->EndsWith("}"))));
        }

        // a complaint as GRIDE's panes say it: cdb's "Couldn't resolve error at 'count'" about the
        // expression's own first name is a name not in scope where the program stopped (gride-dbg says so)
        static String^ Friendly(String^ complaint, String^ expression)
        {
            if (String::IsNullOrEmpty(complaint) || String::IsNullOrEmpty(expression)) return complaint;
            String^ head = "Couldn't resolve error at '";
            int at = complaint->IndexOf(head);
            if (at < 0) return complaint;
            int end = complaint->IndexOf(L'\'', at + head->Length);
            if (end < 0) return complaint;
            String^ name = complaint->Substring(at + head->Length, end - at - head->Length);
            int i = 0;
            while (i < expression->Length && (expression[i] == L'*' || expression[i] == L'&' || expression[i] == L'(' || expression[i] == L' ')) i++;
            int j = i;
            while (j < expression->Length && (Char::IsLetterOrDigit(expression[j]) || expression[j] == L'_' || expression[j] == L':')) j++;
            return name->Length > 0 && expression->Substring(i, j - i) == name ? Str("not in scope here") : complaint;
        }

        // the complaint in an answer, or "" (White's complaintIn)
        static String^ ComplaintIn(String^ answer)
        {
            array<String^>^ words = gcnew array<String^>{ "error", "No symbol", "not an lvalue", "Couldn't", "cannot be", "Syntax error", "Type conflict", "Bad register error",
                // the C evaluator's other refusals (common\debug\Expr.cpp, sim6747 1.17 and vm6747 1.12, WP3.3)
                "Division by zero", "Attempt to take", "Attempt to extract", "There is no member", "There is no register", "Invalid cast",
                "Cannot access memory", "is out of range", "cannot subscript", "type named", "Argument to", "Integral type expected",
                "An index must be", "operator needs", "Numeric constant too large", "Invalid number", "Invalid character",
                "Empty character constant", "changes the program", "has no place here" };
            for each (String^ raw in Lines(answer))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                for each (String^ w in words)
                {
                    if (!line->Contains(w)) continue;
                    int at = line->IndexOf("error: ");
                    return at >= 0 ? line->Substring(at + 7) : line;
                }
            }
            return String::Empty;
        }

        static bool StoppedWithNoSource(String^ said)
        {
            return said->Contains("stop reason") || said->Contains("frame #0") || said->Contains("#0  0x");
        }

        // ---- the program's own output (dbg_programOutput): the debugger's lines dropped, unknown lines kept ----
        static List<String^>^ ProgramOutput(DebuggerKind kind, String^ said, String^ markerStart)
        {
            List<String^>^ out = gcnew List<String^>();
            for each (String^ raw in Lines(said))
            {
                String^ line = raw;
                DebuggerKind prompt = PromptOn(line);
                if (prompt == DebuggerKind::Lldb) continue;
                if (prompt != DebuggerKind::None) line = WithoutPrompt(line);
                if (line->Trim()->Length == 0) continue;
                if (!String::IsNullOrEmpty(markerStart) && line->Contains(markerStart)) continue;
                if (SourceEcho(line)) continue;
                if (kind == DebuggerKind::Lldb && LldbOwn(line)) continue;
                if (GdbLike(kind) && GdbOwn(line)) continue;
                if (kind == DebuggerKind::Cdb && CdbOwn(line)) continue;
                out->Add(line);
            }
            return out;
        }

        // ---- the console's escapes and echoes (cdb on a pseudo-console) ----
        static String^ WithoutEscapes(String^ text)
        {
            StringBuilder^ out = gcnew StringBuilder();
            for (int i = 0; i < text->Length; i++)
            {
                if (text[i] != L'\x1b') { out->Append(text[i]); continue; }
                if (i + 1 >= text->Length) break;
                wchar_t kind = text[i + 1];
                if (kind == L'[')
                {
                    int at = i + 2;
                    while (at < text->Length && !(text[at] >= L'@' && text[at] <= L'~')) at++;
                    i = at;
                }
                else if (kind == L']')
                {
                    int at = i + 2;
                    while (at < text->Length && text[at] != L'\x07' && !(text[at] == L'\x1b' && at + 1 < text->Length && text[at + 1] == L'\\')) at++;
                    if (at < text->Length && text[at] == L'\x1b') at++;
                    i = at;
                }
                else i++;
            }
            return out->ToString();
        }
        // the console echoes what was typed after the prompt: "0:000> p" is the command, not an answer
        static String^ WithoutEcho(String^ said, String^ asked, String^ markerCommand)
        {
            bool droppedAsked = false, droppedMarker = false;
            StringBuilder^ out = gcnew StringBuilder();
            for each (String^ l in Lines(said))
            {
                String^ bare = WithoutPrompt(l)->Trim();
                if (!droppedAsked && bare == asked->Trim()) { droppedAsked = true; continue; }
                if (!droppedMarker && bare == markerCommand->Trim()) { droppedMarker = true; continue; }
                out->Append(l); out->Append("\n");
            }
            return out->ToString();
        }

        // ---- the registers and memory ----
        // gdb: "pc  0x1184  4484" / "A4 0x1 1"; lldb: "rax = 0x..."; cdb: "rax=... rbx=..." several to a line
        static List<RegisterValue^>^ ReadRegisters(DebuggerKind kind, String^ said, String^ marker)
        {
            List<RegisterValue^>^ r = gcnew List<RegisterValue^>();
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker) continue;
                if (kind == DebuggerKind::Cdb || line->Contains("="))
                {
                    for each (String^ part in line->Split(gcnew array<wchar_t>{ L' ', L'\t' }, StringSplitOptions::RemoveEmptyEntries))
                    {
                        int eq = part->IndexOf(L'=');
                        if (eq <= 0 || eq == part->Length - 1) continue;
                        r->Add(gcnew RegisterValue(part->Substring(0, eq), part->Substring(eq + 1)));
                    }
                    // lldb: "rax = 0x0000000000000001"
                    if (r->Count == 0 || kind == DebuggerKind::Lldb)
                    {
                        int eq = line->IndexOf(" = ");
                        if (eq > 0 && kind == DebuggerKind::Lldb) r->Add(gcnew RegisterValue(line->Substring(0, eq)->Trim(), line->Substring(eq + 3)->Trim()));
                    }
                    continue;
                }
                array<String^>^ parts = line->Split(gcnew array<wchar_t>{ L' ', L'\t' }, StringSplitOptions::RemoveEmptyEntries);
                if (parts->Length >= 2 && parts[1]->StartsWith("0x")) r->Add(gcnew RegisterValue(parts[0], parts[1]));
            }
            return r;
        }

        // gdb: "0x1000 <sym>:\t0x01\t0x02 ..."; lldb: "0x1000: 0x01 0x02"; cdb: "00000000`00001000  01 02 03 ... ascii"
        static array<Byte>^ ReadMemoryBytes(DebuggerKind kind, String^ said, String^ marker, int wanted)
        {
            List<Byte>^ bytes = gcnew List<Byte>();
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw)->Trim();
                if (line->Length == 0 || line == marker || ComplaintIn(line)->Length > 0) continue;
                if (kind == DebuggerKind::Cdb)
                {
                    // "00000000`00001000  01 02 03 04 ff 00 ab cd-ef 00 ..." - cdb joins the eighth and ninth bytes with a dash
                    array<String^>^ parts = line->Split(gcnew array<wchar_t>{ L' ', L'-' }, StringSplitOptions::RemoveEmptyEntries);
                    for (int i = 1; i < parts->Length && bytes->Count < wanted; i++)
                    {
                        if (parts[i]->Length != 2 || !IsHex(parts[i][0]) || !IsHex(parts[i][1])) break;
                        bytes->Add((Byte)Convert::ToInt32(parts[i], 16));
                    }
                    continue;
                }
                int colon = line->IndexOf(L':');
                if (colon < 0) continue;
                for each (String^ tok in line->Substring(colon + 1)->Split(gcnew array<wchar_t>{ L' ', L'\t' }, StringSplitOptions::RemoveEmptyEntries))
                {
                    if (!tok->StartsWith("0x") || tok->Length > 4 || bytes->Count >= wanted) continue;
                    bytes->Add((Byte)Convert::ToInt32(tok->Substring(2), 16));
                }
            }
            return bytes->ToArray();
        }

        // ---- White's lines ----
        static String^ StopLine(String^ file, int line, String^ function)
        {
            return "stopped at " + Path::GetFileName(file == nullptr ? String::Empty : file) + ":" + line + (String::IsNullOrEmpty(function) ? String::Empty : " in " + function);
        }
        static String^ LookingAt(DebugFrame^ frame)
        {
            String^ where = Path::GetFileName(frame->File == nullptr ? String::Empty : frame->File) + ":" + frame->Line;
            if (String::IsNullOrEmpty(frame->Function)) return "the variables are those of " + where;
            return "the variables are " + frame->Function + "'s, at " + where;
        }
        static String^ FrameLine(DebugFrame^ frame, bool looking)
        {
            return (looking ? "> " : "  ") + frame->Function + "   " + Path::GetFileName(frame->File == nullptr ? String::Empty : frame->File) + ":" + frame->Line;
        }
        static String^ VariableLine(DebugVariable^ v)
        {
            String^ said = "  " + v->Name + " = " + v->Value;
            if (!String::IsNullOrEmpty(v->Type)) said += "   [" + v->Type + "]";
            return said;
        }
        static String^ WatchLine(DebugWatch^ w) { return "  " + w->Expression + " = " + (w->Ok ? w->Value : "[" + w->Value + "]"); }

        static bool Digits(String^ s)
        {
            if (String::IsNullOrEmpty(s)) return false;
            for each (wchar_t c in s) if (c < L'0' || c > L'9') return false;
            return true;
        }
        static int ParseInt(String^ s, int base)
        {
            int i = 0, value = 0;
            String^ t = s->TrimStart();
            while (i < t->Length)
            {
                int d = HexDigit(t[i]);
                if (d < 0 || d >= base) break;
                value = value * base + d;
                i++;
            }
            return value;
        }

    private:
        static bool IsHex(wchar_t c) { return (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') || (c >= L'A' && c <= L'F'); }
        static bool HasDigit(String^ s)
        {
            for each (wchar_t c in s) if (c >= L'0' && c <= L'9') return true;
            return false;
        }
        static int HexDigit(wchar_t c)
        {
            if (c >= L'0' && c <= L'9') return c - L'0';
            if (c >= L'a' && c <= L'f') return 10 + c - L'a';
            if (c >= L'A' && c <= L'F') return 10 + c - L'A';
            return -1;
        }
        static bool SourceEcho(String^ line)
        {
            String^ rest = line->Trim();
            if (rest->StartsWith("-> ")) rest = rest->Substring(3)->Trim();
            int i = 0;
            while (i < rest->Length && Char::IsDigit(rest[i])) i++;
            if (i == 0) return false;
            while (i < rest->Length && rest[i] == L' ') i++;
            return i < rest->Length && rest[i] == L'\t';
        }
        static bool LldbOwn(String^ line)
        {
            String^ bare = line->Trim();
            return bare->StartsWith("* thread #") || bare->StartsWith("frame #") || bare == "^" || line->StartsWith("Process ") || line->StartsWith("Target ");
        }
        static bool GdbOwn(String^ line)
        {
            if (line->StartsWith("Starting program:") || line->StartsWith("Continuing.") || line->StartsWith("Breakpoint ") || line->StartsWith("[") ||
                line->StartsWith("Using host ") || line->StartsWith("Reading symbols")) return true;
            // a signal's stop and end (sim6747 1.13, vm6747 1.8), and the frame line a stop shows: "#1  0x... in main () at
            // main.c:12", "0xc0001234 in put ()" - a frame number, an address or a place makes it the debugger's
            if (GdbSignal(line)->Length > 0 || GdbEndSignal(line)->Length > 0 || line->StartsWith("The program no longer exists.") ||
                line->StartsWith("The program is not being run.")) return true;
            // the place is the whole path the source was compiled by, spaces and all ("... at D:/My Documents/p/main.c:8", with
            // backslashes); with a place the line is the debugger's without a number or an address too ("put () at main.c:8");
            // finish's "Run till exit from #0 ..." and a C++ name written out whole (WP3.2, the full-scale audit's D22)
            if (GdbLines::Echo(line)) return true;
            return line->StartsWith("Missing ") && (line->Contains("debuginfo") || line->Contains("try:"));
        }
        static bool OurCdbCommand(String^ bare)
        {
            for each (String^ s in gcnew array<String^>{ "g", "p", "t", "gu", "k", "q", "ln", "dv", "l+t", "l+s", "n 10", ".lines -e", ".lastevent", ".echo", ".printf" })
                if (bare == s) return true;
            return bare->StartsWith("bp ") || bare->StartsWith("bu ") || bare->StartsWith("bc ") || bare->StartsWith(".printf ") || bare->StartsWith(".step_filter ");
        }
        static bool CdbOwn(String^ line)
        {
            String^ bare = line->Trim();
            if (OurCdbCommand(bare)) return true;
            if (CdbPaused(bare)) return true;
            if (bare->StartsWith("Breakpoint ") || bare->StartsWith("Last event:") || bare->StartsWith("debugger time:") || bare->StartsWith("ModLoad:")) return true;
            if (bare->Contains("!") && bare->EndsWith(":")) return true;
            if (bare->StartsWith("(") && bare->Contains("!")) return true;
            if (bare->Contains("`") && bare->Length > 0 && IsHex(bare[0])) return true;
            if (bare->EndsWith(")") && (bare->ToLowerInvariant()->Contains(".c(") || bare->ToLowerInvariant()->Contains(".cpp(") || bare->ToLowerInvariant()->Contains(".h("))) return true;   // MAIN.C(12) as main.c(12)
            // ln's place for any source ("matrix.shl(12)", "list.hpp(40)"): a path with an extension and a line number
            int open = bare->LastIndexOf(L'(');
            if (open > 0 && bare->EndsWith(")") && Digits(bare->Substring(open + 1, bare->Length - open - 2)) &&
                (Path::HasExtension(bare->Substring(0, open)) || Path::IsPathRooted(bare->Substring(0, open)))) return true;
            return false;
        }
        static bool CdbRefused(String^ line) { return line->Contains("Couldn't resolve") || line->Contains("<<gride") || line->Contains("rror"); }
        static UInt64 LldbFrameAddress(String^ said)
        {
            for each (String^ raw in Lines(said))
            {
                String^ line = WithoutPrompt(raw);
                int frame = line->IndexOf("frame #0:");
                if (frame < 0) continue;
                int hex = line->IndexOf("0x", frame);
                if (hex < 0) continue;
                return ParseHex64(line->Substring(hex + 2));
            }
            return 0;
        }
        static UInt64 CdbStopAddress(String^ said)
        {
            array<String^>^ all = Lines(said);
            UInt64 found = 0;
            for (int i = 0; i + 1 < all->Length; i++)
            {
                String^ head = WithoutPrompt(all[i])->Trim();
                if (!head->Contains("!") || !head->EndsWith(":") || head->Contains(" ")) continue;
                String^ word = WithoutPrompt(all[i + 1])->Trim();
                int sp = word->IndexOfAny(gcnew array<wchar_t>{ L' ', L'\t' });
                if (sp >= 0) word = word->Substring(0, sp);
                String^ hex = word->Replace("`", String::Empty);
                if (hex->Length == 0 || !IsHex(hex[0])) continue;
                found = ParseHex64(hex);
            }
            return found;
        }
        static UInt64 ParseHex64(String^ s)
        {
            UInt64 v = 0;
            for each (wchar_t c in s)
            {
                int d = HexDigit(c);
                if (d < 0) break;
                v = v * 16 + (UInt64)d;
            }
            return v;
        }
        static String^ AfterFrameNumber(DebuggerKind kind, String^ line)
        {
            if (kind == DebuggerKind::Lldb)
            {
                int frame = line->IndexOf("frame #");
                if (frame < 0) return String::Empty;
                int colon = line->IndexOf(L':', frame);
                return colon < 0 ? String::Empty : line->Substring(colon + 1)->Trim();
            }
            if (line->Length == 0 || line[0] != L'#') return String::Empty;
            int i = 1;
            while (i < line->Length && Char::IsDigit(line[i])) i++;
            return i == 1 ? String::Empty : line->Substring(i)->Trim();
        }
        static bool CdbFrameIn(String^ line, String^% file, int% ln, String^% function)
        {
            file = String::Empty; ln = 0; function = String::Empty;
            int open = line->LastIndexOf(L'['), close = line->LastIndexOf(L']');
            if (open < 0 || close < 0 || close < open) return false;
            String^ where = line->Substring(open + 1, close - open - 1);
            int sign = where->LastIndexOf(" @ ");
            if (sign < 0) return false;
            String^ tail = where->Substring(sign + 3)->Trim();
            if (!Digits(tail)) return false;
            file = where->Substring(0, sign)->Trim();
            ln = ParseInt(tail, 10);
            String^ call = line->Substring(0, open)->Trim();
            int space = call->LastIndexOfAny(gcnew array<wchar_t>{ L' ', L'\t' });
            if (space >= 0) call = call->Substring(space + 1);
            int bang = call->IndexOf(L'!');
            if (bang < 0) return false;
            call = call->Substring(bang + 1);
            int end = call->IndexOfAny(gcnew array<wchar_t>{ L'+', L' ', L'\t', L'(' });
            function = (end < 0 ? call : call->Substring(0, end))->Trim();
            return true;
        }
    };

    // ---- a linked C6747 image's line table (dbg_imageHasLines) ------------------------------------------
    public ref class ElfImage abstract sealed
    {
    public:
        // a 32-bit little-endian ELF whose .debug_line has a unit whose first opcode sets an address inside an executable section
        static bool HasLines(String^ out, String^% why)
        {
            why = String::Empty;
            array<Byte>^ d;
            try { if (!File::Exists(out)) { why = "the image is not there"; return false; } d = File::ReadAllBytes(out); }
            catch (Exception^) { why = "the image is not there"; return false; }
            if (d->Length < 52 || d[0] != 0x7f || d[1] != 'E' || d[2] != 'L' || d[3] != 'F' || d[4] != 1) { why = "the image is not a 32-bit ELF"; return false; }
            UInt32 shoff = U32(d, 32); int shentsize = U16(d, 46), shnum = U16(d, 48), shstrndx = U16(d, 50);
            if (shentsize < 40 || (Int64)shoff + (Int64)shnum * shentsize > d->Length || shstrndx >= shnum) { why = "the image's section table is not readable"; return false; }
            UInt32 strOff = U32(d, (int)shoff + shstrndx * shentsize + 16);
            List<KeyValuePair<UInt32, UInt32>>^ code = gcnew List<KeyValuePair<UInt32, UInt32>>();
            UInt32 lineOff = 0, lineSize = 0;
            for (int i = 0; i < shnum; i++)
            {
                int h = (int)shoff + i * shentsize;
                int name = (int)(strOff + U32(d, h));
                String^ n = name < d->Length ? CString(d, name) : String::Empty;
                UInt32 flags = U32(d, h + 8), addr = U32(d, h + 12), off = U32(d, h + 16), size = U32(d, h + 20);
                if ((flags & 4) != 0) code->Add(KeyValuePair<UInt32, UInt32>(addr, addr + size));
                if (n == ".debug_line" && size != 0) { lineOff = off; lineSize = size; }
            }
            if (lineSize == 0) { why = "the image carries no .debug_line"; return false; }
            if ((Int64)lineOff + lineSize > d->Length) { why = "the image's .debug_line runs past its end"; return false; }
            for (Int64 at = lineOff; at + 10 <= (Int64)lineOff + lineSize;)
            {
                UInt32 unitLen = U32(d, (int)at);
                if (unitLen == 0xffffffffu || unitLen < 6) break;
                Int64 unitEnd = at + 4 + unitLen;
                Int64 prog = at + 10 + U32(d, (int)at + 6);
                if (prog + 7 <= unitEnd && prog + 7 <= d->Length && d[(int)prog] == 0 && d[(int)prog + 2] == 2)
                {
                    UInt32 a = U32(d, (int)prog + 3);
                    for each (KeyValuePair<UInt32, UInt32> k in code) if (a >= k.Key && a < k.Value) return true;
                }
                if (unitEnd <= at) break;
                at = unitEnd;
            }
            why = "the image's .debug_line has no row in the program's code";
            return false;
        }
    private:
        static UInt32 U32(array<Byte>^ d, int at) { return at + 4 > d->Length ? 0u : (UInt32)d[at] | ((UInt32)d[at + 1] << 8) | ((UInt32)d[at + 2] << 16) | ((UInt32)d[at + 3] << 24); }
        static int U16(array<Byte>^ d, int at) { return at + 2 > d->Length ? 0 : d[at] | (d[at + 1] << 8); }
        static String^ CString(array<Byte>^ d, int at)
        {
            int end = at;
            while (end < d->Length && d[end] != 0) end++;
            return System::Text::Encoding::ASCII->GetString(d, at, end - at);
        }
    };

    // White's sentences about a Shalimar program (src/shalimar/session.cpp)
    public ref class ShalimarWords abstract sealed
    {
    public:
        literal String^ SaysWhereOnly = "a Shalimar program says where it is, not what is in it";
        literal String^ SaysHowDeepOnly = "a Shalimar program reports how deep it is, not what called it";
        literal String^ ReleaseHasNoSession = "release links a runtime with no debugger in it";
        literal String^ DidNotArm = "the program did not arm - it has no debugger in it";
        literal String^ StopsItself = "a Shalimar program stops itself - it needs no debugger at all";
    };

    // ---- which engine debugs a build (dbg_for, dbg_c6xBackend, dbg_whyNot, dbg_planFor) ------------------------
    public ref class DebugLaunch
    {
    public:
        DebugLaunch()
        {
            Kind = DebuggerKind::None; Tool = nullptr; Session = nullptr; Command = String::Empty; WorkDir = String::Empty;
            Backend = String::Empty; BackendWhy = String::Empty; WhyNot = String::Empty; Program = String::Empty; Blind = gcnew List<String^>();
            Environment = gcnew List<String^>();
        }
        property DebuggerKind Kind;
        property ToolEntry^ Tool;               // the debugger's definition in toolchain.json (its session)
        property ToolSession^ Session;
        property String^ Command;               // the command line that starts it
        property String^ WorkDir;
        property List<String^>^ Environment;    // NAME=value the child starts with (the session's)
        property String^ Backend;               // vm6747 / sim6747 / cdb / gdb / lldb
        property String^ BackendWhy;            // why vm6747 when sim6747 was not chosen
        property String^ WhyNot;                // the sentence when nothing can debug the build
        property String^ Program;               // what the debugger is given
        property List<String^>^ Blind;          // the parts (folders) carrying no debug information
        property bool Possible { bool get() { return Kind != DebuggerKind::None && Session != nullptr && Command->Length > 0; } }
    };

    public ref class DebuggerChoice abstract sealed
    {
    public:
        // what the window debugs: the active configuration's program (the .out on tms6747), the assembly the
        // emulator runs (the object folder, as Emulate), whether it is a Shalimar program, the Shalimar runtime's assembly
        static DebugLaunch^ For(GrideProject^ p, IdeSettings^ s)
        {
            BuildConfiguration^ cfg = p->ActiveConfig();
            bool shalimar = ProgramLauncher::HasShalimar(p, s);
            TargetInfo^ t = TargetInfo::Get(p->TargetValue);
            String^ shmrt = shalimar && t->Emulated ? IdeSettingsPaths::FindShalimarRuntimeAsm(ToolchainFile::Current->LibraryByKind(t->Arch, "shalimarRuntime"), BuildEngine::IsDebugConfig(cfg->Name)) : nullptr;
            return For(p, cfg, s, BuildEngine::OutputFileOf(p), p->ObjectDirectory(), shalimar, shmrt);
        }

        // program: the build's program (the .out on tms6747); assembly: what the emulator runs (a .s, or the folder
        // of them); shalimar: a Shalimar program, which stops itself where no debugger reads it (White's dbg_planFor:
        // the session only where the engine would be none - cdb and the emulator read a Debug build)
        static DebugLaunch^ For(GrideProject^ p, BuildConfiguration^ cfg, IdeSettings^ s, String^ program, String^ assembly, bool shalimar, String^ shalimarRuntimeDir)
        {
            DebugLaunch^ l = gcnew DebugLaunch();
            TargetInfo^ ti = TargetInfo::Get(p->TargetValue);
            TargetEntry^ td = ti->Entry;
            String^ arch = ti->Arch;
            ToolchainFile^ defs = ToolchainFile::Current;
            ToolEntry^ compiler = CompilerOf(p, shalimar);
            String^ compilerName = compiler == nullptr ? Str("the compiler") : compiler->Name;
            ToolEntry^ shc = shalimar ? compiler : nullptr;
            ToolSession^ own = shc == nullptr ? nullptr : shc->Session;
            l->WorkDir = p->ProjectDir;
            l->Program = program;
            if (!BuildEngine::IsDebugConfig(cfg->Name))
            {
                l->WhyNot = String::Concat(shalimar ? Str(ShalimarWords::ReleaseHasNoSession) : Str("release is built without -g"), " - choose Debug on the toolbar, then F8");
                return l;
            }
            bool emitsLines = compiler == nullptr || !compiler->TakesArch() || (td != nullptr && !String::IsNullOrEmpty(td->DebugInfo));
            if (!emitsLines && own == nullptr)
            {
                l->WhyNot = String::Format("{0} generates MASM for {1}, which carries no line table", compilerName, arch);
                return l;
            }
            if (td != nullptr && td->Emulated)
            {
                ToolDefinition^ vmTool = ti->EmulatorId == nullptr ? nullptr : s->GetTool(ti->EmulatorId);
                ToolDefinition^ simTool = ti->RunnerId == nullptr ? nullptr : s->GetTool(ti->RunnerId);
                String^ vm = vmTool == nullptr ? nullptr : vmTool->ResolvedPath();
                String^ sim = simTool == nullptr ? nullptr : simTool->ResolvedPath();
                ToolEntry^ vmDef = defs->ToolForArch(arch, "emulator");
                ToolEntry^ simDef = defs->ToolForArch(arch, "simulator");
                String^ simName = simDef == nullptr ? Str("sim6747") : simDef->Name;
                if (vmDef == nullptr || String::IsNullOrEmpty(vm) || !File::Exists(vm))
                {
                    String^ vmName = vmDef == nullptr ? Str("vm6747") : vmDef->Name;
                    if (own != nullptr) return OwnSession(l, shc, own, arch, String::Concat("no ", vmName, " beside GRIDE"), true, simDef, sim, program);
                    l->WhyNot = String::Format("{0} is not beside GRIDE and not on the PATH - the VM6747 emulator is the debugger for {1} ({0} --debug); name one with ${2}",
                                               vmName, arch, vmDef == nullptr ? Str("VM6747") : vmDef->Lookup->Env);
                    return l;
                }
                l->Kind = DebuggerKind::C6x;
                String^ why;
                String^ backend = C6xBackend(assembly, program, sim, simName, vmDef->Name, SettingName(s->EffectiveC6747Debugger()), why);
                l->BackendWhy = why;
                l->Backend = backend;
                if (backend == simName && simDef != nullptr)
                {
                    l->Tool = simDef; l->Session = simDef->Session; l->Program = program;
                    l->Command = String::Concat(PathUtil::Quote(sim), " ", simDef->OperationArgs("debug")->Replace("$(Program)", program)->Replace("$(ShalimarRuntimeDir)", String::Empty)->Trim());
                }
                else
                {
                    l->Tool = vmDef; l->Session = vmDef->Session; l->Program = assembly;
                    String^ rt = shalimar && !String::IsNullOrEmpty(shalimarRuntimeDir) ? PathUtil::Quote(shalimarRuntimeDir) : String::Empty;
                    l->Command = String::Concat(PathUtil::Quote(vm), " ", vmDef->OperationArgs("debug")->Replace("$(Program)", ProgramLauncher::AssemblyFiles(assembly))->Replace("$(ShalimarRuntimeDir)", rt)->Trim());
                }
                if (l->Session == nullptr) l->WhyNot = String::Concat(l->Tool->Name, " has no session in toolchain.json - nothing knows how to drive it");
                return l;
            }
            if (td != nullptr && td->Host)
            {
                // GRIDE's own debugger where it is beside GRIDE: the PDB of GRIDE's link (or link.exe's), read
                // through dbghelp, driven in cdb's words - first, unless Tools > Options names cdb (then it
                // stands in where cdb is not installed)
                String^ choice = IdeSettings::Choice(s->WindowsDebugger, gcnew array<String^>{ "gride-dbg", "cdb" });
                ToolEntry^ ownDbg = defs->ToolForArch(arch, "ownDebugger");
                ToolDefinition^ ownTool = ti->Kind == TargetKind::Windows ? s->GetTool(ToolIds::WinOwnDebugger) : nullptr;
                String^ ownExe = ownTool == nullptr ? nullptr : ownTool->ResolvedPath();
                bool ownHere = ownDbg != nullptr && ownDbg->Session != nullptr && ownDbg->Operation("debug") != nullptr && !String::IsNullOrEmpty(ownExe) && File::Exists(ownExe);
                if (ownHere && choice != "cdb") return OwnDebugger(l, ownDbg, ownExe, program, String::Empty);
                // c90's, cpp11's and shalimar's Debug builds on x86_64-windows: CodeView in a PDB, which cdb reads
                ToolEntry^ cdb = defs->ToolForArch(arch, "debugger");
                ToolDefinition^ cdbTool = ti->Kind == TargetKind::Windows ? s->GetTool(ToolIds::WinDebugger) : nullptr;
                String^ exe = cdbTool == nullptr ? nullptr : cdbTool->ResolvedPath();
                if (cdb == nullptr || String::IsNullOrEmpty(exe) || !File::Exists(exe))
                {
                    String^ cdbName = cdb == nullptr ? Str("cdb") : cdb->Name;
                    if (ownHere) return OwnDebugger(l, ownDbg, ownExe, program, String::Format("the setting asks for {0}, which is not installed - {1} stands in", cdbName, ownDbg->Name));
                    // the debugger named for the role fallbackDebugger stands in where it is found (not White's: cdb alone there)
                    ToolEntry^ fb = defs->ToolForArch(arch, "fallbackDebugger");
                    ToolDefinition^ fbTool = ti->Kind == TargetKind::Windows ? s->GetTool(ToolIds::WinFallbackDebugger) : nullptr;
                    String^ fbExe = fbTool == nullptr ? nullptr : fbTool->ResolvedPath();
                    if (fb != nullptr && fb->Session != nullptr && fb->Operation("debug") != nullptr && !String::IsNullOrEmpty(fbExe) && File::Exists(fbExe))
                    {
                        l->Kind = DebugTranscript::DialectOf(fb->Session->Dialect);
                        if (l->Kind == DebuggerKind::None) l->Kind = DebuggerKind::Lldb;
                        l->Tool = fb; l->Session = fb->Session; l->Backend = fb->Name;
                        l->BackendWhy = String::Format("{0} is not installed - {1} stands in", cdbName, fb->Name);
                        l->Command = String::Concat(PathUtil::Quote(fbExe), " ", fb->OperationArgs("debug")->Replace("$(Program)", program)->Replace("$(OutDir)", Path::GetDirectoryName(program))->Trim());
                        return l;
                    }
                    if (own != nullptr) return OwnSession(l, shc, own, arch, String::Concat(cdbName, " is not installed"), false, nullptr, nullptr, program);
                    l->WhyNot = String::Concat(compilerName, " writes a .pdb and cdb reads one, but cdb is not installed - add Debugging Tools for Windows");
                    return l;
                }
                l->Kind = DebuggerKind::Cdb;
                l->Tool = cdb; l->Session = cdb->Session; l->Backend = cdb->Name;
                if (choice == "gride-dbg") l->BackendWhy = String::Format("the setting asks for {0}, which is not beside GRIDE - {1} stands in", ownDbg == nullptr ? Str("gride-dbg") : ownDbg->Name, cdb->Name);
                else if (choice == "cdb" && ownHere) l->BackendWhy = String::Concat("the setting asks for ", cdb->Name);
                l->Command = String::Concat(PathUtil::Quote(exe), " ", cdb->OperationArgs("debug")->Replace("$(Program)", program)->Replace("$(OutDir)", Path::GetDirectoryName(program))->Trim());
                if (l->Session == nullptr) l->WhyNot = String::Concat(cdb->Name, " has no session in toolchain.json - nothing knows how to drive it");
                return l;
            }
            // a cross target: its debugger lives on its own machine
            ToolEntry^ theirs = td == nullptr ? nullptr : defs->ToolForArch(arch, "debugger");
            l->WhyNot = String::Format("the program is built for {0} - debug it there{1}; here {0} only reaches assembly", arch, theirs == nullptr ? String::Empty : String::Concat(", with ", theirs->Name));
            return l;
        }

        // GRIDE's own debugger for the program, why saying what put it there when the setting asked for another
        static DebugLaunch^ OwnDebugger(DebugLaunch^ l, ToolEntry^ ownDbg, String^ ownExe, String^ program, String^ why)
        {
            l->Kind = DebugTranscript::DialectOf(ownDbg->Session->Dialect);
            if (l->Kind == DebuggerKind::None) l->Kind = DebuggerKind::Cdb;
            l->Tool = ownDbg; l->Session = ownDbg->Session; l->Backend = ownDbg->Name; l->BackendWhy = why;
            l->Command = String::Concat(PathUtil::Quote(ownExe), " ", ownDbg->OperationArgs("debug")->Replace("$(Program)", program)->Replace("$(OutDir)", Path::GetDirectoryName(program))->Trim());
            return l;
        }

        // where main() starts, for a stop there (F10 / F11 with nothing debugged): C's and C++'s "int main(",
        // Shalimar's "fun <> = main("; false when no source of the project has one
        static bool EntryOf(GrideProject^ p, String^% file, int% line)
        {
            file = nullptr; line = 0;
            if (p == nullptr) return false;
            Regex^ c = gcnew Regex("^\\s*(int|void)?\\s*main\\s*\\(");
            Regex^ shalimar = gcnew Regex("^\\s*fun\\s*<[^>]*>\\s*=\\s*main\\s*\\(");
            for each (String^ rel in p->SourceFiles)
            {
                String^ f = p->ResolvePath(rel);
                if (!File::Exists(f) || TargetInfo::IsHeader(Path::GetExtension(f))) continue;
                array<String^>^ lines;
                try { lines = File::ReadAllLines(f); } catch (Exception^) { continue; }
                for (int i = 0; i < lines->Length; i++)
                    if (c->IsMatch(lines[i]) || shalimar->IsMatch(lines[i])) { file = f; line = i + 1; return true; }
            }
            return false;
        }

        // White's session for a Shalimar program where no engine reads it: the program itself, started with
        // the session's environment - or, on tms6747, its .out under the simulator's session operation
        // (White's sessionCommand); why says which engine was not there
        static DebugLaunch^ OwnSession(DebugLaunch^ l, ToolEntry^ shc, ToolSession^ own, String^ arch, String^ why,
                                       bool underSimulator, ToolEntry^ simDef, String^ simulator, String^ program)
        {
            l->Kind = DebuggerKind::Shalimar; l->Tool = shc; l->Session = own; l->Backend = "the program itself"; l->Program = program;
            l->Blind->Clear();
            for each (KeyValuePair<String^, String^> kv in own->Environment) l->Environment->Add(String::Concat(kv.Key, "=", kv.Value));
            if (!underSimulator)
            {
                l->BackendWhy = String::Concat(why, " - the program's own session");
                l->Command = PathUtil::Quote(program);
                return l;
            }
            String^ simName = simDef == nullptr ? Str("sim6747") : simDef->Name;
            String^ head = String::Format("a Shalimar program on {0} stops itself under {1} on its .out - ", arch, simName);
            if (simDef == nullptr || String::IsNullOrEmpty(simulator) || !File::Exists(simulator)) { l->WhyNot = String::Concat(head, "no ", simName, " beside GRIDE"); return l; }
            if (!File::Exists(program)) { l->WhyNot = String::Concat(head, "the build left no ", Path::GetFileName(program)); return l; }
            if (simDef->Operation("session") == nullptr) { l->WhyNot = String::Concat(head, simName, " has no 'session' operation in toolchain.json"); return l; }
            l->BackendWhy = String::Concat(why, " - the program's own session under ", simName);
            l->Command = String::Concat(PathUtil::Quote(simulator), " ", simDef->OperationArgs("session")->Replace("$(Program)", program)->Trim());
            return l;
        }

        // White's dbg_c6xBackend with GRIDE's setting over it: auto (the simulator on the .out when it is this
        // build's and carries the program's lines), sim6747, vm6747; why says what decided it when the fallback was taken
        static String^ C6xBackend(String^ assembly, String^ out, String^ simulator, String^ simName, String^ vmName, String^ setting, String^% why)
        {
            why = String::Empty;
            bool haveSim = !String::IsNullOrEmpty(simulator) && File::Exists(simulator);
            if (String::Compare(setting, vmName, true) == 0 || String::Compare(setting, "vm6747", true) == 0) { why = "the setting asks for the emulator"; return vmName; }
            if (String::Compare(setting, simName, true) == 0 || String::Compare(setting, "sim6747", true) == 0)
            {
                if (haveSim && File::Exists(out)) return simName;
                why = !haveSim ? String::Format("the setting asks for {0}, and none is beside GRIDE", simName)
                               : String::Format("the setting asks for {0}, and the build left no {1}", simName, Path::GetFileName(out));
                return vmName;
            }
            if (!haveSim) { why = String::Concat("no ", simName, " beside GRIDE"); return vmName; }
            if (!File::Exists(out)) { why = String::Format("the build left no {0} (asm6x, lnk6x and RTS6x make one)", Path::GetFileName(out)); return vmName; }
            try
            {
                if (!String::IsNullOrEmpty(assembly) && (File::Exists(assembly) || Directory::Exists(assembly)))
                {
                    DateTime builtOut = File::GetLastWriteTimeUtc(out);
                    DateTime builtAsm = Directory::Exists(assembly) ? NewestIn(assembly) : File::GetLastWriteTimeUtc(assembly);
                    if (builtOut < builtAsm) { why = String::Concat(Path::GetFileName(out), " is older than the assembly: not this build's"); return vmName; }
                }
            }
            catch (Exception^) { }
            String^ lines;
            if (!ElfImage::HasLines(out, lines)) { why = lines; return vmName; }
            return simName;
        }

        // the settings' C6747 debugger (a tool id, "" for White's choice) as the name the backend is chosen by
        static String^ SettingName(String^ id)
        {
            if (String::IsNullOrEmpty(id)) return "auto";
            ToolEntry^ e = ToolIds::EntryOf(id);
            return e == nullptr ? id : e->Name;
        }

    private:
        // the compiler whose line table the debugger reads: shalimar for a Shalimar program, else the project's word, else the language's
        static ToolEntry^ CompilerOf(GrideProject^ p, bool shalimar)
        {
            String^ id = ToolWords::ToolOfWord(p->Toolchain);
            if (shalimar && !ToolIds::IsShalimar(id)) id = ToolIds::CompilerShalimar;
            if (id == nullptr)
                id = p->LanguageValue == LanguageKind::Cpp11 ? Str(ToolIds::CompilerCpp11) : p->LanguageValue == LanguageKind::Shalimar ? Str(ToolIds::CompilerShalimar) : Str(ToolIds::CompilerC90);
            return ToolIds::EntryOf(id);
        }

        // the newest assembly file in a folder (GRIDE's object folder also holds the objects and the link's stamp,
        // written after the .out); every file where the folder holds no assembly
        static DateTime NewestIn(String^ dir)
        {
            String^ ext = String::Empty;
            for each (TargetEntry^ t in ToolchainFile::Current->Targets) if (t->Emulated && ext->Length == 0) ext = t->AssemblyExtension;
            array<String^>^ files = ext->Length > 0 ? Directory::GetFiles(dir, String::Concat("*", ext)) : gcnew array<String^>(0);
            if (files->Length == 0) files = Directory::GetFiles(dir);
            DateTime newest = DateTime::MinValue;
            for each (String^ f in files) { DateTime t = File::GetLastWriteTimeUtc(f); if (t > newest) newest = t; }
            return newest;
        }
    };

    // ---- the engine --------------------------------------------------------------------------------------
    public ref class ProcessDebugger : public DebugEngine
    {
    public:
        literal int AskTimeoutMs = 30000;        // White's readUntil
        literal int MoveTimeoutMs = 600000;      // a move waits for the program; Stop ends the wait

        ProcessDebugger(DebugLaunch^ launch)
        {
            this->launch = launch;
            session = launch->Session;
            kind = launch->Kind;
            dialect = session == nullptr ? DebuggerKind::None : DebugTranscript::DialectOf(session->Dialect);
            if (dialect == DebuggerKind::None) dialect = kind == DebuggerKind::C6x ? DebuggerKind::Gdb : kind;
            proc = nullptr; last = gcnew DebugStop(); moving = false;
            onConsole = session != nullptr && session->Console;
            gate = gcnew Object();
            Said = gcnew StringBuilder();
            entryFile = nullptr; entryLine = 0;
            faultSeen = String::Empty;
            localsSaid = String::Empty;
        }

        property String^ Name { virtual String^ get() override { return launch->Backend + " (" + (session == nullptr ? "no session" : session->Dialect) + ")"; } }
        property String^ Backend { virtual String^ get() override { return launch->Backend; } }
        property String^ BackendWhy { virtual String^ get() override { return launch->BackendWhy; } }
        property DebuggerKind Kind { DebuggerKind get() { return kind; } }
        property bool Running { bool get() { return proc != nullptr && proc->Running; } }
        property DebugStop^ LastStop { DebugStop^ get() { return last; } }
        // everything the debugger said in this session, for a report
        property StringBuilder^ Said;

        // White's start: the command, the preamble, the marker and the wait for it; then every breakpoint, then
        // run - to main's first line when F10 / F11 started it (StopAtEntry)
        virtual bool Start(String^ program, TargetKind target, String^ entryFile, int entryLine) override
        {
            if (!StartSession()) return false;
            this->entryFile = entryFile;
            this->entryLine = entryLine;
            BeginMove(StopAtEntry && !String::IsNullOrEmpty(entryFile) && entryLine > 0 ? "runToEntry" : "run", false);
            return true;
        }

        // the session without the run (the tests drive the moves themselves): false, with the reason printed, when nothing started
        bool StartSession()
        {
            if (session == nullptr) { Print(launch->WhyNot->Length > 0 ? launch->WhyNot : "no session"); return false; }
            Stop();
            exited = false; exitStatus = 0; currentFrame = 0; last = gcnew DebugStop();
            endText = String::Empty; faultSeen = String::Empty;
            proc = gcnew DebugProcess();
            String^ why;
            Print("[" + launch->Backend + "] " + launch->Command + (onConsole ? "   (on a pseudo-console)" : String::Empty));
            if (launch->BackendWhy->Length > 0) Print("(" + launch->BackendWhy + ")");
            for each (String^ b in launch->Blind) Print("(" + b + " carries no debug information - the debugger cannot stop in it)");
            bool started = onConsole ? proc->StartOnConsole(launch->Command, launch->WorkDir, launch->Environment, why)
                                     : proc->Start(launch->Command, launch->WorkDir, launch->Environment, why);
            if (!started) { Print("the debugger could not be started: " + why); proc = nullptr; return false; }
            for each (String^ line in session->Preamble) proc->Say(line);
            proc->Say(session->MarkerCommand);
            bool found;
            String^ said = proc->ReadUntil(session->Marker, AskTimeoutMs, found);
            Said->Append(said);
            if (!found)
            {
                Print("the debugger did not answer its first command - " + (said->Trim()->Length > 0 ? said->Trim() : "nothing came back"));
                proc->Stop(nullptr); proc = nullptr;
                return false;
            }
            SetState(DebugState::Running);
            SetEveryBreakpoint();
            return true;
        }

        virtual void Stop() override
        {
            DebugProcess^ p = proc;
            if (p == nullptr) { if (state != DebugState::Idle) { location = nullptr; SetState(DebugState::Idle); } return; }
            proc = nullptr;
            p->Stop(session == nullptr ? "quit" : session->Command("quit"));
            if (state != DebugState::Idle)
            {
                Print("Debugging stopped by user.");
                location = nullptr;
                SetState(DebugState::Terminated);
                SetState(DebugState::Idle);
            }
        }

        virtual void Continue() override { if (state == DebugState::Break) BeginMove("continue", false); }
        virtual void StepOver() override { if (state == DebugState::Break) BeginMove("stepOver", true); }
        virtual void StepInto() override { if (state == DebugState::Break) BeginMove("stepInto", true); }
        virtual void StepOut() override { if (state == DebugState::Break) BeginMove("stepOut", false); }
        // Break All (WP2.8, the full-scale audit's D8): the session's pause line - gride-dbg 1.7's ".break", sim6747 1.15's
        // and vm6747 1.10's "interrupt" - sent at once while a move waits for the program, as the program's input is;
        // the move's own wait reads the stop that follows. A session with none (cdb, gdb, lldb) cannot be interrupted
        virtual void BreakAll() override
        {
            DebugProcess^ p = proc;
            if (state != DebugState::Running || p == nullptr || !p->Running) return;
            if (!session->Has("pause")) { Print("a program running under " + launch->Backend + " cannot be interrupted here - it stops at a breakpoint or at its end"); return; }
            if (p->Say(session->Command("pause"))) Print("Break All: " + launch->Backend + " is asked to pause the program");
        }

        virtual void RunToCursor(String^ file, int line) override
        {
            if (state != DebugState::Break || !session->Has("runToLine")) { Continue(); return; }
            String^ said = Ask(Fill(session->Command("runToLine"), file, line));
            if (!said->Contains("Breakpoint") && !said->Contains("breakpoint")) { Print("no breakpoint at " + Path::GetFileName(file) + ":" + line + " - running on"); }
            BeginMove("continue", false);
        }

        // ---- the moves, synchronous (the tests' way in; the overrides above run these on a worker) ----
        DebugStop^ RunNow() { return MoveNow("run", false); }
        DebugStop^ RunToEntryNow(String^ file, int line) { entryFile = file; entryLine = line; return MoveNow("runToEntry", false); }
        DebugStop^ ContinueNow() { return MoveNow("continue", false); }
        DebugStop^ StepOverNow() { return MoveNow("stepOver", true); }
        DebugStop^ StepIntoNow() { return MoveNow("stepInto", true); }
        DebugStop^ StepOutNow() { return MoveNow("stepOut", false); }

        // ---- what the engine answers while stopped ----
        virtual List<DebugVariable^>^ Locals() override
        {
            if (state != DebugState::Break) return gcnew List<DebugVariable^>();
            if (dialect == DebuggerKind::Cdb) return DebugTranscript::ReadVariables(dialect, Ask(session->Command("locals")), session->Marker);
            if (dialect == DebuggerKind::Lldb) return DebugTranscript::ReadVariables(dialect, Ask(session->Command("locals")), session->Marker);
            // gdb lists no addresses and no types, so each variable is asked where it is and what it is (whatis: the
            // Type column, WP3.2 - an error leaves it empty)
            List<DebugVariable^>^ found = gcnew List<DebugVariable^>();
            if (session->Has("args")) found->AddRange(DebugTranscript::ReadVariables(dialect, Ask(session->Command("args")), session->Marker));
            localsSaid = Ask(session->Command("locals"));
            found->AddRange(DebugTranscript::ReadVariables(dialect, localsSaid, session->Marker));
            for each (DebugVariable^ v in found)
            {
                v->Address = AddressOf(v->Name);
                if (String::IsNullOrEmpty(v->Type)) v->Type = TypeOf(v->Name);
            }
            return found;
        }

        // from what the last "info locals" said: a function without variable information (WP3.2, the full-scale audit's
        // D22 - "the emulator has none" was said of every C6747 session, sim6747's too, and vm6747 has shown locals since 1.7)
        virtual String^ WhyNoLocals() override
        {
            if (!DebugTranscript::GdbLike(dialect)) return String::Empty;
            return GdbLines::NoLocalsWhy(localsSaid, launch->Backend);
        }

        virtual List<DebugFrame^>^ CallStack() override
        {
            if (state != DebugState::Break) return gcnew List<DebugFrame^>();
            List<DebugFrame^>^ frames = DebugTranscript::ReadFrames(dialect, Ask(session->Command("frames")), session->Marker);
            for each (DebugFrame^ f in frames) f->File = ResolveFile(f->File);
            return frames;
        }

        virtual bool SelectFrame(int index) override
        {
            if (state != DebugState::Break || !session->Has("frame")) return false;
            String^ said = Ask(session->Command("frame")->Replace("$(N)", DebuggerFrame(index).ToString()));
            if (said->Contains("error:") || said->Contains("No frame at level") || said->Contains("Invalid frame")) return false;
            currentFrame = index;
            ReadWatches();
            return true;
        }

        // the list's frame index (frames without source are not in it) as the debugger numbers its frames: a fault's
        // stack has the system's and the run-time's frames above the program's
        int DebuggerFrame(int index)
        {
            List<DebugFrame^>^ frames = DebugTranscript::ReadFrames(dialect, Ask(session->Command("frames")), session->Marker);
            return index >= 0 && index < frames->Count && frames[index]->Number >= 0 ? frames[index]->Number : index;
        }

        virtual String^ Evaluate(String^ expression) override
        {
            bool ok;
            return Evaluate(expression, ok);
        }

        virtual String^ Evaluate(String^ expression, bool% ok) override
        {
            ok = false;
            if (state != DebugState::Break || String::IsNullOrWhiteSpace(expression)) return String::Empty;
            String^ answer = Ask(session->Command("evaluate")->Replace("$(Expr)", expression));
            String^ value = DebugTranscript::ReadValue(dialect, answer, session->Marker);
            if (value->Length > 0) { ok = true; return value; }
            String^ why = DebugTranscript::Friendly(DebugTranscript::ComplaintIn(answer), expression);
            return why->Length == 0 ? "no answer" : why;
        }

        virtual String^ AddressOf(String^ expression) override
        {
            if (state != DebugState::Break || !session->Has("address")) return String::Empty;
            String^ answer = Ask(session->Command("address")->Replace("$(Expr)", expression));
            String^ value = DebugTranscript::ReadValue(dialect, answer, session->Marker);
            return value->Length == 0 ? String::Empty : DebugTranscript::AddressIn(value);
        }

        virtual String^ TypeOf(String^ expression) override
        {
            if (state != DebugState::Break || !session->Has("type")) return String::Empty;
            return DebugTranscript::ReadType(dialect, Ask(session->Command("type")->Replace("$(Expr)", expression)), session->Marker);
        }

        virtual bool SetVariable(String^ name, String^ value, String^% said) override
        {
            said = String::Empty;
            if (state != DebugState::Break || String::IsNullOrWhiteSpace(name) || String::IsNullOrWhiteSpace(value)) return false;
            String^ answer = Ask(session->Command("set")->Replace("$(Name)", name)->Replace("$(Value)", value));
            String^ why = DebugTranscript::Friendly(DebugTranscript::ComplaintIn(answer), name);
            if (why->Length > 0) { said = why; return false; }
            ReadWatches();
            return true;
        }

        virtual List<RegisterValue^>^ Registers() override
        {
            if (state != DebugState::Break || !session->Has("registers")) return gcnew List<RegisterValue^>();
            return DebugTranscript::ReadRegisters(dialect, Ask(session->Command("registers")), session->Marker);
        }

        virtual array<Byte>^ ReadMemory(UInt64 address, int length) override
        {
            if (state != DebugState::Break || !session->Has("memory")) return gcnew array<Byte>(0);
            String^ said = Ask(session->Command("memory")->Replace("$(Count)", length.ToString())->Replace("$(Address)", String::Format("0x{0:x}", address)));
            return DebugTranscript::ReadMemoryBytes(dialect, said, session->Marker, length);
        }

        // While the program runs the debugger takes no word: a breakpoint toggled then is remembered and sent before the
        // next move, at the program's next stop. It was dropped, though the gutter showed it (the review of 2026-12-02).
        virtual void BreakpointsChanged() override
        {
            if (state == DebugState::Break) SetEveryBreakpoint();
            else breakpointsStale = true;
        }

        // the program's input, where the session can hand it over (gride-dbg's ".input"): at once, even
        // while a move waits for the program, which may be waiting for this very line
        property bool TakesInput { virtual bool get() override { return session != nullptr && session->Has("input"); } }
        virtual bool SendInput(String^ line) override
        {
            DebugProcess^ p = proc;
            if (p == nullptr || !p->Running || !TakesInput) return false;
            return p->Say(session->Command("input")->Replace("$(Text)", line == nullptr ? String::Empty : line));
        }

        // one command, then the marker, then what came before it (White's ask)
        String^ Ask(String^ command)
        {
            DebugProcess^ p = proc;
            if (p == nullptr || !p->Running || session == nullptr) return String::Empty;
            Monitor::Enter(gate);
            try
            {
                p->Say(command);
                p->Say(session->MarkerCommand);
                bool found;
                String^ said = p->ReadUntil(session->Marker, AskTimeoutMs, found);
                Said->Append(said);
                if (!found) { Print("the debugger stopped answering"); p->Stop(nullptr); }
                if (onConsole) said = DebugTranscript::WithoutEcho(DebugTranscript::WithoutEscapes(said), command, session->MarkerCommand);
                return said;
            }
            finally { Monitor::Exit(gate); }
        }

    private:
        DebugLaunch^ launch;
        ToolSession^ session;
        DebuggerKind kind;
        DebuggerKind dialect;
        DebugProcess^ proc;
        DebugStop^ last;
        Object^ gate;
        volatile bool moving;
        bool breakpointsStale;          // toggled while the program ran: sent before the next move
        bool onConsole;
        String^ entryFile;      // where main() starts (Start's), for the stop there
        int entryLine;
        String^ faultSeen;      // the fault the program stopped on that going on ends it with: the end's cause
        String^ localsSaid;     // what the last "info locals" said, for WhyNoLocals (gdb-shaped sessions)

        String^ Fill(String^ templ, String^ file, int line)
        {
            // $(File) is the file's name alone, for a debugger that knows a source by its name (cdb, gdb, lldb);
            // $(Path) is its whole path, for one that tells two sources of one name apart by their folders
            // (gride-dbg 1.3, sim6747 1.8, vm6747 1.5)
            return templ->Replace("$(Path)", file)->Replace("$(File)", Path::GetFileName(file))->Replace("$(Line)", line.ToString());
        }

        // every stored breakpoint: clear, then break each (White's SetEveryBreakpoint)
        void SetEveryBreakpoint()
        {
            if (session->Has("clearBreakpoints")) Ask(session->Command("clearBreakpoints"));
            for each (KeyValuePair<String^, SortedSet<int>^> kv in breakpoints)
                for each (int line in kv.Value)
                {
                    // with its condition, by the session's breakIf (WP3.3, the full-scale audit's D17); a session
                    // without one (cdb's) sets it without, and says so
                    String^ condition = BreakConditions::Of(breakConditions, kv.Key, line);
                    String^ plain = Fill(session->Command("break"), kv.Key, line);
                    String^ command = BreakConditions::Command(plain, session->Has("breakIf") ? Fill(session->Command("breakIf"), kv.Key, line) : nullptr, condition);
                    if (command == nullptr)
                    {
                        Print("the breakpoint at " + Path::GetFileName(kv.Key) + ":" + line + " stops every time - this debugger takes no condition (" + condition + ")");
                        command = plain;
                    }
                    String^ said = Ask(command);
                    bool ok = dialect == DebuggerKind::Cdb ? !said->Contains("Couldn't resolve") && !said->Contains("Bp expression")
                                                           : said->Contains("Breakpoint") || said->Contains("breakpoint");
                    if (!ok) Print("no breakpoint at " + Path::GetFileName(kv.Key) + ":" + line + (command != plain ? " if " + condition : String::Empty) + " - " + said->Trim());
                }
        }

        ref class Move
        {
        public:
            Move(ProcessDebugger^ e, String^ c, bool s) { engine = e; command = c; stepping = s; }
            void Run(Object^) { engine->MoveNow(command, stepping); }
        private:
            ProcessDebugger^ engine; String^ command; bool stepping;
        };

        void BeginMove(String^ command, bool stepping)
        {
            if (moving) return;
            if (breakpointsStale && state == DebugState::Break) { breakpointsStale = false; SetEveryBreakpoint(); }
            moving = true;
            if (state != DebugState::Running) SetState(DebugState::Running);
            ThreadPool::QueueUserWorkItem(gcnew WaitCallback(gcnew Move(this, command, stepping), &Move::Run));
        }

        // White's afterMoving / afterStepping: the command, cdb's .lastevent and ln, the stop read, a
        // step that went nowhere repeated; then the state, the program's output and the watches
        DebugStop^ MoveNow(String^ commandId, bool stepping)
        {
            moving = true;
            try
            {
                if (state != DebugState::Running) state = DebugState::Running;
                DebugStop^ stop = commandId == "runToEntry" ? ToEntry() : stepping ? AfterStepping(commandId) : AfterMoving(commandId);
                if (commandId == "stepInto" && dialect == DebuggerKind::Cdb && stop->Stopped && stop->Fault->Length == 0 && !stop->Paused && AtFunctionEntry(stop->Said))
                {
                    DebugStop^ first = AfterStepping("stepOver");
                    first->Said = stop->Said + "\n" + first->Said;
                    stop = first;
                }
                int frame = PlaceFault(stop);
                Announce(stop, frame);
                return stop;
            }
            finally { moving = false; }
        }

        // F10 / F11 with nothing debugged: a breakpoint for once on main's line, the run to it, and on past
        // main's prologue to its first statement when the stop is main's entry (as a step into a function goes)
        DebugStop^ ToEntry()
        {
            if (session->Has("runToLine") && !String::IsNullOrEmpty(entryFile) && entryLine > 0)
            {
                String^ said = Ask(Fill(session->Command("runToLine"), entryFile, entryLine));
                bool ok = dialect == DebuggerKind::Cdb ? !said->Contains("Couldn't resolve") && !said->Contains("Bp expression") : true;
                if (!ok) Print("no stop at main's line " + Path::GetFileName(entryFile) + ":" + entryLine + " - running on");
            }
            DebugStop^ stop = AfterMoving("run");
            if (dialect == DebuggerKind::Cdb && stop->Stopped && !stop->Paused && stop->Function == "main" && AtFunctionEntry(stop->Said)) stop = AfterStepping("stepOver");
            return stop;
        }

        // a move's answer read a little at a time, the program's lines in it told as they come - the prompt
        // of a program waiting for its input among them - not when the move ends; told: how much of the
        // answer has been looked through for them
        String^ ReadMoving(DebugProcess^ p, bool% found, int% told)
        {
            StringBuilder^ all = gcnew StringBuilder();
            Stopwatch^ waited = Stopwatch::StartNew();
            found = false;
            told = 0;
            for (;;)
            {
                bool got;
                String^ part = p->ReadUntil(session->Marker, 150, got, true);
                all->Append(part);
                Said->Append(part);
                if (got) { found = true; break; }
                String^ text = all->ToString();
                int ended = text->LastIndexOf(L'\n') + 1;
                if (ended > told)
                {
                    for each (String^ line in DebugTranscript::ProgramOutput(dialect, text->Substring(told, ended - told), MarkerStart())) PrintProgram(line);
                    told = ended;
                }
                if (!p->Running || waited->ElapsedMilliseconds > MoveTimeoutMs) break;
            }
            return all->ToString();
        }

        DebugStop^ AfterMoving(String^ commandId)
        {
            String^ command = session->Command(commandId);
            DebugProcess^ p = proc;
            if (p == nullptr || !p->Running) { DebugStop^ gone = gcnew DebugStop(); gone->Exited = true; return gone; }
            String^ said;
            int told = 0;       // how much of said was looked through for the program's lines while the move went on
            Monitor::Enter(gate);
            try
            {
                p->Say(command);
                p->Say(session->MarkerCommand);
                bool found;
                if (onConsole)
                {
                    said = p->ReadUntil(session->Marker, MoveTimeoutMs, found);
                    Said->Append(said);
                    said = DebugTranscript::WithoutEcho(DebugTranscript::WithoutEscapes(said), command, session->MarkerCommand);
                }
                else said = ReadMoving(p, found, told);
                if (!found && p->Running) { Print("the debugger stopped answering"); p->Stop(nullptr); }
            }
            finally { Monitor::Exit(gate); }
            String^ untold = said->Substring(told);
            if (dialect == DebuggerKind::Cdb && session->Has("afterMove"))
            {
                String^ ev = Ask(session->Command("afterMove"));
                said += "\n" + ev;
                untold += "\n" + ev;
                if (!DebugTranscript::CdbSaysExit(ev) && session->Has("where"))
                {
                    String^ where = Ask(session->Command("where"));
                    said += "\n" + where;
                    untold += "\n" + where;
                }
            }
            for each (String^ line in DebugTranscript::ProgramOutput(dialect, untold, MarkerStart())) PrintProgram(line);
            DebugStop^ stop = DebugTranscript::ReadStop(dialect, said);
            if (proc == nullptr || !proc->Running) { if (!stop->Exited) stop->Stopped = false; }
            if (stop->Stopped)
            {
                if (stop->File->Length == 0) stop->File = last->File;
                if (stop->Function->Length == 0) stop->Function = last->Function;
                last = stop;
            }
            else if (stop->Exited) last = gcnew DebugStop();
            return stop;
        }

        DebugStop^ AfterStepping(String^ commandId)
        {
            DebugStop^ before = last;
            DebugStop^ stop = AfterMoving(commandId);
            String^ said = stop->Said;
            for (int again = 0; again < 16 && DebugTranscript::WentNowhere(dialect, before, stop); again++)
            {
                before = stop;
                stop = AfterMoving(commandId);
                said += "\n" + stop->Said;
            }
            stop->Said = said;
            return stop;
        }

        static bool AtFunctionEntry(String^ said)
        {
            array<String^>^ all = DebugTranscript::Lines(said);
            for (int i = all->Length - 1; i >= 0; i--)
            {
                String^ bare = all[i]->Trim();
                if (!bare->Contains("!") || !bare->EndsWith(":")) continue;
                return !bare->Contains("+0x") && !bare->Contains(" ");
            }
            return false;
        }

        String^ MarkerStart()
        {
            String^ m = session->Marker;
            int dash = m->IndexOf(L'-');
            return dash > 0 ? m->Substring(0, dash) : m;
        }

        // ---- a fault stop (D5): where to show it ----
        // A source of the program's own: there, and not the run-time's - those the session's step filter names by
        // their folders (gride-dbg's "*\toolchain\Windows\RT\*") - nor a header of the system's.
        bool OwnSource(String^ named)
        {
            if (String::IsNullOrEmpty(named)) return false;
            String^ file = ResolveFile(named);
            try { if (!File::Exists(file)) return false; } catch (Exception^) { return false; }
            if (RuntimeSource(file)) return false;
            if (sources->Count == 0) return true;
            for each (String^ f in sources) if (String::Compare(f, file, true) == 0) return true;
            return false;
        }
        bool RuntimeSource(String^ file)
        {
            for each (String^ line in session->Preamble)
            {
                if (!line->StartsWith(".step_filter")) continue;
                int open = line->IndexOf('"'), close = line->LastIndexOf('"');
                if (open < 0 || close <= open) continue;
                for each (String^ p in line->Substring(open + 1, close - open - 1)->Split(';'))
                {
                    String^ pattern = p->Trim();
                    if (pattern->IndexOfAny(gcnew array<wchar_t>{ L'\\', L'/' }) < 0) continue;
                    String^ re = "^" + System::Text::RegularExpressions::Regex::Escape(pattern)->Replace("\\*", ".*")->Replace("\\?", ".") + "$";
                    if (System::Text::RegularExpressions::Regex::IsMatch(file, re, System::Text::RegularExpressions::RegexOptions::IgnoreCase)) return true;
                }
            }
            return false;
        }

        // A fault is shown where the program's own code is. gdb's engines choose that frame themselves (sim6747 shows
        // "#5  0x... in parse () at main.cpp:9" when frame 0 is the run-time's abort); cdb's stop is where the fault
        // is, which for an exception nothing catches is KernelBase!RaiseException under grt's throw: the innermost
        // frame of the program's sources is looked at there (.frame N), and becomes the stop's place. The answer is
        // that frame's index in CallStack's list, for the panes; 0 for any other stop, or a fault with no such frame.
        int PlaceFault(DebugStop^ stop)
        {
            if ((stop->Fault->Length == 0 && !stop->Paused) || stop->Exited || proc == nullptr || !proc->Running || !session->Has("frames")) return 0;
            if (dialect != DebuggerKind::Cdb && !stop->Stopped) return 0;
            List<DebugFrame^>^ frames = DebugTranscript::ReadFrames(dialect, Ask(session->Command("frames")), session->Marker);
            if (stop->Stopped && (dialect != DebuggerKind::Cdb || OwnSource(stop->File)))
            {
                for (int i = 0; i < frames->Count; i++) if (frames[i]->Number == stop->Frame) return i;
                return 0;
            }
            for (int i = 0; i < frames->Count; i++)
            {
                DebugFrame^ f = frames[i];
                if (!OwnSource(f->File) || f->Number < 0) continue;
                if (session->Has("frame")) Ask(session->Command("frame")->Replace("$(N)", f->Number.ToString()));
                stop->File = f->File; stop->Line = f->Line; stop->Function = f->Function; stop->Frame = f->Number;
                stop->Stopped = true;
                last = stop;
                return i;
            }
            return 0;
        }

        // the stop or the end, as White's window says them; frame: the frame looked at (a fault's, PlaceFault's)
        void Announce(DebugStop^ stop, int frame)
        {
            // a fault is a stop, with its reason - where there is no source too: never silence, never "the debugger
            // stopped answering" (D5); going on from it ends the program, with its exit code (EndLine)
            if (stop->Fault->Length > 0 && !stop->Exited && proc != nullptr && proc->Running)
            {
                if (stop->Fatal) faultSeen = stop->Fault;
                String^ file = stop->Stopped ? ResolveFile(stop->File) : String::Empty;
                int line = stop->Stopped ? stop->Line : 0;
                String^ function = stop->Stopped ? stop->Function : String::Empty;
                Print(DebugTranscript::FaultLine(stop->Fault, file, line, function));
                StopInfo^ info = gcnew StopInfo(file, line, "fault", function);
                info->Fault = stop->Fault;
                StopAt(info, frame);
                return;
            }
            // Break All's stop (WP2.8): at the frame the debugger shows - the program's first with source - or, with no source
            // anywhere, a stop all the same: Continue goes on
            if (stop->Paused && !stop->Exited && proc != nullptr && proc->Running)
            {
                String^ file = stop->Stopped ? ResolveFile(stop->File) : String::Empty;
                int line = stop->Stopped ? stop->Line : 0;
                Print(DebugTranscript::PauseLine(file, line, stop->Function));
                StopAt(gcnew StopInfo(file, line, "pause", stop->Stopped ? stop->Function : String::Empty), frame);
                return;
            }
            if (stop->Stopped)
            {
                String^ file = ResolveFile(stop->File);
                Print(DebugTranscript::StopLine(file, stop->Line, stop->Function));
                StopAt(file, stop->Line, stop->Said->Contains("Breakpoint") || stop->Said->Contains("breakpoint") ? "breakpoint" : "step", stop->Function);
                return;
            }
            exited = stop->Exited;
            exitStatus = stop->Status;
            if (stop->Exited)
            {
                endText = DebugTranscript::EndLine(stop->Status, stop->Fault->Length > 0 ? stop->Fault : faultSeen);
                Print(endText);
            }
            else if (DebugTranscript::StoppedWithNoSource(stop->Said)) Print("stopped where there is no source to show");
            else Print("the debugger stopped answering");
            ReadWatches();
            DebugProcess^ p = proc;
            proc = nullptr;
            if (p != nullptr) p->Stop(session->Command("quit"));
            location = nullptr;
            SetState(DebugState::Terminated);
            SetState(DebugState::Idle);
        }
    };
}
