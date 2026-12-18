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

// ---- GRIDE's own changes to a CCS project (1.17) -------------------------------------------------------------
// The user's "Keep changes in workspace": a CCS project stays CCS's and its files are never written; what the user
// changes in GRIDE - per configuration the include folders, the defines, the Compiler Options and which files are
// built, and the files the project holds - the outlook keeps in its workspace, and it is laid over what the CCS files
// say each time they are read. A value nobody changed is still CCS's: a .pjt edited in CCS later still counts.

namespace {

Words editList(const Json &edits, const char *key, const char *which) {
    Words r;
    const Json &l = edits.get(key).get(which);
    for (size_t i = 0; i < l.size(); ++i) { std::string v = trim(l.at(i).text()); if (!v.empty()) r.push_back(v); }
    return r;
}

// a folder or a file of the project, by where it is: "..\inc\", "../inc" and "C:/p/inc" (from C:\p\x) are one place
bool samePlace(const std::string &folder, const std::string &a, const std::string &b) {
    return samePath(combine(folder, folderOf(slashes(a))), combine(folder, folderOf(slashes(b))));
}

// CCS's list, less the edits' "remove", then their "add" not already there; what is not there to remove is said
Json editedList(const Json &list, const Json &edits, const char *key, const std::string &folder, bool paths, const std::string &where,
                Words &notes, const Words &alsoThere = Words()) {
    Words was;
    for (size_t i = 0; i < list.size(); ++i) was.push_back(list.at(i).text());
    auto sameEntry = [&](const std::string &x, const std::string &y) { return paths ? samePlace(folder, x, y) : x == y; };
    const Words remove = editList(edits, key, "remove"), add = editList(edits, key, "add");
    Words now;
    for (size_t i = 0; i < was.size(); ++i) {
        bool gone = false;
        for (size_t k = 0; k < remove.size() && !gone; ++k) gone = sameEntry(was[i], remove[k]);
        if (!gone) now.push_back(was[i]);
    }
    for (size_t k = 0; k < remove.size(); ++k) {
        bool there = false;
        for (size_t i = 0; i < was.size() && !there; ++i) there = sameEntry(was[i], remove[k]);
        for (size_t i = 0; i < alsoThere.size() && !there; ++i) there = sameEntry(alsoThere[i], remove[k]);
        const std::string what = std::string(key) == "includes" ? "include folders" : std::string(key) == "defines" ? "defines" :
                                 std::string(key) == "libraries" ? "libraries linked" : "files left out";
        if (!there) addOnce(notes, where + ": GRIDE's change takes " + remove[k] + " from the " + what + ", and the CCS project no longer has it there");
    }
    for (size_t k = 0; k < add.size(); ++k) {
        bool there = false;
        for (size_t i = 0; i < now.size() && !there; ++i) there = sameEntry(now[i], add[k]);
        if (!there) now.push_back(add[k]);
    }
    return textList(now);
}

}

