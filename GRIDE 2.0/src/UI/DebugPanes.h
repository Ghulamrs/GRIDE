#pragma once
// ============================================================================
//  GRIDE 2.0 - the debug panes (R10: GRIDEd's UI\Panes\DebugPanes.h ported as
//  plain panels on the bottom tabs, White's DebugView in them)
//    LocalsPane     the stop line on top ("stopped at f.c:11 in main", and "the
//                   variables are main's, at ..." when a frame above is looked
//                   at), Name | Value | Type | Address, the engine's reason in
//                   brackets when there are none, the keys line; the line above
//                   it sets a variable ("name = value", Enter)
//    WatchPane      the engine's watches, read at every stop and frame change;
//                   the line under the list adds one, Enter on a watch brings it
//                   there, an empty answer removes it; refused values grey;
//                   "add a watch..." last
//    CallStackPane  Function | File | Line, the frame looked at bold; a double-
//                   click (or Enter) looks at that frame
//    RegistersPane, MemoryPane, BreakpointsPane
//    FindResultsPane  Edit > Find in Files' rows, a tab of their own (WP2.10,
//                   I12): File | Line | Text, a row opened by Enter or a
//                   double-click
//  A value changed since the stop before is drawn red and bold (White's NewStop /
//  Mark), compared only at the frame stopped in. The Registers and Memory panes'
//  text work is Debug\DebugFormat.h's (WP2.8), tested by Black's
//  tests\debug-format. Grey has no pane of the generated assembly.
//  Locals, Breakpoints and Find Results sort by a click on a header (UI\
//  ListText.h, WP2.10, I10, tested by Black's tests\list-text); Watch, Call
//  Stack and Registers keep their own order - the watches', the stack's, two
//  registers a row. A File column is relative to the project, the whole path
//  the row's tip.
// ============================================================================
#include "../Debug/ShalimarSession.h"
#include "../Debug/DebugFormat.h"
#include "ListText.h"

namespace Gride
{
    public delegate void IndexChosenHandler(int index);
    public delegate void VariableSetHandler(String^ name, String^ value);
    public delegate void NavigateHandler(String^ file, int line);

    public ref class PaneUtil abstract sealed
    {
    public:
        // name: what UI Automation calls the list. Its headers do nothing until a ListSorter is attached; a row's
        // ToolTipText is shown as its tip.
        static ListView^ MakeList(String^ name, array<String^>^ columns, array<int>^ widths)
        {
            ListView^ lv = gcnew ListView();
            lv->Dock = DockStyle::Fill;
            lv->View = System::Windows::Forms::View::Details;
            lv->FullRowSelect = true;
            lv->HideSelection = false;
            lv->GridLines = false;
            lv->HeaderStyle = ColumnHeaderStyle::Nonclickable;
            lv->ShowItemToolTips = true;
            lv->TabStop = true;
            lv->AccessibleName = name;
            for (int i = 0; i < columns->Length; i++) lv->Columns->Add(columns[i], widths[i]);
            return lv;
        }

        // the open project's folder, which a File column's path is shown relative to, asked of the window when a row is
        // made (MainForm::ProjectFolder)
        static property Func<String^>^ ProjectFolder;

        // a path as a File column shows it: relative to the project's folder when it lies there, else as written
        static String^ Shown(String^ path)
        {
            String^ folder = nullptr;
            try { if (ProjectFolder != nullptr) folder = ProjectFolder->Invoke(); }
            catch (Exception^) { folder = nullptr; }
            return PlaceText::Relative(path, folder);
        }
        static System::Drawing::Font^ MonoFont() { return gcnew System::Drawing::Font("Consolas", 9.0f); }
    };

    public ref class DebugPaneBase abstract : public Panel
    {
    public:
        DebugPaneBase() { Dock = DockStyle::Fill; }
        virtual void UpdateFrom(DebugEngine^ d) abstract;
        virtual void ClearView() abstract;
    };

