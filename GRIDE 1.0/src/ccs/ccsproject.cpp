#include "ccsproject.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <unordered_set>

#include "../block.h"
#include "../path.h"
#include "../settings.h"
#include "ccsoptions.h"
#include "ccsworkspace.h"
#include "ccsxml.h"

namespace editor {
namespace ccs {

namespace {

std::string unquoted(const std::string& s) {
    if (s.size() >= 2 && s[0] == '"' && s[s.size() - 1] == '"') return s.substr(1, s.size() - 2);
    return s;
}

// A define as cl6x is given it. CCS writes the stored text into its makefile's command line, where the shell reads
// it: \" is a quote of the value, a bare " only holds blanks together and is gone. NAME=\"text\" - the usual way to a
// string literal - arrived with its backslashes and stopped the compile; NAME="a b" arrived as a string literal where
// cl6x sees a b (the review of 2026-12-02).
std::string asTheShellReads(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size() && s[i + 1] == '"') { out += '"'; ++i; }
        else if (s[i] != '"') out += s[i];
    }
    return out;
}

bool endsWith(const std::string& s, const std::string& tail) {
    return path::endsIn(s, tail.c_str());   // in either case
}

bool rooted(const std::string& p) {
    return !p.empty() && (p[0] == '/' || p[0] == '\\' || (p.size() > 1 && p[1] == ':'));
}

// "a/Debug/../Drivers/inc" as "a/Drivers/inc"
std::string tidy(const std::string& p) {
    std::vector<std::string> parts;
    for (size_t at = 0;;) {
        size_t slash = p.find('/', at);
        std::string seg = p.substr(at, slash == std::string::npos ? std::string::npos : slash - at);
        const bool up = seg == ".." && !parts.empty() && !parts.back().empty() && parts.back() != ".." && parts.back()[parts.back().size() - 1] != ':';
        if (up) parts.pop_back();
        else if (seg != "." && !(seg.empty() && parts.size() > 1)) parts.push_back(seg);
        if (slash == std::string::npos) break;
        at = slash + 1;
    }
    std::string out;
    for (size_t i = 0; i < parts.size(); ++i) out += (i ? "/" : "") + parts[i];
    return out;
}

// A search path as CCS reads it: one not rooted is written from where CCS runs its compiler, the configuration's
// folder under the project, so "../Drivers/inc" is the project's Drivers/inc - read from the project's folder it was
// a folder beside the project, and never there. One written from the project's folder is taken so where that is the
// folder that is there.
std::string searchDir(const std::string& dir, const std::string& projectDir, const std::string& configName) {
    if (rooted(dir)) return tidy(dir);
    const std::string fromBuild = tidy(projectDir + "/" + configName + "/" + dir);
    const std::string fromProject = tidy(projectDir + "/" + dir);
    return !path::isDirectory(fromBuild) && path::isDirectory(fromProject) ? fromProject : fromBuild;
}

std::string extensionOf(const std::string& name) {
    size_t dot = name.find_last_of('.');
    return dot == std::string::npos ? std::string() : name.substr(dot + 1);
}

// What CCS's makefile would take a file for, by its extension (FORMAT.md, "Source files").
enum Kind { Compiled, Command, NotBuilt, Header, Other };
Kind kindOf(const std::string& name) {
    // by the extension whatever its case: LINK.CMD, VECTORS.ASM and X.CPP were dropped in silence, and without its
    // command file a project was linked with GRIDE's flat memory map
    std::string ext = extensionOf(name);
    for (size_t i = 0; i < ext.size(); ++i) if (ext[i] >= 'A' && ext[i] <= 'Z') ext[i] = static_cast<char>(ext[i] - 'A' + 'a');
    if (ext == "c" || ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "C" || ext == "c++") return Compiled;
    if (ext == "cmd") return Command;
    // an assembly source is built (2026-12-09, as Grey's reader since 2026-12-04): asm6x 1.5 reads TI's macros, which
    // a vectors.asm is written in, and ccs\Timer's link here lacked its vectors. Linear assembly (.sa) is cl6x's alone.
    if (ext == "asm" || ext == "s") return Compiled;
    if (ext == "sa" || ext == "lib" || ext == "a" || ext == "obj" || ext == "o") return NotBuilt;
    if (ext == "h" || ext == "hpp" || ext == "hh" || ext == "hxx") return Header;
    return Other;
}

// A library or an object, which the link takes as CCS's does (2026-12-16); linear assembly (.sa) is cl6x's alone.
// By the extension as it is written: CCS 7.4's makefile takes x.lib and x.o and leaves X.LIB alone (seen in the
// makefile it generates), and so does this - an X.LIB is shown and not linked.
bool linkable(const std::string& name) {
    const std::string ext = extensionOf(name);
    return ext == "lib" || ext == "a" || ext == "obj" || ext == "o";
}

// **The member of a library that is not TI ELF** (1.10.48, as Black's LibraryArchive::NotElfMember): lnk6x takes ELF
// objects only and names a COFF library's member at the link (toolchain\TI\LNK6x\src\archive.cpp, "the first object
// member says what the library is"). Read here as Black reads it - the symbol index, the long names and a BSD index
// passed over, the first object looked at - a member header at a time, not the whole file. "" for a file that is not
// there, not an archive, cut short, or whose first object is ELF.
std::string notElfMember(const std::string& file) {
    std::FILE* in = path::open(file, "rb");
    if (!in) return std::string();
    std::string found, longNames;
    long total = -1;
    if (std::fseek(in, 0, SEEK_END) == 0) total = std::ftell(in);
    std::fseek(in, 0, SEEK_SET);
    char magic[8];
    if (total >= 8 && std::fread(magic, 1, 8, in) == 8 && std::memcmp(magic, "!<arch>\n", 8) == 0) {
        long at = 8;
        char header[60];
        while (at + 60 <= total && std::fseek(in, at, SEEK_SET) == 0 && std::fread(header, 1, 60, in) == 60) {
            std::string name(header, 16);
            name.erase(name.find_last_not_of(' ') + 1);
            const long size = std::strtol(std::string(header + 48, 10).c_str(), 0, 10);
            const long data = at + 60;
            if (size < 0 || data + size > total) break;
            if (name == "//") {
                longNames.assign(static_cast<size_t>(size), '\0');
                if (size > 0 && std::fread(&longNames[0], 1, static_cast<size_t>(size), in) != static_cast<size_t>(size)) break;
            } else if (name != "/" && name != "/SYM64/" && name.compare(0, 9, "__.SYMDEF") != 0) {
                if (!name.empty() && name[0] == '/' && !longNames.empty()) {
                    char* end = 0;
                    const unsigned long offset = std::strtoul(name.c_str() + 1, &end, 10);
                    if (end != name.c_str() + 1 && *end == '\0' && offset < longNames.size()) {
                        const size_t stop = longNames.find_first_of("/\n", offset);
                        name = longNames.substr(offset, stop == std::string::npos ? std::string::npos : stop - offset);
                    }
                } else {
                    while (!name.empty() && name[name.size() - 1] == '/') name.erase(name.size() - 1);
                }
                unsigned char head[4] = {0, 0, 0, 0};
                const bool elf = size >= 4 && std::fread(head, 1, 4, in) == 4 &&
                                 head[0] == 0x7F && head[1] == 'E' && head[2] == 'L' && head[3] == 'F';
                if (!elf) found = name;
                break;
            }
            at = data + size + (size & 1);
        }
    }
    std::fclose(in);
    return found;
}

// A library as the link finds it: by its own name when it has a folder, else in the configuration's search paths,
// as lnk6x's -i looks; "" where it is not on this machine.
std::string libraryFound(const std::string& library, const Config& config) {
    if (library.find_first_of("/\\") != std::string::npos) return path::exists(library) ? library : std::string();
    for (size_t i = 0; i < config.link.searchPaths.size(); ++i) {
        const std::string there = path::join(config.link.searchPaths[i], library);
        if (path::exists(there) && !path::isDirectory(there)) return there;
    }
    return std::string();
}

// One option as .cproject stores it: its definition's id tail, a value, or list items.
struct Stored {
    std::string tail;
    std::string value;
    std::vector<std::string> items;
};

std::vector<Stored> optionsOf(const XmlNode& tool) {
    std::vector<Stored> out;
    std::vector<const XmlNode*> options = tool.all("option");
    for (size_t i = 0; i < options.size(); ++i) {
        Stored one;
        one.tail = idTail(options[i]->attribute("superClass", options[i]->attribute("id")));
        one.value = options[i]->attribute("value");
        std::vector<const XmlNode*> items = options[i]->all("listOptionValue");
        for (size_t k = 0; k < items.size(); ++k) one.items.push_back(items[k]->attribute("value"));
        out.push_back(one);
    }
    return out;
}

const Stored* stored(const std::vector<Stored>& list, const std::string& tail) {
    for (size_t i = 0; i < list.size(); ++i) if (list[i].tail == tail) return &list[i];
    return 0;
}

// The linker tool is the one whose superClass says so; the compiler the same. Names differ
// between versions ("C6000 Compiler" both, but the ids carry exe./library.) so the id is asked.
// A project made by hand may leave superClass out: then its id, else its name says it, as Grey's reader
// asks them (2026-12-24) - without, its options were none, and the project built with GRIDE's defaults.
const XmlNode* toolNamed(const XmlNode& toolChain, const char* word) {
    std::vector<const XmlNode*> tools = toolChain.all("tool");
    for (size_t i = 0; i < tools.size(); ++i)
        if (tools[i]->attribute("superClass").find(word) != std::string::npos) return tools[i];
    for (size_t i = 0; i < tools.size(); ++i)
        if (tools[i]->attribute("superClass").empty() && tools[i]->attribute("id").find(word) != std::string::npos) return tools[i];
    const std::string bare = path::lower(std::string(word).substr(word[0] == '.' ? 1 : 0));
    for (size_t i = 0; i < tools.size(); ++i)
        if (tools[i]->attribute("superClass").empty() && path::lower(tools[i]->attribute("name")).find(bare) != std::string::npos) return tools[i];
    return 0;
}

std::string joinedList(const std::vector<std::string>& list, const char* sep = ", ") {
    std::string out;
    for (size_t i = 0; i < list.size(); ++i) out += (i ? sep : "") + list[i];
    return out;
}

void addUnique(std::vector<std::string>& into, const std::string& one) {
    if (std::find(into.begin(), into.end(), one) == into.end()) into.push_back(one);
}

// A list that takes each name once, asked in constant time: a bigger project's sources were each looked for in
// the list of all before them, thousands of times thousands (2026-12-24).
struct UniqueList {
    std::vector<std::string>& list;
    std::unordered_set<std::string> held;
    explicit UniqueList(std::vector<std::string>& into) : list(into), held(into.begin(), into.end()) {}
    void add(const std::string& one) { if (held.insert(one).second) list.push_back(one); }
};

// The files under a folder, recursively, in name order; the build directories and the dot
// directories skipped. Relative to the project, slashes one way. A junction or a link is not
// followed - one to a folder above it never ends (a stack overflow) - but named in `passed`, and
// past 64 folders deep nothing is read.
void walk(const std::string& dir, const std::string& relative, const std::vector<std::string>& skip,
          std::vector<std::string>& into, std::vector<std::string>* passed = 0, int depth = 0) {
    if (depth > 64) { if (passed) passed->push_back(relative + " (more than 64 folders deep)"); return; }
    std::vector<path::Entry> entries = path::entries(dir);
    std::sort(entries.begin(), entries.end(), [](const path::Entry& a, const path::Entry& b) { return a.name < b.name; });
    for (size_t i = 0; i < entries.size(); ++i) {
        const std::string& name = entries[i].name;
        if (name.empty() || name[0] == '.') continue;
        std::string rel = relative.empty() ? name : relative + "/" + name;
        if (entries[i].directory) {
            if (relative.empty() && std::find(skip.begin(), skip.end(), name) != skip.end()) continue;
            if (endsWith(name, ".vm")) continue;
            if (entries[i].link) { if (passed) passed->push_back(rel); continue; }
            walk(path::join(dir, name), rel, skip, into, passed, depth + 1);
        } else {
            into.push_back(rel);
        }
    }
}

// A name a list names, or one under a folder it names; in either case, as Windows names a file.
bool excludedBy(const std::string& relative, const std::vector<std::string>& excluding) {
    const std::string name = path::lower(relative);
    for (size_t i = 0; i < excluding.size(); ++i) {
        const std::string one = path::lower(excluding[i]);
        if (one.empty()) continue;
        if (name == one) return true;
        if (name.size() > one.size() && name.compare(0, one.size(), one) == 0 && name[one.size()] == '/') return true;
    }
    return false;
}

// What a configuration does not build: what it excludes, and what lies outside its source folders.
bool leftOut(const std::string& relative, const Config& config) {
    if (excludedBy(relative, config.excluded)) return true;
    return !config.sourcePaths.empty() && !excludedBy(relative, config.sourcePaths);
}

std::vector<std::string> splitOn(const std::string& text, char sep) {
    std::vector<std::string> out;
    size_t at = 0;
    for (;;) {
        size_t next = text.find(sep, at);
        std::string one = text.substr(at, next == std::string::npos ? std::string::npos : next - at);
        if (!one.empty()) out.push_back(one);
        if (next == std::string::npos) return out;
        at = next + 1;
    }
}

// WORKSPACE_LOC: the workspace the project was opened from, else the folder's parent.
std::string workspaceDir(const Reading& reading) {
    return reading.workspace.empty() ? path::parent(reading.dir) : reading.workspace;
}

bool variableValue(const std::string& name, const Reading& reading, std::string& value, int depth);

// A path variable's value as written - a URI (file:/C:/ti/pdk%20x/packages), a path, or one naming another
// (${PARENT-1-PROJECT_LOC}/x, $%7BPROJECT_LOC%7D/x) - to a path: decoded, and the names in it filled in.
std::string variableText(const std::string& raw, const Reading& reading, int depth) {
    std::string text = raw.compare(0, 5, "file:") == 0 ? pathOfUri(raw) : percentDecoded(raw);
    std::string out;
    for (size_t at = 0; at < text.size();) {
        const size_t open = text.find("${", at), close = open == std::string::npos ? open : text.find('}', open);
        if (close == std::string::npos) { out += text.substr(at); break; }
        std::string value;
        out += text.substr(at, open - at);
        if (variableValue(text.substr(open + 2, close - open - 2), reading, value, depth + 1)) out += value;
        else out += text.substr(open, close + 1 - open);
        at = close + 1;
    }
    return path::withSlashes(out);
}

// **A path variable, as Eclipse looks one up** (2026-12-24): PROJECT_LOC, WORKSPACE_LOC, PARENT_LOC and
// PARENT-n-NAME (n folders above NAME, any name); then the project's own <variableList>, the workspace's,
// settings.json's "paths", the environment. Only PARENT-n-PROJECT_LOC and the workspace's were known, and a
// linked folder under PDK_INSTALL_PATH - an imported projectspec keeps it in .project - was nothing, in silence.
bool variableValue(const std::string& name, const Reading& reading, std::string& value, int depth) {
    if (depth > 8 || name.empty()) return false;
    if (name == "PROJECT_LOC") { value = reading.dir; return true; }
    if (name == "WORKSPACE_LOC") { value = workspaceDir(reading); return true; }
    if (name == "PARENT_LOC") { value = path::parent(reading.dir); return true; }
    if (name.compare(0, 7, "PARENT-") == 0) {
        const size_t dash = name.find('-', 7);
        if (dash != std::string::npos && dash > 7) {
            const long up = std::strtol(name.c_str() + 7, 0, 10);
            std::string base;
            if (!variableValue(name.substr(dash + 1), reading, base, depth + 1)) return false;
            for (long i = 0; i < up; ++i) base = path::parent(base);
            value = base;
            return true;
        }
    }
    std::map<std::string, std::string>::const_iterator it = reading.projectVariables.find(name);
    if (it != reading.projectVariables.end()) { value = variableText(it->second, reading, depth); return true; }
    it = reading.pathVariables.find(name);
    if (it != reading.pathVariables.end()) { value = variableText(it->second, reading, depth); return true; }
    it = reading.userNames.find(name);
    if (it != reading.userNames.end()) { value = path::withSlashes(it->second); return true; }
    const std::string set = path::environment(name);
    if (!set.empty()) { value = path::withSlashes(set); return true; }
    return false;
}

// Eclipse's locationURI: PROJECT_LOC/x, PARENT-n-PROJECT_LOC/x, WORKSPACE_LOC/x, NAME/x, ${NAME}/x, file:/...,
// %20 and the like undone. "" for a virtual folder - its children are links of their own - and for a location
// that names a variable nobody knows, which `unknown` then names.
std::string locationOf(const XmlNode& link, const Reading& reading, std::string& unknown) {
    unknown.clear();
    const XmlNode* location = link.child("location");
    if (location && !location->text.empty()) return path::withSlashes(location->text);
    const XmlNode* uri = link.child("locationURI");
    if (!uri || uri->text.empty()) return std::string();
    if (uri->text.compare(0, 8, "virtual:") == 0) return std::string();
    if (uri->text.compare(0, 5, "file:") == 0) return pathOfUri(uri->text);
    std::string text = percentDecoded(uri->text);
    if (rooted(text)) return path::withSlashes(text);
    std::string variable, rest;
    if (text.compare(0, 2, "${") == 0 && text.find('}') != std::string::npos) {
        const size_t close = text.find('}');
        variable = text.substr(2, close - 2);
        rest = text.substr(close + 1);
        while (!rest.empty() && (rest[0] == '/' || rest[0] == '\\')) rest.erase(0, 1);
    } else {
        const size_t slash = text.find('/');
        variable = text.substr(0, slash);
        rest = slash == std::string::npos ? std::string() : text.substr(slash + 1);
    }
    std::string base;
    if (!variableValue(variable, reading, base, 0)) { unknown = variable; return std::string(); }
    std::string out = resolveMacros(rest.empty() ? base : path::join(base, rest), reading);
    const size_t left = out.find("${");
    if (left != std::string::npos) {
        const size_t close = out.find('}', left);
        unknown = out.substr(left + 2, close == std::string::npos ? std::string::npos : close - left - 2);
        return std::string();
    }
    return path::withSlashes(out);
}

// A C674x by its device's name, case aside: the C6747 and C6748 and their kin, and the OMAP-L13x and DA83x / DA85x
// parts, whose DSP is one (CCS names them TMS320C67XX.OMAPL137, ...). The user's OMAP-L137 project, 2026-12-23.
bool c674xNamed(const std::string& device) {
    std::string upper = device;
    for (size_t i = 0; i < upper.size(); ++i) if (upper[i] >= 'a' && upper[i] <= 'z') upper[i] = static_cast<char>(upper[i] - 'a' + 'A');
    const char* const names[] = { "C674", "OMAPL13", "OMAP-L13", "DA83", "DA85" };
    for (size_t i = 0; i < sizeof names / sizeof names[0]; ++i) if (upper.find(names[i]) != std::string::npos) return true;
    return false;
}

// Which of GRIDE's two a configuration is, by what CCS made it from - parent "...Debug", or "...Debug.123456" for one
// copied in CCS's Manage Configurations - else by its name ("DSP_Debug", "LCDK_Release"); -1 for neither. Only a
// parent ending in .Debug or .Release, or the names themselves, were taken, and a project whose two were copies
// was "no Debug or Release configuration in .cproject" (2026-12-24).
int kindOfConfiguration(const std::string& name, const std::string& parent) {
    const std::string from = path::lower(parent), named = path::lower(name);
    const size_t debug = from.find(".debug"), release = from.find(".release");
    if (debug != std::string::npos || release != std::string::npos)
        return release == std::string::npos || (debug != std::string::npos && debug > release) ? ConfigDebug : ConfigRelease;
    if (named.find("debug") != std::string::npos) return ConfigDebug;
    if (named.find("release") != std::string::npos) return ConfigRelease;
    return -1;
}

const char* const kCgToolRootMacro = "${CG_TOOL_ROOT}";

}

