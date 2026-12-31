// definitions.h - toolchain.json as the block reads it: the shipped file with the user's file merged over it.
// Everything a build needs to know about a tool is in that file; nothing here names a tool, a flag or a folder.
#ifndef GRIDE_COMPILE_DEFINITIONS_H
#define GRIDE_COMPILE_DEFINITIONS_H

#include <map>
#include <string>
#include <vector>

#include "json.h"
#include "text.h"

namespace gride { namespace compile {

typedef std::map<std::string, std::string> Named;

struct OperationDef {
    std::string id, args, output;
};

// **The parts' interfaces, held to each other by version** (1.19; the user, 2026-12-22: "module compatibility
// management through version numbering"). An interface is something one part writes or calls and another reads or
// provides - the assembly a compiler writes and the assembler reads, the image the linker writes and the simulator
// loads, what a link asks of the runtime library. Each has levels, 1 and up, and a level adds something to the one
// before. A part says, by its own version, the level it **needs** (what it writes or calls) and the level it **has**
// (what it reads or provides): "needs": { "c6x-image": { "1.0": 1, "1.16": 2 } } - from 1.16 on, level 2. Two parts
// go together when the one that has an interface has at least the level the other needs. A program's number may move
// freely, and only a level says what goes with what.
// **The rules are a file of their own, compatibility.json, beside toolchain.json** (1.20): the "interfaces" table,
// and under "tools" and "libraries" what each part needs and has - a page to read, where they were lines among the
// 1,300 of toolchain.json. It is laid over toolchain.json (withCompatibility below), so a toolchain.json that says
// a part's "interfaces" itself - the user's own, for a tool of the user's - is still read.
struct InterfaceDef {
    std::string id, what;
    Named levels;                                 // "2" -> what level 2 added
};

struct InterfaceLevels {
    std::string id;                               // the interface
    std::vector<std::pair<std::string, int> > since;      // a version of the part -> its level from then on
    int at(const std::string &version) const;     // the level of the newest "since" not after `version`; 0: none yet
    std::string first(int level) const;           // the oldest version with that level or more; "": none listed
};

struct ToolDef {
    std::string id, name, role, exe;
    Words languages, targets, aliases, words, installIncludeDirs, options;
    std::string lookupEnv, lookupInstallDir;
    Words lookupDirs;
    bool lookupPath, lookupVcvars;
    std::string outputEncoding, diagnostics, archFlag, includeFlag, defineFlag, responseFile;
    Named languageFlags, configFlags, asmSyntaxFlags, linkFlags;
    Named asLanguageFlags;                        // what tells it a file of another name is this language: "C++": "-xc++"
    std::map<std::string, Named> configFlagsByTarget;
    // 1.28: how it is told a project's struct member alignment, "-Zp$(Value)" (c90, cpp11); "": it is not told
    std::string structAlignmentFlag;
    Words environmentNames;                       // the variables the tool is documented to read
    std::vector<OperationDef> operations;
    // the tool's contract (1.18): what its compile writes, "assembly" or "object" ("": told from $(ObjFile), as before);
    // the command-line contract it keeps (1 is the one docs\TOOLCHAIN-FORMAT.md describes); how its version is asked, and
    // the oldest it may be and the newest tested ("": not said)
    std::string writes, versionArgs, versionMin, versionTested;
    int contract;
    std::vector<InterfaceLevels> needs, has;      // the interfaces it needs and has, by its version (1.19)
    ToolDef() : lookupPath(false), lookupVcvars(false), contract(1) {}

    bool writesObject() const;
    // the version in the line a tool answered with: its first word that starts with a digit and holds a dot
    static std::string versionIn(const std::string &line);
    std::string versionSaid(const std::string &version) const;     // it is outside min and tested, in words; else ""

