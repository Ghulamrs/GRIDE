// plan.cpp - the planner: a project, a configuration, a target and an action in; the ordered steps out.
// The rules are the design's section 4, in its order; every name, flag and folder comes from toolchain.json.
#include "context.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>

namespace gride { namespace compile {

namespace {

void say(Plan &plan, const std::string &severity, const std::string &file, const std::string &text) {
    Problem p;
    p.severity = severity;
    p.file = file;
    p.text = text;
    plan.problems.push_back(p);
}

std::string get(const Named &n, const std::string &key) {
    Named::const_iterator it = n.find(key);
    return it == n.end() ? std::string() : it->second;
}

// a header named as one of a compiler's own - the C library's, POSIX's commonest, the Windows SDK's master headers.
// c90 and cpp11 search their own headers after every -I, so a project folder holding one would stand in front of it
// for an #include <...> (1.8): cppparse once listed its own string.h, time.h and windows.h, for the programs it compiles.
bool standardHeaderName(const std::string &name) {
    static const char *const names[] = {
        "assert.h", "complex.h", "ctype.h", "errno.h", "fenv.h", "float.h", "inttypes.h", "iso646.h", "limits.h",
        "locale.h", "math.h", "setjmp.h", "signal.h", "stdalign.h", "stdarg.h", "stdatomic.h", "stdbool.h", "stddef.h",
        "stdint.h", "stdio.h", "stdlib.h", "stdnoreturn.h", "string.h", "tgmath.h", "threads.h", "time.h", "uchar.h",
        "wchar.h", "wctype.h", "unistd.h", "fcntl.h", "dirent.h", "pthread.h", "malloc.h", "memory.h", "io.h",
        "process.h", "conio.h", "direct.h", "windows.h", "winnt.h", "windef.h", "winbase.h", "intrin.h", "excpt.h" };
    for (size_t i = 0; i < sizeof names / sizeof names[0]; ++i) if (name == names[i]) return true;
    return false;
}

// "-I" + dir is one word; "-l " + name is two (the flag ends in a blank)
void flagged(Words &into, const std::string &flag, const std::string &value) {
    if (!flag.empty() && flag[flag.size() - 1] == ' ') { into.push_back(trim(flag)); into.push_back(value); }
    else into.push_back(flag + value);
}

Words one(const std::string &s) { return Words(1, s); }

std::string stampOf(const Step &s) {
    std::string all = s.program;
    for (size_t i = 0; i < s.argv.size(); ++i) all += '\n' + s.argv[i];
    for (size_t i = 0; i < s.environment.size(); ++i) all += '\n' + s.environment[i].first + '=' + s.environment[i].second;
    return stampHash(all);
}

struct Source {
    ProjectFile file;
    const LanguageDef *language;
    const ToolDef *compiler;          // null for assembly
    std::string why, name;            // which rule chose the compiler; the object's name
    bool asCpp;                       // a .c taken as C++: "Treat .c as .cpp" in a C++ project
    Source() : language(0), compiler(0), asCpp(false) {}
};

// object and assembly names: the base name of the source when it is the only one of that name in the build,
// else a name made from its path in the project (src\a.c -> src_a), so two a.c never share one a.obj
void nameObjects(std::vector<Source> &sources) {
    std::map<std::string, int> count;
    for (size_t i = 0; i < sources.size(); ++i) ++count[lower(stem(sources[i].file.path))];
    std::set<std::string> used;
    for (size_t i = 0; i < sources.size(); ++i) {
        std::string s = stem(sources[i].file.path);
        if (count[lower(s)] == 1) { sources[i].name = s; used.insert(lower(s)); }
    }
    for (size_t i = 0; i < sources.size(); ++i) {
        if (!sources[i].name.empty()) continue;
        std::string rel = slashes(sources[i].file.relative);
        if (absolute(rel)) rel = leaf(rel);
        size_t dot = rel.find_last_of('.');
        if (dot != std::string::npos && rel.find('\\', dot) == std::string::npos) rel.erase(dot);
        std::string made;
        for (size_t k = 0; k < rel.size(); ++k) {
            char c = rel[k];
            bool keep = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || (c & 0x80);
            made += keep ? c : '_';
        }
        size_t first = made.find_first_not_of('_');
        made = first == std::string::npos ? std::string("file") : made.substr(first);
        std::string unique = made;
        for (int n = 2; used.count(lower(unique)); ++n) unique = made + "_" + std::to_string(n);
        used.insert(lower(unique));
        sources[i].name = unique;
    }
}

// whether the archive or object at path names Microsoft's C runtime by /DEFAULTLIB, as a library cl built does
bool namesMicrosoftRuntime(FileSystem &fs, const std::string &path, const Words &runtimes) {
    std::string bytes;
    if (!fs.isFile(path) || !fs.read(path, bytes) || bytes.size() > 64u * 1024 * 1024) return false;
    std::string text = lower(bytes);
    for (size_t at = text.find("defaultlib:"); at != std::string::npos; at = text.find("defaultlib:", at + 11)) {
        if (at == 0 || (text[at - 1] != '/' && text[at - 1] != '-')) continue;
        size_t i = at + 11;
        if (i < text.size() && text[i] == '"') ++i;
        size_t start = i;
        while (i < text.size() && text[i] != '"' && static_cast<unsigned char>(text[i]) > ' ') ++i;
        std::string name = text.substr(start, i - start);
        if (endsWith(name, ".lib")) name.erase(name.size() - 4);
        if (contains(runtimes, name)) return true;
    }
    return false;
}

// **What a library holds, by its first object** (1.22; Black's check of a CCS project's libraries, LibraryArchive, taken
// into the block): "elf" for TI ELF, "x64" for a Windows x86-64 COFF object, "coff" for another machine's; "" for a file
// that is no archive or holds no object. The linker members, the long names and import members are passed over.
std::string archiveKind(FileSystem &fs, const std::string &path) {
    std::string b;
    if (!fs.read(path, b) || b.size() < 8 || b.compare(0, 8, "!<arch>\n") != 0) return std::string();
    size_t at = 8;
    while (at + 60 <= b.size()) {
        const std::string name = trim(b.substr(at, 16));
        const long size = std::atol(b.substr(at + 48, 10).c_str());
        const size_t data = at + 60;
        if (size < 0 || data + static_cast<size_t>(size) > b.size()) return std::string();
        const bool special = name == "/" || name == "//" || name == "/SYM64/" || startsWith(name, "__.SYMDEF");
        if (!special && size >= 4) {
            const unsigned char *m = reinterpret_cast<const unsigned char *>(b.data() + data);
            if (m[0] == 0x7F && m[1] == 'E' && m[2] == 'L' && m[3] == 'F') return "elf";
            const unsigned machine = m[0] | (m[1] << 8), second = m[2] | (m[3] << 8);
            if (!(machine == 0 && second == 0xFFFF)) return machine == 0x8664 ? "x64" : "coff";      // not an import member
        }
        at = data + static_cast<size_t>(size) + (size & 1);
    }
    return std::string();
}

}

// ---- a project's names and what its build writes (1.22: out of the planner's head, for the graph as well) ----

Named projectNames(const Context &cx, const Project &p, const std::string &workspaceFolder, const std::string &configName, const TargetDef &t) {
    struct Add {
        static void to(Named &n, const std::string &key, const std::string &value) {
            if (!value.empty() && !n.count(key)) n[key] = value;
        }
        static std::string folder(const std::string &f) { return f.empty() ? f : tidy(f) + "\\"; }
    };
    const Definitions &d = cx.defs;
    Named names;
    for (Named::const_iterator it = p.paths.begin(); it != p.paths.end(); ++it) Add::to(names, it->first, it->second);
    for (Named::const_iterator it = cx.settings.paths.begin(); it != cx.settings.paths.end(); ++it) Add::to(names, it->first, it->second);
    Add::to(names, "ProjectDir", Add::folder(p.folder));
    Add::to(names, "WorkspaceDir", Add::folder(workspaceFolder.empty() ? p.folder : workspaceFolder));
    Add::to(names, "Config", configName);
    Add::to(names, "Arch", t.arch);
    Add::to(names, "TargetFolder", t.folder);                  // 1.22: Win, C6747 - the output folders' own name
    Add::to(names, "GrideRoot", Add::folder(cx.installRoot()));
    Add::to(names, "GrideRoot", Add::folder(cx.programFolder));
    Add::to(names, "GrideInclude", Add::folder(cx.installDir(d.installInclude, cx.settings.include)));
    Add::to(names, "GrideInclude", Add::folder(combine(cx.programFolder, d.installInclude)));
    Add::to(names, "GrideLib", Add::folder(cx.installDir(d.installLib, cx.settings.lib)));
    Add::to(names, "GrideLib", Add::folder(combine(cx.programFolder, d.installLib)));
    for (size_t i = 0; i < d.libraries.size(); ++i) Add::to(names, d.libraries[i].id, Add::folder(cx.findLibraryDir(d.libraries[i])));
    return names;
}

std::string fillNames(const Context &cx, const Named &names, const std::string &entry, Words *unknown) {
    std::string s = entry;
    for (int round = 0; round < 8; ++round) {
        Words used = namesIn(s);
        if (used.empty()) break;
        bool changed = false;
        for (size_t i = 0; i < used.size(); ++i) {
            Named::const_iterator it = names.find(used[i]);
            if (it == names.end()) {
                if (unknown) unknown->push_back(used[i]);
                return s;
            }
            s = replaceAll(s, "$(" + used[i] + ")", it->second);
            changed = true;
        }
        if (!changed) break;
    }
    return cx.expand(s);
}

ProjectOutput projectOutput(const Context &cx, const Project &p, const std::string &configuration, const TargetDef &t,
                            const std::string &workspaceFolder) {
    const Definitions &d = cx.defs;
    ProjectOutput o;
    // A configuration has a name and a kind. The kind is Debug unless the name says Release (Grey's rule, which
    // lets a project name its own - "Release-small"); the Compiler Options, the libraries and the linker's flags
    // go by the kind, the folders and the project's stored configuration by the name.
    o.configName = trim(configuration).empty() ? std::string("Debug") : trim(configuration);
    o.config = lower(o.configName).find("release") != std::string::npos ? "Release" : "Debug";
    // rule 1: a project that names what it builds for builds for nothing else
    Words allowed = p.targets;
    if (!p.arch.empty()) allowed.push_back(p.arch);
    o.builds = allowed.empty() || contains(allowed, t.arch) || contains(allowed, t.ideTarget);
    o.configuration = p.configuration(o.configName, t, cx.fs.isFile(combine(p.folder, "c6747.cmd")));
    std::string folders[2] = { d.outputFolder, d.objectFolder };
    for (int i = 0; i < 2; ++i)
        folders[i] = replaceAll(replaceAll(replaceAll(folders[i], "$(Config)", o.configName), "$(TargetFolder)", t.folder), "$(Arch)", t.arch);
    o.outDir = combine(p.folder, o.configuration.outDir.empty() ? folders[0] : o.configuration.outDir);
    o.objDir = combine(p.folder, o.configuration.objDir.empty() ? folders[1] : o.configuration.objDir);
    o.programName = o.configuration.outputName.empty() ? p.programName() : o.configuration.outputName;
    o.archived = p.library() && d.toolFor(t, "archiver") != 0;
    if (!o.archived) {
        const std::string low = lower(o.programName);
        const char *const libs[] = { ".lib", ".a", ".dll", ".so", ".dylib" };
        for (size_t i = 0; i < sizeof libs / sizeof *libs; ++i) {
            const std::string e = libs[i];
            if (low.size() > e.size() && low.compare(low.size() - e.size(), e.size(), e) == 0) o.refused = true;
        }
        o.file = combine(o.outDir, o.programName + t.programExtension);
    } else {
        const std::string e = extension(o.programName);
        o.file = e == ".lib" || e == ".a" ? combine(p.folder, fillNames(cx, projectNames(cx, p, workspaceFolder, o.configName, t), o.programName, 0))
                                          : combine(o.outDir, o.programName + ".lib");
    }
    const bool cross = !t.host && !t.emulated;
    o.writes = o.builds && !o.refused && (o.archived || !p.library()) && !cross && !(t.emulated && p.emulateOnly);
    return o;
}

namespace {

class Planner {
public:
    Planner(const WorkspaceData &w, const Request &r) : w_(w), r_(r), cx_(w), d_(w.defs), t_(0), debug_(true), shalimar_(false) {}

    Plan run();
    const Words &sharedFolders() const { return sharedDirs_; }

private:
    const WorkspaceData &w_;
    const Request &r_;
    Context cx_;
    const Definitions &d_;
    Plan plan_;
    Project p_;
    const TargetDef *t_;
    Configuration c_;
    std::string config_, configName_;  // the kind (Debug | Release) and the name as asked for
    bool debug_;
    Words linkReads_;                  // what the link reads beside the objects: the project's own linker command file
    Words projectCmds_;                // linker command files among the project's own files (1.5)
    Words projectLibs_;                // libraries among the project's own files, which go to the linker (1.21)
    Words fileDirs_;                  // the folders of the project's sources and headers, in its order (1.8)
    bool shalimar_;                    // a file of the build is of a language compiled as one program
    std::string cppFile_;              // the project's first C++ file, which makes it a C++ project; empty in a C one (1.12)
    std::string outDir_, objDir_;
    Named names_;                      // what a project's lists may use as $(NAME)
    Table table_;
    std::set<std::string> said_;
    std::string runtime_;              // the runtime the link takes, for its line in the log
    std::string packing_;              // the struct member alignment c90 and cpp11 are told (-Zp<n>); "" for 8, the default (1.28)
    std::set<std::string> packingAsked_;   // the compilers whose version was held to it
    void structAlignment();
    void packingFlags(const ToolDef &compiler);
    // 1.22: what the project's references and prebuilt libraries give it - include folders for its compiles, after its
    // own; and for a program files for its link, users first, before its own libraries, each an input of the link
    struct Use {
        std::string file;
        std::string missing;           // what to say where the file is not there, "" for nothing
        bool error;                    // that is an error (a library not built, a prebuilt file); else a warning
        Use() : error(false) {}
    };
    Words useIncludes_;
    Words sharedDirs_;                // its output or object folder where another project's is the same (1.27)
    Words sharedWith_;                // those projects' names
    void findShared();
    Words useHeaders_;                // the headers of the libraries reached: inputs of every compile (1.26)
    std::vector<Use> uses_;
    void references();
    void prebuiltOf(const Project &q, const Named &names, bool links);
    void useLibrary(const std::string &file, const std::string &missing, bool isError);