const Config* Reading::config(Configuration which) const {
    for (size_t i = 0; i < configs.size(); ++i) if (configs[i].which == which) return &configs[i];
    return 0;
}

bool isProject(const std::string& dir) {
    return path::isDirectory(dir) && path::exists(path::join(dir, ".project")) &&
           path::exists(path::join(dir, ".ccsproject"));
}

namespace {
void projectsUnder(const std::string& dir, const std::string& relative, int levels, std::vector<std::string>& into) {
    std::vector<path::Entry> here = path::entries(dir);
    for (size_t i = 0; i < here.size(); ++i) {
        const std::string& name = here[i].name;
        if (!here[i].directory || here[i].link || name.empty() || name[0] == '.' || name == "Debug" || name == "Release") continue;
        const std::string inside = path::join(dir, name), named = relative.empty() ? name : relative + "/" + name;
        if (isProject(inside)) into.push_back(named);
        else if (levels > 1) projectsUnder(inside, named, levels - 1, into);
    }
}
}

std::vector<std::string> projectsBelow(const std::string& dir) {
    std::vector<std::string> out;
    projectsUnder(dir, std::string(), 2, out);
    std::sort(out.begin(), out.end());
    return out;
}

bool isProjectFile(const std::string& file) {
    std::string leaf = path::lower(path::filename(file));
    return leaf == ".project" || leaf == ".ccsproject" || leaf == ".cproject";
}

