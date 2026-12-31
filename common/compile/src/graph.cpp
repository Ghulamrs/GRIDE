// graph.cpp - the graph of references (1.22, the workspace design of Setup 1.10.47): what the .pro files say of each
// other. A project's "references" name the projects it uses, by their .pro; the graph is every project one or several
// roots reach, dependencies first. It is read from the files and nothing is run: the planner asks it of the project it
// plans (plan.cpp), an outlook of its workspace (Workspace::graph), gride-plan of a .grws.
#include "context.h"

#include <map>
#include <set>

namespace gride { namespace compile {

bool readForPlan(const Context &cx, const std::string &file, const std::string &given, Project &p, std::string &why, std::string *unread) {
    std::string edits = given;
    if (edits.empty() && isCcs3Project(file)) {
        std::string problem;
        if (!readCcsEditsFrom(cx.fs, file, stem(file), "ccs3", edits, problem)) {
            edits.clear();
            if (unread) *unread = problem;
        }
    }
    return readProject(file, cx.fs, p, why, edits);
}

namespace {

std::string key(const std::string &path) { return lower(tidy(path)); }

// the folder the projects of a message are shown from: the workspace's where it holds them all, else the deepest one
// they share - "app\app.pro, filters\filters.pro" - else none, and they are shown whole
std::string shownFrom(const std::string &workspace, const Words &files) {
    if (files.empty()) return std::string();
    bool all = !workspace.empty();
    for (size_t i = 0; all && i < files.size(); ++i) all = under(workspace, files[i]);
    if (all) return tidy(workspace);
    std::string common = parent(tidy(files[0]));
    for (size_t i = 1; i < files.size() && !common.empty(); ++i)
        while (!common.empty() && !under(common, files[i])) {
            const std::string up = parent(common);
            common = up == common ? std::string() : up;
        }
    return common;
}

std::string shown(const std::string &from, const std::string &file) {
    return from.empty() || !under(from, file) ? tidy(file) : relative(from, file);
}

// what a project builds for, in words: "x86_64-windows only"
std::string buildsFor(const Project &p) {
    Words allowed = p.targets;
    if (!p.arch.empty()) allowed.push_back(p.arch);
    return join(allowed, ", ");
}

class Reader {
public:
    Reader(const WorkspaceData &w, const Request &r) : w_(w), cx_(w), r_(r), t_(0) {}
    ReadGraph run(const Words &roots);

private:
    const WorkspaceData &w_;
    Context cx_;
    const Request &r_;
    const TargetDef *t_;
    std::vector<GraphNode> nodes_;                 // in the order they were read
    std::vector<GraphProject> projects_;           // at the same places
    std::vector<std::vector<bool> > named_;        // per reference: its $(NAME)s are known
    std::vector<int> state_;                       // 0 not visited yet, 1 on the way down, 2 done
    std::vector<int> path_;                        // the projects on the way down, the deepest last
    std::vector<int> order_;                       // dependencies first
    std::vector<std::vector<int> > rings_;         // each the projects of one ring, in order
    std::map<std::string, int> byKey_;             // -1: not there, or not read
    std::map<std::string, std::string> why_;       // why it was not read
    std::vector<Problem> problems_;
    std::set<std::string> said_;

