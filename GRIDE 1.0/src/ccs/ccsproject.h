#ifndef EDITOR_CCS_PROJECT_H
#define EDITOR_CCS_PROJECT_H

#include <map>
#include <string>
#include <vector>

#include "../toolchain.h"

namespace editor {
namespace ccs {

// **A CCS 7.4 or 5.5 project for the TMS320C6747, read as it is.** Nothing is converted and
// nothing is written: .ccsproject, .cproject and .project are read afresh on every open and every
// build, so an edit made in CCS is seen at once; what the user changes in GRIDE is kept in
// settings.json and laid over the reading (project.h, "GRIDE's own changes to a CCS project"). What of it GRIDE's own toolchain can honour is
// mapped (docs/ccs-reference/FORMAT.md, "Proposed mapping"); the rest is named, never dropped
// in silence. The switch is settings.json's "ccs": { "enabled": true, "root": "C:/ti/ccsv7" }.
struct Config {
    std::string name;                    // CCS's: Debug, Release
    Configuration which;                 // GRIDE's
    // The compiler, mapped: what Compiler Options will show for c90 and cpp11.
    std::string opt;                     // -O0, -O1 or -O2
    bool debug;                          // -g (DWARF); on tms6747 no line table is written anyway
    bool debugSaid;                      // whether CCS stored a debug model at all
    std::vector<std::string> defines;    // NAME or NAME=value, CCS's outer quotes taken off
    std::vector<std::string> undefines;
    std::vector<std::string> includes;   // absolute, macros resolved, ${CG_TOOL_ROOT}/include left out
    bool noCompress;
    bool cppDefault;                     // --cpp_default: the .c files are C++ ("Treat C files as C++ files")
    // The link, mapped: what lnk6x is handed beside the objects.
    TiLink link;
    // The sources this configuration builds: absolute, exclusions applied, .cmd files apart.
    std::vector<std::string> sources;
    std::vector<std::string> excluded;   // project-relative, as .cproject spells them (a source folder's name before)
    // .cproject's source folders (sourceEntries name="src"), project-relative: only what lies under them is built.
    // Empty for the whole project (name=""), as CCS writes it unless told otherwise.
    std::vector<std::string> sourcePaths;
    // What GRIDE cannot honour and what it decides for itself, each as cl6x would have been given it.
    std::vector<std::string> unsupported;
    std::vector<std::string> missing;    // include and library folders read and kept, that are not on this machine
    std::vector<std::string> ownInstead;
    // One line per mapped option, "cl6x -O3 -> cpp11 -O2", for the Compiler Options dialog's CCS page.
    std::vector<std::string> mapped;
    std::string prebuild, postbuild;     // as written, macros resolved; not run
    // **A library configuration** (2026-12-17, the user: "If we are compiling a ccs library project, where the settings
    // say, it is library"): .cproject's artifactExtension "lib", or a buildArtefactType ending in staticLib. GRIDE then
    // compiles and assembles as usual and archives the objects with ar6x into libraryName: no link, nothing to run.
    bool isLibrary;
    std::string libraryName;             // artifactName (${ProjName} unsaid), macros resolved, "." artifactExtension ("lib")