std::string cgToolRootFor(const std::string& ccsRoot, const std::string& version) {
    if (ccsRoot.empty()) return settings::ti();
    std::string compilers = path::join(path::join(path::withSlashes(ccsRoot), "tools"), "compiler");
    std::vector<path::Entry> entries = path::entries(compilers);
    std::string found;
    for (size_t i = 0; i < entries.size(); ++i) {
        if (!entries[i].directory) continue;
        if (endsWith(entries[i].name, "_" + version)) return path::join(compilers, entries[i].name);
        if (found.empty() && entries[i].name.find(version) != std::string::npos) found = path::join(compilers, entries[i].name);
    }
    if (!found.empty()) return found;
    long major = std::strtol(version.c_str(), 0, 10);
    return path::join(compilers, (major >= 8 ? "ti-cgt-c6000_" : "c6000_") + version);
}

// ${CCS_INSTALL_ROOT}: the folder above tools/compiler of ${CG_TOOL_ROOT}, else the CCS root of the settings
std::string ccsInstallFor(const std::string& ccsRoot, const std::string& cgToolRoot) {
    const std::string tool = path::withSlashes(cgToolRoot);
    size_t at = path::lower(tool).find("/tools/compiler/");
    if (at != std::string::npos && at > 0) return tool.substr(0, at);
    if (ccsRoot.empty()) return std::string();
    std::string root = path::withSlashes(ccsRoot);
    while (!root.empty() && root[root.size() - 1] == '/') root.erase(root.size() - 1);
    at = path::lower(root).find("/tools/compiler");
    return at != std::string::npos && at > 0 ? root.substr(0, at) : root;
}

// **CCS's own names** (the user's "which standard path definition be ported to the new GRIDE environment from CCS74",
// 2026-12-14), as CCS 7 defines them from where it is installed; false for a name it does not define
bool standardName(const std::string& macro, const Reading& reading, std::string& value) {
    const std::string& ccs = reading.ccsInstall;
    const std::string& cg = reading.cgToolRoot;
    if (!ccs.empty()) {
        if (macro == "CCS_INSTALL_ROOT" || macro == "CCS_INSTALL_DIR") { value = ccs; return true; }
        if (macro == "CCS_BASE_ROOT") { value = ccs + "/ccs_base"; return true; }
        if (macro == "CCS_UTILS_DIR") { value = ccs + "/utils"; return true; }
        if (macro == "TI_PRODUCTS_DIR") {
            size_t slash = ccs.find_last_of('/');
            if (slash == std::string::npos || slash == 0) return false;
            value = ccs.substr(0, slash);
            return true;
        }
    }
    if (!cg.empty()) {
        if (macro == "CG_TOOL_BIN") { value = cg + "/bin"; return true; }
        if (macro == "CG_TOOL_INCLUDE") { value = cg + "/include"; return true; }
        if (macro == "CG_TOOL_LIB") { value = cg + "/lib"; return true; }
    }
    return false;
}

// an include or library entry whose ${NAME} is still there after reading: the name, and where to give it
std::string notKnown(const std::string& what, const std::string& raw, const std::string& resolved) {
    size_t a = resolved.find("${"), b = a == std::string::npos ? a : resolved.find('}', a);
    const std::string name = a == std::string::npos || b == std::string::npos ? resolved : resolved.substr(a + 2, b - a - 2);
    return what + " " + raw + " - ${" + name + "} is a name GRIDE does not know: name it under \"paths\" in " +
           "%APPDATA%\\GRIDE\\settings.json (\"" + name + "\": \"C:/ti/...\"), and open the project again";
}

// the compiler's own folders by CCS's other names: as ${CG_TOOL_ROOT}/include and /lib are
std::string ownFolderSpelled(std::string raw) {
    // wherever it is written, as Black's and Grey's readers replace it (the review of 2026-12-14)
    const char* const from[] = { "${CG_TOOL_INCLUDE}", "${CG_TOOL_LIB}" };
    const char* const to[] = { "${CG_TOOL_ROOT}/include", "${CG_TOOL_ROOT}/lib" };
    for (int k = 0; k < 2; ++k)
        for (size_t at = raw.find(from[k]); at != std::string::npos; at = raw.find(from[k], at + std::strlen(to[k])))
            raw.replace(at, std::strlen(from[k]), to[k]);
    return raw;
}

// The macros of a name are read first: "${workspace_loc:/${ProjName}/Drivers/inc}" is how CCS itself writes a folder
// of the project (its "Workspace..." button), and the first '}' of that closes ${ProjName - read to it, the path
// named nothing and the folder was missing from the search list (the user's report, 2026-12-02).
std::string resolveMacros(const std::string& text, const Reading& reading, const std::string& configName) {
    std::string out;
    for (size_t i = 0; i < text.size();) {
        if (text[i] != '$' || i + 1 >= text.size() || text[i + 1] != '{') { out += text[i++]; continue; }
        size_t close = std::string::npos;
        int depth = 0;
        for (size_t k = i + 2; k < text.size(); ++k) {
            if (text[k] == '{' && text[k - 1] == '$') ++depth;
            else if (text[k] == '}') { if (depth == 0) { close = k; break; } --depth; }
        }
        if (close == std::string::npos) { out += text.substr(i); break; }
        std::string macro = resolveMacros(text.substr(i + 2, close - i - 2), reading, configName);
        std::string value;
        bool known = true;
        if (macro == "ProjName" || macro == "project_name") value = reading.name;
        else if (macro == "PROJECT_ROOT" || macro == "PROJECT_LOC" || macro == "ProjDirPath" || macro == "project_loc") value = reading.dir;
        else if ((macro == "ConfigName" || macro == "config_name") && !configName.empty()) value = configName;
        else if ((macro == "CWD" || macro == "PWD" || macro == "PROJECT_BUILD_DIR") && !configName.empty()) value = reading.dir + "/" + configName;
        else if (macro == "WorkspaceDirPath") value = workspaceDir(reading);
        else if (macro == "CG_TOOL_ROOT") value = reading.cgToolRoot;
        else if (macro == "CG_TOOL_CL") value = "\"" + reading.cgToolRoot + "/bin/cl6x\"";
        else if (macro == "CG_CLEAN_CMD") value = "DEL /F";
        else if (macro == "BuildArtifactFileName") value = reading.name + ".out";
        else if (macro == "BuildDirectory") value = reading.dir;
        else if (macro == "workspace_loc") value = workspaceDir(reading);
        else if (macro.compare(0, 14, "workspace_loc:") == 0 || macro.compare(0, 12, "project_loc:") == 0) {
            // ${workspace_loc:/P/x}: P is a project of the workspace, wherever its folder is.
            std::string rest = macro.substr(macro.find(':') + 1);
            if (!rest.empty() && rest[0] == '/') rest.erase(0, 1);
            size_t slash = rest.find('/');
            std::string first = rest.substr(0, slash);
            std::map<std::string, std::string>::const_iterator member = reading.projects.find(first);
            // the project itself, by its own name: its folder, whatever the folder is called and with no workspace read
            if (first == reading.name) value = slash == std::string::npos ? reading.dir : path::join(reading.dir, rest.substr(slash + 1));
            else if (member != reading.projects.end())
                value = slash == std::string::npos ? member->second : path::join(member->second, rest.substr(slash + 1));
            else value = path::join(workspaceDir(reading), rest);
        } else {
            std::map<std::string, std::string>::const_iterator it = reading.macros.find(macro);
            std::map<std::string, std::string>::const_iterator pv = reading.pathVariables.find(macro);
            std::map<std::string, std::string>::const_iterator un = reading.userNames.find(macro);
            // .project's own variables last (2026-12-24): an imported projectspec names PDK_INSTALL_PATH there
            std::map<std::string, std::string>::const_iterator own = reading.projectVariables.find(macro);
            if (it != reading.macros.end()) value = it->second;
            else if (pv != reading.pathVariables.end()) value = pv->second;
            else if (un != reading.userNames.end()) value = un->second;
            else if (own != reading.projectVariables.end()) value = variableText(own->second, reading, 0);
            else known = standardName(macro, reading, value);
        }
        if (!known) { out += "${" + macro + "}"; i = close + 1; continue; }
        out += value;
        i = close + 1;
    }
    return out;
}

