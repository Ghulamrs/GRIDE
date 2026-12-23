// =============================================================================
//  MainForm.Edit.cpp - Edit, View, Window and Help menus
// =============================================================================
#include "../pch.h"
#include "MainForm.h"
#include "../../../../common/AboutBox.h"

namespace Gride { namespace UI {

    using namespace Gride::Native;

    // the text box that has keyboard focus (also inside panes / dialogs), or null
    TextBoxBase^ MainForm::FocusedTextBox()
    {
        IntPtr h = NativeMethods::FocusedHandle();
        if (h == IntPtr::Zero) return nullptr;
        return dynamic_cast<TextBoxBase^>(Control::FromHandle(h));
    }

    CodeEditor^ MainForm::ActiveEditor()
    {
        EditorDocument^ d = docs->Active;
        if (d == nullptr) return nullptr;
        return d->Editor;
    }

    // =========================================================================
    //  Edit: clipboard and undo go to the focused control
    //  (the code editor, or any text box in a pane)
    // =========================================================================
    //  Open Document: right-click on #include "hello.h" (or <stdio.h>) opens the header,
    //  looked for where a compile of this file looks: its own folder, its project's folder
    //  and include folders, the shared includes, GRIDE's own headers; then any file of the
    //  workspace's projects by that name. A selection that is a file name is taken too.
    // =========================================================================
    String^ MainForm::IncludedName(String^ text)
    {
        if (text == nullptr) return String::Empty;
        String^ s = text->Trim();
        if (s->StartsWith("#"))
        {
            String^ rest = s->Substring(1)->TrimStart();
            if (!rest->StartsWith("include")) return String::Empty;
            rest = rest->Substring(7)->TrimStart();
            if (rest->Length < 2 || (rest[0] != L'"' && rest[0] != L'<')) return String::Empty;
            int end = rest->IndexOf(rest[0] == L'"' ? L'"' : L'>', 1);
            return end > 1 ? rest->Substring(1, end - 1)->Trim() : String::Empty;
        }
        if (s->Length >= 2 && ((s[0] == L'"' && s[s->Length - 1] == L'"') || (s[0] == L'<' && s[s->Length - 1] == L'>')))
            s = s->Substring(1, s->Length - 2);
        if (s->Length == 0 || s->Length >= 260 || s->IndexOfAny(gcnew array<wchar_t>{ L' ', L'\t', L'\r', L'\n', L'"', L'<', L'>', L';', L'(', L')', L'{', L'}' }) >= 0)
            return String::Empty;
        return s;
    }