    Config() : which(ConfigDebug), debug(false), debugSaid(false), noCompress(false), cppDefault(false), isLibrary(false) {}
};

struct Reading {
    std::string dir;          // the project folder, absolute, slashes one way
    std::string name;         // .project's name
    std::string device;       // TMS320C67XX.TMS320C6747
    std::string family;       // C6000
    std::string ccsVersion;   // 7.4.0, or "" for 5.5
    std::string cgtVersion;   // 8.2.2, 7.4.4
    std::string cgToolRoot;   // ${CG_TOOL_ROOT} as resolved here, or ""
    std::string ccsInstall;   // ${CCS_INSTALL_ROOT}: the CCS installation (C:/ti/ccsv7), or ""
    // settings.json's "paths", filled in (compile 1.13, block::userNames): a product CCS found under C:\ti and named -
    // ${PDK_INSTALL_PATH}, ${COM_TI_..._INSTALL_DIR} - is named there once, for every project
    std::map<std::string, std::string> userNames;
    bool elf;
    std::vector<Config> configs;          // Debug first where there is one, then Release
    std::vector<std::string> linked;      // linked resources' absolute paths, files only
    std::vector<std::string> notBuilt;    // files GRIDE does not compile: .sa (left out), .lib .a .obj .o (linked, as CCS links them)
    std::map<std::string, std::string> places;   // a notBuilt file that is a linked resource: its name in the project -> where it is
    std::vector<std::string> headers;     // the folder's own headers, relative: shown and opened, never built
    std::vector<std::string> notes;       // anything else worth a line: a macro left unresolved, definitions missing
    // What White refused the project for until 2026-12-24 - another device or core, COFF, the COFF ABI, big endian -
    // with what GRIDE builds instead ("... makes ELF only - built as ELF here"): one Console line each at open.
    // The user's OMAP-L137 project is likely a CCS 5 one built COFF, and Black and Grey read such a one on.
    std::vector<std::string> readOn;
    // A library the link is handed whose first object is not TI ELF - a COFF one, which lnk6x refuses: one Console
    // line each at open, in Black's words (1.10.48), "<lib>: its member <m> is not TI ELF (a COFF library?) - ...".
    std::vector<std::string> libraryNotes;
    std::map<std::string, std::string> macros;   // build variables, per project (the first configuration's), then the workspace's
    // The workspace the project was opened from (ccsworkspace.h), or "" for a folder opened alone,
    // where WORKSPACE_LOC is taken to be the folder's parent as before.
    std::string workspace;
    std::map<std::string, std::string> pathVariables;   // the workspace's, for a linked resource's locationURI
    // .project's own <variableList> (an imported projectspec keeps PDK_INSTALL_PATH there), as written - a URI, or a
    // value naming another variable; looked up before the workspace's
    std::map<std::string, std::string> projectVariables;
    std::map<std::string, std::string> projects;        // the workspace's projects, name to folder, for ${workspace_loc:/P}
    std::vector<std::string> references;                // .project's referenced projects, which GRIDE does not build

    Reading() : elf(true) {}
    const Config* config(Configuration which) const;
};

// Whether a directory is a CCS project: .project and .ccsproject both there.
bool isProject(const std::string& dir);
// The CCS projects one and two folders below a folder (not in it), relative to it, in name order; dot folders,
// build folders and links passed over. A folder chosen a level too high is named so (2026-12-24).
std::vector<std::string> projectsBelow(const std::string& dir);
// Whether a file is one of the three CCS files, so opening one opens its folder.
bool isProjectFile(const std::string& file);

// Reads the three files. False with the reason only where nothing can be read - not a CCS project, a file that
// will not parse, no configuration at all - and the reader's word is final: no half-read project. Another device,
// COFF, the COFF ABI, big endian or another core are no refusal (2026-12-24, as Black and Grey read on): each is
// said in readOn, and the project is built with GRIDE's toolchain - ELF, little-endian, -mv6740.
// With a workspace, the project is read as a member of it: its locations and macros resolve there.
struct Workspace;
bool read(const std::string& dir, Reading& out, std::string& error, const Workspace* workspace = 0);

// The Messages line for one configuration: "CCS project K6747c (Release): 2 options not
// supported, using GRIDE's defaults: --opt_for_speed=5, -ms3; GRIDE's own instead of: ...".
std::string report(const Reading& reading, Configuration which);
// The Messages line about the sources: linked files not on this machine, kinds GRIDE does not build.
std::string sourceReport(const Reading& reading);

// The dialog's text for a configuration: every mapped option, then the two lists, then where GRIDE's own changes go.
std::string mappingText(const Reading& reading, Configuration which);

// ${ProjName}, ${PROJECT_ROOT}, ${PROJECT_LOC}, ${CG_TOOL_ROOT}, ${workspace_loc:/P/x}, a build
// variable - resolved against the reading; a macro nobody knows is left as written.
// configName, where the text is a configuration's option, gives ${ConfigName} and the folder CCS builds in.
std::string resolveMacros(const std::string& text, const Reading& reading, const std::string& configName = std::string());

// Where ${CG_TOOL_ROOT} is: under the CCS root settings.json names, the compiler directory of
// that version; else the TI compiler directory GRIDE's tms6747 builds already link against.
std::string cgToolRootFor(const std::string& ccsRoot, const std::string& cgtVersion);

}
}

#endif