    void error(const std::string &text, const std::string &file = std::string()) { say(plan_, "error", file, text); }
    void warn(const std::string &text) { if (said_.insert(text).second) say(plan_, "warning", std::string(), text); }
    void note(const std::string &text) { if (said_.insert(text).second) plan_.notes.push_back(text); }

    std::string filled(const std::string &entry);
    Words filled(const Words &entries);
    std::string inProject(const std::string &entry) { return combine(p_.folder, filled(entry)); }
    // **A library the project's "libraries" names by its file name alone is found in GRIDE's own library folders**
    // (1.21, the user's report of 2026-12-23: "In 1.10.45, I'd to give the project the complete/absolute library path
    // of GRIDE/lib"). A bare name was joined to the project's folder, so printf6x.lib was looked for there and the
    // link failed unless the whole path to GRIDE's lib\tms6747 was typed. Now: the project's folder first (a copy of
    // its own wins, as before), then the folders toolchain.json names for the target's libraries, found beside GRIDE
    // (of the Windows C runtime in force, `crt`; "" every one), by its full path; found nowhere, as before, and said
    // with where it was looked for. A name with a folder in it, absolute or relative, or a $(NAME), is as written.
    Words ownLibraryDirs(const std::string &crt) const;
    std::string projectLibrary(const std::string &entry, const Words &gride, bool say);
    // a file the project leaves out of every build, or the configuration out of its own (1.17)
    bool leftOut(const std::string &relative) const { return excluded(p_.excludeFromBuild, relative) || excluded(c_.excludeFromBuild, relative); }
    // a library the link takes as it is: .lib on every target, .a beside it where the target is not Windows (1.21)
    bool linkable(const std::string &path) const {
        return endsWith(path, ".lib") || (endsWith(path, ".a") && t_->arch.find("windows") == std::string::npos);
    }
    // the group's or the project's word names Shalimar's compiler - one whose language is compiled as one program: a
    // Shalimar build, which takes no library of the project's files (as before 1.21)
    bool compilesAsOne(const ToolDef &tool) const {
        for (size_t i = 0; i < tool.languages.size(); ++i) {
            const LanguageDef *l = d_.language(tool.languages[i]);
            if (l && d_.compiledAsOne(*l)) return true;
        }
        return false;
    }
    bool namesShalimar(const std::string &group) const {
        const Group *g = p_.group(group);
        std::string word = g && !g->toolchain.empty() && !same(g->toolchain, "auto") ? g->toolchain : same(p_.toolchain, "auto") ? std::string() : p_.toolchain;
        const ToolDef *named = word.empty() ? 0 : d_.toolOfWord(word);
        return named && compilesAsOne(*named);
    }
    void unlisted(const ProjectFiles &all, const Words &never);
    void makeNames();

    bool usesArch(const ToolDef &tool) const { return !tool.archFlag.empty(); }
    bool codeViewTarget(const ToolDef &tool) const { return debug_ && same(t_->debugInfo, "codeview") && usesArch(tool); }
    bool ownCodeView(const ToolDef &tool) const { return codeViewTarget(tool) && !get(tool.asmSyntaxFlags, "ownCodeView").empty(); }
    bool microsofts(const ToolDef &tool) const { return tool.role == "hostCompiler" && tool.lookupVcvars; }
    bool hostCompiler(const ToolDef &tool) const { return tool.role == "hostCompiler" || tool.role == "hostCxx"; }

    bool optionApplies(const OptionDef &o, const ToolDef &tool) const;
    Words configFlags(const ToolDef &tool, bool lineTable);
    // "Treat .c as .cpp" for this file - not where its group, the project or the settings name a compiler of C alone:
    // files given to c90 by name are C (1.4; with the option on such a group was refused, "c90 does not compile C++")
    // And without the option, in a C++ project (1.12): one C++ file among its sources and headers makes every .c of it
    // C++, where its C++ compiler can be told so (cpp11's -xc++) - one compiler to a project, the user's rule.
    bool cppProject() const {
        if (cppFile_.empty() || !t_ || shalimar_) return false;        // Shalimar's "uses" says C or C++ of each function it calls
        const ToolDef *cpp = d_.toolFor(*t_, "cppCompiler");
        return cpp && !get(cpp->asLanguageFlags, "C++").empty();
    }
    // a C++ compiler that takes no C and can be told a .c is C++: cpp11, by -xc++
    static bool readsCAsCpp(const ToolDef &tool) { return tool.takes("C++") && !tool.takes("C") && !get(tool.asLanguageFlags, "C++").empty(); }
    // the compiler word a file of the group is given: the group's, else the project's, else the settings'; "" is auto
    std::string wordFor(const std::string &group, std::string *from = 0, bool *settingsWord = 0) const {
        const Group *g = p_.group(group);
        if (settingsWord) *settingsWord = false;
        if (g && !g->toolchain.empty() && !same(g->toolchain, "auto") && !groupGivesWay(*g)) { if (from) *from = "the group " + g->name + " names " + g->toolchain; return g->toolchain; }
        if (!p_.toolchain.empty() && !same(p_.toolchain, "auto")) { if (from) *from = "the project names " + p_.toolchain; return p_.toolchain; }
        if (!cx_.settings.compiler.empty() && !same(cx_.settings.compiler, "auto")) {
            if (from) *from = "the settings name " + cx_.settings.compiler;
            if (settingsWord) *settingsWord = true;
            return cx_.settings.compiler;
        }
        return std::string();
    }
    // **The project's compiler wins over a group's** (1.24, the user's decision of 2026-12-29: "the project's pick win,
    // logs overrides"). A group that names a compiler of C or C++ - c90, cpp11, cl - gives way to the project's choice
    // (the project's word, else the settings', else Automatic) for its files: one compiler to a project. Said once a
    // group, in a note, where its files then go to another compiler (choose). A group naming a compiler of neither (the
    // Shalimar compiler) keeps its files, and a CCS 3.x project is compiled as CCS compiled it.
    bool groupGivesWay(const Group &g) const {
        if (same(extension(p_.file), ".pjt")) return false;
        const ToolDef *named = d_.toolOfWord(g.toolchain);
        return named && (named->takes("C") || named->takes("C++"));
    }
    // **The compiler the user selects wins** (1.21, the user's decision of 2026-12-23: "When I selected cpp11 as
    // compiler ... IT fails to run cpp11, instead telling me the first file I encountering is .c and c90 would be
    // required"). cpp11 named by a group, the project or the settings compiles every .c given to it as C++ (-xc++), in
    // a project of .c files alone too, where it was refused, "cpp11 does not compile C: a.c (the project names cpp11)".
    // And one C++ file binds the whole project to cpp11 whatever is selected ("if only one .cpp file exist in a
    // project, you find yourself bound to use cpp11"): a group or project naming c90 no longer keeps its .c files C,
    // and its C++ files are not refused - said once, in a note (choose). A CCS 3.x project is compiled as CCS
    // compiled it (1.14). Automatic is the rule of 1.12 as it was; Shalimar and cl are as they were.
    bool asCpp(const std::string &path, const std::string &group) const {
        if (!same(extension(path), ".c") || d_.language("C++") == 0) return false;
        std::string word = wordFor(group);
        const ToolDef *named = word.empty() ? 0 : d_.toolOfWord(word);
        if (named && readsCAsCpp(*named) && t_ && named->serves(t_->arch) && !same(extension(p_.file), ".pjt")) return true;
        if (cppProject()) return true;
        if (p_.cAsCpp.empty()) return false;
        return !(named && named->takes("C") && !named->takes("C++"));
    }
    // a compiler of C alone named for a file of a project that has a C++ file: the project is bound to its C++
    // compiler, and the selection gives way to it with a note (1.21)
    bool boundToCpp(const ToolDef &named, const LanguageDef &lang) const {
        return !cppFile_.empty() && lang.name == "C++" && named.takes("C") && !named.takes("C++");
    }
    void saidBound(const ToolDef &named, const std::string &from, const ToolDef *own) {
        if (!own) return;
        note(named.name + " is selected (" + from + "), but " + cppFile_ + " is C++, so " +
             (cppProject() ? "the whole project is compiled by " + own->name + ", its .c files as C++" : "its C++ files are compiled by " + own->name));
    }
    void optionEnvironment(const ToolDef &tool, Step &step);
    std::string optionValue(const OptionDef &o);
    void machineEnvironment(const ToolDef &tool, Step &step);
    Words includeFlags(const ToolDef &tool);

    const ToolDef *choose(Source &s);
    const ToolDef *chooseFor(Source &s);
    static std::string bridgeFile(const std::string &file, size_t number) {
        return combine(parent(file), stem(file) + ".bridge" + std::to_string(number) + extension(file));
    }
    Words withIncluded(const Words &files);
    std::map<std::string, Words> includes_;   // the names each file #includes, read once (1.26)
    const Words &includesOf(const std::string &file);
    Words libraryHeadersOf(const Words &files, const Words &own);
    Words bridgesOf(const ToolDef &compiler, const Words &files);
    std::string locate(const ToolDef &tool, const std::string &forFile);
    Step make(const std::string &kind, const ToolDef &tool, const std::string &operation, const std::string &forFile, bool &ok);
    void finish(Step &step, const ToolDef &tool);
    void responseFile(Step &step, const ToolDef &tool, const std::string &file);

