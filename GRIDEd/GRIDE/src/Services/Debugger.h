// =============================================================================
//  Debugger.h - the debugger abstraction
//
//  DebugEngine        abstract base the IDE talks to (Debug menu, panes); the
//                     engines are ProcessDebugger (GdbDebugger.h) and
//                     ShalimarSession. The simulated PlaceholderDebugger that
//                     stood in before them was taken out (WP3.2, the
//                     full-scale audit's D20).
// =============================================================================
#pragma once
#include "BuildMessage.h"
#include "../Core/LanguageTarget.h"

namespace Gride { namespace Services {

    using namespace Gride::Core;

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
        property bool Exited { bool get() { return exited; } }
        // how the session ended, as the Debug pane said it ("the program was ended by its Access violation (code
        // c0000005) - exit code ..."), for the status bar; "" while it runs and when it was stopped
        property String^ EndText { String^ get() { return endText; } }

        // program = linked output, entryFile/entryLine = where main() starts
        virtual bool Start(String^ program, Target target, String^ entryFile, int entryLine) abstract;
        // F10 / F11 started the session: Start stops at main's first line, as Visual Studio does (F5 runs on
        // to a breakpoint or the end)
        property bool StopAtEntry;
        // Tools > Options "Step into GRIDE's runtime": F11 may stop in the runtime's own sources, which the session's
        // step filter otherwise passes over as Microsoft's CRT is passed over
        property bool StepIntoRuntime;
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

        // ---- what a real engine adds (White's Debugger); an engine without them answers as below ---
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
            StepIntoRuntime = false;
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
            ReadWatches();      // read stopped, so the Watch pane shows values, not "not running"
            StateChanged(state);
            Stopped(location);
        }
    };
}}