namespace {

// The mapping of one configuration's stored options onto GRIDE's toolchain. Every stored option
// lands in exactly one of: mapped, GRIDE's own instead, unsupported.
void mapConfig(const XmlNode& toolChain, const std::vector<Stored>& compiler,
               const std::vector<Stored>& linker, const OptionDefs& defs, Reading& reading, Config& out) {
    const bool release = out.which == ConfigRelease;
    std::vector<std::string> seen;
    (void)toolChain;

    // -- the compiler
    for (size_t i = 0; i < compiler.size(); ++i) {
        const Stored& o = compiler[i];
        const std::string t = o.tail;
        const std::string flag = defs.spell(t, o.value, o.items);
        if (t == "compilerID.OPT_LEVEL" || t == "compilerID.OPT_LEVEL.release") {
            std::string level = enumSuffix(std::string(), o.value);
            if (level == "off" || level == "0") out.opt = "-O0";
            else if (level == "1") out.opt = "-O1";
            else if (level == "2" || level == "3") out.opt = "-O2";
            else { out.unsupported.push_back(flag); continue; }
            out.mapped.push_back(flag + " -> " + out.opt + (level == "3" ? " (cpp11 and c90 have no -O3)" : ""));
        } else if (t == "compilerID.DEBUGGING_MODEL") {
            std::string model = enumSuffix(std::string(), o.value);
            out.debug = model == "SYMDEBUG__DWARF";
            out.debugSaid = true;
            out.mapped.push_back(flag + " -> " + (out.debug ? "-g" : "no -g"));
        } else if (t == "compilerID.DEFINE") {
            for (size_t k = 0; k < o.items.size(); ++k) out.defines.push_back(asTheShellReads(o.items[k]));
            out.mapped.push_back(flag + " -> -D" + joinedList(out.defines, " -D"));
        } else if (t == "compilerID.UNDEFINE") {
            for (size_t k = 0; k < o.items.size(); ++k) out.undefines.push_back(unquoted(o.items[k]));
            out.mapped.push_back(flag + " -> -U" + joinedList(out.undefines, " -U"));
        } else if (t == "compilerID.INCLUDE_PATH") {
            std::vector<std::string> dropped;
            for (size_t k = 0; k < o.items.size(); ++k) {
                std::string raw = ownFolderSpelled(unquoted(o.items[k]));
                if (raw.compare(0, std::char_traits<char>::length(kCgToolRootMacro), kCgToolRootMacro) == 0) { dropped.push_back(raw); continue; }
                // a name GRIDE does not know (an environment variable, a product's macro) is said, not handed to the
                // compiler as a folder called ${X} under the configuration's
                const std::string resolved = path::withSlashes(resolveMacros(raw, reading, out.name));
                if (resolved.find("${") != std::string::npos) { out.unsupported.push_back(notKnown("the include path", raw, resolved) + " - not searched"); continue; }
                std::string dir = searchDir(resolved, reading.dir, out.name);
                if (!path::isDirectory(dir)) out.missing.push_back("the include path " + raw + (raw == dir ? std::string() : " = " + dir));
                addUnique(out.includes, dir);
            }
            out.mapped.push_back(flag + " -> -I" + joinedList(out.includes, " -I") +
                                 (dropped.empty() ? std::string() : " (" + joinedList(dropped) + " is the compiler's own: GRIDE's headers instead)"));
        } else if (t == "compilerID.CPP_DEFAULT") {
            out.cppDefault = o.value == "true";
            out.mapped.push_back(flag + " -> " + (out.cppDefault ? "the .c files are compiled as C++, by cpp11 -xc++" : "a .c file is C, for c90"));
        } else if (t == "compilerID.NO_COMPRESS") {
            out.noCompress = o.value == "true";
            out.mapped.push_back(flag + " -> " + (out.noCompress ? "--no_compress" : "compact instructions kept"));
        } else if (t == "compilerID.SILICON_VERSION" || t == "compilerID.ABI" || t == "compilerID.EXCEPTIONS" ||
                   t == "compilerID.RTTI" || t.compare(0, 16, "compilerID.DIAG_") == 0 ||
                   t == "compilerID.DISPLAY_ERROR_NUMBER" || t.compare(0, 19, "compilerID.PREPROC_") == 0 ||
                   t == "compilerID.OBJ_DIRECTORY" || t == "compilerID.OBJ_EXTENSION" || t == "compilerID.ASM_DIRECTORY" ||
                   t == "compilerID.TEMP_DIRECTORY" || t == "compilerID.OUTPUT_FILE" || t == "compilerID.LIST_DIRECTORY") {
            out.ownInstead.push_back(flag);
        } else {
            out.unsupported.push_back(flag);
        }
    }
    if (!stored(compiler, "compilerID.OPT_LEVEL") && !stored(compiler, "compilerID.OPT_LEVEL.release")) {
        std::string level = defs.defaultOf(release ? "compilerID.OPT_LEVEL.release" : "compilerID.OPT_LEVEL");
        if (level == "off" || level == "0") out.opt = "-O0";
        else if (level == "1") out.opt = "-O1";
        else if (level == "2" || level == "3") out.opt = "-O2";
        out.mapped.push_back(level.empty() ? "optimization not set in CCS -> GRIDE's default"
                                           : "-O" + level + " (CCS's default for " + out.name + ") -> " + out.opt);
    }

    // -g with -O: the C6747's compilers refuse the two together, and a CCS project has them often - a Release with its
    // symbols, a Debug with a level. The configuration's kind decides: Debug keeps -g and is not optimised, Release
    // keeps its level and has no -g. Said here; before, every file of the build failed (the review of 2026-12-02).
    {
        const std::string level = !out.opt.empty() ? out.opt : (release ? std::string("-O2") : std::string());
        const bool g = out.debugSaid ? out.debug : !release;
        if (g && (level == "-O1" || level == "-O2")) {
            const std::string why = ": cpp11 and c90 do not take -g with -O for the C6747 yet, and a ";
            if (!release) { out.opt = "-O0"; out.mapped.push_back("-g with " + level + " -> -g alone" + why + "Debug configuration keeps its symbols"); }
            else { out.debug = false; out.debugSaid = true; out.mapped.push_back("-g with " + level + " -> " + level + " alone" + why + "Release configuration keeps its level"); }
        }
    }

    // -- the linker
    out.link.given = true;
    for (size_t i = 0; i < linker.size(); ++i) {
        const Stored& o = linker[i];
        const std::string t = o.tail;
        const std::string flag = defs.spell(t, o.value, o.items);
        if (t == "linkerID.HEAP_SIZE") { out.link.heap = unquoted(o.value); out.mapped.push_back(flag + " -> lnk6x " + flag); }
        else if (t == "linkerID.STACK_SIZE") { out.link.stack = unquoted(o.value); out.mapped.push_back(flag + " -> lnk6x " + flag); }
        // --define=NAME[=VALUE] is lnk6x's too (1.6), for the command file's preprocessor: CCS gives an OMAP-L137 /
        // OMAP-L138 project --define=DSP_CORE=1, and its OMAPL137.cmd keeps the DSP's own memory under #ifdef DSP_CORE.
        // It was listed as not supported and left out of the link (2026-12-23). A list in CCS 7.4, one string in 5.5.
        else if (t == "linkerID.DEFINE") {
            for (size_t k = 0; k < o.items.size(); ++k) if (!unquoted(o.items[k]).empty()) addUnique(out.link.defines, unquoted(o.items[k]));
            if (o.items.empty() && !unquoted(o.value).empty()) addUnique(out.link.defines, unquoted(o.value));
            out.mapped.push_back(flag + " -> lnk6x " + flag);
        }
        else if (t == "linkerID.SEARCH_PATH") {
            std::vector<std::string> dropped;
            for (size_t k = 0; k < o.items.size(); ++k) {
                std::string raw = ownFolderSpelled(unquoted(o.items[k]));
                if (raw.compare(0, std::char_traits<char>::length(kCgToolRootMacro), kCgToolRootMacro) == 0) { dropped.push_back(raw); continue; }
                const std::string resolved = path::withSlashes(resolveMacros(raw, reading, out.name));
                if (resolved.find("${") != std::string::npos) { out.unsupported.push_back(notKnown("the library search path", raw, resolved) + " - not searched"); continue; }
                std::string dir = searchDir(resolved, reading.dir, out.name);
                if (!path::isDirectory(dir)) out.missing.push_back("the library search path " + raw + (raw == dir ? std::string() : " = " + dir));
                addUnique(out.link.searchPaths, dir);
            }
            out.mapped.push_back(flag + " -> -i " + joinedList(out.link.searchPaths, " -i ") +
                                 (dropped.empty() ? std::string() : " (" + joinedList(dropped) + " is the compiler's own: GRIDE's runtime directory instead)"));
        } else if (t == "linkerID.LIBRARY") {
            std::vector<std::string> said;
            for (size_t k = 0; k < o.items.size(); ++k) {
                std::string lib = unquoted(o.items[k]);
                // A library named by a path is read as a search path is - CCS's "Workspace..." button writes
                // "${workspace_loc:/${ProjName}/lib/dsplib.lib}", and "../lib/x.lib" is from the configuration's folder;
                // taken as written it reached lnk6x unresolved, "cannot open". A bare name is looked for in the
                // search paths, as before.
                if (lib.find("${") != std::string::npos || lib.find('/') != std::string::npos || lib.find('\\') != std::string::npos) {
                    lib = path::withSlashes(resolveMacros(lib, reading, out.name));
                    if (lib.find("${") != std::string::npos) { out.unsupported.push_back("the library " + unquoted(o.items[k]) + " - it uses a name GRIDE does not know, and is not linked"); continue; }
                    if (rooted(lib)) lib = tidy(lib);
                    else {
                        const std::string fromBuild = tidy(reading.dir + "/" + out.name + "/" + lib);
                        const std::string fromProject = tidy(reading.dir + "/" + lib);
                        lib = !path::exists(fromBuild) && path::exists(fromProject) ? fromProject : fromBuild;
                    }
                }
                if (lib == "libc.a") { said.push_back("libc.a -> rts6740_elf_eh.lib (TI's index, which LNK6x does not read)"); lib = "rts6740_elf_eh.lib"; }
                else said.push_back(lib);
                addUnique(out.link.libraries, lib);
            }
            out.mapped.push_back(flag + " -> -l " + joinedList(said, ", -l "));
        } else if (t == "linkerID.INITIALIZATION_MODEL") {
            std::string model = enumSuffix(std::string(), o.value);
            out.link.romModel = model == "RAM_MODEL" ? 0 : 1;
            out.mapped.push_back(flag + " -> lnk6x " + flag);
        } else if (t == "linkerID.Z" || t == "linkerID.MAP_FILE" || t == "linkerID.OUTPUT_FILE" || t == "linkerID.XML_LINK_INFO" ||
                   t.compare(0, 14, "linkerID.DIAG_") == 0 || t == "linkerID.DISPLAY_ERROR_NUMBER" ||
                   t == "linkerID.REREAD_LIBS" || t == "linkerID.WARN_SECTIONS") {
            out.ownInstead.push_back(flag);
        } else {
            out.unsupported.push_back(flag);
        }
    }
    if (!stored(linker, "linkerID.INITIALIZATION_MODEL")) {
        std::string model = defs.defaultOf("linkerID.INITIALIZATION_MODEL");
        if (model == "RAM_MODEL") { out.link.romModel = 0; out.mapped.push_back("--ram_model (CCS's default) -> lnk6x --ram_model"); }
        else if (model == "ROM_MODEL") { out.link.romModel = 1; out.mapped.push_back("--rom_model (CCS's default) -> lnk6x --rom_model"); }
    }
}

// A file's own options (fileInfo, CCS 7.4): what differs from the folder's is named as unsupported.
void perFileOptions(const XmlNode& fileInfo, const std::vector<Stored>& folder, const OptionDefs& defs, Config& out) {
    std::vector<const XmlNode*> tools = fileInfo.all("tool");
    std::vector<std::string> differ;
    for (size_t t = 0; t < tools.size(); ++t) {
        std::vector<Stored> own = optionsOf(*tools[t]);
        for (size_t i = 0; i < own.size(); ++i) {
            const Stored* base = stored(folder, own[i].tail);
            if (base && base->value == own[i].value && base->items == own[i].items) continue;
            differ.push_back(defs.spell(own[i].tail, own[i].value, own[i].items));
        }
    }
    if (!differ.empty())
        out.unsupported.push_back(fileInfo.attribute("resourcePath") + ": " + joinedList(differ) + " (per-file options)");
}

}