    String^ MainForm::FindIncluded(String^ name, String^ fromFile)
    {
        if (String::IsNullOrEmpty(name)) return nullptr;
        List<String^>^ places = gcnew List<String^>();
        if (!String::IsNullOrEmpty(fromFile)) places->Add(Path::GetDirectoryName(fromFile));
        GrideProject^ p = nullptr;
        if (workspace != nullptr && !String::IsNullOrEmpty(fromFile)) p = workspace->FindProjectForFile(fromFile);
        if (p != nullptr)
        {
            places->Add(p->ProjectDir);
            // the configuration on the toolbar, without making one the project does not have
            String^ key = ConfigName::Make(CurrentConfig(), CurrentTarget());
            for each (BuildConfiguration^ c in p->Configurations)
                if (String::Compare(c->Key, key, true) == 0)
                    for each (String^ d in c->IncludeDirs) if (!String::IsNullOrWhiteSpace(d)) places->Add(p->ToAbsolute(d->Trim()));
            for each (String^ d in p->Includes) if (!String::IsNullOrWhiteSpace(d)) places->Add(p->ToAbsolute(d->Trim()));
        }
        for each (String^ d in settings->Env->SharedIncludes)
            if (!String::IsNullOrWhiteSpace(d) && d->IndexOf("$(") < 0) places->Add(d->Trim());
        for each (CompilerKind t in gcnew array<CompilerKind>{ CompilerKind::Cpp11, CompilerKind::C90 })
            for each (String^ d in ToolchainRules::InstallIncludeDirs(t, ToolchainSettings::InstallationRoot, settings->Env->InstallationIncludeDir, settings->Env->InstallationLibDir))
                places->Add(d);
        // GRIDE's own headers beside GRIDE.exe, whether or not the settings name an installation: a C file's first
        String^ home = Application::StartupPath;
        bool cFile = !String::IsNullOrEmpty(fromFile) && String::Compare(Path::GetExtension(fromFile), ".c", true) == 0;
        for each (String^ sub in cFile ? gcnew array<String^>{ "include\\c", "include\\win", "lib", "include" }
                                       : gcnew array<String^>{ "include", "include\\c++", "include\\c", "include\\win", "lib" })
            places->Add(Path::Combine(home, sub));
        String^ relative = name->Replace(L'/', Path::DirectorySeparatorChar);
        for each (String^ dir in places)
        {
            if (String::IsNullOrEmpty(dir)) continue;
            try
            {
                String^ there = Path::GetFullPath(Path::Combine(dir, relative));
                if (File::Exists(there)) return there;
            }
            catch (Exception^) {}
        }
        // a header the project lists in a folder of its own
        if (workspace != nullptr)
        {
            String^ leaf = Path::GetFileName(relative);
            List<GrideProject^>^ order = gcnew List<GrideProject^>();
            if (p != nullptr) order->Add(p);
            for each (GrideProject^ q in workspace->Projects) if (q != p) order->Add(q);
            for each (GrideProject^ q in order)
                for each (String^ f in q->AllFiles())
                    if (String::Compare(Path::GetFileName(f), leaf, true) == 0 && File::Exists(f)) return f;
        }
        return nullptr;
    }

    void MainForm::OnEditorMenuOpening(Object^ sender, System::ComponentModel::CancelEventArgs^ e)
    {
        System::Windows::Forms::ContextMenuStrip^ cm = dynamic_cast<System::Windows::Forms::ContextMenuStrip^>(sender);
        if (cm == nullptr) return;
        ToolStripItem^ open = cm->Items["mi_OpenIncluded"];
        ToolStripItem^ sep = cm->Items["sep_OpenIncluded"];
        if (open == nullptr || sep == nullptr) return;
        open->Visible = false;
        sep->Visible = false;
        CodeTextBox^ box = dynamic_cast<CodeTextBox^>(cm->SourceControl);
        if (box == nullptr) return;
        // the line right-clicked (the caret's when the menu came from the keyboard); a selection there is taken as a name
        int at = box->MenuIndex();
        // a right-click away from the selection puts the caret where it was made: Go to Definition, Toggle
        // Breakpoint and Run to Cursor act on the name and line clicked (2026-12-11)
        if (at < box->SelectionStart || at > box->SelectionStart + box->SelectionLength) box->Select(at, 0);
        // Go to Definition, Go to Declaration and References only on a name: not on a keyword (`return`, `int`), a
        // number or a blank, where they found nothing (the user, 2026-12-22); their bar goes with them
        int nameStart;
        const bool named = GrideSymbols::ProjectSymbols::NameAt(box->CachedText, box->SelectionStart, nameStart) != nullptr;
        for each (String^ item in gcnew array<String^>{ "mi_Edit.GoToDefinition", "mi_Edit.GoToDeclaration", "mi_References", "sep_Names" })
            if (cm->Items[item] != nullptr) cm->Items[item]->Visible = named;
        ToolStripMenuItem^ refs = dynamic_cast<ToolStripMenuItem^>(cm->Items["mi_References"]);
        if (refs != nullptr && named) FillReferences(refs, box);
        String^ name = String::Empty;
        if (box->SelectionLength > 0 && at >= box->SelectionStart && at <= box->SelectionStart + box->SelectionLength)
            name = IncludedName(box->SelectedText);
        if (name->Length == 0) name = IncludedName(box->LineText(box->SourceLineFromChar(at)));
        if (name->Length == 0) return;
        String^ from = nullptr;
        for each (EditorDocument^ d in docs->Documents)
            if (d->Editor != nullptr && d->Editor->Box == box) { if (!d->IsUntitled) from = d->FilePath; break; }
        // looked for when it is chosen, not as the menu opens: an include folder on a network share that does not
        // answer held the menu back (the review of 2026-12-11)
        open->Tag = gcnew array<String^>{ name, from };
        open->Enabled = true;
        open->Text = "Open Document \"" + name + "\"";
        open->ToolTipText = nullptr;
        open->Visible = true;
        sep->Visible = true;
    }

