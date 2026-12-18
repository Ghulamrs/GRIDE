#pragma once
// ============================================================================
//  GRIDE 2.0 - RIDE's Compiler Options dialog as a panel (ported from GRIDEd's
//  CompilerOptionsEditor): one tab per toolchain.json compilerOptions tab, a
//  control per option (check box, choice, text; a list's box one entry per
//  line), the configuration edited chosen above, an option that means nothing
//  for the target greyed with RIDE's reason as its tip, the command line the tab's compiler would get shown below, and
//  "Restore defaults" per configuration. It edits a draft of a store; Commit
//  copies the draft back. Tools > Options > Compiler Options edits the settings'
//  store (what a new project starts with), Project > Compiler Options the
//  project's.
// ============================================================================
#include "Dialogs.h"

namespace Gride
{
    public ref class CompilerOptionsEditor : public Panel
    {
    public:
        CompilerOptionsEditor(CompilerOptionStore^ store, String^ config, TargetKind target)
        {
            original = store;
            draft = store == nullptr ? gcnew CompilerOptionStore() : store->Clone();
            controls = gcnew Dictionary<String^, Control^>();
            tips = gcnew ToolTip();
            pushing = false;
            Dock = DockStyle::Fill;

            FlowLayoutPanel^ top = gcnew FlowLayoutPanel();
            top->Dock = DockStyle::Top;
            top->Height = 34;
            top->Padding = System::Windows::Forms::Padding(4, 6, 4, 0);
            Label^ forLabel = gcnew Label();
            forLabel->Text = "Edit options for:"; forLabel->AutoSize = true; forLabel->Margin = System::Windows::Forms::Padding(0, 5, 6, 0);
            top->Controls->Add(forLabel);
            configPick = gcnew ComboBox();
            configPick->DropDownStyle = ComboBoxStyle::DropDownList;
            for each (String^ c in CompilerOptionStore::Configurations()) configPick->Items->Add(c);
            configPick->SelectedItem = CompilerOptionStore::Canon(config);
            configPick->Width = 110;
            configPick->SelectedIndexChanged += gcnew EventHandler(this, &CompilerOptionsEditor::OnConfigChosen);
            top->Controls->Add(configPick);
            targetLabel = gcnew Label();
            targetLabel->AutoSize = true; targetLabel->Margin = System::Windows::Forms::Padding(16, 5, 0, 0); targetLabel->ForeColor = Color::DimGray;
            top->Controls->Add(targetLabel);

            tabs = gcnew TabControl();
            tabs->Dock = DockStyle::Fill;
            ToolchainFile^ defs = ToolchainFile::Current;
            for each (String^ tab in defs->CompilerOptionTabs)
            {
                TabPage^ page = gcnew TabPage(tab);
                page->UseVisualStyleBackColor = true;
                page->AutoScroll = true;
                int y = 14;
                for each (CompilerOptionEntry^ o in defs->CompilerOptionsOf(tab))
                {
                    Control^ made;
                    if (o->IsCheck())
                    {
                        CheckBox^ box = gcnew CheckBox();
                        box->Text = o->Label; box->AutoSize = false; box->SetBounds(12, y, 600, 24);
                        box->CheckedChanged += gcnew EventHandler(this, &CompilerOptionsEditor::OnChanged);
                        made = box;
                    }
                    else
                    {
                        Label^ title = gcnew Label();
                        title->Text = o->Label; title->SetBounds(12, y + 4, 230, 20);
                        page->Controls->Add(title);
                        if (o->IsChoice())
                        {
                            ComboBox^ pick = gcnew ComboBox();
                            pick->DropDownStyle = ComboBoxStyle::DropDownList;
                            for each (String^ c in o->Choices) pick->Items->Add(c);
                            pick->SetBounds(250, y, 200, 24);
                            pick->SelectedIndexChanged += gcnew EventHandler(this, &CompilerOptionsEditor::OnChanged);
                            made = pick;
                        }
                        else
                        {
                            TextBox^ field = gcnew TextBox();
                            field->SetBounds(250, y, 380, 24);
                            // a list (the defines, the undefines): one entry per line, Enter starting the next
                            // rather than closing the dialog
                            if (o->IsList())
                            {
                                field->Multiline = true; field->AcceptsReturn = true; field->WordWrap = false;
                                field->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
                                field->Height = ListHeight;
                                y += ListHeight - 24;
                            }
                            field->TextChanged += gcnew EventHandler(this, &CompilerOptionsEditor::OnChanged);
                            made = field;
                        }
                    }
                    made->Tag = o->Id;
                    page->Controls->Add(made);
                    controls[o->Id] = made;
                    y += 34;
                }
                tabs->TabPages->Add(page);
            }
            tabs->SelectedIndexChanged += gcnew EventHandler(this, &CompilerOptionsEditor::OnTabChosen);

            Panel^ bottom = gcnew Panel();
            bottom->Dock = DockStyle::Bottom;
            bottom->Height = 96;
            Label^ heading = gcnew Label();
            heading->Text = "Command line:"; heading->SetBounds(4, 4, 200, 18);
            bottom->Controls->Add(heading);
            preview = gcnew TextBox();
            preview->ReadOnly = true; preview->Multiline = true;
            preview->Font = gcnew System::Drawing::Font("Consolas", 9.0f);
            preview->SetBounds(4, 24, 640, 40);
            preview->Anchor = static_cast<AnchorStyles>(AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Top);
            bottom->Controls->Add(preview);
            reset = gcnew Button();
            reset->Text = "Restore defaults"; reset->SetBounds(4, 68, 140, 26);
            reset->Click += gcnew EventHandler(this, &CompilerOptionsEditor::OnRestore);
            bottom->Controls->Add(reset);

            Controls->Add(tabs);
            Controls->Add(bottom);
            Controls->Add(top);
            tabs->BringToFront();
            SetTarget(target);
        }

        property CompilerOptionStore^ Draft { CompilerOptionStore^ get() { return draft; } }
        property String^ Config { String^ get() { return safe_cast<String^>(configPick->SelectedItem); } }
        property String^ PreviewText { String^ get() { return preview->Text; } }

        // the target availability is judged for
        void SetTarget(TargetKind t)
        {
            target = TargetInfo::Get(t);
            targetLabel->Text = String::Format("Target: {0} ({1})", target->Arch, target->IdeName);
            Push();
        }

        // the draft into the store it came from
        void Commit() { if (original != nullptr) original->CopyFrom(draft); }

        // **A CCS project's options** (2026-12-17): the values its CCS files mean, which the reset button takes again for the
        // configuration shown ("Back to CCS") in place of toolchain.json's defaults
        void SetResetTo(CompilerOptionStore^ values, String^ label)
        {
            resetTo = values;
            reset->Text = label;
        }

    private:
        literal int ListHeight = 96;        // a list's box: six lines
        CompilerOptionStore^ original;
        CompilerOptionStore^ draft;
        TargetInfo^ target;
        bool pushing;
        Dictionary<String^, Control^>^ controls;
        ToolTip^ tips;
        ComboBox^ configPick;
        Label^ targetLabel;
        TabControl^ tabs;
        TextBox^ preview;
        Button^ reset;
        CompilerOptionStore^ resetTo;       // nullptr: the defaults

        // the draft's values for the configuration shown, into the controls; the tips and the greying
        void Push()
        {
            pushing = true;
            String^ config = Config;
            for each (KeyValuePair<String^, Control^> pair in controls)
            {
                String^ value = draft->Value(config, pair.Key);
                CheckBox^ box = dynamic_cast<CheckBox^>(pair.Value);
                ComboBox^ pick = dynamic_cast<ComboBox^>(pair.Value);
                TextBox^ field = dynamic_cast<TextBox^>(pair.Value);
                if (box != nullptr) box->Checked = value == "1";
                else if (pick != nullptr) { pick->SelectedItem = value; if (pick->SelectedIndex < 0 && pick->Items->Count > 0) pick->SelectedIndex = 0; }
                else if (field != nullptr) field->Text = field->Multiline ? CompilerOptionStore::AsLines(value) : value;
                String^ why;
                bool usable = CompilerOptionRules::Available(pair.Key, target->Entry, why);
                CompilerOptionEntry^ o = ToolchainFile::Current->CompilerOption(pair.Key);
                pair.Value->Enabled = usable;
                tips->SetToolTip(pair.Value, usable ? (o == nullptr ? String::Empty : o->Hint) : String::Concat("Unavailable: ", why));
            }
            pushing = false;
            ShowPreview();
        }

        void Pull(Control^ c)
        {
            String^ id = dynamic_cast<String^>(c->Tag);
            if (id == nullptr) return;
            CheckBox^ box = dynamic_cast<CheckBox^>(c);
            ComboBox^ pick = dynamic_cast<ComboBox^>(c);
            TextBox^ field = dynamic_cast<TextBox^>(c);
            String^ value = box != nullptr ? (box->Checked ? Str("1") : Str("0")) : pick != nullptr ? dynamic_cast<String^>(pick->SelectedItem) :
                            field != nullptr ? (field->Multiline ? CompilerOptionStore::FromLines(field->Text) : field->Text) : nullptr;
            if (value != nullptr) draft->Set(Config, id, value);
        }

        // the tab's compiler and the flags it would be given (RIDE's preview line)
        void ShowPreview()
        {
            if (tabs->SelectedTab == nullptr) { preview->Text = String::Empty; return; }
            ToolchainFile^ defs = ToolchainFile::Current;
            ToolEntry^ tool = nullptr;
            for each (CompilerOptionEntry^ o in defs->CompilerOptionsOf(tabs->SelectedTab->Text))
            {
                tool = defs->ToolOfOption(o->Id);
                if (tool != nullptr && tool->Role != "cCompiler" && o->ToolWord()->Length == 0) continue;   // general.*: cpp11 shows them, as in RIDE
                if (tool != nullptr) break;
            }
            if (tool == nullptr) tool = defs->ToolByRole("cppCompiler");
            if (tool == nullptr) { preview->Text = String::Empty; return; }
            String^ archFlag = tool->ArchFlag->Replace("$(Arch)", target->Arch);
            String^ flags = CompilerOptionRules::Flags(draft, tool, Config, target->Entry);
            preview->Text = String::Concat(tool->Name, " ", archFlag, " ", flags)->Trim()->Replace("  ", " ");
        }

        void OnChanged(Object^ sender, EventArgs^ e)
        {
            if (pushing) return;
            Pull(safe_cast<Control^>(sender));
            ShowPreview();
        }
        void OnConfigChosen(Object^ sender, EventArgs^ e) { Push(); }
        void OnTabChosen(Object^ sender, EventArgs^ e) { ShowPreview(); }
        void OnRestore(Object^ sender, EventArgs^ e)
        {
            draft->Reset(Config);
            if (resetTo != nullptr)
                for each (String^ id in controls->Keys) draft->Set(Config, id, resetTo->Value(Config, id));
            Push();
        }
    };

