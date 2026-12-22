#ifndef EDITOR_BLOCK_H
#define EDITOR_BLOCK_H

// block.h - White's way to the block, compile.dll (common\Common_Compilation_Design.md, step 5): the one piece of
// code that plans a build's commands for the three outlooks. The DLL plans and never runs; this runs its steps
// with White's own process runner, hands back the log the DLL lays out - the text Black and Grey print - and
// leaves White's Run, Emulate, Verify and Debug what they have always been handed: the program a build made.
//
// block.cpp is the one file of White that includes the DLL's header. The DLL is delay-loaded, so White starts
// without it: problem() says why it cannot be used, and nothing here touches it while it does.

#include <map>
#include <string>
#include <vector>

#include "compile.h"

namespace editor {
namespace block {

// Why compile.dll cannot be used, or empty: looked for once - beside GRIDE.exe, loaded, and asked its line.
const std::string& problem();
// The line this GRIDE.exe was built for: "compile 1.0 - plans GRIDE's build commands".
const char* expected();

struct Asked {
    std::string project;        // the .pro, by its full name
    Configuration config;
    std::string arch;           // x86_64-windows or tms6747
    bool rebuild;               // every step runs, whatever is up to date
    bool emulating;             // an Emulate asked for this build: it stands on its assembly alone (R5)
    std::string file;           // a source of the project: its compile alone (Preprocess File), not the build
    Asked() : config(ConfigDebug), rebuild(false), emulating(false) {}
};

// What a build of this configuration and target writes: the program the link makes (for the C6747 the .out, its
// map beside it) and the folder of its objects, where Preprocess File leaves a .pp. False when there is no plan.
bool outputs(const Asked& asked, std::string& program, std::string& objectFolder);

// The build: the plan's steps wave by wave, each asked first whether it is up to date. What comes back is what
// White's own planner gives - the program made (for the C6747 the <name>.vm of its assembly, with <name>.out
// beside it), the first error, and the log as its text.
Built build(const Asked& asked, LineSink sink = 0, void* context = 0);

// The build as a script, and nothing run or written: "DRY RUN ONLY", every command whole (the design's 5.2).
std::string dryRun(const Asked& asked);

// Where the log of this project's builds is kept: obj\<Config>\<Target>\<project>.build.log.
std::string logFile(const Asked& asked);

// Build > Clean: the folders a build of this configuration and target writes, removed; each by its full name.
std::vector<std::string> clean(const Asked& asked);

// ---- a project's files by pattern (the design's 3.4, step 5b) ----
// A group's entries are what the .pro says - names and patterns, "backend/*.cpp" - and the block says what they
// give and what a change makes of them: White expands no pattern itself. Each call is false when the block
// cannot be used, and the project then keeps to its names.
struct Entries {
    std::vector<std::string> groups;                    // the groups' names, in order
    std::vector<std::vector<std::string> > entries;     // each one's entries, as written
    std::vector<std::string> exclude;                   // the .pro's "exclude"
    bool changed;                                       // of an answer: there is something to write
    std::string note;                                   // of an answer: one line to say, or ""
    Entries() : changed(false) {}
};

// the files each group's entries give, in the groups' order, each relative to the project with '/'
bool files(const std::string& project, const Entries& held, std::vector<std::vector<std::string> >& ofGroups);
// Add File: nothing where a pattern already gives the file; the pattern of a folder no entry covers; else its name.
bool withFile(const std::string& project, const Entries& held, const std::string& group, const std::string& file, Entries& answer);
// Remove from project: a named entry is taken out; a file a pattern gives goes into "exclude".
bool withoutFile(const std::string& project, const Entries& held, const std::string& file, Entries& answer);
// A file renamed on disk: its named entry follows.
bool renamed(const std::string& project, const Entries& held, const std::string& from, const std::string& to, Entries& answer);
// A list of names, on a save: written as patterns where nothing is lost by it.
bool asPatterns(const std::string& project, const Entries& held, Entries& answer);

// toolchain.json's Compiler Options (compile 1.18), the shipped file's with the user's own over it: the rows in order,
// the tabs, and the former names -> the names now. False when the block cannot be used.
struct OptionRow {
    std::string id, tab, label, hint, control;          // control: "check" | "choice" | "text"
    std::vector<std::string> choices;
    std::string debugDefault, releaseDefault;
};
bool compilerOptions(std::vector<OptionRow>& rows, std::vector<std::string>& tabs, std::map<std::string, std::string>& aliases);

// settings.json's "paths", filled in (compile 1.13): what a CCS project's ${NAME} is looked up in
std::map<std::string, std::string> userNames();

// the first of the files that makes a project C++, or "" (compile 1.14): the one rule of the three planners
std::string cppFileOf(const std::vector<std::string>& files);

// **GRIDE's changes to a CCS project, in the file beside it** (compile 1.17, the user's "file beside the project"):
// <folder>\.gride\edits.json, shared by the three outlooks. `folder` is the CCS project's folder, `name` its name,
// `kind` "ccs7" (7.4 / 5.5). The path, as Windows writes it, for what is said.
std::string ccsEditsFile(const std::string& folder);
// The edits it holds as JSON, "" for none or no file; false, with `problem`, when the file cannot be taken (or the
// block is not there) - CCS's own values then stand.
bool readCcsEdits(const std::string& folder, const std::string& name, const std::string& kind, std::string& edits, std::string& problem);
// Written only when it would differ; taken away for none; a file that cannot be taken kept as .bad first. `said`:
// what was done, or ""; false, with `problem`, when it cannot be written.
bool writeCcsEdits(const std::string& folder, const std::string& name, const std::string& kind, const std::string& edits,
                   std::string& said, std::string& problem);

}
}

#endif