bool applyCcsEdits(Json &pro, const std::string &folder, const std::string &editsText, Words &notes, std::string &problem) {
    if (trim(editsText).empty()) return true;
    std::string error;
    const Json edits = Json::parse(editsText, error);
    if (!error.empty() || !edits.is(Json::Object)) { problem = "GRIDE's changes to the CCS project are not JSON: " + error; return false; }

    // the files the project holds: a library among the added goes with its libraries, any other file with its sources
    {
        Json groups = pro.get("groups").is(Json::Object) ? pro.get("groups") : Json::object();
        Json sources = groups.get("Sources").is(Json::Array) ? groups.get("Sources") : Json::array();
        Json libraries = pro.get("libraries").is(Json::Array) ? pro.get("libraries") : Json::array();
        const Words remove = editList(edits, "files", "remove"), add = editList(edits, "files", "add");
        Json kept = Json::array(), keptLibs = Json::array();
        Words found;
        for (int pass = 0; pass < 2; ++pass) {
            const Json &from = pass == 0 ? sources : libraries;
            Json &into = pass == 0 ? kept : keptLibs;
            for (size_t i = 0; i < from.size(); ++i) {
                bool gone = false;
                for (size_t k = 0; k < remove.size() && !gone; ++k)
                    if (samePlace(folder, from.at(i).text(), remove[k])) { gone = true; found.push_back(remove[k]); }
                if (!gone) into.push(from.at(i));
            }
        }
        for (size_t k = 0; k < remove.size(); ++k)
            if (!contains(found, remove[k])) addOnce(notes, "GRIDE's change takes " + remove[k] + " out of the project, and the CCS project no longer has it");
        for (size_t k = 0; k < add.size(); ++k) {
            const std::string e = extension(add[k]);
            Json &into = e == ".lib" || e == ".a" ? keptLibs : kept;
            bool there = false;
            for (size_t i = 0; i < into.size() && !there; ++i) there = samePlace(folder, into.at(i).text(), add[k]);
            if (!there) into.push(Json::fromText(add[k]));
        }
        groups.set("Sources", kept);
        pro.set("groups", groups);
        if (keptLibs.size() > 0) pro.set("libraries", keptLibs); else pro.remove("libraries");
    }

    // per configuration: its include folders, its defines, its Compiler Options, the files it leaves out
    const Json &configs = edits.get("configurations");
    Json configurations = pro.get("configurations").is(Json::Object) ? pro.get("configurations") : Json::object();
    Json options = pro.get("options").is(Json::Object) ? pro.get("options") : Json::object();
    Words everywhere;                               // the project's own exclusions, which a configuration may take back
    for (size_t i = 0; i < pro.get("excludeFromBuild").size(); ++i) everywhere.push_back(pro.get("excludeFromBuild").at(i).text());
    std::map<std::string, Words> builtAgain;        // configuration -> what it builds of everywhere
    Words sharedLibs;                               // the project's own libraries, every configuration's
    for (size_t i = 0; i < pro.get("libraries").size(); ++i) sharedLibs.push_back(pro.get("libraries").at(i).text());
    std::map<std::string, Words> droppedIn;         // configuration -> what it does not link of sharedLibs
    const char *const names[] = { "Debug", "Release" };
    for (const char *name : names) {
        const Json *c = 0;
        for (size_t i = 0; i < configs.size(); ++i) if (same(configs.keyAt(i), name)) c = &configs.valueAt(i);
        if (!c || !c->is(Json::Object)) continue;
        const std::string key = std::string(name) + "|tms6747";
        Json entry = configurations.get(key).is(Json::Object) ? configurations.get(key) : Json::object();
        const std::string where = std::string(name);
        const Json includes = editedList(entry.get("includeDirs"), *c, "includes", folder, true, where, notes);
        if (includes.size() > 0) entry.set("includeDirs", includes); else entry.remove("includeDirs");
        const Json defines = editedList(entry.get("defines"), *c, "defines", folder, false, where, notes);
        if (defines.size() > 0) entry.set("defines", defines); else entry.remove("defines");
        // the libraries it links: its linker's -l, and the project's own (its Source lines), which one configuration may drop
        const Json libs = editedList(entry.get("libs"), *c, "libraries", folder, true, where, notes, sharedLibs);
        for (const std::string &dropped : editList(*c, "libraries", "remove"))
            for (size_t i = 0; i < sharedLibs.size(); ++i)
                if (samePlace(folder, sharedLibs[i], dropped)) droppedIn[name].push_back(sharedLibs[i]);
        if (libs.size() > 0) entry.set("libs", libs); else entry.remove("libs");
        // a file left out here, as the project's folder names it; one CCS leaves out everywhere, built here
        Json out = editedList(entry.get("excludeFromBuild"), *c, "exclude", folder, true, where, notes, everywhere);
        for (const std::string &again : editList(*c, "exclude", "remove"))
            for (size_t i = 0; i < everywhere.size(); ++i)
                if (samePlace(folder, everywhere[i], again)) builtAgain[name].push_back(everywhere[i]);
        if (out.size() > 0) entry.set("excludeFromBuild", out); else entry.remove("excludeFromBuild");
        configurations.set(key, entry);
        const Json &o = c->get("options");
        if (o.is(Json::Object) && o.size() > 0) {
            const std::string low = lower(name);
            Json mine = options.get(low).is(Json::Object) ? options.get(low) : Json::object();
            for (size_t i = 0; i < o.size(); ++i) mine.set(o.keyAt(i), Json::fromText(o.valueAt(i).text()));
            options.set(low, mine);
        }
    }
    // a file the project leaves out of every configuration and one configuration builds: out of the others alone
    if (!builtAgain.empty()) {
        Json still = Json::array();
        for (size_t i = 0; i < everywhere.size(); ++i) {
            bool again = false;
            for (std::map<std::string, Words>::const_iterator b = builtAgain.begin(); b != builtAgain.end(); ++b) again = again || contains(b->second, everywhere[i]);
            if (!again) { still.push(Json::fromText(everywhere[i])); continue; }
            for (const char *name : names) {
                if (contains(builtAgain[name], everywhere[i])) continue;
                const std::string key = std::string(name) + "|tms6747";
                Json entry = configurations.get(key).is(Json::Object) ? configurations.get(key) : Json::object();
                Json out = entry.get("excludeFromBuild").is(Json::Array) ? entry.get("excludeFromBuild") : Json::array();
                out.push(Json::fromText(everywhere[i]));
                entry.set("excludeFromBuild", out);
                configurations.set(key, entry);
            }
        }
        if (still.size() > 0) pro.set("excludeFromBuild", still); else pro.remove("excludeFromBuild");
    }
    // a library of the project one configuration does not link: the others' own
    if (!droppedIn.empty()) {
        Json still = Json::array();
        for (size_t i = 0; i < sharedLibs.size(); ++i) {
            bool dropped = false;
            for (std::map<std::string, Words>::const_iterator d = droppedIn.begin(); d != droppedIn.end(); ++d) dropped = dropped || contains(d->second, sharedLibs[i]);
            if (!dropped) { still.push(Json::fromText(sharedLibs[i])); continue; }
            for (const char *name : names) {
                if (contains(droppedIn[name], sharedLibs[i])) continue;
                const std::string key = std::string(name) + "|tms6747";
                Json entry = configurations.get(key).is(Json::Object) ? configurations.get(key) : Json::object();
                Json libs = entry.get("libs").is(Json::Array) ? entry.get("libs") : Json::array();
                Json front = Json::array();
                front.push(Json::fromText(sharedLibs[i]));
                for (size_t k = 0; k < libs.size(); ++k) front.push(libs.at(k));
                entry.set("libs", front);
                configurations.set(key, entry);
            }
        }
        if (still.size() > 0) pro.set("libraries", still); else pro.remove("libraries");
    }
    pro.set("configurations", configurations);
    if (options.size() > 0) pro.set("options", options);
    return true;
}