bool read(const std::string& where, Reading& out, std::string& error, const Workspace* workspace) {
    out = Reading();
    error.clear();
    std::string dir = path::withSlashes(path::absolute(where));
    if (isProjectFile(dir)) dir = path::parent(dir);
    while (!dir.empty() && dir[dir.size() - 1] == '/') dir.resize(dir.size() - 1);
    if (!isProject(dir)) {
        // which of the two is missing, or the folder itself
        const bool there = path::isDirectory(dir), project = there && path::exists(path::join(dir, ".project"));
        error = !there ? dir + " cannot be read - is it there?"
                : dir + " is not a CCS project: it has no " + (project ? ".ccsproject" : path::exists(path::join(dir, ".ccsproject")) ? ".project" : ".project and no .ccsproject");
        return false;
    }
    out.dir = dir;
    if (workspace) {
        out.workspace = workspace->dir;
        out.pathVariables = workspace->pathVariables;
        for (size_t i = 0; i < workspace->projects.size(); ++i) out.projects[workspace->projects[i].name] = workspace->projects[i].location;
    }

    XmlNode project, ccsproject, cproject;
    if (!readXmlFile(path::join(dir, ".project"), project, error)) return false;
    if (!readXmlFile(path::join(dir, ".ccsproject"), ccsproject, error)) return false;
    if (!path::exists(path::join(dir, ".cproject"))) { error = dir + ": a CCS project needs a .cproject beside .project"; return false; }
    if (!readXmlFile(path::join(dir, ".cproject"), cproject, error)) return false;

    const XmlNode* name = project.child("name");
    out.name = name ? name->text : path::filename(dir);
    if (out.name.empty()) out.name = path::filename(dir);
    // .project's own path variables, for its linked resources (and a ${NAME} nothing else knows)
    if (const XmlNode* variables = project.child("variableList")) {
        std::vector<const XmlNode*> each = variables->all("variable");
        for (size_t i = 0; i < each.size(); ++i) {
            const XmlNode* key = each[i]->child("name");
            const XmlNode* value = each[i]->child("value");
            if (key && !key->text.empty() && value) out.projectVariables[key->text] = value->text;
        }
    }

    // .project's referenced projects: CCS builds them first, and GRIDE builds one project only.
    std::vector<const XmlNode*> referenced;
    if (const XmlNode* projects = project.child("projects")) {
        referenced = projects->all("project");
        for (size_t i = 0; i < referenced.size(); ++i)
            if (!referenced[i]->text.empty()) out.references.push_back(referenced[i]->text);
    }
    for (size_t i = 0; i < out.references.size(); ++i)
        out.notes.push_back("depends on project " + out.references[i] + ", which GRIDE does not build - build it in CCS, or open it in GRIDE first");

    // .ccsproject: the device, and the compiler version ${CG_TOOL_ROOT} stands for.
    std::vector<const XmlNode*> options;
    ccsproject.find("deviceVariant", options);
    if (!options.empty()) out.device = options[0]->attribute("value");
    options.clear(); ccsproject.find("deviceFamily", options);
    if (!options.empty()) out.family = options[0]->attribute("value");
    options.clear(); ccsproject.find("codegenToolVersion", options);
    if (!options.empty()) out.cgtVersion = options[0]->attribute("value");
    options.clear(); ccsproject.find("ccsVersion", options);
    if (!options.empty()) out.ccsVersion = options[0]->attribute("value");
    options.clear(); ccsproject.find("isElfFormat", options);
    if (!options.empty()) out.elf = options[0]->attribute("value") != "false";
    // a .ccsproject that names no family (hand-made, or an older CCS's) is C6000's where its device says so
    if (out.family.empty() && (c674xNamed(out.device) || path::lower(out.device).compare(0, 8, "tms320c6") == 0)) out.family = "C6000";
    std::string endianness;
    options.clear(); ccsproject.find("deviceEndianness", options);
    if (!options.empty()) endianness = options[0]->attribute("value");

    // Only the C674x: the C6747 is what cpp11, c90, asm6x, lnk6x and vm6747 are built for. A C6000 device is one by
    // its name, or by the core every configuration read stores (the user, 2026-12-23: an OMAP-L137 / OMAP-L138
    // project was refused; CCS names it "TMS320C67XX.OMAPL137", its DSP is a C674x and it stores -mv6740) - so the
    // note for a C6000 device named otherwise waits for the configurations, below.
    // Named as one, a configuration storing no core is built for -mv6740 with a note: it was refused (2026-12-24).
    // None of these refuses the project any more (2026-12-24): as Black and Grey, White says each in readOn - with
    // what is built instead - and reads on. The user's OMAP-L137 project is likely a CCS 5 one built COFF, which was
    // declined outright here and opened in Black and Grey.
    const std::string asElf = " - built as ELF here";
    const std::string asLittle = " - built little-endian here";
    std::string otherDevice;
    bool everyCore = true;      // every configuration read stores -mv6740: a C6000 device named otherwise is one then
    if (out.family != "C6000" || !c674xNamed(out.device)) {
        otherDevice = out.name + " is for " + (out.device.empty() ? "an unnamed device" : out.device) +
                      (out.family.empty() ? "" : " (" + out.family + ")") + ", and GRIDE builds only C6000 C674x/C6747 projects" +
                      " - built for the C674x (-mv6740) here";
        if (out.family != "C6000") { out.readOn.push_back(otherDevice); otherDevice.clear(); }
    }
    const size_t otherDeviceAt = out.readOn.size();
    if (!out.elf) out.readOn.push_back(out.name + " builds COFF, and GRIDE's C6000 toolchain makes ELF only" + asElf);
    if (endianness == "big") out.readOn.push_back(out.name + " is big-endian, and GRIDE's C6000 toolchain is little-endian only" + asLittle);

    out.cgToolRoot = path::withSlashes(cgToolRootFor(settings::ccsRoot(), out.cgtVersion));
    out.ccsInstall = ccsInstallFor(settings::ccsRoot(), out.cgToolRoot);
    out.userNames = block::userNames();      // settings.json's "paths", read again for each project

    OptionDefs defs;
    std::string why;
    if (!defs.load(out.cgtVersion, why)) out.notes.push_back(why + "; options CCS left unstored take GRIDE's defaults");

    // .cproject: one cconfiguration per build configuration. Which is GRIDE's Debug and which its Release is decided
    // first (kindOfConfiguration); a slot none fills takes the first left over, in the file's order, with a note - a
    // project of copied configurations was refused for having "no Debug or Release" (2026-12-24).
    std::vector<const XmlNode*> cconfigurations;
    cproject.find("cconfiguration", cconfigurations);
    std::vector<std::string> configNames;
    std::vector<const XmlNode*> configurations;   // per cconfiguration, its configuration (null where there is none)
    std::vector<int> kinds;
    for (size_t c = 0; c < cconfigurations.size(); ++c) {
        std::vector<const XmlNode*> found;
        cconfigurations[c]->find("configuration", found);
        configurations.push_back(found.empty() ? 0 : found[0]);
        kinds.push_back(found.empty() ? -1 : kindOfConfiguration(found[0]->attribute("name"), found[0]->attribute("parent")));
        if (!found.empty()) configNames.push_back(found[0]->attribute("name"));
    }
    const char* const kSlot[2] = { "Debug", "Release" };
    int taken[2] = { -1, -1 };
    for (size_t c = 0; c < configurations.size(); ++c)
        if (configurations[c] && kinds[c] >= 0 && taken[kinds[c]] < 0) taken[kinds[c]] = static_cast<int>(c);
    for (int k = 0; k < 2; ++k) {
        if (taken[k] >= 0) continue;
        for (size_t c = 0; c < configurations.size() && taken[k] < 0; ++c) {
            if (!configurations[c] || static_cast<int>(c) == taken[0] || static_cast<int>(c) == taken[1]) continue;
            taken[k] = static_cast<int>(c);
            const std::string theName = configurations[c]->attribute("name");
            const std::string slot = kSlot[k];
            out.notes.push_back("configuration " + theName + " is built as GRIDE's " + slot + ": the project has no " + slot +
                                " configuration of its own" +
                                (kinds[c] >= 0 ? " (CCS made " + theName + " from " + kSlot[kinds[c]] + ")" : ""));
        }
    }
    for (size_t c = 0; c < configurations.size(); ++c) {
        if (!configurations[c] || static_cast<int>(c) == taken[0] || static_cast<int>(c) == taken[1]) continue;
        const std::string theName = configurations[c]->attribute("name");
        if (kinds[c] < 0) out.notes.push_back("configuration " + theName + " is neither Debug nor Release, and GRIDE builds those two");
        else out.notes.push_back("configuration " + theName + " is a second " + kSlot[kinds[c]] + " one, and the first is taken");
    }
    for (size_t c = 0; c < cconfigurations.size(); ++c) {
        if (static_cast<int>(c) != taken[0] && static_cast<int>(c) != taken[1]) continue;
        std::vector<const XmlNode*> found;
        const XmlNode& configuration = *configurations[c];
        Config config;
        config.name = configuration.attribute("name");
        config.which = static_cast<int>(c) == taken[0] ? ConfigDebug : ConfigRelease;
        // one named otherwise than plainly - "DSP_Debug", a copy "...Debug.123456" - said which of the two it is
        if (kinds[c] == config.which && config.name != kSlot[config.which])
            out.notes.push_back("configuration " + config.name + " is built as GRIDE's " + kSlot[config.which]);

        // Build variables: per configuration in the file, one set here, the first's kept.
        std::vector<const XmlNode*> macros;
        cconfigurations[c]->find("stringMacro", macros);
        for (size_t m = 0; m < macros.size(); ++m)
            if (out.macros.find(macros[m]->attribute("name")) == out.macros.end())
                out.macros[macros[m]->attribute("name")] = macros[m]->attribute("value");
        // The workspace's build macros, for the names this project does not define itself.
        if (workspace)
            for (std::map<std::string, std::string>::const_iterator it = workspace->macros.begin(); it != workspace->macros.end(); ++it)
                if (out.macros.find(it->first) == out.macros.end()) out.macros[it->first] = it->second;
        config.prebuild = resolveMacros(configuration.attribute("prebuildStep"), out);
        config.postbuild = resolveMacros(configuration.attribute("postbuildStep"), out);
        // GRIDE runs neither: named with what is not honoured, where they were read and dropped without a word - a
        // post-build step makes the flash image, a pre-build one a header the sources include
        if (config.prebuild.find_first_not_of(" \t\r\n") != std::string::npos) config.unsupported.push_back("the pre-build step (GRIDE does not run it): " + config.prebuild);
        if (config.postbuild.find_first_not_of(" \t\r\n") != std::string::npos) config.unsupported.push_back("the post-build step (GRIDE does not run it): " + config.postbuild);

        // A library configuration (2026-12-17): artifactExtension "lib", or a buildArtefactType ending in staticLib,
        // case aside. Its objects are archived into ${ProjName}.lib (artifactName and artifactExtension, as CCS names it).
        {
            const std::string extension = configuration.attribute("artifactExtension");
            const std::string kind = path::lower(configuration.attribute("buildArtefactType"));
            config.isLibrary = path::lower(extension) == "lib" || endsWith(kind, "staticlib");
            if (config.isLibrary) {
                std::string stem = configuration.attribute("artifactName");
                if (stem.find_first_not_of(" \t") == std::string::npos) stem = "${ProjName}";
                config.libraryName = resolveMacros(stem, out, config.name) + "." + (extension.empty() ? std::string("lib") : extension);
            }
        }

        found.clear();
        configuration.find("toolChain", found);
        if (found.empty()) { out.notes.push_back("configuration " + config.name + " has no toolChain"); continue; }
        const XmlNode& toolChain = *found[0];
        std::vector<Stored> chain = optionsOf(toolChain);
        bool saidBig = false;     // the configuration says big-endian in its tags: its BIG_ENDIAN adds nothing
        if (const Stored* tags = stored(chain, "core.OPT_TAGS"))
            for (size_t k = 0; k < tags->items.size(); ++k) {
                const std::string& tag = tags->items[k];
                // said once: where .ccsproject says it for the whole project, the configuration's tag adds nothing
                if (tag == "OUTPUT_FORMAT=COFF" && out.elf)
                    out.readOn.push_back(out.name + " (" + config.name + ") builds COFF, and GRIDE's C6000 toolchain makes ELF only" + asElf);
                if (tag == "DEVICE_ENDIANNESS=big") {
                    if (endianness != "big") out.readOn.push_back(out.name + " (" + config.name + ") is big-endian, and GRIDE's C6000 toolchain is little-endian only" + asLittle);
                    saidBig = true;
                }
                // a library is built as one (ar6x), so its OUTPUT_TYPE=staticLibrary is no difference worth a note
                if (tag.compare(0, 12, "OUTPUT_TYPE=") == 0 && tag != "OUTPUT_TYPE=executable" && !config.isLibrary)
                    out.notes.push_back(config.name + " builds " + tag.substr(12) + ", and GRIDE builds an executable of it");
            }

        const XmlNode* compilerTool = toolNamed(toolChain, ".compiler");
        const XmlNode* linkerTool = toolNamed(toolChain, ".linker");
        std::vector<Stored> compiler = compilerTool ? optionsOf(*compilerTool) : std::vector<Stored>();
        std::vector<Stored> linker = linkerTool ? optionsOf(*linkerTool) : std::vector<Stored>();
        const Stored* silicon = stored(compiler, "compilerID.SILICON_VERSION");
        // CCS stores the core as a string; one written enumerated - com.ti...SILICON_VERSION.6740 - means its suffix, as
        // Grey reads it: compared whole, it was "built for -mvcom.ti..." and refused (2026-12-24)
        const std::string core = !silicon ? std::string()
                                 : silicon->value.compare(0, 7, "com.ti.") == 0 ? enumSuffix(std::string(), silicon->value) : silicon->value;
        if (core != "6740") everyCore = false;
        if (!core.empty() && core != "6740")
            out.readOn.push_back(out.name + " (" + config.name + ") is built for -mv" + core +
                                 ", and GRIDE's C6000 toolchain is the C674x's (-mv6740) - built for -mv6740 here");
        // one named for the C674x otherwise than C674 (an OMAP-L137, a DA850) and storing no core: built for its DSP, said
        // (a device not named for the C674x is said once, as another device, after the configurations)
        if (core.empty() && otherDevice.empty() && out.family == "C6000" && out.device.find("C674") == std::string::npos)
            out.notes.push_back("configuration " + config.name + " stores no core, and is built for the C674x's -mv6740 - the DSP of " + out.device);
        if (const Stored* abi = stored(compiler, "compilerID.ABI"))
            if (enumSuffix(std::string(), abi->value) == "coffabi")
                out.readOn.push_back(out.name + " (" + config.name + ") uses the COFF ABI, and GRIDE's C6000 toolchain makes ELF only" + asElf);
        if (const Stored* big = stored(compiler, "compilerID.BIG_ENDIAN"))
            if (big->value == "true" && endianness != "big" && !saidBig)
                out.readOn.push_back(out.name + " (" + config.name + ") is big-endian, and GRIDE's C6000 toolchain is little-endian only" + asLittle);

        mapConfig(toolChain, compiler, linker, defs, out, config);

        found.clear();
        configuration.find("fileInfo", found);
        for (size_t f = 0; f < found.size(); ++f) perFileOptions(*found[f], compiler, defs, config);

        // The source folders and what each leaves out (2026-12-24): an entry's "excluding" is under the entry's own name
        // (name="src" excluding="old" is src/old), and with no entry for the whole project (name="") only what lies under
        // the entries' folders is built. The name was not read: src's exclusions named nothing, and all was built.
        found.clear();
        configuration.find("sourceEntries", found);
        bool whole = found.empty();
        for (size_t s = 0; s < found.size(); ++s) {
            std::vector<const XmlNode*> entries = found[s]->all("entry");
            if (entries.empty()) whole = true;
            for (size_t e = 0; e < entries.size(); ++e) {
                const std::string kind = entries[e]->attribute("kind");
                if (!kind.empty() && kind != "sourcePath") continue;
                std::string folder = path::withSlashes(entries[e]->attribute("name"));
                // a workspace path, /<project>/src, is the project's src
                if (!folder.empty() && folder[0] == '/') {
                    folder.erase(0, 1);
                    if (folder == out.name) folder.clear();
                    else if (folder.compare(0, out.name.size() + 1, out.name + "/") == 0) folder.erase(0, out.name.size() + 1);
                }
                while (!folder.empty() && folder[folder.size() - 1] == '/') folder.erase(folder.size() - 1);
                if (folder.empty()) whole = true;
                else config.sourcePaths.push_back(folder);
                std::vector<std::string> names = splitOn(entries[e]->attribute("excluding"), '|');
                for (size_t n = 0; n < names.size(); ++n)
                    config.excluded.push_back((folder.empty() ? std::string() : folder + "/") + path::withSlashes(names[n]));
            }
        }
        if (whole) config.sourcePaths.clear();
        out.configs.push_back(config);
    }
    // a C6000 device named otherwise than for the C674x, where a configuration does not store -mv6740 itself: said
    // first, before COFF and the rest, as Grey says it
    if (!otherDevice.empty() && !everyCore) out.readOn.insert(out.readOn.begin() + static_cast<std::ptrdiff_t>(otherDeviceAt), otherDevice);
    if (out.configs.empty()) {
        error = out.name + ": no configuration GRIDE can build in .cproject" +
                (configNames.empty() ? std::string(" - it has none") : " (" + joinedList(configNames) + ": none has a toolChain)");
        return false;
    }
    std::sort(out.configs.begin(), out.configs.end(), [](const Config& a, const Config& b) { return a.which < b.which; });

    // The sources: every file in the folder by extension, plus the linked ones, minus each
    // configuration's exclusions. The build directories are the configurations' own names.
    // .project: the linked resources - a file, or a folder walked like the project's own. After the configurations,
    // so that a linked folder every one of them leaves out - a whole PDK, say - is not walked at all (2026-12-24);
    // one that is not there, or whose place names a variable nobody knows, is said (it was nothing, in silence).
    std::vector<const XmlNode*> links;
    project.find("link", links);
    std::vector<std::pair<std::string, std::string> > linkedFiles;   // project-relative name, absolute
    std::vector<std::string> passed;                                 // links in the folders, not followed
    for (size_t i = 0; i < links.size(); ++i) {
        const XmlNode* linkName = links[i]->child("name");
        const XmlNode* type = links[i]->child("type");
        if (!linkName || linkName->text.empty()) continue;
        const bool folder = type && type->text == "2";
        const std::string what = std::string(folder ? "linked folder " : "linked file ") + linkName->text;
        std::string unknown;
        const std::string location = locationOf(*links[i], out, unknown);
        if (!unknown.empty()) {
            out.notes.push_back(what + " uses ${" + unknown + "}, a name GRIDE does not know - name it under \"paths\" in " +
                                "%APPDATA%\\GRIDE\\settings.json (\"" + unknown + "\": \"C:/ti/...\"), and open the project again; " +
                                (folder ? "its files are" : "it is") + " not built");
            continue;
        }
        if (location.empty()) continue;   // a virtual folder: its children are links of their own
        if (folder) {
            bool everywhere = true;
            for (size_t c = 0; c < out.configs.size(); ++c) if (!leftOut(linkName->text, out.configs[c])) everywhere = false;
            if (everywhere) continue;
            if (!path::isDirectory(location)) { out.notes.push_back(what + " = " + location + " is not on this machine: its files are not built"); continue; }
            std::vector<std::string> inside, through;
            walk(location, std::string(), std::vector<std::string>(), inside, &through);
            for (size_t k = 0; k < inside.size(); ++k)
                linkedFiles.push_back(std::make_pair(linkName->text + "/" + inside[k], path::join(location, inside[k])));
            for (size_t k = 0; k < through.size(); ++k) passed.push_back(linkName->text + "/" + through[k]);
        } else {
            linkedFiles.push_back(std::make_pair(linkName->text, location));
        }
    }
    for (size_t i = 0; i < linkedFiles.size(); ++i) out.linked.push_back(linkedFiles[i].second);

    std::vector<std::string> under;
    walk(dir, std::string(), configNames, under, &passed);
    if (!passed.empty())
        out.notes.push_back("not looked into - a junction or a link to another folder (one into its own parent never ends), or too deep: " +
                            joinedList(passed) + "; link such a folder in CCS (a linked resource) to have its files built");
    std::vector<std::pair<std::string, std::string> > candidates;   // relative, absolute
    for (size_t i = 0; i < under.size(); ++i) candidates.push_back(std::make_pair(under[i], path::join(dir, under[i])));
    for (size_t i = 0; i < linkedFiles.size(); ++i) candidates.push_back(linkedFiles[i]);
    UniqueList notBuilt(out.notBuilt), headers(out.headers);
    std::vector<UniqueList> sources, commands;
    for (size_t c = 0; c < out.configs.size(); ++c) {
        sources.push_back(UniqueList(out.configs[c].sources));
        commands.push_back(UniqueList(out.configs[c].link.cmdFiles));
    }
    std::vector<std::string> rtsc;
    for (size_t i = 0; i < candidates.size(); ++i) {
        Kind kind = kindOf(candidates[i].first);
        if (kind == NotBuilt) {
            // a linked resource is known by its name in the project (exclusions name it so) and lies elsewhere
            notBuilt.add(candidates[i].first);
            if (i >= under.size()) out.places[candidates[i].first] = candidates[i].second;
            continue;
        }
        // A header of the folder's own is listed to be opened; one linked from elsewhere is reached by #include.
        if (kind == Header) { if (i < under.size()) headers.add(candidates[i].first); continue; }
        // an RTSC configuration (app.cfg): XDCtools makes a linker command file and compiler options of it in CCS's
        // build, and GRIDE does not run XDCtools - said, where it was passed over in silence
        if (kind == Other && endsWith(candidates[i].first, ".cfg")) {
            bool built = false;
            for (size_t c = 0; c < out.configs.size(); ++c) if (!leftOut(candidates[i].first, out.configs[c])) built = true;
            if (built) rtsc.push_back(candidates[i].first);
        }
        if (kind == Other) continue;
        for (size_t c = 0; c < out.configs.size(); ++c) {
            if (leftOut(candidates[i].first, out.configs[c])) continue;
            if (kind == Command) commands[c].add(candidates[i].second);
            else sources[c].add(candidates[i].second);
        }
    }
    if (!rtsc.empty())
        out.notes.push_back(joinedList(rtsc) + (rtsc.size() == 1 ? " is an RTSC configuration" : " are RTSC configurations") +
                            ", and GRIDE does not run XDCtools: the linker command file and compiler options CCS's build makes of " +
                            (rtsc.size() == 1 ? "it" : "them") + " (configPkg's linker.cmd, compiler.opt) are missing - SYS/BIOS and the "
                            "other RTSC packages are not linked");
    // A library or an object lying in the project is linked, as CCS hands every one to its linker: none was, and a project
    // whose code was in its own libraries stopped at lnk6x with their names unresolved (2026-12-16). In the order of the
    // makefile CCS 7.4 generates (read off its link line): the objects, then the .lib files - each kind the folder's own
    // first, then its subfolders', then the linked resources - all before the options' libraries, and the .a files after
    // them. Before matters: a project's library that replaces a function of the runtime is searched first, as TI's linker
    // searches it; they were added after libc.a (the review of 2026-12-16). Left out: a file or a folder the configuration
    // excludes, and a file its options name already. Two files of one name in two folders are both linked, as CCS links
    // both: the test for a name already there ran over what it had itself added, and dropped the second.
    for (size_t c = 0; c < out.configs.size(); ++c) {
        Config& config = out.configs[c];
        std::vector<std::string> before, after;
        for (int kind = 0; kind < 3; ++kind)
            for (int where = 0; where < 3; ++where)
                for (size_t i = 0; i < out.notBuilt.size(); ++i) {
                    const std::string& name = out.notBuilt[i];
                    if (!linkable(name)) continue;
                    const std::string ext = extensionOf(name);
                    if ((ext == "obj" || ext == "o" ? 0 : ext == "lib" ? 1 : 2) != kind) continue;
                    std::map<std::string, std::string>::const_iterator place = out.places.find(name);
                    if ((place != out.places.end() ? 2 : name.find('/') != std::string::npos ? 1 : 0) != where) continue;
                    if (leftOut(name, config)) continue;
                    bool named = false;
                    for (size_t l = 0; l < config.link.libraries.size(); ++l)
                        if (path::lower(path::filename(config.link.libraries[l])) == path::lower(path::filename(name))) named = true;
                    if (!named) (kind == 2 ? after : before).push_back(place != out.places.end() ? place->second : path::join(dir, name));
                }
        before.insert(before.end(), config.link.libraries.begin(), config.link.libraries.end());
        before.insert(before.end(), after.begin(), after.end());
        config.link.libraries.swap(before);
    }
    // A library lnk6x would refuse - a COFF one, TI's rts6740.lib of CCS 5 say - is said at open, in Black's words,
    // and not first at the link in lnk6x's (1.10.48). Each once, whichever configurations link it.
    std::set<std::string> looked;
    for (size_t c = 0; c < out.configs.size(); ++c) {
        const Config& config = out.configs[c];
        for (size_t l = 0; l < config.link.libraries.size(); ++l) {
            const std::string& library = config.link.libraries[l];
            if (!path::endsIn(library, ".lib") && !path::endsIn(library, ".a")) continue;   // in either case, as Black
            const std::string file = libraryFound(library, config);
            if (file.empty() || !looked.insert(path::oneName(file)).second) continue;
            const std::string member = notElfMember(file);
            if (!member.empty())
                out.libraryNotes.push_back(library + ": its member " + member + " is not TI ELF (a COFF library?) - lnk6x refuses it; "
                                           "rebuild it with cl6x --abi=eabi or from its sources");
        }
    }
    return true;
}

