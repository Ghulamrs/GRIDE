// workspace.cpp - the exported class: toolchain.json and the settings read once, a project read by every plan.
#include "context.h"

#include <sstream>

namespace gride { namespace compile {

namespace {

bool parsed(std::string text, Json &into, std::string &error) {
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    into = Json::parse(text, error);
    return error.empty();
}

bool readJson(FileSystem &fs, const std::string &file, Json &into, std::string &problem) {
    std::string text, error;
    if (!fs.read(file, text)) { problem = (fs.isFile(file) ? "cannot read " : "there is no ") + file; return false; }
    if (!parsed(text, into, error)) { problem = file + ": " + error; return false; }
    return true;
}

// **A definition file that is not there or does not read does not stop the builds** (1.20; the user: "Such a huge file -
// any few character changed, whole file got scratched"): the block carries the file as it was when it was built
// (builtIn), and that copy stands for it. What is wrong is said with its line and column, as a warning of every build
// until the file is mended, and kept for the one that must know the file itself was read (Workspace::compatibility).
// False: the block holds no copy that reads - `why` then says both.
bool readDefinitionFile(WorkspaceData &d, const std::string &file, const std::string &name, const std::string &what, Json &into, std::string &why) {
    if (readJson(*d.fs, file, into, why)) return true;
    std::string inner;
    if (!parsed(builtIn(name), into, inner)) { why += "; and the copy built into compile " GRIDE_COMPILE_NUMBER " does not read"; return false; }
    const std::string said = name + " is not read - " + why + " - the built-in " + what + " of compile " GRIDE_COMPILE_NUMBER " are in use";
    Problem p;
    p.severity = "warning";
    p.file = file;
    p.text = said;
    d.problems.push_back(p);
    d.notRead.push_back(said);
    return true;
}

Problem problem(const std::string &severity, const std::string &file, const std::string &text) {
    Problem p;
    p.severity = severity;
    p.file = file;
    p.text = text;
    return p;
}

}

Workspace::Workspace() : data_(new WorkspaceData()) {}
Workspace::Workspace(const Workspace &other) : data_(new WorkspaceData(*other.data_)) {}
Workspace &Workspace::operator=(const Workspace &other) {
    if (this != &other) { WorkspaceData *copy = new WorkspaceData(*other.data_); delete data_; data_ = copy; }
    return *this;
}
Workspace::~Workspace() { delete data_; }

Workspace Workspace::load(const Paths &paths, FileSystem &fs, Environment &env) {
    Workspace w;
    WorkspaceData &d = *w.data_;
    d.paths = paths;
    d.fs = &fs;
    d.env = &env;

    Json shipped, rules, user, settings;
    std::string why;
    if (!readDefinitionFile(d, paths.shippedToolchain, "toolchain.json", "definitions", shipped, why)) {
        d.problems.push_back(problem("error", paths.shippedToolchain, "toolchain.json: " + why + " - nothing can be planned without it"));
        return w;
    }
    d.builtInToolchain = !d.notRead.empty();
    // the compatibility rules, beside toolchain.json and laid over it; without them the parts are held to nothing
    const std::string rulesFile = combine(parent(paths.shippedToolchain), "compatibility.json");
    if (readDefinitionFile(d, rulesFile, "compatibility.json", "compatibility rules", rules, why)) shipped = withCompatibility(shipped, rules);
    else {
        d.notRead.push_back("compatibility.json: " + why + " - the parts of the toolchain are not held to each other");
        d.problems.push_back(problem("warning", rulesFile, d.notRead.back()));
    }
    Json all = shipped;
    if (!paths.userToolchain.empty() && fs.isFile(paths.userToolchain)) {
        if (readJson(fs, paths.userToolchain, user, why)) { all = merged(shipped, withOptionNames(user, shipped)); d.defs.userChanges = user.size() > 0; }
        else d.problems.push_back(problem("warning", paths.userToolchain, "the user's toolchain.json is not read: " + why));
    }
    Words wrong, unruly;
    bool changed = d.defs.userChanges;
    d.defs = readDefinitions(all, wrong, &unruly);
    d.defs.userChanges = changed;
    for (size_t i = 0; i < wrong.size(); ++i) d.problems.push_back(problem("error", paths.shippedToolchain, wrong[i]));
    for (size_t i = 0; i < unruly.size(); ++i) d.problems.push_back(problem("warning", rulesFile, unruly[i]));

    if (!paths.settings.empty() && fs.isFile(paths.settings)) {
        if (readJson(fs, paths.settings, settings, why)) d.settings = readBuildSettings(settings, paths.outlook);
        else d.problems.push_back(problem("warning", paths.settings, "settings.json is not read, the defaults stand: " + why));
    }
    return w;
}

std::vector<Problem> Workspace::problems() const { return data_->problems; }

Plan Workspace::plan(const Request &request) const { return makePlan(*data_, request); }

std::vector<Listed> Workspace::files(const std::string &project) const {
    Project p;
    std::string why;
    if (!readProject(project, *data_->fs, p, why)) return std::vector<Listed>();
    treatCAsCpp(p, data_->settings, data_->defs);
    return resolveFiles(p, *data_->fs, Words()).listed;
}

namespace {

// the project as the .pro has it where it can be read - its configurations name folders no pattern takes from -
// with the groups and "exclude" the outlook holds in place of the file's
Project heldProject(const WorkspaceData &d, const std::string &project, const ProjectEntries &held) {
    Project p;
    std::string why;
    if (!readProject(project, *d.fs, p, why)) {
        p = Project();
        p.file = tidy(project);
        p.folder = parent(p.file);
        p.name = stem(project);
    }
    std::vector<Group> groups;
    for (size_t g = 0; g < held.groups.size(); ++g) {
        Group made;
        made.name = held.groups[g].name;
        const Group *was = p.group(made.name);
        if (was) made.toolchain = was->toolchain;
        made.entries = held.groups[g].entries;
        groups.push_back(made);
    }
    p.groups = groups;
    p.exclude = held.exclude;
    treatCAsCpp(p, d.settings, d.defs);
    return p;
}

EntriesChange answer(const Project &p, const ProjectEntries &held, bool changed, const std::string &note) {
    EntriesChange r;
    r.changed = changed;
    r.note = note;
    if (!changed) { r.entries = held; return r; }
    for (size_t g = 0; g < p.groups.size(); ++g) {
        FileGroup made;
        made.name = p.groups[g].name;
        made.entries = p.groups[g].entries;
        r.entries.groups.push_back(made);
    }
    r.entries.exclude = p.exclude;
    return r;
}

}

std::vector<Listed> Workspace::files(const std::string &project, const ProjectEntries &held) const {
    Project p = heldProject(*data_, project, held);
    return resolveFiles(p, *data_->fs, neverMatched(p)).listed;
}

EntriesChange Workspace::withFile(const std::string &project, const ProjectEntries &held, const std::string &group, const std::string &file) const {
    Project p = heldProject(*data_, project, held);
    std::string note;
    bool changed = addFile(p, *data_->fs, data_->defs, group, file, note);
    return answer(p, held, changed, note);
}

EntriesChange Workspace::withoutFile(const std::string &project, const ProjectEntries &held, const std::string &file) const {
    Project p = heldProject(*data_, project, held);
    std::string note;
    bool changed = removeFile(p, *data_->fs, file, note);
    return answer(p, held, changed, note);
}

EntriesChange Workspace::renamed(const std::string &project, const ProjectEntries &held, const std::string &from, const std::string &to) const {
    Project p = heldProject(*data_, project, held);
    std::string note;
    bool changed = renameFile(p, *data_->fs, data_->defs, from, to, note);
    return answer(p, held, changed, note);
}

EntriesChange Workspace::asPatterns(const std::string &project, const ProjectEntries &held) const {
    Project p = heldProject(*data_, project, held);
    std::string note;
    bool changed = namesAsPatterns(p, *data_->fs, data_->defs, note);
    return answer(p, held, changed, note);
}

EntriesChange Workspace::writeAsPatterns(const std::string &project) const {
    EntriesChange r;
    FileSystem &fs = *data_->fs;
    Project p;
    std::string why, text;
    if (!readProject(project, fs, p, why)) { r.note = why; return r; }
    if (p.foreign) { r.note = leaf(project) + " is a CCS 3.x project, which GRIDE reads and never writes - left as it is"; return r; }
    treatCAsCpp(p, data_->settings, data_->defs);
    fs.read(project, text);
    bool bom = text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0;
    if (bom) text.erase(0, 3);
    Json root = Json::parse(text, why);
    const Json &groups = root.get("groups");
    if (!groups.is(Json::Object)) { r.note = leaf(project) + ": its groups are not written as the one format has them, and it is left as it is"; return r; }
    std::string note;
    if (!namesAsPatterns(p, fs, data_->defs, note)) { r.note = leaf(project) + ": left as it is - its lists are patterns already, or name a part of what their folders hold"; return r; }
    // every group in its place, a group written as { files, toolchain } kept in that form
    Json written = Json::object();
    for (size_t i = 0; i < groups.size(); ++i) {
        const Group *g = p.group(groups.keyAt(i));
        Json entries = Json::array();
        if (g) for (size_t e = 0; e < g->entries.size(); ++e) entries.push(Json::fromText(g->entries[e]));
        if (groups.valueAt(i).is(Json::Object)) {
            Json kept = groups.valueAt(i);
            kept.set("files", entries);
            written.set(groups.keyAt(i), kept);
        } else written.set(groups.keyAt(i), entries);
    }
    root.set("groups", written);
    // 1.28: a struct member alignment of 8, the default - 8 or "default" - is not written
    if (root.has("structAlignment") && defaultStructAlignment(root.get("structAlignment"))) root.remove("structAlignment");
    if (!fs.write(project, (bom ? std::string("\xEF\xBB\xBF") : std::string()) + root.document())) { r.note = "cannot write " + project; return r; }
    ProjectEntries none;
    r = answer(p, none, true, leaf(project) + ": " + note);
    return r;
}

std::map<std::string, std::string> Workspace::userNames() const {
    std::map<std::string, std::string> names(data_->settings.paths.begin(), data_->settings.paths.end());
    Context cx(*data_);
    for (int round = 0; round < 8; ++round) {               // $(TI_PATH)/pdk: a name of another
        bool changed = false;
        for (std::map<std::string, std::string>::iterator it = names.begin(); it != names.end(); ++it) {
            Words used = namesIn(it->second);
            for (size_t i = 0; i < used.size(); ++i) {
                std::map<std::string, std::string>::const_iterator by = names.find(used[i]);
                if (by == names.end() || by == it) continue;
                it->second = replaceAll(it->second, "$(" + used[i] + ")", by->second);
                changed = true;
            }
        }
        if (!changed) break;
    }
    for (std::map<std::string, std::string>::iterator it = names.begin(); it != names.end(); ++it) it->second = cx.expand(it->second);
    return names;
}

std::string Workspace::cppFileOf(const std::vector<std::string> &files) const {
    const Definitions &d = data_->defs;
    // a Shalimar program's C stays C beside its C++, as the plan compiles it: "uses" says which of the two a function is
    for (size_t i = 0; i < files.size(); ++i) {
        const LanguageDef *language = d.languageOf(files[i]);
        if (language && d.compiledAsOne(*language)) return std::string();
    }
    for (size_t i = 0; i < files.size(); ++i) if (d.makesCpp(files[i])) return files[i];
    return std::string();
}

std::vector<CompilerOption> Workspace::compilerOptions(std::vector<std::string> &tabs, std::map<std::string, std::string> &aliases) const {
    const Definitions &d = data_->defs;
    tabs = d.optionTabs;
    aliases = d.optionAliases;
    std::vector<CompilerOption> r;
    for (size_t i = 0; i < d.options.size(); ++i) {
        const OptionDef &o = d.options[i];
        CompilerOption c;
        c.id = o.id; c.tab = o.tab; c.label = o.label; c.hint = o.hint; c.control = o.control;
        c.choices = o.choices;
        c.debugDefault = o.defaultFor("Debug");
        c.releaseDefault = o.defaultFor("Release");
        r.push_back(c);
    }
    return r;
}

std::string Workspace::toolVersion(const std::string &program, std::string &said) const {
    said.clear();
    const Definitions &d = data_->defs;
    for (size_t i = 0; i < d.tools.size(); ++i) {
        Words names = d.tools[i].names();
        bool is = false;
        for (size_t n = 0; n < names.size() && !is; ++n) is = same(names[n], leaf(program));
        if (!is) continue;
        std::string version = Context(*data_).versionOf(d.tools[i], program);
        if (version.empty()) continue;              // Microsoft's link.exe has GRIDE's link's name, and no version here
        said = d.tools[i].versionSaid(version);
        // or it does not go with a part beside it, by the interfaces the two share (1.19)
        if (said.empty() && !(d.tools[i].needs.empty() && d.tools[i].has.empty())) {
            Context cx(*data_);
            Words apart = incompatible(d, partsBeside(cx, parent(program), std::string()));
            const std::string me = d.tools[i].name + " " + version;
            for (size_t a = 0; a < apart.size() && said.empty(); ++a)
                if (apart[a].compare(0, me.size() + 5, me + " and ") == 0 || apart[a].find(" and " + me + " do not go together") != std::string::npos) said = apart[a];
        }
        return version;
    }
    return std::string();
}

std::vector<std::string> Workspace::compatibility(const std::string &folder, std::vector<std::string> &table) const {
    std::vector<std::string> unchecked;
    return compatibility(folder, table, unchecked);
}

std::vector<std::string> Workspace::compatibility(const std::string &folder, std::vector<std::string> &table, std::vector<std::string> &unchecked) const {
    Context cx(*data_);
    const Definitions &d = data_->defs;
    const std::string where = tidy(folder.empty() ? cx.programFolder : folder);
    table.clear();
    // a file that was not read: the parts were held to the block's own copy, not to what the folder says of itself
    unchecked = data_->notRead;
    size_t tools = 0;
    const std::vector<Part> parts = partsBeside(cx, where, std::string(), &tools);
    if (tools == 0) {
        size_t there = 0;
        for (size_t i = 0; i < d.tools.size(); ++i) {
            Words names = d.tools[i].names();
            for (size_t n = 0; n < names.size(); ++n) if (cx.fs.isFile(combine(where, names[n]))) { ++there; break; }
        }
        std::ostringstream count;
        count << there;
        unchecked.push_back(there == 0 ? "there is no tool in " + where + " - nothing was held to anything" :
                            there == 1 ? "the one tool in " + where + " said no version to hold it by - nothing was held to anything" :
                            "none of the " + count.str() + " tools in " + where + " said a version to hold it by - nothing was held to anything");
    }
    return incompatible(d, parts, &table);
}

std::string Workspace::describe() const {
    // "as built in": the file beside the program was not read, and the block's own copy stands for it (1.20)
    const std::string which = data_->builtInToolchain ? (data_->defs.userChanges ? "as built in, with the user's changes" : "as built in")
                                                      : (data_->defs.userChanges ? "with the user's changes" : "as shipped");
    return std::string("compile ") + GRIDE_COMPILE_NUMBER + ", toolchain.json " + which + "; from " + tidy(data_->paths.programFolder);
}

const char *version() { return GRIDE_COMPILE_VERSION; }

std::string builtInDefinitions(const std::string &name) { return builtIn(name); }

std::string windowsCommandLine(const std::string &program, const std::vector<std::string> &argv) { return commandLine(program, argv); }

std::vector<std::string> splitCommandLine(const std::string &line) { return cutWords(line); }

}}
