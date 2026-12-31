#ifndef EDITOR_PROJECT_H
#define EDITOR_PROJECT_H

#include <string>
#include <vector>

#include "ccs/ccsproject.h"
#include "indent.h"
#include "options.h"
#include "toolchain.h"

namespace editor {

namespace block { struct Entries; }       // block.h: the groups' entries as they go to the block and come back

// **A group's entries are what the .pro says, its files what that gives** (the design's 3.4, step 5b): an entry is
// a name or a pattern - "backend/*.cpp" - and the block, compile.dll, works out the files; White expands no
// pattern itself. Everything that shows or builds a project reads `files`. Only the load, the save and the
// project's addFile, removeFile, renameFile and moveToGroup touch `entries`. A CCS project has files alone.
struct Group {
    std::string name;
    std::vector<std::string> files;
    std::vector<std::string> entries;

    ToolchainKind toolchain;

    Group() : toolchain(ToolAuto) {}
};

struct Part {
    std::string group;
    ToolchainKind toolchain;
    Language lang;
    std::vector<std::string> sources;

    Part() : toolchain(ToolAuto), lang(LangPlain) {}
};

struct Target {
    std::string name;
    std::vector<std::string> groups;
    /*  What to pass the program when it is run. A project whose target is a
     *  tool rather than a demonstration needs something to work on - the
     *  compilerpp project is a compiler, and Run with nothing after it only
     *  ever printed that compiler's usage. Each entry is one argument,
     *  already split, so a path with a space in it stays one argument. A
     *  relative path is taken from the project's root, which is where the
     *  program is run from. */
    std::vector<std::string> args;
};

ToolchainKind toolchainOf(const Toolchain& tool, const Part& part);

class Project {
public:
    Project();
    ~Project();

    static std::string fileIn(const std::string& directory);

    static const char* suffix();

    static std::vector<std::string> projectFilesIn(const std::string& directory);

    bool load(const std::string& dir, std::string& error);
    // **Project > Import CCS project** (2026-12-24): the CCS project in a folder - or named by one of its three files -
    // read whatever .pro lies beside it and whatever settings.json's "ccs" says, as a member of the workspace it is
    // registered in, where it is, and nothing written. Open lets a .pro beside the CCS files win: that is GRIDE's own.
    bool loadCcsProject(const std::string& where, std::string& error);
    // A word on how the CCS project was opened, for the report the Console shows: a .pro beside it, a .pro not written.
    const std::string& ccsOpenNote() const { return ccsOpenNote_; }
    bool save(std::string& error);

    bool saveAs(const std::string& file, std::string& error);

    bool loaded() const { return loaded_; }
    const std::string& root() const { return root_; }

    void setRoot(const std::string& path) { root_ = path; }
    const std::string& file() const { return file_; }
    const std::string& name() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    const std::vector<Group>& groups() const { return groups_; }

    const Target& target() const { return target_; }
    bool builds() const { return !target_.groups.empty(); }
    void setTarget(const Target& target) { target_ = target; }

    bool targetSources(std::vector<std::string>& sources, Language& lang,
                       std::string& why, std::string* detail = 0) const;
    // **Run file on one source of a several-source build runs the project**: alone it links against nothing. Answers the count of sources the file is one of, or 0 when it stands alone.
    size_t runsAsProject(const std::string& file) const;

    bool targetParts(std::vector<Part>& parts, std::string& why,
                     std::string* detail = 0) const;

    ToolchainKind toolchainFor(const std::string& group) const;
    void setGroupToolchain(const std::string& group, ToolchainKind kind);

    static std::string stemOf(const std::string& leaf);

    std::string targetProgram() const;
    /*  The run arguments, as written; and resolved against the root, which
     *  is what actually reaches the program. */
    const std::vector<std::string>& targetArgs() const { return target_.args; }
    std::vector<std::string> absoluteTargetArgs() const;
    void setTargetArgs(const std::vector<std::string>& args) { target_.args = args; }
    // The program's command line as one line of text - an argument with a space in it in quotes - and back:
    // kept in the .pro, or for a CCS project in GRIDE's own state, never in CCS's files.
    std::string argumentsText() const;
    bool rememberArguments(const std::string& line, std::string& error);
    static std::vector<std::string> splitArguments(const std::string& line);
    const IndentStyle& indent() const { return indent_; }
    ToolchainKind toolchain() const { return toolchain_; }
    const std::string& arch() const { return arch_; }

