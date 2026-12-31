// project.h - a .pro as the block reads it, the build settings of settings.json, and a project's files by
// pattern (the design's 3.2 to 3.4).
#ifndef GRIDE_COMPILE_PROJECT_H
#define GRIDE_COMPILE_PROJECT_H

#include <map>
#include <string>
#include <vector>

#include "../gride_compile.h"
#include "definitions.h"

namespace gride { namespace compile {

struct Group {
    std::string name, toolchain;      // the group's own compiler word, or ""
    Words entries;                    // names and patterns, as written
};

// A configuration as the .pro stores it; `stored` says the .pro has one - nothing is invented for one that it has
// not. Two outlooks write two forms of it (1.15, the audit's I1): Grey's "buildConfigurations" entry of the name is
// the base, and Black's "Debug|Windows" entry of "configurations" is laid over it field by field - a field of
// Black's counts where it is there and not empty (a list of blank entries is empty). An entry of Black's that holds
// only what its Properties dialog wrote unasked (Setup 1.10.36 and before) is not read: it is no choice of the project's.
struct Configuration {
    bool stored;
    std::string outDir, objDir, linkerCmd, compileFlags, linkFlags, asmFlags, outputName;
    Words includeDirs, libDirs, libs, defines;
    Words excludeFromBuild;           // the configuration's own, beside the project's (1.17: a CCS project's, per configuration)
    std::string blackEntry;           // the key of Black's entry read ("Debug|Windows"), or ""
    std::string greyEntry;            // the name of Grey's entry read ("Debug"), or ""
    Words fromBlack, fromGrey;        // the fields each form gave, as the .pro spells them, where both forms are read
    std::string optimise;             // Black's "optimise" of the entry read, which no build reads (1.15, I3)
    // 1.28: the configuration's own "structAlignment", over the project's - "" where the entry says none; a value that
    // is none of 1, 2, 4, 8, 16 and "default" in `structAlignmentWritten`, as written, which the plan refuses
    std::string structAlignment, structAlignmentWritten;
    Configuration() : stored(false) {}
};

// **What a project uses, and what it gives** (1.22, the workspace of Setup 1.10.47). One entry of "references": the
// .pro it names as written - relative to this one's folder, '/' between folders, $(NAME)s allowed - and whether the
// library it makes is linked ("link": false is build order alone). A bare string is an entry with "link" true.
struct ProjectReference {
    std::string written;
    bool link;
    ProjectReference() : link(true) {}
};

// one target's files of a prebuilt library: the key as written (x86_64-windows, Windows or Win) and the files for
// Debug and for Release - a list for both is the same files in each, and an object of one of the two serves both
struct PrebuiltFiles {
    std::string target;
    Words debug, release;
};

// one entry of "prebuilt": libraries already compiled, with their header folders
struct PrebuiltLibrary {
    std::string name;
    Words include;
    std::vector<PrebuiltFiles> files;
    // the entry for a target, by its arch, its IDE name or its folder's name; null where it names none
    const PrebuiltFiles *forTarget(const std::string &arch, const std::string &ideTarget, const std::string &folder) const;
};

struct Project {
    std::string file, folder, name, toolchain, arch, target, language;
    // "program" or "library" (1.22): the .pro's "kind", else a library where its "template" holds Library, as before;
    // `kindWritten` is a "kind" that is neither, which the build says
    std::string kind, templateName, kindWritten;
    std::vector<ProjectReference> references;
    bool exportsSaid;                 // the .pro has "exports" - an empty "include" then gives nothing
    Words exports;                    // its "exports"."include": folders relative to the project
    std::vector<PrebuiltLibrary> prebuilt;
    bool library() const { return kind == "library"; }
    Words targets;                    // Black's "targets": the ide names a project lists; with arch, what it builds for
    std::vector<Group> groups;
    Words buildGroups;                // "build.groups"; none: every group
    bool namesBuildGroups;
    Words arguments, include, libraries, exclude, excludeFromBuild, dependsOn;
    Named paths;
    bool emulateOnly;
    Json options;                     // { "debug": { id: value }, "release": {...} }
    Json configurations;              // Black's: an object keyed "Debug|Windows"
    Json buildConfigurations;         // Grey's: a list of { name, defines, flags, linkFlags, outputDir }
    Words unknownKeys;                // keys no reader of a .pro knows, "build.linkOptions" for one under "build"
    Words cAsCpp;                     // the C++ extensions where "Treat .c as .cpp" holds for this project, else none
    Words readNotes;                  // what reading it found to say: a CCS 3.x project's options GRIDE does not honour
    bool foreign;                     // read from another IDE's file (a CCS 3.x .pjt), which GRIDE never writes
    // **Struct member alignment** (1.28, Visual Studio's /Zp): "1", "2", "4", "8" or "16" - no member of a struct,
    // union or class aligned beyond that many bytes. 8 is the default: a .pro without "structAlignment", or with
    // "default", means 8, and c90 and cpp11 are given -Zp<n> only for another value. A value that is none of them is in
    // `structAlignmentWritten`, as written, and the plan refuses it.
    std::string structAlignment, structAlignmentWritten;
    Project() : exportsSaid(false), namesBuildGroups(false), emulateOnly(false), foreign(false), structAlignment("8") {}

