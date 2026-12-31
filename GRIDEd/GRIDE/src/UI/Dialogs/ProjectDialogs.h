// =============================================================================
//  ProjectDialogs.h - project related dialogs
//    NewProjectDialog          File > New > Project
//    NewItemDialog             Project > Add New Item
//    ProjectPropertiesDialog   Project > Properties (per Config|Target)
//    ConfigurationManagerDialog Build > Configuration Manager
//    DependenciesDialog        Project > Project Dependencies (who uses whom, linked or build order only; 1.10.47)
//    PrebuiltLibraryDialog     Project > Add Prebuilt Library, a prebuilt library's Edit (1.10.47)
//    BatchBuildDialog          Build > Batch Build
// =============================================================================
#pragma once
#include "DialogBase.h"
#include "CompilerOptionsEditor.h"
#include "../PropertyObjects.h"
#include "../../Services/ProjectTemplates.h"
#include "../../Services/BuildEngine.h"      // BuildAction (BatchBuildDialog)

namespace Gride { namespace UI {

    using namespace Gride::Core;
    using namespace Gride::Model;
    using namespace Gride::Services;

    // -------------------------------------------------------------------------
    public ref class NewProjectDialog : public ThemedDialog
    {
    public:
        NewProjectDialog(String^ defaultLocation, bool haveWorkspace) : ThemedDialog("New Project", 880, 680)
        {
            Targets = gcnew List<Target>();
            ImportCcs = false;

            // ---- three columns: language | templates | folder layout ----
            TableLayoutPanel^ cols = gcnew TableLayoutPanel();
            cols->Dock = DockStyle::Top;
            cols->Height = 330;
            cols->ColumnCount = 3;
            cols->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 190));
            cols->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));
            cols->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 260));
            cols->Padding = WF::Padding(10, 10, 10, 0);

            languages = gcnew ListBox();
            languages->Dock = DockStyle::Fill;
            languages->IntegralHeight = false;
            languages->ItemHeight = 22;
            languages->Items->AddRange(gcnew array<Object^>{ "C90", "C++11", "Shalimar", "Import CCS 7.4 / 5.5..." });
            languages->SelectedIndexChanged += gcnew EventHandler(this, &NewProjectDialog::OnLanguageChanged);

            templates = gcnew ListBox();
            templates->Dock = DockStyle::Fill;
            templates->IntegralHeight = false;
            templates->SelectedIndexChanged += gcnew EventHandler(this, &NewProjectDialog::OnTemplateChanged);

            description = gcnew Label();
            description->Dock = DockStyle::Bottom;
            description->Height = 44;
            description->Tag = "muted";

            Panel^ mid = gcnew Panel();
            mid->Dock = DockStyle::Fill;
            mid->Controls->Add(templates);
            mid->Controls->Add(description);

            layout = gcnew Label();
            layout->Dock = DockStyle::Fill;
            layout->Font = gcnew SD::Font("Consolas", 9.0f);
            layout->Padding = WF::Padding(8);

            cols->Controls->Add(Captioned("Language", languages), 0, 0);
            cols->Controls->Add(Captioned("Templates", mid), 1, 0);
            cols->Controls->Add(Captioned("Folder layout created", layout), 2, 0);

            // ---- fields ----
            TableLayoutPanel^ grid = MakeGrid(120);
            grid->Padding = WF::Padding(14, 10, 14, 4);
            nameBox = gcnew TextBox();
            nameBox->Text = "Project1";
            nameBox->TextChanged += gcnew EventHandler(this, &NewProjectDialog::OnTemplateChanged);
            AddRow(grid, "Project name", nameBox);
            locationBox = gcnew TextBox();
            locationBox->Text = defaultLocation;
            Button^ browse;
            Panel^ row = BrowseRow(locationBox, browse);
            browse->Click += gcnew EventHandler(this, &NewProjectDialog::OnBrowse);
            AddRow(grid, "Location", row);
            workspaceMode = gcnew ComboBox();
            workspaceMode->DropDownStyle = ComboBoxStyle::DropDownList;
            if (haveWorkspace) workspaceMode->Items->Add("Add to current workspace");
            workspaceMode->Items->Add("Create new workspace");
            workspaceMode->SelectedIndex = 0;
            AddRow(grid, "Workspace", workspaceMode);
            FlowLayoutPanel^ tg = gcnew FlowLayoutPanel();
            tg->Height = 30;
            targetBoxes = gcnew List<CheckBox^>();
            for each (Target t in TargetInfo::All())
            {
                CheckBox^ cb = gcnew CheckBox();
                cb->Text = TargetInfo::Name(t);
                cb->Tag = t;
                cb->AutoSize = true;
                // Windows alone to begin with: a project is the C6747's when it is asked to be - the DSP template ticks
                // it - not by default (a console program had a C6747 configuration and c6747.cmd it never wanted)
                cb->Checked = t == Target::Windows;
                cb->Margin = WF::Padding(0, 4, 18, 0);
                cb->CheckedChanged += gcnew EventHandler(this, &NewProjectDialog::OnTemplateChanged);
                targetBoxes->Add(cb);
                tg->Controls->Add(cb);
            }
            AddRow(grid, "Targets", tg);
            layoutMode = gcnew ComboBox();
            layoutMode->DropDownStyle = ComboBoxStyle::DropDownList;
            layoutMode->Items->Add("Every file in the project folder");
            layoutMode->Items->Add("Sources in src\\, headers in inc\\ (inc is an include folder)");
            layoutMode->SelectedIndex = 0;
            layoutMode->SelectedIndexChanged += gcnew EventHandler(this, &NewProjectDialog::OnTemplateChanged);
            AddRow(grid, "Folder layout", layoutMode);
            headerBox = gcnew CheckBox();
            headerBox->Text = "Create a header file (.h) and include it from the first source";
            headerBox->AutoSize = true;
            headerBox->CheckedChanged += gcnew EventHandler(this, &NewProjectDialog::OnTemplateChanged);
            AddRow(grid, "Header", headerBox);

            Controls->Add(grid);
            Controls->Add(cols);
            AddOkCancel("Create");
            languages->SelectedIndex = 0;
        }

        // ---- results ----
        property String^ ProjectName { String^ get() { return nameBox->Text->Trim(); } }
        property String^ ProjectLocation { String^ get() { return locationBox->Text->Trim(); } }
        property Language Lang;
        property String^ TemplateName;
        property List<Target>^ Targets;
        property bool NewWorkspace { bool get() { return safe_cast<String^>(workspaceMode->SelectedItem)->StartsWith("Create"); } }
        property bool ImportCcs;
        // sources in src\ and headers in inc\, inc an include folder; else every file in the project's folder
        property bool SplitLayout { bool get() { return layoutMode->SelectedIndex == 1; } }
        // <name>.h written and included from the first source
        property bool CreateHeader { bool get() { return headerBox->Enabled && headerBox->Checked; } }

    protected:
        virtual bool OnAccept() override
        {
            if (ImportCcs) return true;
            if (ProjectName->Length == 0 || ProjectName->IndexOfAny(Path::GetInvalidFileNameChars()) >= 0 || ProjectName->Contains(" "))
            {
                MessageBox::Show(this, "Please enter a project name without spaces or special characters.", Text);
                return false;
            }
            if (ProjectLocation->Length == 0) { MessageBox::Show(this, "Please choose a location.", Text); return false; }
            if (File::Exists(Path::Combine(Path::Combine(ProjectLocation, ProjectName), ProjectName + ".pro")))
            {
                MessageBox::Show(this, "A project with this name already exists in that location.", Text);
                return false;
            }
            Targets->Clear();
            for each (CheckBox^ cb in targetBoxes) if (cb->Checked) Targets->Add(safe_cast<Target>(cb->Tag));
            if (Targets->Count == 0) { MessageBox::Show(this, "Select at least one target.", Text); return false; }
            TemplateName = safe_cast<String^>(templates->SelectedItem);
            return true;
        }

    private:
        ListBox^ languages;
        ListBox^ templates;
        Label^ description;
        Label^ layout;
        TextBox^ nameBox;
        TextBox^ locationBox;
        ComboBox^ workspaceMode;
        List<CheckBox^>^ targetBoxes;
        ComboBox^ layoutMode;
        CheckBox^ headerBox;
        String^ shownTemplate;          // the template the targets and the header were last set for

        bool Ticked(Target t)
        {
            for each (CheckBox^ cb in targetBoxes) if (safe_cast<Target>(cb->Tag) == t) return cb->Checked;
            return false;
        }

        void Tick(Target t, bool on)
        {
            for each (CheckBox^ cb in targetBoxes) if (safe_cast<Target>(cb->Tag) == t) cb->Checked = on;
        }

        static Control^ Captioned(String^ caption, Control^ c)
        {
            Panel^ p = gcnew Panel();
            p->Dock = DockStyle::Fill;
            p->Padding = WF::Padding(4);
            Label^ l = gcnew Label();
            l->Text = caption->ToUpperInvariant();
            l->Dock = DockStyle::Top;
            l->Height = 22;
            l->Tag = "muted";
            l->Font = gcnew SD::Font("Segoe UI", 8.0f, FontStyle::Bold);
            c->Dock = DockStyle::Fill;
            p->Controls->Add(c);
            p->Controls->Add(l);
            return p;
        }

        void OnLanguageChanged(Object^ sender, EventArgs^ e)
        {
            int i = languages->SelectedIndex;
            ImportCcs = i == 3;
            templates->Items->Clear();
            if (ImportCcs)
            {
                templates->Items->Add("Open CCS 7.4 / 5.5 project (read-only)");
                okButton->Text = "Choose...";
            }
            else
            {
                Lang = i == 1 ? Language::Cpp11 : (i == 2 ? Language::Shalimar : Language::C90);
                for each (String^ t in ProjectTemplates::For(Lang)) templates->Items->Add(t);
                if (okButton != nullptr) okButton->Text = "Create";
            }
            templates->SelectedIndex = 0;
        }

        void OnTemplateChanged(Object^ sender, EventArgs^ e)
        {
            String^ t = safe_cast<String^>(templates->SelectedItem);
            if (t == nullptr) return;
            if (ImportCcs)
            {
                description->Text = "Reads .project / .cproject / .ccsproject. Files are shown and can be edited; the CCS project files are never changed.";
                layout->Text = "<ccs project>\\\n+-- .project\n+-- .cproject\n+-- .ccsproject\n`-- *.c *.h *.cmd";
                return;
            }
            description->Text = ProjectTemplates::Describe(t);
            if (settingUp) return;

            // A template chosen sets the targets and the header to its own, once; what is ticked after that stays.
            // The DSP template is the C6747's alone; leaving it gives Windows back.
            String^ key = ((int)Lang).ToString() + "|" + t;
            if (key != shownTemplate)
            {
                settingUp = true;
                bool dsp = t == "DSP Application (C6747)";
                bool wasDsp = shownTemplate != nullptr && shownTemplate->EndsWith("(C6747)");
                if (dsp) { Tick(Target::C6747, true); Tick(Target::Windows, false); }
                else if (wasDsp) { Tick(Target::C6747, false); Tick(Target::Windows, true); }
                headerBox->Checked = t == "Static Library";
                settingUp = false;
                shownTemplate = key;
            }
            bool files = t != "Empty Project" && t != "From C Source";
            headerBox->Enabled = files && Lang != Language::Shalimar;

            String^ n = ProjectName;
            if (n->Length == 0) n = "Project";
            String^ ext = ".c";
            if (Lang == Language::Cpp11) ext = ".cpp";
            if (Lang == Language::Shalimar) ext = ".shl";
            String^ first = "main" + ext;
            if (t == "Static Library") first = n->ToLowerInvariant() + ext;
            if (t == "Shalimar Module") first = "module.shl";
            bool split = SplitLayout;
            bool header = CreateHeader;
            bool c6747 = Lang != Language::Shalimar && files && (t == "DSP Application (C6747)" || Ticked(Target::C6747));
            bool inc = split && Lang != Language::Shalimar;

            StringBuilder^ sb = gcnew StringBuilder();
            sb->Append(n + "\\\n");
            sb->Append("+-- " + n + ".pro\n");
            if (split)
            {
                sb->Append("+-- src\\\n");
                if (files) sb->Append("|   `-- " + first + "\n");
                if (inc) sb->Append("+-- inc\\\n");
                if (header) sb->Append("|   `-- " + n->ToLowerInvariant() + ".h\n");
                if (t == "Static Library") sb->Append("+-- lib\\\n");
            }
            else
            {
                if (files) sb->Append("+-- " + first + "\n");
                if (header) sb->Append("+-- " + n->ToLowerInvariant() + ".h\n");
            }
            if (c6747) sb->Append("+-- c6747.cmd\n");
            sb->Append("`-- out\\<cfg>\\<target>\\\n\n");
            if (inc) sb->Append("inc is an include folder:\na source says #include \"name.h\".\n\n");
            sb->Append("Paths inside the .pro are\nrelative to the .pro folder.");
            layout->Text = sb->ToString();
        }

        bool settingUp;                 // the handler's own ticks are not the user's

        void OnBrowse(Object^ sender, EventArgs^ e)
        {
            FolderBrowserDialog^ d = gcnew FolderBrowserDialog();
            d->SelectedPath = locationBox->Text;
            if (d->ShowDialog(this) == WF::DialogResult::OK) locationBox->Text = d->SelectedPath;
        }
    };

    // -------------------------------------------------------------------------
    public ref class NewItemDialog : public ThemedDialog
    {
    public:
        NewItemDialog(GrideProject^ p) : ThemedDialog("Add New Item - " + p->Name, 620, 420)
        {
            project = p;
            list = gcnew ListBox();
            list->Dock = DockStyle::Fill;
            list->IntegralHeight = false;
            list->ItemHeight = 22;
            for each (ItemTemplate^ t in ProjectTemplates::Items()) list->Items->Add(t);
            list->SelectedIndexChanged += gcnew EventHandler(this, &NewItemDialog::OnTemplate);

            TableLayoutPanel^ grid = MakeGrid(90);
            grid->Dock = DockStyle::Bottom;
            nameBox = gcnew TextBox();
            AddRow(grid, "Name", nameBox);
            folderBox = gcnew ComboBox();
            for each (ProjectFolder^ f in p->Folders) folderBox->Items->Add(f->Name);
            AddRow(grid, "Folder", folderBox);

            Panel^ host = gcnew Panel();
            host->Dock = DockStyle::Fill;
            host->Padding = WF::Padding(10);
            host->Controls->Add(list);
            Controls->Add(host);
            Controls->Add(grid);
            host->BringToFront();
            AddOkCancel("Add");
            int first = 0;
            if (p->Lang == Language::Cpp11) first = 2;
            if (p->Lang == Language::Shalimar) first = 4;
            if (first < list->Items->Count) list->SelectedIndex = first;
            else if (list->Items->Count > 0) list->SelectedIndex = 0;
        }

        property String^ FilePath;
        property String^ Folder { String^ get() { return folderBox->Text->Trim(); } }

    protected:
        virtual bool OnAccept() override
        {
            ItemTemplate^ t = safe_cast<ItemTemplate^>(list->SelectedItem);
            if (t == nullptr) { MessageBox::Show(this, "Please select an item template.", Text); return false; }
            String^ name = nameBox->Text->Trim();
            if (name->Length == 0 || name->IndexOfAny(Path::GetInvalidFileNameChars()) >= 0)
            {
                MessageBox::Show(this, "Please enter a valid file name.", Text);
                return false;
            }
            if (!Path::HasExtension(name)) name = name + t->Extension;
            String^ folder = Folder->Length > 0 ? Folder : ProjectTemplates::GroupFor(project, t);
            // where the group's files are: src\ for a project kept in src\ and inc\, the project's folder for one
            // whose files are all beside the .pro
            String^ dir = ProjectTemplates::DirFor(project, folder);
            FilePath = Path::Combine(dir, name);
            if (File::Exists(FilePath) && project->ContainsFile(FilePath))
            {
                MessageBox::Show(this, "This file is already part of the project.", Text);
                return false;
            }
            return true;
        }

    private:
        GrideProject^ project;
        ListBox^ list;
        TextBox^ nameBox;
        ComboBox^ folderBox;

        void OnTemplate(Object^ sender, EventArgs^ e)
        {
            ItemTemplate^ t = safe_cast<ItemTemplate^>(list->SelectedItem);
            if (t == nullptr) return;
            String^ stem = "newfile";
            if (nameBox->Text->Trim()->Length > 0) stem = Path::GetFileNameWithoutExtension(nameBox->Text->Trim());
            nameBox->Text = stem + t->Extension;
            folderBox->Text = ProjectTemplates::GroupFor(project, t);
        }
    };

    // -------------------------------------------------------------------------
    public ref class ProjectPropertiesDialog : public ThemedDialog
    {
    public:
        literal String^ CompilerOptionsTab = "Compiler Options";

        ProjectPropertiesDialog(GrideProject^ p, Workspace^ w, String^ config, Target target)
            : ThemedDialog(p->Name + " Property Pages", 900, 600)
        {
            Build(p, w, config, target, nullptr);
        }

        // startTab opens the dialog on that page of the right-hand side (Project > Compiler Options)
        ProjectPropertiesDialog(GrideProject^ p, Workspace^ w, String^ config, Target target, String^ startTab)
            : ThemedDialog(p->Name + " Property Pages", 900, 600)
        {
            Build(p, w, config, target, startTab);
        }

    private:
        void Build(GrideProject^ p, Workspace^ w, String^ config, Target target, String^ startTab)
        {
            project = p; workspace = w;
            FormBorderStyle = WF::FormBorderStyle::Sizable;
            MinimumSize = SD::Size(700, 450);
            clones = gcnew List<BuildConfiguration^>();
            made = gcnew List<BuildConfiguration^>();
            for each (BuildConfiguration^ c in p->Configurations) clones->Add(c->Clone());
            // the project as it would be written now, to tell at OK whether anything was changed (2026-12-16, the audit's I1)
            before = p->IsReadOnly ? nullptr : JsonWriter::Write(p->ToJson());
            // a .pro's kind and a library's exports (1.10.47): rows of the Configuration page, kept here until OK
            kindEdit = ProjectGraph::TakesReferences(p) ? gcnew ProjectKindEdit(p) : nullptr;

            FlowLayoutPanel^ top = gcnew FlowLayoutPanel();
            top->Dock = DockStyle::Top;
            top->Height = 40;
            top->Padding = WF::Padding(8, 8, 8, 0);
            top->Controls->Add(MakeLabel("Configuration:"));
            configBox = gcnew ComboBox();
            configBox->DropDownStyle = ComboBoxStyle::DropDownList;
            configBox->Items->AddRange(gcnew array<Object^>{ "Debug", "Release" });
            configBox->SelectedItem = config;
            if (configBox->SelectedIndex < 0) configBox->SelectedIndex = 0;
            top->Controls->Add(configBox);
            top->Controls->Add(MakeLabel("   Target:"));
            targetBox = gcnew ComboBox();
            targetBox->DropDownStyle = ComboBoxStyle::DropDownList;
            targetBox->Width = 180;
            for each (Target t in TargetInfo::All()) targetBox->Items->Add(TargetInfo::Name(t));
            targetBox->SelectedItem = TargetInfo::Name(target);
            if (targetBox->SelectedIndex < 0) targetBox->SelectedIndex = 0;
            top->Controls->Add(targetBox);
            configBox->SelectedIndexChanged += gcnew EventHandler(this, &ProjectPropertiesDialog::OnSelectionChanged);
            targetBox->SelectedIndexChanged += gcnew EventHandler(this, &ProjectPropertiesDialog::OnSelectionChanged);

            SplitContainer^ split = gcnew SplitContainer();
            split->Size = SD::Size(900, 500);
            split->Dock = DockStyle::Fill;
            split->SplitterDistance = 230;
            split->FixedPanel = WF::FixedPanel::Panel1;

            targetsList = gcnew CheckedListBox();
            targetsList->Dock = DockStyle::Top;
            targetsList->Height = 100;
            targetsList->CheckOnClick = true;
            for each (Target t in TargetInfo::All())
                targetsList->Items->Add(TargetInfo::Name(t), p->Targets->Contains(t));
            depsList = gcnew CheckedListBox();
            depsList->Dock = DockStyle::Fill;
            depsList->CheckOnClick = true;
            if (w != nullptr)
                for each (GrideProject^ o in w->Projects)
                    if (o != p) depsList->Items->Add(o->Name, p->DependsOn->Contains(o->Name));
            // the compiler the project's C and C++ go to: one compiler to a project, a group's own word for C or C++ gives way to it
            compilerBox = gcnew ComboBox();
            compilerBox->Dock = DockStyle::Top;
            compilerBox->DropDownStyle = ComboBoxStyle::DropDownList;
            compilerBox->Items->AddRange(CompilerChoices());
            compilerBox->SelectedItem = ChoiceOf(p->Toolchain);
            if (compilerBox->SelectedIndex < 0) compilerBox->SelectedIndex = 0;
            // **Struct member alignment** (2026-12-30, as Visual Studio's): the .pro's "structAlignment", c90's and cpp11's
            // -Zp<n>; 8 the default. A CCS or Visual Studio project's is shown, not changed: the shown configuration's
            alignBox = gcnew ComboBox();
            alignBox->Dock = DockStyle::Top;
            alignBox->DropDownStyle = ComboBoxStyle::DropDownList;
            alignBox->Items->AddRange(AlignmentChoices());
            alignBox->SelectedItem = AlignmentChoice(p->StructAlignmentFor(config));
            alignBox->Enabled = !p->IsReadOnly && !p->IsImported && !p->IsCcs3;
            emulateOnly = gcnew CheckBox();
            emulateOnly->Dock = DockStyle::Top;
            emulateOnly->Text = "Emulate only (TMS320C6747): no .out is linked, Run is Emulate on vm6747";
            emulateOnly->Checked = p->EmulateOnly;
            emulateOnly->AutoSize = true;
            // the .pro's build.args: one argument per line, so a path with a space in it stays one argument
            argsBox = gcnew TextBox();
            argsBox->Dock = DockStyle::Top;
            argsBox->Multiline = true;
            argsBox->Height = 48;
            argsBox->ScrollBars = WF::ScrollBars::Vertical;
            argsBox->Text = String::Join("\r\n", p->ProgramArgs);
            // **Libraries to link** (2026-12-17, as Grey's): a .pro's "libraries", which every configuration links, relative
            // to the project; a CCS project's are the shown configuration's, changed here and kept beside the project (.gride\edits.json)
            libsBox = gcnew TextBox();
            libsBox->Dock = DockStyle::Fill;
            libsBrowse = gcnew Button();
            libsBrowse->Text = "Browse...";
            libsBrowse->Dock = DockStyle::Right;
            libsBrowse->Width = 80;
            libsBrowse->Click += gcnew EventHandler(this, &ProjectPropertiesDialog::OnBrowseLibraries);
            Panel^ libsRow = gcnew Panel();
            libsRow->Dock = DockStyle::Top;
            libsRow->Height = 26;
            libsRow->Controls->Add(libsBox);
            libsRow->Controls->Add(libsBrowse);
            libsHeading = Heading("Libraries to link, separated by ';'");
            libsShown = nullptr;
            if (!p->TakesCcsEdits)
            {
                libsBox->Text = String::Join(";", p->Libraries);
                libsBox->Enabled = !p->IsReadOnly;
                libsBrowse->Enabled = !p->IsReadOnly;
            }
            split->Panel1->Padding = WF::Padding(8);
            split->Panel1->Controls->Add(depsList);
            split->Panel1->Controls->Add(Heading("Depends on (built first)"));
            split->Panel1->Controls->Add(libsRow);
            split->Panel1->Controls->Add(libsHeading);
            split->Panel1->Controls->Add(argsBox);
            split->Panel1->Controls->Add(Heading("Program arguments (one per line)"));
            split->Panel1->Controls->Add(emulateOnly);
            split->Panel1->Controls->Add(alignBox);
            split->Panel1->Controls->Add(Heading("Struct member alignment"));
            split->Panel1->Controls->Add(compilerBox);
            split->Panel1->Controls->Add(Heading("Compiler (auto: C to c90, C++ to cpp11)"));
            split->Panel1->Controls->Add(targetsList);
            split->Panel1->Controls->Add(Heading("Targets of this project"));

            grid = gcnew PropertyGrid();
            grid->Dock = DockStyle::Fill;
            grid->ToolbarVisible = false;
            grid->PropertySort = WF::PropertySort::Categorized;
            // the kind changed: a library's exports row shown, or no longer
            grid->PropertyValueChanged += gcnew PropertyValueChangedEventHandler(this, &ProjectPropertiesDialog::OnGridValueChanged);
            // the configuration's values, and the Compiler Options of the project (read-only for a CCS project, as in White)
            pages = gcnew TabControl();
            pages->Dock = DockStyle::Fill;
            TabPage^ cfgPage = gcnew TabPage("Configuration");
            cfgPage->Controls->Add(grid);
            TabPage^ optPage = gcnew TabPage(CompilerOptionsTab);
            optionsEditor = p->TakesCcsEdits ? gcnew CompilerOptionsEditor(p->Options, config, target, p->CcsBase->Options)
                                             : gcnew CompilerOptionsEditor(p->Options, config, target, p->IsReadOnly);
            optPage->Controls->Add(optionsEditor);
            pages->TabPages->Add(cfgPage);
            pages->TabPages->Add(optPage);
            if (startTab != nullptr && startTab == CompilerOptionsTab) pages->SelectedTab = optPage;
            split->Panel2->Padding = WF::Padding(4, 8, 8, 8);
            split->Panel2->Controls->Add(pages);

            Controls->Add(split);
            Controls->Add(top);
            split->BringToFront();
            // a CCS project's values back to what its files say: the shown configuration's, or every change made in GRIDE
            if (p->TakesCcsEdits)
            {
                Button^ back = gcnew Button();
                back->Text = "Back to CCS"; back->AutoSize = true; back->Margin = WF::Padding(24, 2, 0, 0);
                back->Click += gcnew EventHandler(this, &ProjectPropertiesDialog::OnBackToCcs);
                top->Controls->Add(back);
                Button^ allBack = gcnew Button();
                allBack->Text = "All Back to CCS"; allBack->AutoSize = true; allBack->Margin = WF::Padding(6, 2, 0, 0);
                allBack->Click += gcnew EventHandler(this, &ProjectPropertiesDialog::OnAllBackToCcs);
                top->Controls->Add(allBack);
            }
            AddOkCancel("OK");
            // a project read from Visual Studio's or CCS's files: only what GRIDE keeps for it in the workspace
            // can be changed here - its files are never written
            if (p->IsReadOnly) Text = Text + "  " + ReadOnlyNote(p);
            allBackToCcs = false;
            ShowCurrent();
        }

    public:
        // the title's note for a read-only project, in the words of its kind
        static String^ ReadOnlyNote(GrideProject^ p)
        {
            if (p->IsVs) return "(read-only Visual Studio project: the compiler and the arguments can be changed - kept in the workspace)";
            if (p->IsCcs || p->IsCcs3) return "(CCS project: its files are never written - what is changed here is kept beside the project (.gride\\edits.json); bold is changed from CCS)";
            return "(read-only project: the compiler and the arguments can be changed - kept in the workspace)";
        }

    protected:
        virtual bool OnAccept() override
        {
            // **A CCS project** (2026-12-17): its include folders, defines, libraries and Compiler Options as changed here,
            // into the project in GRIDE; the main window keeps what differs from the CCS files in the workspace
            if (project->TakesCcsEdits)
            {
                KeepLibrariesShown();
                if (allBackToCcs) CcsEdits::Apply(project, nullptr);       // the files and their exclusions too
                for each (BuildConfiguration^ c in clones)
                {
                    if (made->Contains(c)) continue;
                    for each (BuildConfiguration^ own in project->Configurations)
                        if (String::Compare(own->Key, c->Key, true) == 0)
                        {
                            own->Defines = gcnew List<String^>(c->Defines);
                            own->IncludeDirs = gcnew List<String^>(c->IncludeDirs);
                            own->Libs = gcnew List<String^>(c->Libs);
                        }
                }
                optionsEditor->Commit();
            }
            if (!project->IsReadOnly)
            {
                // the project's libraries, written only where the list is not what it was (I1)
                List<String^>^ libs = SplitList(libsBox->Text);
                bool sameLibs = libs->Count == project->Libraries->Count;
                for (int i = 0; sameLibs && i < libs->Count; i++) sameLibs = String::Equals(libs[i], project->Libraries[i]);
                if (!sameLibs) { project->Libraries->Clear(); project->Libraries->AddRange(libs); }
                // The configurations the project stores, and of the ones made here for showing those that no longer hold
                // the defaults of their Config|Target: an edit is kept however the grid was given it - no event is asked
                // for - and an entry of defaults alone, which says nothing and hid Grey's configuration from the build, is
                // never added (I1). A stored one stays as it is, so OK with nothing changed leaves the project as it was
                // whatever its entries hold; and what is typed is kept as typed, "c6747.cmd" and "rts6x.lib" too (the
                // approval review of WP1.3, F2 and F4).
                project->Configurations->Clear();
                for each (BuildConfiguration^ c in clones)
                    if (!made->Contains(c) || !c->IsDefault) project->Configurations->Add(c);
                // the targets in the project's own order while the same are ticked: the first is its "arch"
                List<Target>^ ticked = gcnew List<Target>();
                for (int i = 0; i < targetsList->Items->Count; i++)
                    if (targetsList->GetItemChecked(i))
                        ticked->Add(TargetInfo::Parse(safe_cast<String^>(targetsList->Items[i])));
                bool sameTargets = ticked->Count == project->Targets->Count;
                for each (Target t in ticked) if (!project->Targets->Contains(t)) sameTargets = false;
                if (!sameTargets) { project->Targets->Clear(); project->Targets->AddRange(ticked); }
                List<String^>^ deps = gcnew List<String^>();
                for each (Object^ o in depsList->CheckedItems) deps->Add(safe_cast<String^>(o));
                bool sameDeps = deps->Count == project->DependsOn->Count;
                for each (String^ d in deps) if (!project->DependsOn->Contains(d)) sameDeps = false;
                if (!sameDeps) { project->DependsOn->Clear(); project->DependsOn->AddRange(deps); }
                if (kindEdit != nullptr) kindEdit->Apply(project);
                optionsEditor->Commit();
                // the alignment, set only where another was chosen (a value the .pro has that Black cannot read stays then)
                int aligned = AlignmentOf(safe_cast<String^>(alignBox->SelectedItem));
                if (alignBox->Enabled && aligned != project->StructAlignment) project->StructAlignment = aligned;
            }
            // the compiler words, the arguments and emulateOnly: a .pro's own, an imported project's kept in
            // the workspace's entry (Workspace.h), never in Visual Studio's or CCS's files
            // a word already meaning the chosen compiler is kept as written ("cl" stays "cl", the .pro's own word being "msvc")
            String^ chosen = WordOf(safe_cast<String^>(compilerBox->SelectedItem));
            if (ToolchainRules::FromWord(project->Toolchain) != ToolchainRules::FromWord(chosen)) project->Toolchain = chosen;
            project->EmulateOnly = emulateOnly->Checked;
            project->ProgramArgs->Clear();
            for each (String^ a in argsBox->Text->Split(gcnew array<wchar_t>{ L'\r', L'\n' }, StringSplitOptions::RemoveEmptyEntries))
                if (a->Trim()->Length > 0) project->ProgramArgs->Add(a->Trim());
            if (project->IsImported || project->IsCcs3)
            {
                project->IsDirty = false;
                if (workspace != nullptr) workspace->IsDirty = true;
            }
            // **OK with nothing changed writes nothing** (2026-12-16, the audit's I1, I2 and I18): the file is written
            // only when the project as it would be written differs from what it was when the dialog opened
            else if (before == nullptr || !String::Equals(before, JsonWriter::Write(project->ToJson())))
            {
                project->IsDirty = true;
                project->Save();
            }
            return true;
        }

    private:
        GrideProject^ project;
        Workspace^ workspace;
        List<BuildConfiguration^>^ clones;
        List<BuildConfiguration^>^ made;   // those of `clones` made here to show a configuration the project does not store
        String^ before;                    // the project as it would have been written when the dialog opened
        ComboBox^ configBox;
        ComboBox^ targetBox;
        ComboBox^ compilerBox;
        ComboBox^ alignBox;
        CheckBox^ emulateOnly;
        TextBox^ argsBox;
        CheckedListBox^ targetsList;
        CheckedListBox^ depsList;
        ProjectKindEdit^ kindEdit;         // a .pro's: its kind and a library's exports, as the grid has them
        PropertyGrid^ grid;
        TabControl^ pages;
        CompilerOptionsEditor^ optionsEditor;
        TextBox^ libsBox;
        Button^ libsBrowse;
        Label^ libsHeading;
        BuildConfiguration^ libsShown;     // a CCS project's: the configuration whose libraries libsBox shows
        bool allBackToCcs;

    public:
        // the compilers as the dialog names them (the definitions' names), and the words behind them - the toolbar's
        // Compiler box names them so too (1.10.47)
        static String^ ChoiceFor(CompilerKind t)
        {
            if (t == CompilerKind::Auto) return "auto (by language)";
            String^ name = ToolchainRules::Name(t);
            return t == CompilerKind::Cl || t == CompilerKind::HostCxx ? name + " (the machine's own)" : name;
        }
        static array<Object^>^ CompilerChoices()
        {
            List<Object^>^ r = gcnew List<Object^>();
            r->Add(ChoiceFor(CompilerKind::Auto));
            for each (CompilerKind t in ToolchainRules::Compilers()) r->Add(ChoiceFor(t));
            return r->ToArray();
        }
        static String^ ChoiceOf(String^ word)
        {
            CompilerKind t = ToolchainRules::FromWord(word);
            if (t == CompilerKind::HostCxx) t = CompilerKind::Cl;
            return ChoiceFor(t);
        }
        static String^ WordOf(String^ choice)
        {
            if (choice == nullptr) return "auto";
            for each (CompilerKind t in ToolchainRules::Compilers())
                if (choice == ChoiceFor(t)) return ToolchainRules::Word(t);
            return "auto";
        }
        // the struct member alignments as the row names them: "1 byte" ... "8 bytes (default)", "16 bytes"
        static String^ AlignmentChoice(int n)
        {
            if (!GrideProject::IsStructAlignment(n)) n = GrideProject::DefaultStructAlignment;
            if (n == 1) return "1 byte";
            if (n == GrideProject::DefaultStructAlignment) return n.ToString() + " bytes (default)";
            return n.ToString() + " bytes";
        }
        static array<Object^>^ AlignmentChoices()
        {
            List<Object^>^ r = gcnew List<Object^>();
            for each (int n in gcnew array<int>{ 1, 2, 4, 8, 16 }) r->Add(AlignmentChoice(n));
            return r->ToArray();
        }
        static int AlignmentOf(String^ choice)
        {
            for each (int n in gcnew array<int>{ 1, 2, 4, 8, 16 }) if (choice == AlignmentChoice(n)) return n;
            return GrideProject::DefaultStructAlignment;
        }

    private:
        static Label^ MakeLabel(String^ s)
        {
            Label^ l = gcnew Label();
            l->Text = s; l->AutoSize = true; l->Margin = WF::Padding(0, 6, 4, 0);
            return l;
        }

        void ShowCurrent()
        {
            String^ cfg = safe_cast<String^>(configBox->SelectedItem);
            Target t = TargetInfo::Parse(safe_cast<String^>(targetBox->SelectedItem));
            String^ key = ConfigName::Make(cfg, t);
            BuildConfiguration^ found = nullptr;
            for each (BuildConfiguration^ c in clones) if (String::Compare(c->Key, key, true) == 0) found = c;
            // **the defaults in an object of the dialog's own** (I1): OK keeps it only where a value of it was edited -
            // by whatever way the grid sets it - since one still holding the defaults of its Config|Target is dropped
            // there. Showing a configuration added it to the project, and OK wrote it whether or not anything changed.
            if (found == nullptr) { found = gcnew BuildConfiguration(cfg, t); clones->Add(found); made->Add(found); }
            BuildConfiguration^ fromCcs = project->TakesCcsEdits && !made->Contains(found) ? CcsEdits::ConfigOf(project->CcsBase, found->Config) : nullptr;
            if (fromCcs != nullptr) grid->SelectedObject = gcnew CcsConfigurationView(project, found, fromCcs);
            else if (kindEdit == nullptr) grid->SelectedObject = gcnew ConfigurationView(found);
            else if (kindEdit->Kind == ProjectKindChoice::Library) grid->SelectedObject = gcnew LibraryConfigurationView(found, kindEdit);
            else grid->SelectedObject = gcnew KindConfigurationView(found, kindEdit);
            if (project->TakesCcsEdits)
            {
                KeepLibrariesShown();
                libsShown = fromCcs != nullptr ? found : nullptr;
                ShowLibraries();
            }
            if (optionsEditor != nullptr) optionsEditor->SetTarget(t);
            // a Visual Studio project's alignment is its configuration's
            if (alignBox != nullptr && !alignBox->Enabled) alignBox->SelectedItem = AlignmentChoice(project->StructAlignmentFor(cfg));
        }

        void OnSelectionChanged(Object^ sender, EventArgs^ e) { ShowCurrent(); }
        void OnGridValueChanged(Object^ sender, PropertyValueChangedEventArgs^ e)
        {
            if (e->ChangedItem != nullptr && e->ChangedItem->Label == "Project kind") ShowCurrent();
        }

        static List<String^>^ SplitList(String^ text)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ s in (text == nullptr ? String::Empty : text)->Split(L';')) if (s->Trim()->Length > 0) r->Add(s->Trim());
            return r;
        }

        // a CCS project's Libraries to link: what the box says, into the configuration it shows, where it was changed
        void KeepLibrariesShown()
        {
            if (libsShown == nullptr) return;
            if (!String::Equals(libsBox->Text->Trim(), String::Join(";", libsShown->Libs))) libsShown->Libs = SplitList(libsBox->Text);
        }

        void ShowLibraries()
        {
            libsBox->Enabled = libsShown != nullptr;
            libsBrowse->Enabled = libsShown != nullptr;
            libsBox->Text = libsShown == nullptr ? String::Empty : String::Join(";", libsShown->Libs);
            bool changed = libsShown != nullptr && CcsEdits::Difference(project, CcsEdits::ConfigOf(project->CcsBase, libsShown->Config)->Libs, libsShown->Libs, true) != nullptr;
            libsHeading->Text = libsShown == nullptr ? "Libraries to link" : "Libraries to link (" + libsShown->Config + "), separated by ';' - " + (changed ? "changed in GRIDE" : "from CCS");
        }

        // Browse: libraries and objects, inside the project folder written relative to it
        void OnBrowseLibraries(Object^ sender, EventArgs^ e)
        {
            OpenFileDialog^ dlg = gcnew OpenFileDialog();
            dlg->Title = "Libraries to link - " + project->Name;
            dlg->Multiselect = true;
            dlg->InitialDirectory = project->ProjectDir;
            dlg->Filter = "Libraries and objects (*.lib;*.a;*.obj)|*.lib;*.a;*.obj|All files (*.*)|*.*";
            if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
            List<String^>^ libs = SplitList(libsBox->Text);
            for each (String^ f in dlg->FileNames)
            {
                String^ entry = project->ToRelative(f)->Replace(L'\\', L'/');
                bool there = false;
                for each (String^ l in libs) if (PathUtil::SamePath(project->ToAbsolute(l), f)) there = true;
                if (!there) libs->Add(entry);
            }
            libsBox->Text = String::Join(";", libs);
        }

        void OnBackToCcs(Object^ sender, EventArgs^ e)
        {
            CcsConfigurationView^ v = dynamic_cast<CcsConfigurationView^>(grid->SelectedObject);
            if (v != nullptr) v->BackToCcs();
            optionsEditor->BackToCcs(safe_cast<String^>(configBox->SelectedItem));
            grid->Refresh();
            ShowLibraries();
        }

        void OnAllBackToCcs(Object^ sender, EventArgs^ e)
        {
            if (MessageBox::Show(this, "Take every change made in GRIDE to " + project->Name + " back to what the CCS project says - its include folders, "
                                 "defines, libraries, Compiler Options, the files added or taken out and the files left out of a configuration?\n\n"
                                 "This is done at OK.", "All Back to CCS", MessageBoxButtons::OKCancel, MessageBoxIcon::Question) != WF::DialogResult::OK) return;
            allBackToCcs = true;
            for each (BuildConfiguration^ c in clones)
            {
                BuildConfiguration^ fromCcs = made->Contains(c) ? nullptr : CcsEdits::ConfigOf(project->CcsBase, c->Config);
                if (fromCcs != nullptr) (gcnew CcsConfigurationView(project, c, fromCcs))->BackToCcs();
            }
            for each (String^ c in CompilerOptionStore::Configurations()) optionsEditor->BackToCcs(c);
            grid->Refresh();
            ShowLibraries();
        }
    };

    // -------------------------------------------------------------------------
    public ref class ConfigurationManagerDialog : public ThemedDialog
    {
    public:
        ConfigurationManagerDialog(Workspace^ w) : ThemedDialog("Configuration Manager", 560, 420)
        {
            workspace = w;
            TableLayoutPanel^ grid = MakeGrid(170);
            configBox = gcnew ComboBox();
            configBox->DropDownStyle = ComboBoxStyle::DropDownList;
            configBox->Items->AddRange(gcnew array<Object^>{ "Debug", "Release" });
            configBox->SelectedItem = w->ActiveConfig;
            if (configBox->SelectedIndex < 0) configBox->SelectedIndex = 0;
            AddRow(grid, "Active configuration", configBox);
            targetBox = gcnew ComboBox();
            targetBox->DropDownStyle = ComboBoxStyle::DropDownList;
            for each (Target t in TargetInfo::All()) targetBox->Items->Add(TargetInfo::Name(t));
            targetBox->SelectedItem = TargetInfo::Name(w->ActiveTarget);
            if (targetBox->SelectedIndex < 0) targetBox->SelectedIndex = 0;
            targetBox->SelectedIndexChanged += gcnew EventHandler(this, &ConfigurationManagerDialog::OnTargetChanged);
            AddRow(grid, "Active target", targetBox);

            projects = gcnew CheckedListBox();
            projects->Dock = DockStyle::Fill;
            projects->CheckOnClick = true;
            Panel^ host = gcnew Panel();
            host->Dock = DockStyle::Fill;
            host->Padding = WF::Padding(10);
            host->Controls->Add(projects);
            host->Controls->Add(Heading("Projects built for the selected target"));
            Controls->Add(host);
            Controls->Add(grid);
            host->BringToFront();
            AddOkCancel("OK");
            changes = gcnew Dictionary<String^, bool>();
            FillProjects();
        }

    protected:
        virtual bool OnAccept() override
        {
            StoreChecks();
            workspace->ActiveConfig = safe_cast<String^>(configBox->SelectedItem);
            workspace->ActiveTarget = TargetInfo::Parse(safe_cast<String^>(targetBox->SelectedItem));
            for each (KeyValuePair<String^, bool> kv in changes)
            {
                array<String^>^ parts = kv.Key->Split(L'|');
                GrideProject^ p = workspace->FindProject(parts[0]);
                if (p == nullptr || p->IsReadOnly) continue;
                Target t = TargetInfo::Parse(parts[1]);
                if (kv.Value && !p->Targets->Contains(t)) p->Targets->Add(t);
                if (!kv.Value) p->Targets->Remove(t);
                p->IsDirty = true;
            }
            workspace->SaveProjects();
            workspace->IsDirty = true;
            return true;
        }

    private:
        Workspace^ workspace;
        ComboBox^ configBox;
        ComboBox^ targetBox;
        CheckedListBox^ projects;
        Dictionary<String^, bool>^ changes;
        String^ shownTarget;

        void FillProjects()
        {
            shownTarget = safe_cast<String^>(targetBox->SelectedItem);
            Target t = TargetInfo::Parse(shownTarget);
            projects->Items->Clear();
            for each (GrideProject^ p in workspace->Projects)
            {
                bool on;
                if (!changes->TryGetValue(p->Name + "|" + shownTarget, on)) on = p->Targets->Contains(t);
                projects->Items->Add(p->Name, on);
            }
        }

        void StoreChecks()
        {
            if (shownTarget == nullptr) return;
            for (int i = 0; i < projects->Items->Count; i++)
                changes[safe_cast<String^>(projects->Items[i]) + "|" + shownTarget] = projects->GetItemChecked(i);
        }

        void OnTargetChanged(Object^ sender, EventArgs^ e) { StoreChecks(); FillProjects(); }
    };

    // -------------------------------------------------------------------------
    public ref class DependenciesDialog : public ThemedDialog
    {
    public:
        // **Project Dependencies** (Setup 1.10.47, the workspace design's 4.9): the project in the box at the top; a row
        // for each other project with a checkbox and three columns - Project, Kind (program / library), Use (linked /
        // build order only); a library ticked is linked, a program ticked is build order only; "Build order only (do
        // not link)" changes the selected row. No ring can be made: a tick that would make one is undone at once and
        // the line under the list says why. The last line says what the build of the project in the box does. OK writes
        // "references" into every .pro that changed and "dependsOn" for a project Black does not write, in memory.
        DependenciesDialog(Workspace^ w, GrideProject^ selected) : ThemedDialog("Project Dependencies", 560, 470)
        {
            workspace = w;
            graph = w->Graph();
            config = w->ActiveConfig;
            TableLayoutPanel^ grid = MakeGrid(80);
            projectBox = gcnew ComboBox();
            projectBox->DropDownStyle = ComboBoxStyle::DropDownList;
            for each (GrideProject^ p in w->Projects) projectBox->Items->Add(p->Name);
            AddRow(grid, "Project", projectBox);
            list = gcnew ListView();
            list->Dock = DockStyle::Fill;
            list->View = WF::View::Details;
            list->CheckBoxes = true;
            list->FullRowSelect = true;
            list->HideSelection = false;
            list->MultiSelect = false;
            list->Columns->Add("Project", 220);
            list->Columns->Add("Kind", 110);
            list->Columns->Add("Use", 150);
            list->ItemCheck += gcnew ItemCheckEventHandler(this, &DependenciesDialog::OnItemCheck);
            list->ItemChecked += gcnew ItemCheckedEventHandler(this, &DependenciesDialog::OnItemChecked);
            list->SelectedIndexChanged += gcnew EventHandler(this, &DependenciesDialog::OnRowSelected);
            orderOnly = gcnew CheckBox();
            orderOnly->Text = "Build order only (do not link)";
            orderOnly->AutoSize = true;
            orderOnly->Dock = DockStyle::Bottom;
            orderOnly->Padding = WF::Padding(0, 6, 0, 0);
            orderOnly->CheckedChanged += gcnew EventHandler(this, &DependenciesDialog::OnOrderOnly);
            why = gcnew Label();
            why->AutoSize = false;
            why->Height = 36;
            why->Dock = DockStyle::Bottom;
            why->TextAlign = ContentAlignment::MiddleLeft;
            why->Tag = "muted";
            orderLine = gcnew Label();
            orderLine->AutoSize = false;
            orderLine->Height = 24;
            orderLine->Dock = DockStyle::Bottom;
            orderLine->TextAlign = ContentAlignment::MiddleLeft;
            Panel^ host = gcnew Panel();
            host->Dock = DockStyle::Fill;
            host->Padding = WF::Padding(10);
            host->Controls->Add(list);
            host->Controls->Add(orderOnly);
            host->Controls->Add(why);
            host->Controls->Add(orderLine);
            host->Controls->Add(Heading("Uses (built first):"));
            Controls->Add(host);
            Controls->Add(grid);
            host->BringToFront();
            AddOkCancel("OK");
            projectBox->SelectedIndexChanged += gcnew EventHandler(this, &DependenciesDialog::OnProjectChanged);
            if (selected != nullptr) projectBox->SelectedItem = selected->Name;
            if (projectBox->SelectedIndex < 0 && projectBox->Items->Count > 0) projectBox->SelectedIndex = 0;
        }

        // the projects whose uses OK changed (written, or to be written with the workspace)
        property List<GrideProject^>^ Changed;

        // ---- what the rows do, for a harness that never shows the dialog -------------------------------------------
        property GrideProject^ Current { GrideProject^ get() { return projectBox->SelectedIndex < 0 ? nullptr : workspace->Projects[projectBox->SelectedIndex]; } }
        property String^ WhyText { String^ get() { return why->Text; } }
        property String^ OrderText { String^ get() { return orderLine->Text; } }
        property ListView^ Rows { ListView^ get() { return list; } }
        property CheckBox^ OrderOnlyBox { CheckBox^ get() { return orderOnly; } }
        void SelectProject(String^ name) { projectBox->SelectedItem = name; }
        // ticks or unticks the row of a project, as a click would; false where the tick was refused
        bool Tick(String^ name, bool on)
        {
            ListViewItem^ it = Row(name);
            if (it == nullptr) return false;
            if (on)
            {
                String^ ring = graph->WouldCycle(Current, RowProject(it));
                if (ring != nullptr) { why->Text = ring; return false; }
            }
            filling = true;
            it->Checked = on;
            filling = false;
            RowChanged(it);
            return true;
        }
        // the row selected and the box under the list set, as a click would
        void SetOrderOnly(String^ name, bool on)
        {
            ListViewItem^ it = Row(name);
            if (it == nullptr) return;
            filling = true;
            it->Selected = true;
            filling = false;
            ShowBox(it);
            orderOnly->Checked = on;
        }
        ListViewItem^ Row(String^ name)
        {
            for each (ListViewItem^ it in list->Items) if (it->Text == name) return it;
            return nullptr;
        }
        bool Accept() { if (!OnAccept()) return false; DialogResult = WF::DialogResult::OK; return true; }

    protected:
        virtual bool OnAccept() override
        {
            Changed = graph->Apply();
            // only the projects whose uses were changed here are written; every other .pro stays as it is
            for each (GrideProject^ p in Changed) if (p->IsDirty && !p->IsReadOnly) p->Save();
            // a project Black does not write keeps its order in the workspace's entry
            for each (GrideProject^ p in Changed) if (p->IsImported || p->IsReadOnly) workspace->IsDirty = true;
            return true;
        }

    private:
        Workspace^ workspace;
        ProjectGraph^ graph;
        String^ config;
        ComboBox^ projectBox;
        ListView^ list;
        CheckBox^ orderOnly;
        Label^ why;
        Label^ orderLine;
        bool filling;

        GrideProject^ RowProject(ListViewItem^ it) { return safe_cast<GrideProject^>(it->Tag); }

        void OnProjectChanged(Object^ sender, EventArgs^ e)
        {
            filling = true;
            list->Items->Clear();
            GrideProject^ cur = Current;
            for each (GrideProject^ p in workspace->Projects)
            {
                if (p == cur) continue;
                ListViewItem^ it = gcnew ListViewItem(p->Name);
                it->Tag = p;
                it->SubItems->Add(ProjectGraph::KindWord(p, config));
                it->SubItems->Add(String::Empty);
                it->Checked = graph->Use(cur, p) != nullptr;
                list->Items->Add(it);
                ShowUse(it);
            }
            filling = false;
            why->Text = String::Empty;
            ShowOrder();
            ShowBox(nullptr);
        }

        // Use: linked / build order only, for a ticked row
        void ShowUse(ListViewItem^ it)
        {
            ProjectUse^ u = graph->Use(Current, RowProject(it));
            String^ word = u == nullptr ? String::Empty : ProjectGraph::UseWord(u, config) == "library" ? "linked" : "build order only";
            it->SubItems[2]->Text = word;
        }

        void ShowOrder()
        {
            GrideProject^ cur = Current;
            orderLine->Text = cur == nullptr ? String::Empty : "Build order: " + ProjectGraph::Names(graph->Order(cur), ", ");
        }

        // a ring is refused before the tick is made: the tick is undone and the line says why
        void OnItemCheck(Object^ sender, ItemCheckEventArgs^ e)
        {
            if (filling || e->NewValue != CheckState::Checked) return;
            String^ ring = graph->WouldCycle(Current, RowProject(list->Items[e->Index]));
            if (ring == nullptr) return;
            e->NewValue = e->CurrentValue;
            why->Text = ring;
        }

        void OnItemChecked(Object^ sender, ItemCheckedEventArgs^ e) { if (!filling) RowChanged(e->Item); }

        void RowChanged(ListViewItem^ item)
        {
            GrideProject^ cur = Current, ^other = RowProject(item);
            bool on = item->Checked;
            if (on && graph->Use(cur, other) == nullptr)
            {
                graph->Set(cur, other, true, ProjectGraph::IsLibrary(other, config));
                why->Text = String::Empty;
            }
            else if (!on) { graph->Set(cur, other, false, false); why->Text = String::Empty; }
            ShowUse(item);
            ShowOrder();
            if (item->Selected) ShowBox(item);
        }

        // the box speaks for the selected row: a ticked library a .pro references by path may be linked or not
        void OnRowSelected(Object^ sender, EventArgs^ e)
        {
            if (filling) return;
            ShowBox(list->SelectedItems->Count > 0 ? list->SelectedItems[0] : nullptr);
        }

        void ShowBox(ListViewItem^ it)
        {
            filling = true;
            ProjectUse^ u = it == nullptr ? nullptr : graph->Use(Current, RowProject(it));
            orderOnly->Enabled = u != nullptr && !u->ByName && ProjectGraph::IsLibrary(u->Project, config);
            orderOnly->Checked = u != nullptr && ProjectGraph::UseWord(u, config) != "library";
            filling = false;
        }

        void OnOrderOnly(Object^ sender, EventArgs^ e)
        {
            if (filling) return;
            ListViewItem^ it = nullptr;
            for each (ListViewItem^ x in list->Items) if (x->Selected) { it = x; break; }
            if (it == nullptr || !it->Checked) return;
            graph->Set(Current, RowProject(it), true, !orderOnly->Checked);
            ShowUse(it);
        }
    };

    // -------------------------------------------------------------------------
    // **Add / Edit Prebuilt Library** (Setup 1.10.47, the workspace design's 4.6 and 4.9): a library already compiled,
    // one file or a set, with its header folders - Name; Header folders (Add Folder / Remove); four rows of files, each
    // with Browse - Windows Debug, Windows Release, C6747 Debug, C6747 Release, ';' between files; where only one of
    // Debug and Release is filled the files serve both. A path under the project's or the workspace's folder is written
    // relative to the .pro; under GRIDE's lib folder as $(GrideLib)/...; under a folder the user's "paths" name as
    // $(NAME)/...; else as it is. A file that is not there, or is of the other target's kind, is said under the rows.
    public ref class PrebuiltLibraryDialog : public ThemedDialog
    {
    public:
        // `editing` null: a new library. `folders`: the names a path may be written with ("GrideLib", a "paths" name) and
        // the folder each stands for; `names` fills a written path in to look for the file
        PrebuiltLibraryDialog(GrideProject^ p, PrebuiltLibrary^ editing, String^ workspaceDir, Dictionary<String^, String^>^ folders, NamedPaths^ names)
            : ThemedDialog(editing == nullptr ? "Add Prebuilt Library" : "Edit Prebuilt Library", 640, 520)
        {
            project = p;
            original = editing;
            this->workspaceDir = workspaceDir;
            this->folders = folders != nullptr ? folders : gcnew Dictionary<String^, String^>(StringComparer::OrdinalIgnoreCase);
            this->names = names;
            TableLayoutPanel^ grid = MakeGrid(130);
            nameBox = gcnew TextBox();
            AddRow(grid, "Name", nameBox);
            includeList = gcnew ListBox();
            includeList->Height = 84;
            includeList->IntegralHeight = false;
            Panel^ includeRow = gcnew Panel();
            includeRow->Height = 88;
            FlowLayoutPanel^ includeButtons = gcnew FlowLayoutPanel();
            includeButtons->Dock = DockStyle::Right;
            includeButtons->FlowDirection = FlowDirection::TopDown;
            includeButtons->Width = 110;
            addFolder = gcnew Button();
            addFolder->Text = "Add Folder...";
            addFolder->Width = 104;
            addFolder->Click += gcnew EventHandler(this, &PrebuiltLibraryDialog::OnAddFolder);
            removeFolder = gcnew Button();
            removeFolder->Text = "Remove";
            removeFolder->Width = 104;
            removeFolder->Click += gcnew EventHandler(this, &PrebuiltLibraryDialog::OnRemoveFolder);
            includeButtons->Controls->Add(addFolder);
            includeButtons->Controls->Add(removeFolder);
            includeList->Dock = DockStyle::Fill;
            includeRow->Controls->Add(includeList);
            includeRow->Controls->Add(includeButtons);
            AddRow(grid, "Header folders", includeRow);
            rows = gcnew array<TextBox^>(4);
            browse = gcnew array<Button^>(4);
            for (int i = 0; i < 4; i++)
            {
                rows[i] = gcnew TextBox();
                Button^ b;
                Panel^ row = BrowseRow(rows[i], b);
                b->Text = "Browse...";
                b->Width = 80;
                b->Tag = i;
                b->Click += gcnew EventHandler(this, &PrebuiltLibraryDialog::OnBrowse);
                browse[i] = b;
                rows[i]->TextChanged += gcnew EventHandler(this, &PrebuiltLibraryDialog::OnFilesChanged);
                AddRow(grid, RowName(i), row);
            }
            notes = gcnew Label();
            notes->AutoSize = false;
            notes->Dock = DockStyle::Fill;
            notes->Padding = WF::Padding(10, 4, 10, 4);
            Label^ hint = gcnew Label();
            hint->AutoSize = false;
            hint->Height = 40;
            hint->Dock = DockStyle::Top;
            hint->Padding = WF::Padding(10, 4, 10, 0);
            hint->Text = "Several files in a row: ';' between them. Where only one of Debug and Release is filled, its files serve both.";
            hint->Tag = "muted";
            Controls->Add(notes);
            Controls->Add(hint);
            Controls->Add(grid);
            notes->BringToFront();
            AddOkCancel("OK");
            if (editing != nullptr)
            {
                nameBox->Text = editing->Name;
                for each (String^ f in editing->Includes) includeList->Items->Add(f);
                for (int i = 0; i < 4; i++)
                {
                    List<String^>^ files = editing->FilesFor(RowTarget(i), RowConfig(i));
                    if (files != nullptr) rows[i]->Text = String::Join("; ", files);
                }
                // one list for both: shown in Debug's row alone, as it was written
                for (int t = 0; t < 4; t += 2)
                    if (rows[t]->Text == rows[t + 1]->Text) rows[t + 1]->Text = String::Empty;
            }
            ShowNotes();
        }

        // the library as OK left it
        property PrebuiltLibrary^ Result;

        // ---- what the controls hold, for a harness that never shows the dialog ---------------------------------------
        property TextBox^ NameBox { TextBox^ get() { return nameBox; } }
        property ListBox^ IncludeList { ListBox^ get() { return includeList; } }
        property array<TextBox^>^ FileRows { array<TextBox^>^ get() { return rows; } }
        property String^ NotesText { String^ get() { return notes->Text; } }
        static String^ RowName(int i)
        {
            array<String^>^ n = gcnew array<String^>{ "Windows Debug", "Windows Release", "C6747 Debug", "C6747 Release" };
            return n[i];
        }
        bool Accept() { if (!OnAccept()) return false; DialogResult = WF::DialogResult::OK; return true; }

        // **how a path is written** (4.9): under the project's or the workspace's folder, relative to the .pro; under a
        // named folder ($(GrideLib), a "paths" name), with the name; else as it is - '/' between folders
        String^ Written(String^ path)
        {
            if (String::IsNullOrWhiteSpace(path)) return String::Empty;
            String^ full;
            try { full = Path::GetFullPath(Path::IsPathRooted(path) ? path : Path::Combine(project->ProjectDir, path)); }
            catch (Exception^) { return path; }
            if (path->Contains("$(")) return path;
            if (Under(full, project->ProjectDir) || (!String::IsNullOrEmpty(workspaceDir) && Under(full, workspaceDir)))
                return PathUtil::MakeRelative(project->ProjectDir, full)->Replace(L'\\', L'/');
            String^ lib;
            if (folders->TryGetValue("GrideLib", lib) && !String::IsNullOrEmpty(lib) && Under(full, lib))
                return "$(GrideLib)/" + full->Substring(PathUtil::WithTrailingSlash(lib)->Length)->Replace(L'\\', L'/');
            for each (KeyValuePair<String^, String^> kv in folders)
                if (kv.Key != "GrideLib" && !String::IsNullOrEmpty(kv.Value) && Under(full, kv.Value))
                    return "$(" + kv.Key + ")/" + full->Substring(PathUtil::WithTrailingSlash(kv.Value)->Length)->Replace(L'\\', L'/');
            return full;
        }

        // what is wrong with the rows' files, a line each: not there, or of the other target's kind
        List<String^>^ Problems()
        {
            List<String^>^ r = gcnew List<String^>();
            for (int i = 0; i < 4; i++)
                for each (String^ f in Split(rows[i]->Text))
                {
                    String^ full = Full(f);
                    if (full == nullptr) continue;      // a name nothing knows: the build says it
                    if (!File::Exists(full)) { r->Add(RowName(i) + ": " + f + " is not there"); continue; }
                    bool elf = IsElfArchive(full);
                    if (RowTarget(i) == Target::C6747 && !elf && IsArchive(full)) r->Add(RowName(i) + ": " + f + " is not a C6747 library (its objects are not TI ELF)");
                    if (RowTarget(i) == Target::Windows && elf) r->Add(RowName(i) + ": " + f + " is a C6747 library, not a Windows one");
                }
            return r;
        }

    protected:
        virtual bool OnAccept() override
        {
            String^ name = nameBox->Text->Trim();
            if (name->Length == 0) { notes->Text = "Give the library a name."; nameBox->Focus(); return false; }
            for each (PrebuiltLibrary^ other in project->Prebuilt)
                if (other != original && String::Compare(other->Name, name, true) == 0)
                { notes->Text = project->Name + " has a prebuilt library named " + name + " already."; return false; }
            PrebuiltLibrary^ b = original != nullptr ? original->Clone() : gcnew PrebuiltLibrary();
            b->Name = name;
            b->Includes = gcnew List<String^>();
            for each (Object^ o in includeList->Items) b->Includes->Add(safe_cast<String^>(o));
            List<PrebuiltFiles^>^ kept = gcnew List<PrebuiltFiles^>();
            for each (PrebuiltFiles^ f in b->Files)
                if (f != b->ForTarget(Target::Windows) && f != b->ForTarget(Target::C6747)) kept->Add(f);   // other targets' stay
            for (int t = 0; t < 4; t += 2)
            {
                List<String^>^ d = gcnew List<String^>(), ^rel = gcnew List<String^>();
                for each (String^ f in Split(rows[t]->Text)) d->Add(Written(f));
                for each (String^ f in Split(rows[t + 1]->Text)) rel->Add(Written(f));
                if (d->Count == 0 && rel->Count == 0) continue;
                PrebuiltFiles^ was = original == nullptr ? nullptr : original->ForTarget(RowTarget(t));
                PrebuiltFiles^ f = gcnew PrebuiltFiles(was != nullptr ? was->Target : (RowTarget(t) == Target::C6747 ? "tms6747" : "x86_64-windows"));
                f->Debug->AddRange(d->Count > 0 ? d : rel);
                f->Release->AddRange(rel->Count > 0 ? rel : d);
                kept->Add(f);
            }
            b->Files = kept;
            Result = b;
            return true;
        }

    private:
        GrideProject^ project;
        PrebuiltLibrary^ original;
        String^ workspaceDir;
        Dictionary<String^, String^>^ folders;
        NamedPaths^ names;
        TextBox^ nameBox;
        ListBox^ includeList;
        Button^ addFolder;
        Button^ removeFolder;
        array<TextBox^>^ rows;
        array<Button^>^ browse;
        Label^ notes;

        static Target RowTarget(int i) { return i < 2 ? Target::Windows : Target::C6747; }
        static String^ RowConfig(int i) { return i % 2 == 0 ? "Debug" : "Release"; }

        static List<String^>^ Split(String^ text)
        {
            List<String^>^ r = gcnew List<String^>();
            for each (String^ s in (text == nullptr ? String::Empty : text)->Split(L';')) if (s->Trim()->Length > 0) r->Add(s->Trim());
            return r;
        }

        static bool Under(String^ full, String^ folder)
        {
            String^ f = PathUtil::WithTrailingSlash(Path::GetFullPath(folder));
            return full->StartsWith(f, StringComparison::OrdinalIgnoreCase);
        }

        // a written path filled in and made full; null where a name in it is not known
        String^ Full(String^ written)
        {
            String^ f = names != nullptr ? names->Expand(written) : Environment::ExpandEnvironmentVariables(written);
            if (f->Contains("$(")) return nullptr;
            try { return Path::GetFullPath(Path::IsPathRooted(f) ? f : Path::Combine(project->ProjectDir, f)); }
            catch (Exception^) { return nullptr; }
        }

        static bool IsArchive(String^ path)
        {
            try
            {
                array<unsigned char>^ b = gcnew array<unsigned char>(8);
                FileStream^ s = File::OpenRead(path);
                int n;
                try { n = s->Read(b, 0, 8); }
                finally { s->Close(); }
                return n == 8 && System::Text::Encoding::ASCII->GetString(b, 0, 8) == "!<arch>\n";
            }
            catch (Exception^) { return false; }
        }
        // the archive's first object is TI ELF: a C6747 library
        static bool IsElfArchive(String^ path) { return IsArchive(path) && LibraryArchive::NotElfMember(path) == nullptr; }

        void ShowNotes()
        {
            List<String^>^ p = Problems();
            notes->Text = String::Join("\r\n", p);
            notes->ForeColor = p->Count > 0 ? ThemeManager::Current->ErrorText : SD::Color::Empty;
        }

        void OnFilesChanged(Object^ sender, EventArgs^ e) { ShowNotes(); }

        void OnBrowse(Object^ sender, EventArgs^ e)
        {
            int i = (int)safe_cast<Button^>(sender)->Tag;
            OpenFileDialog^ dlg = gcnew OpenFileDialog();
            dlg->Title = RowName(i) + " - prebuilt library files";
            dlg->Filter = "Libraries (*.lib;*.a)|*.lib;*.a|All files (*.*)|*.*";
            dlg->Multiselect = true;
            dlg->InitialDirectory = project->ProjectDir;
            if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
            List<String^>^ now = Split(rows[i]->Text);
            for each (String^ f in dlg->FileNames) { String^ w = Written(f); if (!now->Contains(w)) now->Add(w); }
            rows[i]->Text = String::Join("; ", now);
        }

        void OnAddFolder(Object^ sender, EventArgs^ e)
        {
            FolderBrowserDialog^ dlg = gcnew FolderBrowserDialog();
            dlg->Description = "A folder of the library's headers";
            dlg->SelectedPath = project->ProjectDir;
            if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
            String^ w = Written(dlg->SelectedPath);
            if (!includeList->Items->Contains(w)) includeList->Items->Add(w);
        }

        void OnRemoveFolder(Object^ sender, EventArgs^ e)
        {
            if (includeList->SelectedIndex >= 0) includeList->Items->RemoveAt(includeList->SelectedIndex);
        }
    };

    // -------------------------------------------------------------------------
    public ref class BatchItem
    {
    public:
        BatchItem(GrideProject^ p, String^ c, Target t) { Project = p; Config = c; TargetKind = t; }
        property GrideProject^ Project;
        property String^ Config;
        property Target TargetKind;
        virtual String^ ToString() override { return String::Format("{0}  |  {1}  |  {2}", Project->Name, Config, TargetInfo::Name(TargetKind)); }
    };

    public ref class BatchBuildDialog : public ThemedDialog
    {
    public:
        BatchBuildDialog(Workspace^ w) : ThemedDialog("Batch Build", 560, 460)
        {
            Selected = gcnew List<BatchItem^>();
            Action = BuildAction::Build;
            list = gcnew CheckedListBox();
            list->Dock = DockStyle::Fill;
            list->CheckOnClick = true;
            for each (GrideProject^ p in w->Projects)
                for each (Target t in TargetInfo::All())
                    if (p->SupportsTarget(t))
                    {
                        list->Items->Add(gcnew BatchItem(p, "Debug", t), false);
                        list->Items->Add(gcnew BatchItem(p, "Release", t), false);
                    }
            Panel^ host = gcnew Panel();
            host->Dock = DockStyle::Fill;
            host->Padding = WF::Padding(10);
            host->Controls->Add(list);
            host->Controls->Add(Heading("Check the project configurations to build:"));
            Controls->Add(host);
            host->BringToFront();

            Button^ cancel = AddButton("Close");
            cancel->DialogResult = WF::DialogResult::Cancel;
            CancelButton = cancel;
            AddAction("Clean")->Tag = "clean";
            AddAction("Rebuild")->Tag = "rebuild";
            Button^ build = AddAction("Build");
            build->Tag = "accent";
            Button^ none = AddButton("Deselect All");
            none->Click += gcnew EventHandler(this, &BatchBuildDialog::OnNone);
            Button^ all = AddButton("Select All");
            all->Click += gcnew EventHandler(this, &BatchBuildDialog::OnAll);
        }

        property List<BatchItem^>^ Selected;
        property BuildAction Action;

    private:
        CheckedListBox^ list;

        Button^ AddAction(String^ text)
        {
            Button^ b = AddButton(text);
            b->Click += gcnew EventHandler(this, &BatchBuildDialog::OnAction);
            return b;
        }

        void OnAction(Object^ sender, EventArgs^ e)
        {
            Button^ b = safe_cast<Button^>(sender);
            if (b->Text == "Clean") Action = BuildAction::Clean;
            else if (b->Text == "Rebuild") Action = BuildAction::Rebuild;
            else Action = BuildAction::Build;
            Selected->Clear();
            for each (Object^ o in list->CheckedItems) Selected->Add(safe_cast<BatchItem^>(o));
            if (Selected->Count == 0) { MessageBox::Show(this, "Nothing is checked.", Text); return; }
            DialogResult = WF::DialogResult::OK;
            Close();
        }
        void OnAll(Object^ sender, EventArgs^ e) { for (int i = 0; i < list->Items->Count; i++) list->SetItemChecked(i, true); }
        void OnNone(Object^ sender, EventArgs^ e) { for (int i = 0; i < list->Items->Count; i++) list->SetItemChecked(i, false); }
    };
}}