std::string report(const Reading& reading, Configuration which) {
    const Config* config = reading.config(which);
    std::string head = "CCS project " + reading.name;
    if (!config) return head + ": no " + configName(which) + " configuration in it";
    head += " (" + config->name + "): ";
    std::string said;
    if (config->unsupported.empty()) said = "no unsupported options";
    else said = std::to_string(config->unsupported.size()) + (config->unsupported.size() == 1 ? " option" : " options") +
                " not supported, using GRIDE's defaults: " + joinedList(config->unsupported);
    if (!config->ownInstead.empty()) said += "; GRIDE's own instead of: " + joinedList(config->ownInstead);
    if (!config->missing.empty())
        said += "; WARNING - " + std::to_string(config->missing.size()) + (config->missing.size() == 1 ? " folder is" : " folders are") +
                " not on this machine, and what " + (config->missing.size() == 1 ? "it" : "they") + " would hold will not be found: " + joinedList(config->missing);
    return head + said;
}

std::string sourceReport(const Reading& reading) {
    std::vector<std::string> gone;
    for (size_t i = 0; i < reading.linked.size(); ++i)
        if (!path::exists(reading.linked[i])) gone.push_back(reading.linked[i]);
    std::string said;
    if (!gone.empty()) said += "linked " + std::string(gone.size() == 1 ? "file" : "files") + " not on this machine: " + joinedList(gone);
    // a library or an object lying in the project is linked, as CCS links it; linear assembly is cl6x's alone
    std::vector<std::string> linkedHere, notBuilt;
    // one a configuration excludes is said so, and one every configuration excludes is not linked at all
    for (size_t i = 0; i < reading.notBuilt.size(); ++i) {
        const std::string& name = reading.notBuilt[i];
        if (!linkable(name)) { notBuilt.push_back(name); continue; }
        std::vector<std::string> without;
        for (size_t c = 0; c < reading.configs.size(); ++c)
            if (leftOut(name, reading.configs[c])) without.push_back(reading.configs[c].name);
        if (without.empty()) linkedHere.push_back(name);
        else if (without.size() < reading.configs.size()) linkedHere.push_back(name + " (not in " + joinedList(without) + ")");
    }
    if (!linkedHere.empty()) said += (said.empty() ? "" : "; ") + std::string("linked as CCS links them: ") + joinedList(linkedHere);
    if (!notBuilt.empty()) said += (said.empty() ? "" : "; ") + std::string("not built by GRIDE: ") + joinedList(notBuilt);
    for (size_t i = 0; i < reading.notes.size(); ++i) said += (said.empty() ? "" : "; ") + reading.notes[i];
    return said.empty() ? said : "CCS project " + reading.name + ": " + said;
}

