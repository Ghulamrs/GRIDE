#include "project.h"

#include <algorithm>
#include <cstdio>
#include <set>

namespace gride { namespace compile {

namespace {

Words list(const Json &j) {
    Words r;
    for (size_t i = 0; i < j.size(); ++i) if (j.at(i).is(Json::String)) r.push_back(j.at(i).text());
    return r;
}

Named named(const Json &j) {
    Named r;
    if (!j.is(Json::Object)) return r;
    for (size_t i = 0; i < j.size(); ++i) r[j.keyAt(i)] = j.valueAt(i).text();
    return r;
}

// a key of an object found without regard to case: "debug" / "Debug", "Debug|Windows" / "debug|windows"
const Json *member(const Json &object, const std::string &key) {
    if (!object.is(Json::Object)) return 0;
    for (size_t i = 0; i < object.size(); ++i) if (same(object.keyAt(i), key)) return &object.valueAt(i);
    return 0;
}

}

const PrebuiltFiles *PrebuiltLibrary::forTarget(const std::string &arch, const std::string &ideTarget, const std::string &folder) const {
    for (size_t i = 0; i < files.size(); ++i)
        if (same(files[i].target, arch) || same(files[i].target, ideTarget) || same(files[i].target, folder)) return &files[i];
    return 0;
}

const Group *Project::group(const std::string &n) const {
    for (size_t i = 0; i < groups.size(); ++i) if (same(groups[i].name, n)) return &groups[i];
    return 0;
}

bool Project::builds(const std::string &g) const { return !namesBuildGroups || contains(buildGroups, g); }

namespace {

// a folder as a .pro writes it, "out/Debug/Win" or "out\\Debug\\Win\\": one spelling, no slash at its end
std::string folderAsWritten(const std::string &text) {
    std::string f = slashes(trim(text));
    while (!f.empty() && f[f.size() - 1] == '\\') f.erase(f.size() - 1);
    return f;
}

// a folder as Black writes it, "out/Debug/Win", against the one it gives a configuration nobody set
bool blacksFolder(const Json &entry, const char *key, const std::string &top, const std::string &config, const TargetDef &t) {
    return same(folderAsWritten(entry.get(key).text()), top + "\\" + config + "\\" + t.folder);
}

// a list's entries that say something: a blank one is none ("defines": [" "] is no define, and hides none of Grey's)
Words saidList(const Json &j) {
    Words all = list(j), r;
    for (size_t i = 0; i < all.size(); ++i) if (!trim(all[i]).empty()) r.push_back(all[i]);
    return r;
}

bool emptyList(const Json &entry, const char *key) { return !entry.has(key) || saidList(entry.get(key)).empty(); }

// Black gave every C6747 configuration the linker command file "c6747.cmd" unasked. It is the project's choice only
// where the project has that file: Black's own template writes one, and a project may keep its own beside its sources
bool unaskedCmd(const std::string &cmd, const TargetDef &t, bool c6747CmdThere) {
    return t.arch == "tms6747" && same(cmd, "c6747.cmd") && !c6747CmdThere;
}

// **An entry Black's Properties dialog wrote unasked** (the audit's I1 and I2): opened and closed with OK, it stored
// its defaults for the configuration shown - the rule's folders, no define, no folder, no library, "optimise" by the
// kind, and on the C6747 a "c6747.cmd" where the project has no such file and RTS6x's library, which toolchain.json
// links already. Such an entry is no choice of the project's, and Black drops it at its next save.
bool blacksDefaults(const Json &entry, const std::string &config, const TargetDef &t, bool c6747CmdThere) {
    const bool c6747 = t.arch == "tms6747";
    for (size_t i = 0; i < entry.size(); ++i) {
        const std::string &k = entry.keyAt(i);
        if (k != "outDir" && k != "objDir" && k != "defines" && k != "includeDirs" && k != "libDirs" && k != "libs" &&
            k != "optimise" && k != "linkerCmd") return false;
    }
    if (entry.has("outDir") && !blacksFolder(entry, "outDir", "out", config, t)) return false;
    if (entry.has("objDir") && !blacksFolder(entry, "objDir", "obj", config, t)) return false;
    if (!emptyList(entry, "defines") || !emptyList(entry, "includeDirs") || !emptyList(entry, "libDirs")) return false;
    std::string optimise = trim(entry.get("optimise").text());
    if (!optimise.empty() && !same(optimise, same(config, "Debug") ? "O0" : "O2")) return false;
    Words libs = saidList(entry.get("libs"));
    if (!libs.empty() && !(c6747 && libs.size() == 1 && same(trim(libs[0]), "rts6x.lib"))) return false;
    std::string cmd = trim(entry.get("linkerCmd").text());
    return cmd.empty() || unaskedCmd(cmd, t, c6747CmdThere);
}

}

Configuration Project::configuration(const std::string &config, const TargetDef &t, bool c6747CmdThere) const {
    Configuration c;
    // Grey's form, "buildConfigurations": a list, each entry a name with its defines, flags and output folder - for
    // every target alike. Its output folder may use $(Target), $(Config) and $(Name), and the objects go into "obj"
    // under it, as Grey kept them. Two folders are not a choice of the project's, and the rule's folders stand: the
    // one Grey gave every configuration before the three shared one rule ("build\$(Target)\$(Config)"), and the
    // rule's own ("out\$(Config)\$(TargetFolder)"), whose objects Grey keeps in obj\$(Config)\$(TargetFolder) (1.15).
    for (size_t i = 0; i < buildConfigurations.size(); ++i) {
        const Json &b = buildConfigurations.at(i);
        if (!b.is(Json::Object) || !same(b.get("name").text("Debug"), config)) continue;
        c.stored = true;
        c.greyEntry = b.get("name").text("Debug");
        c.defines = saidList(b.get("defines"));
        c.compileFlags = trim(b.get("flags").text());
        c.linkFlags = trim(b.get("linkFlags").text());
        c.asmFlags = trim(b.get("asmFlags").text());
        if (!c.defines.empty()) c.fromGrey.push_back("defines");
        if (!c.compileFlags.empty()) c.fromGrey.push_back("flags");
        if (!c.linkFlags.empty()) c.fromGrey.push_back("linkFlags");
        if (!c.asmFlags.empty()) c.fromGrey.push_back("asmFlags");
        if (b.has("structAlignment")) {
            readStructAlignment(b.get("structAlignment"), c.structAlignment, c.structAlignmentWritten);
            c.fromGrey.push_back("structAlignment");
        }
        std::string out = folderAsWritten(b.get("outputDir").text());
        if (!out.empty() && !same(out, "build\\$(Target)\\$(Config)") && !same(out, "out\\$(Config)\\$(TargetFolder)")) {
            out = replaceAll(replaceAll(replaceAll(replaceAll(out, "$(Target)", t.ideTarget), "$(TargetFolder)", t.folder), "$(Config)", config), "$(Name)", name);
            c.outDir = out;
            c.objDir = out + "\\obj";
            c.fromGrey.push_back("outputDir");
        }
        break;
    }

    // Black's form, "configurations": an object keyed "Debug|Windows", for one target - laid over Grey's field by field
    std::string key = config + "|" + t.ideTarget;
    const Json *j = member(configurations, key);
    if (!j) { key = config + "|" + t.arch; j = member(configurations, key); }
    if (!j || !j->is(Json::Object) || blacksDefaults(*j, config, t, c6747CmdThere)) {
        c.fromGrey.clear();                       // said only where both forms are read
        return c;
    }
    c.stored = true;
    c.blackEntry = key;
    Words took;
    struct TextField { const char *key; std::string *into; };
    const TextField texts[] = { { "linkerCmd", &c.linkerCmd }, { "compileFlags", &c.compileFlags }, { "linkFlags", &c.linkFlags },
                           { "asmFlags", &c.asmFlags }, { "outputName", &c.outputName } };
    for (size_t i = 0; i < sizeof texts / sizeof *texts; ++i) {
        std::string v = trim(j->get(texts[i].key).text());
        if (v.empty()) continue;
        // the "c6747.cmd" Black wrote unasked, in an entry that holds a choice beside it: not the project's where it has
        // no such file - the build warned of it every time, and linked GRIDE's own all the same
        if (std::string(texts[i].key) == "linkerCmd" && unaskedCmd(v, t, c6747CmdThere)) continue;
        *texts[i].into = v;
        took.push_back(texts[i].key);
    }
    // Black's own folders for a configuration nobody set are the rule's, and no choice: they do not hide Grey's
    const char *tops[2] = { "out", "obj" };
    const char *dirKeys[2] = { "outDir", "objDir" };
    std::string *dirs[2] = { &c.outDir, &c.objDir };
    for (int i = 0; i < 2; ++i) {
        std::string v = trim(j->get(dirKeys[i]).text());
        if (v.empty() || blacksFolder(*j, dirKeys[i], tops[i], config, t)) continue;
        *dirs[i] = v;
        took.push_back(dirKeys[i]);
    }
    struct ListField { const char *key; Words *into; };
    const ListField lists[] = { { "includeDirs", &c.includeDirs }, { "libDirs", &c.libDirs }, { "libs", &c.libs }, { "defines", &c.defines },
                                { "excludeFromBuild", &c.excludeFromBuild } };
    for (size_t i = 0; i < sizeof lists / sizeof *lists; ++i) {
        Words v = saidList(j->get(lists[i].key));
        if (v.empty()) continue;
        *lists[i].into = v;
        took.push_back(lists[i].key);
    }
    c.optimise = trim(j->get("optimise").text());
    // 1.28: the entry's own struct member alignment, over Grey's and the project's
    if (j->has("structAlignment")) {
        c.structAlignment.clear();
        c.structAlignmentWritten.clear();
        readStructAlignment(j->get("structAlignment"), c.structAlignment, c.structAlignmentWritten);
        took.push_back("structAlignment");
    }

    // what each form gave, said where both are read: a field of Grey's that Black's replaced is Black's. Grey's one
    // folder gives two - the program's and, as "obj" under it, the objects' - and Black may have replaced one of them
    if (!c.greyEntry.empty()) {
        Words grey;
        for (size_t i = 0; i < c.fromGrey.size(); ++i) {
            std::string g = c.fromGrey[i];
            if (g == "outputDir" && contains(took, "outDir") != contains(took, "objDir"))
                g = contains(took, "outDir") ? "outputDir (objects)" : "outputDir (program)";
            bool replaced = (g == "defines" && contains(took, "defines")) || (g == "flags" && contains(took, "compileFlags")) ||
                            (g == "linkFlags" && contains(took, "linkFlags")) || (g == "asmFlags" && contains(took, "asmFlags")) ||
                            (g == "structAlignment" && contains(took, "structAlignment")) ||
                            (g == "outputDir" && contains(took, "outDir") && contains(took, "objDir"));
            if (!replaced) grey.push_back(g);
        }
        c.fromGrey = grey;
        c.fromBlack = took;
    } else c.fromGrey.clear();
    return c;
}

// the project's own value where its "options" has one, else the definition's default for the configuration
std::string Project::option(const Definitions &d, const std::string &config, const std::string &id) const {
    const Json *store = member(options, config);
    if (store) {
        const Json *v = member(*store, id);
        // under a former name of the option (1.18): "cpp11.opt" in a project written before it was "cxx.opt"
        for (Named::const_iterator it = d.optionAliases.begin(); !v && it != d.optionAliases.end(); ++it)
            if (it->second == id) v = member(*store, it->first);
        // a number is its digits (1.4): "cpp11.g": 1 and "general.jobs": 4, written by hand, were read as nothing
        if (v && v->is(Json::Number)) return std::to_string(v->integer());
        if (v) return v->is(Json::Bool) ? (v->boolean() ? "1" : "0") : v->text();
    }
    const OptionDef *o = d.option(id);
    return o ? o->defaultFor(config) : std::string();
}

bool readStructAlignment(const Json &j, std::string &value, std::string &written) {
    value.clear();
    written.clear();
    if (j.is(Json::String) && same(trim(j.text()), "default")) { value = "8"; return true; }
    if (j.is(Json::Number)) {
        const std::string n = j.write();
        if (n == "1" || n == "2" || n == "4" || n == "8" || n == "16") { value = n; return true; }
    }
    written = j.write();
    return false;
}

bool defaultStructAlignment(const Json &j) {
    std::string value, written;
    return readStructAlignment(j, value, written) && value == "8";
}

bool readProject(const std::string &file, FileSystem &fs, Project &p, std::string &problem, const std::string &edits) {
    std::string text;
    Words notes;
    if (!projectText(file, fs, text, notes, problem, edits)) return false;
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    std::string error;
    Json root = Json::parse(text, error);
    if (!error.empty() || !root.is(Json::Object)) {
        problem = leaf(file) + " is not a project file" + (error.empty() ? std::string() : ": " + error);
        return false;
    }
    p = Project();
    p.file = tidy(file);
    p.readNotes = notes;
    p.foreign = isCcs3Project(file);
    p.folder = parent(p.file);
    p.name = root.get("name").text(stem(file));
    p.toolchain = trim(root.get("toolchain").text());
    p.arch = trim(root.get("arch").text());
    p.language = root.get("language").text();
    // 1.22: what the project builds - its "kind", else as before by its "template" (a CCS 3.x library's "CCS 3.3 Library")
    p.templateName = root.get("template").text();
    const Json &kindKey = root.get("kind");
    const std::string kind = lower(trim(kindKey.text()));
    if (kind == "program" || kind == "library") p.kind = kind;
    else {
        if (root.has("kind")) p.kindWritten = kindKey.is(Json::String) ? kindKey.text() : std::string("?");
        p.kind = p.templateName.find("Library") != std::string::npos ? "library" : "program";
    }
    // "references": [ "../fir/fir.pro", { "project": "../tools/gen.pro", "link": false } ]
    const Json &refs = root.get("references");
    for (size_t i = 0; i < refs.size(); ++i) {
        const Json &e = refs.at(i);
        ProjectReference r;
        if (e.is(Json::String)) r.written = trim(e.text());
        else if (e.is(Json::Object)) {
            r.written = trim(e.get("project").text());
            if (e.has("link") && e.get("link").is(Json::Bool)) r.link = e.get("link").boolean();
        }
        if (!r.written.empty()) p.references.push_back(r);
    }
    p.exportsSaid = root.has("exports");
    p.exports = list(root.get("exports").get("include"));
    // "prebuilt": [ { "name", "include": [...], "libraries": { "<target>": [...] | { "Debug": [...], "Release": [...] } } } ]
    const Json &pre = root.get("prebuilt");
    for (size_t i = 0; i < pre.size(); ++i) {
        const Json &e = pre.at(i);
        if (!e.is(Json::Object)) continue;
        PrebuiltLibrary b;
        b.name = trim(e.get("name").text());
        b.include = list(e.get("include"));
        const Json &by = e.get("libraries");
        for (size_t t = 0; by.is(Json::Object) && t < by.size(); ++t) {
            PrebuiltFiles f;
            f.target = by.keyAt(t);
            const Json &v = by.valueAt(t);
            if (v.is(Json::String)) f.debug.push_back(v.text());
            else if (v.is(Json::Array)) f.debug = list(v);
            if (!v.is(Json::Object)) f.release = f.debug;
            else {
                const Json *d = member(v, "Debug"), *r = member(v, "Release");
                if (d) f.debug = d->is(Json::String) ? Words(1, d->text()) : list(*d);
                if (r) f.release = r->is(Json::String) ? Words(1, r->text()) : list(*r);
                if (!d) f.debug = f.release;                 // one of the two serves both
                if (!r) f.release = f.debug;
            }
            b.files.push_back(f);
        }
        if (b.name.empty()) b.name = b.files.empty() || (b.files[0].debug.empty() && b.files[0].release.empty()) ? "(no name)"
                                   : stem(b.files[0].debug.empty() ? b.files[0].release[0] : b.files[0].debug[0]);
        p.prebuilt.push_back(b);
    }
    p.targets = list(root.get("targets"));
    p.emulateOnly = root.get("emulateOnly").boolean();
    p.include = list(root.get("include"));
    p.libraries = list(root.get("libraries"));
    p.exclude = list(root.get("exclude"));
    p.excludeFromBuild = list(root.get("excludeFromBuild"));
    p.dependsOn = list(root.get("dependsOn"));
    p.paths = named(root.get("paths"));
    p.options = root.get("options");
    // 1.28: "structAlignment" - 1, 2, 4, 8 or 16; none, or "default", is 8
    if (root.has("structAlignment") && !readStructAlignment(root.get("structAlignment"), p.structAlignment, p.structAlignmentWritten))
        p.structAlignment = "8";
    // Black's "configurations" is an object keyed "Debug|Windows"; Grey's "buildConfigurations" is a list (a list
    // under "configurations" is how Grey wrote it before)
    const Json &blacks = root.get("configurations");
    if (blacks.is(Json::Object)) p.configurations = blacks;
    p.buildConfigurations = root.get("buildConfigurations").is(Json::Array) ? root.get("buildConfigurations")
                          : blacks.is(Json::Array) ? blacks : Json();

    // "groups": { "Sources": [ ... ] } or { "Sources": { "files": [ ... ], "toolchain": "c90" } }; a list of
    // { "name": ..., "files": ... } is read too
    const Json &groups = root.get("groups");
    for (size_t i = 0; i < groups.size(); ++i) {
        Group g;
        const Json *value;
        if (groups.is(Json::Object)) { g.name = groups.keyAt(i); value = &groups.valueAt(i); }
        else { value = &groups.at(i); g.name = value->get("name").text(); }
        if (value->is(Json::Array)) g.entries = list(*value);
        else if (value->is(Json::Object)) {
            g.entries = list(value->get("files"));
            g.toolchain = trim(value->get("toolchain").text());
        }
        p.groups.push_back(g);
    }

    const Json &build = root.get("build");
    p.target = trim(build.get("target").text());
    p.arguments = list(build.get("args"));
    if (build.has("groups")) { p.namesBuildGroups = true; p.buildGroups = list(build.get("groups")); }

    // **A key nothing reads is said, not dropped in silence** (the user trial of Setup 1.10.5, G3: a "linkOptions"
    // a user wrote did nothing and nothing said so). The outlooks' own keys - "open", the file an outlook shows
    // first - are known too, and (1.16, the audit's I5) Grey's "activeConfiguration" and the project's own "indent" and
    // "tabs", which the outlooks write and docs\GRIDE_Reference.html (Settings) lists: no build reads them, and none should warn.
    static const char *const known[] = { "name", "toolchain", "arch", "language", "template", "targets", "emulateOnly",
                                         "include", "libraries", "exclude", "excludeFromBuild", "dependsOn", "paths",
                                         "options", "configurations", "buildConfigurations", "groups", "build", "open",
                                         "version", "description", "comment", "defines",
                                         "activeConfiguration", "indent", "tabs",
                                         "kind", "references", "exports", "prebuilt",        // 1.22
                                         "structAlignment" };                                // 1.28
    for (size_t i = 0; i < root.size(); ++i) {
        const std::string k = root.keyAt(i);
        bool seen = false;
        for (const char *const *n = known; n != known + sizeof known / sizeof *known && !seen; ++n) seen = k == *n;
        if (!seen) p.unknownKeys.push_back(k);
    }
    if (build.is(Json::Object))
        for (size_t i = 0; i < build.size(); ++i) {
            const std::string k = build.keyAt(i);
            if (k != "target" && k != "args" && k != "groups") p.unknownKeys.push_back("build." + k);
        }
    return true;
}

// ---- files by pattern ----
// An entry of a group is a pattern; a plain name is the pattern that matches one file. A name beats a pattern;
// between two patterns the first group in the file wins; a file is in one group only. The files of one pattern
// are sorted by name without regard to case, so the order is the same everywhere.

namespace {

struct ByName {
    bool operator()(const std::string &a, const std::string &b) const {
        std::string la = lower(a), lb = lower(b);
        return la != lb ? la < lb : a < b;
    }
};

std::string key(const std::string &relativePath) { return lower(forward(tidy(relativePath))); }

}

// an "exclude" entry against a file's project-relative path: the folder part is written out, * and ? are for
// the name
bool excluded(const Words &entries, const std::string &rel) {
    std::string r = forward(rel);
    size_t slash = r.find_last_of('/');
    std::string folder = slash == std::string::npos ? std::string() : r.substr(0, slash);
    std::string name = slash == std::string::npos ? r : r.substr(slash + 1);
    for (size_t i = 0; i < entries.size(); ++i) {
        std::string e = forward(tidy(entries[i]));
        size_t es = e.find_last_of('/');
        std::string ef = es == std::string::npos ? std::string() : e.substr(0, es);
        std::string en = es == std::string::npos ? e : e.substr(es + 1);
        if (same(ef, folder) && matches(en, name)) return true;
    }
    return false;
}

ProjectFiles resolveFiles(const Project &p, FileSystem &fs, const Words &never) {
    ProjectFiles r;
    std::set<std::string> namedFiles, taken;
    for (size_t g = 0; g < p.groups.size(); ++g)
        for (size_t e = 0; e < p.groups[g].entries.size(); ++e)
            if (!wildcard(p.groups[g].entries[e])) namedFiles.insert(key(p.groups[g].entries[e]));

    // the project's own patterns for C files, folder and mask: what "Treat .c as .cpp" leaves to them
    std::vector<std::pair<std::string, std::string> > cPatterns;
    for (size_t g = 0; !p.cAsCpp.empty() && g < p.groups.size(); ++g)
        for (size_t e = 0; e < p.groups[g].entries.size(); ++e) {
            const std::string &entry = p.groups[g].entries[e];
            if (!wildcard(entry) || extension(entry) != ".c") continue;
            std::string e2 = forward(tidy(entry));
            size_t slash = e2.find_last_of('/');
            cPatterns.push_back(std::make_pair(slash == std::string::npos ? std::string() : e2.substr(0, slash),
                                               slash == std::string::npos ? e2 : e2.substr(slash + 1)));
        }

    for (size_t g = 0; g < p.groups.size(); ++g) {
        const Group &group = p.groups[g];
        for (size_t e = 0; e < group.entries.size(); ++e) {
            const std::string &entry = group.entries[e];
            Listed l;
            l.group = group.name;
            l.entry = entry;
            l.pattern = wildcard(entry);
            if (!l.pattern) {
                std::string k = key(entry);
                if (taken.insert(k).second) {
                    ProjectFile f;
                    f.path = combine(p.folder, entry);
                    f.relative = forward(tidy(entry));
                    f.group = group.name;
                    f.entry = entry;
                    f.missing = !fs.isFile(f.path);
                    r.files.push_back(f);
                    l.files.push_back(f.relative);
                }
                r.listed.push_back(l);
                continue;
            }
            std::string e2 = forward(tidy(entry));
            size_t slash = e2.find_last_of('/');
            std::string sub = slash == std::string::npos ? std::string() : e2.substr(0, slash);
            std::string mask = slash == std::string::npos ? e2 : e2.substr(slash + 1);
            if (wildcard(sub)) { r.listed.push_back(l); continue; }       // only the name takes * and ?
            std::string folder = combine(p.folder, sub);
            bool refused = false;
            for (size_t n = 0; n < never.size(); ++n) if (under(never[n], folder)) refused = true;
            if (refused) { r.listed.push_back(l); continue; }
            Words names = fs.list(folder), found;
            for (size_t n = 0; n < names.size(); ++n) {
                const std::string &name = names[n];
                if (name.empty() || name[name.size() - 1] == '\\') continue;          // a folder
                if (!matches(mask, name)) {
                    // "Treat .c as .cpp": a pattern of a C++ extension takes the .c files it would take as .cpp - but
                    // not one a pattern of the project's own asks for ("*.c" in another group keeps its files: 1.4)
                    size_t dot = mask.find_last_of('.');
                    bool asCpp = !p.cAsCpp.empty() && dot != std::string::npos && contains(p.cAsCpp, lower(mask.substr(dot))) &&
                                 matches(mask.substr(0, dot) + ".c", name);
                    for (size_t c = 0; asCpp && c < cPatterns.size(); ++c)
                        if (same(cPatterns[c].first, sub) && matches(cPatterns[c].second, name)) asCpp = false;
                    if (!asCpp) continue;
                }
                if (samePath(combine(folder, name), p.file)) continue;                // the .pro itself
                if (endsWith(name, ".build.log") || endsWith(name, ".build.previous.log") || endsWith(name, ".stamps")) continue;
                found.push_back(name);
            }
            std::sort(found.begin(), found.end(), ByName());
            for (size_t n = 0; n < found.size(); ++n) {
                std::string rel = sub.empty() ? found[n] : sub + "/" + found[n];
                std::string k = key(rel);
                if (namedFiles.count(k) || excluded(p.exclude, rel)) continue;
                if (!taken.insert(k).second) continue;
                ProjectFile f;
                f.path = combine(folder, found[n]);
                f.relative = rel;
                f.group = group.name;
                f.entry = entry;
                r.files.push_back(f);
                l.files.push_back(rel);
            }
            r.listed.push_back(l);
        }
    }
    return r;
}

// ---- settings.json's "build" ----

namespace {

struct Reader {
    const Json &root;
    std::vector<const Json *> old;       // the objects the old keys are in, in the order to try
    std::vector<int> style;              // per object: 0 Black (environment.*), 1 Grey (PascalCase), 2 White (short)