    const OperationDef *operation(const std::string &id) const;
    bool takes(const std::string &language) const { return contains(languages, language); }
    bool serves(const std::string &arch) const { return targets.empty() || contains(targets, arch); }
    Words names() const;                          // exe and aliases, each also with .exe
};

struct TargetDef {
    std::string arch, ideTarget, folder, debugInfo;
    bool host, emulated;
    std::string assemblyExtension, objectExtension, programExtension, libraryDirFlag, libraryFlag;
    std::string refuseLibraryFlag;                // "/NODEFAULTLIB:" - how a link is told not to take a library
    Named roles;
    std::string runtime, linkerCommandFile;
    // 1.28: the least struct member alignment its code may be built with (its "structAlignment"."least"; 0: any) and
    // why, for the plan's error - the C6747's 8, "its loads are aligned only"
    int leastStructAlignment;
    std::string structAlignmentReason;
    TargetDef() : host(false), emulated(false), leastStructAlignment(0) {}
    std::string role(const std::string &name) const;
};

struct LibraryDef {
    std::string id, name, kind, crt, target, directory, directoryEnv, marker, when;
    Named files;                                  // "Debug" / "Release" -> the file names, blanks between them
    Words aliases, refuses;                       // refuses: libraries a link with this one must not take
    // 1.19: the name its version line starts with ("RTS6x 1.13 - ...") and the file of it that holds the line (else
    // the marker); the interfaces it needs and has, by that version
    std::string versionName, versionFile;
    std::vector<InterfaceLevels> needs, has;
    bool alias(const std::string &name) const;    // an alias may end in *
    Words filesFor(const std::string &configuration) const;
};

struct OptionDef {
    std::string id, tab, label, hint, control, flag, flagOn, flagOff, flagEach, silent, needs, environment;
    Words choices;                                // a "choice" option's values; empty: any
    Named defaults;                               // "Debug" / "Release"; "" is both
    std::string defaultFor(const std::string &configuration) const;
};

struct LanguageDef {
    std::string name, role;                       // "C", "cCompiler"
    Words extensions;                             // ".c"
};

struct LinkerCommandFileDef {
    std::string id, name, text;
};

struct VisualStudioDef {
    std::string msvcVersion, vcvars, msvcTools, hostBin, lib, include, llvmBin;
    Words defaultRoots, editions;
    std::string kitRegistryKey, kitRegistryValue, kitVersionsUnder, kitBinDir;
    Words kitRoots, kitLibDirs, kitIncludeDirs;
};

struct Definitions {
    // the installation: GRIDE installed with a bin folder, where the tools are not beside the program
    Words installRoots, installMarkers;
    std::string installBin, installInclude, installLib;

    std::vector<TargetDef> targets;
    std::vector<ToolDef> tools;
    std::vector<LibraryDef> libraries;
    std::vector<InterfaceDef> interfaces;         // 1.19
    std::vector<OptionDef> options;
    Words optionTabs;
    Named optionAliases;                      // a former name of an option -> the name it has now
    std::vector<LanguageDef> languages;
    std::vector<LinkerCommandFileDef> linkerCommandFiles;
    Words headerExtensions;
    std::string outputFolder, objectFolder;       // the patterns of "folders"
    VisualStudioDef visualStudio;
    // TI's own compiler, for the fallback link on the C6747
    Words tiRoots, tiUnder;
    std::string tiBin, tiLib, tiRuntime, tiRuntimeFallback, tiRuntimeIndex;
    Named tiCompilerDirs;

    bool userChanges;                             // the user's toolchain.json changed something

    Definitions() : userChanges(false) {}

    const TargetDef *target(const std::string &archOrIdeName) const;
    const ToolDef *tool(const std::string &id) const;
    const ToolDef *toolFor(const TargetDef &target, const std::string &role) const;
    const ToolDef *toolOfWord(const std::string &word) const;      // a .pro's "toolchain" word
    const LibraryDef *library(const std::string &id) const;
    const InterfaceDef *interfaceOf(const std::string &id) const;
    const LibraryDef *libraryOfKind(const std::string &arch, const std::string &kind, const std::string &crt = std::string()) const;
    const OptionDef *option(const std::string &id) const;
    const LanguageDef *languageOf(const std::string &path) const;  // by extension; null for a header or the unknown
    const LanguageDef *language(const std::string &name) const;
    // a file that makes a project C++ (1.12, one table since 1.14): a C++ source by its extension here, or a header of
    // C++'s own spelling - .hpp .hh .hxx .h++; a .h is either language's, and assembly neither's
    bool makesCpp(const std::string &path) const;
    bool header(const std::string &path) const;
    // a language whose compiler takes every source of a build in one run (its compile names $(Sources)): the
    // first file is then the program's own, and the order of the files is part of the project
    bool compiledAsOne(const LanguageDef &language) const;
    bool assembly(const LanguageDef &language) const { return language.role == "assembler"; }
    // the library a build takes because it has a source of that language ("when": "shalimar")
    const LibraryDef *libraryWhen(const std::string &arch, const std::string &language, const std::string &crt = std::string()) const;
    const LinkerCommandFileDef *linkerCommandFile(const std::string &id) const;
};

// objects merge field by field, anything else replaces the shipped value
Json merged(const Json &shipped, const Json &user);
// the user's file with the options it names by a former name (compilerOptions.aliases) under the names they have now
Json withOptionNames(const Json &user, const Json &shipped);

// compatibility.json laid over toolchain.json (1.20): its "interfaces" are the table's, and what it says a tool or a
// library needs and has is that part's "interfaces"; a part toolchain.json does not have is passed over
Json withCompatibility(const Json &toolchain, const Json &compatibility);

// reads the definitions; what is wrong with the file is said in `problems`. What is wrong with the compatibility
// rules alone is said in `rules` where one is given: it stops no build (1.20)
Definitions readDefinitions(const Json &root, Words &problems, Words *rules = 0);

}}

#endif