bool projectText(const std::string &file, FileSystem &fs, std::string &text, std::vector<std::string> &notes, std::string &problem,
                 const std::string &edits) {
    std::string raw;
    if (!fs.read(file, raw)) { problem = "cannot read " + file; return false; }
    if (!isCcs3Project(file)) { text = raw; return true; }
    Json pro;
    if (!ccs3AsPro(raw, file, pro, notes, problem)) return false;
    if (!applyCcsEdits(pro, parent(tidy(file)), edits, notes, problem)) return false;
    text = pro.document();
    return true;
}

// ---- the file beside the project (the user's "file beside the project", 2026-12-18) ----

std::string ccsEditsFile(const std::string &project) {
    const std::string p = tidy(project);
    if (isCcs3Project(p)) return parent(p) + "\\.gride\\" + stem(p) + ".edits.json";
    const std::string name = lower(leaf(p));
    const bool ownFile = name == ".project" || name == ".cproject" || name == ".ccsproject";
    return (ownFile ? parent(p) : p) + "\\.gride\\edits.json";
}

namespace {

// the file's edits, or why it cannot be taken; `there`: a file is there
bool takeCcsEdits(FileSystem &fs, const std::string &file, const std::string &name, const std::string &kind, Json &edits, bool &there,
                  std::string &problem) {
    edits = Json::object();
    there = fs.isFile(file);
    if (!there) return true;
    std::string text, error;
    if (!fs.read(file, text)) { problem = file + " cannot be read - CCS's own values stand"; return false; }
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    Json root = Json::parse(text, error);
    if (!error.empty() || !root.is(Json::Object)) {
        problem = file + " is not JSON" + (error.empty() ? std::string() : " (" + error + ")") + " - GRIDE's changes in it are not taken, CCS's own values stand";
        return false;
    }
    if (root.get("gride").text() != "ccs-edits" || (root.has("edits") && !root.get("edits").is(Json::Object))) {
        problem = file + " is not a file of GRIDE's changes to a CCS project - not taken, CCS's own values stand";
        return false;
    }
    const std::string itsName = root.get("project").text(), itsKind = root.get("kind").text();
    if ((!name.empty() && lower(itsName) != lower(name)) || (!kind.empty() && !itsKind.empty() && itsKind != kind)) {
        problem = file + " holds the changes of another project (" + itsName + (itsKind.empty() ? std::string() : ", " + itsKind) +
                  "), not of " + name + " - not taken, CCS's own values stand";
        return false;
    }
    if (root.has("edits")) edits = root.get("edits");
    return true;
}

}

