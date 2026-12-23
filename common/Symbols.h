#pragma once

// common\Symbols.h - a project's symbols for the three outlooks' editors (the user, 2026-12-11: "the variables
// (local/global), functions/methods, differently colored as well as - show a right-click option 'Goto definition',
// which on clicking take the user to the file and location where the variable/function is declared or defined in
// the project in all GRIDE Outlooks").
//
// The reading itself is common\SymbolScan.h, native and tested on its own (common\tests\symbols). This is what an
// editor holds: one ProjectSymbols for the open project, its sources and headers read from disk when the project
// opens, a file as saved, and the file being edited read again from its text after a pause in typing, so a local
// named a moment ago is coloured as one. Two questions: Classify (a name's colour) and Definition (where it is).
//
// **Nothing of it keeps the user waiting** (the user: "the main issue would be efficiency ... where to color first
// and where it could be done later to avoid any delay"; the review of 2026-12-11):
//   - the editors colour the lines in view at once, from what is known; the file being edited is read again only
//     after a longer pause (SymbolDelay), only when its text changed, and they colour again only when its symbols
//     did (SetText says so);
//   - a project's files are read on a thread of their own (ReadFilesInBackground) into an index of their own, which
//     takes the place of the old one when it is whole; a file larger than MaxFileLength is not read;
//   - the index is kept a file at a time, not gathered again after each edit (SymbolScan.h);
//   - text goes to the scanner one byte a character, not as UTF-8: one pass, and a name's column is the editor's
//     column (a character that is not ASCII is one byte the scanner does not read as a name).
//
// C++/CLI, header only, plain ASCII: each outlook includes it by relative path, as common\AboutBox.h. Every name is
// qualified, because the three open different namespaces around it and White has <windows.h> beside it.

// the scanner as native code, not .NET's: it reads a file at each pause in typing, and native code reads it several times
// faster (the user: "the main issue would be efficiency of doing the new job")
#include <vcclr.h>            // PtrToStringChars: a string's characters, read without a copy
#pragma managed(push, off)
#include "SymbolScan.h"
#pragma managed(pop)

namespace GrideSymbols {

    // how the outlook finds the header an #include names, from the file that names it: its path, or null (each outlook
    // has one for Open Document: the file's folder, the project's include folders, the shared ones)
    public delegate System::String^ IncludeResolver(System::String^ fromFile, System::String^ name);

    // what a name is, for its colour; None leaves the editor's own colour (a keyword's, a call's)
    public enum class SymbolClass { None, Local, Global, Function, Type, Macro, Field, Enumerator };

    // a row of References: a file, its line (1-based) and the name's first column (0-based) on it
    public ref class Reference
    {
    public:
        System::String^ File;
        int Line;
        int Column;
        bool Definition;      // a symbol of the name is defined there
        bool Declaration;     // or declared (a prototype, an extern)
    };

    // **A file of the project where the program starts** (the user, 2026-12-17: "Among many files, how could we find
    // which .c file contains the main() function, the entry point to the project?", and their choice: "Mark it in the
    // project tree"): the project tree's mark, its tip, and where a double-click goes. ProjectSymbols::EntryPoints.
    public ref class EntryPoint
    {
    public:
        System::String^ File;
        int Line;             // 1-based
        int Column;           // 0-based
        System::String^ Name; // main, wmain, WinMain, wWinMain, _tmain or _tWinMain
        bool Built;           // the active configuration builds the file
        System::String^ Tip;  // the mark's tooltip: the name, its line, and what the configuration does with it

        // the same marks, so a tree is touched only when one changed
        static bool Same(System::Collections::Generic::List<EntryPoint^>^ a, System::Collections::Generic::List<EntryPoint^>^ b)
        {
            if (a == nullptr || b == nullptr) return a == b;
            if (a->Count != b->Count) return false;
            for (int i = 0; i < a->Count; ++i)
                if (!System::String::Equals(a[i]->File, b[i]->File, System::StringComparison::OrdinalIgnoreCase) || a[i]->Line != b[i]->Line ||
                    a[i]->Column != b[i]->Column || a[i]->Built != b[i]->Built || !System::String::Equals(a[i]->Tip, b[i]->Tip)) return false;
            return true;
        }

        // the mark of `path` in `marks`, or null
        static EntryPoint^ Of(System::Collections::Generic::List<EntryPoint^>^ marks, System::String^ path)
        {
            if (marks == nullptr || System::String::IsNullOrEmpty(path)) return nullptr;
            System::String^ k = path->Replace(L'/', L'\\');
            for each (EntryPoint^ e in marks)
                if (System::String::Equals(e->File->Replace(L'/', L'\\'), k, System::StringComparison::OrdinalIgnoreCase)) return e;
            return nullptr;
        }
    };