    void say(const std::string &severity, const std::string &file, const std::string &text) {
        if (!said_.insert(severity + "\n" + text).second) return;
        Problem p;
        p.severity = severity;
        p.file = file;
        p.text = text;
        problems_.push_back(p);
    }
    int node(const std::string &file, std::string &why);
    void visit(int i);
    Reader(const Reader &);
    Reader &operator=(const Reader &);
};

// a project read once, however many reach it
int Reader::node(const std::string &file, std::string &why) {
    const std::string k = key(file);
    std::map<std::string, int>::const_iterator at = byKey_.find(k);
    if (at != byKey_.end()) {
        if (at->second < 0) why = why_[k];
        return at->second;
    }
    GraphNode n;
    std::string unread;
    if (!cx_.fs.isFile(file)) why = "not there";
    else if (!readForPlan(cx_, file, std::string(), n.project, why, &unread)) { if (why.empty()) why = "it does not read"; }
    else why.clear();
    if (!why.empty()) {
        byKey_[k] = -1;
        why_[k] = why;
        return -1;
    }
    n.output = projectOutput(cx_, n.project, r_.configuration, *t_, r_.workspaceFolder);
    GraphProject g;
    g.project = n.project.file;
    g.name = n.project.name;
    g.kind = n.project.kind;
    g.output = n.output.writes ? n.output.file : std::string();
    g.builds = n.output.builds;
    // a reference's path is the .pro's folder's, with the names its lists may use filled in ($(WorkspaceDir), the user's)
    const Named names = projectNames(cx_, n.project, r_.workspaceFolder, n.output.configName, *t_);
    std::vector<bool> known;
    for (size_t i = 0; i < n.project.references.size(); ++i) {
        const ProjectReference &written = n.project.references[i];
        Words unknown;
        Reference ref;
        ref.link = written.link;
        ref.project = combine(n.project.folder, fillNames(cx_, names, written.written, &unknown));
        if (!unknown.empty())
            say("error", n.project.file, n.project.name + "'s reference \"" + written.written + "\": $(" + unknown[0] +
                ") is not a known name - name it under \"paths\" in the .pro or in settings.json");
        known.push_back(unknown.empty());
        g.references.push_back(ref);
    }
    const int i = static_cast<int>(nodes_.size());
    nodes_.push_back(n);
    projects_.push_back(g);
    named_.push_back(known);
    state_.push_back(0);
    byKey_[k] = i;
    return i;
}

// depth first, a project's references in the order written: the same projects always build in the same order
void Reader::visit(int i) {
    state_[i] = 1;
    path_.push_back(i);
    for (size_t k = 0; k < projects_[i].references.size(); ++k) {
        const Reference ref = projects_[i].references[k];         // a copy: reading another project moves the lists
        if (!named_[i][k]) { nodes_[i].uses.push_back(-1); continue; }
        std::string why;
        const int j = node(ref.project, why);
        nodes_[i].uses.push_back(j);
        if (j < 0) {
            const std::string &written = nodes_[i].project.references[k].written;
            say("error", projects_[i].project, why == "not there"
                ? projects_[i].name + " references " + written + ", which is not there (" + ref.project + ")"
                : projects_[i].name + " references " + written + ", which cannot be read: " + why);
            continue;
        }
        if (state_[j] == 1) {
            // a ring: the projects from j down to this one, and j again closes it
            std::vector<int> ring;
            size_t from = path_.size();
            while (from > 0 && path_[from - 1] != j) --from;
            if (from > 0) --from;
            for (size_t p = from; p < path_.size(); ++p) ring.push_back(path_[p]);
            rings_.push_back(ring);
            continue;
        }
        if (state_[j] == 0) visit(j);
        if (state_[j] == 2 && projects_[j].level + 1 > projects_[i].level) projects_[i].level = projects_[j].level + 1;
    }
    path_.pop_back();
    state_[i] = 2;
    order_.push_back(i);
}

ReadGraph Reader::run(const Words &roots) {
    ReadGraph result;
    for (size_t i = 0; i < w_.problems.size(); ++i)
        if (w_.problems[i].severity == "error") problems_.push_back(w_.problems[i]);
    t_ = w_.defs.target(r_.target);
    if (!t_) say("error", std::string(), "toolchain.json knows no target \"" + r_.target + "\"");
    if (!problems_.empty()) { result.graph.problems = problems_; return result; }

    for (size_t r = 0; r < roots.size(); ++r) {
        std::string why;
        const int i = node(tidy(roots[r]), why);
        if (i < 0) { say("error", roots[r], leaf(roots[r]) + (why == "not there" ? " is not there (" + tidy(roots[r]) + ")" : " cannot be read: " + why)); continue; }
        if (state_[i] == 0) visit(i);
    }

    // the projects in build order, each reference's node given by its place in that order
    std::vector<int> place(nodes_.size(), -1);
    for (size_t i = 0; i < order_.size(); ++i) place[order_[i]] = static_cast<int>(i);
    Words files;
    for (size_t i = 0; i < order_.size(); ++i) {
        GraphNode n = nodes_[order_[i]];
        for (size_t k = 0; k < n.uses.size(); ++k) if (n.uses[k] >= 0) n.uses[k] = place[n.uses[k]];
        result.nodes.push_back(n);
        result.graph.order.push_back(projects_[order_[i]]);
        files.push_back(projects_[order_[i]].project);
    }
    const std::string from = shownFrom(r_.workspaceFolder, files);

    // **A ring is an error**, with the whole ring in the words; a project that references itself is the shortest
    for (size_t r = 0; r < rings_.size(); ++r) {
        Words names, where;
        for (size_t k = 0; k < rings_[r].size(); ++k) {
            names.push_back(projects_[rings_[r][k]].name);
            where.push_back(shown(from, projects_[rings_[r][k]].project));
        }
        names.push_back(projects_[rings_[r][0]].name);
        say("error", projects_[rings_[r].back()].project,
            "a cycle of references: " + join(names, " -> ") + " - none of these is built (" + join(where, ", ") + ")");
    }
    // two projects of one name: an outlook finds a project by its name - in its tree, its Error List, a workspace's "startup"
    std::map<std::string, size_t> byName;
    for (size_t i = 0; i < result.graph.order.size(); ++i) {
        const GraphProject &g = result.graph.order[i];
        std::map<std::string, size_t>::const_iterator first = byName.find(lower(g.name));
        if (first == byName.end()) { byName[lower(g.name)] = i; continue; }
        say("error", g.project, "two projects are named " + g.name + ": " + shown(from, result.graph.order[first->second].project) + " and " + shown(from, g.project));
    }
    // **two projects with one output or object folder** (1.27): two .pro files in one folder take out\ and obj\ alike;
    // each one's Clean and Rebuild then delete its own files there, and empty no shared folder
    for (size_t i = 0; i < result.graph.order.size(); ++i) {
        const ProjectOutput &oi = result.nodes[i].output;
        if (!result.graph.order[i].builds) continue;
        for (size_t j = i + 1; j < result.graph.order.size(); ++j) {
            const ProjectOutput &oj = result.nodes[j].output;
            if (!result.graph.order[j].builds) continue;
            Words both;
            const std::string mine[2] = { oi.outDir, oi.objDir }, theirs[2] = { oj.outDir, oj.objDir };
            for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b)
                if (!mine[a].empty() && samePath(mine[a], theirs[b])) addOnce(both, shown(from, mine[a]));
            if (both.empty()) continue;
            say("note", result.graph.order[j].project, result.graph.order[i].name + " and " + result.graph.order[j].name + " share " + join(both, " and ") +
                ": a Clean or Rebuild of either deletes its own files there, and empties no shared folder");
        }
    }
    // a library linked that does not build for the target: there is nothing to link
    for (size_t i = 0; i < result.graph.order.size(); ++i) {
        const GraphProject &g = result.graph.order[i];
        if (!g.builds) continue;
        for (size_t k = 0; k < g.references.size() && k < result.nodes[i].uses.size(); ++k) {
            const int j = result.nodes[i].uses[k];
            if (j < 0 || !g.references[k].link) continue;
            const GraphProject &used = result.graph.order[j];
            if (used.kind != "library" || used.builds) continue;
            say("error", g.project, g.name + " uses " + used.name + ", which builds for " + buildsFor(result.nodes[j].project) +
                " only - there is nothing to link for " + t_->arch);
        }
    }
    result.graph.problems = problems_;
    return result;
}

}

ReadGraph readGraph(const WorkspaceData &w, const Words &roots, const Request &common) {
    Reader reader(w, common);
    return reader.run(roots);
}

Graph Workspace::graph(const Request &root) const { return graph(Words(1, root.project), root); }

Graph Workspace::graph(const std::vector<std::string> &projects, const Request &common) const {
    return readGraph(*data_, projects, common).graph;
}

// **A workspace's list** (1.22): Black's .grws - { "projects": [ { "path": "app/app.pro" }, { "path": "x.vcxproj",
// "kind": "vs" }, ... ], "startup": "app", ... }. The entries the block can plan - GRIDE's own (no "kind", or
// "gride") that name a .pro or a .pjt - in the list's order, full paths; what the list holds besides is named in
// `skipped`, as it is written. "startup" names a project as Black does, by its name: the .pro's "name", else its file's.
bool workspaceProjectsFrom(FileSystem &fs, const std::string &grws, Words &projects, std::string &active, Words &skipped, std::string &problem) {
    projects.clear();
    skipped.clear();
    active.clear();
    problem.clear();
    std::string text;
    if (!fs.read(grws, text)) { problem = grws + " cannot be read"; return false; }
    std::string why;
    const Json j = Json::parse(text, why);
    if (!why.empty() || !j.is(Json::Object)) {
        problem = leaf(grws) + " is not a workspace file: " + (why.empty() ? std::string("it holds no JSON object") : why);
        return false;
    }
    const std::string folder = parent(grws), startup = j.get("startup").text();
    const Json &list = j.get("projects");
    for (size_t i = 0; i < list.size(); ++i) {
        const Json &e = list.at(i);
        const std::string written = e.is(Json::String) ? e.text() : e.get("path").text();
        const std::string kind = e.is(Json::Object) ? e.get("kind").text("gride") : std::string("gride");
        if (trim(written).empty()) continue;
        const std::string path = combine(folder, trim(written)), ext = extension(path);
        if (!same(kind, "gride") || (ext != ".pro" && ext != ".pjt")) {
            skipped.push_back(written + (same(kind, "gride") ? std::string() : " (" + kind + ")"));
            continue;
        }
        projects.push_back(path);
        if (startup.empty() || !active.empty()) continue;
        std::string name = stem(path), unread;
        Project p;
        if (ext == ".pro" && readProject(path, fs, p, unread) && !trim(p.name).empty()) name = trim(p.name);
        if (same(name, startup)) active = path;
    }
    return true;
}

bool workspaceProjects(const std::string &grws, std::vector<std::string> &projects, std::string &active, std::vector<std::string> &skipped,
                       std::string &problem) {
    return workspaceProjectsFrom(systemFileSystem(), grws, projects, active, skipped, problem);
}

}}
