#pragma once
// ============================================================================
//  GRIDE 2.0 - Dialogs: input box, find in files, new project, find/replace,
//  project properties (PropertyGrid views)
// ============================================================================
#include "../Editor/CodeEditor.h"
#include "../Import/CcsImporter.h"
#include "../Import/VsImporter.h"
#include "ListText.h"

using namespace System::ComponentModel;

namespace Gride
{
    // ------------------------------------------------------------------ helpers
    public ref class Ui abstract sealed
    {
    public:
        static Label^ AddLabel(Control^ parent, String^ text, int x, int y)
        {
            Label^ l = gcnew Label();
            l->Text = text;
            l->AutoSize = true;
            l->Location = Point(x, y + 3);
            parent->Controls->Add(l);
            return l;
        }

        static TextBox^ AddText(Control^ parent, int x, int y, int w)
        {
            TextBox^ t = gcnew TextBox();
            t->Location = Point(x, y);
            t->Width = w;
            parent->Controls->Add(t);
            return t;
        }

        static Button^ AddButton(Control^ parent, String^ text, int x, int y, int w)
        {
            Button^ b = gcnew Button();
            b->Text = text;
            b->Location = Point(x, y);
            b->Size = System::Drawing::Size(w, 26);
            parent->Controls->Add(b);
            return b;
        }

        static CheckBox^ AddCheck(Control^ parent, String^ text, int x, int y)
        {
            CheckBox^ c = gcnew CheckBox();
            c->Text = text;
            c->AutoSize = true;
            c->Location = Point(x, y);
            parent->Controls->Add(c);
            return c;
        }

        static void SetupDialog(Form^ f, String^ title, int w, int h)
        {
            // Font first, then sizes; no auto-scaling surprises after the layout is set.
            f->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
            f->Font = SystemFonts::MessageBoxFont;
            f->Text = title;
            f->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            f->MaximizeBox = false;
            f->MinimizeBox = false;
            f->ShowInTaskbar = false;
            f->StartPosition = FormStartPosition::CenterParent;
            f->ClientSize = System::Drawing::Size(w, h);
        }

        static void Error(IWin32Window^ owner, String^ text)
        {
            MessageBox::Show(owner, text, AppInfo::Name, MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        static void Info(IWin32Window^ owner, String^ text)
        {
            MessageBox::Show(owner, text, AppInfo::Name, MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        static void Warn(IWin32Window^ owner, String^ text)
        {
            MessageBox::Show(owner, text, AppInfo::Name, MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }

        static bool Confirm(IWin32Window^ owner, String^ text)
        {
            return MessageBox::Show(owner, text, AppInfo::Name, MessageBoxButtons::YesNo, MessageBoxIcon::Question)
                   == System::Windows::Forms::DialogResult::Yes;
        }

        // one of a list (a solution's C++ projects): the one chosen, or nullptr
        static String^ Choose(IWin32Window^ owner, String^ title, String^ prompt, List<String^>^ items)
        {
            Form^ f = gcnew Form();
            SetupDialog(f, title, 420, 300);
            Label^ l = AddLabel(f, prompt, 12, 10);
            l->MaximumSize = System::Drawing::Size(396, 0);
            ListBox^ list = gcnew ListBox();
            list->Location = Point(12, 40);
            list->Size = System::Drawing::Size(396, 186);
            for each (String^ i in items) list->Items->Add(i);
            if (list->Items->Count > 0) list->SelectedIndex = 0;
            f->Controls->Add(list);
            Button^ ok = AddButton(f, "Open", 252, 236, 75);
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            Button^ cancel = AddButton(f, "Cancel", 333, 236, 75);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            f->AcceptButton = ok;
            f->CancelButton = cancel;
            try
            {
                bool picked = f->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK;
                return picked && list->SelectedItem != nullptr ? safe_cast<String^>(list->SelectedItem) : nullptr;
            }
            finally { delete f; }
        }

        // a read-only text window for a long reference (Help > Placeholder Reference)
        static void ShowText(IWin32Window^ owner, String^ title, String^ text)
        {
            Form^ f = gcnew Form();
            SetupDialog(f, title, 920, 560);
            f->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            f->MaximizeBox = true;
            TextBox^ t = gcnew TextBox();
            t->Multiline = true;
            t->ReadOnly = true;
            t->WordWrap = false;
            t->ScrollBars = System::Windows::Forms::ScrollBars::Both;
            t->Font = gcnew System::Drawing::Font("Consolas", 9.0f);
            t->BackColor = SystemColors::Window;
            t->Text = text;
            t->TabStop = false;
            t->Dock = DockStyle::Fill;
            f->Controls->Add(t);
            Button^ close = gcnew Button();
            close->Text = "Close";
            close->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            close->Dock = DockStyle::Bottom;
            close->Height = 30;
            f->Controls->Add(close);
            f->CancelButton = close;
            try { f->ShowDialog(owner); }
            finally { delete f; }
        }
    };

    // ------------------------------------------------------------------ input box
    public ref class InputDialog : public Form
    {
    public:
        InputDialog(String^ title, String^ prompt, String^ initial)
        {
            Ui::SetupDialog(this, title, 420, 110);
            Ui::AddLabel(this, prompt, 12, 12);
            txt = Ui::AddText(this, 12, 38, 396);
            txt->Text = initial == nullptr ? String::Empty : initial;
            Button^ ok = Ui::AddButton(this, "OK", 252, 74, 75);
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            Button^ cancel = Ui::AddButton(this, "Cancel", 333, 74, 75);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            AcceptButton = ok;
            CancelButton = cancel;
        }

        property String^ Value { String^ get() { return txt->Text->Trim(); } }

        static String^ Ask(IWin32Window^ owner, String^ title, String^ prompt, String^ initial)
        {
            InputDialog^ d = gcnew InputDialog(title, prompt, initial);
            try
            {
                if (d->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK) return d->Value;
                return nullptr;
            }
            finally { delete d; }
        }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            Form::OnShown(e);
            txt->Focus();
            txt->SelectAll();
        }

    private:
        TextBox^ txt;
    };

    // ------------------------------------------------------------------ find in files (WP2.10, I12)
    // the text, and how it is looked for: the case, a whole word, a regular expression; a regular expression that does
    // not parse is said here and the dialog stays open
    public ref class FindInFilesDialog : public Form
    {
    public:
        FindInFilesDialog(String^ initial, bool matchCase, bool wholeWord, bool regex)
        {
            Ui::SetupDialog(this, "Find in Files", 420, 140);
            Ui::AddLabel(this, "Find in all project files:", 12, 12);
            txt = Ui::AddText(this, 12, 34, 396);
            txt->Text = initial == nullptr ? String::Empty : initial;
            chkCase = Ui::AddCheck(this, "Match &case", 12, 64);
            chkCase->Checked = matchCase;
            chkWord = Ui::AddCheck(this, "Whole &word", 120, 64);
            chkWord->Checked = wholeWord;
            chkRegex = Ui::AddCheck(this, "Regular e&xpression", 228, 64);
            chkRegex->AutoSize = true;
            chkRegex->Checked = regex;
            lblInfo = Ui::AddLabel(this, String::Empty, 12, 106);
            lblInfo->ForeColor = Color::Firebrick;
            lblInfo->AutoSize = false;
            lblInfo->AutoEllipsis = true;
            lblInfo->Width = 230;
            lblInfo->Height = 30;
            tip = gcnew ToolTip();
            Button^ ok = Ui::AddButton(this, "Find All", 252, 102, 75);
            ok->Click += gcnew EventHandler(this, &FindInFilesDialog::OnOk);
            Button^ cancel = Ui::AddButton(this, "Cancel", 333, 102, 75);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            AcceptButton = ok;
            CancelButton = cancel;
        }

        property String^ Value { String^ get() { return txt->Text; } }
        property bool MatchCase { bool get() { return chkCase->Checked; } }
        property bool WholeWord { bool get() { return chkWord->Checked; } }
        property bool UseRegex { bool get() { return chkRegex->Checked; } }
        property Regex^ Pattern { Regex^ get() { return pattern; } }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            Form::OnShown(e);
            txt->Focus();
            txt->SelectAll();
        }

    private:
        TextBox^ txt;
        CheckBox^ chkCase;
        CheckBox^ chkWord;
        CheckBox^ chkRegex;
        Label^ lblInfo;
        Regex^ pattern;
        ToolTip^ tip;

        void OnOk(Object^ sender, EventArgs^ e)
        {
            if (txt->Text->Length == 0) { lblInfo->Text = "Type what to find."; return; }
            try { pattern = FindPattern::Build(txt->Text, MatchCase, WholeWord, UseRegex); }
            catch (ArgumentException^ ex) { lblInfo->Text = ex->Message; tip->SetToolTip(lblInfo, ex->Message); return; }
            DialogResult = System::Windows::Forms::DialogResult::OK;
            Close();
        }
    };

    // ------------------------------------------------------------------ new project
    public ref class NewProjectDialog : public Form
    {
    public:
        NewProjectDialog(String^ defaultLocation)
        {
            Ui::SetupDialog(this, "New Project", 520, 290);
            Ui::AddLabel(this, "Name:", 12, 14);
            txtName = Ui::AddText(this, 110, 12, 398);
            txtName->Text = "MyProject";
            Ui::AddLabel(this, "Location:", 12, 46);
            txtLocation = Ui::AddText(this, 110, 44, 310);
            txtLocation->Text = defaultLocation;
            Button^ browse = Ui::AddButton(this, "Browse...", 428, 42, 80);
            browse->Click += gcnew EventHandler(this, &NewProjectDialog::OnBrowse);

            Ui::AddLabel(this, "Language:", 12, 80);
            cboLanguage = gcnew ComboBox();
            cboLanguage->DropDownStyle = ComboBoxStyle::DropDownList;
            cboLanguage->Location = Point(110, 78);
            cboLanguage->Width = 150;
            for each (String^ n in Names::LanguageNames()) cboLanguage->Items->Add(n);
            cboLanguage->SelectedIndex = 0;
            Controls->Add(cboLanguage);

            Ui::AddLabel(this, "Target:", 280, 80);
            cboTarget = gcnew ComboBox();
            cboTarget->DropDownStyle = ComboBoxStyle::DropDownList;
            cboTarget->Location = Point(340, 78);
            cboTarget->Width = 168;
            for each (String^ n in Names::TargetNames()) cboTarget->Items->Add(n);
            cboTarget->SelectedIndex = 0;
            Controls->Add(cboTarget);

            // where the files go: beside the .pro, or sources in src\ and headers in inc\ with inc an include folder
            // (the .pro's "include"), so that a source says #include "name.h" and never "inc/name.h"
            Ui::AddLabel(this, "Layout:", 12, 114);
            cboLayout = gcnew ComboBox();
            cboLayout->DropDownStyle = ComboBoxStyle::DropDownList;
            cboLayout->Location = Point(110, 112);
            cboLayout->Width = 398;
            cboLayout->Items->Add("Every file in the project folder");
            cboLayout->Items->Add("Sources in src\\, headers in inc\\ (inc is an include folder)");
            cboLayout->SelectedIndex = 0;
            Controls->Add(cboLayout);
            chkMain = Ui::AddCheck(this, "Create a main source file", 110, 146);
            chkMain->Checked = true;
            chkHeader = Ui::AddCheck(this, "Create a header file (.h) and include it from main", 110, 172);
            chkHeader->AutoSize = true;
            chkFolder = Ui::AddCheck(this, "Create a folder for the project", 110, 198);
            chkFolder->Checked = true;
            cboLanguage->SelectedIndexChanged += gcnew EventHandler(this, &NewProjectDialog::OnLanguage);
            OnLanguage(nullptr, nullptr);
            Button^ ok = Ui::AddButton(this, "Create", 352, 248, 75);
            ok->Click += gcnew EventHandler(this, &NewProjectDialog::OnOk);
            Button^ cancel = Ui::AddButton(this, "Cancel", 433, 248, 75);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            AcceptButton = ok;
            CancelButton = cancel;
        }

        property String^ ProjectName   { String^ get() { return txtName->Text->Trim(); } }
        property LanguageKind Language { LanguageKind get() { return Names::ParseLanguage(safe_cast<String^>(cboLanguage->SelectedItem)); } }
        property TargetKind Target     { TargetKind get() { return Names::ParseTarget(safe_cast<String^>(cboTarget->SelectedItem)); } }
        property bool CreateMainFile   { bool get() { return chkMain->Checked; } }
        // sources in src\ and headers in inc\, inc an include folder; else every file beside the .pro
        property bool SplitLayout      { bool get() { return cboLayout->SelectedIndex == 1; } }
        // <name>.h written (C and C++ alike), and included from main when there is one
        property bool CreateHeader     { bool get() { return chkHeader->Enabled && chkHeader->Checked; } }
        property String^ ProjectFolder
        {
            String^ get()
            {
                String^ loc = txtLocation->Text->Trim();
                return chkFolder->Checked ? Path::Combine(loc, ProjectName) : loc;
            }
        }

    private:
        TextBox^ txtName;
        TextBox^ txtLocation;
        ComboBox^ cboLanguage;
        ComboBox^ cboTarget;
        ComboBox^ cboLayout;
        CheckBox^ chkHeader;

        // Shalimar has no headers
        void OnLanguage(Object^, EventArgs^)
        {
            chkHeader->Enabled = Language != LanguageKind::Shalimar;
        }
        CheckBox^ chkMain;
        CheckBox^ chkFolder;

        void OnBrowse(Object^ sender, EventArgs^ e)
        {
            FolderBrowserDialog^ d = gcnew FolderBrowserDialog();
            d->Description = "Choose the folder that will contain the project";
            d->SelectedPath = txtLocation->Text;
            if (d->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) txtLocation->Text = d->SelectedPath;
            delete d;
        }

        void OnOk(Object^ sender, EventArgs^ e)
        {
            if (!PathUtil::IsValidFileName(ProjectName))
            {
                Ui::Error(this, "Please enter a valid project name (no \\ / : * ? \" < > |).");
                return;
            }
            String^ loc = txtLocation->Text->Trim();
            try
            {
                if (String::IsNullOrEmpty(loc) || !Path::IsPathRooted(loc)) throw gcnew ArgumentException();
                Path::GetFullPath(loc);
            }
            catch (Exception^)
            {
                Ui::Error(this, "Please enter a valid full location path.");
                return;
            }
            String^ proFile = Path::Combine(ProjectFolder, String::Concat(ProjectName, ".pro"));
            if (File::Exists(proFile))
            {
                Ui::Error(this, String::Format("A project already exists at:\n{0}", proFile));
                return;
            }
            DialogResult = System::Windows::Forms::DialogResult::OK;
            Close();
        }
    };

    // ------------------------------------------------------------------ find / replace
    public ref class FindReplaceDialog : public Form
    {
    public:
        FindReplaceDialog(Func<CodeEditor^>^ getEditor)
        {
            this->getEditor = getEditor;
            Ui::SetupDialog(this, "Find and Replace", 470, 170);
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
            StartPosition = FormStartPosition::Manual;

            Ui::AddLabel(this, "Find what:", 10, 12);
            txtFind = Ui::AddText(this, 100, 10, 260);
            lblReplace = Ui::AddLabel(this, "Replace with:", 10, 42);
            txtReplace = Ui::AddText(this, 100, 40, 260);
            chkCase = Ui::AddCheck(this, "Match case", 100, 72);
            chkWord = Ui::AddCheck(this, "Whole word", 200, 72);
            chkUp = Ui::AddCheck(this, "Search up", 300, 72);
            lblInfo = Ui::AddLabel(this, "", 10, 136);
            lblInfo->ForeColor = Color::DimGray;

            btnNext = Ui::AddButton(this, "Find Next", 372, 8, 90);
            btnNext->Click += gcnew EventHandler(this, &FindReplaceDialog::OnFindNext);
            btnReplace = Ui::AddButton(this, "Replace", 372, 38, 90);
            btnReplace->Click += gcnew EventHandler(this, &FindReplaceDialog::OnReplace);
            btnAll = Ui::AddButton(this, "Replace All", 372, 68, 90);
            btnAll->Click += gcnew EventHandler(this, &FindReplaceDialog::OnReplaceAll);
            Button^ close = Ui::AddButton(this, "Close", 372, 132, 90);
            close->Click += gcnew EventHandler(this, &FindReplaceDialog::OnCloseClick);
            AcceptButton = btnNext;
            CancelButton = close;
        }

        property String^ SearchText { String^ get() { return txtFind->Text; } }

        void ShowFor(IWin32Window^ owner, bool replace, String^ initial)
        {
            lblReplace->Visible = replace;
            txtReplace->Visible = replace;
            btnReplace->Visible = replace;
            btnAll->Visible = replace;
            Text = replace ? Str("Replace") : Str("Find");
            if (!String::IsNullOrEmpty(initial) && initial->IndexOf(L'\n') < 0) txtFind->Text = initial;
            lblInfo->Text = String::Empty;
            if (!Visible)
            {
                Form^ of = dynamic_cast<Form^>(owner);
                if (of != nullptr) Location = Point(of->Right - Width - 40, of->Top + 120);
                Show(owner);
            }
            Activate();
            txtFind->Focus();
            txtFind->SelectAll();
        }

        bool FindNext()
        {
            CodeEditor^ ed = getEditor->Invoke();
            if (ed == nullptr || String::IsNullOrEmpty(txtFind->Text)) return false;
            bool found = ed->FindNext(txtFind->Text, chkCase->Checked, chkWord->Checked, chkUp->Checked);
            lblInfo->Text = found ? String::Empty : String::Format("'{0}' was not found.", txtFind->Text);
            return found;
        }

    protected:
        virtual void OnFormClosing(FormClosingEventArgs^ e) override
        {
            if (e->CloseReason == System::Windows::Forms::CloseReason::UserClosing) { e->Cancel = true; Hide(); }
            Form::OnFormClosing(e);
        }

    private:
        Func<CodeEditor^>^ getEditor;
        TextBox^ txtFind;
        TextBox^ txtReplace;
        Label^ lblReplace;
        Label^ lblInfo;
        CheckBox^ chkCase;
        CheckBox^ chkWord;
        CheckBox^ chkUp;
        Button^ btnNext;
        Button^ btnReplace;
        Button^ btnAll;

        void OnFindNext(Object^ sender, EventArgs^ e) { FindNext(); }

        void OnReplace(Object^ sender, EventArgs^ e)
        {
            CodeEditor^ ed = getEditor->Invoke();
            if (ed == nullptr || String::IsNullOrEmpty(txtFind->Text)) return;
            if (ed->IsReadOnly) { lblInfo->Text = "The document is read-only."; return; }
            bool found = ed->ReplaceCurrent(txtFind->Text, txtReplace->Text, chkCase->Checked, chkWord->Checked, chkUp->Checked);
            lblInfo->Text = found ? String::Empty : Str("No more matches.");
        }

        void OnReplaceAll(Object^ sender, EventArgs^ e)
        {
            CodeEditor^ ed = getEditor->Invoke();
            if (ed == nullptr || String::IsNullOrEmpty(txtFind->Text)) return;
            if (ed->IsReadOnly) { lblInfo->Text = "The document is read-only."; return; }
            int n = ed->ReplaceAll(txtFind->Text, txtReplace->Text, chkCase->Checked, chkWord->Checked);
            lblInfo->Text = String::Format("{0} occurrence(s) replaced.", n);
        }

        void OnCloseClick(Object^ sender, EventArgs^ e) { Hide(); }
    };

    // ------------------------------------------------------------------ property views
    // **The compiler words a Toolchain row offers** (1.10.47, the user's report of 2026-12-24: "the other two Outlooks
    // compiler slection is not working as per demanded"): a drop-down of toolchain.json's words alone. The row was free
    // text, and a word it does not know became auto without a word - "C++11" typed built with c90, and "c++", which is
    // msvc's, built with cl.
    public ref class ToolWordConverter : public StringConverter
    {
    public:
        virtual bool GetStandardValuesSupported(ITypeDescriptorContext^) override { return true; }
        virtual bool GetStandardValuesExclusive(ITypeDescriptorContext^) override { return true; }
        virtual StandardValuesCollection^ GetStandardValues(ITypeDescriptorContext^) override { return gcnew StandardValuesCollection(ToolWords::Words()); }
    };

    // **Struct member alignment** (2026-12-30, as Visual Studio's C/C++ > Code Generation): the row's choices and the
    // .pro's "structAlignment" behind them - 1, 2, 4, 8 (the default, no key) or 16, c90's and cpp11's -Zp<n>
    public ref class StructAlignmentConverter : public StringConverter
    {
    public:
        static String^ Choice(int n)
        {
            if (!GrideProject::IsStructAlignment(n)) n = GrideProject::DefaultStructAlignment;
            if (n == 1) return "1 byte";
            if (n == GrideProject::DefaultStructAlignment) return String::Concat(n.ToString(), " bytes (default)");
            return String::Concat(n.ToString(), " bytes");
        }
        static array<String^>^ Choices()
        {
            List<String^>^ r = gcnew List<String^>();
            for each (int n in gcnew array<int>{ 1, 2, 4, 8, 16 }) r->Add(Choice(n));
            return r->ToArray();
        }
        static int Value(String^ choice)
        {
            for each (int n in gcnew array<int>{ 1, 2, 4, 8, 16 }) if (String::Equals(choice, Choice(n))) return n;
            return GrideProject::DefaultStructAlignment;
        }
        virtual bool GetStandardValuesSupported(ITypeDescriptorContext^) override { return true; }
        virtual bool GetStandardValuesExclusive(ITypeDescriptorContext^) override { return true; }
        virtual StandardValuesCollection^ GetStandardValues(ITypeDescriptorContext^) override { return gcnew StandardValuesCollection(Choices()); }
    };

    [DefaultProperty("Name")]
    public ref class ProjectPropertiesView
    {
    public:
        [Category("General"), Description("Project name.")]
        property String^ Name;
        [Category("General"), DisplayName("Language of new files"), Description("The language a new file of the project is written in (C90, C++11 or Shalimar). It chooses no compiler: Toolchain, or the toolbar's Compiler box, does.")]
        property LanguageKind Language;
        [Category("General"), Description("Target platform: Windows (MASM/LINK), Linux, macOS, or TMS6747 DSP (ASM6x/LNK6x/RTS6747).")]
        property TargetKind Target;
        [Category("General"), TypeConverter(ToolWordConverter::typeid), Description("The .pro's toolchain word (the toolbar's Compiler box writes it too): auto (each file's own compiler), c90, cpp11 or shalimar (cc1, cxx1 and shc are the same). cpp11 compiles every .c file as C++; one C++ file makes the whole project cpp11's, c90 named or not. A compiler named for a file it does not take otherwise refuses the build.")]
        property String^ Toolchain;
        [Category("General"), DisplayName("Struct member alignment"), TypeConverter(StructAlignmentConverter::typeid), Description("The .pro's structAlignment: no member of a struct, union or class is aligned beyond this many bytes - c90's and cpp11's -Zp<n>, as Visual Studio's Struct Member Alignment. 8 bytes is the default (no key in the .pro); the C6747 takes 8 and 16 only - its loads are aligned only.")]
        property String^ StructAlignment;
        [Category("General"), Description("The .pro's emulateOnly (TMS6747): the build stops at the assembly, which vm6747 runs - no asm6x, no lnk6x, no .out.")]
        property bool EmulateOnly;
        [Category("Output"), Description("Output file name without extension.")]
        property String^ OutputName;
        [Category("Run"), Description("The program's arguments as a command line: separated by spaces, one that holds a space in double quotes. Each reaches the program whole. The C6747 simulator takes none - Emulate hands them to the program.")]
        property String^ ProgramArguments;
        [Category("Paths"), Description("Include folders, separated by ';'. Relative to the project folder.")]
        property String^ IncludePaths;
        [Category("Paths"), Description("Libraries to link, separated by ';'.")]
        property String^ Libraries;
        [Category("Active Configuration"), ReadOnly(true), Description("Change the active configuration from the toolbar.")]
        property String^ Configuration;
        [Category("Active Configuration"), Description("Preprocessor defines, separated by ';'.")]
        property String^ Defines;
        [Category("Active Configuration"), Description("Extra compiler flags ($(CompileFlags)).")]
        property String^ CompilerFlags;
        [Category("Active Configuration"), Description("Extra assembler flags ($(AsmFlags)).")]
        property String^ AssemblerFlags;
        [Category("Active Configuration"), Description("Extra linker flags ($(LinkFlags)).")]
        property String^ LinkerFlags;
        [Category("Active Configuration"), Description("Output folder. You can use $(Target), $(Config) and $(Name).")]
        property String^ OutputDirectory;
        // the .pro's entry of Black's form for this configuration and target, which the build lays over the values above
        // field by field (2026-12-16, the audit's I1): said here, since nothing above shows it; it is edited in Black
        [Category("Active Configuration"), ReadOnly(true), DisplayName("Black's settings"),
         Description("What Black's own configuration in this .pro (\"configurations\") gives the build of the active configuration and target, over the values above. Edited in Black's Project > Properties.")]
        property String^ BlackSettings;

        static ProjectPropertiesView^ FromProject(GrideProject^ p)
        {
            ProjectPropertiesView^ v = gcnew ProjectPropertiesView();
            BuildConfiguration^ c = p->ActiveConfig();
            v->Name = p->Name;
            v->Language = p->LanguageValue;
            v->Target = p->TargetValue;
            v->Toolchain = ToolWords::Canonical(p->Toolchain);     // its first word, as the drop-down lists it
            v->StructAlignment = StructAlignmentConverter::Choice(p->StructAlignment);
            v->EmulateOnly = p->EmulateOnly;
            v->OutputName = p->OutputName;
            v->ProgramArguments = PathUtil::JoinArguments(p->Arguments());
            v->IncludePaths = PathUtil::JoinList(p->IncludePaths);
            v->Libraries = PathUtil::JoinList(p->Libraries);
            v->Configuration = c->Name;
            v->Defines = PathUtil::JoinList(c->Defines);
            v->CompilerFlags = c->Flags;
            v->AssemblerFlags = c->AsmFlags;
            v->LinkerFlags = c->LinkFlags;
            v->OutputDirectory = c->OutputDir;
            String^ black = p->BlackSettingsLine();
            v->BlackSettings = black->Length > 0 ? black : Str("none");
            return v;
        }

        void ApplyTo(GrideProject^ p)
        {
            if (!String::IsNullOrWhiteSpace(Name)) p->Name = Name->Trim();
            p->Language = Names::LanguageName(Language);
            p->Target = Names::TargetName(Target);
            p->Toolchain = ToolWords::Canonical(Toolchain);
            // set only where another was chosen: a value the .pro has that Grey cannot read stays then
            int aligned = StructAlignmentConverter::Value(StructAlignment);
            if (aligned != p->StructAlignment) p->StructAlignment = aligned;
            p->EmulateOnly = EmulateOnly;
            p->OutputName = String::IsNullOrWhiteSpace(OutputName) ? p->Name : OutputName->Trim();
            p->ProgramArgs = PathUtil::SplitArguments(ProgramArguments);
            p->IncludePaths = PathUtil::SplitList(IncludePaths);
            p->Libraries = PathUtil::SplitList(Libraries);
            BuildConfiguration^ c = p->ActiveConfig();
            c->Defines = PathUtil::SplitList(Defines);
            c->Flags = CompilerFlags == nullptr ? String::Empty : CompilerFlags->Trim();
            c->AsmFlags = AssemblerFlags == nullptr ? String::Empty : AssemblerFlags->Trim();
            c->LinkFlags = LinkerFlags == nullptr ? String::Empty : LinkerFlags->Trim();
            c->OutputDir = OutputDirectory;
            p->Normalize();
        }
    };

    // a project read from Visual Studio: only its run is GRIDE's - the program's arguments, emulateOnly and the
    // compiler, kept in GRIDE's settings (by its project file) or the .pro standing for it, never in Visual Studio's
    // files. A CCS project's properties are CcsProjectPropertiesView's.
    [DefaultProperty("ProgramArguments")]
    public ref class ImportedProjectPropertiesView
    {
    public:
        [Category("Project"), ReadOnly(true), Description("The project's name.")]
        property String^ Name;
        [Category("Project"), ReadOnly(true), Description("Where the project was read from: a CCS project's folder, a Visual Studio project's file. GRIDE writes nothing into its files.")]
        property String^ ReadFrom;
        [Category("Project"), ReadOnly(true), Description("The configuration built. Change it from the toolbar.")]
        property String^ Configuration;
        [Category("Build"), TypeConverter(ToolWordConverter::typeid), Description("The compiler: auto (by each file's language: c90, cpp11, shalimar), c90, cpp11, or msvc - Visual Studio's own cl (cl is the same word), which a Visual Studio project is written for. Kept with GRIDE's state for this project (its .pro, else the settings), never in its files.")]
        property String^ Toolchain;
        [Category("Build"), ReadOnly(true), DisplayName("Struct member alignment"), Description("The project's own, as its files give the active configuration (a Visual Studio project's StructMemberAlignment; 8 bytes, the default, where it says none): c90 and cpp11 take it as -Zp<n>, cl as its /Zp. Changed in the project's own IDE.")]
        property String^ StructAlignment;
        [Category("Run"), Description("The program's arguments as a command line: separated by spaces, one that holds a space in double quotes. Kept with GRIDE's state for this project (its .pro, else the settings), not in its files.")]
        property String^ ProgramArguments;
        [Category("Run"), Description("emulateOnly (a TMS6747 build): the build stops at the assembly, which vm6747 runs - no asm6x, no lnk6x, no .out. Kept with GRIDE's state for this project.")]
        property bool EmulateOnly;

        static ImportedProjectPropertiesView^ FromProject(GrideProject^ p)
        {
            ImportedProjectPropertiesView^ v = gcnew ImportedProjectPropertiesView();
            v->Name = p->Name;
            v->ReadFrom = p->IsVs ? (p->Vs->StateFile->Length > 0 ? String::Format("{0} (through {1})", p->FilePath, p->Vs->StateFile) : p->FilePath) : p->ProjectDir;
            v->Toolchain = ToolWords::Canonical(p->Toolchain);     // its first word, as the drop-down lists it
            v->StructAlignment = StructAlignmentConverter::Choice(p->StructAlignmentFor(p->ActiveConfig()));
            v->Configuration = p->ActiveConfig()->Name;
            v->ProgramArguments = PathUtil::JoinArguments(p->Arguments());
            v->EmulateOnly = p->EmulateOnly;
            return v;
        }

        void ApplyTo(GrideProject^ p)
        {
            p->ProgramArgs = PathUtil::SplitArguments(ProgramArguments);
            p->EmulateOnly = EmulateOnly;
            p->Toolchain = ToolWords::Canonical(Toolchain);
            p->Normalize();
        }
    };

    // **A CCS project's properties** (2026-12-17, the user's "Keep changes in workspace"): the active configuration's
    // include folders, defines and files not built as GRIDE builds them - CCS's, with GRIDE's changes - beside what
    // CCS's files say. A value changed in GRIDE is shown in bold, and Back to CCS takes CCS's again (the grid's reset).
    // On OK the lists become GRIDE's changes against CCS's, kept in .gride\edits.json beside the project; CCS's files are never written.
    public ref class CcsEditsView
    {
    public:
        [Category("Project"), ReadOnly(true), Description("The project's name.")]
        property String^ Name;
        [Category("Project"), ReadOnly(true), DisplayName("Read from"), Description("The CCS project's folder (CCS 7.4 / 5.5) or its .pjt (CCS 3.x), read afresh at every open and build. GRIDE never writes its files.")]
        property String^ ReadFrom;
        [Category("Project"), ReadOnly(true), Description("The configuration shown and built. Change it from the toolbar.")]
        property String^ Configuration;
        [Category("Project"), ReadOnly(true), DisplayName("Struct member alignment"), Description("A CCS project's is the default, 8 bytes: TI's compiler has no such setting, and the C6747's loads are aligned only.")]
        property String^ StructAlignment;

        [Category("Active Configuration"), DisplayName("Include folders"), Description("The configuration's include folders as GRIDE builds with them: CCS's, with GRIDE's changes, separated by ';', relative to the project's folder or absolute. Bold: changed in GRIDE - Back to CCS takes CCS's again. Kept in .gride\\edits.json in the project's folder, never in CCS's files.")]
        property String^ IncludeFolders;
        [Category("Active Configuration"), Description("The configuration's defines (NAME or NAME=value) as GRIDE builds with them: CCS's, with GRIDE's changes, separated by ';'. Bold: changed in GRIDE - Back to CCS takes CCS's again. Kept in .gride\\edits.json in the project's folder, never in CCS's files.")]
        property String^ Defines;
        [Category("Active Configuration"), DisplayName("Files not built"), Description("The project's files this configuration does not build: what CCS leaves out, with GRIDE's changes, separated by ';'. A file named here is left out; one CCS leaves out and not named here is built. Bold: changed in GRIDE - Back to CCS takes CCS's again.")]
        property String^ FilesNotBuilt;
        [Category("Active Configuration"), DisplayName("Libraries to link"), Description("The libraries the configuration links as GRIDE builds it: CCS's (its linker's libraries and the project's own .lib, .a and .obj files), with GRIDE's changes, separated by ';'. A path is relative to the project's folder or absolute; a bare name (libc.a) is looked for in the linker's search folders. Bold: changed in GRIDE - Back to CCS takes CCS's again. Kept in .gride\\edits.json in the project's folder, never in CCS's files.")]
        property String^ Libraries;

        [Category("From CCS"), ReadOnly(true), DisplayName("Include folders (CCS)"), Description("What the CCS project's files give the active configuration, read afresh.")]
        property String^ CcsIncludeFolders;
        [Category("From CCS"), ReadOnly(true), DisplayName("Defines (CCS)"), Description("What the CCS project's files give the active configuration, read afresh.")]
        property String^ CcsDefines;
        [Category("From CCS"), ReadOnly(true), DisplayName("Files not built (CCS)"), Description("What the CCS project's files leave out of the active configuration, read afresh.")]
        property String^ CcsFilesNotBuilt;
        [Category("From CCS"), ReadOnly(true), DisplayName("Libraries to link (CCS)"), Description("What the CCS project links in the active configuration, read afresh.")]
        property String^ CcsLibraries;

        [Category("Changed in GRIDE"), ReadOnly(true), DisplayName("Changes kept"), Description("Every change GRIDE keeps for this project, in .gride\\edits.json in its folder (a .pjt's in .gride\\<name>.edits.json) - one file the three GRIDE outlooks share - and never in CCS's files, over what CCS's files say: files added to or taken out of the project (Project > Add / Remove), and per configuration the include folders, defines, files not built, libraries to link and Compiler Options (Project > Compiler Options). A value nobody changed is still CCS's, and follows the CCS files when they change.")]
        property String^ Changes;

        // every change dropped on OK: All Back to CCS
        [Browsable(false)] property bool AllBack;

        bool ShouldSerializeIncludeFolders() { return !SameAs(IncludeFolders, CcsIncludeFolders, true); }
        void ResetIncludeFolders() { IncludeFolders = CcsIncludeFolders; }
        bool ShouldSerializeDefines() { return !SameAs(Defines, CcsDefines, false); }
        void ResetDefines() { Defines = CcsDefines; }
        bool ShouldSerializeFilesNotBuilt() { return !SameAs(FilesNotBuilt, CcsFilesNotBuilt, true); }
        void ResetFilesNotBuilt() { FilesNotBuilt = CcsFilesNotBuilt; }
        bool ShouldSerializeLibraries() { return !SameAs(Libraries, CcsLibraries, CcsEditing::Libraries); }
        void ResetLibraries() { Libraries = CcsLibraries; }

        void AllBackToCcs()
        {
            AllBack = true;
            ResetIncludeFolders(); ResetDefines(); ResetFilesNotBuilt(); ResetLibraries();
            Changes = "none - every change is dropped on OK";
        }

        // the project's values: CCS's (`b`) and the active configuration's with GRIDE's changes over them
        virtual void Fill(GrideProject^ p, CcsBase^ b)
        {
            dir = b->Dir;
            Name = p->Name;
            ReadFrom = p->IsCcs3 ? p->FilePath : p->ProjectDir;
            Configuration = p->ActiveConfig()->Name;
            StructAlignment = StructAlignmentConverter::Choice(p->StructAlignmentFor(p->ActiveConfig()));
            CcsBaseConfig^ bc = b->Config(Configuration);
            CcsConfigEdits^ c = p->Edits == nullptr ? nullptr : p->Edits->For(Configuration, false);
            List<String^>^ none = gcnew List<String^>();
            CcsIncludeFolders = Shown(bc == nullptr ? none : bc->Includes, true);
            CcsDefines = Shown(bc == nullptr ? none : bc->Defines, false);
            CcsFilesNotBuilt = Shown(bc == nullptr ? none : bc->Excluded, true);
            IncludeFolders = Shown(CcsEditing::Edited(bc == nullptr ? none : bc->Includes, c == nullptr ? nullptr : c->Includes, dir, true), true);
            Defines = Shown(CcsEditing::Edited(bc == nullptr ? none : bc->Defines, c == nullptr ? nullptr : c->Defines, dir, false), false);
            FilesNotBuilt = Shown(CcsEditing::Edited(bc == nullptr ? none : bc->Excluded, c == nullptr ? nullptr : c->Exclude, dir, true), true);
            CcsLibraries = Shown(bc == nullptr ? none : bc->Libraries, CcsEditing::Libraries);
            Libraries = Shown(CcsEditing::Edited(bc == nullptr ? none : bc->Libraries, c == nullptr ? nullptr : c->Libraries, dir, CcsEditing::Libraries), CcsEditing::Libraries);
            Changes = CcsEditing::Summary(p->Edits);
        }

        // GRIDE's changes after OK: the lists shown against CCS's, laid into the project's changes (`now`), kept only
        // where they change something
        CcsEdits^ EditsFor(CcsBase^ b, CcsEdits^ now)
        {
            CcsEdits^ e = AllBack || now == nullptr ? gcnew CcsEdits() : CcsEdits::Copy(now);
            CcsBaseConfig^ bc = b->Config(Configuration);
            if (bc != nullptr)
            {
                CcsConfigEdits^ c = e->For(bc->Name, true);
                c->Includes = CcsEditing::Diff(bc->Includes, Parsed(IncludeFolders, true), dir, true);
                c->Defines = CcsEditing::Diff(bc->Defines, Parsed(Defines, false), dir, false);
                c->Exclude = CcsEditing::Diff(bc->Excluded, Parsed(FilesNotBuilt, true), dir, true);
                c->Libraries = CcsEditing::Diff(bc->Libraries, Parsed(Libraries, CcsEditing::Libraries), dir, CcsEditing::Libraries);
            }
            return CcsEditing::Normalized(e, b);
        }

    protected:
        String^ dir;
        String^ Shown(List<String^>^ list, int kind)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ x in list) r->Add(CcsEditing::ShownAs(dir, x, kind));
            return String::Join("; ", r);
        }
        List<String^>^ Parsed(String^ text, int kind)
        {
            List<String^>^ r = gcnew List<String^>();
            if (text == nullptr) return r;
            for each (String^ s in text->Split(gcnew array<wchar_t>{ L';', L'\r', L'\n' }))
            {
                String^ x = s->Trim();
                if (x->Length > 0) r->Add(CcsEditing::FullAs(dir, x, kind));
            }
            return r;
        }
        bool SameAs(String^ a, String^ b, int kind)
        {
            List<String^>^ x = Parsed(a, kind);
            List<String^>^ y = Parsed(b, kind);
            return CcsEditing::Diff(y, x, dir, kind) == nullptr;
        }
    };

    // a CCS 7.4 / 5.5 project's: its changes, and the run as before - the program's arguments, emulateOnly and the
    // compiler, kept in GRIDE's settings with them
    public ref class CcsProjectPropertiesView : public CcsEditsView
    {
    public:
        [Category("Build"), TypeConverter(ToolWordConverter::typeid), Description("The compiler: auto (by each file's language: c90, cpp11, shalimar), c90 or cpp11. Kept in GRIDE's settings for this project, never in its files.")]
        property String^ Toolchain;
        [Category("Run"), Description("The program's arguments as a command line: separated by spaces, one that holds a space in double quotes. Kept in GRIDE's settings for this project, not in its files.")]
        property String^ ProgramArguments;
        [Category("Run"), Description("emulateOnly (a TMS6747 build): the build stops at the assembly, which vm6747 runs - no asm6x, no lnk6x, no .out. Kept in GRIDE's settings for this project.")]
        property bool EmulateOnly;

        virtual void Fill(GrideProject^ p, CcsBase^ b) override
        {
            CcsEditsView::Fill(p, b);
            Toolchain = ToolWords::Canonical(p->Toolchain);
            ProgramArguments = PathUtil::JoinArguments(p->Arguments());
            EmulateOnly = p->EmulateOnly;
        }
        void ApplyRun(GrideProject^ p)
        {
            p->ProgramArgs = PathUtil::SplitArguments(ProgramArguments);
            p->EmulateOnly = EmulateOnly;
            p->Toolchain = ToolWords::Canonical(Toolchain);
            p->Normalize();
        }
    };

    public ref class FileInfoView
    {
    public:
        FileInfoView(String^ path, GrideProject^ project, IdeSettings^ s)
        {
            fileName = Path::GetFileName(path);
            fullPath = path;
            relative = project != nullptr ? project->RelativePath(path) : path;
            exists = File::Exists(path);
            if (exists)
            {
                FileInfo^ fi = gcnew FileInfo(path);
                size = fi->Length;
                modified = fi->LastWriteTime.ToString("yyyy-MM-dd HH:mm:ss");
            }
            else modified = "(missing)";
            String^ ext = Path::GetExtension(path);
            String^ comp = TargetInfo::CompilerFor(ext, s);
            if (comp != nullptr)                                   kind = "Source (compiled)";
            else if (TargetInfo::IsAssemblySource(ext))            kind = "Assembly source";
            else if (TargetInfo::IsHeader(ext))                    kind = "Header";
            else if (project != nullptr && TargetInfo::IsLinkerCommandFile(ext, project->TargetValue)) kind = "Linker command file";
            else                                                   kind = "Other (not built)";
            language = LanguageDefs::ModeName(LanguageDefs::ModeForFile(path, s, project));
        }

        [Category("File"), ReadOnly(true)] property String^ FileName { String^ get() { return fileName; } }
        [Category("File"), ReadOnly(true)] property String^ FullPath { String^ get() { return fullPath; } }
        [Category("File"), ReadOnly(true)] property String^ RelativePath { String^ get() { return relative; } }
        [Category("File"), ReadOnly(true)] property bool Exists { bool get() { return exists; } }
        [Category("File"), ReadOnly(true)] property Int64 SizeBytes { Int64 get() { return size; } }
        [Category("File"), ReadOnly(true)] property String^ Modified { String^ get() { return modified; } }
        [Category("Build"), ReadOnly(true)] property String^ ItemType { String^ get() { return kind; } }
        [Category("Build"), ReadOnly(true)] property String^ Language { String^ get() { return language; } }

    private:
        String^ fileName; String^ fullPath; String^ relative; bool exists; Int64 size;
        String^ modified; String^ kind; String^ language;
    };

    // ------------------------------------------------------------------ project properties
    public ref class ProjectPropertiesDialog : public Form
    {
    public:
        ProjectPropertiesDialog(GrideProject^ project)
        {
            Ui::SetupDialog(this, String::Format("{0} - Project Properties", project->Name), 560, 480);
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            MinimumSize = System::Drawing::Size(420, 360);
            view = ProjectPropertiesView::FromProject(project);
            // a CCS project takes GRIDE's own changes (2026-12-17): CCS's values and GRIDE's, with Back to CCS
            ccsEdits = nullptr;
            ccsBase = nullptr;
            if (project->TakesCcsEdits)
            {
                try { ccsBase = CcsImporter::BaseOf(project); } catch (Exception^) { ccsBase = nullptr; }
                if (ccsBase != nullptr)
                {
                    ccsEdits = project->IsCcs ? gcnew CcsProjectPropertiesView() : gcnew CcsEditsView();
                    ccsEdits->Fill(project, ccsBase);
                }
            }
            ccsView = project->IsImported && ccsEdits == nullptr ? ImportedProjectPropertiesView::FromProject(project) : nullptr;
            bool editable = !project->IsReadOnly || ccsView != nullptr || ccsEdits != nullptr;     // an imported project's run settings are GRIDE's
            if (project->IsReadOnly) TypeDescriptor::AddAttributes(view, gcnew ReadOnlyAttribute(true));

            grid = gcnew PropertyGrid();
            grid->Dock = DockStyle::Fill;
            grid->ToolbarVisible = false;
            grid->PropertySort = PropertySort::Categorized;
            grid->SelectedObject = ccsEdits != nullptr ? safe_cast<Object^>(ccsEdits) : ccsView != nullptr ? safe_cast<Object^>(ccsView) : safe_cast<Object^>(view);

            // Buttons in a right-to-left flow panel: they always stay visible at the right.
            FlowLayoutPanel^ bottom = gcnew FlowLayoutPanel();
            bottom->Dock = DockStyle::Bottom;
            bottom->Height = 44;
            bottom->FlowDirection = FlowDirection::RightToLeft;
            bottom->Padding = System::Windows::Forms::Padding(8, 8, 8, 8);
            Button^ cancel = gcnew Button();
            cancel->Text = editable ? Str("Cancel") : Str("Close");
            cancel->Size = System::Drawing::Size(80, 26);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Button^ ok = gcnew Button();
            ok->Text = "OK";
            ok->Size = System::Drawing::Size(80, 26);
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            ok->Visible = editable;
            bottom->Controls->Add(cancel);
            bottom->Controls->Add(ok);
            if (ccsEdits != nullptr)
            {
                ToolTip^ tips = gcnew ToolTip();
                Button^ all = gcnew Button();
                all->Text = "All Back to CCS";
                all->Size = System::Drawing::Size(110, 26);
                all->Click += gcnew EventHandler(this, &ProjectPropertiesDialog::OnAllBack);
                tips->SetToolTip(all, "Drop every change GRIDE keeps for this project on OK - files, every configuration's lists and Compiler Options");
                Button^ back = gcnew Button();
                back->Text = "Back to CCS";
                back->Size = System::Drawing::Size(96, 26);
                back->Click += gcnew EventHandler(this, &ProjectPropertiesDialog::OnBack);
                tips->SetToolTip(back, "The selected value as CCS's files give it");
                bottom->Controls->Add(all);
                bottom->Controls->Add(back);
            }

            Controls->Add(grid);
            Controls->Add(bottom);
            AcceptButton = ok;
            CancelButton = cancel;
        }

        property ProjectPropertiesView^ View { ProjectPropertiesView^ get() { return view; } }
        property ImportedProjectPropertiesView^ ImportedView { ImportedProjectPropertiesView^ get() { return ccsView; } }
        // a CCS project's (2026-12-17): the view and what CCS gives, from which the changes are made on OK
        property CcsEditsView^ CcsView { CcsEditsView^ get() { return ccsEdits; } }
        property CcsBase^ CcsValues { CcsBase^ get() { return ccsBase; } }

    private:
        ProjectPropertiesView^ view;
        ImportedProjectPropertiesView^ ccsView;
        CcsEditsView^ ccsEdits;
        CcsBase^ ccsBase;
        PropertyGrid^ grid;

        // the selected value as CCS's files give it (the grid's reset: the view's ResetX)
        void OnBack(Object^ sender, EventArgs^ e)
        {
            GridItem^ item = grid->SelectedGridItem;
            if (item != nullptr && item->PropertyDescriptor != nullptr && item->PropertyDescriptor->CanResetValue(ccsEdits)) grid->ResetSelectedProperty();
            grid->Refresh();
        }
        void OnAllBack(Object^ sender, EventArgs^ e)
        {
            ccsEdits->AllBackToCcs();
            grid->Refresh();
        }
    };
}