    void MainForm::OnOpenIncluded(Object^ sender, EventArgs^ e)
    {
        array<String^>^ asked = dynamic_cast<array<String^>^>(safe_cast<ToolStripItem^>(sender)->Tag);
        if (asked == nullptr) return;
        String^ found = FindIncluded(asked[0], asked[1]);
        if (found == nullptr) { SetStatus("\"" + asked[0] + "\" is not in any include folder"); return; }
        OpenDocument(found, 0);
    }

    // **Go to Definition** (F12, and the editor's right-click menu; the user, 2026-12-11): the name at the caret, found
    // among the function's locals and parameters first, then in the workspace's sources and headers - a definition
    // before a declaration, and on a function's definition its prototype (common\SymbolScan.h).
    void MainForm::EditGoToDefinition() { GoToNamed(false); }
    // **Go to Declaration** (Ctrl+F12, 2026-12-14): a function's prototype, a global's extern - and on one, its definition
    void MainForm::EditGoToDeclaration() { GoToNamed(true); }

    void MainForm::GoToNamed(bool declaration)
    {
        EditorDocument^ d = docs->Active;
        if (d == nullptr || d->Editor == nullptr) return;
        CodeEditor^ ed = d->Editor;
        String^ file; String^ message; int at, column;
        if (!symbols->GoTo(ed->Box->CachedText, ed->Box->SelectionStart, d->IsUntitled ? nullptr : d->FilePath, declaration, file, at, column, message))
        {
            SetStatus(message);
            return;
        }
        OnNavigateTo(file, at, column + 1);
        SetStatus(message);
    }

    // **References** (the editor's right-click, the user, 2026-12-16): every line of the workspace's files that uses
    // the name right-clicked as Go to Definition reads it, a row each; choosing one opens its file at that line. The
    // symbols keep every file's uses as they read it (common\Symbols.h), so the menu opens at once: no file is read now.
    void MainForm::FillReferences(ToolStripMenuItem^ refs, CodeTextBox^ box)
    {
        String^ path = nullptr;
        for each (EditorDocument^ d in docs->Documents)
            if (d->Editor != nullptr && d->Editor->Box == box) { if (!d->IsUntitled) path = d->FilePath; break; }
        String^ name; String^ message;
        GrideSymbols::ProjectSymbols::FillMenu(refs, symbols->References(box->CachedText, box->SelectionStart, path, name, message),
                                               message, gcnew EventHandler(this, &MainForm::OnReferenceChosen));
    }

    void MainForm::OnReferenceChosen(Object^ sender, EventArgs^ e)
    {
        GrideSymbols::Reference^ r = dynamic_cast<GrideSymbols::Reference^>(safe_cast<ToolStripItem^>(sender)->Tag);
        if (r == nullptr) return;
        OnNavigateTo(r->File, r->Line, r->Column + 1);
        SetStatus("References: " + Path::GetFileName(r->File) + " line " + r->Line);
    }

    // an editor is given the symbols, and its file, once it has a name
    void MainForm::AttachSymbols(EditorDocument^ d)
    {
        if (d == nullptr || d->Editor == nullptr) return;
        String^ path = d->IsUntitled ? nullptr : d->FilePath;
        // saved under another name: the old name's symbols are its disk's again, or forgotten
        String^ was = d->Editor->SymbolPath;
        if (!String::IsNullOrEmpty(was) && !String::Equals(was, path, StringComparison::OrdinalIgnoreCase)) symbols->Closed(was);
        d->Editor->Symbols = symbols;
        d->Editor->SymbolPath = path;
        d->Editor->RefreshSymbols();
    }