    void link(const std::vector<Source> &sources, const Words &objects, const std::string &unit, bool clang, bool native);
    bool hostLibraries(const std::vector<Source> &sources, const std::string &unit, const ToolDef &linker, Step &step);
    bool emulatedLibraries(const std::string &unit);
};

// ---- names a project's lists may use ----

void Planner::makeNames() { names_ = projectNames(cx_, p_, r_.workspaceFolder, configName_, *t_); }

// an entry of a project or of the settings with its $(NAME)s and %NAME%s filled in; a name nobody knows is an
// error that names it and the entry - a compiler given a $(NAME) says something far stranger
std::string Planner::filled(const std::string &entry) {
    Words unknown;
    const std::string s = fillNames(cx_, names_, entry, &unknown);
    if (!unknown.empty()) error("$(" + unknown[0] + ") in \"" + entry + "\" is not a known name: name it under \"paths\" in the .pro or in settings.json", p_.file);
    return s;
}

Words Planner::filled(const Words &entries) {
    Words r;
    for (size_t i = 0; i < entries.size(); ++i) if (!trim(entries[i]).empty()) r.push_back(filled(trim(entries[i])));
    return r;
}

// ---- the Compiler Options ----

bool Planner::optionApplies(const OptionDef &o, const ToolDef &tool) const {
    if (same(o.needs, "lineTable")) return !usesArch(tool) || !t_->debugInfo.empty();
    if (same(o.needs, "emulated")) return t_->emulated;
    if (same(o.needs, "notEmulated")) return !t_->emulated;
    return true;
}

// The flags a compiler is given for the configuration and target, in the order the tool lists its options: a
// check's flagOn / flagOff, a choice's flag unless it is the silent one, a text list's flagEach per entry; an
// option that does not apply to the target writes nothing. A compiler that lists no options takes its
// configFlags. `lineTable` false leaves -g out: a Debug build whose line table nothing here can carry.
Words Planner::configFlags(const ToolDef &tool, bool lineTable) {
    Words r;
    if (tool.options.empty() || d_.options.empty()) {
        std::map<std::string, Named>::const_iterator by = tool.configFlagsByTarget.find(t_->arch);
        std::string flags = by != tool.configFlagsByTarget.end() && by->second.count(config_) ? get(by->second, config_) : get(tool.configFlags, config_);
        r = cutWords(flags);
        if (debug_ && usesArch(tool) && t_->debugInfo.empty()) lineTable = false;
    } else {
        for (size_t i = 0; i < tool.options.size(); ++i) {
            const OptionDef *o = d_.option(tool.options[i]);
            if (!o || !o->environment.empty() || !optionApplies(*o, tool)) continue;
            std::string value = optionValue(*o);
            Words add;
            if (same(o->control, "check")) {
                if (value == "1" && !o->flagOn.empty()) add = cutWords(o->flagOn);
                else if (value == "0" && !o->flagOff.empty()) add = cutWords(o->flagOff);
            } else if (same(o->control, "choice")) {
                if (!value.empty() && value != o->silent && !o->flag.empty()) add = cutWords(replaceAll(o->flag, "$(Value)", value));
            } else if (!o->flagEach.empty()) {
                Words items = split(value, ";\r\n");
                for (size_t k = 0; k < items.size(); ++k) add.push_back(replaceAll(o->flagEach, "$(Item)", filled(items[k])));
            }
            for (size_t k = 0; k < add.size(); ++k) r.push_back(add[k]);
        }
    }
    if (!lineTable) {
        Words kept;
        for (size_t i = 0; i < r.size(); ++i) if (r[i] != "-g") kept.push_back(r[i]);
        r = kept;
    }
    // The emulated target's compilers refuse -g with -O (the C6000 scheduler carries no source position through its
    // packets), and a project's options are one set for every target: a level that builds for Windows stopped every
    // file here. A Debug build keeps -g and is not optimised; a Release build keeps its level and has no line
    // table - and the build says which (1.4).
    if (t_->emulated && usesArch(tool)) {
        std::string level;
        bool g = false;
        for (size_t i = 0; i < r.size(); ++i) {
            if (r[i] == "-g") g = true;
            else if (r[i].size() == 3 && r[i].compare(0, 2, "-O") == 0 && r[i] != "-O0") level = r[i];
        }
        if (g && !level.empty()) {
            const std::string drop = debug_ ? level : std::string("-g");
            Words kept;
            for (size_t i = 0; i < r.size(); ++i) if (r[i] != drop) kept.push_back(r[i]);
            r = kept;
            warn(tool.name + " does not take -g with " + level + " for " + t_->arch + " yet: this " + config_ + " build is made " +
                 (debug_ ? "with -g and without " + level : "with " + level + " and without -g, so it has no line table"));
        }
    }
    return r;
}

// A Compiler Option's value as the project has it, checked against what the option takes (1.4). Black writes "1", "0" and
// one of the choices; a .pro written by hand may hold true, "true" or "-O3". A tick's true and false are read; anything
// else, and a choice the option does not list, is said and the option's default built - "-O3" went to cpp11, which
// knows no -O3 and refused every file with "unknown option".
std::string Planner::optionValue(const OptionDef &o) {
    std::string value = p_.option(d_, config_, o.id);
    const std::string usual = o.defaultFor(config_);
    if (same(o.control, "check")) {
        if (same(value, "true") || same(value, "yes") || same(value, "on")) return "1";
        if (same(value, "false") || same(value, "no") || same(value, "off")) return "0";
        if (value != "1" && value != "0" && value != usual) {
            warn("the project's option " + o.id + " is \"" + value + "\", which is neither 1 nor 0 - built as " + (usual.empty() ? "unset" : usual) + ", its default");
            return usual;
        }
    } else if (same(o.control, "choice") && !o.choices.empty() && !value.empty() && value != usual) {
        bool listed = false;
        for (size_t i = 0; i < o.choices.size(); ++i) if (o.choices[i] == value) listed = true;
        if (!listed) {
            warn("the project's option " + o.id + " is \"" + value + "\", which is not one of " + join(o.choices, ", ") + " - built with " + (usual.empty() ? "none" : usual) + ", its default");
            return usual;
        }
    }
    return value;
}

// the variables a Compiler Option sets (CPP11_DECLINES): set when the option is on, absent when it is off
void Planner::optionEnvironment(const ToolDef &tool, Step &step) {
    for (size_t i = 0; i < tool.options.size(); ++i) {
        const OptionDef *o = d_.option(tool.options[i]);
        if (!o || o->environment.empty()) continue;
        std::string value = optionValue(*o);
        if (same(o->control, "check")) { if (value != "1") continue; }
        else if (value.empty()) continue;
        step.environment.push_back(std::make_pair(o->environment, value));
    }
}

// A tool that is documented to read INCLUDE, LIB or PATH (toolchain.json's "environment") is given Visual
// Studio's folders there, in front of what the variable already holds. No other tool is given them.
void Planner::machineEnvironment(const ToolDef &tool, Step &step) {
    if (!t_->host) return;
    const VisualStudio &vs = cx_.visualStudio();
    if (!vs.found) return;
    for (size_t i = 0; i < tool.environmentNames.size(); ++i) {
        const std::string &name = tool.environmentNames[i];
        Words dirs = name == "INCLUDE" ? vs.includeDirs() : name == "LIB" ? vs.libDirs() : name == "PATH" ? vs.binDirs() : Words();
        if (dirs.empty()) continue;
        std::string already = cx_.env.variable(name);
        step.environment.push_back(std::make_pair(name, join(dirs, ";") + (already.empty() ? std::string() : ";" + already)));
    }
}

// the header folders a compiler is given: the configuration's, the .pro's "include", the settings' shared
// ones, then the installation's own that the compiler reads; a compiler with no include flag takes none, and
// the machine's own compiler is not given the installation's (they would stand in front of its own headers)
Words Planner::includeFlags(const ToolDef &tool) {
    Words r, dirs;
    if (tool.includeFlag.empty()) return r;
    for (size_t i = 0; i < c_.includeDirs.size(); ++i) dirs.push_back(inProject(c_.includeDirs[i]));
    for (size_t i = 0; i < p_.include.size(); ++i) if (!trim(p_.include[i]).empty()) dirs.push_back(inProject(trim(p_.include[i])));
    // 1.22: what the libraries the project reaches export, and the header folders of its prebuilt libraries
    for (size_t i = 0; i < useIncludes_.size(); ++i) addOnce(dirs, useIncludes_[i]);
    Words shared = filled(cx_.settings.includes);
    for (size_t i = 0; i < shared.size(); ++i) dirs.push_back(shared[i]);
    Words own;
    for (size_t i = 0; i < tool.installIncludeDirs.size(); ++i) {
        const std::string &which = tool.installIncludeDirs[i];
        std::string dir = same(which, d_.installLib) || same(which, "lib") ? cx_.installDir(d_.installLib, cx_.settings.lib)
                        : same(which, d_.installInclude) || same(which, "include") ? cx_.installDir(d_.installInclude, cx_.settings.include)
                        : cx_.installDir(which, std::string());
        if (!dir.empty()) addOnce(own, dir);
    }
    if (hostCompiler(tool)) {
        Words theirs, kept;
        std::string a = cx_.installDir(d_.installInclude, cx_.settings.include), b = cx_.installDir(d_.installLib, cx_.settings.lib);
        for (size_t i = 0; i < dirs.size(); ++i) {
            if ((!a.empty() && samePath(dirs[i], a)) || (!b.empty() && samePath(dirs[i], b))) addOnce(theirs, dirs[i]);
            else kept.push_back(dirs[i]);
        }
        dirs = kept;
        if (!theirs.empty()) note(join(theirs, " and ") + " not given to " + tool.name + ": the installation's headers would stand in front of its own");
    } else {
        for (size_t i = 0; i < own.size(); ++i) if (!contains(dirs, own[i])) dirs.push_back(own[i]);
    }
    // the folders of the project's own files (1.8), last: after every folder the project, the settings and the
    // installation name. c90 and cpp11 read their own headers after all of these, which is why a folder holding a
    // header named as one of theirs is not among them (standardHeaderName)
    for (size_t i = 0; i < fileDirs_.size(); ++i) {
        bool named = false;
        for (size_t k = 0; k < dirs.size() && !named; ++k) named = samePath(dirs[k], fileDirs_[i]);
        if (!named) dirs.push_back(fileDirs_[i]);
    }
    for (size_t i = 0; i < dirs.size(); ++i) flagged(r, tool.includeFlag, dirs[i]);
    return r;
}

// ---- struct member alignment (1.28) ----
// **A project's "structAlignment"** - Visual Studio's Struct Member Alignment, cl's /Zp: no member of a struct, union or
// class is aligned beyond n bytes. 1, 2, 4, 8 or 16; 8 is the default (the user, 2026-12-30: "struct alignment's default
// value would be 8"), so a .pro without the key, or with "default", gives nothing, and c90 and cpp11 are told -Zp<n> only
// for another value - as a Compiler Option is, in $(ConfigFlags), so the dry run, the kept log and the step's stamp have
// it and a change compiles every file again. Only a compiler whose toolchain.json entry has a structAlignmentFlag is told
// (not shalimar, the assemblers, the linker). A configuration's own value stands over the project's. A value that is none
// of them is an error naming it, and so is one below what the target takes - the C6747's loads are aligned only, said once.
void Planner::structAlignment() {
    packing_.clear();
    const bool own = !c_.structAlignment.empty() || !c_.structAlignmentWritten.empty();
    const std::string value = own ? c_.structAlignment : p_.structAlignment;
    const std::string written = own ? c_.structAlignmentWritten : p_.structAlignmentWritten;
    if (!written.empty()) {
        error(leaf(p_.file) + "'s \"structAlignment\"" + (own ? " of " + configName_ : std::string()) + " is " + written +
              ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)", p_.file);
        return;
    }
    if (value.empty() || value == "8") return;
    if (t_->leastStructAlignment > 0 && std::atoi(value.c_str()) < t_->leastStructAlignment) {
        error("structAlignment " + value + " is not supported for the " + t_->folder +
              (t_->structAlignmentReason.empty() ? std::string() : ": " + t_->structAlignmentReason), p_.file);
        return;
    }
    packing_ = value;
}

// the compiler's -Zp<n> after its configuration's flags; one that is older than the first of its versions to take it is
// said once, by compatibility.json's "compile-switches" (c90 1.40, cpp11 2.18), and the build goes on
void Planner::packingFlags(const ToolDef &compiler) {
    if (packing_.empty()) return;
    // a compiler of C or C++ that toolchain.json gives no way to be told (cl): said, where it would build in silence
    if (compiler.structAlignmentFlag.empty()) {
        if (compiler.takes("C") || compiler.takes("C++"))
            note("structAlignment " + packing_ + ": " + compiler.name + " is not told it - toolchain.json gives it no structAlignmentFlag, so it builds with its own default");
        return;
    }
    Words given = cutWords(replaceAll(compiler.structAlignmentFlag, "$(Value)", packing_));
    for (size_t k = 0; k < given.size(); ++k) table_["ConfigFlags"].push_back(given[k]);
    if (!packingAsked_.insert(compiler.id).second) return;
    const InterfaceLevels *takes = 0;
    for (size_t i = 0; i < compiler.has.size(); ++i) if (compiler.has[i].id == "compile-switches") takes = &compiler.has[i];
    if (!takes) return;
    const std::string program = cx_.findTool(compiler, t_, 0);
    const std::string version = program.empty() ? std::string() : cx_.versionOf(compiler, program);
    if (version.empty() || takes->at(version) >= 2) return;
    const std::string from = takes->first(2);
    warn(compiler.name + " " + version + " does not take " + join(given, " ") + ", which the project's \"structAlignment\" gives it" +
         (from.empty() ? std::string() : ": " + compiler.name + " " + from + " or later does") + " (compatibility.json)");
}

// ---- rule 3: the compiler of a source ----
// The group's word; else the project's; else the settings'; else auto - the compiler whose role is the
// language's on the target. A named compiler that does not take the language is refused, except one that takes
// several languages (cl): a file of another language then goes to its own compiler. And (1.21) a compiler of C alone
// named in a project that has a C++ file: the project is bound to its C++ compiler, and a note says so.
// a group that names another compiler of C or C++ than its files get says so once, in a note (1.24)
const ToolDef *Planner::choose(Source &s) {
    const ToolDef *chosen = chooseFor(s);
    const Group *g = p_.group(s.file.group);
    if (chosen && g && !g->toolchain.empty() && !same(g->toolchain, "auto") && groupGivesWay(*g) && d_.toolOfWord(g->toolchain) != chosen) {
        const std::string choice = !p_.toolchain.empty() && !same(p_.toolchain, "auto") ? "the project names " + p_.toolchain
                                 : !cx_.settings.compiler.empty() && !same(cx_.settings.compiler, "auto") ? "the settings name " + cx_.settings.compiler
                                 : "the project's compiler is Automatic";
        note("the group " + g->name + " names " + g->toolchain + ", but a project has one compiler (" + choice + "): its files are compiled by " + chosen->name);
    }
    return chosen;
}

const ToolDef *Planner::chooseFor(Source &s) {
    const LanguageDef &lang = *s.language;
    std::string from;
    bool settingsWord = false;
    std::string word = wordFor(s.file.group, &from, &settingsWord);
    std::string ext = extension(s.file.path);
    const ToolDef *own = d_.toolFor(*t_, lang.role);
    // The settings' word is the compiler a project that names none is given where it can be - not a rule over every
    // project: "cl" there refused every tms6747 build ("cl does not build for tms6747"). Where its compiler does not take
    // the file or the target, the file's own does (the review of 2026-12-02). "cpp11" there takes every C file as C++
    // since 1.21 (asCpp), where it gave them to c90 with a note.
    if (settingsWord) {
        const ToolDef *named = d_.toolOfWord(word);
        if (!named || !named->takes(lang.name) || !named->serves(t_->arch)) {
            if (named && named->serves(t_->arch) && boundToCpp(*named, lang)) saidBound(*named, from, own);
            else note("the settings name " + word + ", which " + (!named ? "is no compiler toolchain.json knows" : !named->serves(t_->arch) ? "does not build for " + t_->arch : "does not compile " + lang.name) +
                      ": a file's own compiler is used there");
            word.clear();
        }
    }
    if (!word.empty()) {
        const ToolDef *named = d_.toolOfWord(word);
        if (!named) { error("\"" + word + "\" is not a compiler toolchain.json knows (" + from + ")", s.file.path); return 0; }
        if (named->takes(lang.name)) {
            if (!named->serves(t_->arch)) { error(named->name + " does not build for " + t_->arch + " (" + from + ")", s.file.path); return 0; }
            s.why = from;
            if (s.asCpp && !get(named->asLanguageFlags, lang.name).empty()) s.why += ", which reads " + ext + " files as " + lang.name;
            return named;
        }
        if (shalimar_ && !d_.compiledAsOne(lang) && compilesAsOne(*named)) {
            s.why = "by extension (" + ext + " is " + lang.name + "): the program is Shalimar, and calls it";
        } else if (named->languages.size() < 2 && boundToCpp(*named, lang)) {
            saidBound(*named, from, own);
            s.why = "a C++ project (" + cppFile_ + " is C++), bound to its C++ compiler: " + named->name + ", which " + from.substr(0, from.find(" names ")) +
                    " names, compiles C alone";
        } else if (named->languages.size() < 2) {
            error(named->name + " does not compile " + lang.name + ": " + s.file.relative + " (" + from + ")", s.file.path);
            return 0;
        } else s.why = "by extension (" + ext + " is " + lang.name + "; " + named->name + ", which " + from.substr(0, from.find(" names ")) + " names, does not take it)";
    } else {
        s.why = s.asCpp && p_.cAsCpp.empty() ? "a C++ project (" + cppFile_ + " is C++), so its " + ext + " files are C++ too"
              : s.asCpp ? "Treat .c as .cpp is set, and this is a C++ project: " + ext + " is " + lang.name
              : "by extension (" + ext + " is " + lang.name + "; " +
                (p_.toolchain.empty() ? "the project names no compiler" : "the project says " + p_.toolchain) + ")";
    }
    if (!own) error("toolchain.json names no " + lang.role + " for " + t_->arch + ": nothing compiles " + s.file.relative, s.file.path);
    return own;
}

// Shalimar files and those they take in with a line include "file", its path from the including file's folder
Words Planner::withIncluded(const Words &files) {
    Words all = files;
    for (size_t i = 0; i < all.size(); ++i) {
        std::string text;
        if (!cx_.fs.read(all[i], text)) continue;
        const Words lines = split(text, "\r\n");
        for (size_t k = 0; k < lines.size(); ++k) {
            const std::string line = trim(lines[k]);
            const size_t open = line.find('"'), close = line.find('"', open + 1);
            if (!startsWith(line, "include") || close == std::string::npos || trim(line.substr(7, open - 7)) != "") continue;
            const std::string file = combine(parent(all[i]), line.substr(open + 1, close - open - 1));
            bool known = false;
            for (size_t n = 0; n < all.size(); ++n) if (samePath(all[n], file)) known = true;
            if (!known && cx_.fs.isFile(file)) all.push_back(file);
        }
    }
    return all;
}

// **Another project's folders**: a .pro or .pjt beside this one whose output or object folder, for the configuration and
// target asked, is this one's (1.27; the workspace evaluation's F2: ta.pro and tb.pro in one folder share out\ and obj\,
// and tb's Rebuild emptied them, ta's library with them). Such a folder is not emptied: the project's own files go.
void Planner::findShared() {
    sharedDirs_.clear();
    sharedWith_.clear();
    const Words names = cx_.fs.list(p_.folder);
    for (size_t i = 0; i < names.size(); ++i) {
        const std::string name = names[i];
        if (name.empty() || name[name.size() - 1] == '\\' || name[name.size() - 1] == '/') continue;
        const std::string ext = lower(extension(name));
        const std::string file = combine(p_.folder, name);
        if ((ext != ".pro" && ext != ".pjt") || samePath(file, p_.file)) continue;
        Project q;
        std::string why;
        if (!readForPlan(cx_, file, std::string(), q, why, 0)) continue;
        const ProjectOutput o = projectOutput(cx_, q, r_.configuration, *t_, r_.workspaceFolder);
        if (!o.builds) continue;
        bool shares = false;
        const std::string mine[2] = { outDir_, objDir_ }, theirs[2] = { o.outDir, o.objDir };
        for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b)
            if (!theirs[b].empty() && samePath(mine[a], theirs[b])) { addOnce(sharedDirs_, mine[a]); shares = true; }
        if (shares) addOnce(sharedWith_, q.name.empty() ? stem(name) : q.name);
    }
}

// the names a C or C++ file #includes, as written, '/' made '\\'; an #include that names no file (a macro) gives an
// empty name. Read once a plan.
const Words &Planner::includesOf(const std::string &file) {
    const std::string key = lower(file);
    std::map<std::string, Words>::iterator c = includes_.find(key);
    if (c != includes_.end()) return c->second;
    Words names;
    std::string text;
    if (cx_.fs.read(file, text)) {
        const Words lines = split(text, "\r\n");
        for (size_t k = 0; k < lines.size(); ++k) {
            std::string l = trim(lines[k]);
            if (l.empty() || l[0] != '#') continue;
            l = trim(l.substr(1));
            if (!startsWith(l, "include") || (l.size() > 7 && l[7] != ' ' && l[7] != '\t' && l[7] != '"' && l[7] != '<')) continue;
            l = trim(l.substr(7));
            const char close = l.empty() ? 0 : l[0] == '"' ? '"' : l[0] == '<' ? '>' : 0;
            const size_t end = close ? l.find(close, 1) : std::string::npos;
            names.push_back(end == std::string::npos || end == 1 ? std::string() : replaceAll(l.substr(1, end - 1), "/", "\\"));
        }
    }
    return includes_.insert(std::make_pair(key, names)).first->second;
}

// **Which headers of the libraries reached a compile reads** (1.26): its files' #include lines, followed through the
// project's own headers and the libraries' - a name written is a header whose path ends with it (./ and ../ aside).
// A compile that reads none of them is not compiled again when they change. An #include by a macro, which names no
// file, makes every header of the libraries an input: what it takes in cannot be said.
Words Planner::libraryHeadersOf(const Words &files, const Words &own) {
    Words found;
    if (useHeaders_.empty()) return found;
    Words queue = files;
    for (size_t i = 0; i < queue.size(); ++i) {
        const Words names = includesOf(queue[i]);
        for (size_t n = 0; n < names.size(); ++n) {
            if (names[n].empty()) return useHeaders_;
            std::string name = names[n];
            while (startsWith(name, ".\\") || startsWith(name, "..\\")) name = name.substr(name.find('\\') + 1);
            if (name.empty()) continue;
            for (int pass = 0; pass < 2; ++pass) {
                const Words &pool = pass ? useHeaders_ : own;
                for (size_t h = 0; h < pool.size(); ++h) {
                    const std::string path = replaceAll(pool[h], "/", "\\");
                    if (!(samePath(path, name) || endsWith(path, "\\" + name))) continue;
                    bool queued = false;
                    for (size_t q = 0; q < queue.size() && !queued; ++q) queued = samePath(queue[q], pool[h]);
                    if (!queued) queue.push_back(pool[h]);
                    if (pass) addOnce(found, pool[h]);
                }
            }
        }
    }
    return found;
}

// **A Shalimar program's calls to C and C++** go through bridges, one for each function it declares with "uses": -S writes
// their assembly beside the program's, as <name>.bridge<N> with its ending. Which there are, the compiler alone knows, so
// it is asked: a line "// ---- <function>" for each, in order. A program it refuses has none, and its compile says why.
Words Planner::bridgesOf(const ToolDef &compiler, const Words &files) {
    Words functions;
    const OperationDef *op = compiler.operation("listBridges");
    const std::string program = op ? cx_.findTool(compiler, t_, 0) : std::string();
    if (program.empty()) return functions;
    // "uses <real> = mean(v[n]: real)" declares one; "uses sqrt" borrows a function of the library, which has no bridge
    bool may = false;
    std::string text, said;
    for (size_t i = 0; i < files.size() && !may; ++i) {
        if (!cx_.fs.read(files[i], text)) continue;
        for (size_t at = text.find("uses"); at != std::string::npos && !may; at = text.find("uses", at + 4)) {
            const size_t next = text.find_first_not_of(" \t", at + 4);
            may = next != std::string::npos && text[next] == '<';
        }
    }
    if (!may || !cx_.env.output(program, fill(op->args, table_), p_.folder, said)) return functions;
    const std::string mark = "// ---- ";
    const Words lines = split(said, "\r\n");
    for (size_t i = 0; i < lines.size(); ++i) if (startsWith(lines[i], mark)) functions.push_back(trim(lines[i].substr(mark.size())));
    return functions;
}

// rule 7: where a tool is; not found, it stays in the plan under its file name with every place looked in said
std::string Planner::locate(const ToolDef &tool, const std::string &forFile) {
    Words looked;
    std::string found = cx_.findTool(tool, t_, &looked);
    if (!found.empty()) return found;
    std::string text = tool.name + " not found (looked in " + join(looked, ", ") + ")";
    if (said_.insert(text).second) error(text, forFile);
    return tool.exe;
}

void Planner::finish(Step &step, const ToolDef &tool) {
    step.tool = tool.id;
    step.directory = p_.folder;
    step.encoding = tool.outputEncoding;
    step.diagnostics = tool.diagnostics;
    step.stamp = stampOf(step);
    // The tool itself is part of what a step is: a compiler replaced where it stood - a Setup upgrade - left every
    // step "up to date" with the old one's objects (the review of 2026-12-02). Its time goes into the stamp.
    long long when = cx_.fs.modified(step.program);
    if (when) step.stamp = stampHash(step.stamp + "@" + std::to_string(when));
}

// a line Windows would refuse goes into a file of arguments, where the tool takes one: the link's, and the archive's (1.22)
void Planner::responseFile(Step &step, const ToolDef &tool, const std::string &file) {
    if (commandLine(step.program, step.argv).size() <= 30000 || tool.responseFile.empty()) return;
    std::string text;
    for (size_t i = 0; i < step.argv.size(); ++i) text += commandLine(step.argv[i], Words()) + "\r\n";
    plan_.files.push_back(std::make_pair(file, text));
    Table t;
    t["File"] = one(file);
    step.argv = fill(tool.responseFile, t);
}

Step Planner::make(const std::string &kind, const ToolDef &tool, const std::string &operation, const std::string &forFile, bool &ok) {
    Step step;
    step.kind = kind;
    const OperationDef *op = tool.operation(operation);
    if (!op) { error("toolchain.json: " + tool.id + " has no \"" + operation + "\" operation", forFile); ok = false; return step; }
    if (tool.contract != 1) {
        char number[16];
        std::snprintf(number, sizeof number, "%d", tool.contract);
        error("toolchain.json: " + tool.id + " keeps contract " + number + ", and this GRIDE knows contract 1", forFile);
        ok = false;
        return step;
    }
    step.program = locate(tool, forFile);
    Words unknown;
    step.argv = fill(op->args, table_, &unknown);
    if (op->args.find("$(Optimise)") != std::string::npos)
        note("toolchain.json: $(Optimise) in " + tool.id + "'s " + operation + " is no longer filled - use Compiler Options");
    for (size_t i = 0; i < unknown.size(); ++i)
        error("toolchain.json: $(" + unknown[i] + ") in " + tool.id + "'s " + operation + " is not a placeholder", forFile);
    ok = true;
    return step;
}

// **A source in the project's folders that no group takes** (1.21, the user's case of 2026-12-23): a group of
// "Sources": ["*.c"], and b.c renamed b.cpp outside GRIDE (or in White, which has no rename) - the pattern no longer
// took it, the build left it out without a word, and the link missed its functions. Said once, as a warning, and the
// build goes on. Only the folders the project's own patterns and named files reach (not every folder below the
// project's, not the output and object folders), only a source a tool of the target takes - C, C++, assembly, and on
// the emulated target a linker command file that speaks of MEMORY or SECTIONS - and never a header, a library (kept
// beside the sources often enough, linked or not), a file any configuration leaves out, or a CCS 3.x project's, whose
// .pjt is CCS's list.
void Planner::unlisted(const ProjectFiles &all, const Words &never) {
    if (p_.foreign) return;
    Words folders;
    for (size_t g = 0; g < p_.groups.size(); ++g)
        for (size_t e = 0; e < p_.groups[g].entries.size(); ++e) {
            const std::string entry = forward(tidy(p_.groups[g].entries[e]));
            const size_t slash = entry.find_last_of('/');
            const std::string sub = slash == std::string::npos ? std::string() : entry.substr(0, slash);
            if (wildcard(sub)) continue;
            const std::string folder = tidy(combine(p_.folder, sub));
            bool refused = false;
            for (size_t n = 0; n < never.size(); ++n) if (under(never[n], folder)) refused = true;
            if (!refused) addOnce(folders, folder);
        }
    std::set<std::string> taken;
    for (size_t i = 0; i < all.files.size(); ++i) taken.insert(lower(tidy(all.files[i].path)));
    const Configuration debug = p_.configuration("Debug", *t_), release = p_.configuration("Release", *t_);
    Words found;
    for (size_t f = 0; f < folders.size(); ++f) {
        Words names = cx_.fs.list(folders[f]);
        std::sort(names.begin(), names.end());
        for (size_t n = 0; n < names.size(); ++n) {
            const std::string &name = names[n];
            if (name.empty() || name[name.size() - 1] == '\\') continue;          // a folder
            const std::string path = combine(folders[f], name);
            if (taken.count(lower(tidy(path))) || samePath(path, p_.file) || d_.header(path)) continue;
            const LanguageDef *lang = d_.languageOf(path);
            bool source = lang && (lang->role == "cCompiler" || lang->role == "cppCompiler" || d_.assembly(*lang));
            if (!source && t_->emulated && endsWith(name, ".cmd")) {
                std::string text;
                source = cx_.fs.read(path, text) && (text.find("MEMORY") != std::string::npos || text.find("SECTIONS") != std::string::npos);
            }
            if (!source) continue;
            const std::string rel = forward(relative(p_.folder, path));
            if (excluded(p_.exclude, rel) || leftOut(rel) || excluded(debug.excludeFromBuild, rel) || excluded(release.excludeFromBuild, rel)) continue;
            found.push_back(rel);
        }
    }
    if (found.empty()) return;
    const size_t shown = found.size() > 4 ? 3 : found.size();
    std::string names;
    for (size_t i = 0; i < shown; ++i) names += (i == 0 ? "" : i + 1 == found.size() ? " and " : ", ") + found[i];
    if (shown < found.size()) {
        char more[32];
        std::snprintf(more, sizeof more, " and %u more", static_cast<unsigned>(found.size() - shown));
        names += more;
    }
    if (found.size() == 1)
        warn(names + " is in the project's folder and no group takes it, so it is not built - add it to a group (Add to Project)");
    else
        warn(names + " are in the project's folders and no group takes them, so they are not built - add them to a group (Add to Project)");
}

// ---- what a project's references and prebuilt libraries give it (1.22, the workspace design's 4.4 to 4.7) ----

void Planner::useLibrary(const std::string &file, const std::string &missing, bool isError) {
    for (size_t i = 0; i < uses_.size(); ++i) if (samePath(uses_[i].file, file)) return;
    Use u;
    u.file = file;
    u.missing = missing;
    u.error = isError;
    uses_.push_back(u);
}

// **Prebuilt libraries** (4.6): a project's "prebuilt" entries - its own, and those of the libraries it reaches, which
// go up to the program that links them. The header folders go to the compiles; where `links`, the files of the target
// and configuration go to the link, each checked: a file not there is an error when the link would run, no entry for
// the target and a file of the other target's kind are warnings.
void Planner::prebuiltOf(const Project &q, const Named &names, bool links) {
    const std::string whose = leaf(q.file);
    for (size_t i = 0; i < q.prebuilt.size(); ++i) {
        const PrebuiltLibrary &pb = q.prebuilt[i];
        for (size_t k = 0; k < pb.include.size(); ++k) {
            if (trim(pb.include[k]).empty()) continue;
            Words unknown;
            const std::string dir = combine(q.folder, fillNames(cx_, names, trim(pb.include[k]), &unknown));
            if (!unknown.empty()) { error("$(" + unknown[0] + ") in prebuilt library " + pb.name + "'s \"" + pb.include[k] + "\" is not a known name: name it under \"paths\" in the .pro or in settings.json", q.file); continue; }
            if (!cx_.fs.isDirectory(dir)) warn("prebuilt library " + pb.name + ": its header folder " + relativeUp(p_.folder, dir) + " is not there (" + whose + ")");
            addOnce(useIncludes_, dir);
        }
        if (!links) continue;
        const PrebuiltFiles *by = pb.forTarget(t_->arch, t_->ideTarget, t_->folder);
        const Words files = !by ? Words() : config_ == "Release" ? by->release : by->debug;
        if (files.empty()) {
            warn("prebuilt library " + pb.name + " names no file for " + t_->arch + (by ? " " + configName_ : std::string()) + " - nothing of it is linked (" + whose + ")");
            continue;
        }
        for (size_t k = 0; k < files.size(); ++k) {
            if (trim(files[k]).empty()) continue;
            Words unknown;
            const std::string file = combine(q.folder, fillNames(cx_, names, trim(files[k]), &unknown));
            if (!unknown.empty()) { error("$(" + unknown[0] + ") in prebuilt library " + pb.name + "'s \"" + files[k] + "\" is not a known name: name it under \"paths\" in the .pro or in settings.json", q.file); continue; }
            useLibrary(file, "prebuilt library " + pb.name + ": " + relativeUp(p_.folder, file) + " is not there (" + whose + ", \"prebuilt\", " + t_->arch + " " + configName_ + ")", true);
            // the other target's kind, by the first object: lnk6x refuses a COFF one, link an ELF one
            const std::string kind = cx_.fs.isFile(file) ? archiveKind(cx_.fs, file) : std::string();
            const bool windows = t_->host && t_->arch.find("windows") != std::string::npos;
            if (windows && kind == "elf")
                warn("prebuilt library " + pb.name + ": " + relativeUp(p_.folder, file) + " is a TI ELF library, of the C6747 - it cannot be linked for " + t_->arch);
            else if (t_->emulated && (kind == "x64" || kind == "coff"))
                warn("prebuilt library " + pb.name + ": " + relativeUp(p_.folder, file) + " holds COFF objects" + (kind == "x64" ? ", a Windows library" : std::string()) +
                     " - " + (d_.toolFor(*t_, "linker") ? d_.toolFor(*t_, "linker")->name : std::string("the linker")) + " links TI ELF alone (rebuild it with --abi=eabi, or from its sources)");
        }
    }
}

// **A reference gives the parent three things** (4.4): the library is built first (the outlook's, by the graph); its
// file goes to the parent's link; its exports go to the parent's compiles - through any depth, every library the
// project reaches by linked references, users before the libraries they use. A library parent takes the include folders
// alone, and its archive holds its own objects. A program referenced, or a reference with "link": false, is build order.
void Planner::references() {
    useIncludes_.clear();
    useHeaders_.clear();
    uses_.clear();
    const bool program = !p_.library();
    std::vector<GraphNode> nodes;
    std::vector<GraphProject> order;
    int root = -1;
    if (!p_.references.empty()) {
        ReadGraph g = readGraph(w_, Words(1, p_.file), r_);
        for (size_t i = 0; i < g.graph.problems.size(); ++i) {
            const Problem &pr = g.graph.problems[i];
            if (pr.severity == "error") error(pr.text, pr.file);
            else if (pr.severity == "warning") warn(pr.text);
            else note(pr.text);
        }
        if (!g.graph.usable()) return;
        nodes = g.nodes;
        order = g.graph.order;
        for (size_t i = 0; i < order.size(); ++i) if (samePath(order[i].project, p_.file)) root = static_cast<int>(i);
    }
    if (root >= 0) {
        // the direct references that give nothing: a program, and build order alone
        for (size_t k = 0; k < order[root].references.size() && k < nodes[root].uses.size(); ++k) {
            const int j = nodes[root].uses[k];
            if (j < 0) continue;
            if (order[j].kind != "library") note(order[j].name + " is a program: it is built first, and nothing of it is linked");
            else if (!order[root].references[k].link) note(order[j].name + " is build order only (\"link\": false): nothing of it is linked");
        }
        // the libraries reached by linked references, users first: depth first with each project's references taken
        // from the last, the reverse of the order they end in - app, filters, fir, iir, window, report
        std::vector<int> seen(order.size(), 0), ended;
        std::vector<std::pair<int, size_t> > stack(1, std::make_pair(root, nodes[root].uses.size()));
        while (!stack.empty()) {
            const int i = stack.back().first;
            size_t &k = stack.back().second;
            if (k == 0) { if (i != root) ended.push_back(i); stack.pop_back(); continue; }
            --k;
            const int j = nodes[i].uses[k];
            if (j < 0 || seen[j] || !order[i].references[k].link || order[j].kind != "library") continue;
            seen[j] = 1;
            stack.push_back(std::make_pair(j, nodes[j].uses.size()));
        }
        for (size_t e = ended.size(); e-- > 0;) {
            const GraphNode &n = nodes[ended[e]];
            const Project &q = n.project;
            const Named names = projectNames(cx_, q, r_.workspaceFolder, configName_, *t_);
            // its exports; none said - the folders of the headers it lists, which its own compiles search (1.8)
            Words given;
            // **A header of a library changed compiles its users again** (1.26): the headers the library lists, with or
            // without "exports"; a compile takes as inputs those its #includes reach (libraryHeadersOf)
            ProjectFiles files = resolveFiles(q, cx_.fs, neverMatched(q));
            for (size_t f = 0; f < files.files.size(); ++f)
                if (!files.files[f].missing && d_.header(files.files[f].path)) addOnce(useHeaders_, files.files[f].path);
            if (q.exportsSaid) {
                for (size_t x = 0; x < q.exports.size(); ++x) if (!trim(q.exports[x]).empty()) addOnce(given, combine(q.folder, fillNames(cx_, names, trim(q.exports[x]), 0)));
            } else {
                for (size_t f = 0; f < files.files.size(); ++f)
                    if (!files.files[f].missing && d_.header(files.files[f].path)) addOnce(given, parent(files.files[f].path));
            }
            for (size_t x = 0; x < given.size(); ++x) addOnce(useIncludes_, given[x]);
            Words shownDirs;
            for (size_t x = 0; x < given.size(); ++x) shownDirs.push_back(relativeUp(p_.folder, given[x]));
            const std::string include = "include " + (shownDirs.empty() ? std::string("nothing") : join(shownDirs, ", ")) +
                                        (q.exportsSaid || given.empty() ? std::string() : " (the folders of its headers: it says no \"exports\")");
            if (!program) {
                note("uses " + q.name + " (library): " + include + " - its library goes to the program that links this one");
                prebuiltOf(q, names, false);
                continue;
            }
            if (!n.output.writes) {
                note("uses " + q.name + " (library): " + include + " - it makes no library for " + t_->arch + ", so nothing of it is linked");
                continue;
            }
            note("uses " + q.name + " (library): " + relativeUp(p_.folder, n.output.file) + "; " + include);
            // the library of a project this run builds first is not there yet in a dry run: no error then
            useLibrary(n.output.file, r_.withReferences ? std::string() :
                       p_.name + " links " + q.name + "'s library " + relativeUp(p_.folder, n.output.file) + ", which is not built - build " + q.name +
                       " first (Black builds it with " + p_.name + "; gride-plan -references)", true);
        }
        // then what the libraries reached link but cannot hold - their prebuilt files and their "libraries" - in that
        // order, which goes up to the program
        for (size_t e = ended.size(); program && e-- > 0;) {
            const GraphNode &n = nodes[ended[e]];
            if (!n.output.writes) continue;
            const Project &q = n.project;
            const Named names = projectNames(cx_, q, r_.workspaceFolder, configName_, *t_);
            prebuiltOf(q, names, true);
            const Words gride = ownLibraryDirs(std::string());
            for (size_t l = 0; l < q.libraries.size(); ++l) {
                const std::string name = trim(q.libraries[l]);
                if (name.empty()) continue;
                std::string file = combine(q.folder, fillNames(cx_, names, name, 0));
                const bool bare = name.find_first_of("\\/:") == std::string::npos && name.find("$(") == std::string::npos;
                for (size_t g = 0; bare && !cx_.fs.isFile(file) && g < gride.size(); ++g)
                    if (cx_.fs.isFile(combine(gride[g], name))) file = combine(gride[g], name);
                useLibrary(file, q.name + "'s library " + name + " is not there (" + file + ") - the link will miss it", false);
            }
        }
    }
    // the project's own prebuilt libraries, last
    prebuiltOf(p_, names_, program);
}

// ---- the build ----

Plan Planner::run() {
    for (size_t i = 0; i < w_.problems.size(); ++i) plan_.problems.push_back(w_.problems[i]);
    if (!plan_.runnable()) return plan_;

    t_ = d_.target(r_.target);
    if (!t_) { error("toolchain.json knows no target \"" + r_.target + "\""); return plan_; }
    std::string why;
    // a .pjt's changes made in GRIDE: as the outlook gives them, else from the file beside the project (ccsEditsFile)
    std::string unread;
    if (!readForPlan(cx_, r_.project, r_.edits, p_, why, &unread)) { error(why, r_.project); return plan_; }
    if (!unread.empty()) note(unread);           // the edits beside a .pjt could not be taken: CCS's own values stand
    treatCAsCpp(p_, cx_.settings, d_);
    // the configuration, the folders and what the build writes: one function, which the graph asks too (1.22)
    const ProjectOutput out = projectOutput(cx_, p_, r_.configuration, *t_, r_.workspaceFolder);
    configName_ = out.configName;
    config_ = out.config;
    debug_ = config_ == "Debug";

    // rule 1: a project that names what it builds for builds for nothing else
    if (!out.builds) {
        Words allowed = p_.targets;
        if (!p_.arch.empty()) allowed.push_back(p_.arch);
        say(plan_, "note", p_.file, p_.name + " builds for " + join(allowed, ", ") + " only - nothing to do for " + t_->arch);
        return plan_;
    }

    c_ = out.configuration;
    outDir_ = out.outDir;
    objDir_ = out.objDir;
    plan_.outputFolder = outDir_;
    plan_.objectFolder = objDir_;
    const std::string programName = out.programName;
    for (size_t i = 0; i < p_.readNotes.size(); ++i) note(leaf(p_.file) + ": " + p_.readNotes[i]);
    // 1.15: a configuration stored in both forms says which fields each gave (the audit's I1), and Black's "optimise",
    // which no command ever took, is said once (I3)
    if (!c_.fromBlack.empty())
        note(leaf(p_.file) + " stores " + configName_ + " in both forms - from Black's \"configurations\" " + c_.blackEntry + ": " +
             join(c_.fromBlack, ", ") + "; from Grey's \"buildConfigurations\" " + c_.greyEntry + ": " +
             (c_.fromGrey.empty() ? std::string("nothing") : join(c_.fromGrey, ", ")));
    if (!c_.optimise.empty())
        note(leaf(p_.file) + "'s \"optimise\": \"" + c_.optimise + "\" of " + c_.blackEntry + " is not read - use Compiler Options");
    if (!p_.kindWritten.empty())
        warn(leaf(p_.file) + "'s \"kind\": \"" + p_.kindWritten + "\" is neither \"program\" nor \"library\" - it is built as a " + p_.kind +
             (p_.templateName.empty() ? std::string() : ", by its \"template\""));
    for (size_t i = 0; i < p_.unknownKeys.size(); ++i)
        warn(leaf(p_.file) + "'s \"" + p_.unknownKeys[i] + "\" is not a key GRIDE reads - it is left out of this build");
    // A library project (its "kind" says library, or its template Library: 1.22) on a target whose toolchain names an
    // archiver (the C6747's ar6x, compile 1.10; Windows' link /LIB, 1.22) packs its objects into a library: "target"
    // names it - a file with .lib or .a where the project says, as CCS's archiver's -o; else <name>.lib among the outputs.
    const bool library = p_.library();
    const ToolDef *archiver = out.archived ? d_.toolFor(*t_, "archiver") : 0;
    // **A project builds a program**: `"target": "x.lib"` was planned as x.lib.exe without a
    // word (the user trial of Setup 1.10.5, G3), and is refused by name.
    if (out.refused) {
        // 1.22: Windows has an archiver too, so a program project is told to be a library one
        if (!library)
            error("\"target\": \"" + programName + "\" names a library, and a project builds a program - make it a library project (\"kind\": \"library\")", p_.file);
        else
            error("\"target\": \"" + programName + "\" names a library, and a project builds a program here - toolchain.json names no archiver "
                  "for " + t_->arch + "; name the program, or give the library's sources to the projects that use it", p_.file);
        return plan_;
    }
    makeNames();
    // the library the "target" names: its $(NAME)s said where they are unknown
    if (archiver && (extension(programName) == ".lib" || extension(programName) == ".a")) filled(programName);
    plan_.program = out.file;

    if (r_.action == Clean || r_.action == Rebuild) {
        // Clean empties a folder, so the folder must lie strictly inside the project's
        std::string both[2] = { objDir_, outDir_ };
        findShared();
        for (int i = 0; i < 2; ++i) {
            if (!under(p_.folder, both[i]) || samePath(p_.folder, both[i]))
                error("Clean refused: " + both[i] + " is not a folder below the project's folder " + p_.folder);
            else if (!contains(sharedDirs_, both[i])) addOnce(plan_.cleans, both[i]);
        }
        if (!sharedDirs_.empty()) {
            Words shownDirs;
            for (size_t i = 0; i < sharedDirs_.size(); ++i) shownDirs.push_back(relative(p_.folder, sharedDirs_[i]));
            note(join(shownDirs, " and ") + (sharedDirs_.size() == 1 ? " is " : " are ") + join(sharedWith_, " and ") + "'s too: " +
                 (r_.action == Clean ? "Clean" : "Rebuild") + " deletes " + p_.name + "'s own files there and empties no shared folder");
        }
        if (r_.action == Clean || !plan_.runnable()) return plan_;
    }
    if (r_.action != Build && r_.action != Rebuild && r_.action != CompileFile) {
        error("the block does not plan this action yet (run, emulate, simulate, debug and convert are the design's step 7)");
        return plan_;
    }

    structAlignment();
    // what the references and the prebuilt libraries give (1.22)
    references();
    if (!plan_.runnable()) return plan_;

    // ---- the files (3.4), and of them the sources of this build ----
    Words never;
    if (!samePath(outDir_, p_.folder)) never.push_back(outDir_);
    if (!samePath(objDir_, p_.folder)) never.push_back(objDir_);
    ProjectFiles all = resolveFiles(p_, cx_.fs, never);
    for (size_t i = 0; i < all.listed.size(); ++i) if (p_.builds(all.listed[i].group)) plan_.listed.push_back(all.listed[i]);

    std::vector<Source> sources;
    Words headers;
    // **The folder of every source and header the project lists is searched for its #includes** (1.8; the user's "Many
    // include files are not being searched from all the paths of the source list!!"). A compiler finds a quoted header
    // beside the file that includes it and nowhere else of the project's: a.c in src/x including "b.h" from src/y, or a
    // board library's sources including the headers of its include folder, failed until each folder was typed into
    // the configuration. The folders are those of the sources this build compiles and of every header the project
    // lists, in the order they are listed, after the ones the project names. A folder holding a header named as a
    // compiler's own (string.h, windows.h) is left out and said: the compiler reads its own headers after every -I, so
    // the project's would stand in front of them - cppparse once listed its own C library for the programs it compiles, and
    // with them its build took platform\windows.h for <windows.h>. Two headers of one name in two folders are said.
    fileDirs_.clear();
    Words standardDirs;
    std::map<std::string, std::string> headerByName;
    for (size_t i = 0; i < all.files.size(); ++i) {
        const ProjectFile &f = all.files[i];
        if (f.missing) continue;
        const bool header = d_.header(f.path) != 0;
        if (!header && (!d_.languageOf(f.path) || !p_.builds(f.group) || leftOut(f.relative))) continue;
        addOnce(fileDirs_, parent(f.path));
        if (!header) continue;
        if (standardHeaderName(lower(leaf(f.path)))) addOnce(standardDirs, parent(f.path));
        std::string &first = headerByName[lower(leaf(f.path))];
        if (first.empty()) first = f.path;
        else if (!samePath(parent(first), parent(f.path)))
            warn("the project has two headers named " + leaf(f.path) + ": " + f.relative + " and " + relative(p_.folder, first) +
                 " - an #include of the name finds the one in " + relative(p_.folder, parent(first)) + ", listed first");
    }
    // a project in one folder has nothing to add: the compiler looks beside the file it compiles, and its command
    // lines - and so its stamps - stay as they were
    if (!standardDirs.empty()) {
        Words kept, said;
        for (size_t i = 0; i < fileDirs_.size(); ++i) {
            if (!contains(standardDirs, fileDirs_[i])) { kept.push_back(fileDirs_[i]); continue; }
            std::string r = relative(p_.folder, fileDirs_[i]);
            said.push_back(r.empty() ? std::string(".") : r);
        }
        fileDirs_ = kept;
        note(join(said, ", ") + (said.size() == 1 ? " holds a header" : " hold headers") + " named as the compiler's own (string.h, windows.h ...): "
             "not searched for the project's #includes, where an #include <...> would take it in front of the compiler's - name it in \"include\" to have it searched");
    }
    if (fileDirs_.size() < 2) fileDirs_.clear();
    // C or C++ (1.12): the first C++ source the build takes, or C++ header the project lists, makes it a C++ project.
    // A .h is either language's, and assembly neither's; a header of C++'s own spelling is C++'s.
    // A CCS 3.x project (.pjt) is compiled as CCS compiled it, each file by its own name (1.14, the review of
    // 2026-12-14): its .c files are C, for c90, beside its .cpp files' cpp11.
    cppFile_.clear();
    shalimar_ = false;
    for (size_t i = 0; i < all.files.size() && !shalimar_; ++i) {
        const LanguageDef *lang = d_.languageOf(all.files[i].path);
        shalimar_ = lang && d_.compiledAsOne(*lang) && p_.builds(all.files[i].group) && !leftOut(all.files[i].relative);
    }
    Words shalimarLibs;                // of a group that names Shalimar's compiler: the link's where the program calls C or C++
    for (size_t i = 0; !same(extension(p_.file), ".pjt") && cppFile_.empty() && i < all.files.size(); ++i) {
        const ProjectFile &f = all.files[i];
        if (!d_.makesCpp(f.path)) continue;
        // a header listed anywhere; a source only where the build takes it
        if (!d_.languageOf(f.path) || (p_.builds(f.group) && !leftOut(f.relative))) cppFile_ = f.relative;
    }
    for (size_t i = 0; i < all.files.size(); ++i) {
        const ProjectFile &f = all.files[i];
        if (d_.header(f.path)) { if (!f.missing) headers.push_back(f.path); continue; }
        if (!p_.builds(f.group) || leftOut(f.relative)) continue;
        // A linker command file among the project's files is the project's (1.5): Grey adds board.cmd to a C6747
        // project as a file, and the block linked GRIDE's flat memory all the same. A .cmd is also a batch script on
        // this machine, so only one that speaks of MEMORY or SECTIONS is taken.
        if (t_->emulated && !f.missing && endsWith(f.path, ".cmd")) {
            std::string text;
            if (cx_.fs.read(f.path, text) && (text.find("MEMORY") != std::string::npos || text.find("SECTIONS") != std::string::npos))
                projectCmds_.push_back(f.path);
            continue;
        }
        // **A library among the project's files goes to the linker** (1.21, the user, 2026-12-23: ".cmd and .asm
        // inside a .c project or .cpp project, would be acceptable to all of the options other than shalimar", "along
        // with a .lib file going directly to linker"): whatever compiler is selected - its objects are the link's, as a
        // CCS project's .lib is (ccs3.cpp). A group could hold one, and the link never took it. A Shalimar build as before.
        if (linkable(f.path)) {
            if (namesShalimar(f.group)) { if (!f.missing) addOnce(shalimarLibs, f.path); continue; }
            if (f.missing) { error("the build names " + f.relative + ", and it is not there: put it back, or take it out of the group " + f.group, f.path); continue; }
            addOnce(projectLibs_, f.path);
            continue;
        }
        const LanguageDef *lang = d_.languageOf(f.path);
        if (!lang) continue;                      // a group can hold anything: notes, a Makefile
        if (f.missing) { error("the build names " + f.relative + ", and it is not there: put it back, or take it out of the group " + f.group, f.path); continue; }
        Source s;
        s.file = f;
        s.asCpp = asCpp(f.path, f.group);
        if (s.asCpp) lang = d_.language("C++");
        s.language = lang;
        sources.push_back(s);
    }
    if (r_.action != CompileFile) unlisted(all, never);
    if (r_.action == CompileFile) {
        std::string single = tidy(r_.file);
        const LanguageDef *lang = d_.languageOf(single);
        if (!lang) { error(leaf(single) + " is not a source any compiler here takes", single); return plan_; }
        bool there = false;
        for (size_t i = 0; i < sources.size(); ++i) if (samePath(sources[i].file.path, single)) there = true;
        if (!there) {
            Source s;
            s.file.path = single;
            s.file.relative = forward(relative(p_.folder, single));
            s.asCpp = asCpp(single, std::string());
            s.language = s.asCpp ? d_.language("C++") : lang;
            sources.push_back(s);
        }
    }
    if (!plan_.runnable()) return plan_;
    nameObjects(sources);

    // ---- the macros of the whole build ----
    table_["Arch"] = one(t_->arch);
    table_["Config"] = one(configName_);
    table_["Target"] = one(t_->ideTarget);
    table_["ProjectDir"] = one(p_.folder);
    table_["ProjectName"] = one(p_.name);
    table_["WorkspaceDir"] = one(r_.workspaceFolder.empty() ? p_.folder : r_.workspaceFolder);
    table_["ObjDir"] = one(objDir_);
    table_["OutDir"] = one(outDir_);
    table_["Output"] = one(plan_.program);
    table_["Program"] = one(plan_.program);
    table_["Arguments"] = r_.arguments.empty() ? p_.arguments : r_.arguments;
    // $(Optimise) is filled with nothing, as it always was: no command of the shipped file took it, but Black's Options
    // offered it among the macros, and a template of the user's toolchain.json may name it. Unknown, it stopped every
    // build of such a machine; make() says once that it is empty (1.15)
    table_["Optimise"] = Words();
    table_["ToolDir"] = Words();
    table_["Runtime"] = Words();
    table_["CompileFlags"] = cutWords(c_.compileFlags);
    table_["AsmFlags"] = cutWords(c_.asmFlags);              // Grey's Assembler flags, the .pro's asmFlags (1.15)

    // a Shalimar program is one compilation of every Shalimar file of the build; Compile File takes one alone
    std::vector<size_t> unit;
    if (r_.action != CompileFile)
        for (size_t i = 0; i < sources.size(); ++i) if (d_.compiledAsOne(*sources[i].language)) unit.push_back(i);
    std::string unitLanguage = unit.empty() ? std::string() : sources[unit[0]].language->name;
    bool asUnit = unit.size() > 1;
    // the program's calls to C and C++: its bridges, and the libraries its functions may be in
    Words bridges;
    const ToolDef *whole = unit.empty() ? 0 : d_.toolFor(*t_, sources[unit[0]].language->role);
    if (whole) {
        table_["Sources"] = Words();
        for (size_t k = 0; k < unit.size(); ++k) table_["Sources"].push_back(sources[unit[k]].file.path);
        table_["ArchFlag"] = cutWords(replaceAll(whole->archFlag, "$(Arch)", t_->arch));
        bridges = bridgesOf(*whole, withIncluded(table_["Sources"]));
    }
    if (!unit.empty() && !bridges.empty()) {
        note("the Shalimar program calls " + join(bridges, ", ") + ": the bridges are assembled and linked with it");
        for (size_t i = 0; i < shalimarLibs.size(); ++i) addOnce(projectLibs_, shalimarLibs[i]);
    }
    else if (!unit.empty()) {
        projectLibs_.clear();                      // a Shalimar program that calls no C or C++: no library of the project's files
        // and none its references give (1.22): they are built first, as build order
        if (!uses_.empty()) note("a Shalimar program links as it does: what its references and prebuilt libraries give is not linked - they are build order");
        uses_.clear();
    }
    else if (!projectLibs_.empty()) {
        Words names;
        for (size_t i = 0; i < projectLibs_.size(); ++i) names.push_back(forward(relative(p_.folder, projectLibs_[i])));
        note(join(names, ", ") + (names.size() == 1 ? " is a library among the project's files: the link takes it" : " are libraries among the project's files: the link takes them"));
    }

    bool native = r_.native;
    bool cross = !t_->host && !t_->emulated;       // another machine's target: only its assembly is written here
    bool clang = false;                            // a Debug build that goes through clang's CodeView
    Words objects;
    std::vector<Step> compiles, assembles;
    bool unitDone = false;

    for (size_t i = 0; i < sources.size(); ++i) {
        Source &s = sources[i];
        bool assembly = d_.assembly(*s.language);
        bool inUnit = asUnit && d_.compiledAsOne(*s.language);
        if (inUnit && unitDone) continue;
        if (r_.action == CompileFile && !samePath(s.file.path, r_.file)) continue;
        std::string name = inUnit ? programName : s.name;
        std::string asmFile = assembly ? s.file.path : combine(objDir_, name + t_->assemblyExtension);
        std::string objFile = combine(objDir_, name + t_->objectExtension);
        Words unitFiles, unitNames;
        if (inUnit) {
            unitDone = true;
            for (size_t k = 0; k < unit.size(); ++k) { unitFiles.push_back(sources[unit[k]].file.path); unitNames.push_back(leaf(sources[unit[k]].file.path)); }
        }
        // 1.7: an assembly source of the project's own, on the emulated target. The emulator runs the assembly in the
        // objects' folder - the compilers' .s - and a file written by hand is not there: a line that brings it in is.
        if (assembly && t_->emulated && r_.action != CompileFile) {
            const std::string stub = combine(objDir_, leaf(s.file.path));
            if (!samePath(stub, s.file.path))
                plan_.files.push_back(std::make_pair(stub, "; written by GRIDE for the emulator, which runs the assembly in this folder: the project's own source\n"
                                                           "        .copy \"" + s.file.path + "\"\n"));
        }
        table_["Source"] = one(s.file.path);
        table_["Sources"] = inUnit ? unitFiles : one(s.file.path);
        table_["SourceDir"] = one(parent(s.file.path));
        table_["Name"] = one(name);
        table_["AsmFile"] = one(asmFile);
        table_["ObjFile"] = one(objFile);

        const ToolDef *compiler = 0;
        bool writesObject = false, viaClang = false;
        if (!assembly) {
            compiler = choose(s);
            if (!compiler) continue;
            s.compiler = compiler;
            writesObject = compiler->writesObject();

            // rule 4: a Debug build on a target carrying CodeView asks the compiler for its own and stays on
            // GRIDE's assembler and linker; only a compiler without it goes to the Debug assembler and linker
            bool lineTable = true;
            std::string syntax;
            // The machine's own assembler, asked for (the native-tools question): it reads its own spelling, and no
            // line table of GRIDE's. The compilers were given GRIDE's masm spelling and -g, and ml64 refused every
            // file - a yes to the question could not succeed (the review of 2026-12-02).
            if (!writesObject && native && t_->host && d_.toolFor(*t_, "nativeAssembler") && compiler->asmSyntaxFlags.count("nativeAssembler")) {
                syntax = get(compiler->asmSyntaxFlags, "nativeAssembler");
                if (debug_) { lineTable = false; note("the machine's own assembler takes no line table from " + compiler->name + ": this build is not one for the debugger"); }
            }
            else if (!writesObject && ownCodeView(*compiler)) syntax = get(compiler->asmSyntaxFlags, "ownCodeView");
            else if (!writesObject && codeViewTarget(*compiler) && !native) {
                const ToolDef *carrier = d_.toolFor(*t_, "debugAssembler");
                if (carrier && !cx_.findTool(*carrier, t_, 0).empty()) { viaClang = true; clang = true; syntax = get(compiler->asmSyntaxFlags, "codeview"); }
                else {
                    lineTable = false;
                    syntax = get(compiler->asmSyntaxFlags, "assemblerNamed");
                    warn((carrier ? carrier->name : std::string("the Debug assembler")) + " not found - this Debug build has no source line table for " +
                         compiler->name + "'s files: the target's assembler and linker make the program, and the debugger shows no lines");
                }
            } else if (t_->host) syntax = get(compiler->asmSyntaxFlags, "assemblerNamed");

            table_["ArchFlag"] = cutWords(replaceAll(compiler->archFlag, "$(Arch)", t_->arch));
            table_["ConfigFlags"] = configFlags(*compiler, lineTable);
            // a file whose name is another language's: the compiler is told what it is where it goes by the name (cpp11's -xc++)
            if (s.asCpp) { Words told = cutWords(get(compiler->asLanguageFlags, s.language->name)); for (size_t k = 0; k < told.size(); ++k) table_["ConfigFlags"].push_back(told[k]); }
            packingFlags(*compiler);
            table_["AsmSyntaxFlag"] = cutWords(syntax);
            table_["LangFlags"] = cutWords(get(compiler->languageFlags, s.language->name));
            table_["IncludeFlags"] = includeFlags(*compiler);
            Words defines;
            if (!compiler->defineFlag.empty()) {
                Words named = filled(c_.defines);
                for (size_t k = 0; k < named.size(); ++k) flagged(defines, compiler->defineFlag, named[k]);
            }
            table_["DefineFlags"] = defines;

            bool ok;
            Step step = make("compile", *compiler, "compileToAssembly", s.file.path, ok);
            if (!ok) continue;
            step.shown = inUnit ? join(unitNames, " ") : leaf(s.file.path);
            step.why = "chosen: " + s.why;
            step.inputs = inUnit ? unitFiles : one(s.file.path);
            for (size_t k = 0; k < headers.size(); ++k) step.inputs.push_back(headers[k]);
            const Words used = libraryHeadersOf(inUnit ? unitFiles : one(s.file.path), headers);
            for (size_t k = 0; k < used.size(); ++k) addOnce(step.inputs, used[k]);
            step.outputs = one(writesObject ? objFile : asmFile);
            if (d_.compiledAsOne(*s.language)) {
                const Words read = withIncluded(inUnit ? unitFiles : one(s.file.path));
                for (size_t u = inUnit ? unitFiles.size() : 1; u < read.size(); ++u) addOnce(step.inputs, read[u]);
                if (r_.action == CompileFile) bridges = bridgesOf(*compiler, read);
                for (size_t k = 0; k < bridges.size(); ++k) {
                    step.outputs.push_back(bridgeFile(asmFile, k));
                    // the header each function is checked against, beside the file that declares it
                    for (size_t u = 0; u < read.size(); ++u) {
                        const std::string header = combine(parent(read[u]), bridges[k] + ".h");
                        if (cx_.fs.isFile(header)) addOnce(step.inputs, header);
                    }
                }
            }
            // 1.7, "Preprocess File": the outlook has set GRIDE_PREPROCESS_DIR for the compiler, which writes <name>.pp
            // there and compiles on. The file is one more thing this step makes - and is not there yet - so the
            // compile runs although what it compiled before is up to date.
            if (r_.action == CompileFile) {
                const std::string ppDir = cx_.env.variable("GRIDE_PREPROCESS_DIR");
                if (!ppDir.empty()) step.outputs.push_back(combine(ppDir, stem(s.file.path) + ".pp"));
            }
            step.wave = 0;
            optionEnvironment(*compiler, step);
            machineEnvironment(*compiler, step);
            finish(step, *compiler);
            compiles.push_back(step);
        }

        if (cross) continue;
        if (t_->emulated && p_.emulateOnly) continue;       // the assembly is the program: the emulator runs it
        // the file's own assembly, and that of each bridge written beside it
        Words texts = one(asmFile), made = one(objFile);
        for (size_t k = 0; compiler && d_.compiledAsOne(*s.language) && k < bridges.size(); ++k) {
            texts.push_back(bridgeFile(asmFile, k));
            made.push_back(bridgeFile(objFile, k));
        }
        objects.insert(objects.end(), made.begin(), made.end());
        if (writesObject) continue;

        const ToolDef *as = 0;
        std::string asWhy;
        if (native && !t_->emulated && d_.toolFor(*t_, "nativeAssembler")) { as = d_.toolFor(*t_, "nativeAssembler"); asWhy = "the machine's own assembler, asked for"; }
        else if (viaClang) { as = d_.toolFor(*t_, "debugAssembler"); asWhy = "the Debug assembler: " + compiler->name + " writes no CodeView of its own"; }
        else { as = d_.toolFor(*t_, "assembler"); asWhy = "the target's assembler"; }
        if (!as) { error("toolchain.json names no assembler for " + t_->arch, asmFile); continue; }
        for (size_t k = 0; k < texts.size(); ++k) {
            table_["AsmFile"] = one(texts[k]);
            table_["ObjFile"] = one(made[k]);
            bool ok;
            Step step = make("assemble", *as, "assemble", texts[k], ok);
            if (!ok) continue;
            // "Compact 16-bit instructions" off is the assembler's to honour: cpp11 -S passes the word on only when it runs
            // asm6x itself, so in a planned build the option changed nothing (the review of 2026-12-02). The whole program.
            // Which options are an assembler's, toolchain.json's entry says (1.18); the code named cpp11's.
            if (!as->options.empty()) {
                Words given = configFlags(*as, true);
                step.argv.insert(step.argv.begin(), given.begin(), given.end());
            }
            step.shown = leaf(texts[k]);
            step.why = asWhy;
            step.inputs = one(texts[k]);
            step.outputs = one(made[k]);
            step.wave = 1;
            machineEnvironment(*as, step);
            finish(step, *as);
            assembles.push_back(step);
        }
    }

    for (size_t i = 0; i < compiles.size(); ++i) plan_.steps.push_back(compiles[i]);
    for (size_t i = 0; i < assembles.size(); ++i) plan_.steps.push_back(assembles[i]);
    // Not on the emulated target: TI's linker wants TI's runtime, which the block does not plan - asked, a yes linked
    // TI's lnk6x against RTS6x and failed on __TI_STACK_END (the review of 2026-12-02).
    plan_.asksNative = cx_.settings.askNative && !native && !t_->emulated && (d_.toolFor(*t_, "nativeAssembler") || d_.toolFor(*t_, "nativeLinker"));

    if (r_.action == CompileFile || !plan_.runnable()) return plan_;
    if (cross) {
        note("assembly is written to " + relative(p_.folder, objDir_) + " - nothing on this machine assembles or links for " + t_->arch);
        plan_.program.clear();
        return plan_;
    }
    if (t_->emulated && p_.emulateOnly) {
        note("no " + t_->programExtension + ": the project says emulateOnly - Run is Emulate");
        plan_.program.clear();
        return plan_;
    }
    if (objects.empty()) {
        error("project " + p_.name + " has no source files to build" +
              (p_.namesBuildGroups ? " in " + join(p_.buildGroups, ", ") + " (the \"build\" entry's groups)" : std::string()), p_.file);
        return plan_;
    }
    if (archiver) {
        // the archive is written afresh from this build's objects, where the project says - over a library already
        // there, as CCS's archiver writes it
        bool ok;
        table_["Objects"] = objects;
        Step step = make("archive", *archiver, "archive", std::string(), ok);
        if (!ok) return plan_;
        step.shown = leaf(plan_.program);
        step.why = "a library project: the target's archiver";
        step.inputs = objects;
        step.outputs = one(plan_.program);
        step.wave = 2;
        machineEnvironment(*archiver, step);
        responseFile(step, *archiver, combine(objDir_, stem(plan_.program) + ".archive.rsp"));
        finish(step, *archiver);
        plan_.steps.push_back(step);
        note("a library project: its objects are packed into " + relative(p_.folder, plan_.program) + (cx_.fs.isFile(plan_.program) ? ", written afresh over the file there" : std::string()));
        return plan_;
    }
    if (library) {
        note("a library project: its objects are kept in " + relative(p_.folder, objDir_) + " - toolchain.json names no archiver for " + t_->arch);
        plan_.program.clear();
        return plan_;
    }
    link(sources, objects, unitLanguage, clang, native);
    return plan_;
}

// GRIDE's own library folders of the target, in toolchain.json's order: of the C runtime `crt` and of none ("" any)
Words Planner::ownLibraryDirs(const std::string &crt) const {
    Words dirs;
    for (size_t i = 0; i < d_.libraries.size(); ++i) {
        const LibraryDef &l = d_.libraries[i];
        if (!same(l.target, t_->arch) || l.directory.empty() || (!crt.empty() && !l.crt.empty() && !same(l.crt, crt))) continue;
        std::string dir = cx_.findLibraryDir(l);
        if (!dir.empty()) addOnce(dirs, dir);
    }
    return dirs;
}

// an entry of the project's "libraries": the file the link is given (1.21, the user's report of 2026-12-23)
std::string Planner::projectLibrary(const std::string &entry, const Words &gride, bool say) {
    std::string name = trim(entry), own = inProject(name);
    bool bare = name.find_first_of("\\/:") == std::string::npos && name.find("$(") == std::string::npos;
    // 1.22: a file the entry names that is not there is said; it was given to the linker in silence
    if (!bare && say && !cx_.fs.isFile(own)) warn("the project's library " + name + " is not there (" + own + ") - the link will miss it");
    if (!bare || cx_.fs.isFile(own)) return own;
    for (size_t i = 0; i < gride.size(); ++i) {
        std::string there = combine(gride[i], name);
        if (!cx_.fs.isFile(there)) continue;
        if (say) note(name + " is GRIDE's, from " + gride[i] + " - it is not in the project's folder");
        return there;
    }
    if (say) warn("the project's library " + name + " is not in its folder (" + p_.folder + ")" +
                  (gride.empty() ? std::string(" and GRIDE has no library folder for ") + t_->arch : " or in GRIDE's library folders for " + t_->arch + " (" + join(gride, "; ") + ")") +
                  " - the link is given " + own);
    return own;
}

// ---- rule 5: the runtime and the libraries of a host link ----
// The Windows C runtime is GRIDE's or Microsoft's. The settings say which; automatic is Microsoft's only where
// Visual Studio is found and the link has cl's objects or a library that names Microsoft's runtime by
// /DEFAULTLIB, and GRIDE's otherwise.
bool Planner::hostLibraries(const std::vector<Source> &sources, const std::string &unit, const ToolDef &linker, Step &step) {
    (void)step;
    Words dirs;
    for (size_t i = 0; i < c_.libDirs.size(); ++i) flagged(dirs, t_->libraryDirFlag, inProject(c_.libDirs[i]));
    table_["LibDirFlags"] = dirs;

    // 1.22: what the references and prebuilt libraries give, after the objects and before everything else
    Words libs;
    for (size_t i = 0; i < uses_.size(); ++i) addOnce(libs, uses_[i].file);
    const Words configured = filled(c_.libs);
    for (size_t i = 0; i < configured.size(); ++i) libs.push_back(configured[i]);
    // the project's "libraries", a bare name found in GRIDE's folders too (1.21) - below, in those of the C runtime the
    // link takes. GRIDE's own library follows the runtime and does not choose it: here, where a library that names
    // Microsoft's runtime is looked for, the project's folder alone, as before (msvc\shmrt.lib names libcmt, and a bare
    // shmrt.lib found there turned a link of GRIDE's runtime into Microsoft's)
    const size_t projectAt = libs.size();
    Words named;
    for (size_t i = 0; i < p_.libraries.size(); ++i) if (!trim(p_.libraries[i]).empty()) named.push_back(trim(p_.libraries[i]));
    for (size_t i = 0; i < named.size(); ++i) libs.push_back(projectLibrary(named[i], Words(), false));
    for (size_t i = 0; i < projectLibs_.size(); ++i) addOnce(libs, projectLibs_[i]);         // among its files (1.21)
    Words shared = filled(cx_.settings.libraries);
    for (size_t i = 0; i < shared.size(); ++i) addOnce(libs, shared[i]);

    bool clObjects = false, otherObjects = false;
    for (size_t i = 0; i < sources.size(); ++i) {
        if (sources[i].compiler && microsofts(*sources[i].compiler)) clObjects = true;
        else otherObjects = true;
    }

    std::string crt;
    Words crtLibs;
    const LibraryDef *grt = d_.libraryOfKind(t_->arch, "hostCrt", "grt");
    if (grt && !grt->directory.empty()) {
        // a library the link takes that names Microsoft's runtime: found as the link finds it
        const LibraryDef *msvc = d_.libraryOfKind(t_->arch, "hostCrt", "msvc");
        bool microsoftLibrary = false;
        Words where;
        where.push_back(p_.folder);
        for (size_t i = 0; i < c_.libDirs.size(); ++i) where.push_back(inProject(c_.libDirs[i]));
        for (size_t i = 0; i < libs.size() && !microsoftLibrary; ++i) {
            std::string path;
            if (absolute(libs[i])) path = libs[i];
            else for (size_t k = 0; k < where.size() && path.empty(); ++k) if (cx_.fs.isFile(combine(where[k], libs[i]))) path = combine(where[k], libs[i]);
            if (!path.empty() && namesMicrosoftRuntime(cx_.fs, path, grt->refuses)) microsoftLibrary = true;
        }
        std::string choice = lower(trim(cx_.env.variable("GRIDE_WINDOWS_RUNTIME")));
        if (choice != "grt" && choice != "msvc") choice = cx_.settings.windowsRuntime;
        bool vs = cx_.visualStudio().found;
        crt = choice != "auto" ? choice : (clObjects || microsoftLibrary) && vs ? "msvc" : "grt";
        if (crt == "msvc" && choice == "auto" && microsoftLibrary && !clObjects)
            note("a library this link takes names Microsoft's C runtime by /DEFAULTLIB - Microsoft's is linked");

        std::string dir = cx_.findLibraryDir(*grt);
        Words files = grt->filesFor(config_);
        bool there = !dir.empty();
        for (size_t i = 0; there && i < files.size(); ++i) if (!cx_.fs.isFile(combine(dir, files[i]))) there = false;
        if (crt == "grt" && !there && choice == "auto" && vs && msvc) {
            note("GRIDE's C runtime is not in " + (dir.empty() ? grt->directory : dir) + " - Microsoft's (Visual Studio's) is linked instead");
            crt = "msvc";
        }
        if (crt == "grt") {
            if (!there) {
                error("GRIDE's C runtime is not there: " + join(files, ", ") + " are looked for in " + grt->directory +
                      " beside GRIDE (Setup installs them; Build Solution writes them into x64\\<Configuration>\\lib)");
                return false;
            }
            for (size_t i = 0; i < files.size(); ++i) crtLibs.push_back(combine(dir, files[i]));
            // a library cl built names Microsoft's runtime by /DEFAULTLIB: with GRIDE's runtime those names are refused
            if (!t_->refuseLibraryFlag.empty())
                for (size_t i = 0; i < grt->refuses.size(); ++i) flagged(crtLibs, t_->refuseLibraryFlag, grt->refuses[i]);
            if (clObjects) warn("cl's objects name Microsoft's C runtime, and GRIDE's runtime is chosen: they may not link");
            runtime_ = grt->name + " (" + config_ + ")";
            plan_.notes.push_back("runtime: " + runtime_ + ", from " + dir);
        } else if (msvc) {
            crtLibs = msvc->filesFor(config_);
            runtime_ = msvc->name + " (" + config_ + ")";
            plan_.notes.push_back("runtime: " + runtime_ + ", found through LIB");
        }
        // every object cl's: they name their own C runtime, so no list is added to theirs
        if (clObjects && !otherObjects && linker.role != "linker") {
            crtLibs.clear();
            note("cl's objects name their own C runtime - " + linker.name + " takes it from them");
        }
    }
    table_["CrtLibs"] = crtLibs;
    // the project's bare names in GRIDE's folders of the C runtime in force: shmrt.lib is GRIDE's runtime's in
    // lib\x86_64-windows and Microsoft's in lib\x86_64-windows\msvc (1.21)
    const Words own = ownLibraryDirs(crt);
    for (size_t i = 0; i < named.size(); ++i) libs[projectAt + i] = projectLibrary(named[i], own, true);

    // a Shalimar program takes its runtime library first: the one built for the C runtime in force
    if (!unit.empty()) {
        const LibraryDef *shm = d_.libraryWhen(t_->arch, unit, crt);
        Words files = shm ? shm->filesFor(config_) : Words();
        std::string dir = shm ? cx_.findLibraryDir(*shm) : std::string();
        if (!files.empty() && !dir.empty() && cx_.fs.isFile(combine(dir, files[0]))) libs.insert(libs.begin(), combine(dir, files[0]));
        else if (shm) warn(join(files, " ") + " is not beside GRIDE (" + shm->directory + ") - the link may miss the " + unit + " runtime");
    }
    // A library named by its file - a path, as the .pro's "libraries" and the Shalimar runtime above are - goes as
    // it is to a linker whose library flag is joined to a name to look up (cc's -l); a flag written apart takes a
    // file too. Windows' flag is empty, so only a Linux or macOS host link (GRIDEm's) sees the difference.
    const bool joined = !t_->libraryFlag.empty() && t_->libraryFlag[t_->libraryFlag.size() - 1] != ' ';
    Words libFlags;
    for (size_t i = 0; i < libs.size(); ++i) {
        if (joined && libs[i].find_first_of("\\/") != std::string::npos) libFlags.push_back(libs[i]);
        else flagged(libFlags, t_->libraryFlag, libs[i]);
    }
    table_["LibFlags"] = libFlags;
    return true;
}

// The emulated target's link: the C runtime of the configuration for every name a project has for it (and
// alone when it names none), a library's Debug or Release file for every alias of it, the Shalimar runtime
// before them for a Shalimar program, the project's linker command file where it is on disk, else the one of
// toolchain.json written into the object folder.
bool Planner::emulatedLibraries(const std::string &unit) {
    const LibraryDef *rts = d_.library(t_->runtime);
    std::string runtimeDir = rts ? cx_.findLibraryDir(*rts) : std::string();
    if (!rts || runtimeDir.empty()) {
        error("a " + t_->arch + " build links against " + (rts ? rts->name + " in " + rts->directory : std::string("its runtime")) +
              " beside GRIDE, and it is not there (TI's own runtime as a stand-in is not planned by the block yet)");
        return false;
    }
    table_["RuntimeDir"] = one(runtimeDir);
    runtime_ = rts->name + " (" + config_ + ")";
    plan_.notes.push_back("runtime: " + runtime_ + ", from " + runtimeDir);

    Words libs;
    for (size_t i = 0; i < uses_.size(); ++i) addOnce(libs, uses_[i].file);       // 1.22: first, users before the libraries they use
    Words named = filled(c_.libs);
    bool runtimeNamed = false;
    for (size_t i = 0; i < named.size(); ++i) {
        std::string l = named[i];
        for (size_t k = 0; k < d_.libraries.size(); ++k) {
            const LibraryDef &def = d_.libraries[k];
            if (!same(def.target, t_->arch) || !def.alias(leaf(l)) || absolute(l)) continue;
            Words files = def.filesFor(config_);
            if (!files.empty()) l = files[0];
            if (def.id == rts->id) runtimeNamed = true;
            break;
        }
        addOnce(libs, l);
    }
    if (!runtimeNamed) { Words files = rts->filesFor(config_); if (!files.empty()) addOnce(libs, files[0]); }
    // the project's "libraries": a bare name not in its folder is GRIDE's, from lib\tms6747, by its full path (1.21)
    const Words own = ownLibraryDirs(std::string());
    for (size_t i = 0; i < p_.libraries.size(); ++i) if (!trim(p_.libraries[i]).empty()) addOnce(libs, projectLibrary(p_.libraries[i], own, true));
    for (size_t i = 0; i < projectLibs_.size(); ++i) addOnce(libs, projectLibs_[i]);         // among its files (1.21)
    if (!unit.empty()) {
        const LibraryDef *shm = d_.libraryWhen(t_->arch, unit);
        Words files = shm ? shm->filesFor(config_) : Words();
        if (!files.empty() && cx_.fs.isFile(combine(runtimeDir, files[0]))) {
            Words rest;
            for (size_t i = 0; i < libs.size(); ++i) if (!same(libs[i], files[0])) rest.push_back(libs[i]);
            libs = rest;
            libs.insert(libs.begin(), files[0]);
        } else warn("the " + unit + " runtime library " + join(files, " ") + " is not in " + runtimeDir + " - the link will miss it");
    }
    Words libFlags;
    for (size_t i = 0; i < libs.size(); ++i) flagged(libFlags, t_->libraryFlag, libs[i]);
    table_["LibFlags"] = libFlags;

    Words dirs;
    for (size_t i = 0; i < c_.libDirs.size(); ++i) {
        std::string dir = inProject(c_.libDirs[i]);
        if (cx_.fs.isDirectory(dir)) flagged(dirs, t_->libraryDirFlag, dir);
        else note("library search path not on this machine, left out: " + c_.libDirs[i]);
    }
    table_["LibDirFlags"] = dirs;

    std::string cmd = c_.linkerCmd.empty() ? std::string() : inProject(c_.linkerCmd);
    if (cmd.empty() && !projectCmds_.empty()) {
        cmd = projectCmds_[0];
        note("the linker command file is the project's own " + leaf(cmd) + ", from among its files");
        // lnk6x links one command file; a second is said, as lnk6x itself says it of two on its command line
        for (size_t i = 1; i < projectCmds_.size(); ++i)
            warn("the project has a second linker command file, " + leaf(projectCmds_[i]) + ", which is not linked - " + leaf(cmd) + " is; name the one to link as the configuration's linkerCmd");
    }
    linkReads_.clear();
    if (!cmd.empty() && cx_.fs.isFile(cmd)) linkReads_.push_back(cmd);      // the project's own: an edit of it links again
    if (cmd.empty() || !cx_.fs.isFile(cmd)) {
        const LinkerCommandFileDef *f = d_.linkerCommandFile(t_->linkerCommandFile);
        // a command file the configuration names and that is not there: GRIDE's own memory map was linked in its
        // place without a word, and a board's program was placed where no board has memory
        if (!cmd.empty()) warn("the linker command file " + c_.linkerCmd + " is not there - " + (f && !f->name.empty() ? "GRIDE's own " + f->name + ", one flat memory, is linked in its place" : "none is linked"));
        cmd.clear();
        if (f && !f->name.empty()) {
            cmd = combine(objDir_, f->name);
            plan_.files.push_back(std::make_pair(cmd, f->text));
        }
    }
    table_["LinkerCmd"] = cmd.empty() ? Words() : one(cmd);
    table_["CrtLibs"] = Words();
    return true;
}

void Planner::link(const std::vector<Source> &sources, const Words &objects, const std::string &unit, bool clang, bool native) {
    bool clObjects = false;
    for (size_t i = 0; i < sources.size(); ++i) if (sources[i].compiler && microsofts(*sources[i].compiler)) clObjects = true;

    // rule 4 and 6: the vendor's when asked; Microsoft's for cl's objects; the Debug linker for a build that
    // went through clang; else the target's
    const ToolDef *ld = 0;
    std::string why;
    if (native && t_->emulated && d_.toolFor(*t_, "nativeLinker"))
        warn("TI's own linker wants TI's runtime, which this build does not carry: " + (d_.toolFor(*t_, "linker") ? d_.toolFor(*t_, "linker")->name : std::string("the target's linker")) + " links it with RTS6x");
    else if (native && d_.toolFor(*t_, "nativeLinker")) { ld = d_.toolFor(*t_, "nativeLinker"); why = "the machine's own linker, asked for"; }
    if (!ld && clObjects && t_->host) {
        const char *roles[2] = { "debugLinker", "nativeLinker" };
        for (int i = 0; i < 2 && !ld; ++i) {
            const ToolDef *theirs = d_.toolFor(*t_, roles[i]);
            if (theirs && !cx_.findTool(*theirs, t_, 0).empty()) { ld = theirs; why = "Microsoft's linker: cl's objects want its runtime"; }
        }
        if (!ld) warn("Microsoft's link.exe not found - cl's objects are linked with it; the target's linker is used instead");
    }
    if (!ld && clang) {
        const ToolDef *theirs = d_.toolFor(*t_, "debugLinker");
        if (theirs && !cx_.findTool(*theirs, t_, 0).empty()) { ld = theirs; why = "the Debug linker: this build's CodeView came through the Debug assembler"; }
        else warn("the Debug linker was not found - linked with the target's linker, so the debugger will see no lines");
    }
    if (!ld) { ld = d_.toolFor(*t_, "linker"); why = "the target's linker"; }
    if (!ld) { error("toolchain.json names no linker for " + t_->arch); return; }

    Step step;
    table_["Objects"] = objects;
    Words linkFlags = cutWords(c_.linkFlags);
    Words own = cutWords(get(ld->linkFlags, config_));
    for (size_t i = 0; i < own.size(); ++i) addOnce(linkFlags, own[i]);
    table_["LinkFlags"] = linkFlags;
    // 1.22: a library a reference makes that is not built, a prebuilt file that is not there - said before any tool runs
    bool missing = false;
    for (size_t i = 0; i < uses_.size(); ++i) {
        if (uses_[i].missing.empty() || cx_.fs.isFile(uses_[i].file)) continue;
        if (uses_[i].error) { error(uses_[i].missing, p_.file); missing = true; }
        else warn(uses_[i].missing);
    }
    if (missing) return;
    if (t_->emulated ? !emulatedLibraries(unit) : !hostLibraries(sources, unit, *ld, step)) return;
    for (size_t i = 0; i < projectLibs_.size(); ++i) addOnce(linkReads_, projectLibs_[i]);     // a library rebuilt links again
    for (size_t i = 0; i < uses_.size(); ++i) addOnce(linkReads_, uses_[i].file);              // and a child's, a prebuilt one replaced

    bool ok;
    step = make("link", *ld, "link", std::string(), ok);
    if (!ok) return;
    step.shown = leaf(plan_.program);
    step.why = why + (runtime_.empty() ? std::string() : "; runtime: " + runtime_);
    step.inputs = objects;
    for (size_t i = 0; i < linkReads_.size(); ++i) step.inputs.push_back(linkReads_[i]);
    step.outputs = one(plan_.program);
    step.wave = 2;
    machineEnvironment(*ld, step);

    responseFile(step, *ld, combine(objDir_, stem(plan_.program) + ".link.rsp"));
    finish(step, *ld);
    plan_.steps.push_back(step);
}

}

// **The project's own files in a shared folder** (1.27): what its steps write there and the program, and every file
// there of the same stem - the link's .pdb, .ilk, .map, a response file - that is there now
static Words ownFiles(FileSystem &fs, const Plan &built, const Words &dirs) {
    Words made, own;
    for (size_t i = 0; i < built.steps.size(); ++i)
        for (size_t k = 0; k < built.steps[i].outputs.size(); ++k) addOnce(made, built.steps[i].outputs[k]);
    for (size_t i = 0; i < built.files.size(); ++i) addOnce(made, built.files[i].first);
    if (!built.program.empty()) addOnce(made, built.program);
    Words stems;
    for (size_t i = 0; i < made.size(); ++i) {
        bool in = false;
        for (size_t d = 0; d < dirs.size() && !in; ++d) in = samePath(parent(made[i]), dirs[d]);
        if (!in) continue;
        if (fs.isFile(made[i])) addOnce(own, made[i]);
        const std::string name = leaf(made[i]);
        addOnce(stems, lower(name.substr(0, name.find('.'))) + "|" + lower(tidy(parent(made[i]))));
    }
    for (size_t d = 0; d < dirs.size(); ++d) {
        const Words names = fs.list(dirs[d]);
        for (size_t i = 0; i < names.size(); ++i) {
            const std::string name = names[i];
            if (name.empty() || name[name.size() - 1] == '\\' || name[name.size() - 1] == '/') continue;
            if (contains(stems, lower(name.substr(0, name.find('.'))) + "|" + lower(tidy(dirs[d])))) addOnce(own, combine(dirs[d], name));
        }
    }
    return own;
}

Plan makePlan(const WorkspaceData &w, const Request &r) {
    Planner planner(w, r);
    Plan plan = planner.run();
    // a shared folder is not emptied: the files of this project in it are deleted, those a Build of it writes (1.27)
    if ((r.action == Clean || r.action == Rebuild) && !planner.sharedFolders().empty() && plan.runnable()) {
        Plan built;
        if (r.action == Clean) {
            Request b = r;
            b.action = Build;
            b.withReferences = true;      // the libraries it links need not be there for what it writes to be known
            Planner inner(w, b);
            built = inner.run();
        } else built = plan;
        Context fsOf(w);
        plan.cleanFiles = ownFiles(fsOf.fs, built, planner.sharedFolders());
    }
    // a tool outside the versions toolchain.json takes is said once, and the build goes on (1.18)
    Context cx(w);
    std::set<std::string> asked;
    for (size_t i = 0; i < plan.steps.size(); ++i) {
        const ToolDef *tool = w.defs.tool(plan.steps[i].tool);
        if (!tool || !asked.insert(lower(plan.steps[i].program)).second) continue;
        std::string said = tool->versionSaid(cx.versionOf(*tool, plan.steps[i].program));
        if (!said.empty()) plan.notes.push_back(said);
    }
    // and parts that do not go together by their interfaces are said, each pair once (1.19): the tools this build
    // runs, and the libraries of its target
    std::vector<Part> parts;
    asked.clear();
    for (size_t i = 0; i < plan.steps.size(); ++i) {
        const ToolDef *tool = w.defs.tool(plan.steps[i].tool);
        if (!tool || (tool->needs.empty() && tool->has.empty()) || tool->versionArgs.empty()) continue;
        if (!asked.insert(lower(plan.steps[i].program)).second || !cx.fs.isFile(plan.steps[i].program)) continue;
        Part p;
        p.name = tool->name;
        p.version = ToolDef::versionIn(cx.env.versionLine(plan.steps[i].program, tool->versionArgs));
        p.needs = &tool->needs;
        p.has = &tool->has;
        if (!p.version.empty()) parts.push_back(p);
    }
    if (!parts.empty()) {
        const TargetDef *target = w.defs.target(r.target);
        addLibraryParts(cx, cx.programFolder, target ? target->arch : r.target, parts);
        Words apart = incompatible(w.defs, parts);
        for (size_t i = 0; i < apart.size(); ++i) plan.notes.push_back(apart[i]);
    }
    return plan;
}

}}