    // White's DebugView rows: a value changed since the stop before is drawn red and bold; what was seen at
    // the frame stopped in becomes what the next stop is compared with (NewStop), so a look up the stack
    // never counts as a change
    public ref class ValueMarks
    {
    public:
        ValueMarks() { before = gcnew Dictionary<String^, String^>(); seen = gcnew Dictionary<String^, String^>(); }
        void NewStop() { before = seen; seen = gcnew Dictionary<String^, String^>(); }
        void Forget() { before = gcnew Dictionary<String^, String^>(); seen = gcnew Dictionary<String^, String^>(); }
        // whether the row's value is marked as changed
        bool Mark(ListViewItem^ row, int cell, String^ key, String^ value, bool atStop)
        {
            String^ was;
            bool changed = before->TryGetValue(key, was) && was != value;
            if (changed)
            {
                row->UseItemStyleForSubItems = false;
                row->SubItems[cell]->ForeColor = Color::Red;
                row->SubItems[cell]->Font = gcnew System::Drawing::Font(row->ListView->Font, FontStyle::Bold);
            }
            if (atStop) seen[key] = value;
            return changed;
        }
        // as in White: a value with no place is "-", a missing value nothing
        static String^ Address(String^ address, String^ value)
        {
            if (!String::IsNullOrEmpty(address)) return address;
            return String::IsNullOrEmpty(value) ? String::Empty : Str("-");
        }
        static void Muted(ListViewItem^ row) { row->ForeColor = Color::Gray; }
    private:
        Dictionary<String^, String^>^ before;
        Dictionary<String^, String^>^ seen;
    };

