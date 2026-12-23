// workspace.cpp - the exported class: toolchain.json and the settings read once, a project read by every plan.
#include "context.h"

namespace gride { namespace compile {

namespace {

bool readJson(FileSystem &fs, const std::string &file, Json &into, std::string &problem) {
    std::string text;
    if (!fs.read(file, text)) { problem = "cannot read " + file; return false; }
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    std::string error;
    into = Json::parse(text, error);
    if (!error.empty()) { problem = file + ": " + error; return false; }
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

    Json shipped, user, settings;
    std::string why;
    if (!readJson(fs, paths.shippedToolchain, shipped, why)) {
        d.problems.push_back(problem("error", paths.shippedToolchain, "toolchain.json: " + why + " - nothing can be planned without it"));
        return w;
    }
    Json all = shipped;
    if (!paths.userToolchain.empty() && fs.isFile(paths.userToolchain)) {
        if (readJson(fs, paths.userToolchain, user, why)) { all = merged(shipped, withOptionNames(user, shipped)); d.defs.userChanges = user.size() > 0; }
        else d.problems.push_back(problem("warning", paths.userToolchain, "the user's toolchain.json is not read: " + why));
    }
    Words wrong;
    bool changed = d.defs.userChanges;
    d.defs = readDefinitions(all, wrong);
    d.defs.userChanges = changed;
    for (size_t i = 0; i < wrong.size(); ++i) d.problems.push_back(problem("error", paths.shippedToolchain, wrong[i]));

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
    bool changed = renameFile(p, *data_->fs, from, to);
    return answer(p, held, changed, std::string());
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
    for (size_t i = 0; i < files.size(); ++i) if (data_->defs.makesCpp(files[i])) return files[i];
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
    Context cx(*data_);
    table.clear();
    return incompatible(data_->defs, partsBeside(cx, folder.empty() ? cx.programFolder : folder, std::string()), &table);
}

std::string Workspace::describe() const {
    return std::string("compile ") + GRIDE_COMPILE_NUMBER + ", toolchain.json " +
           (data_->defs.userChanges ? "with the user's changes" : "as shipped") + "; from " + tidy(data_->paths.programFolder);
}

const char *version() { return GRIDE_COMPILE_VERSION; }

std::string windowsCommandLine(const std::string &program, const std::vector<std::string> &argv) { return commandLine(program, argv); }

std::vector<std::string> splitCommandLine(const std::string &line) { return cutWords(line); }

}}