    // Header directories the project's sources include from, and libraries
    // its program links, each relative to the root as written in the file
    // (an absolute one stays absolute); the second form has them resolved.
    const std::vector<std::string>& includes() const { return includes_; }
    const std::vector<std::string>& libraries() const { return libraries_; }
    void setIncludes(const std::vector<std::string>& dirs) { includes_ = dirs; }
    void setLibraries(const std::vector<std::string>& files) { libraries_ = files; }
    // names: what the entries may use (path.h); none leaves them as they are written.
    std::vector<std::string> absoluteIncludes(const path::Names* names = 0) const;
    std::vector<std::string> absoluteLibraries(const path::Names* names = 0) const;
    // The .pro's "paths", NAME and value, which its lists use as $(NAME); kept in the file as it is.
    const std::vector<std::pair<std::string, std::string> >& paths() const { return paths_; }

    // The file to open with the project, relative to the root: what the file
    // says, else the one that defines main, else the first there is. Empty
    // when the project holds no file at all.
    const std::string& openFile() const { return open_; }
    // "emulateOnly": true in the .pro - a tms6747 build with no .out, its Run the emulator's (D2).
    bool emulateOnly() const { return emulateOnly_; }
    // **Struct member alignment** (2026-12-30, Visual Studio's C/C++ > Code Generation > Struct Member Alignment): the
    // .pro's "structAlignment" - 1, 2, 4, 8 or 16 bytes, which c90 and cpp11 take as -Zp<n> (Toolchain::structAlignment).
    // 8 is the default: a .pro without the key (or with "default") is 8, and 8 is written as no key. A CCS project's is 8.
    // Set, it forgets a value the file had that is none of these (kept as written until then, for the block to say).
    int structAlignment() const { return structAlignment_; }
    void setStructAlignment(int bytes) { structAlignment_ = isStructAlignment(bytes) ? bytes : 8; structAlignmentUnread_ = false; }
    static bool isStructAlignment(int bytes) { return bytes == 1 || bytes == 2 || bytes == 4 || bytes == 8 || bytes == 16; }
    // The key's value as a .pro has it: 1 2 4 8 16 as a number, "default" or none 8; 0 for anything else - a number
    // written as text ("4") too, as compile.dll reads it (2026-12-31; it was 4 here, and the block refused to plan).
    static int structAlignmentOf(const Json& value);
    // A "structAlignment" that is none of the values, as compile.dll refuses it (2026-12-31, the alignment study's
    // questions 1 and 2): its plan error in its words, for Toolchain::structAlignmentProblem; "" for a readable value.
    std::string structAlignmentProblem() const;
    void setOpenFile(const std::string& relative) { open_ = relative; }
    std::string fileToOpen() const;
    std::string mainFile() const;

    // **Compiler Options** (options.h): per configuration, in the .pro under "options", and the
    // store every build reads while the project is open.
    const options::Store& compilerOptions() const { return options_; }
    void setCompilerOptions(const options::Store& store) { options_ = store; }

    // **A CCS project opened as it is** (ccs/ccsproject.h): read afresh at every open and every
    // build, never written - save() keeps GRIDE's own state in settings.json. What the user changes
    // in GRIDE is kept in the file beside the project, <folder>/.gride/edits.json, and laid over
    // what CCS's files say (below).
    // isCcs() says so; the rest answer what was read, with GRIDE's changes.
    bool isCcs() const { return ccs_; }
    bool treatsCAsCpp() const;        // a .c file of this project is a C++ source (Tools' option, or CCS's --cpp_default)
    // The CCS workspace the project was opened from through <workspace>/<project>.pro, or "".
    const std::string& ccsWorkspace() const { return ccsWorkspace_; }
    const ccs::Reading& ccsReading() const { return ccsReading_; }
    // The Messages lines for a configuration: the options line, then the sources line when there is one.
    std::vector<std::string> ccsReport(Configuration config) const;
    std::string ccsMapping(Configuration config) const;
    // What lnk6x is handed for this configuration; not given for a .pro project.
    TiLink tiLink(Configuration config) const;
    // The configuration settings.json remembers for this CCS project: 0 Debug, 1 Release, -1 unsaid.
    int ccsConfiguration() const;
    bool rememberConfiguration(Configuration config);
    // Reads the three CCS files again; a .pro project is left as it is. False, with the reason, when they no longer read.
    bool reloadIfCcs(std::string& error);