    // ------------------------------------------------------------------ Watch
    public ref class WatchPane : public DebugPaneBase
    {
    public:
        literal String^ AddWatchRow = "add a watch...";

        WatchPane()
        {
            expressions = gcnew List<String^>();
            marks = gcnew ValueMarks();
            editing = -1;
            addBox = gcnew TextBox();
            addBox->Dock = DockStyle::Bottom;
            addBox->Font = PaneUtil::MonoFont();
            addBox->KeyDown += gcnew KeyEventHandler(this, &WatchPane::OnAddKey);
            addBox->AccessibleDescription = "an expression to watch, Enter adds it";
            list = PaneUtil::MakeList("Watch", gcnew array<String^>{ "Name", "Value", "Type", "Address" }, gcnew array<int>{ 180, 300, 130, 150 });
            list->Font = PaneUtil::MonoFont();
            list->KeyDown += gcnew KeyEventHandler(this, &WatchPane::OnListKey);
            list->DoubleClick += gcnew EventHandler(this, &WatchPane::OnDouble);
            Controls->Add(list);
            Controls->Add(addBox);
            engine = nullptr;
        }

        property List<String^>^ Expressions { List<String^>^ get() { return expressions; } }
        property ListView^ Rows { ListView^ get() { return list; } }
        property TextBox^ AddBox { TextBox^ get() { return addBox; } }
        void FocusAdd() { addBox->Focus(); }
        void NewStop() { marks->NewStop(); }

        // a watch added from the menu (Debug > Watch Expression)
        void AddExpression(String^ text)
        {
            if (String::IsNullOrWhiteSpace(text)) return;
            expressions->Add(text->Trim());
            if (engine != nullptr) engine->AddWatch(text->Trim());
            UpdateFrom(engine);
        }

        virtual void UpdateFrom(DebugEngine^ d) override
        {
            if (d != engine)
            {
                // a new engine: the expressions kept here go into it
                engine = d;
                if (d != nullptr)
                {
                    List<String^>^ theirs = gcnew List<String^>();
                    for each (DebugWatch^ w in d->Watches()) theirs->Add(w->Expression);
                    for each (String^ x in expressions) if (!theirs->Contains(x)) d->AddWatch(x);
                }
            }
            list->BeginUpdate();
            list->Items->Clear();
            if (d != nullptr)
                for each (DebugWatch^ w in d->Watches())
                {
                    ListViewItem^ it = gcnew ListViewItem(w->Expression);
                    it->SubItems->Add(w->Value);
                    it->SubItems->Add(w->Type);
                    it->SubItems->Add(ValueMarks::Address(w->Address, w->Value));
                    it->Tag = w;
                    list->Items->Add(it);
                    if (!w->Ok) { it->UseItemStyleForSubItems = false; it->SubItems[1]->ForeColor = Color::Gray; }
                    else if (d->State == DebugState::Break) marks->Mark(it, 1, String::Concat("watch|", w->Expression), w->Value, d->CurrentFrame == 0);
                }
            else
                for each (String^ x in expressions)
                {
                    ListViewItem^ it = gcnew ListViewItem(x);
                    it->SubItems->Add("not running");
                    ValueMarks::Muted(it);
                    list->Items->Add(it);
                }
            ListViewItem^ add = gcnew ListViewItem(AddWatchRow);
            ValueMarks::Muted(add);
            list->Items->Add(add);
            list->EndUpdate();
        }

        virtual void ClearView() override
        {
            engine = nullptr;
            marks->Forget();
            editing = -1;
            UpdateFrom(nullptr);
        }

    private:
        List<String^>^ expressions;
        ValueMarks^ marks;
        TextBox^ addBox;
        ListView^ list;
        DebugEngine^ engine;
        int editing;       // the watch the line below changes, -1 to add

        void OnAddKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Escape) { editing = -1; addBox->Clear(); e->SuppressKeyPress = true; return; }
            if (e->KeyCode != Keys::Enter) return;
            e->SuppressKeyPress = true;
            String^ text = addBox->Text->Trim();
            if (editing >= 0 && editing < expressions->Count)
            {
                if (text->Length == 0) { if (engine != nullptr) engine->RemoveWatch(editing); expressions->RemoveAt(editing); }
                else { if (engine != nullptr) engine->SetWatch(editing, text); expressions[editing] = text; }
                editing = -1;
            }
            else if (text->Length > 0)
            {
                expressions->Add(text);
                if (engine != nullptr) engine->AddWatch(text);
            }
            addBox->Clear();
            UpdateFrom(engine);
        }

        void OnDouble(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            int i = list->SelectedItems[0]->Index;
            if (i >= expressions->Count) { editing = -1; addBox->Clear(); addBox->Focus(); return; }
            editing = i;
            addBox->Text = expressions[i];
            addBox->Focus();
            addBox->SelectAll();
        }

        void OnListKey(Object^ sender, KeyEventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            int i = list->SelectedItems[0]->Index;
            if (e->KeyCode == Keys::Enter) { e->SuppressKeyPress = true; OnDouble(sender, e); return; }
            if (e->KeyCode != Keys::Delete || i >= expressions->Count) return;
            if (engine != nullptr) engine->RemoveWatch(i);
            expressions->RemoveAt(i);
            UpdateFrom(engine);
        }
    };

    // ------------------------------------------------------------------ Locals
    public ref class LocalsPane : public DebugPaneBase
    {
    public:
        LocalsPane()
        {
            marks = gcnew ValueMarks();
            stopLabel = gcnew Label();
            stopLabel->Dock = DockStyle::Top;
            stopLabel->Height = 20;
            stopLabel->TextAlign = ContentAlignment::MiddleLeft;
            stopLabel->Font = gcnew System::Drawing::Font(PaneUtil::MonoFont(), FontStyle::Bold);
            keysLabel = gcnew Label();
            keysLabel->Dock = DockStyle::Bottom;
            keysLabel->Height = 18;
            keysLabel->TextAlign = ContentAlignment::MiddleLeft;
            keysLabel->ForeColor = Color::DimGray;
            setBox = gcnew TextBox();
            setBox->Dock = DockStyle::Bottom;
            setBox->Font = PaneUtil::MonoFont();
            setBox->KeyDown += gcnew KeyEventHandler(this, &LocalsPane::OnSetKey);
            setBox->AccessibleDescription = "name = value sets a variable (Enter)";
            list = PaneUtil::MakeList("Locals", gcnew array<String^>{ "Name", "Value", "Type", "Address" }, gcnew array<int>{ 160, 300, 140, 150 });
            // by any column (WP2.10, I10); a tie by name
            ListSorter::Attach(list, gcnew array<SortKind>{ SortKind::Text, SortKind::Text, SortKind::Text, SortKind::Number }, gcnew array<int>{ 0 });
            list->Font = PaneUtil::MonoFont();
            list->DoubleClick += gcnew EventHandler(this, &LocalsPane::OnDouble);
            list->KeyDown += gcnew KeyEventHandler(this, &LocalsPane::OnListKey);
            Controls->Add(list);
            Controls->Add(setBox);
            Controls->Add(keysLabel);
            Controls->Add(stopLabel);
        }

        event VariableSetHandler^ SetRequested;

        property String^ KeysLine
        {
            String^ get() { return keysLabel->Text; }
            void set(String^ v) { keysLabel->Text = v == nullptr ? String::Empty : v; }
        }
        property String^ StopLine { String^ get() { return stopLabel->Text; } }
        property ListView^ Rows { ListView^ get() { return list; } }
        property TextBox^ SetBox { TextBox^ get() { return setBox; } }
        void FocusSet() { setBox->Focus(); }
        void NewStop() { marks->NewStop(); }

        virtual void UpdateFrom(DebugEngine^ d) override
        {
            list->BeginUpdate();
            list->Items->Clear();
            if (d == nullptr || d->State != DebugState::Break)
            {
                stopLabel->Text = String::Empty;
                list->EndUpdate();
                return;
            }
            StopInfo^ loc = d->Location;
            String^ head = loc == nullptr ? String::Empty : loc->IsFault ? DebugTranscript::FaultLine(loc->Fault, loc->File, loc->Line, loc->Function)
                                                                   : DebugTranscript::StopLine(loc->File, loc->Line, loc->Function);
            String^ frameName = loc == nullptr ? String::Empty : loc->Function;
            if (d->CurrentFrame > 0)
            {
                List<DebugFrame^>^ frames = d->CallStack();
                if (d->CurrentFrame < frames->Count)
                {
                    head = String::Concat(head, "    -    ", DebugTranscript::LookingAt(frames[d->CurrentFrame]));
                    frameName = frames[d->CurrentFrame]->Function;
                }
            }
            stopLabel->Text = head;
            List<DebugVariable^>^ vars = d->Locals();
            for each (DebugVariable^ v in vars)
            {
                ListViewItem^ it = gcnew ListViewItem(v->Name);
                it->SubItems->Add(v->Value);
                it->SubItems->Add(v->Type);
                it->SubItems->Add(ValueMarks::Address(v->Address, v->Value));
                it->Tag = v;
                list->Items->Add(it);
                marks->Mark(it, 1, String::Concat(frameName, "|", v->Name), v->Value, d->CurrentFrame == 0);
            }
            if (vars->Count == 0)
            {
                String^ why = d->WhyNoLocals();
                ListViewItem^ none = gcnew ListViewItem(String::Concat("(", String::IsNullOrEmpty(why) ? Str("nothing in scope here") : why, ")"));
                ValueMarks::Muted(none);
                list->Items->Add(none);
            }
            list->EndUpdate();
        }

        virtual void ClearView() override
        {
            list->Items->Clear();
            stopLabel->Text = String::Empty;
            marks->Forget();
        }

    private:
        ValueMarks^ marks;
        Label^ stopLabel;
        Label^ keysLabel;
        TextBox^ setBox;
        ListView^ list;

        void OnDouble(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            DebugVariable^ v = dynamic_cast<DebugVariable^>(list->SelectedItems[0]->Tag);
            if (v == nullptr) return;
            setBox->Text = String::Concat(v->Name, " = ", v->Value);
            setBox->Focus();
            setBox->Select(setBox->Text->Length, 0);
        }
        void OnListKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Enter) { e->SuppressKeyPress = true; OnDouble(sender, e); }
        }
        void OnSetKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Escape) { setBox->Clear(); e->SuppressKeyPress = true; return; }
            if (e->KeyCode != Keys::Enter) return;
            e->SuppressKeyPress = true;
            String^ text = setBox->Text;
            int eq = text->IndexOf(L'=');
            if (eq <= 0) return;
            String^ name = text->Substring(0, eq)->Trim();
            String^ value = text->Substring(eq + 1)->Trim();
            if (name->Length == 0 || value->Length == 0) return;
            setBox->Clear();
            SetRequested(name, value);
        }
    };

    // ------------------------------------------------------------------ Call Stack
    public ref class CallStackPane : public DebugPaneBase
    {
    public:
        CallStackPane()
        {
            list = PaneUtil::MakeList("Call Stack", gcnew array<String^>{ "Function", "File", "Line" }, gcnew array<int>{ 260, 220, 60 });
            list->DoubleClick += gcnew EventHandler(this, &CallStackPane::OnDoubleClick);
            list->KeyDown += gcnew KeyEventHandler(this, &CallStackPane::OnKeyDown);
            Controls->Add(list);
        }
        event IndexChosenHandler^ FrameChosen;
        property ListView^ Rows { ListView^ get() { return list; } }

        virtual void UpdateFrom(DebugEngine^ d) override
        {
            list->BeginUpdate();
            list->Items->Clear();
            if (d != nullptr && d->State == DebugState::Break)
            {
                int looking = d->CurrentFrame;
                int i = 0;
                for each (DebugFrame^ f in d->CallStack())
                {
                    ListViewItem^ it = gcnew ListViewItem(f->Function);
                    it->SubItems->Add(PaneUtil::Shown(f->File));
                    it->SubItems->Add(f->Line > 0 ? f->Line.ToString() : String::Empty);
                    it->ToolTipText = String::IsNullOrEmpty(f->File) ? String::Empty : f->File;
                    it->Tag = f;
                    if (i == looking)
                    {
                        it->Font = gcnew System::Drawing::Font(list->Font, FontStyle::Bold);
                        it->BackColor = Color::FromArgb(255, 243, 176);
                        it->ForeColor = Color::Black;
                    }
                    list->Items->Add(it);
                    i++;
                }
                String^ why = d->WhyNoStackWalk();
                if (!String::IsNullOrEmpty(why)) list->Items->Add(gcnew ListViewItem(String::Concat("(", why, ")")))->ForeColor = Color::Gray;
            }
            list->EndUpdate();
        }
        virtual void ClearView() override { list->Items->Clear(); }
    private:
        ListView^ list;
        void OnDoubleClick(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0 || dynamic_cast<DebugFrame^>(list->SelectedItems[0]->Tag) == nullptr) return;
            FrameChosen(list->SelectedItems[0]->Index);
        }
        void OnKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Enter) { e->SuppressKeyPress = true; OnDoubleClick(sender, e); }
        }
    };

    // ------------------------------------------------------------------ Registers
    public ref class RegistersPane : public DebugPaneBase
    {
    public:
        RegistersPane()
        {
            previous = gcnew Dictionary<String^, String^>();
            list = PaneUtil::MakeList("Registers", gcnew array<String^>{ "Register", "Value", "Register", "Value" }, gcnew array<int>{ 80, 140, 80, 140 });
            list->Font = PaneUtil::MonoFont();
            Controls->Add(list);
        }
        property ListView^ Rows { ListView^ get() { return list; } }
        virtual void UpdateFrom(DebugEngine^ d) override
        {
            list->BeginUpdate();
            list->Items->Clear();
            if (d != nullptr && d->State == DebugState::Break)
            {
                List<RegisterValue^>^ regs = d->Registers();
                widest = 0;
                bool x64 = false;
                // two registers per row, a changed value red
                for (int i = 0; i < regs->Count; i += 2)
                {
                    ListViewItem^ it = gcnew ListViewItem(regs[i]->Name);
                    it->UseItemStyleForSubItems = false;
                    AddValue(it, regs[i]);
                    if (i + 1 < regs->Count)
                    {
                        it->SubItems->Add(regs[i + 1]->Name);
                        AddValue(it, regs[i + 1]);
                    }
                    list->Items->Add(it);
                }
                for each (RegisterValue^ r in regs) if (String::Compare(r->Name, "rip", true) == 0) x64 = true;
                // x86-64's vector registers are not read: said, not left to be wondered at (WP2.8, D18)
                if (x64)
                {
                    ListViewItem^ note = gcnew ListViewItem("xmm0-15");
                    note->SubItems->Add("(not shown)");
                    ValueMarks::Muted(note);
                    list->Items->Add(note);
                }
                if (regs->Count == 0)
                {
                    ListViewItem^ none = gcnew ListViewItem(String::Concat("(no registers from ", d->Backend, ")"));
                    ValueMarks::Muted(none);
                    list->Items->Add(none);
                }
                // the value columns as wide as the widest value, so that no digit is cut off (D18)
                if (widest > 0) { list->Columns[1]->Width = widest + 16; list->Columns[3]->Width = widest + 16; }
                previous->Clear();
                for each (RegisterValue^ r in regs) previous[r->Name] = r->Value;
            }
            list->EndUpdate();
        }
        virtual void ClearView() override { list->Items->Clear(); previous->Clear(); }
    private:
        ListView^ list;
        Dictionary<String^, String^>^ previous;
        int widest;
        // the value as RegisterText shows it - 16 digits in fours, rflags' flags after it - compared as said
        void AddValue(ListViewItem^ it, RegisterValue^ r)
        {
            String^ shown = RegisterText::Shown(r->Name, r->Value);
            widest = Math::Max(widest, TextRenderer::MeasureText(shown, list->Font).Width);
            ListViewItem::ListViewSubItem^ s = it->SubItems->Add(shown);
            String^ old;
            if (previous->TryGetValue(r->Name, old) && old != r->Value) s->ForeColor = Color::Red;
        }
    };

    // ------------------------------------------------------------------ Memory
    public ref class MemoryPane : public DebugPaneBase
    {
    public:
        MemoryPane()
        {
            Panel^ bar = gcnew Panel();
            bar->Dock = DockStyle::Top;
            bar->Height = 26;
            Label^ l = gcnew Label();
            l->Text = "Address:"; l->AutoSize = true; l->Location = Point(4, 6);
            bar->Controls->Add(l);
            address = gcnew TextBox();
            address->Text = "0x11800000";
            address->Location = Point(64, 2);
            address->Width = 170;
            address->KeyDown += gcnew KeyEventHandler(this, &MemoryPane::OnAddressKey);
            bar->Controls->Add(address);
            chosen = false;
            Button^ go = gcnew Button();
            go->Text = "Go"; go->Location = Point(240, 1); go->Width = 50;
            go->Click += gcnew EventHandler(this, &MemoryPane::OnGo);
            bar->Controls->Add(go);
            view = gcnew TextBox();
            view->Multiline = true;
            view->Dock = DockStyle::Fill;
            view->ReadOnly = true;
            view->WordWrap = false;
            view->ScrollBars = System::Windows::Forms::ScrollBars::Both;
            view->Font = PaneUtil::MonoFont();
            Controls->Add(view);
            Controls->Add(bar);
            engine = nullptr;
        }
        property TextBox^ View { TextBox^ get() { return view; } }
        property TextBox^ Address { TextBox^ get() { return address; } }
        virtual void UpdateFrom(DebugEngine^ d) override
        {
            engine = d;
            if (d == nullptr || d->State != DebugState::Break) { view->Text = "Memory is shown while the program is stopped."; return; }
            // where the pane starts until an address is typed: the stack pointer on Windows (WP2.8, D9 and I7; it was the
            // C6747's 0x11800000 there too), the C6747's 0x11800000 as before
            UInt64 sp;
            if (!chosen && StackPointer(d, sp)) address->Text = DebugAddress::Typed(sp);
            UInt64 addr = 0;
            String^ why;
            if (!Locate(d, address->Text, addr, why)) { view->Text = why; return; }
            array<Byte>^ b = d->ReadMemory(addr, 256);
            if (b->Length == 0) { view->Text = String::Concat("(no memory from ", d->Backend, " at ", DebugAddress::Typed(addr), ")"); return; }
            bool wide = addr > 0xFFFFFFFFull - (UInt64)b->Length;
            StringBuilder^ sb = gcnew StringBuilder();
            for (int row = 0; row < b->Length; row += 16)
            {
                sb->Append(DebugAddress::RowAddress(addr + (UInt64)row, wide))->Append("  ");
                StringBuilder^ ascii = gcnew StringBuilder();
                for (int i = 0; i < 16 && row + i < b->Length; i++)
                {
                    Byte v = b[row + i];
                    sb->AppendFormat("{0:X2} ", v);
                    ascii->Append(v >= 32 && v < 127 ? (wchar_t)v : L'.');
                }
                sb->Append(" ")->Append(ascii->ToString())->Append("\r\n");
            }
            view->Text = sb->ToString();
        }
        virtual void ClearView() override { view->Clear(); }

        // the address the box names (D9): 64-bit hex as typed, with or without ' and `; else an expression the debugger
        // evaluates - a pointer's value or &x's, or, for a variable that holds no address (a number, a struct, an
        // array), where it is
        static bool Locate(DebugEngine^ d, String^ text, UInt64% addr, String^% why)
        {
            why = String::Empty;
            String^ t = text == nullptr ? String::Empty : text->Trim();
            if (t->Length == 0) { why = "Type an address, or an expression: &x, a name."; return false; }
            if (DebugAddress::Parse(t, addr)) return true;
            bool ok = false;
            String^ value = d->Evaluate(t, ok);
            UInt64 a;
            if (ok && DebugAddress::InValue(value, a)) { addr = a; return true; }
            if (DebugAddress::InValue(d->AddressOf(t), a)) { addr = a; return true; }
            why = String::Concat("Not an address, and ", d->Backend, " gives none for ", t, !ok && !String::IsNullOrEmpty(value) ? String::Concat(" - ", value) : ".");
            return false;
        }
        // x86-64's stack pointer, as the engine's registers name it (cdb, gdb, lldb: rsp); false on the C6747
        static bool StackPointer(DebugEngine^ d, UInt64% sp)
        {
            sp = 0;
            for each (RegisterValue^ r in d->Registers())
                if (String::Compare(r->Name, "rsp", true) == 0) return DebugAddress::Parse(r->Value, sp);
            return false;
        }
    private:
        TextBox^ address;
        TextBox^ view;
        DebugEngine^ engine;
        bool chosen;        // an address or expression the user gave: kept, where the pane's own start follows the stack
        void Chosen() { chosen = address->Text->Trim()->Length > 0; }
        void OnGo(Object^ sender, EventArgs^ e) { Chosen(); UpdateFrom(engine); }
        void OnAddressKey(Object^ sender, KeyEventArgs^ e) { if (e->KeyCode == Keys::Enter) { e->SuppressKeyPress = true; Chosen(); UpdateFrom(engine); } }
    };

    // ------------------------------------------------------------------ Breakpoints
    public ref class BreakpointsPane : public Panel
    {
    public:
        BreakpointsPane()
        {
            Dock = DockStyle::Fill;
            // the file relative to the project, the whole path as the row's tip (it had a Folder column for that)
            // and the breakpoint's condition (WP3.3, the full-scale audit's D17): F2 or the row's menu asks for it
            list = PaneUtil::MakeList("Breakpoints", gcnew array<String^>{ "File", "Line", "Condition" }, gcnew array<int>{ 320, 60, 200 });
            ListSorter::Attach(list, gcnew array<SortKind>{ SortKind::Text, SortKind::Line, SortKind::Text }, gcnew array<int>{ 0, 1, 2 });
            list->DoubleClick += gcnew EventHandler(this, &BreakpointsPane::OnDoubleClick);
            list->KeyDown += gcnew KeyEventHandler(this, &BreakpointsPane::OnKeyDown);
            System::Windows::Forms::ContextMenuStrip^ menu = gcnew System::Windows::Forms::ContextMenuStrip();
            menu->Items->Add("Condition...\tF2", nullptr, gcnew EventHandler(this, &BreakpointsPane::OnConditionItem));
            menu->Items->Add("Delete\tDel", nullptr, gcnew EventHandler(this, &BreakpointsPane::OnDeleteItem));
            menu->Opening += gcnew System::ComponentModel::CancelEventHandler(this, &BreakpointsPane::OnMenuOpening);
            list->ContextMenuStrip = menu;
            Controls->Add(list);
        }

        event NavigateHandler^ Navigate;
        event NavigateHandler^ RemoveRequested;
        event NavigateHandler^ ConditionRequested;      // F2, or Condition... on the row's menu
        property ListView^ Rows { ListView^ get() { return list; } }

        void Fill(Dictionary<String^, SortedSet<int>^>^ bps) { Fill(bps, nullptr); }

        void Fill(Dictionary<String^, SortedSet<int>^>^ bps, Dictionary<String^, String^>^ conditions)
        {
            list->BeginUpdate();
            list->Items->Clear();
            for each (KeyValuePair<String^, SortedSet<int>^> kv in bps)
                for each (int line in kv.Value)
                {
                    ListViewItem^ it = gcnew ListViewItem(PaneUtil::Shown(kv.Key));
                    it->SubItems->Add(line.ToString());
                    String^ condition = BreakConditions::Cell(conditions, kv.Key, line);
                    it->SubItems->Add(condition);
                    it->Tag = gcnew Tuple<String^, int>(kv.Key, line);
                    it->ToolTipText = condition->Length > 0 ? kv.Key + "\nstops only where " + condition : kv.Key;
                    list->Items->Add(it);
                }
            list->EndUpdate();
        }

    private:
        ListView^ list;

        Tuple<String^, int>^ Current()
        {
            if (list->SelectedItems->Count == 0) return nullptr;
            return safe_cast<Tuple<String^, int>^>(list->SelectedItems[0]->Tag);
        }
        void OnDoubleClick(Object^ sender, EventArgs^ e)
        {
            Tuple<String^, int>^ t = Current();
            if (t != nullptr) Navigate(t->Item1, t->Item2);
        }
        void OnKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            Tuple<String^, int>^ t = Current();
            if (t != nullptr && e->KeyCode == Keys::Delete) RemoveRequested(t->Item1, t->Item2);
            else if (t != nullptr && e->KeyCode == Keys::Enter) { e->SuppressKeyPress = true; Navigate(t->Item1, t->Item2); }
            else if (t != nullptr && e->KeyCode == Keys::F2) { e->Handled = true; ConditionRequested(t->Item1, t->Item2); }
        }
        void OnMenuOpening(Object^ sender, System::ComponentModel::CancelEventArgs^ e) { if (Current() == nullptr) e->Cancel = true; }
        void OnConditionItem(Object^ sender, EventArgs^ e)
        {
            Tuple<String^, int>^ t = Current();
            if (t != nullptr) ConditionRequested(t->Item1, t->Item2);
        }
        void OnDeleteItem(Object^ sender, EventArgs^ e)
        {
            Tuple<String^, int>^ t = Current();
            if (t != nullptr) RemoveRequested(t->Item1, t->Item2);
        }
    };

    // ------------------------------------------------------------------ Find Results (WP2.10, I12)
    //  Edit > Find in Files' rows, on a tab of their own beside Output, which keeps the build's text: File | Line |
    //  Text, the line above saying what was looked for and what was found. A row opens by Enter or a double-click (the
    //  list's ItemActivate); a header's click sorts.
    public ref class FindResultsPane : public Panel
    {
    public:
        FindResultsPane()
        {
            Dock = DockStyle::Fill;
            header = gcnew Label();
            header->Dock = DockStyle::Top;
            header->Height = 22;
            header->TextAlign = ContentAlignment::MiddleLeft;
            header->Padding = System::Windows::Forms::Padding(6, 0, 0, 0);
            list = PaneUtil::MakeList("Find Results", gcnew array<String^>{ "File", "Line", "Text" }, gcnew array<int>{ 260, 60, 700 });
            list->Font = PaneUtil::MonoFont();
            ListSorter::Attach(list, gcnew array<SortKind>{ SortKind::Text, SortKind::Line, SortKind::Text }, gcnew array<int>{ 0, 1 });
            list->Activation = ItemActivation::Standard;
            list->ItemActivate += gcnew EventHandler(this, &FindResultsPane::OnActivate);
            Controls->Add(list);
            Controls->Add(header);
        }

        event PlaceHandler^ Open;
        property ListView^ Rows { ListView^ get() { return list; } }
        property String^ Heading { String^ get() { return header->Text; } }

        void Clear()
        {
            list->Items->Clear();
            header->Text = String::Empty;
        }

        void Begin(String^ heading)
        {
            list->BeginUpdate();
            list->Items->Clear();
            header->Text = heading;
        }

        // file the whole path; column from 1, where the editor puts the caret
        void Add(String^ file, int line, int column, String^ text)
        {
            ListViewItem^ it = gcnew ListViewItem(PaneUtil::Shown(file));
            it->SubItems->Add(line.ToString());
            it->SubItems->Add(text == nullptr ? String::Empty : text->Trim());
            it->ToolTipText = file;
            it->Tag = gcnew Tuple<String^, int, int>(file, line, column);
            list->Items->Add(it);
        }

        void End(String^ said)
        {
            list->EndUpdate();
            header->Text = String::Concat(header->Text, said);
        }

    private:
        Label^ header;
        ListView^ list;

        void OnActivate(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            Tuple<String^, int, int>^ t = dynamic_cast<Tuple<String^, int, int>^>(list->SelectedItems[0]->Tag);
            if (t != nullptr) Open(t->Item1, t->Item2, t->Item3);
        }
    };
}