    explicit Reader(const Json &r) : root(r) {}

    const Json *find(const std::string &key, const char *black, const char *grey, const char *white) const {
        const Json &build = root.get("build");
        if (build.has(key)) return &build.get(key);
        for (size_t i = 0; i < old.size(); ++i) {
            const char *name = style[i] == 0 ? black : style[i] == 1 ? grey : white;
            if (name && *name && old[i]->has(name)) return &old[i]->get(name);
        }
        return 0;
    }
    std::string text(const std::string &key, const char *b, const char *g, const char *w, const std::string &fallback = std::string()) const {
        const Json *j = find(key, b, g, w);
        return j && j->is(Json::String) ? trim(j->text()) : fallback;
    }
    Words words(const std::string &key, const char *b, const char *g, const char *w) const {
        const Json *j = find(key, b, g, w);
        return j ? list(*j) : Words();
    }
    // "build.<key>", else the key of the outlook that asks and of no other: what an outlook's own box shows is then
    // what its builds do, where another outlook's tick would change them unseen (1.4)
    bool flagOwn(const std::string &key, const char *b, const char *g, const char *w, bool fallback) const {
        const Json &build = root.get("build");
        if (build.has(key)) return build.get(key).is(Json::Bool) ? build.get(key).boolean() : fallback;
        if (old.empty()) return fallback;
        const char *name = style[0] == 0 ? b : style[0] == 1 ? g : w;
        return name && *name && old[0]->has(name) && old[0]->get(name).is(Json::Bool) ? old[0]->get(name).boolean() : fallback;
    }
    bool flag(const std::string &key, const char *b, const char *g, const char *w, bool fallback) const {
        const Json *j = find(key, b, g, w);
        return j && j->is(Json::Bool) ? j->boolean() : fallback;
    }
};

}

void treatCAsCpp(Project &p, const BuildSettings &s, const Definitions &d) {
    p.cAsCpp.clear();
    if (!s.cAsCpp) return;
    const LanguageDef *cpp = d.language("C++");
    if (!cpp) return;
    bool is = false;
    if (!p.language.empty()) {
        std::string l = lower(p.language);                  // "C++11", "Cpp11", "C++"
        is = l.find("++") != std::string::npos || l.compare(0, 3, "cpp") == 0;
    } else {
        for (size_t g = 0; g < p.groups.size() && !is; ++g)
            for (size_t e = 0; e < p.groups[g].entries.size() && !is; ++e)
                is = contains(cpp->extensions, extension(p.groups[g].entries[e]));
    }
    if (is) p.cAsCpp = cpp->extensions;
}

BuildSettings readBuildSettings(const Json &settings, const std::string &outlook) {
    BuildSettings s;
    if (!settings.is(Json::Object)) return s;
    Reader r(settings);
    int first = same(outlook, "Grey") ? 1 : same(outlook, "White") ? 2 : 0;
    for (int k = 0; k < 3; ++k) {
        int which = (first + k) % 3;
        r.old.push_back(which == 0 ? &settings.get("environment") : &settings);
        r.style.push_back(which);
    }
    s.root = r.text("root", "grideRoot", "GrideRoot", "root");
    s.include = r.text("include", "grideIncludeDir", "GrideIncludeDir", "include");
    s.lib = r.text("lib", "grideLibDir", "GrideLibDir", "lib");
    s.includes = r.words("includes", "sharedIncludes", "SharedIncludes", "includes");
    s.libraries = r.words("libraries", "sharedLibraries", "SharedLibraries", "libraries");
    s.compiler = r.text("compiler", "defaultCompiler", "DefaultCompiler", "compiler", "auto");
    s.windowsRuntime = lower(r.text("windowsRuntime", "windowsRuntime", "WindowsRuntime", "windowsRuntime", "auto"));
    if (s.windowsRuntime != "grt" && s.windowsRuntime != "msvc") s.windowsRuntime = "auto";
    s.vcvars = r.text("vcvars", "vcvars", "Vcvars", "vcvars");
    s.ti = r.text("ti", "tiCompilerDir", "TiCompilerDir", "ti");
    s.tilib = r.text("tilib", "tiLibDir", "TiLibDir", "tilib");
    s.askNative = r.flag("askNative", "askNativeTools", "AskNativeTools", "askNative", true);
    s.cAsCpp = r.flagOwn("cAsCpp", "treatCAsCpp", "TreatCAsCpp", "cAsCpp", false);
    const Json &build = settings.get("build");
    s.paths = named(build.has("paths") ? build.get("paths") : settings.get("paths"));
    if (s.compiler.empty()) s.compiler = "auto";
    return s;
}

}}