    // Project > Compiler Options: the editor on a project's store, OK keeps it
    public ref class CompilerOptionsDialog : public Form
    {
    public:
        CompilerOptionsDialog(GrideProject^ project) { Make(project, project->OptionStore(), nullptr); }

        // **A CCS project's** (2026-12-17): the options shown are CCS's with GRIDE's changes over them (`shown`), and the
        // reset button takes CCS's again (`ccs`); OK keeps the store, which the window turns into GRIDE's changes
        CompilerOptionsDialog(GrideProject^ project, CompilerOptionStore^ shown, CompilerOptionStore^ ccs) { Make(project, shown, ccs); }

        // the store after OK (the differences from the defaults only)
        property CompilerOptionStore^ Result { CompilerOptionStore^ get() { return store; } }
        property CompilerOptionsEditor^ Editor { CompilerOptionsEditor^ get() { return editor; } }

    private:
        CompilerOptionStore^ store;
        CompilerOptionsEditor^ editor;

        void Make(GrideProject^ project, CompilerOptionStore^ shown, CompilerOptionStore^ ccs)
        {
            Ui::SetupDialog(this, String::Format(ccs != nullptr ? Str("{0} - Compiler Options (CCS's, with GRIDE's changes)") : Str("{0} - Compiler Options"), project->Name), 700, 520);
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            MinimumSize = System::Drawing::Size(560, 420);
            store = shown;
            editor = gcnew CompilerOptionsEditor(store, project->ActiveConfig()->Name, project->TargetValue);
            if (ccs != nullptr) editor->SetResetTo(ccs, "Back to CCS");

            FlowLayoutPanel^ bottom = gcnew FlowLayoutPanel();
            bottom->Dock = DockStyle::Bottom;
            bottom->Height = 44;
            bottom->FlowDirection = FlowDirection::RightToLeft;
            bottom->Padding = System::Windows::Forms::Padding(8, 8, 8, 8);
            Button^ cancel = gcnew Button();
            cancel->Text = "Cancel";
            cancel->Size = System::Drawing::Size(80, 26);
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Button^ ok = gcnew Button();
            ok->Text = "OK";
            ok->Size = System::Drawing::Size(80, 26);
            ok->Click += gcnew EventHandler(this, &CompilerOptionsDialog::OnOk);
            bottom->Controls->Add(cancel);
            bottom->Controls->Add(ok);

            Controls->Add(editor);
            Controls->Add(bottom);
            editor->BringToFront();
            AcceptButton = ok;
            CancelButton = cancel;
        }

        void OnOk(Object^ sender, EventArgs^ e)
        {
            editor->Commit();
            DialogResult = System::Windows::Forms::DialogResult::OK;
            Close();
        }
    };
}
