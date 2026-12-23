// compat.cpp - the parts of the toolchain held to each other by their versions (1.19).
//
// compatibility.json's "interfaces" names what passes between two parts and the levels it has had; each tool and library
// says there, by its own version, the level it needs and the level it has (definitions.h). Here the parts of an installation
// or of a build are found with their versions, and every pair is held to the rule: the part that has an interface has
// at least the level the other needs. A part whose version cannot be told is left out - nothing is said of it.
#include "context.h"

#include <cctype>
#include <sstream>

namespace gride { namespace compile {

namespace {

std::string number(int n) {
    std::ostringstream text;
    text << n;
    return text.str();
}

const InterfaceLevels *levelsOf(const std::vector<InterfaceLevels> *all, const std::string &id) {
    if (!all) return 0;
    for (size_t i = 0; i < all->size(); ++i) if ((*all)[i].id == id) return &(*all)[i];
    return 0;
}

bool printable(char c) { return c >= ' ' && c < 127; }
bool wordChar(char c) { return isalnum(static_cast<unsigned char>(c)) || c == '_'; }

}

std::string libraryVersion(FileSystem &fs, const std::string &file, const std::string &name) {
    std::string bytes;
    if (name.empty() || !fs.isFile(file) || !fs.read(file, bytes)) return std::string();
    const std::string lead = name + " ";
    for (size_t at = bytes.find(lead); at != std::string::npos; at = bytes.find(lead, at + 1)) {
        if (at > 0 && wordChar(bytes[at - 1])) continue;
        size_t end = at;
        while (end < bytes.size() && end - at < 200 && printable(bytes[end])) ++end;
        const std::string line = bytes.substr(at, end - at);
        // the line's shape: the name, its number, " - " and what it is
        const std::string version = ToolDef::versionIn(line);
        if (!version.empty() && line.compare(lead.size(), version.size(), version) == 0 && line.find(" - ") != std::string::npos) return version;
    }
    return std::string();
}

std::vector<Part> partsBeside(const Context &cx, const std::string &folder, const std::string &arch, size_t *tools) {
    std::vector<Part> parts;
    const Definitions &d = cx.defs;
    for (size_t i = 0; i < d.tools.size(); ++i) {
        const ToolDef &t = d.tools[i];
        if ((t.needs.empty() && t.has.empty()) || t.versionArgs.empty() || (!arch.empty() && !t.serves(arch))) continue;
        Words names = t.names();
        std::string program;
        for (size_t n = 0; n < names.size() && program.empty(); ++n)
            if (cx.fs.isFile(combine(folder, names[n]))) program = combine(folder, names[n]);
        if (program.empty()) continue;
        Part p;
        p.name = t.name;
        p.version = ToolDef::versionIn(cx.env.versionLine(program, t.versionArgs));
        p.needs = &t.needs;
        p.has = &t.has;
        if (!p.version.empty()) parts.push_back(p);
    }
    if (tools) *tools = parts.size();
    addLibraryParts(cx, folder, arch, parts);
    return parts;
}

void addLibraryParts(const Context &cx, const std::string &folder, const std::string &arch, std::vector<Part> &parts) {
    const Definitions &d = cx.defs;
    for (size_t i = 0; i < d.libraries.size(); ++i) {
        const LibraryDef &l = d.libraries[i];
        if ((l.needs.empty() && l.has.empty()) || (!arch.empty() && l.target != arch)) continue;
        // beside the tools first - the installation these tools are of - then where a build would find it
        std::string dir = combine(folder, l.directory);
        if (l.versionFile.empty() || !cx.fs.isFile(combine(dir, l.versionFile))) dir = cx.findLibraryDir(l);
        if (dir.empty()) continue;
        Part p;
        p.name = l.versionName;
        p.version = libraryVersion(cx.fs, combine(dir, l.versionFile), l.versionName);
        p.needs = &l.needs;
        p.has = &l.has;
        if (!p.version.empty()) parts.push_back(p);
    }
}

Words incompatible(const Definitions &d, const std::vector<Part> &parts, Words *table) {
    Words said;
    for (size_t f = 0; f < d.interfaces.size(); ++f) {
        const InterfaceDef &face = d.interfaces[f];
        Words rows;
        for (size_t n = 0; n < parts.size(); ++n) {
            const InterfaceLevels *needs = levelsOf(parts[n].needs, face.id);
            const int want = needs ? needs->at(parts[n].version) : 0;
            if (want > 0) rows.push_back("  needs level " + number(want) + "   " + parts[n].name + " " + parts[n].version);
            if (want < 1) continue;
            for (size_t h = 0; h < parts.size(); ++h) {
                const InterfaceLevels *has = h == n ? 0 : levelsOf(parts[h].has, face.id);
                if (!has) continue;
                const int level = has->at(parts[h].version);
                if (level >= want) continue;
                std::map<std::string, std::string>::const_iterator added = face.levels.find(number(want));
                const std::string from = has->first(want);
                said.push_back(parts[n].name + " " + parts[n].version + " and " + parts[h].name + " " + parts[h].version + " do not go together: " +
                    parts[n].name + " " + parts[n].version + " needs level " + number(want) + " of " + face.what +
                    (added == face.levels.end() ? std::string() : " (" + added->second + ")") + ", and " +
                    parts[h].name + " " + parts[h].version + " has level " + number(level) + " - " +
                    (from.empty() ? "no " + parts[h].name + " this GRIDE knows has it" : parts[h].name + " " + from + " or later has it") +
                    " (compatibility.json)");
            }
        }
        for (size_t h = 0; h < parts.size(); ++h) {
            const InterfaceLevels *has = levelsOf(parts[h].has, face.id);
            if (has) rows.push_back("  has level " + number(has->at(parts[h].version)) + "     " + parts[h].name + " " + parts[h].version);
        }
        if (table && !rows.empty()) {
            table->push_back(face.id + " - " + face.what);
            for (size_t i = 0; i < rows.size(); ++i) table->push_back(rows[i]);
        }
    }
    return said;
}

}}
