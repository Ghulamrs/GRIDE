// ccs3.cpp - a Code Composer Studio 3.x project (.pjt) as the .pro it means (compile 1.9).
//
// The user's "Read CCS 3.x .pjt", after a board's support library - Spectrum Digital's for the EVM-C6747, CCS 3.3's
// era - was built in GRIDE from a .pro written by hand, its include folder typed in: the .pjt beside its sources
// already said `-i"..\..\include\"`. A .pjt is an INI file: [Project Settings] (ProjectType, CPUFamily, the Config
// lines), [Source Files] (a Source line a file), and one section a tool and configuration - ["Compiler" Settings:
// "Debug"] - whose Options line is the tool's command line in CCS 3.3's spelling; a section for one file -
// ["main.c" Settings: "Debug"] - may exclude it from that build. GRIDE reads it and writes nothing to it: the .pro
// here is in memory, for the planner and for an outlook that opens the .pjt as a read-only project.
#include "project.h"

#include <cctype>

namespace gride { namespace compile {

namespace {

// a .pjt's options line cut into words: blanks part them, quotes are taken off - `-i"..\..\include\"` is one word,
// and the backslash before its closing quote is a folder's, not an escape
Words optionWords(const std::string &line) {
    Words r;
    std::string cur;
    bool quoted = false, any = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') { quoted = !quoted; any = true; continue; }
        if (!quoted && (c == ' ' || c == '\t')) {
            if (any) r.push_back(cur);
            cur.clear(); any = false;
            continue;
        }
        cur += c; any = true;
    }
    if (any) r.push_back(cur);
    return r;
}

// a folder as a .pjt writes it, `..\..\include\`, without the trailing slash, which a command line would read as
// escaping its quote
std::string folderOf(std::string d) {
    while (d.size() > 1 && (d[d.size() - 1] == '\\' || d[d.size() - 1] == '/')) d.erase(d.size() - 1);
    return d;
}

// $(Proj_dir) is the .pjt's folder; $(Install_dir), CCS 3.3's own, has no meaning here and is left, and said
std::string projectPath(const std::string &p, Words &notes) {
    std::string r = p;
    for (const char *v : { "$(Proj_dir)\\", "$(Proj_dir)/", "$(Proj_dir)" })
        if (startsWith(r, v)) { r = r.substr(std::string(v).size()); break; }
    if (r.empty()) r = ".";
    if (r.find("$(") != std::string::npos)
        addOnce(notes, "\"" + p + "\" names a CCS 3.3 path variable, which GRIDE does not have - the file is looked for as written");
    return r;
}

struct Section {
    std::string name;                                   // as between the brackets, quotes and all
    std::vector<std::pair<std::string, std::string> > values;
    Words all(const std::string &key) const {
        Words r;
        for (size_t i = 0; i < values.size(); ++i) if (same(values[i].first, key)) r.push_back(values[i].second);
        return r;
    }
    std::string one(const std::string &key) const { Words a = all(key); return a.empty() ? std::string() : a[0]; }
};

// `"Compiler" Settings: "Debug"` -> ("Compiler", "Debug"); false for a section of another shape
bool toolSection(const std::string &name, std::string &tool, std::string &config) {
    size_t a = name.find('"'), b = a == std::string::npos ? a : name.find('"', a + 1);
    if (b == std::string::npos) return false;
    size_t s = name.find("Settings:", b);
    if (s == std::string::npos) return false;
    size_t c = name.find('"', s), d = c == std::string::npos ? c : name.find('"', c + 1);
    if (d == std::string::npos) return false;
    tool = name.substr(a + 1, b - a - 1);
    config = name.substr(c + 1, d - c - 1);
    return true;
}

Json textList(const Words &w) {
    Json a = Json::array();
    for (size_t i = 0; i < w.size(); ++i) a.push(Json::fromText(w[i]));
    return a;
}

}

bool isCcs3Project(const std::string &file) { return same(extension(file), ".pjt"); }

bool ccs3AsPro(const std::string &text, const std::string &file, Json &pro, Words &notes, std::string &problem) {
    // ---- the sections
    std::vector<Section> sections;
    {
        Words lines = split(replaceAll(text, "\r", ""), "\n", true);
        if (lines.empty() || lines[0].find("Code Composer Project File") == std::string::npos) {
            problem = leaf(file) + " is not a Code Composer Studio project: its first line is not \"; Code Composer Project File, Version ...\"";
            return false;
        }
        for (size_t i = 1; i < lines.size(); ++i) {
            std::string l = trim(lines[i]);
            if (l.empty() || l[0] == ';') continue;
            if (l[0] == '[' && l[l.size() - 1] == ']') { Section s; s.name = l.substr(1, l.size() - 2); sections.push_back(s); continue; }
            size_t eq = l.find('=');
            if (eq == std::string::npos || sections.empty()) continue;
            std::string v = trim(l.substr(eq + 1));
            if (v.size() >= 2 && v[0] == '"' && v[v.size() - 1] == '"') v = v.substr(1, v.size() - 2);
            sections.back().values.push_back(std::make_pair(trim(l.substr(0, eq)), v));
        }
    }
    auto section = [&](const std::string &n) -> const Section * {
        for (size_t i = 0; i < sections.size(); ++i) if (same(sections[i].name, n)) return &sections[i];
        return 0;
    };

    const Section *settings = section("Project Settings");
    if (!settings) { problem = leaf(file) + " has no [Project Settings]"; return false; }

    // ---- what it builds for: the C6000's families run on the C6747, a C674x (C64x+ and C67x+ in one core)
    const std::string family = settings->one("CPUFamily");
    const std::string fam = lower(family);
    if (!family.empty() && !(startsWith(fam, "tms320c6") && fam.size() >= 10)) {
        problem = leaf(file) + " is a CCS project for " + family + " - GRIDE builds the C6000's (C62x, C64x, C67x, C674x), for the C6747";
        return false;
    }
    const std::string type = settings->one("ProjectType");
    const bool library = same(type, "Library");
    if (!type.empty() && !library && !same(type, "Executable"))
        notes.push_back("a CCS project of type " + type + " is built as a program");

    // ---- the files
    Words sources, libraries, headersEtc;
    const Section *files = section("Source Files");
    if (files)
        for (const std::string &s : files->all("Source")) {
            const std::string f = projectPath(s, notes);
            const std::string e = extension(f);
            if (e == ".lib" || e == ".a") { libraries.push_back(f); continue; }
            if (e == ".tcf" || e == ".cdb")
                addOnce(notes, leaf(f) + " is a DSP/BIOS configuration - GRIDE has no DSP/BIOS, and it is left out");
            else if (e == ".sa")
                addOnce(notes, leaf(f) + " is TI's linear assembly - GRIDE's assembler does not read it, and it is left out");
            else if (e == ".pjt")
                addOnce(notes, leaf(f) + " is a project, listed among the files - open it on its own");
            else { sources.push_back(f); continue; }
        }
    if (const Section *gen = section("Generated Files"))
        for (const std::string &s : gen->all("Source")) addOnce(notes, leaf(s) + " is generated by CCS (DSP/BIOS) and is not built here");
    if (const Section *deps = section("Project Dependencies"))
        for (const std::string &s : deps->all("Source"))
            addOnce(notes, "the project depends on " + s + " - open and build that one first");

    // ---- the configurations
    Words configs = settings->all("Config");
    if (configs.empty()) { configs.push_back("Debug"); configs.push_back("Release"); }
    Json configurations = Json::object();
    // a file each configuration excludes
    std::map<std::string, Words> excludedIn;
    for (const std::string &config : configs) {
        if (!same(config, "Debug") && !same(config, "Release")) {
            notes.push_back("the configuration \"" + config + "\" is not built - GRIDE builds Debug and Release");
            continue;
        }
        Words includeDirs, defines, libs, libDirs, linkFlags, unread;
        std::string archive;
        for (size_t si = 0; si < sections.size(); ++si) {
            std::string tool, cfg;
            if (!toolSection(sections[si].name, tool, cfg) || !same(cfg, config)) continue;
            const Words opts = optionWords(sections[si].one("Options"));
            if (same(tool, "Compiler")) {
                for (size_t i = 0; i < opts.size(); ++i) {
                    const std::string &o = opts[i];
                    auto value = [&](size_t n) -> std::string { return o.size() > n ? o.substr(n) : (i + 1 < opts.size() ? opts[++i] : std::string()); };
                    if (startsWith(o, "-i") || startsWith(o, "-I")) addOnce(includeDirs, folderOf(projectPath(value(2), notes)));
                    else if (startsWith(o, "--include_path=")) addOnce(includeDirs, folderOf(projectPath(o.substr(15), notes)));
                    else if (startsWith(o, "-d") || startsWith(o, "-D")) addOnce(defines, value(2));
                    else if (startsWith(o, "--define=")) addOnce(defines, o.substr(9));
                    // quiet and debug information: what GRIDE does anyway in Debug; the C6000 the code is for (-mv6400+,
                    // -mv6700), which the C6747 runs and the family note says; CCS's folders for objects,
                    // listings and temporaries (-fr, -fs, -ft, -ff, -fb), GRIDE's own: nothing to say
                    else if (o == "-q" || o == "-g" || o == "--quiet" || o == "--symdebug:dwarf" || startsWith(o, "-mv") ||
                             startsWith(o, "--silicon_version=")) continue;
                    else if (o.size() >= 3 && o[0] == '-' && o[1] == 'f' && std::string("rsftbf").find(o[2]) != std::string::npos) {
                        if (o.size() == 3 && i + 1 < opts.size()) ++i;
                    }
                    else unread.push_back(o);
                }
            } else if (same(tool, "Linker")) {
                for (size_t i = 0; i < opts.size(); ++i) {
                    const std::string &o = opts[i];
                    auto value = [&](size_t n) -> std::string { return o.size() > n ? o.substr(n) : (i + 1 < opts.size() ? opts[++i] : std::string()); };
                    // -heap 0x800 and -heap0x800 alike
                    if (startsWith(o, "-heap")) linkFlags.push_back("--heap_size=" + value(5));
                    else if (startsWith(o, "-stack")) linkFlags.push_back("--stack_size=" + value(6));
                    else if (o == "-c") linkFlags.push_back("--rom_model");
                    else if (o == "-cr") linkFlags.push_back("--ram_model");
                    else if (startsWith(o, "-e")) linkFlags.push_back("--entry_point=" + value(2));
                    else if (startsWith(o, "-l")) addOnce(libs, projectPath(value(2), notes));
                    else if (startsWith(o, "-i")) addOnce(libDirs, folderOf(projectPath(value(2), notes)));
                    // the map and the program are GRIDE's, beside the program under its name; -x reads the
                    // libraries again, which lnk6x does anyway; -q is quiet
                    else if (startsWith(o, "-m") || startsWith(o, "-o")) { if (o.size() == 2 && i + 1 < opts.size()) ++i; }
                    else if (o == "-x" || o == "-q") continue;
                    else unread.push_back(o);
                }
            } else if (same(tool, "Archiver")) {
                // -o names the library the archiver writes (ar6x, compile 1.10); -r, -a and -u, which add to a library
                // already there, are one: GRIDE writes it afresh from the project's objects
                for (size_t i = 0; i < opts.size(); ++i) {
                    const std::string &o = opts[i];
                    if (startsWith(o, "-o")) archive = projectPath(o.size() > 2 ? o.substr(2) : (i + 1 < opts.size() ? opts[++i] : std::string()), notes);
                    else if (o != "-r" && o != "-a" && o != "-u" && o != "-q") unread.push_back(o);
                }
            } else if (same(tool, "CustomBuilder") || same(tool, "DspBiosBuilder")) {
                if (!trim(sections[si].one("Options")).empty() || sections[si].values.size() > 1)
                    addOnce(notes, "CCS's " + tool + " step is not run");
            } else {
                // a file's own section: ["main.c" Settings: "Debug"]
                if (same(sections[si].one("ExcludeFromBuild"), "true")) excludedIn[projectPath(tool, notes)].push_back(config);
                if (!trim(sections[si].one("Options")).empty())
                    addOnce(notes, tool + "'s own options in " + config + " are not honoured: " + sections[si].one("Options"));
            }
        }
        if (!unread.empty())
            notes.push_back(config + ": CCS's " + join(unread, " ") + " not honoured - GRIDE's " + config + " settings stand");
        Json c = Json::object();
        if (!includeDirs.empty()) c.set("includeDirs", textList(includeDirs));
        if (!defines.empty()) c.set("defines", textList(defines));
        if (!libs.empty()) c.set("libs", textList(libs));
        if (!libDirs.empty()) c.set("libDirs", textList(libDirs));
        if (!linkFlags.empty()) c.set("linkFlags", Json::fromText(join(linkFlags, " ")));
        if (library && !archive.empty()) c.set("outputName", Json::fromText(archive));
        configurations.set((same(config, "Debug") ? std::string("Debug") : std::string("Release")) + "|tms6747", c);
    }

    // a file every configuration excludes is out of the build; one some do is said
    Words excludeFromBuild;
    for (std::map<std::string, Words>::const_iterator e = excludedIn.begin(); e != excludedIn.end(); ++e) {
        size_t built = 0;
        for (const std::string &c : configs) if (same(c, "Debug") || same(c, "Release")) ++built;
        if (e->second.size() >= built) excludeFromBuild.push_back(e->first);
        else notes.push_back(e->first + " is excluded from " + join(e->second, ", ") + " alone in CCS - GRIDE builds it in every configuration");
    }

    pro = Json::object();
    pro.set("name", Json::fromText(stem(file)));
    pro.set("template", Json::fromText(library ? "CCS 3.3 Library" : "CCS 3.3 Executable"));
    pro.set("toolchain", Json::fromText("auto"));
    pro.set("arch", Json::fromText("tms6747"));
    Json groups = Json::object();
    groups.set("Sources", textList(sources));
    pro.set("groups", groups);
    if (!libraries.empty()) pro.set("libraries", textList(libraries));
    if (!excludeFromBuild.empty()) pro.set("excludeFromBuild", textList(excludeFromBuild));
    pro.set("configurations", configurations);
    if (!family.empty() && !same(family, "TMS320C674X") && !same(family, "TMS320C67XX"))
        notes.insert(notes.begin(), "a CCS 3.3 project for the " + family.substr(6) + ", built for the C6747 (a C674x, which runs its code)");
    return true;
}

bool projectText(const std::string &file, FileSystem &fs, std::string &text, std::vector<std::string> &notes, std::string &problem) {
    std::string raw;
    if (!fs.read(file, raw)) { problem = "cannot read " + file; return false; }
    if (!isCcs3Project(file)) { text = raw; return true; }
    Json pro;
    if (!ccs3AsPro(raw, file, pro, notes, problem)) return false;
    text = pro.document();
    return true;
}

bool projectAsPro(const std::string &file, std::string &text, std::vector<std::string> &notes, std::string &problem) {
    return projectText(file, systemFileSystem(), text, notes, problem);
}

} }
