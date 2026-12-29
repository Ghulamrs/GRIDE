// =============================================================================
//  OutputPanes.h - the bottom panes
//    OutputPane       build / debug / tools text, coloured per line; a double-
//                     click or Enter on a line goes to the place it names
//    ErrorListPane    parsed errors and warnings, filterable
//    FindResultsPane  results of Edit > Find in Files
//    TerminalPane     cmd.exe with the toolchain folders on PATH
//  The lists sort by a click on a header (ListText.h's ListSorter, WP2.10),
//  show a file relative to its project with the full path as the row's tip,
//  open a row by Enter or a double-click, and are named for UI Automation.
// =============================================================================
#pragma once
#include "ExplorerPanes.h"
#include "ListText.h"
#include "../../Services/BuildMessage.h"

namespace Gride { namespace UI {

    using namespace Gride::Services;
    using namespace System::Diagnostics;

    // helper used by several panes
    public ref class PaneUtil abstract sealed
    {
    public:
        // name: what UI Automation calls the list. Its headers do nothing until a ListSorter is attached; a row's
        // ToolTipText is shown as its tip.
        static ListView^ MakeList(String^ name, array<String^>^ columns, array<int>^ widths)
        {
            ListView^ lv = gcnew ListView();
            lv->Dock = DockStyle::Fill;
            lv->View = WF::View::Details;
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

        // the folders a File column's path is shown relative to - the workspace's, then each project's - asked of the
        // window when a row is made (MainForm::ProjectFolders)
        static property Func<IEnumerable<String^>^>^ ProjectFolders;

        // a path as a File column shows it: relative to the first of ProjectFolders that holds it, else as written
        static String^ Shown(String^ path)
        {
            if (String::IsNullOrEmpty(path)) return String::Empty;
            IEnumerable<String^>^ folders = nullptr;
            try { if (ProjectFolders != nullptr) folders = ProjectFolders->Invoke(); }
            catch (Exception^) { folders = nullptr; }
            return PlaceText::Relative(path, folders);
        }

        static ToolStrip^ MakeBar()
        {
            ToolStrip^ ts = gcnew ToolStrip();
            ts->GripStyle = ToolStripGripStyle::Hidden;
            ts->Dock = DockStyle::Top;
            ts->Padding = WF::Padding(4, 0, 4, 0);
            return ts;
        }

        static SD::Font^ MonoFont() { return gcnew SD::Font("Consolas", 9.0f); }
    };

    // -------------------------------------------------------------------------
    public ref class OutputPane : public ToolPane
    {
    public:
        OutputPane() : ToolPane("Output", "Output", "output")
        {
            lines = gcnew Dictionary<String^, List<String^>^>();
            ToolStrip^ bar = PaneUtil::MakeBar();
            bar->Items->Add(gcnew ToolStripLabel("Show output from:"));
            source = gcnew ToolStripComboBox();
            source->DropDownStyle = ComboBoxStyle::DropDownList;
            source->Items->AddRange(gcnew array<Object^>{ "Build", "Debug", "Tools" });
            source->SelectedIndex = 0;
            source->SelectedIndexChanged += gcnew EventHandler(this, &OutputPane::OnSourceChanged);
            bar->Items->Add(source);
            ToolStripButton^ clear = gcnew ToolStripButton("Clear");
            clear->Image = IconFactory::Get("clean");
            clear->Click += gcnew EventHandler(this, &OutputPane::OnClear);
            bar->Items->Add(clear);

            box = gcnew RichTextBox();
            box->Dock = DockStyle::Fill;
            box->ReadOnly = true;
            box->WordWrap = false;
            box->BorderStyle = WF::BorderStyle::None;
            box->Font = PaneUtil::MonoFont();
            box->DetectUrls = false;
            box->AccessibleName = "Output";
            box->MouseDoubleClick += gcnew MouseEventHandler(this, &OutputPane::OnDoubleClick);
            box->PreviewKeyDown += gcnew PreviewKeyDownEventHandler(this, &OutputPane::OnBoxPreviewKey);
            box->KeyDown += gcnew KeyEventHandler(this, &OutputPane::OnBoxKey);
            // the input line of a program running inside the IDE (White's window has one): shown while one runs
            input = gcnew TextBox();
            input->Dock = DockStyle::Bottom;
            input->Font = PaneUtil::MonoFont();
            input->Visible = false;
            input->KeyDown += gcnew KeyEventHandler(this, &OutputPane::OnInputKey);
            EchoInput = true;
            Controls->Add(box);
            Controls->Add(input);
            Controls->Add(bar);
        }

        event NavigateHandler^ Navigate;
        event NavigateColumnHandler^ NavigateTo;     // with the column, when the line names one
        event TextLineHandler^ InputEntered;         // a line typed for the running program

        property String^ CurrentSource { String^ get() { return safe_cast<String^>(source->SelectedItem); } }

        // the input line is there while a program runs; it takes the focus when shown
        property bool InputEnabled
        {
            bool get() { return input->Visible; }
            void set(bool on) { ShowInput(on, true); }
        }
        // shown for a program under the debugger, the editor keeps the focus (F10 and F11 go on working)
        void ShowInput(bool on, bool focus)
        {
            if (on && !input->Visible) input->Clear();
            input->Visible = on;
            if (on && focus) input->Focus();
        }
        // whether a line typed is shown here as typed: not for a program on the debugger's console, which
        // echoes it among the program's own lines
        property bool EchoInput;

        // text added to the source's last line: the rest of a line the program had not finished
        void Continue(String^ src, String^ text)
        {
            List<String^>^ l = Get(src);
            if (l->Count == 0) { Append(src, text); return; }
            l[l->Count - 1] = l[l->Count - 1] + text;
            if (src != CurrentSource) return;
            int end = box->TextLength > 0 ? box->TextLength - 1 : 0;     // before the line's "\n" (AppendLine ends every line with one)
            box->SelectionStart = end;
            box->SelectionLength = 0;
            box->SelectionColor = ColorFor(l[l->Count - 1]);
            box->ReadOnly = false;
            box->SelectedText = text;
            box->ReadOnly = true;
            box->SelectionStart = box->TextLength;
            box->ScrollToCaret();
        }

        void Clear(String^ src)
        {
            List<String^>^ l = Get(src);
            l->Clear();
            if (src == CurrentSource) box->Clear();
        }

        void ShowSource(String^ src)
        {
            int i = source->Items->IndexOf(src);
            if (i >= 0) source->SelectedIndex = i;
        }

        // UI thread only
        void Append(String^ src, String^ text)
        {
            List<String^>^ l = Get(src);
            l->Add(text);
            if (l->Count > 20000) l->RemoveRange(0, 5000);
            if (src == CurrentSource) AppendLine(text);
        }

        virtual void ApplyTheme() override
        {
            ToolPane::ApplyTheme();
            Redraw();
        }

    private:
        Dictionary<String^, List<String^>^>^ lines;
        ToolStripComboBox^ source;
        RichTextBox^ box;
        TextBox^ input;

        // Enter hands the line to the program and shows it, as a console echoes what is typed
        void OnInputKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode != Keys::Enter) return;
            e->SuppressKeyPress = true;
            String^ text = input->Text;
            input->Clear();
            if (EchoInput) Append(CurrentSource, text);
            InputEntered(text);
        }