    // **GRIDE's own changes to a CCS project** (2026-12-17, the user's "Keep changes in workspace"; the shape the
    // three outlooks share), kept since 2026-12-18 in ONE file beside the project, <folder>/.gride/edits.json, which
    // Black, Grey and White all read and write (the block's ccsEditsFile; settings.json's "edits" are no longer read) -
    //   { "files": { "add": [...], "remove": [...] },
    //     "configurations": { "Debug": { "includes": {"add","remove"}, "defines": {"add","remove"},
    //                                    "options": { "<Compiler Options id>": "value" }, "exclude": {"add","remove"} },
    //                         "Release": { ... } } }
    // paths with '/', relative to the project's folder when inside it. CCS's list less "remove", then "add" not
    // already there; an option only where it differs from what the CCS reading gives. Kept normalised: nothing that
    // CCS already says, no empty object, no "edits" at all when nothing is changed.
    const ccs::Reading& ccsAsCcsSays() const { return ccsRaw_; }   // the reading before GRIDE's changes
    const Json& ccsEdits() const { return ccsEdits_; }
    // The Compiler Options a CCS reading gives, per configuration: what the dialog's "CCS's values" go back to.
    static options::Store ccsOptionsOf(const ccs::Reading& reading);
    // The edits replaced: normalised, written to the edits file, laid over a fresh reading of CCS's files.
    bool setCcsEdits(const Json& edits, std::string& error);
    // Whether the last setCcsEdits wrote the edits file: false when the changes were what it already held.
    bool ccsWrote() const { return ccsWrote_; }
    // The file GRIDE keeps its changes to this CCS project in, as Windows writes it: <folder>\.gride\edits.json.
    std::string ccsEditsFile() const;
    // **Changes the edits file could not take** (the review of 2026-12-17, F8): they are laid over the project all the
    // same and stay through every reload while GRIDE is open - a folder that cannot be written does not leave a CCS
    // project unchangeable - but they are not kept, which every outcome says (ccsUnkeptNote, with the path tried) until
    // a later write succeeds: the next change, or the next save of the project's state, tries again.
    bool ccsUnkept() const { return ccsUnkept_; }
    std::string ccsUnkeptNote() const;
    // What the edits file could not be taken for at the last open or reload ("" when it was taken, or is not there):
    // CCS's own values stood. Said with the report, on the Console.
    const std::string& ccsEditsProblem() const { return ccsEditsProblem_; }
    // What the writes of the edits file did since this was last asked - a file put aside as .bad, the file taken
    // away, the changes kept, or NOT kept - one line each, for the Console; taken, so said once.
    std::string takeCcsSaid() { std::string said = ccsSaid_; ccsSaid_.clear(); return said; }
    // The dialog's draft taken as the configuration options' changes (the defines as "defines").
    bool setCcsCompilerOptions(const options::Store& draft, std::string& error);
    // A configuration's include folders, absolute or relative to the folder, as the user wants them.
    bool setCcsIncludes(Configuration config, const std::vector<std::string>& dirs, std::string& error);
    std::vector<std::string> ccsIncludes(Configuration config) const;   // as built, relative where inside
    // The libraries a configuration links (Project > Libraries): CCS's - its link libraries and the .lib .a .obj lying
    // in the project - with GRIDE's changes, as the changes name them; and the list wanted, its difference from CCS's
    // kept as the configuration's "libraries" { "add", "remove" }. A bare name (libc.a) is the linker's and compares as text.
    std::vector<std::string> ccsLibraries(Configuration config) const;
    bool setCcsLibraries(Configuration config, const std::vector<std::string>& libraries, std::string& error);
    // A library file linked by every configuration, or by none (Add File, Remove on a Libraries row).
    bool setCcsLibraryEverywhere(const std::string& place, bool linked, std::string& error);
    // What a list of libraries (as the .pro or the changes name them) holds that lnk6x will refuse: per archive that is
    // there, a first object member that is not TI ELF (a COFF library) - one line each, nothing when all is well.
    std::vector<std::string> libraryWarnings(const std::vector<std::string>& libraries) const;
    // A file left out of a configuration's build, or built in it again.
    bool setCcsExcluded(const std::string& absolute, Configuration config, bool excluded, std::string& error);
    // Each change, "key\ttext": the key goes back to ccsRevert, which takes that change back ("" takes all).
    std::vector<std::string> ccsChanges() const;
    bool ccsRevert(const std::string& key, std::string& error);