std::string mappingText(const Reading& reading, Configuration which) {
    const Config* config = reading.config(which);
    std::string text = "CCS project " + reading.name + ", read from " + reading.dir + "\n";
    text += "device " + reading.device + ", compiler " + reading.cgtVersion + (reading.ccsVersion.empty() ? " (CCS 5.5)" : " (CCS " + reading.ccsVersion + ")") + "\n";
    text += "${CCS_INSTALL_ROOT} = " + (reading.ccsInstall.empty() ? std::string("(no CCS installation named in GRIDE's settings)") : reading.ccsInstall) +
            ", ${CG_TOOL_ROOT} = " + (reading.cgToolRoot.empty() ? std::string("(none)") : reading.cgToolRoot) + "\n";
    if (!reading.userNames.empty()) {
        text += "names of settings.json's \"paths\":";
        for (std::map<std::string, std::string>::const_iterator it = reading.userNames.begin(); it != reading.userNames.end(); ++it)
            text += (it == reading.userNames.begin() ? " ${" : ", ${") + it->first + "} = " + it->second;
        text += "\n";
    }
    for (size_t i = 0; i < reading.readOn.size(); ++i) text += "read on: " + reading.readOn[i] + "\n";
    if (!config) return text + "no " + configName(which) + " configuration\n";
    if (config->isLibrary)
        text += "\n" + config->name + " builds a library, " + config->libraryName + ": GRIDE compiles and assembles its sources and archives the\n"
                "objects with ar6x - nothing is linked, and there is nothing to run\n";
    text += "\n" + config->name + " - what CCS set, and what GRIDE builds with:\n";
    for (size_t i = 0; i < config->mapped.size(); ++i) text += "  " + config->mapped[i] + "\n";
    if (!config->link.cmdFiles.empty()) text += "  linker command file: " + joinedList(config->link.cmdFiles) + "\n";
    // lnk6x reads one command file, where TI's linker reads them all: said, not left to be found out
    if (config->link.cmdFiles.size() > 1) text += "  [only " + path::filename(config->link.cmdFiles[0]) + " is linked: lnk6x reads one command file - put the MEMORY and SECTIONS of the others into it]\n";
    if (!config->missing.empty()) {
        text += "\nnot on this machine - kept, but what they would hold will not be found:\n";
        for (size_t i = 0; i < config->missing.size(); ++i) text += "  " + config->missing[i] + "\n";
    }
    if (!config->unsupported.empty()) {
        text += "\nnot supported, GRIDE's defaults instead:\n";
        for (size_t i = 0; i < config->unsupported.size(); ++i) text += "  " + config->unsupported[i] + "\n";
    }
    if (!config->ownInstead.empty()) {
        text += "\nGRIDE's own instead of:\n";
        for (size_t i = 0; i < config->ownInstead.size(); ++i) text += "  " + config->ownInstead[i] + "\n";
    }
    if (!config->excluded.empty()) text += "\nexcluded from the build: " + joinedList(config->excluded) + "\n";
    // GRIDE's own changes (2026-12-18, the user's "one file beside the project"): CCS's files are never written
    text += "\nThese are read afresh from the CCS project at every open and build, and its files are never written. What you\n"
            "change in GRIDE - include folders, defines, Compiler Options, the files built, the libraries - GRIDE keeps in\n"
            "the file beside the project, .gride\\edits.json in its folder (the same file for GRIDEd, GRIDE 2.0 and GRIDE 1.0),\n"
            "laid over what CCS says; what you leave alone keeps following CCS.\n";
    return text;
}

}
}