        List<String^>^ Get(String^ src)
        {
            List<String^>^ l;
            if (!lines->TryGetValue(src, l)) { l = gcnew List<String^>(); lines[src] = l; }
            return l;
        }

        Color ColorFor(String^ s)
        {
            Theme^ t = ThemeManager::Current;
            // a line of a project built beside others is coloured by what it says, not by its "1> fir: " (1.10.48, 1.24)
            String^ low = BuildMessageParser::Unmarked(s)->ToLowerInvariant();
            if (low->StartsWith("------") || low->StartsWith("======")) return low->Contains(" 0 failed") ? t->SuccessText : t->Accent;
            // a file built with nothing wrong, the build log's one line for it (compile 1.24): "account.c    c90 \u2192 masm - 0 errors",
            // with warnings "- 0 errors, 1 warning"; and the line that ends a build that ended well, "Success!"
            if (Regex::IsMatch(low, " - 0 errors$") || low->StartsWith("success!")) return t->SuccessText;
            if (Regex::IsMatch(low, " - 0 errors, \\d+ warnings?$")) return t->WarningText;
            if (Regex::IsMatch(low, "\\berror\\b|fatal")) return t->ErrorText;
            if (Regex::IsMatch(low, "\\bwarning\\b")) return t->WarningText;
            if (low->StartsWith("[")) return t->Text;
            return t->Text;
        }