// ---- name lists written as patterns (3.4, "an existing .pro that lists names") ----
// For the files of one kind in one folder (*.cpp in backend/): when the groups' names of that kind are together
// exactly the files of that kind there, the group that names the most of them takes the pattern in place of
// its names, at the place of the first; the other groups keep their names, which beat the pattern. Nothing is
// lost by it at that moment: every group gives the files it gave. Otherwise the names stay.

namespace gride { namespace compile {

std::vector<Group> compacted(const Project &p, FileSystem &fs, const Words &never, const Definitions &d) {
    std::vector<Group> groups = p.groups;
    struct Kind { std::string folder, ext; std::vector<size_t> count; std::set<std::string> names; };
    std::vector<Kind> kinds;
    for (size_t g = 0; g < groups.size(); ++g)
        for (size_t e = 0; e < groups[g].entries.size(); ++e) {
            const std::string &entry = groups[g].entries[e];
            if (wildcard(entry)) return p.groups;                  // already by pattern: left as written
            std::string rel = forward(tidy(entry));
            if (absolute(entry) || startsWith(rel, "../") || extension(rel).empty()) continue;
            size_t slash = rel.find_last_of('/');
            std::string folder = slash == std::string::npos ? std::string() : rel.substr(0, slash);
            std::string ext = extension(rel);
            size_t k = 0;
            while (k < kinds.size() && !(same(kinds[k].folder, folder) && kinds[k].ext == ext)) ++k;
            if (k == kinds.size()) { Kind kind; kind.folder = folder; kind.ext = ext; kind.count.assign(groups.size(), 0); kinds.push_back(kind); }
            ++kinds[k].count[g];
            kinds[k].names.insert(lower(leaf(rel)));
        }
    for (size_t k = 0; k < kinds.size(); ++k) {
        const Kind &kind = kinds[k];
        std::string folder = combine(p.folder, kind.folder);
        bool refused = false;
        for (size_t n = 0; n < never.size(); ++n) if (under(never[n], folder)) refused = true;
        if (refused) continue;
        std::set<std::string> there;
        Words names = fs.list(folder);
        for (size_t n = 0; n < names.size(); ++n) {
            const std::string &name = names[n];
            if (name.empty() || name[name.size() - 1] == '\\' || extension(name) != kind.ext) continue;
            if (samePath(combine(folder, name), p.file)) continue;
            std::string rel = kind.folder.empty() ? name : kind.folder + "/" + name;
            if (excluded(p.exclude, rel)) continue;
            there.insert(lower(name));
        }
        if (there != kind.names) continue;
        // "Treat .c as .cpp": the pattern would take the folder's .c files as well - one the project does not name
        // would come into the build by the rewriting, so the names stay (1.4)
        if (!p.cAsCpp.empty() && contains(p.cAsCpp, kind.ext)) {
            bool adds = false;
            for (size_t n = 0; n < names.size() && !adds; ++n) {
                const std::string &name = names[n];
                if (name.empty() || name[name.size() - 1] == '\\' || extension(name) != ".c") continue;
                std::string rel = kind.folder.empty() ? name : kind.folder + "/" + name;
                if (excluded(p.exclude, rel)) continue;
                bool named = false;
                for (size_t g = 0; g < groups.size() && !named; ++g)
                    for (size_t e = 0; e < groups[g].entries.size() && !named; ++e) named = same(forward(tidy(groups[g].entries[e])), rel);
                if (!named) adds = true;
            }
            if (adds) continue;
        }
        size_t most = 0;
        for (size_t g = 1; g < groups.size(); ++g) if (kind.count[g] > kind.count[most]) most = g;
        // A language compiled as one run takes its first file as the program's own, and a pattern gives its
        // files by name: where the first file would not stay first, it keeps its name in front of the pattern
        // ("primes.shl", "*.shl") - a name beats a pattern, so it is first and the others follow by name.
        std::string firstOfKind, firstByName;
        const LanguageDef *language = d.languageOf("x" + kind.ext);
        if (language && d.compiledAsOne(*language)) {
            for (size_t e = 0; e < groups[most].entries.size(); ++e) {
                std::string rel = forward(tidy(groups[most].entries[e]));
                size_t slash = rel.find_last_of('/');
                std::string f = slash == std::string::npos ? std::string() : rel.substr(0, slash);
                if (absolute(groups[most].entries[e]) || !same(f, kind.folder) || extension(rel) != kind.ext) continue;
                std::string name = leaf(rel);
                if (firstOfKind.empty()) firstOfKind = name;
                if (firstByName.empty() || ByName()(name, firstByName)) firstByName = name;
            }
        }
        bool keepFirst = !firstOfKind.empty() && !same(firstOfKind, firstByName);
        Words kept;
        bool placed = false;
        for (size_t e = 0; e < groups[most].entries.size(); ++e) {
            std::string rel = forward(tidy(groups[most].entries[e]));
            size_t slash = rel.find_last_of('/');
            std::string f = slash == std::string::npos ? std::string() : rel.substr(0, slash);
            bool ofKind = !wildcard(rel) && !absolute(groups[most].entries[e]) && same(f, kind.folder) && extension(rel) == kind.ext;
            if (!ofKind) { kept.push_back(groups[most].entries[e]); continue; }
            if (placed) continue;
            if (keepFirst) kept.push_back(groups[most].entries[e]);
            kept.push_back((kind.folder.empty() ? std::string() : kind.folder + "/") + "*" + kind.ext);
            placed = true;
        }
        groups[most].entries = kept;
    }
    return groups;
}

}}