    // whether the active configuration builds a file of the project (its full path)
    public delegate bool BuiltFile(System::String^ path);

    public ref class ProjectSymbols
    {
    public:
        ProjectSymbols() : index_(new gride::symbols::Index()), generation_(0), changes_(0), reading_(false)
        {
            lastText_ = gcnew System::Collections::Generic::Dictionary<System::String^, int>(System::StringComparer::OrdinalIgnoreCase);
            projectFiles_ = gcnew System::Collections::Generic::Dictionary<System::String^, bool>(System::StringComparer::OrdinalIgnoreCase);
            pathCache_ = new std::string();
        }
        ~ProjectSymbols() { this->!ProjectSymbols(); }
        !ProjectSymbols() { delete index_; index_ = 0; delete pathCache_; pathCache_ = 0; }

        literal int SymbolDelay = 400;                       // ms of quiet before the file being edited is read again
        literal int MaxTypedLength = 1024 * 1024;            // larger: read when saved, not as typed
        literal int MaxFileLength = 4 * 1024 * 1024;         // larger: not read at all (a generated table, a dump)

        // a source or header of C or C++, or an assembly file (its labels under their C names, SymbolScan.h's
        // cNameOf): what is read for symbols (not .inc: an assembler's include as often, read in its own way)
        static bool Readable(System::String^ path)
        {
            if (System::String::IsNullOrEmpty(path)) return false;
            System::String^ ext;
            try { ext = System::IO::Path::GetExtension(path)->ToLowerInvariant(); }
            catch (System::ArgumentException^) { return false; }
            return ext == ".c" || ext == ".cpp" || ext == ".cc" || ext == ".cxx" || ext == ".c++" || ext == ".h" ||
                   ext == ".hpp" || ext == ".hh" || ext == ".hxx" || ext == ".inl" ||
                   ext == ".s" || ext == ".asm" || ext == ".sa";
        }

        // the outlook's header finder: Go to Definition reads the headers a file includes that the project does not list
        // (a board's, a library's in an include folder), when the name is not found in the project's own files
        IncludeResolver^ FindInclude;

        // what changes when the editors should colour again: a file's symbols, a project read, a file taken out
        property int Changes { int get() { return changes_; } }

        void Clear() { ++generation_; ++changes_; reading_ = false; index_->clear(); lastText_->Clear(); projectFiles_->Clear(); }

        // **A project's files are being read** (ReadFilesInBackground, till its hand-over): References says it is still
        // indexing in place of a list that would want the files not yet read
        property bool Reading { bool get() { return reading_; } }

        // **A project's files, read on a thread of their own**: done runs on the window's thread once they are in (not
        // when a later read, or Clear, has been asked for meanwhile); until then the index answers as it did.
        void ReadFilesInBackground(System::Collections::Generic::IEnumerable<System::String^>^ paths,
                                   System::Windows::Forms::Control^ ui, System::Action^ done)
        {
            Reader^ r = gcnew Reader();
            r->owner = this;
            r->generation = ++generation_;
            reading_ = true;
            r->paths = gcnew System::Collections::Generic::List<System::String^>();
            projectFiles_->Clear();
            if (paths != nullptr)
                for each (System::String^ p in paths)
                    if (Readable(p)) { r->paths->Add(p); projectFiles_[p] = true; }
            r->ui = ui;
            r->done = done;
            System::Threading::Thread^ t = gcnew System::Threading::Thread(gcnew System::Threading::ThreadStart(r, &Reader::Run));
            t->IsBackground = true;
            t->Priority = System::Threading::ThreadPriority::BelowNormal;
            t->Start();
        }

        // a file as it is on disk
        void ReadFile(System::String^ path)
        {
            if (!Readable(path)) return;
            System::String^ text;
            try
            {
                if ((gcnew System::IO::FileInfo(path))->Length > MaxFileLength) { Remove(path); return; }
                text = System::IO::File::ReadAllText(path);
            }
            catch (System::Exception^) { Remove(path); return; }
            SetText(path, text);
        }

        // **A file's editor closes**: a file of the project is its disk's again (what was typed and not saved goes);
        // any other is forgotten, so its names do not colour the project nor draw Go to Definition
        void Closed(System::String^ path)
        {
            if (System::String::IsNullOrEmpty(path)) return;
            if (projectFiles_->ContainsKey(path)) ReadFile(path);
            else Remove(path);
        }

        // the file being edited, as typed: true when its symbols changed, and the editor should colour again
        bool SetText(System::String^ path, System::String^ text)
        {
            if (System::String::IsNullOrEmpty(path) || text == nullptr || !Readable(path)) return false;
            if (text->Length > MaxTypedLength && Has(path)) return false;
            int stamp = text->GetHashCode() ^ (text->Length * 31);
            int was;
            if (lastText_->TryGetValue(path, was) && was == stamp && Has(path)) return false;
            lastText_[path] = stamp;
            if (!index_->set(Utf8(path), Narrow(text))) return false;
            ++changes_;
            return true;
        }

        bool Has(System::String^ path) { return !System::String::IsNullOrEmpty(path) && index_->has(PathOf(path)); }

        void Remove(System::String^ path)
        {
            if (System::String::IsNullOrEmpty(path)) return;
            lastText_->Remove(path);
            if (index_->has(PathOf(path))) { index_->remove(PathOf(path)); ++changes_; }
        }

        property int Files { int get() { return static_cast<int>(index_->files()); } }

        // `name` on `line` (1-based) of `path`; `member`: it follows `.` or `->` (AfterMember)
        SymbolClass Classify(System::String^ name, System::String^ path, int line, bool member)
        {
            if (System::String::IsNullOrEmpty(name) || System::String::IsNullOrEmpty(path)) return SymbolClass::None;
            const std::string p = PathOf(path);
            return static_cast<SymbolClass>(index_->classify(index_->lookupName(p, Narrow(name), line, member), p, line, member));
        }
        SymbolClass Classify(System::String^ name, System::String^ path, int line) { return Classify(name, path, line, false); }

        // **What a name of a line is coloured as**, the same in the three outlooks: `text` is the line or the
        // document, `start` the name's first character in it. A local, a global and a function of the project; a
        // member after `.` or `->` only as a method; and a name called - `printf(` - as a function.
        SymbolClass ColourOf(System::String^ text, int start, System::String^ name, System::String^ path, int line)
        {
            const bool member = AfterMember(text, start);
            SymbolClass k = Classify(name, path, line, member);
            if (k == SymbolClass::Local || k == SymbolClass::Global || k == SymbolClass::Function) return k;
            int n = start + name->Length;
            while (n < text->Length && (text[n] == L' ' || text[n] == L'\t')) ++n;
            return n < text->Length && text[n] == L'(' ? SymbolClass::Function : SymbolClass::None;
        }

        // where `name`, met on `line` (1-based) of `path`, is defined or declared: its file, line (1-based) and column (0-based)
        bool Definition(System::String^ name, System::String^ path, int line, bool member,
                        System::String^% file, int% atLine, int% atColumn, System::String^% what)
        {
            return Definition(name, path, line, member, false, file, atLine, atColumn, what);
        }
        bool Definition(System::String^ name, System::String^ path, int line, bool member, bool declaration,
                        System::String^% file, int% atLine, int% atColumn, System::String^% what)
        {
            file = nullptr; atLine = 0; atColumn = 0; what = nullptr;
            if (System::String::IsNullOrEmpty(name) || System::String::IsNullOrEmpty(path)) return false;
            gride::symbols::Place p;
            const std::string at = PathOf(path);
            if (!index_->definition(index_->lookupName(at, Narrow(name), line, member), at, line, p, member, declaration)) return false;
            file = FromUtf8(p.file);
            atLine = p.symbol.line;
            atColumn = p.symbol.column;
            static const char *const kinds[] = { "function", "global", "local", "parameter", "member", "type", "enumerator", "macro" };
            what = gcnew System::String(kinds[p.symbol.kind]);
            if (!p.symbol.definition) what = what + " (declaration)";
            return true;
        }

        // **Go to Definition, as the three outlooks ask it**: the name at `index` of `text` (the editor's), whose
        // line is `line` (1-based). False with `message` saying why where there is no place to go.
        bool GoToDefinition(System::String^ text, int index, System::String^ path,
                            System::String^% file, int% atLine, int% atColumn, System::String^% message)
        {
            return GoTo(text, index, path, false, file, atLine, atColumn, message);
        }
        // **Go to Declaration** (Ctrl+F12): a function's prototype, a global's extern, before a definition
        bool GoToDeclaration(System::String^ text, int index, System::String^ path,
                             System::String^% file, int% atLine, int% atColumn, System::String^% message)
        {
            return GoTo(text, index, path, true, file, atLine, atColumn, message);
        }
        bool GoTo(System::String^ text, int index, System::String^ path, bool declaration,
                  System::String^% file, int% atLine, int% atColumn, System::String^% message)
        {
            const char *verb = declaration ? "Go to Declaration" : "Go to Definition";
            file = nullptr; atLine = 0; atColumn = 0;
            int start;
            System::String^ name = WordAt(text, index, start);
            if (name == nullptr) { message = gcnew System::String(verb) + ": no name at the cursor"; return false; }
            if (IsKeyword(name)) { message = gcnew System::String(verb) + ": " + name + " is a keyword of C and C++, not a name"; return false; }
            if (!Readable(path)) { message = gcnew System::String(verb) + ": this is not a saved C, C++ or assembly file"; return false; }
            SetText(path, text);
            int line = 1;
            for (int i = 0; i < start; ++i) if (text[i] == L'\n') ++line;
            System::String^ what;
            const bool member = AfterMember(text, start);
            // not in the project's own files: the headers this file includes, and theirs, read and asked again
            if (!Definition(name, path, line, member, declaration, file, atLine, atColumn, what) &&
                (ReadIncludes(path, text, 2) == 0 || !Definition(name, path, line, member, declaration, file, atLine, atColumn, what)))
            {
                message = gcnew System::String(verb) + ": " + name + " is not declared in the project's files, nor in the headers they include";
                return false;
            }
            message = name + ": " + what + ", " + System::IO::Path::GetFileName(file) + " line " + atLine;
            return true;
        }

        // **References** (the user, 2026-12-16: the right-click menu's "References", every use of the name right-clicked,
        // "searched out online, instead of making the user wait for the response of the right-click"): the uses of the
        // name at `index` of `text` that are what Go to Definition finds for it, a row a line - the file asked from
        // first, then the others by name. The index keeps every file's uses as it reads the file (SymbolScan.h's
        // references), in the background as the project opens and after a pause in typing, so this reads no file: only
        // `text` again, where it changed since. Null, with `message` saying why, where there is no name to look for.
        System::Collections::Generic::List<Reference^>^ References(System::String^ text, int index, System::String^ path,
                                                                    System::String^% name, System::String^% message)
        {
            int start;
            name = WordAt(text, index, start);
            if (name == nullptr) { message = "References: no name at the cursor"; return nullptr; }
            if (IsKeyword(name)) { message = "References: " + name + " is a keyword of C and C++, not a name"; name = nullptr; return nullptr; }
            if (!Readable(path)) { message = "References: this is not a saved C, C++ or assembly file"; return nullptr; }
            // the project's files not all read yet (a large project just opened): said at once, nothing waited for
            if (reading_) { message = "Still indexing the project's files - References in a moment"; return gcnew System::Collections::Generic::List<Reference^>(); }
            SetText(path, text);
            int line = 1;
            for (int i = 0; i < start; ++i) if (text[i] == L'\n') ++line;
            // `_main` in assembly is C's `main`, unless C's own name is `_c_int00`
            const std::string narrow = index_->lookupName(PathOf(path), Narrow(name), line, AfterMember(text, start));
            gride::symbols::Place p;
            const bool known = index_->definition(narrow, PathOf(path), line, p, AfterMember(text, start), false);
            std::vector<gride::symbols::Reference> found;
            index_->references(narrow, known ? &p : 0, found);
            System::Collections::Generic::List<Reference^>^ rows = gcnew System::Collections::Generic::List<Reference^>();
            System::Collections::Generic::List<Reference^>^ others = gcnew System::Collections::Generic::List<Reference^>();
            System::Collections::Generic::Dictionary<System::String^, bool>^ files =
                gcnew System::Collections::Generic::Dictionary<System::String^, bool>(System::StringComparer::OrdinalIgnoreCase);
            Reference^ last = nullptr;
            for (std::size_t k = 0; k < found.size(); ++k)
            {
                const gride::symbols::Reference &f = found[k];
                if (last != nullptr && last->Line == f.line && (k > 0 && found[k - 1].file == f.file))
                {
                    last->Definition = last->Definition || f.definition;     // two uses on a line: one row
                    last->Declaration = last->Declaration || f.declaration;
                    continue;
                }
                Reference^ r = gcnew Reference();
                r->File = FromUtf8(f.file);
                r->Line = f.line;
                r->Column = f.column;
                r->Definition = f.definition;
                r->Declaration = f.declaration;
                files[r->File] = true;
                (System::String::Equals(r->File, path, System::StringComparison::OrdinalIgnoreCase) ? rows : others)->Add(r);
                last = r;
            }
            rows->AddRange(others);
            message = name + ": " + rows->Count + (rows->Count == 1 ? " line" : " lines") + " in " + files->Count +
                      (files->Count == 1 ? " file" : " files");
            return rows;
        }

        literal int MaxMenuRows = 2000;    // more than any name has in practice: the rest is said in one line

        // **A long list of references scrolls** (the user, 2026-12-23: a list longer than the screen "showed it
        // statically, may show a scroll-able list, showing all the occurences"). Windows Forms did give such a list its
        // scroll arrows, but as two strips nine pixels high at the very top and bottom of a list as tall as the screen,
        // moved by a press on them or by the arrow keys, and the wheel did nothing. Now the submenu is held to a part
        // of the screen's height, so its arrows are seen, and the mouse wheel moves it, three rows a notch (Windows' own
        // count of lines a notch; a touchpad's parts of a notch add up). The wheel is the menu's own scrolling - what a
        // press on an arrow does - asked for by name since Windows Forms keeps it to itself. As the arrow does, it
        // stops where the arrow is greyed: the scrolling itself would run on past the last row. A list that fits is left
        // alone. The row the mouse then rests on is the selected one. Where a name is not found, the arrows and the
        // keys remain.
        static void OnMenuWheel(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e)
        {
            System::Windows::Forms::ToolStripDropDownMenu^ list = dynamic_cast<System::Windows::Forms::ToolStripDropDownMenu^>(sender);
            if (list == nullptr || e->Delta == 0) return;
            try
            {
                const System::Reflection::BindingFlags inside = System::Reflection::BindingFlags::NonPublic | System::Reflection::BindingFlags::Instance;
                System::Type^ menu = System::Windows::Forms::ToolStripDropDownMenu::typeid;
                System::Reflection::PropertyInfo^ scrolls = menu->GetProperty("RequiresScrollButtons", inside);
                System::Reflection::PropertyInfo^ arrow = menu->GetProperty(e->Delta > 0 ? "UpScrollButton" : "DownScrollButton", inside);
                System::Reflection::MethodInfo^ scroll = menu->GetMethod("ScrollInternal", inside, nullptr,
                    gcnew array<System::Type^>{ bool::typeid }, nullptr);
                if (scrolls == nullptr || arrow == nullptr || scroll == nullptr) return;
                if (!safe_cast<bool>(scrolls->GetValue(list, nullptr))) return;      // it fits: nothing to move
                System::Windows::Forms::ToolStripItem^ button = dynamic_cast<System::Windows::Forms::ToolStripItem^>(arrow->GetValue(list, nullptr));
                if (button == nullptr) return;
                int lines = System::Windows::Forms::SystemInformation::MouseWheelScrollLines;
                if (lines < 1 || lines > 20) lines = 3;                              // "a page a notch": three rows
                if ((menuWheel_ > 0) != (e->Delta > 0)) menuWheel_ = 0;              // turned the other way
                menuWheel_ += e->Delta * lines;
                int rows = menuWheel_ / 120;
                menuWheel_ -= rows * 120;
                if (rows < 0) rows = -rows;
                array<System::Object^>^ up = gcnew array<System::Object^>{ e->Delta > 0 };
                for (int i = 0; i < rows && button->Enabled; i++) scroll->Invoke(list, up);
                System::Windows::Forms::HandledMouseEventArgs^ taken = dynamic_cast<System::Windows::Forms::HandledMouseEventArgs^>(e);
                if (taken != nullptr) taken->Handled = true;
                System::Windows::Forms::ToolStripMenuItem^ under = dynamic_cast<System::Windows::Forms::ToolStripMenuItem^>(
                    list->GetItemAt(list->PointToClient(System::Windows::Forms::Cursor::Position)));
                if (under != nullptr) under->Select();
            }
            catch (System::Exception^) { }
        }

        // **The References submenu**, the same rows in the three outlooks: "calc.c   line 21", with "definition" or
        // "declaration" where the name is declared there; the full path as the row's tip, the Reference as its Tag. Each
        // row raises `chosen`. No rows (null): the parent is disabled; an empty list - still indexing - shows `message`
        // greyed in their place, so the menu opens at once in any case.
        static void FillMenu(System::Windows::Forms::ToolStripMenuItem^ parent,
                             System::Collections::Generic::List<Reference^>^ rows, System::String^ message, System::EventHandler^ chosen)
        {
            parent->DropDownItems->Clear();
            parent->ToolTipText = message;
            parent->Enabled = rows != nullptr;
            if (!parent->Enabled) return;
            if (rows->Count == 0)
            {
                System::Windows::Forms::ToolStripMenuItem^ note = gcnew System::Windows::Forms::ToolStripMenuItem(message);
                note->Enabled = false;
                parent->DropDownItems->Add(note);
                return;
            }
            // the list's height: seven tenths of the screen the mouse is on, so a long one scrolls and is seen to
            System::Windows::Forms::ToolStripDropDown^ list = parent->DropDown;
            if (list != nullptr)
            {
                int room = 0;
                try { room = System::Windows::Forms::Screen::FromPoint(System::Windows::Forms::Cursor::Position)->WorkingArea.Height; } catch (System::Exception^) { room = 0; }
                if (room < 300) room = 600;
                list->MaximumSize = System::Drawing::Size(0, room * 7 / 10);
                list->MouseWheel -= gcnew System::Windows::Forms::MouseEventHandler(&ProjectSymbols::OnMenuWheel);
                list->MouseWheel += gcnew System::Windows::Forms::MouseEventHandler(&ProjectSymbols::OnMenuWheel);
            }
            // the rows go in with the list's layout held, and it is laid out once at the end: laid out after each row,
            // as it was, 300 rows took over a second to fill and 2,000 a minute (measured, 2026-12-23)
            if (list != nullptr) list->SuspendLayout();
            try
            {
                int shown = 0;
                for each (Reference^ r in rows)
                {
                    if (shown == MaxMenuRows)
                    {
                        System::Windows::Forms::ToolStripMenuItem^ more = gcnew System::Windows::Forms::ToolStripMenuItem(
                            "... and " + (rows->Count - shown) + " more lines");
                        more->Enabled = false;
                        parent->DropDownItems->Add(more);
                        break;
                    }
                    System::String^ text = System::IO::Path::GetFileName(r->File) + "   line " + r->Line +
                                           (r->Definition ? "   definition" : r->Declaration ? "   declaration" : "");
                    System::Windows::Forms::ToolStripMenuItem^ row = gcnew System::Windows::Forms::ToolStripMenuItem(text, nullptr, chosen);
                    row->ToolTipText = r->File;
                    row->Tag = r;
                    parent->DropDownItems->Add(row);
                    ++shown;
                }
            }
            finally
            {
                if (list != nullptr) list->ResumeLayout();
            }
        }

        // **Which files of a project hold main** (2026-12-17, the project tree's mark in the three outlooks): the files
        // among `files` - the project's, as the outlook lists them - where the index holds the definition of an entry
        // point (SymbolScan.h's entryPoints: main, wmain, WinMain ...; a definition, not a prototype or a call), one
        // mark a file at its first. `built` says which the active configuration, `config`, builds (null: all of them);
        // those come first, then the others, each by path. A library project has none (`library`): it has no entry
        // point, and a test main left in it is not where anything starts. Nothing is read: the index is asked, as it
        // is kept current in the background and after a pause in typing, so the marks follow an edit as it does.
        System::Collections::Generic::List<EntryPoint^>^ EntryPoints(System::Collections::Generic::IEnumerable<System::String^>^ files,
                                                                      BuiltFile^ built, System::String^ config, bool library)
        {
            System::Collections::Generic::List<EntryPoint^>^ marks = gcnew System::Collections::Generic::List<EntryPoint^>();
            if (library || files == nullptr) return marks;
            System::Collections::Generic::Dictionary<System::String^, bool>^ own =
                gcnew System::Collections::Generic::Dictionary<System::String^, bool>(System::StringComparer::OrdinalIgnoreCase);
            for each (System::String^ f in files)
                if (!System::String::IsNullOrEmpty(f)) own[f->Replace(L'/', L'\\')] = true;
            std::vector<gride::symbols::Place> found;
            index_->entryPoints(found);
            System::Collections::Generic::List<EntryPoint^>^ others = gcnew System::Collections::Generic::List<EntryPoint^>();
            System::String^ lastFile = nullptr;
            for (std::size_t k = 0; k < found.size(); ++k)
            {
                System::String^ file = FromUtf8(found[k].file);
                if (!own->ContainsKey(file->Replace(L'/', L'\\'))) continue;          // an open file of no project, a header read for F12
                if (System::String::Equals(file, lastFile, System::StringComparison::OrdinalIgnoreCase)) continue;   // a file's first
                lastFile = file;
                EntryPoint^ e = gcnew EntryPoint();
                e->File = file;
                e->Line = found[k].symbol.line;
                e->Column = found[k].symbol.column;
                e->Name = gcnew System::String(found[k].symbol.name.c_str());
                bool b = true;
                if (built != nullptr) { try { b = built(file); } catch (System::Exception^) { b = true; } }
                e->Built = b;
                (b ? marks : others)->Add(e);
            }
            const int inBuild = marks->Count;
            marks->AddRange(others);
            System::String^ cfg = System::String::IsNullOrWhiteSpace(config) ? "the active configuration" : config;
            for each (EntryPoint^ e in marks)
            {
                System::String^ head = e->Name + "() at line " + e->Line;
                if (marks->Count == 1)
                    e->Tip = e->Built ? head + " - where the program starts"
                                      : head + " - but " + cfg + " does not build this file";
                else if (!e->Built)
                    e->Tip = head + " - one of " + marks->Count + " files that define an entry point; " + cfg + " does not build this one";
                else if (inBuild == 1)
                    e->Tip = head + " - where the program starts: of the " + marks->Count + " files that define an entry point, " + cfg + " builds this one";
                else
                    e->Tip = head + " - " + cfg + " builds " + inBuild + " files that define an entry point, and the link will find more than one";
            }
            return marks;
        }

        // **The headers a file includes**, found as the outlook finds them, read in - to `depth` levels, 64 in all; how
        // many were new. Only when a name is not found, so nothing of it is paid as a file is typed.
        int ReadIncludes(System::String^ path, System::String^ text, int depth)
        {
            int budget = 64;
            return ReadIncludes(path, text, depth, budget);
        }
        int ReadIncludes(System::String^ path, System::String^ text, int depth, int% budget)
        {
            if (FindInclude == nullptr || text == nullptr || depth <= 0 || budget <= 0) return 0;
            int added = 0;
            System::Collections::Generic::List<System::String^>^ found = gcnew System::Collections::Generic::List<System::String^>();
            for each (System::Text::RegularExpressions::Match^ m in IncludeLine->Matches(text))
            {
                System::String^ header;
                try { header = FindInclude(path, m->Groups[1]->Value->Trim()); }
                catch (System::Exception^) { continue; }
                if (header == nullptr || !Readable(header) || Has(header)) continue;
                ReadFile(header);
                if (Has(header)) { found->Add(header); ++added; if (--budget <= 0) break; }
            }
            for each (System::String^ h in found)
            {
                System::String^ inner;
                try { inner = System::IO::File::ReadAllText(h); }
                catch (System::Exception^) { continue; }
                added += ReadIncludes(h, inner, depth - 1, budget);
            }
            return added;
        }

        // **A double-click selects a whole name** (the user, 2026-12-14: "On double-click on such a name must select the
        // whole function name even across the 'under-scores'"): the text box's own word stops at '_'. The name's first
        // character and length at `index`, or false where no name is there.
        static bool NameSpan(System::String^ text, int index, int% start, int% length)
        {
            start = 0; length = 0;
            if (text == nullptr || index < 0 || index >= text->Length || !IdentChar(text[index])) return false;
            int a = index, b = index;
            while (a > 0 && IdentChar(text[a - 1])) --a;
            while (b < text->Length && IdentChar(text[b])) ++b;
            start = a;
            length = b - a;
            return true;
        }

        // **A keyword of C or C++** (SymbolScan.h's list: types, specifiers, struct and the like, return, sizeof, this,
        // true ...): a word, not a name, so Go to Definition, Go to Declaration and References are not offered on it (the
        // user, 2026-12-22: Go to Definition was in the right-click menu on `return`)
        static bool IsKeyword(System::String^ word)
        {
            if (word == nullptr || word->Length == 0) return false;
            std::string w;
            for (int i = 0; i < word->Length; ++i) {
                if (word[i] > 127) return false;
                w += static_cast<char>(word[i]);
            }
            return gride::symbols::detail::keyword(w);
        }
        // the name at `index` of `text`: WordAt's word, a keyword not one; what the editors' right-click menus offer
        // Go to Definition, Go to Declaration and References on
        static System::String^ NameAt(System::String^ text, int index, int% start)
        {
            System::String^ w = WordAt(text, index, start);
            return w != nullptr && IsKeyword(w) ? nullptr : w;
        }

        // the identifier at `index` of `text` (on it, or just after it), or null
        static System::String^ WordAt(System::String^ text, int index, int% start)
        {
            start = -1;
            if (text == nullptr || text->Length == 0) return nullptr;
            if (index >= text->Length) index = text->Length - 1;
            if (index < 0) return nullptr;
            if (!IdentChar(text[index]) && index > 0 && IdentChar(text[index - 1])) --index;
            if (!IdentChar(text[index])) return nullptr;
            int a = index, b = index;
            while (a > 0 && IdentChar(text[a - 1])) --a;
            while (b < text->Length && IdentChar(text[b])) ++b;
            if (System::Char::IsDigit(text[a])) return nullptr;
            start = a;
            return text->Substring(a, b - a);
        }

        // the name at `start` follows `.` or `->`: a member's (the review: `n->count` was the global count)
        static bool AfterMember(System::String^ text, int start)
        {
            int i = start - 1;
            while (i >= 0 && (text[i] == L' ' || text[i] == L'\t')) --i;
            if (i < 0) return false;
            if (text[i] == L'.') return i == 0 || !System::Char::IsDigit(text[i - 1]);
            return text[i] == L'>' && i > 0 && text[i - 1] == L'-';
        }

        static initonly System::Text::RegularExpressions::Regex^ IncludeLine =
            gcnew System::Text::RegularExpressions::Regex("^[ \\t]*#[ \\t]*include[ \\t]*[<\"]([^>\"\\r\\n]+)[>\"]", System::Text::RegularExpressions::RegexOptions::Multiline);

        // a name's character, as the scanner reads one (SymbolScan.h's identChar): `$` too, as TI's compilers take it
        static bool IdentChar(wchar_t c) { return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9') || c == L'_' || c == L'$'; }

    private:
        static int menuWheel_;         // the wheel's turn not yet a row (OnMenuWheel)
        gride::symbols::Index *index_;
        System::Collections::Generic::Dictionary<System::String^, int>^ lastText_;
        System::Collections::Generic::Dictionary<System::String^, bool>^ projectFiles_;   // (a set: HashSet needs System.Core)
        int generation_;
        int changes_;
        bool reading_;
        System::String^ lastPath_;     // the path asked about last, and its UTF-8: a line's names are of one file
        std::string *pathCache_;

        const std::string &PathOf(System::String^ path)
        {
            if (!System::Object::ReferenceEquals(path, lastPath_) && !System::String::Equals(path, lastPath_))
            {
                *pathCache_ = Utf8(path);
                lastPath_ = path;
            }
            return *pathCache_;
        }

        // one background read: its own index, handed over on the window's thread
        ref class Reader
        {
        public:
            ProjectSymbols^ owner;
            int generation;
            System::Collections::Generic::List<System::String^>^ paths;
            System::Windows::Forms::Control^ ui;
            System::Action^ done;
            gride::symbols::Index *fresh;

            void Run()
            {
                fresh = new gride::symbols::Index();
                for each (System::String^ p in paths)
                {
                    if (generation != owner->generation_) break;
                    try
                    {
                        if ((gcnew System::IO::FileInfo(p))->Length > MaxFileLength) continue;
                        fresh->set(Utf8(p), Narrow(System::IO::File::ReadAllText(p)));
                    }
                    catch (System::Exception^) { }        // unreadable, or no memory for it: the file is left out
                }
                // a project opened while the window is being built (White's, named at start) is read before the window
                // has a handle to hand it over on: it waits for one, a minute at most
                for (int waited = 0; ui != nullptr && !ui->IsDisposed && !ui->IsHandleCreated && waited < 600; ++waited)
                    System::Threading::Thread::Sleep(100);
                try
                {
                    if (ui != nullptr && !ui->IsDisposed && ui->IsHandleCreated)
                    {
                        ui->BeginInvoke(gcnew System::Action(this, &Reader::HandOver));
                        return;
                    }
                }
                catch (System::Exception^) { }
                if (generation == owner->generation_) owner->reading_ = false;
                delete fresh;
                fresh = 0;
            }
            void HandOver()
            {
                if (generation == owner->generation_ && fresh != 0)
                {
                    owner->reading_ = false;
                    owner->Swap(fresh);
                    fresh = 0;
                    if (done != nullptr) done();
                }
                delete fresh;
                fresh = 0;
            }
        };

        void Swap(gride::symbols::Index *fresh)
        {
            delete index_;
            index_ = fresh;
            lastPath_ = nullptr;
            lastText_->Clear();          // the editors' texts go in again when they are next read
            ++changes_;
        }

        // the text one byte a character: ASCII as it is, anything else a byte that is no part of a name
        static std::string Narrow(System::String^ s)
        {
            std::string r;
            if (s == nullptr || s->Length == 0) return r;
            r.resize(static_cast<std::size_t>(s->Length));
            pin_ptr<const wchar_t> p = PtrToStringChars(s);
            for (int i = 0; i < s->Length; ++i) r[static_cast<std::size_t>(i)] = p[i] < 0x80 ? static_cast<char>(p[i]) : '\x80';
            return r;
        }
        static std::string Utf8(System::String^ s)
        {
            array<unsigned char>^ b = System::Text::Encoding::UTF8->GetBytes(s);
            if (b->Length == 0) return std::string();
            pin_ptr<unsigned char> p = &b[0];
            return std::string(reinterpret_cast<const char *>(p), static_cast<std::size_t>(b->Length));
        }
        static System::String^ FromUtf8(const std::string &s)
        {
            if (s.empty()) return System::String::Empty;
            array<unsigned char>^ b = gcnew array<unsigned char>(static_cast<int>(s.size()));
            System::Runtime::InteropServices::Marshal::Copy(System::IntPtr(const_cast<char *>(s.data())), b, 0, b->Length);
            return System::Text::Encoding::UTF8->GetString(b);
        }
    };
}