    std::string programName() const { return target.empty() ? name : target; }
    const Group *group(const std::string &name) const;
    bool builds(const std::string &group) const;
    // `c6747CmdThere`: a file "c6747.cmd" lies in the project's folder - only then is the "linkerCmd": "c6747.cmd"
    // Black wrote unasked into every C6747 configuration the project's own
    Configuration configuration(const std::string &config, const TargetDef &target, bool c6747CmdThere = false) const;
    std::string option(const Definitions &d, const std::string &config, const std::string &id) const;
};

// a "structAlignment" value (1.28): true with `value` "1" "2" "4" "8" or "16" for 1, 2, 4, 8, 16 and "default" (8, in
// any case); false with the value as written in `written` for anything else
bool readStructAlignment(const Json &j, std::string &value, std::string &written);
// whether a .pro's "structAlignment" says the default, 8 - it is then not written (1.28, the user: "struct alignment's
// default value would be 8")
bool defaultStructAlignment(const Json &j);

// reads a .pro, or a CCS 3.x .pjt as the .pro it means; false with `problem` said when it cannot be read
// `edits`: GRIDE's own changes to a CCS 3.x project (Request::edits), "" for none
bool readProject(const std::string &file, FileSystem &fs, Project &into, std::string &problem, const std::string &edits = std::string());

// ccs3.cpp: a Code Composer Studio 3.x project (.pjt). projectText gives a .pro's text as it is and a .pjt's as the
// .pro it means, with what reading it found to say in `notes`.
bool isCcs3Project(const std::string &file);
bool ccs3AsPro(const std::string &pjt, const std::string &file, Json &pro, Words &notes, std::string &problem);
bool projectText(const std::string &file, FileSystem &fs, std::string &text, Words &notes, std::string &problem,
                 const std::string &edits = std::string());
// GRIDE's own changes to a CCS project laid over the .pro it means (1.17); false, with `problem`, when `edits` is no JSON
bool applyCcsEdits(Json &pro, const std::string &folder, const std::string &edits, Words &notes, std::string &problem);
// the file beside a CCS project that holds those changes (gride_compile.h's ccsEditsFile), through `fs`
bool readCcsEditsFrom(FileSystem &fs, const std::string &project, const std::string &name, const std::string &kind, std::string &edits,
                      std::string &problem);
bool writeCcsEditsTo(FileSystem &fs, const std::string &project, const std::string &name, const std::string &kind, const std::string &edits,
                     std::string &said, std::string &problem);

// ---- the files of a project (3.4) ----

struct ProjectFile {
    std::string path, relative, group, entry;     // absolute; relative with '/'; its group; the entry that gave it
    bool missing;                                 // a named file that is not there
    ProjectFile() : missing(false) {}
};

struct ProjectFiles {
    std::vector<ProjectFile> files;               // every group's, in order: a file is in one group only
    std::vector<Listed> listed;                   // entry by entry, for the log and the explorers
};

// `never`: folders no pattern takes from (the output and object folders)
ProjectFiles resolveFiles(const Project &p, FileSystem &fs, const Words &never);

// whether a list of names and patterns (an "exclude", an "excludeFromBuild") takes a project-relative path
bool excluded(const Words &entries, const std::string &relativePath);

// the groups with every name list written as a pattern where nothing is lost by it; as written where not
std::vector<Group> compacted(const Project &p, FileSystem &fs, const Words &never, const Definitions &d);

// ---- what an outlook writes (3.4) ----
// Each changes p.groups and p.exclude and says whether it did; `note` is one line for Output, or stays empty.
// `file` is absolute. The folders no pattern takes from are neverMatched(p).

// the project's own out and obj folders, and every stored configuration's outDir and objDir
Words neverMatched(const Project &p);

bool addFile(Project &p, FileSystem &fs, const Definitions &d, const std::string &group, const std::string &file, std::string &note);
bool removeFile(Project &p, FileSystem &fs, const std::string &file, std::string &note);
bool renameFile(Project &p, FileSystem &fs, const Definitions &d, const std::string &from, const std::string &to, std::string &note);
bool namesAsPatterns(Project &p, FileSystem &fs, const Definitions &d, std::string &note);
// ---- the build settings of settings.json (3.2) ----

struct BuildSettings {
    std::string root, include, lib, compiler, windowsRuntime, vcvars, ti, tilib;
    Words includes, libraries;
    bool askNative;
    bool cAsCpp;                      // Options' "Treat .c as .cpp in a C++ project" (1.3)
    Named paths;
    // A settings file's "compilerOptions" are what an outlook gives a project it makes, never a build's (G1); 1.16
    // drops the note every build printed of them (the audit's I17), so nothing here reads them.
    BuildSettings() : compiler("auto"), windowsRuntime("auto"), askNative(true), cAsCpp(false) {}
};

// "build.<key>" where it is there; else the old key of the outlook named, then of the other two
BuildSettings readBuildSettings(const Json &settings, const std::string &outlook);

// "Treat .c as .cpp" (1.3): where the settings say so and the project is a C++ project - its "language" where the
// .pro says one, else a project that names a C++ source - a .c file is a C++ source of it: a pattern of a C++
// extension takes it ("*.cpp" gives util.c too), and the C++ compiler compiles it. Done once, after a project is read.
void treatCAsCpp(Project &p, const BuildSettings &s, const Definitions &d);

}}

#endif
