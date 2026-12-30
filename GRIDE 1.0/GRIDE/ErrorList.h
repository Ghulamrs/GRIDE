// ErrorList.h - the Errors tab: a build's errors and warnings as a table, File | Line | Column | Message.
// The output is read line by line with gride_parse_diagnostic, the parser the macOS window's issue list
// uses, and a line not read alone is tried with the one before it (cc1's two-line preprocessor form).

// The error the build itself reported is added at the top when the reading missed it, as macOS does.
// A click raises IssueChosen with the row's file, line and column; finding the file is the window's.
#pragma once

#include "bridge.h"
#include "Marshal.h"

namespace gridegui {

using namespace System;
using namespace System::Windows::Forms;

delegate void PlaceChosen(String^ file, int line, int column);

ref class ErrorList : public DataGridView {
public:
    event PlaceChosen^ IssueChosen;

    ErrorList() {
        Name = "errors";
        AccessibleName = "errors";
        Dock = DockStyle::Fill;
        ReadOnly = true;
        AllowUserToAddRows = false;
        AllowUserToDeleteRows = false;
        AllowUserToResizeRows = false;
        RowHeadersVisible = false;
        SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        MultiSelect = false;
        BackgroundColor = System::Drawing::SystemColors::Window;
        BorderStyle = System::Windows::Forms::BorderStyle::None;
        Font = gcnew System::Drawing::Font("Consolas", 9.5f);
        RowTemplate->Height = 20;
        Columns->Add("File", "File");
        Columns->Add("Line", "Line");
        Columns->Add("Column", "Column");
        Columns->Add("Message", "Message");
        Columns[0]->Width = 180;
        Columns[1]->Width = 60;
        Columns[2]->Width = 60;
        Columns[3]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
        for each (DataGridViewColumn^ column in Columns) column->SortMode = DataGridViewColumnSortMode::NotSortable;
        files_ = gcnew System::Collections::Generic::List<String^>();
        errors_ = 0;
        CellClick += gcnew DataGridViewCellEventHandler(this, &ErrorList::OnRow);
    }

    // Every diagnostic in output; source is the file built, or empty for a project. A file the Output names
    // from the project's folder (projectDir) is kept by its full path, which a click goes to.
    // Answers how many errors (not warnings) there were, for the tab's title.
    int Collect(String^ output, String^ source, String^ projectDir) {
        Rows->Clear();
        files_ = gcnew System::Collections::Generic::List<String^>();
        errors_ = 0;
        projectDir_ = projectDir;
        Utf8 sourceBytes(source == nullptr ? "" : source);
        array<String^>^ all = (output == nullptr ? "" : output)->Replace("\r\n", "\n")->Split('\n');
        String^ previous = "";
        for each (String^ given in all) {
            // A compiler's banner is not the line before a message: it comes on the other stream, and landing between
            // "file:line: #include ..." and its caret line it lost that message - sometimes.
            if (given->Contains("G. R. Akhtar - ")) continue;
            // a build's line names the worker that ran its step first, "1> " (compile 1.24; White's own planner since
            // Setup 1.10.50): the message is after it
            String^ line = System::Text::RegularExpressions::Regex::Replace(given, "^\\d+> ", String::Empty);
            if (!Read(line, sourceBytes) && previous->Length > 0) Read(previous + "\n" + line, sourceBytes);
            previous = line;
        }
        return errors_;
    }

    // The error the build reported, when reading the output did not find it.
    void Reported(String^ file, int line, int column, String^ message) {
        for (int i = 0; i < Rows->Count; ++i)
            if (String::Equals(safe_cast<String^>(Rows[i]->Cells[3]->Value), message) &&
                safe_cast<String^>(Rows[i]->Cells[1]->Value) == line.ToString()) {
                // The row is there already: it takes the build's own file where what the output named cannot be found,
                // so that a click has somewhere to go.
                if (i < files_->Count && !Exists(files_[i]) && Exists(file)) { files_[i] = file; Rows[i]->Cells[0]->Value = Leaf(file); }
                return;
            }
        Rows->Insert(0, gcnew array<Object^>{Leaf(file), line.ToString(), column.ToString(), message});
        files_->Insert(0, file);
        ++errors_;
    }

    int Errors() { return errors_; }

private:
    System::Collections::Generic::List<String^>^ files_;
    int errors_;
    String^ projectDir_;

    // A file named from the project's folder, by its full path where it is there.
    static bool Exists(String^ file) {
        try { return !String::IsNullOrEmpty(file) && System::IO::File::Exists(file); } catch (Exception^) { return false; }
    }

    String^ Full(String^ named) {
        if (named != nullptr) named = named->Trim();        // the build log sets a tool's lines in: the blanks are no part of the name
        // and it writes the folder of the tools as <tools>: a header of GRIDE's own is beside this program
        if (named != nullptr && named->StartsWith("<tools>\\"))
            named = System::IO::Path::Combine(System::Windows::Forms::Application::StartupPath, named->Substring(8));
        if (String::IsNullOrEmpty(named) || String::IsNullOrEmpty(projectDir_)) return named;
        try {
            if (System::IO::Path::IsPathRooted(named)) return named;
            String^ full = System::IO::Path::GetFullPath(System::IO::Path::Combine(projectDir_, named));
            return System::IO::File::Exists(full) ? full : named;
        } catch (Exception^) { return named; }
    }

    static String^ Leaf(String^ file) {
        return String::IsNullOrEmpty(file) ? "" : System::IO::Path::GetFileName(file);
    }

    bool Read(String^ line, Utf8% source) {
        Utf8 text(line);
        int row = 0, column = 0;
        const char* file = "";
        const char* message = "";
        String^ named;
        String^ said;
        bool warning = false;
        if (gride_parse_diagnostic(text.c(), source.c(), &row, &column, &file, &message) == 0) {
            // The parser is the build's, which goes to the first error and so reads errors alone: a compiler's warning
            // is read here - "file:line[:col]: warning: text" - or the tab the heading promises warnings in never had one.
            System::Text::RegularExpressions::Match^ w = System::Text::RegularExpressions::Regex::Match(line,
                "^\\s*(?<file>(?:[A-Za-z]:)?[^:\\n]+):(?<line>\\d+):(?:(?<col>\\d+):)?\\s*warning:\\s*(?<msg>.*)$");
            if (!w->Success) return false;
            named = Full(w->Groups["file"]->Value);
            said = w->Groups["msg"]->Value->Trim();
            row = Int32::Parse(w->Groups["line"]->Value);
            column = w->Groups["col"]->Success ? Int32::Parse(w->Groups["col"]->Value) : 0;
            warning = true;
        } else {
            named = Full(FromUtf8(file));
            said = FromUtf8(message);
            // c90's caret line and the assembler's say the word first: "^ warning: ...", "line 4: warning: ..."
            if (said->StartsWith("warning:")) { warning = true; said = said->Substring(8)->Trim(); }
        }
        for (int i = 0; i < Rows->Count; ++i)
            if (String::Equals(safe_cast<String^>(Rows[i]->Cells[3]->Value), said) &&
                safe_cast<String^>(Rows[i]->Cells[1]->Value) == row.ToString())
                return true;
        if (!warning) warning = line->Contains("warning") && !line->Contains("error");
        int at = Rows->Add(Leaf(named), row.ToString(), column > 0 ? column.ToString() : "", said);
        Rows[at]->Cells[3]->Style->ForeColor = warning ? System::Drawing::Color::FromArgb(150, 100, 0)
                                                       : System::Drawing::Color::FromArgb(190, 20, 20);
        files_->Add(named);
        if (!warning) ++errors_;
        return true;
    }

    void OnRow(Object^, DataGridViewCellEventArgs^ e) {
        if (e->RowIndex < 0 || files_ == nullptr || e->RowIndex >= files_->Count) return;
        int line = 0, column = 1;
        Int32::TryParse(safe_cast<String^>(Rows[e->RowIndex]->Cells[1]->Value), line);
        if (!Int32::TryParse(safe_cast<String^>(Rows[e->RowIndex]->Cells[2]->Value), column)) column = 1;
        IssueChosen(files_[e->RowIndex], line, column);
    }
};

}