        void AppendLine(String^ text)
        {
            box->SelectionStart = box->TextLength;
            box->SelectionLength = 0;
            box->SelectionColor = ColorFor(text);
            box->AppendText(text + "\n");
            box->ScrollToCaret();
        }

        void Redraw()
        {
            box->Clear();
            box->BackColor = ThemeManager::Current->Window;
            for each (String^ s in Get(CurrentSource)) AppendLine(s);
        }

        void OnSourceChanged(Object^ sender, EventArgs^ e) { Redraw(); }
        void OnClear(Object^ sender, EventArgs^ e) { Clear(CurrentSource); }

        // a double-click or Enter goes to the place the line names: a diagnostic, or any "file:line:col:" /
        // "file(line,col):" line, as Enter on White's Console does
        void OnDoubleClick(Object^ sender, MouseEventArgs^ e)
        {
            OpenLine(box->GetLineFromCharIndex(box->GetCharIndexFromPosition(e->Location)));
        }

        // Enter on the line the caret is on (WP2.10, I11): the mouse is no longer the only way there
        void OnBoxPreviewKey(Object^ sender, PreviewKeyDownEventArgs^ e) { if (e->KeyData == Keys::Enter) e->IsInputKey = true; }
        void OnBoxKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode != Keys::Enter || e->Modifiers != Keys::None) return;
            e->SuppressKeyPress = true;
            OpenLine(box->GetLineFromCharIndex(box->SelectionStart));
        }

        void OpenLine(int line)
        {
            if (line < 0 || line >= box->Lines->Length) return;
            // The log names a file from its project's folder, or from <tools>: the place is read as written and the
            // window finds the file (MainForm::OnNavigateTo) - a name a path cannot hold is no reason to go nowhere.
            // the place as the line names it after a lane's "1> " and a project's "fir: " (1.10.48, 1.24)
            String^ text = BuildMessageParser::Unmarked(box->Lines[line]);
            BuildMessage^ m = BuildMessageParser::TryParseLocation(text, nullptr);
            if (m == nullptr || m->Line <= 0) m = BuildMessageParser::TryParse(text, nullptr);
            if (m == nullptr || m->Line <= 0) return;
            NavigateTo(m->File, m->Line, m->Column);
        }
    };

    // -------------------------------------------------------------------------
    public ref class ErrorListPane : public ToolPane
    {
    public:
        ErrorListPane() : ToolPane("ErrorList", "Error List", "error")
        {
            all = gcnew List<BuildMessage^>();
            ToolStrip^ bar = PaneUtil::MakeBar();
            btnErrors = MakeToggle(bar, "error");
            btnWarnings = MakeToggle(bar, "warning");
            btnInfos = MakeToggle(bar, "info");
            ToolStripButton^ clear = gcnew ToolStripButton("Clear");
            clear->Click += gcnew EventHandler(this, &ErrorListPane::OnClear);
            bar->Items->Add(gcnew ToolStripSeparator());
            bar->Items->Add(clear);

            list = PaneUtil::MakeList("Error List", gcnew array<String^>{ "", "Code", "Description", "Project", "File", "Line" },
                                      gcnew array<int>{ 26, 70, 520, 110, 200, 50 });
            list->SmallImageList = IconFactory::CreateImageList(gcnew array<String^>{ "error", "warning", "info" });
            // by any column (the first by its icon's name: error, info, warning); a tie by file, line, code, description
            ListSorter::Attach(list, gcnew array<SortKind>{ SortKind::Text, SortKind::Text, SortKind::Text, SortKind::Text, SortKind::Text, SortKind::Line },
                               gcnew array<int>{ 4, 5, 1, 2 });
            // A row is activated - a double-click anywhere on it, or Enter - and the list itself says so: the pane no
            // longer waits on the DoubleClick WinForms makes up from where the pointer is when the button comes up.
            list->Activation = ItemActivation::Standard;
            list->ItemActivate += gcnew EventHandler(this, &ErrorListPane::OnDoubleClick);
            Controls->Add(list);
            Controls->Add(bar);
            errors = warnings = infos = 0;
            UpdateCounts();
        }

        event NavigateHandler^ Navigate;
        event NavigateColumnHandler^ NavigateTo;

        property int ErrorCount { int get() { return errors; } }
        property int WarningCount { int get() { return warnings; } }

        // the first error listed, where a failed build takes the caret
        BuildMessage^ FirstError()
        {
            for each (BuildMessage^ m in all)
                if (m->Sev == Severity::Error && m->Line > 0 && !String::IsNullOrEmpty(m->File)) return m;
            return nullptr;
        }

        void Clear() { all->Clear(); list->Items->Clear(); errors = warnings = infos = 0; UpdateCounts(); }

        void Add(BuildMessage^ m)
        {
            all->Add(m);
            if (m->Sev == Severity::Error) errors++;
            else if (m->Sev == Severity::Warning) warnings++;
            else infos++;
            if (IsShown(m)) list->Items->Add(MakeItem(m));
            UpdateCounts();
        }

    private:
        List<BuildMessage^>^ all;
        ListView^ list;
        ToolStripButton^ btnErrors;
        ToolStripButton^ btnWarnings;
        ToolStripButton^ btnInfos;
        int errors, warnings, infos;     // kept while adding, not recounted per message

        ToolStripButton^ MakeToggle(ToolStrip^ bar, String^ icon)
        {
            ToolStripButton^ b = gcnew ToolStripButton();
            b->Image = IconFactory::Get(icon);
            b->CheckOnClick = true;
            b->Checked = true;
            b->CheckedChanged += gcnew EventHandler(this, &ErrorListPane::OnFilterChanged);
            bar->Items->Add(b);
            return b;
        }

        void UpdateCounts()
        {
            btnErrors->Text = String::Format("{0} Errors", errors);
            btnWarnings->Text = String::Format("{0} Warnings", warnings);
            btnInfos->Text = String::Format("{0} Messages", infos);
        }

        bool IsShown(BuildMessage^ m)
        {
            if (m->Sev == Severity::Error) return btnErrors->Checked;
            if (m->Sev == Severity::Warning) return btnWarnings->Checked;
            return btnInfos->Checked;
        }

        ListViewItem^ MakeItem(BuildMessage^ m)
        {
            ListViewItem^ it = gcnew ListViewItem(String::Empty);
            if (m->Sev == Severity::Error) it->ImageKey = "error";
            else if (m->Sev == Severity::Warning) it->ImageKey = "warning";
            else it->ImageKey = "info";
            it->SubItems->Add(m->Code);
            it->SubItems->Add(m->Text);
            it->SubItems->Add(m->Project);
            // the file relative to its project, so two files of one name are told apart; the whole path as the row's tip
            it->SubItems->Add(PaneUtil::Shown(m->File));
            it->SubItems->Add(m->Line > 0 ? m->Line.ToString() : String::Empty);
            it->ToolTipText = String::IsNullOrEmpty(m->File) ? String::Empty : m->File;
            it->Tag = m;
            return it;
        }

        void OnFilterChanged(Object^ sender, EventArgs^ e)
        {
            list->BeginUpdate();
            list->Items->Clear();
            for each (BuildMessage^ m in all) if (IsShown(m)) list->Items->Add(MakeItem(m));
            list->EndUpdate();
        }

        void OnClear(Object^ sender, EventArgs^ e) { Clear(); }

        void OnDoubleClick(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            BuildMessage^ m = safe_cast<BuildMessage^>(list->SelectedItems[0]->Tag);
            NavigateTo(m->File, m->Line, m->Column);     // with no file too: the window says that there is none
        }
    };

    // -------------------------------------------------------------------------
    public ref class FindResultsPane : public ToolPane
    {
    public:
        FindResultsPane() : ToolPane("FindResults", "Find Results", "find")
        {
            header = gcnew Label();
            header->Dock = DockStyle::Top;
            header->Height = 24;
            header->TextAlign = ContentAlignment::MiddleLeft;
            header->Padding = WF::Padding(6, 0, 0, 0);
            list = PaneUtil::MakeList("Find Results", gcnew array<String^>{ "File", "Line", "Text" }, gcnew array<int>{ 220, 60, 700 });
            list->Font = PaneUtil::MonoFont();
            ListSorter::Attach(list, gcnew array<SortKind>{ SortKind::Text, SortKind::Line, SortKind::Text }, gcnew array<int>{ 0, 1 });
            // a row opens by Enter or a double-click, as the Error List's (WP2.10, I11)
            list->Activation = ItemActivation::Standard;
            list->ItemActivate += gcnew EventHandler(this, &FindResultsPane::OnActivate);
            Controls->Add(list);
            Controls->Add(header);
        }

        event NavigateHandler^ Navigate;

        // nothing found, nothing asked: what a closed workspace leaves
        void Clear()
        {
            list->Items->Clear();
            header->Text = String::Empty;
        }

        void Begin(String^ what)
        {
            list->Items->Clear();
            header->Text = "Find all \"" + what + "\"";
            list->BeginUpdate();
        }
        void Add(String^ file, int line, String^ text)
        {
            // the file relative to its project (two main.c of two folders told apart), the whole path as the row's tip
            ListViewItem^ it = gcnew ListViewItem(PaneUtil::Shown(file));
            it->SubItems->Add(line.ToString());
            it->SubItems->Add(text->Trim());
            it->ToolTipText = file;
            it->Tag = gcnew Tuple<String^, int>(file, line);
            list->Items->Add(it);
        }
        void End(int files)
        {
            list->EndUpdate();
            header->Text = header->Text + String::Format("   -   {0} match(es) in {1} file(s)", list->Items->Count, files);
        }

    private:
        Label^ header;
        ListView^ list;

        void OnActivate(Object^ sender, EventArgs^ e)
        {
            if (list->SelectedItems->Count == 0) return;
            Tuple<String^, int>^ t = safe_cast<Tuple<String^, int>^>(list->SelectedItems[0]->Tag);
            Navigate(t->Item1, t->Item2);
        }
    };

    // -------------------------------------------------------------------------
    public ref class TerminalPane : public ToolPane
    {
    public:
        TerminalPane() : ToolPane("Terminal", "Terminal", "terminal")
        {
            proc = nullptr;
            ExtraPath = String::Empty;
            WorkingDirectory = Environment::GetFolderPath(Environment::SpecialFolder::MyDocuments);
            output = gcnew RichTextBox();
            output->Dock = DockStyle::Fill;
            output->ReadOnly = true;
            output->BorderStyle = WF::BorderStyle::None;
            output->Font = PaneUtil::MonoFont();
            output->WordWrap = false;
            input = gcnew TextBox();
            input->Dock = DockStyle::Bottom;
            input->Font = PaneUtil::MonoFont();
            input->KeyDown += gcnew KeyEventHandler(this, &TerminalPane::OnInputKey);
            ToolStrip^ bar = PaneUtil::MakeBar();
            ToolStripButton^ restart = gcnew ToolStripButton("Restart");
            restart->Image = IconFactory::Get("restart");
            restart->Click += gcnew EventHandler(this, &TerminalPane::OnRestart);
            bar->Items->Add(restart);
            ToolStripButton^ clear = gcnew ToolStripButton("Clear");
            clear->Click += gcnew EventHandler(this, &TerminalPane::OnClear);
            bar->Items->Add(clear);
            Controls->Add(output);
            Controls->Add(input);
            Controls->Add(bar);
            VisibleChanged += gcnew EventHandler(this, &TerminalPane::OnVisibleChanged);
            Write("GRIDE terminal - type a command below and press Enter. cmd.exe is started on first use, "
                  "with the toolchain folders on PATH.\n");
        }

        property String^ ExtraPath;          // toolchain folders added to PATH
        property String^ WorkingDirectory;

        // started on the first command, not when the pane is shown: cmd.exe may be
        // blocked by policy, and most sessions never use the terminal
        void StartShell()
        {
            StopShell();
            ProcessStartInfo^ si = gcnew ProcessStartInfo("cmd.exe", "/Q");
            si->UseShellExecute = false;
            si->RedirectStandardInput = true;
            si->RedirectStandardOutput = true;
            si->RedirectStandardError = true;
            si->CreateNoWindow = true;
            if (Directory::Exists(WorkingDirectory)) si->WorkingDirectory = WorkingDirectory;
            if (!String::IsNullOrEmpty(ExtraPath))
                si->EnvironmentVariables["PATH"] = ExtraPath + ";" + si->EnvironmentVariables["PATH"];
            Process^ p = gcnew Process();
            p->StartInfo = si;
            p->EnableRaisingEvents = true;
            p->OutputDataReceived += gcnew DataReceivedEventHandler(this, &TerminalPane::OnData);
            p->ErrorDataReceived += gcnew DataReceivedEventHandler(this, &TerminalPane::OnData);
            p->Exited += gcnew EventHandler(this, &TerminalPane::OnExited);
            try
            {
                p->Start();
                p->BeginOutputReadLine();
                p->BeginErrorReadLine();
                proc = p;
                started = DateTime::Now;
            }
            catch (Exception^ ex)
            {
                Write("Cannot start cmd.exe: " + ex->Message + "\nThe terminal is not available on this computer; "
                      "build and run commands of GRIDE do not need it.\n");
                proc = nullptr;
            }
        }

        void StopShell()
        {
            Process^ p = proc;
            proc = nullptr;
            if (p == nullptr) return;
            try
            {
                p->EnableRaisingEvents = false;
                if (!p->HasExited) p->Kill();
                p->Close();
            }
            catch (Exception^) { }
        }

    protected:
        ~TerminalPane() { StopShell(); }

    private:
        Process^ proc;
        DateTime started;
        RichTextBox^ output;
        TextBox^ input;

        void Write(String^ s)
        {
            output->AppendText(s);
            output->ScrollToCaret();
        }

        void Post(String^ s)
        {
            if (IsDisposed || !IsHandleCreated) return;
            try { BeginInvoke(gcnew Action<String^>(this, &TerminalPane::Write), s); }
            catch (Exception^) { }
        }

        void OnData(Object^ sender, DataReceivedEventArgs^ e)
        {
            if (e->Data != nullptr) Post(e->Data + "\n");
        }

        void OnExited(Object^ sender, EventArgs^ e)
        {
            Process^ p = safe_cast<Process^>(sender);
            int code = 0;
            try { code = p->ExitCode; } catch (Exception^) { }
            String^ s = String::Format("[cmd.exe ended, exit code {0}]\n", code);
            if ((DateTime::Now - started).TotalSeconds < 3)
                s = s + "cmd.exe stopped right after starting - it may be disabled by a policy on this computer.\n";
            Post(s);
        }

        void OnInputKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode != Keys::Enter) return;
            e->SuppressKeyPress = true;
            if (proc == nullptr || proc->HasExited) StartShell();
            if (proc == nullptr) return;       // cmd.exe could not be started (message already shown)
            Write("> " + input->Text + "\n");
            try { proc->StandardInput->WriteLine(input->Text); }
            catch (Exception^ ex) { Write("Terminal error: " + ex->Message + "\n"); }
            input->Clear();
        }

        void OnRestart(Object^ sender, EventArgs^ e) { output->Clear(); StopShell(); StartShell(); }
        void OnClear(Object^ sender, EventArgs^ e) { output->Clear(); }
        void OnVisibleChanged(Object^ sender, EventArgs^ e)
        {
            if (Visible) input->Focus();
        }
    };
}}