    // every source and header of the workspace's projects, read again when the workspace is opened or changed - on a
    // thread of their own, so the workspace opens at once; the editors colour the names when they are in
    void MainForm::ReadProjectSymbols()
    {
        List<String^>^ files = gcnew List<String^>();
        if (workspace != nullptr)
            for each (GrideProject^ p in workspace->Projects) files->AddRange(p->AllFiles());
        for each (EditorDocument^ d in docs->Documents) AttachSymbols(d);
        symbols->ReadFilesInBackground(files, this, gcnew Action(this, &MainForm::OnSymbolsRead));
    }

    void MainForm::OnSymbolsRead()
    {
        for each (EditorDocument^ d in docs->Documents) if (d->Editor != nullptr) d->Editor->RefreshSymbols();
    }

    // =========================================================================
    void MainForm::EditUndo()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->Undo();
        else if (tb != nullptr) tb->Undo();
    }

    void MainForm::EditRedo()
    {
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr) ed->Redo();
    }

    void MainForm::EditCut()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->Cut();
        else if (tb != nullptr) tb->Cut();
    }

    void MainForm::EditCopy()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->Copy();
        else if (tb != nullptr) tb->Copy();
    }

    void MainForm::EditPaste()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->Paste();
        else if (tb != nullptr) tb->Paste();
    }

    void MainForm::EditDelete()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->DeleteSel();
        else if (tb != nullptr && tb->SelectionLength > 0 && !tb->ReadOnly) tb->SelectedText = String::Empty;
    }

    void MainForm::EditSelectAll()
    {
        TextBoxBase^ tb = FocusedTextBox();
        CodeEditor^ ed = ActiveEditor();
        if (ed != nullptr && (tb == nullptr || tb == ed->Box)) ed->SelectAll();
        else if (tb != nullptr) tb->SelectAll();
    }

    // =========================================================================
    //  Find / Replace / Find in Files
    // =========================================================================
    void MainForm::EditFind()
    {
        CodeEditor^ ed = ActiveEditor();
        findDialog->ShowMode(this, 0, ed != nullptr ? ed->SelectedText : String::Empty);
    }

    // Edit > Find Next (F3, as Grey's and White's): what the Find box holds, again, from the caret on; the box
    // itself when it holds nothing yet
    void MainForm::EditFindNext()
    {
        FindRequest^ r = findDialog->Again();
        if (r == nullptr) { EditFind(); return; }
        CodeEditor^ ed = ActiveEditor();
        if (ed == nullptr) { SetStatus("No document is open."); return; }
        if (ed->Find(r->Pattern, r->Options)) SetStatus(String::Empty);
        else SetStatus(String::Format("\"{0}\" was not found.", r->Pattern));
    }

    void MainForm::EditReplace()
    {
        CodeEditor^ ed = ActiveEditor();
        findDialog->ShowMode(this, 1, ed != nullptr ? ed->SelectedText : String::Empty);
    }

    void MainForm::EditFindInFiles()
    {
        CodeEditor^ ed = ActiveEditor();
        findDialog->ShowMode(this, 2, ed != nullptr ? ed->SelectedText : String::Empty);
    }

    List<String^>^ MainForm::FilesInScope(FindScope scope)
    {
        List<String^>^ files = gcnew List<String^>();
        if (scope == FindScope::CurrentDocument)
        {
            EditorDocument^ d = docs->Active;
            if (d != nullptr && !d->IsUntitled) files->Add(d->FilePath);
        }
        else if (scope == FindScope::OpenDocuments)
        {
            for each (EditorDocument^ d in docs->Documents) if (!d->IsUntitled) files->Add(d->FilePath);
        }
        else if (workspace != nullptr)
        {
            for each (GrideProject^ p in workspace->Projects)
                for each (String^ f in p->AllFiles())
                    if (File::Exists(f) && !files->Contains(f)) files->Add(f);
        }
        return files;
    }

    void MainForm::OnFindRequested(FindRequest^ r)
    {
        CodeEditor^ ed = ActiveEditor();
        switch (r->Action)
        {
        case FindAction::FindNext:
        case FindAction::FindPrevious:
            if (ed == nullptr) { findDialog->SetStatus("No document is open."); return; }
            if (ed->Find(r->Pattern, r->Options)) findDialog->SetStatus(String::Empty);
            else findDialog->SetStatus("The text was not found.");
            return;

        case FindAction::Replace:
            if (ed == nullptr) return;
            if (ed->Replace(r->Pattern, r->Replacement, r->Options)) findDialog->SetStatus(String::Empty);
            else findDialog->SetStatus("No more matches.");
            return;

        case FindAction::ReplaceAll:
        {
            int total = 0, filesChanged = 0;
            if (r->Scope == FindScope::CurrentDocument)
            {
                if (ed != nullptr) total = ed->ReplaceAll(r->Pattern, r->Replacement, r->Options);
                filesChanged = total > 0 ? 1 : 0;
            }
            else
            {
                List<String^>^ files = FilesInScope(r->Scope);
                if (r->Scope == FindScope::Workspace &&
                    MessageBox::Show(findDialog, String::Format("Replace in all {0} workspace file(s)? Files that are not open are changed on disk.", files->Count),
                                     "Replace All", MessageBoxButtons::OKCancel, MessageBoxIcon::Warning) != WF::DialogResult::OK) return;
                Regex^ re;
                try { re = r->Options->Build(r->Pattern); } catch (ArgumentException^ ex) { findDialog->SetStatus(ex->Message); return; }
                for each (String^ f in files)
                {
                    EditorDocument^ d = docs->Find(f);
                    int n = 0;
                    if (d != nullptr) n = d->Editor->ReplaceAll(r->Pattern, r->Replacement, r->Options);
                    else
                    {
                        // written back in the file's own encoding (ANSI, UTF-16, BOM or not)
                        Encoding^ enc = nullptr;
                        String^ text;
                        try { text = TextFile::Read(f, enc); }
                        catch (Exception^ ex) { output->Append("Tools", "Replace All: cannot read " + f + ": " + ex->Message); continue; }
                        n = re->Matches(text)->Count;
                        if (n > 0)
                        {
                            String^ repl = r->Options->UseRegex ? r->Replacement : r->Replacement->Replace("$", "$$");
                            try { TextFile::Write(f, re->Replace(text, repl), enc); }
                            catch (Exception^ ex) { output->Append("Tools", "Replace All: cannot write " + f + ": " + ex->Message); n = 0; }
                        }
                    }
                    if (n > 0) { total += n; filesChanged++; }
                }
            }
            findDialog->SetStatus(String::Format("{0} occurrence(s) replaced in {1} file(s).", total, filesChanged));
            return;
        }

        case FindAction::FindAll:
        {
            Regex^ re;
            try { re = r->Options->Build(r->Pattern); } catch (ArgumentException^ ex) { findDialog->SetStatus(ex->Message); return; }
            List<String^>^ files = FilesInScope(r->Scope);
            findResults->Begin(r->Pattern);
            int filesWithHits = 0;
            for each (String^ f in files)
            {
                EditorDocument^ d = docs->Find(f);
                array<String^>^ lines;
                try
                {
                    Encoding^ enc = nullptr;
                    String^ text = d != nullptr ? d->Editor->GetText() : TextFile::Read(f, enc)->Replace("\r\n", "\n");
                    lines = text->Split(L'\n');
                }
                catch (Exception^) { continue; }
                bool hit = false;
                for (int i = 0; i < lines->Length; i++)
                    if (re->IsMatch(lines[i])) { findResults->Add(f, i + 1, lines[i]); hit = true; }
                if (hit) filesWithHits++;
            }
            findResults->End(filesWithHits);
            bottomArea->ShowPane(findResults);
            findDialog->SetStatus(String::Format("Searched {0} file(s).", files->Count));
            return;
        }
        }
    }

    void MainForm::EditGoToLine()
    {
        CodeEditor^ ed = ActiveEditor();
        if (ed == nullptr) return;
        GoToLineDialog^ dlg = gcnew GoToLineDialog(ed->CurrentLine, ed->LineCount);
        if (dlg->ShowDialog(this) == WF::DialogResult::OK) ed->GoToLine(dlg->Line);
    }

    // ---- Advanced ------------------------------------------------------------
    void MainForm::EditComment()   { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->CommentSelection(true); }
    void MainForm::EditUncomment() { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->CommentSelection(false); }
    void MainForm::EditFormat()    { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->FormatDocument(); }
    void MainForm::EditUpper()     { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->ChangeCase(true); }
    void MainForm::EditLower()     { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->ChangeCase(false); }
    void MainForm::EditIndent()    { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->IndentSelection(true); }
    void MainForm::EditOutdent()   { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->IndentSelection(false); }

    // converts the indentation to the style chosen in Options (tabs or spaces)
    void MainForm::EditTabify()
    {
        CodeEditor^ ed = ActiveEditor();
        if (ed == nullptr) return;
        ed->ConvertIndentation(!settings->Env->InsertSpaces);
        if (settings->Env->InsertSpaces) SetStatus("Indentation converted to spaces");
        else SetStatus("Indentation converted to tabs");
    }

    // ---- Bookmarks -------------------------------------------------------------
    void MainForm::EditToggleBookmark() { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->ToggleBookmark(); }
    void MainForm::EditNextBookmark()   { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->NextBookmark(true); }
    void MainForm::EditPrevBookmark()   { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->NextBookmark(false); }
    void MainForm::EditClearBookmarks() { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->ClearBookmarks(); }

    // =========================================================================
    //  View
    // =========================================================================
    void MainForm::ViewStatusBar() { status->Visible = !status->Visible; }

    void MainForm::ViewFullScreen()
    {
        fullScreen = !fullScreen;
        if (fullScreen)
        {
            savedState = WindowState;
            FormBorderStyle = WF::FormBorderStyle::None;
            WindowState = FormWindowState::Normal;
            WindowState = FormWindowState::Maximized;
        }
        else
        {
            FormBorderStyle = WF::FormBorderStyle::Sizable;
            WindowState = savedState;
        }
    }

    void MainForm::ViewZoomIn()    { for each (EditorDocument^ d in docs->Documents) d->Editor->Zoom(1.0f); }
    void MainForm::ViewZoomOut()   { for each (EditorDocument^ d in docs->Documents) d->Editor->Zoom(-1.0f); }
    void MainForm::ViewZoomReset() { for each (EditorDocument^ d in docs->Documents) d->Editor->ResetZoom(settings->Env->FontSize); }

    void MainForm::ViewLineNumbers()
    {
        settings->Env->LineNumbers = !settings->Env->LineNumbers;
        for each (EditorDocument^ d in docs->Documents) d->Editor->SetLineNumbers(settings->Env->LineNumbers);
    }

    void MainForm::ViewWhitespace()
    {
        settings->Env->ShowWhitespace = !settings->Env->ShowWhitespace;
        for each (EditorDocument^ d in docs->Documents) d->Editor->SetShowWhitespace(settings->Env->ShowWhitespace);
    }

    void MainForm::SetTheme(String^ name)
    {
        settings->Env->Theme = name;
        ApplyTheme();
        SettingsManager::Save(settings);
    }

    // =========================================================================
    //  Window
    // =========================================================================
    void MainForm::WindowSplit() { CodeEditor^ ed = ActiveEditor(); if (ed != nullptr) ed->ToggleSplit(); }

    // floats the active pane of the area that has the focus (bottom area otherwise)
    void MainForm::WindowFloat()
    {
        DockArea^ area = bottomArea;
        for each (DockArea^ a in gcnew array<DockArea^>{ leftArea, rightArea, bottomArea })
            if (a->ContainsFocus) area = a;
        if (area->ActivePane != nullptr) area->FloatPane(area->ActivePane);
    }

    void MainForm::WindowDock()
    {
        for each (DockArea^ a in gcnew array<DockArea^>{ leftArea, rightArea, bottomArea }) a->DockAll();
    }

    // collapses (or restores) every tool area to give the editor the whole window
    void MainForm::WindowAutoHide()
    {
        autoHidden = !autoHidden;
        if (autoHidden)
        {
            splitMain->Panel1Collapsed = true;
            splitRight->Panel2Collapsed = true;
            splitCenter->Panel2Collapsed = true;
        }
        else OnAreaVisibilityChanged(nullptr, EventArgs::Empty);
    }

    void MainForm::WindowPinTab() { docs->TogglePin(docs->Active); }
    void MainForm::WindowCloseAll() { docs->CloseAll(nullptr); }
    void MainForm::WindowCloseAllButThis() { docs->CloseAll(docs->Active); }

    void MainForm::WindowResetLayout() { ResetLayout(); }

    void MainForm::WindowSaveLayout()
    {
        StoreLayout();
        SettingsManager::Save(settings);
        SetStatus("Window layout saved");
    }

    void MainForm::WindowList()
    {
        List<String^>^ titles = gcnew List<String^>();
        List<String^>^ paths = gcnew List<String^>();
        for each (EditorDocument^ d in docs->Documents)
        {
            titles->Add(d->Title);
            if (d->IsUntitled) paths->Add(String::Empty); else paths->Add(d->FilePath);
        }
        WindowsDialog^ dlg = gcnew WindowsDialog(titles, paths);
        if (dlg->ShowDialog(this) != WF::DialogResult::OK) return;
        List<EditorDocument^>^ chosen = gcnew List<EditorDocument^>();
        for each (int i in dlg->Selected) chosen->Add(docs->Documents[i]);
        for each (EditorDocument^ d in chosen)
        {
            if (dlg->Action == "Activate") { docs->Activate(d); break; }
            if (dlg->Action == "Save") docs->Save(d);
            if (dlg->Action->StartsWith("Close")) docs->Close(d);
        }
    }

    // =========================================================================
    //  Help
    // =========================================================================
    void MainForm::HelpView() { HelpUserGuide(); }

    void MainForm::HelpUserGuide() { OpenHelpFile("GRIDE_Help"); }   // the Help the three outlooks share

    void MainForm::HelpReference() { OpenHelpFile("GRIDE_Reference"); }   // the one reference page, shared as well

    // where the help and the docs are looked for, in order: the folder named under Tools > Options >
    // Projects, then beside the exe and its docs folder (the development layout, where the post-build
    // step copies docs next to bin), then ..\help and ..\docs beside the exe's folder (the installed
    // layout: <install>\bin\GRIDE.exe, <install>\help, <install>\docs)
    List<String^>^ MainForm::HelpFolders()
    {
        List<String^>^ dirs = gcnew List<String^>();
        String^ named = Environment::ExpandEnvironmentVariables(settings->Env->HelpDirectory == nullptr ? String::Empty : settings->Env->HelpDirectory);
        if (named->Length > 0) dirs->Add(named);
        String^ exe = PathUtil::AppDirectory();
        String^ above = Path::GetDirectoryName(exe);
        for each (String^ d in gcnew array<String^>{ exe, Path::Combine(exe, "docs"), Path::Combine(exe, "help"),
                                                     above == nullptr ? nullptr : Path::Combine(above, "help"), above == nullptr ? nullptr : Path::Combine(above, "docs") })
            if (d != nullptr && !dirs->Contains(d)) dirs->Add(d);
        return dirs;
    }

    // the first <folder>\<baseName>.<ext> of the help folders, or null
    String^ MainForm::FindHelpFile(String^ baseName, array<String^>^ extensions)
    {
        for each (String^ dir in HelpFolders())
            for each (String^ ext in extensions)
            {
                String^ f = Path::Combine(dir, baseName + ext);
                try { if (File::Exists(f)) return f; } catch (Exception^) { }
            }
        return nullptr;
    }

    // opens <baseName>.(pdf|chm|html|htm|md|txt) from the help folders
    void MainForm::OpenHelpFile(String^ baseName)
    {
        String^ f = FindHelpFile(baseName, gcnew array<String^>{ ".pdf", ".chm", ".html", ".htm", ".md", ".txt" });
        if (f != nullptr)
        {
            try { System::Diagnostics::Process::Start(f); }
            catch (Exception^ ex) { MessageBox::Show(this, ex->Message, "Help"); }
            return;
        }
        MessageBox::Show(this, "The reference document is not installed yet.\n\nPlace " + baseName +
                         ".pdf (or .chm / .html / .md / .txt) in one of:\n" + String::Join("\n", HelpFolders()) +
                         "\n\nThe first folder can be changed in Tools > Options > Projects.", "Help",
                         MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void MainForm::HelpShortcuts()
    {
        ShortcutsDialog^ dlg = gcnew ShortcutsDialog(commands);
        dlg->ShowDialog(this);
    }

    void MainForm::HelpReleaseNotes()
    {
        String^ f = FindHelpFile("ReleaseNotes", gcnew array<String^>{ ".txt", ".md" });
        String^ text;
        if (f != nullptr) text = File::ReadAllText(f);
        else text =
            "GRIDE 1.5.0 - the Black outlook\r\n"
            "===============================\r\n\r\n"
            "* Visual Studio's shell and keys, or White's key set (Tools > Options > Environment > Keyboard)\r\n"
            "* Workspaces (.grws) of GRIDE projects (.pro), CCS 7.4 / 5.5 projects and Visual Studio solutions\r\n"
            "* GRIDE's toolchain beside GRIDE.exe, as toolchain.json defines it: c90, cpp11, shalimar, c2s,\r\n"
            "  masm, link, gride-dbg, asm6x, lnk6x, sim6747, vm6747, with RTS6x, GRIDE's Windows runtime and the\r\n"
            "  Shalimar runtimes - Help > About GRIDE asks each for its version\r\n"
            "* GRIDE's debuggers: sim6747 and vm6747 on the C6747, gride-dbg (else cdb) on Windows, a Shalimar program's own session\r\n"
            "* F1: the Help the three outlooks (Black, Grey, White) share\r\n";
        TextDialog^ dlg = gcnew TextDialog("Release Notes", text);
        dlg->ShowDialog(this);
    }

    // The box the three outlooks share (common/AboutBox.h): the compilers, the other tools, the runtime group, the editors. Nothing of
    // the toolchain is written here: every program is asked for its version as the box opens, and every runtime
    // library read for its own.
    void MainForm::HelpAbout()
    {
        GrideAbout::AboutInfo^ info = gcnew GrideAbout::AboutInfo();
        info->Outlook = "Black";
        info->Find = gcnew GrideAbout::ProgramFinder(this, &MainForm::FindProgram);
        info->Icon = IconFactory::AppIcon();
        // the box's colours are this outlook's own: the theme its windows wear now
        Gride::UI::Theme^ worn = ThemeManager::Current;
        info->Back = worn->Panel;
        info->Fore = worn->Text;
        info->Accent = worn->Accent;
        info->AccentFore = worn->AccentText;
        info->BlockExpected = GrideBlock::Block::Expected;      // the compile.dll this GRIDE.exe was built with
        GrideAbout::AboutBox::Open(this, info);
    }

    // the program a build would run under that file name: the first toolchain that resolves it (every target names
    // the same programs), or nullptr
    String^ MainForm::FindProgram(String^ fileName)
    {
        for each (ToolchainSettings^ tc in settings->Toolchains)
        {
            String^ p = tc->Resolve(fileName);
            if (!String::IsNullOrEmpty(p) && File::Exists(p)) return p;
        }
        return nullptr;
    }
}}
