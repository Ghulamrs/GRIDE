// context.h - what a workspace holds, and where things are on this machine: the tools, the libraries, the
// installation, Visual Studio, TI's compiler. Every question about the machine goes through the caller's
// FileSystem and Environment.
#ifndef GRIDE_COMPILE_CONTEXT_H
#define GRIDE_COMPILE_CONTEXT_H

#include "../gride_compile.h"
#include "definitions.h"
#include "project.h"

namespace gride { namespace compile {

struct WorkspaceData {
    Paths paths;
    FileSystem *fs;
    Environment *env;
    Definitions defs;
    BuildSettings settings;
    std::vector<Problem> problems;
    WorkspaceData() : fs(0), env(0) {}
};

struct VisualStudio {
    bool found;
    std::string root, msvcVersion, msvcBin, msvcLib, msvcInclude, llvmBin, kitRoot, kitVersion, kitBin;
    Words kitLibs, kitIncludes;
    VisualStudio() : found(false) {}
    Words binDirs() const;
    Words libDirs() const;
    Words includeDirs() const;
};

class Context {
public:
    explicit Context(const WorkspaceData &w);

    const Definitions &defs;
    const BuildSettings &settings;
    FileSystem &fs;
    Environment &env;
    const std::string programFolder;

    std::string expand(const std::string &text) const;            // %NAME% from the environment
    std::string installBin() const;                               // the installation's bin, or ""
    std::string installRoot() const;
    std::string installDir(const std::string &which, const std::string &named) const;
    Words searchDirs() const;                                     // beside GRIDE.exe, then the installation's bin
    const VisualStudio &visualStudio() const;
    std::string tiDir() const;                                    // TI's compiler directory, or ""

    // a tool as its lookup says; "" when it is nowhere, with every place looked in said in `looked`
    std::string findTool(const ToolDef &tool, const TargetDef *target, Words *looked) const;
    std::string findLibraryDir(const LibraryDef &lib) const;
    // the version of the program found for a tool, "" where toolchain.json names no version or interface to hold it to
    std::string versionOf(const ToolDef &tool, const std::string &program) const;

    // the newest of the names under a folder that read as versions (14.44.35207, 10.0.26100.0)
    std::string newestVersionUnder(const std::string &folder, const std::string &prefix = std::string()) const;

private:
    mutable bool lookedBin_, lookedVs_, lookedTi_;
    mutable std::string bin_, ti_;
    mutable VisualStudio vs_;
    bool hasMarker(const std::string &folder) const;
    Context(const Context &);
    Context &operator=(const Context &);
};

Plan makePlan(const WorkspaceData &w, const Request &r);

// **Compatibility by version** (1.19): a part of the toolchain as it is found - a program that answered --version, a
// library whose version line was read - with the interfaces toolchain.json says it needs and has.
struct Part {
    std::string name, version;
    const std::vector<InterfaceLevels> *needs, *has;
    Part() : needs(0), has(0) {}
};
// the version in a library: the line `name x.y - what it is` among its bytes; "" where there is none
std::string libraryVersion(FileSystem &fs, const std::string &file, const std::string &name);
// the tools of `folder` and the libraries found for it, of `arch` alone or of every target (""); those that name an
// interface and whose version can be told
std::vector<Part> partsBeside(const Context &cx, const std::string &folder, const std::string &arch);
void addLibraryParts(const Context &cx, const std::string &folder, const std::string &arch, std::vector<Part> &parts);
// the parts that do not go together, each in a sentence; `table`: every interface with each part's level, for a report
Words incompatible(const Definitions &d, const std::vector<Part> &parts, Words *table = 0);

}}

#endif