// ---- what an outlook writes (3.4, "What an outlook writes") ----

namespace gride { namespace compile {

namespace {

// a file's path as an entry has it: relative to the project with '/', or whole when it is not under the project
std::string entryFor(const Project &p, const std::string &file) {
    std::string f = tidy(file);
    return under(p.folder, f) && !samePath(p.folder, f) ? forward(relative(p.folder, f)) : forward(f);
}

std::string folderPart(const std::string &rel) {
    size_t slash = rel.find_last_of('/');
    return slash == std::string::npos ? std::string() : rel.substr(0, slash);
}

// the entry of the project that names this file, as (group, entry) indices; false when none does
bool namedAt(const Project &p, const std::string &file, size_t &group, size_t &entry) {
    for (size_t g = 0; g < p.groups.size(); ++g)
        for (size_t e = 0; e < p.groups[g].entries.size(); ++e)
            if (!wildcard(p.groups[g].entries[e]) && samePath(combine(p.folder, p.groups[g].entries[e]), file)) { group = g; entry = e; return true; }
    return false;
}

// the group a file is in as the project stands, or "" - and the entry that gave it
std::string groupOf(const Project &p, FileSystem &fs, const std::string &file, std::string *entry = 0) {
    ProjectFiles all = resolveFiles(p, fs, neverMatched(p));
    for (size_t i = 0; i < all.files.size(); ++i)
        if (samePath(all.files[i].path, file)) { if (entry) *entry = all.files[i].entry; return all.files[i].group; }
    return std::string();
}

Group &groupNamed(Project &p, const std::string &name) {
    for (size_t g = 0; g < p.groups.size(); ++g) if (same(p.groups[g].name, name)) return p.groups[g];
    Group made;
    made.name = name;
    p.groups.push_back(made);
    return p.groups.back();
}

}

Words neverMatched(const Project &p) {
    Words never;
    never.push_back(combine(p.folder, "out"));
    never.push_back(combine(p.folder, "obj"));
    if (p.configurations.is(Json::Object))
        for (size_t i = 0; i < p.configurations.size(); ++i) {
            const Json &c = p.configurations.valueAt(i);
            const char *keys[2] = { "outDir", "objDir" };
            for (int k = 0; k < 2; ++k) {
                std::string dir = trim(c.get(keys[k]).text());
                if (dir.empty()) continue;
                dir = combine(p.folder, dir);
                if (!samePath(dir, p.folder)) addOnce(never, tidy(dir));
            }
        }
    return never;
}

bool addFile(Project &p, FileSystem &fs, const Definitions &d, const std::string &group, const std::string &file, std::string &note) {
    std::string f = tidy(file);
    if (!groupOf(p, fs, f).empty()) return false;                       // a name or a pattern has it already
    std::string rel = entryFor(p, f);
    bool inside = under(p.folder, f) && !samePath(p.folder, f);
    bool changed = false;
    // taken out before ("exclude" names it): the entry that keeps it out goes, and a pattern may have it again
    for (size_t i = 0; i < p.exclude.size();)
        if (!wildcard(p.exclude[i]) && same(forward(tidy(p.exclude[i])), rel)) { p.exclude.erase(p.exclude.begin() + i); changed = true; }
        else ++i;
    if (changed && !groupOf(p, fs, f).empty()) {
        note = rel + " is no longer in \"exclude\"";
        return true;
    }
    Group &g = groupNamed(p, group);
    std::string folder = folderPart(rel), ext = extension(rel);
    // names are how this project lists files of this kind in this folder: one more name
    bool byName = !inside || ext.empty() || excluded(p.exclude, rel);
    for (size_t k = 0; k < p.groups.size() && !byName; ++k)
        for (size_t e = 0; e < p.groups[k].entries.size() && !byName; ++e) {
            const std::string &entry = p.groups[k].entries[e];
            if (wildcard(entry) || absolute(entry)) continue;
            std::string er = forward(tidy(entry));
            if (same(folderPart(er), folder) && extension(er) == ext) byName = true;
        }
    Words never = neverMatched(p);
    for (size_t n = 0; n < never.size() && !byName; ++n) if (under(never[n], f)) byName = true;
    if (!byName) {
        // no entry covers the folder: its pattern, the file's own name before it where the language's first file is
        // the program's own and this is the group's first of the kind
        std::string pattern = (folder.empty() ? std::string() : folder + "/") + "*" + ext;
        const LanguageDef *language = d.languageOf("x" + ext);
        bool first = true;
        for (size_t e = 0; e < g.entries.size(); ++e) if (extension(g.entries[e]) == ext) first = false;
        Words before = g.entries;
        if (language && d.compiledAsOne(*language) && first) g.entries.push_back(rel);
        g.entries.push_back(pattern);
        ProjectFiles all = resolveFiles(p, fs, never);
        size_t came = 0;
        bool has = false;
        for (size_t i = 0; i < all.files.size(); ++i) {
            if (samePath(all.files[i].path, f)) has = true;
            else if (same(all.files[i].group, g.name) && all.files[i].entry == pattern) ++came;
        }
        if (has) {
            // said only where the pattern brought more than the file asked for: a new project's first file needs no line
            std::string head = g.name + ": " + pattern + " is written for " + rel;
            if (came == 1) note = head + " - 1 more file of the folder is in the project with it";
            else if (came > 1) { char n[24]; std::sprintf(n, "%lu", static_cast<unsigned long>(came)); note = head + " - " + n + " more files of the folder are in the project with it"; }
            return true;
        }
        g.entries = before;                                             // the file is not there yet, or another group's pattern would not let it in
    }
    g.entries.push_back(rel);
    return true;
}

bool removeFile(Project &p, FileSystem &fs, const std::string &file, std::string &note) {
    std::string f = tidy(file);
    size_t g = 0, e = 0;
    bool changed = false;
    if (namedAt(p, f, g, e)) {
        p.groups[g].entries.erase(p.groups[g].entries.begin() + e);
        changed = true;
    }
    // a pattern gives it (or gives it now that its name is gone): "exclude" keeps it out of every group
    std::string entry, group = groupOf(p, fs, f, &entry);
    if (!group.empty()) {
        std::string rel = entryFor(p, f);
        p.exclude.push_back(rel);
        note = rel + " is in \"exclude\" now: " + entry + " of " + group + " would take it";
        changed = true;
    }
    return changed;
}

// A file renamed: its named entry follows. One a pattern gave stays given where a pattern takes the new name too
// (util.cpp to tools.cpp under *.cpp). Where none does, the group whose pattern gave the old name takes the new one, as
// Add to Project would (1.21): b.c renamed b.cpp under *.c left the project without a word - the user's report of
// 2026-12-23, whose build then held .c files alone and refused the cpp11 selected for it, "the first file I
// encountering is .c".
bool renameFile(Project &p, FileSystem &fs, const Definitions &d, const std::string &from, const std::string &to, std::string &note) {
    size_t g = 0, e = 0;
    if (namedAt(p, tidy(from), g, e)) {
        p.groups[g].entries[e] = entryFor(p, to);
        return true;
    }
    const std::string was = forward(entryFor(p, tidy(from))), now = forward(entryFor(p, tidy(to)));
    std::string group;
    for (size_t k = 0; k < p.groups.size(); ++k) {
        Words patterns;
        for (size_t i = 0; i < p.groups[k].entries.size(); ++i) if (wildcard(p.groups[k].entries[i])) patterns.push_back(p.groups[k].entries[i]);
        if (excluded(patterns, now)) return false;
        if (group.empty() && excluded(patterns, was)) group = p.groups[k].name;
    }
    if (group.empty() || excluded(p.exclude, was)) return false;
    return addFile(p, fs, d, group, to, note);
}

bool namesAsPatterns(Project &p, FileSystem &fs, const Definitions &d, std::string &note) {
    std::vector<Group> after = compacted(p, fs, neverMatched(p), d);
    std::string said;
    for (size_t g = 0; g < after.size() && g < p.groups.size(); ++g) {
        if (after[g].entries == p.groups[g].entries) continue;
        said +=(said.empty() ? "" : "; ") + after[g].name + ": " + join(after[g].entries, ", ");
    }
    if (said.empty()) return false;
    p.groups = after;
    note = "the project's lists of names are written as patterns, which give the same files - " + said;
    return true;
}

}}