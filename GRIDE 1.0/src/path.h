#ifndef EDITOR_PATH_H
#define EDITOR_PATH_H

#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace editor {

namespace path {

// **Every name here is UTF-8** (the window hands its names over so, Marshal.h): on Windows each is turned to UTF-16
// for the system's W functions, and an absolute name too long for MAX_PATH is handed over as \\?\C:\... A name
// that is not UTF-8 - the ANSI one std::getenv gives - is taken in the ANSI code page, as before.
// The ANSI functions read a folder named in Urdu as nothing there, and a CCS project in it as no project (the
// user's "White could not open the ccs project", 2026-12-23). From 1.10.48 the program's own name, the environment
// and the command lines White starts are UTF-8 and wide too, so a project there is built and run, and GRIDE
// installed there finds its tools (process.cpp).

// A file opened as fopen opens it, by its UTF-8 name; null where it cannot be.
std::FILE* open(const std::string& path, const char* mode);

// An environment variable's value in UTF-8; "" where it is not set.
std::string environment(const std::string& name);
// One set, in UTF-8, for this process and every program it starts - and for std::getenv, in the ANSI code page; an
// empty value takes the variable away. _putenv_s handed the UTF-8 on as if it were ANSI: a folder named in Urdu
// reached a compiler as mojibake.
void setEnvironment(const std::string& name, const std::string& value);

#ifdef _WIN32
// A UTF-8 text as UTF-16, and back: what is handed to a W function and what one hands back.
std::wstring wide(const std::string& text);
std::string utf8(const std::wstring& text);
// A name as a W function that opens a file takes it: \\?\ in front past 247 characters (see above).
std::wstring native(const std::string& path);
#endif

std::string withSlashes(const std::string& path);

std::string absolute(const std::string& path);

std::string relativeTo(const std::string& path, const std::string& base);

std::string oneName(const std::string& path);

bool same(const std::string& one, const std::string& other);

std::string parent(const std::string& path);
std::string filename(const std::string& path);
// A name's ending, in either case: a Windows name is the same file in both, so MAIN.EXE ends in ".exe" and
// X.PROJECT is a CCS project file (the user's 2026-12-10 "any such small/CAPS alternation ... taken care of").
bool endsIn(const std::string& name, const char* ending);
std::string lower(const std::string& text);
std::string join(const std::string& directory, const std::string& leaf);

bool exists(const std::string& path);
bool isDirectory(const std::string& path);

bool makeDirectories(const std::string& path);

bool rename(const std::string& from, const std::string& to);

bool remove(const std::string& path);

bool removeTree(const std::string& path);

std::string tempDir();

std::string programDirectory();
// The running program's own file, by its full name; empty where the system will not say.
std::string programFile();

std::string besideProgram(const std::string& name);

// A bare program name as PATH finds it, absolute; never the current directory. Empty if not found.
std::string onPath(const std::string& name);

std::string homeDir();

struct Entry {
    std::string name;
    bool directory;
    // a junction or a symbolic link (on Windows a reparse point that names another place - a OneDrive folder is a
    // reparse point too, and is not this): a walk that follows one into its own parent never ends
    bool link;

    Entry() : directory(false), link(false) {}
};

std::vector<Entry> entries(const std::string& directory, bool* ok = 0);

// **The names a project's lists, the shared lists and the defines may use**: $(NAME), from the .pro's
// "paths", settings.json's "paths", then GRIDE's own (the bridge's namesFor), a name in a value filled in
// too, and %VAR% after them. Names match without regard to case, and the first added stands.
class Names {
public:
    void add(const std::string& name, const std::string& value);
    // A folder: its value ends in a separator, so $(NAME)file reads as it does in Visual Studio.
    void addFolder(const std::string& name, const std::string& dir);
    std::string expand(const std::string& text) const;
    std::vector<std::string> expandAll(const std::vector<std::string>& list) const;
    // The first name nothing knows and the entry it is in; empty while every one was known.
    const std::string& unknown() const { return unknown_; }
    const std::string& unknownIn() const { return unknownIn_; }

private:
    const std::string* find(const std::string& name) const;
    std::string fill(const std::string& text, const std::string& entry, int depth) const;

    std::vector<std::pair<std::string, std::string> > table_;
    mutable std::string unknown_;
    mutable std::string unknownIn_;
};

}
}

#endif