    // Whether the configuration builds a file of the project (absolute): a CCS configuration's own sources, else any
    // file of a built group. What the main() mark asks.
    bool builds(const std::string& absolute, Configuration config) const;
    // A library project has no entry point: a CCS library configuration, or a .pro whose "template" is a Library.
    bool isLibrary(Configuration config) const;
    // A CCS library configuration's .lib, absolute: GRIDE's folder for the project, the configuration's name, the
    // library's (gride-ccs-MathLib/Debug/MathLib.lib); "" for any other.
    std::string libraryFile(Configuration config) const;

    void setIndent(const IndentStyle& style) { indent_ = style; indentSaid_ = true; }
    void setToolchain(ToolchainKind kind) { toolchain_ = kind; }
    void setArch(const std::string& arch) { arch_ = arch; }

    void begin(const std::string& dir, const std::string& name);

    static bool allows(const std::string& relative, std::string& why);

    std::vector<std::string> directories() const;

    void close();

    // Every group's files from its entries, asked of the block: when the project is read, after each change of its
    // entries, and when the window comes forward - a file another program put in the folder is then in the project
    // without the .pro being touched. True when a group's files are no longer what they were.
    bool resolveFiles();
    // What the last change of the project's files wrote that is worth a line (a pattern that brought more files
    // with it, a file put into "exclude", names written as patterns); empty after it is taken.
    std::string takeNote() { std::string said = note_; note_.clear(); return said; }

    void addGroup(const std::string& group);
    bool addFile(const std::string& relative, const std::string& group);
    bool removeFile(const std::string& relative);
    bool renameFile(const std::string& from, const std::string& to);
    bool moveToGroup(const std::string& relative, const std::string& group);

    size_t groupOf(const std::string& relative) const;

    std::string absolute(const std::string& relative) const;
    std::string relative(const std::string& path) const;

private:
    // the .pro's "exclude": files in no group, whatever a pattern says - what removeFile writes for a file a pattern gives
    std::vector<std::string> exclude_;
    std::string note_;
    block::Entries held() const;
    void apply(const block::Entries& answer);

    bool loaded_;
    std::string root_;
    std::string file_;
    std::string name_;
    std::vector<Group> groups_;
    Target target_;
    IndentStyle indent_;

    bool oneShalimarProgram(std::vector<std::string>& sources, std::string& why,
                            std::string* detail) const;
    ToolchainKind toolchain_;
    std::string arch_;
    std::vector<std::string> includes_;
    std::vector<std::string> libraries_;
    std::string open_;
    bool emulateOnly_ = false;
    int structAlignment_ = 8;
    bool structAlignmentUnread_ = false;   // the .pro's "structAlignment" is none of the values: left as it is
    std::string structAlignmentWritten_;   // and how the .pro writes it, for structAlignmentProblem
    // Whether the file names its own indentation; unsaid, the
    // installation's settings.json answers and nothing is written.
    bool indentSaid_ = false;
    options::Store options_;
    std::vector<std::pair<std::string, std::string> > paths_;
    // **The file as it was read** (2026-10-20): the .pro is the one format of the three outlooks, and
    // what Black and Grey keep in it beside White's keys (their configurations, language ...) is
    // written back as read.
    Json read_;
    bool ccs_ = false;
    ccs::Reading ccsReading_;     // with GRIDE's changes laid over
    ccs::Reading ccsRaw_;         // as CCS's files say it
    Json ccsEdits_;
    std::vector<std::string> ccsEditNotes_;
    bool ccsWrote_ = false;   // the last setCcsEdits wrote the edits file
    bool ccsUnkept_ = false;  // ccsEdits_ holds changes the edits file could not be written with
    std::string ccsUnkeptWhy_;    // the block's word for it: "<path> cannot be written"
    std::string ccsEditsProblem_; // the edits file could not be taken at open
    std::string ccsOpenNote_;     // how it was opened, where that is worth a line (loadCcsProject)
    std::string ccsSaid_;         // the writes' lines for the Console, '\n' between
    void writeCcsEditsFile();     // ccsEdits_ into the edits file: ccsWrote_, ccsUnkept_, ccsSaid_
    std::string ccsWorkspace_;
    bool loadCcs(const std::string& dir, std::string& error, const std::string& workspace = std::string());
    void fillFromCcs();           // ccsReading_, groups, target, includes and options from ccsRaw_ and ccsEdits_
    // A .pro of one CCS workspace project: { "ccs": { "workspace": ".", "project": "<name>" } }.
    bool loadWorkspacePro(const std::string& pro, const Json& ccs, std::string& error);
};

}

#endif