bool readCcsEditsFrom(FileSystem &fs, const std::string &project, const std::string &name, const std::string &kind, std::string &edits,
                      std::string &problem) {
    edits.clear();
    Json e;
    bool there = false;
    if (!takeCcsEdits(fs, ccsEditsFile(project), name, kind, e, there, problem)) return false;
    if (e.size() > 0) edits = e.write();
    return true;
}

bool writeCcsEditsTo(FileSystem &fs, const std::string &project, const std::string &name, const std::string &kind, const std::string &edits,
                     std::string &said, std::string &problem) {
    said.clear();
    const std::string file = ccsEditsFile(project);
    Json e = Json::object();
    if (!trim(edits).empty()) {
        std::string error;
        e = Json::parse(edits, error);
        if (!error.empty() || !e.is(Json::Object)) { problem = "the changes to " + name + " are not JSON: " + error; return false; }
    }
    Json held;
    bool there = false;
    std::string why;
    const bool good = takeCcsEdits(fs, file, name, kind, held, there, why);
    // one that cannot be read at all (locked, no permission to read) may be good: it is left as it is, and not written
    std::string probe;
    if (there && !good && !fs.read(file, probe)) { problem = file + " cannot be read, so it is not written over"; return false; }
    // what is there and cannot be taken is kept, never written over: <file>.bad
    std::string kept;
    if (there && !good) {
        if (!fs.move(file, file + ".bad")) { problem = why + "; it cannot be put aside as " + leaf(file) + ".bad, so it is not written over"; return false; }
        kept = leaf(file) + ", which could not be taken, is kept as " + leaf(file) + ".bad";
        there = false;
    }
    if (e.size() == 0) {
        if (there && !fs.remove(file)) { problem = file + " cannot be taken away - the changes in it stand at the next open"; return false; }
        said = there ? "no change from CCS is left - " + file + " taken away" : kept;
        return true;
    }
    Json root = Json::object();
    root.set("gride", Json::fromText("ccs-edits"));
    root.set("project", Json::fromText(name));
    root.set("kind", Json::fromText(kind));
    root.set("edits", e);
    const std::string text = root.document();
    std::string old;
    if (there && fs.read(file, old) && old == text) { said = kept; return true; }
    if (!fs.write(file, text)) { problem = file + " cannot be written"; return false; }
    said = "changes kept in " + file + (kept.empty() ? std::string() : "; " + kept);
    return true;
}

bool readCcsEdits(const std::string &project, const std::string &name, const std::string &kind, std::string &edits, std::string &problem) {
    return readCcsEditsFrom(systemFileSystem(), project, name, kind, edits, problem);
}

bool writeCcsEdits(const std::string &project, const std::string &name, const std::string &kind, const std::string &edits,
                   std::string &said, std::string &problem) {
    return writeCcsEditsTo(systemFileSystem(), project, name, kind, edits, said, problem);
}

bool projectAsPro(const std::string &file, std::string &text, std::vector<std::string> &notes, std::string &problem) {
    return projectText(file, systemFileSystem(), text, notes, problem);
}

bool projectAsPro(const std::string &file, const std::string &edits, std::string &text, std::vector<std::string> &notes, std::string &problem) {
    return projectText(file, systemFileSystem(), text, notes, problem, edits);
}

} }
