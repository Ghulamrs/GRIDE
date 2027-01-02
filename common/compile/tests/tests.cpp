// compile-tests.exe - the block's own tests. It takes the block's sources in directly (GRIDE_COMPILE_STATIC), so
// it can ask the parts with rules one by one and give the planner a machine that is not there.
//
//   compile-tests                                   the unit tests
//   compile-tests census <baseline\Black> <examples\projects> <tools folder> [-v]
//                                                   every recorded build of Black set against the block's plan
//   compile-tests patterns <examples\projects> <toolchain.json>  every example's name lists as patterns: the same files?
//   compile-tests rewrite <project.pro> <toolchain.json>         writes the .pro back with its name lists as patterns
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "../gride_compile.h"
#include "../src/context.h"

using namespace gride::compile;

namespace {

int failures = 0, checks = 0;

void check(bool ok, const std::string &what) {
    ++checks;
    if (ok) return;
    ++failures;
    std::printf("FAIL  %s\n", what.c_str());
}

void equal(const std::string &got, const std::string &want, const std::string &what) {
    check(got == want, what + "\n        got:  " + got + "\n        want: " + want);
}

// ---- a machine that is not there ----
struct Fake : FileSystem, Environment {
    std::map<std::string, std::string> files;          // lower-cased tidy path -> bytes
    std::map<std::string, std::string> spelled;        // lower-cased tidy path -> the path as given
    std::map<std::string, std::string> vars;

    static std::string key(const std::string &p) { return lower(tidy(p)); }
    std::map<std::string, long long> times;            // every write is later than the one before
    long long clock;
    Fake() : clock(0) {}
    void put(const std::string &path, const std::string &bytes = "x") { files[key(path)] = bytes; spelled[key(path)] = tidy(path); times[key(path)] = ++clock; }

    bool isFile(const std::string &path) { return files.count(key(path)) != 0; }
    bool isDirectory(const std::string &path) {
        std::string f = key(path) + "\\";
        for (std::map<std::string, std::string>::iterator it = files.begin(); it != files.end(); ++it) if (startsWith(it->first, f)) return true;
        return false;
    }
    std::string unreadable;                            // a file there that cannot be read (locked)
    bool read(const std::string &path, std::string &bytes) {
        if (!isFile(path) || (!unreadable.empty() && key(path) == key(unreadable))) return false;
        bytes = files[key(path)];
        return true;
    }
    std::map<std::string, std::string> answers;        // a tool's path -> the line it prints for --version
    int askedFor = 0;
    std::string versionLine(const std::string &program, const std::string &) { ++askedFor; return answers[key(program)]; }
    std::map<std::string, std::string> outputs;        // a tool's path -> what it prints when it is asked
    std::string askedLast;                             // the words it was asked with
    bool output(const std::string &program, const Words &arguments, const std::string &, std::string &text) {
        if (!outputs.count(key(program))) return false;
        askedLast = join(arguments, " ");
        text = outputs[key(program)];
        return true;
    }
    bool readOnly = false;                             // a folder that cannot be written (1.17's edits file)
    bool write(const std::string &path, const std::string &bytes) { if (readOnly) return false; put(path, bytes); return true; }
    bool remove(const std::string &path) { if (readOnly || !isFile(path)) return false; files.erase(key(path)); spelled.erase(key(path)); times.erase(key(path)); return true; }
    bool move(const std::string &from, const std::string &to) {
        if (readOnly || !isFile(from)) return false;
        std::string b = files[key(from)];
        remove(from);
        put(to, b);
        return true;
    }
    long long modified(const std::string &path) { return isFile(path) ? times[key(path)] : 0; }
    std::vector<std::string> list(const std::string &folder) {
        std::vector<std::string> r;
        std::set<std::string> seen;
        std::string f = key(folder) + "\\";
        for (std::map<std::string, std::string>::iterator it = spelled.begin(); it != spelled.end(); ++it) {
            if (!startsWith(it->first, f)) continue;
            std::string rest = it->second.substr(f.size());
            size_t slash = rest.find('\\');
            std::string name = slash == std::string::npos ? rest : rest.substr(0, slash + 1);
            if (seen.insert(lower(name)).second) r.push_back(name);
        }
        return r;
    }
    std::string variable(const std::string &name) { return vars.count(name) ? vars[name] : std::string(); }
    std::string registry(const std::string &, const std::string &) { return std::string(); }
};

std::string words(const Words &w) { return join(w, "|"); }

// ---- the parts with rules ----

void testWords() {
    equal(words(cutWords("a  b\tc")), "a|b|c", "blanks part words");
    equal(words(cutWords("-S \"$(Source)\" -o \"a b\"")), "-S|$(Source)|-o|a b", "a quoted stretch is one word");
    equal(words(cutWords("/Fd\"$(ObjDir)\\vc.pdb\" x")), "/Fd$(ObjDir)\\vc.pdb|x", "quotes inside a word");
    equal(words(cutWords("\"C:\\dir\\\\\" next")), "C:\\dir\\|next", "two backslashes before a closing quote are one");
    equal(words(cutWords("say \\\"hi\\\"")), "say|\"hi\"", "an escaped quote is a quote");
    equal(words(cutWords("\"\" x")), "|x", "an empty quoted word is a word");

    Words argv;
    argv.push_back("plain"); argv.push_back("two words"); argv.push_back("C:\\dir with blank\\"); argv.push_back("say \"hi\""); argv.push_back("");
    std::string line = commandLine("C:\\Program Files\\x.exe", argv);
    Words back = cutWords(line);
    check(back.size() == 6 && back[0] == "C:\\Program Files\\x.exe", "a command line reads back: the program");
    for (size_t i = 0; i < argv.size() && i + 1 < back.size(); ++i) equal(back[i + 1], argv[i], "a command line reads back: argument " + std::to_string(i));
    equal(commandLine("a.exe", Words(1, "-Ix")), "a.exe -Ix", "nothing is quoted that needs no quote");
}

void testFill() {
    Table t;
    t["Source"] = Words(1, "C:\\my project\\main.c");
    t["Flags"] = cutWords("-g -D_DEBUG=1");
    t["Empty"] = Words();
    t["Objects"].push_back("a b.obj"); t["Objects"].push_back("c.obj");
    t["Out"] = Words(1, "C:\\out dir\\p.exe");
    Words unknown;
    Words r = fill("-S \"$(Source)\" $(Flags) $(Empty) /out:\"$(Out)\" $(Objects) $(Nobody)", t, &unknown);
    equal(words(r), "-S|C:\\my project\\main.c|-g|-D_DEBUG=1|/out:C:\\out dir\\p.exe|a b.obj|c.obj|$(Nobody)", "a template filled word by word");
    equal(words(unknown), "Nobody", "an unknown placeholder is reported");
    t["Dir"] = Words(1, "C:\\ends in slash\\");
    equal(words(fill("-i \"$(Dir)\" next", t)), "-i|C:\\ends in slash\\|next", "a value ending in a backslash stays one word");
}

void testPaths() {
    equal(tidy("C:/a/./b/../c/"), "C:\\a\\c", "tidy");
    equal(combine("C:\\p", "src/a.c"), "C:\\p\\src\\a.c", "combine");
    equal(combine("C:\\p", "D:\\x\\a.c"), "D:\\x\\a.c", "combine with an absolute path");
    equal(combine("C:\\p\\q", "..\\shared\\u.c"), "C:\\p\\shared\\u.c", "combine with ..");
    equal(relative("C:\\P", "c:\\p\\Src\\a.c"), "Src\\a.c", "relative, without regard to case");
    equal(relative("C:\\p", "C:\\px\\a.c"), "C:\\px\\a.c", "a folder whose name only begins the same is not below");
    equal(extension("a/b.C++"), ".c++", "extension");
    equal(stem("x\\main.test.c"), "main.test", "stem");
    check(matches("*.cpp", "Main.CPP") && !matches("*.cpp", "main.cpp.bak") && matches("m?in*.c", "main2.c"), "wildcards");
}

void testMerge() {
    std::string e;
    Json shipped = Json::parse("{\"tools\":{\"c90\":{\"exe\":\"c90.exe\",\"aliases\":[\"a\",\"b\"],\"lookup\":{\"env\":\"C90\",\"path\":true}}},\"format\":1}", e);
    Json user = Json::parse("{\"tools\":{\"c90\":{\"aliases\":[\"z\"],\"lookup\":{\"path\":false}},\"mine\":{\"exe\":\"m.exe\"}}}", e);
    Json all = merged(shipped, user);
    const Json &c90 = all.get("tools").get("c90");
    equal(c90.get("exe").text(), "c90.exe", "merge: a field the user does not name stays");
    check(c90.get("aliases").size() == 1 && c90.get("aliases").at(0).text() == "z", "merge: a list replaces the shipped list");
    check(c90.get("lookup").get("env").text() == "C90" && !c90.get("lookup").get("path").boolean(), "merge: objects merge field by field");
    equal(all.get("tools").get("mine").get("exe").text(), "m.exe", "merge: a new tool is added");
    check(all.get("format").integer() == 1, "merge: the rest is untouched");
}

void testSettings() {
    std::string e;
    Json s = Json::parse("{\"GrideIncludeDir\":\"gi\",\"WindowsRuntime\":\"MSVC\",\"environment\":{\"grideIncludeDir\":\"bi\",\"sharedIncludes\":[\"x\"]},"
                         "\"include\":\"wi\",\"DefaultCompiler\":\"cl\"}", e);
    equal(readBuildSettings(s, "Black").include, "bi", "settings: Black's old key first for Black");
    equal(readBuildSettings(s, "Grey").include, "gi", "settings: Grey's old key first for Grey");
    equal(readBuildSettings(s, "White").include, "wi", "settings: White's old key first for White");
    equal(readBuildSettings(s, "White").compiler, "cl", "settings: another outlook's key where its own is absent");
    equal(readBuildSettings(s, "Black").windowsRuntime, "msvc", "settings: the runtime word in lower case");
    Json b = Json::parse("{\"build\":{\"include\":\"new\"},\"GrideIncludeDir\":\"gi\"}", e);
    equal(readBuildSettings(b, "Grey").include, "new", "settings: build.<key> wins over every old key");

    // 1.11: a folder the settings name relative to the installation names nothing where there is none - not a folder
    // of that name in the current one (White's "lib", which gave its compiles "-Ilib" and the other outlooks' not)
    {
        Fake fs;
        fs.put("lib\\stdio.h"); fs.put("C:\\shared\\inc\\a.h");
        WorkspaceData w;
        w.fs = &fs; w.env = &fs;
        w.settings.lib = "lib";
        Context cx(w);
        equal(cx.installDir("lib", "lib"), "", "settings: a relative folder with no installation names nothing");
        equal(cx.installDir("lib", "C:\\shared\\inc"), "C:\\shared\\inc", "settings: an absolute folder is taken as it is");
    }
}

extern const char *toolchainForTests;

Definitions definitionsOf(const std::string &text) {
    std::string error;
    Words wrong;
    return readDefinitions(Json::parse(text, error), wrong);
}

Definitions definitionsIn(const std::string &file) {
    std::string text;
    systemFileSystem().read(file, text);
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    return definitionsOf(text);
}

Project projectOf(Fake &fs, const std::string &text) {
    fs.put("C:\\p\\demo.pro", text);
    Project p;
    std::string why;
    check(readProject("C:\\p\\demo.pro", fs, p, why), "the project reads: " + why);
    return p;
}

std::string filesOf(const ProjectFiles &f, const std::string &group) {
    Words r;
    for (size_t i = 0; i < f.files.size(); ++i) if (f.files[i].group == group) r.push_back(f.files[i].relative);
    return join(r, " ");
}

void testPatterns() {
    Fake fs;
    const char *there[] = { "main.cpp", "Zeta.cpp", "alpha.cpp", "sample.cpp", "notes.txt", "a.h", "B.hpp", "backend\\gen.cpp", "backend\\x86\\deep.cpp",
                            "backend\\emit.cpp", "obj\\Debug\\Win\\main.s", "scratch1.cpp", "demo.build.log" };
    for (size_t i = 0; i < sizeof there / sizeof *there; ++i) fs.put(std::string("C:\\p\\") + there[i]);
    Project p = projectOf(fs, "{\"groups\":{\"Sources\":[\"*.cpp\",\"backend/*.cpp\"],\"Headers\":[\"*.h\",\"*.hpp\"],\"Input\":[\"sample.cpp\"],"
                              "\"Asm\":[\"obj/Debug/Win/*.s\"],\"Logs\":[\"*.log\"],\"None\":[\"*.xyz\"]},\"exclude\":[\"scratch*.cpp\"]}");
    Words never(1, "C:\\p\\obj\\Debug\\Win");
    ProjectFiles f = resolveFiles(p, fs, never);
    equal(filesOf(f, "Sources"), "alpha.cpp main.cpp Zeta.cpp backend/emit.cpp backend/gen.cpp",
          "patterns: sorted by name without regard to case; a folder is not searched below itself; a name beats a pattern; exclude");
    equal(filesOf(f, "Headers"), "a.h B.hpp", "patterns: two entries of one group, in the order written");
    equal(filesOf(f, "Input"), "sample.cpp", "patterns: the named file is its group's");
    equal(filesOf(f, "Asm"), "", "patterns: nothing is taken from the object folder");
    equal(filesOf(f, "Logs"), "", "patterns: the build log is never a file of the project");
    bool noneSaid = false;
    for (size_t i = 0; i < f.listed.size(); ++i) if (f.listed[i].entry == "*.xyz" && f.listed[i].pattern && f.listed[i].files.empty()) noneSaid = true;
    check(noneSaid, "patterns: a pattern that matches nothing is listed with no file");

    Project q = projectOf(fs, "{\"groups\":{\"A\":[\"*.cpp\"],\"B\":[\"*.cpp\",\"main.cpp\"]}}");
    ProjectFiles g = resolveFiles(q, fs, Words());
    check(filesOf(g, "B") == "main.cpp" && filesOf(g, "A").find("main.cpp") == std::string::npos, "patterns: a name in a later group beats a pattern in an earlier one");
    check(filesOf(g, "A").find("alpha.cpp") != std::string::npos, "patterns: between two patterns the first group wins");

    Project m = projectOf(fs, "{\"groups\":{\"S\":[\"gone.c\",\"main.cpp\"]}}");
    ProjectFiles h = resolveFiles(m, fs, Words());
    check(h.files.size() == 2 && h.files[0].missing && !h.files[1].missing, "patterns: a named file that is gone is listed as missing");

    // name lists written as patterns
    Fake fs2;
    const char *there2[] = { "a.cpp", "b.cpp", "sample.cpp", "a.h", "lib\\x.c", "lib\\y.c", "lib\\skip.c" };
    for (size_t i = 0; i < sizeof there2 / sizeof *there2; ++i) fs2.put(std::string("C:\\p\\") + there2[i]);
    Project n = projectOf(fs2, "{\"groups\":{\"Sources\":[\"a.cpp\",\"b.cpp\"],\"Headers\":[\"a.h\"],\"Input\":[\"sample.cpp\"],\"Lib\":[\"lib/x.c\",\"lib/y.c\"]}}");
    Definitions defs = definitionsOf(toolchainForTests);
    std::vector<Group> c = compacted(n, fs2, Words(), defs);
    equal(words(c[0].entries), "*.cpp", "compacting: the group that names the most takes the pattern");
    equal(words(c[1].entries), "*.h", "compacting: one header, one pattern");
    equal(words(c[2].entries), "sample.cpp", "compacting: the other group keeps its name");
    equal(words(c[3].entries), "lib/x.c|lib/y.c", "compacting: a folder with a file nobody names keeps its names");
    Project n2 = n;
    n2.groups = c;
    ProjectFiles before = resolveFiles(n, fs2, Words()), after = resolveFiles(n2, fs2, Words());
    for (size_t i = 0; i < n.groups.size(); ++i)
        equal(filesOf(after, n.groups[i].name), filesOf(before, n.groups[i].name), "compacting: " + n.groups[i].name + " gives the files it gave");

    // a language compiled as one run: its first file is the program's own and must stay first
    Fake fs3;
    const char *there3[] = { "primes.u", "numbers.u", "zeta.u" };
    for (size_t i = 0; i < sizeof there3 / sizeof *there3; ++i) fs3.put(std::string("C:\\p\\") + there3[i]);
    Project u = projectOf(fs3, "{\"groups\":{\"Sources\":[\"primes.u\",\"zeta.u\",\"numbers.u\"]}}");
    std::vector<Group> cu = compacted(u, fs3, Words(), defs);
    equal(words(cu[0].entries), "primes.u|*.u", "compacting: the first file of a language compiled as one keeps its name in front of the pattern");
    Project u2 = u;
    u2.groups = cu;
    equal(filesOf(resolveFiles(u2, fs3, Words()), "Sources"), "primes.u numbers.u zeta.u", "compacting: so it stays first, and the others follow by name");
    Project v = projectOf(fs3, "{\"groups\":{\"Sources\":[\"numbers.u\",\"primes.u\",\"zeta.u\"]}}");
    equal(words(compacted(v, fs3, Words(), defs)[0].entries), "*.u", "compacting: a first file that the pattern gives first anyway needs no name");
}

std::string entriesOf(const Project &p, const std::string &group) {
    const Group *g = p.group(group);
    return g ? words(g->entries) : std::string("(no such group)");
}

// 1.9: a CCS 3.x project (.pjt) read as the .pro it means - the BSL of the EVM-C6747's LED test, as it came
void testCcs3() {
    const std::string led =
        "; Code Composer Project File, Version 2.0 (do not modify or remove this line)\r\n\r\n"
        "[Project Settings]\r\nProjectDir=\"$(Install_dir)\\boards\\evmc6747\\examples\\led\\\"\r\nProjectType=Executable\r\n"
        "CPUFamily=TMS320C64XX\r\nTool=\"Compiler\"\r\nTool=\"Linker\"\r\nConfig=\"Debug\"\r\nConfig=\"Release\"\r\n\r\n"
        "[Source Files]\r\nSource=\"led_test.c\"\r\nSource=\"main.c\"\r\nSource=\"linker.cmd\"\r\n\r\n"
        "[\"Compiler\" Settings: \"Debug\"]\r\nOptions=-g -q -fr\".\\Debug\\\" -i\"..\\..\\include\\\" -d\"_DEBUG\" -mv6400+\r\n\r\n"
        "[\"Compiler\" Settings: \"Release\"]\r\nOptions=-q -o3 -fr\".\\Release\\\" -i\"..\\..\\include\\\" -mv6400+\r\n\r\n"
        "[\"Linker\" Settings: \"Debug\"]\r\nOptions=-q -c -heap 0x800 -m\".\\Debug\\led.map\" -o\".\\Debug\\led.out\" -x -l\"..\\..\\lib\\evmc6747bsl.lib\"\r\n\r\n"
        "[\"main.c\" Settings: \"Release\"]\r\nExcludeFromBuild=true\r\n";
    Json pro;
    Words notes;
    std::string problem;
    check(ccs3AsPro(led, "C:\\bsl\\tests\\led\\led.pjt", pro, notes, problem), "ccs3: led.pjt reads: " + problem);
    equal(pro.get("name").text(), "led", "ccs3: the project's name is the file's");
    equal(pro.get("arch").text(), "tms6747", "ccs3: built for the C6747");
    const Json &src = pro.get("groups").get("Sources");
    check(src.size() == 3 && src.at(0).text() == "led_test.c" && src.at(2).text() == "linker.cmd", "ccs3: the Source lines are the sources, the .cmd among them");
    const Json &dbg = pro.get("configurations").get("Debug|tms6747"), &rel = pro.get("configurations").get("Release|tms6747");
    check(dbg.get("includeDirs").size() == 1 && dbg.get("includeDirs").at(0).text() == "..\\..\\include", "ccs3: -i\"..\\..\\include\\\" is an include folder, its last slash gone");
    check(dbg.get("defines").size() == 1 && dbg.get("defines").at(0).text() == "_DEBUG" && !rel.has("defines"), "ccs3: -d is Debug's define, and Release has none");
    equal(dbg.get("linkFlags").text(), "--rom_model --heap_size=0x800", "ccs3: -c and -heap in lnk6x's words");
    check(dbg.get("libs").size() == 1 && dbg.get("libs").at(0).text() == "..\\..\\lib\\evmc6747bsl.lib", "ccs3: the linker's -l is a library");
    std::string said = join(notes, " | ");
    check(said.find("Release: CCS's -o3 not honoured") != std::string::npos, "ccs3: what is not honoured is said: " + said);
    check(said.find("-mv6400+") == std::string::npos && said.find("-fr") == std::string::npos && said.find("-m") != 0, "ccs3: the folders and the C6000 variant pass without a word");
    check(said.find("main.c is excluded from Release alone") != std::string::npos, "ccs3: a file one configuration excludes is said");
    check(said.find("for the C64XX, built for the C6747") != std::string::npos, "ccs3: the family is said");
    check(!ccs3AsPro("[Project Settings]\r\n", "x.pjt", pro, notes, problem) && problem.find("not a Code Composer Studio project") != std::string::npos,
          "ccs3: a file without CCS's first line is refused: " + problem);
    check(!ccs3AsPro("; Code Composer Project File, Version 2.0\r\n[Project Settings]\r\nCPUFamily=TMS320C28XX\r\n", "f.pjt", pro, notes, problem) &&
          problem.find("C28XX") != std::string::npos, "ccs3: a project for another DSP is refused by name: " + problem);
    // 1.10: a library project's Archiver -o is the library it writes, in each configuration
    const std::string bsl =
        "; Code Composer Project File, Version 2.0 (do not modify or remove this line)\r\n\r\n"
        "[Project Settings]\r\nProjectType=Library\r\nCPUFamily=TMS320C64XX\r\nConfig=\"Debug\"\r\nConfig=\"Release\"\r\n\r\n"
        "[Source Files]\r\nSource=\"evmc6747.c\"\r\n\r\n"
        "[\"Archiver\" Settings: \"Debug\"]\r\nOptions=-r -o\"..\\evmc6747bsl.lib\"\r\n\r\n"
        "[\"Archiver\" Settings: \"Release\"]\r\nOptions=-r -o\"..\\evmc6747bsl.lib\"\r\n";
    Words libNotes;
    check(ccs3AsPro(bsl, "C:\\bsl\\lib\\bsl\\evmc6747bsl.pjt", pro, libNotes, problem), "ccs3: a library .pjt reads: " + problem);
    equal(pro.get("template").text(), "CCS 3.3 Library", "ccs3: a library project is one");
    equal(pro.get("configurations").get("Release|tms6747").get("outputName").text(), "..\\evmc6747bsl.lib", "ccs3: the Archiver's -o is the library written");
    check(join(libNotes, " | ").find("-r") == std::string::npos, "ccs3: -r passes without a word: " + join(libNotes, " | "));
    // read through readProject, as the planner does
    Fake fs;
    fs.put("C:\\bsl\\tests\\led\\led.pjt", led);
    Project p;
    std::string why;
    check(readProject("C:\\bsl\\tests\\led\\led.pjt", fs, p, why) && p.foreign && p.groups.size() == 1 && !p.readNotes.empty(),
          "ccs3: readProject takes a .pjt: " + why);
}

// what an outlook writes (3.4): Add File, Remove from project, a file renamed, names as patterns
// "Treat .c as .cpp" (1.3): where the settings say so, a C++ project's pattern of a C++ extension takes the .c files
void testCAsCpp() {
    Definitions defs = definitionsOf(toolchainForTests);
    Fake fs;
    const char *there[] = { "main.cpp", "util.c", "src\\a.cpp", "src\\b.c", "notes.c.txt" };
    for (size_t i = 0; i < sizeof there / sizeof *there; ++i) fs.put(std::string("C:\\p\\") + there[i]);
    BuildSettings off, on;
    on.cAsCpp = true;
    Project p = projectOf(fs, "{\"groups\":{\"Sources\":[\"*.cpp\",\"src/*.cpp\"]}}");
    treatCAsCpp(p, off, defs);
    ProjectFiles f = resolveFiles(p, fs, Words());
    equal(filesOf(f, "Sources"), "main.cpp src/a.cpp", "c as cpp: not set, a .c beside *.cpp is no file of the project");
    treatCAsCpp(p, on, defs);
    f = resolveFiles(p, fs, Words());
    equal(filesOf(f, "Sources"), "main.cpp util.c src/a.cpp src/b.c", "c as cpp: set, *.cpp takes the .c files of its folder");
    Project c = projectOf(fs, "{\"groups\":{\"Sources\":[\"*.c\"]}}");
    treatCAsCpp(c, on, defs);
    check(c.cAsCpp.empty(), "c as cpp: a project that names no C++ source is a C project, and is left as it is");
    Project l = projectOf(fs, "{\"language\":\"C90\",\"groups\":{\"Sources\":[\"*.cpp\"]}}");
    treatCAsCpp(l, on, defs);
    check(l.cAsCpp.empty(), "c as cpp: the .pro's language is what the project is");
    Project m = projectOf(fs, "{\"language\":\"C++11\",\"groups\":{\"Sources\":[\"*.c\"]}}");
    treatCAsCpp(m, on, defs);
    check(!m.cAsCpp.empty(), "c as cpp: a C++ project by its language, whatever its files are called");
    std::string error;
    Json s = Json::parse("{\"environment\":{\"treatCAsCpp\":true},\"TreatCAsCpp\":false}", error);
    check(readBuildSettings(s, "Black").cAsCpp && !readBuildSettings(s, "Grey").cAsCpp, "c as cpp: each outlook's own key first");
    check(!readBuildSettings(Json::parse("{}", error), "White").cAsCpp, "c as cpp: not set is off");
    // 1.4: a "*.c" pattern of the project keeps its files; names are not rewritten into a pattern that adds a .c file;
    // the option is the asking outlook's own key, or build.cAsCpp for all
    Project two = projectOf(fs, "{\"groups\":{\"Sources\":[\"*.cpp\"],\"C\":[\"*.c\"]}}");
    treatCAsCpp(two, on, defs);
    f = resolveFiles(two, fs, Words());
    equal(filesOf(f, "Sources") + " / " + filesOf(f, "C"), "main.cpp / util.c", "c as cpp: a *.c pattern of the project keeps its files");
    Project named = projectOf(fs, "{\"groups\":{\"Sources\":[\"main.cpp\"]}}");
    treatCAsCpp(named, on, defs);
    equal(words(compacted(named, fs, Words(), defs)[0].entries), "main.cpp", "c as cpp: names stay where the pattern would bring an unnamed .c in");
    treatCAsCpp(named, off, defs);
    equal(words(compacted(named, fs, Words(), defs)[0].entries), "*.cpp", "c as cpp: not set, the names become the pattern as before");
    Json black = Json::parse("{\"environment\":{\"treatCAsCpp\":true}}", error);
    check(readBuildSettings(black, "Black").cAsCpp && !readBuildSettings(black, "White").cAsCpp && !readBuildSettings(black, "Grey").cAsCpp,
          "c as cpp: another outlook's tick is not this one's");
    Json all = Json::parse("{\"build\":{\"cAsCpp\":true}}", error);
    check(readBuildSettings(all, "Grey").cAsCpp && readBuildSettings(all, "White").cAsCpp, "c as cpp: build.cAsCpp is every outlook's");
    Json u = Json::parse("{\"a\":\"it\\u0027s \\u00e9 \\ud83d\\ude00\"}", error);
    equal(u.get("a").text(), "it's \xC3\xA9 \xF0\x9F\x98\x80", "json: the u escapes, a surrogate pair among them");
}

void testEntries() {
    Definitions defs = definitionsOf(toolchainForTests);
    Fake fs;
    const char *there[] = { "main.cpp", "util.cpp", "sample.cpp", "a.h", "backend\\gen.cpp", "backend\\emit.cpp", "old\\legacy.cpp", "old\\other.cpp",
                            "out\\Debug\\Box\\made.cpp", "bin\\gen.cpp", "notes" };
    for (size_t i = 0; i < sizeof there / sizeof *there; ++i) fs.put(std::string("C:\\p\\") + there[i]);
    fs.put("C:\\shared\\common.cpp");
    const char *text = "{\"groups\":{\"Sources\":[\"*.cpp\"],\"Headers\":[\"*.h\"],\"Input\":[\"sample.cpp\"],\"Old\":[\"old/legacy.cpp\"]},"
                       "\"configurations\":{\"Debug|Box\":{\"outDir\":\"bin\"}}}";
    std::string note;

    Project p = projectOf(fs, text);
    equal(words(neverMatched(p)), "C:\\p\\out|C:\\p\\obj|C:\\p\\bin", "entries: no pattern takes from out, obj or a configuration's own output folder");
    check(!addFile(p, fs, defs, "Sources", "C:\\p\\util.cpp", note) && note.empty(), "add: a file a pattern already gives writes nothing");
    check(!addFile(p, fs, defs, "Sources", "C:\\p\\sample.cpp", note), "add: nor does a file another group names");

    check(addFile(p, fs, defs, "Sources", "C:\\p\\backend\\gen.cpp", note), "add: a file in a folder no entry covers");
    equal(entriesOf(p, "Sources"), "*.cpp|backend/*.cpp", "add: the folder's pattern is written");
    equal(note, "Sources: backend/*.cpp is written for backend/gen.cpp - 1 more file of the folder is in the project with it", "add: and how many came with it is said");

    note.clear();
    check(addFile(p, fs, defs, "Old", "C:\\p\\old\\other.cpp", note) && note.empty(), "add: a folder whose files of the kind are listed by name");
    equal(entriesOf(p, "Old"), "old/legacy.cpp|old/other.cpp", "add: takes one more name");

    check(addFile(p, fs, defs, "Sources", "C:\\shared\\common.cpp", note), "add: a file outside the project's folder");
    equal(entriesOf(p, "Sources"), "*.cpp|backend/*.cpp|C:/shared/common.cpp", "add: is written by name");
    check(addFile(p, fs, defs, "Notes", "C:\\p\\notes", note), "add: a file with no extension, into a group that is new");
    equal(entriesOf(p, "Notes"), "notes", "add: is written by name, a pattern for it would be `*`");
    check(addFile(p, fs, defs, "Sources", "C:\\p\\bin\\gen.cpp", note), "add: a file in an output folder");
    equal(entriesOf(p, "Sources"), "*.cpp|backend/*.cpp|C:/shared/common.cpp|bin/gen.cpp", "add: is written by name, a pattern takes nothing from there");

    // Remove from project
    Project r = projectOf(fs, text);
    note.clear();
    check(removeFile(r, fs, "C:\\p\\old\\legacy.cpp", note) && note.empty(), "remove: a named file");
    equal(entriesOf(r, "Old"), "", "remove: its entry is taken out");
    check(removeFile(r, fs, "C:\\p\\util.cpp", note), "remove: a file a pattern gives");
    equal(words(r.exclude), "util.cpp", "remove: goes into exclude");
    equal(note, "util.cpp is in \"exclude\" now: *.cpp of Sources would take it", "remove: and Output is told why");
    equal(filesOf(resolveFiles(r, fs, neverMatched(r)), "Sources"), "main.cpp", "remove: so no group has it");
    check(removeFile(r, fs, "C:\\p\\sample.cpp", note), "remove: a named file that a pattern would take once its name is gone");
    equal(entriesOf(r, "Input") + " / " + words(r.exclude), " / util.cpp|sample.cpp", "remove: loses its name and is excluded as well");
    check(!removeFile(r, fs, "C:\\p\\nowhere.cpp", note), "remove: a file that is not in the project changes nothing");

    // and back again
    note.clear();
    check(addFile(r, fs, defs, "Sources", "C:\\p\\util.cpp", note), "add: a file that was taken out");
    equal(words(r.exclude) + " / " + note, "sample.cpp / util.cpp is no longer in \"exclude\"", "add: leaves exclude, and the pattern has it again");
    Project x = projectOf(fs, "{\"groups\":{\"Sources\":[\"*.cpp\"]},\"exclude\":[\"util*.cpp\"]}");
    check(addFile(x, fs, defs, "Sources", "C:\\p\\util.cpp", note), "add: a file an exclude pattern keeps out");
    equal(entriesOf(x, "Sources") + " / " + words(x.exclude), "*.cpp|util.cpp / util*.cpp", "add: is written by name, which beats the exclusion");

    // a file renamed
    Project n = projectOf(fs, text);
    check(renameFile(n, fs, defs, "C:\\p\\sample.cpp", "C:\\p\\input\\first.cpp", note), "rename: a named file");
    equal(entriesOf(n, "Input"), "input/first.cpp", "rename: its entry follows");
    check(!renameFile(n, fs, defs, "C:\\p\\util.cpp", "C:\\p\\tools.cpp", note), "rename: a file a pattern gives needs nothing written");
    // 1.21 (the user's report of 2026-12-23): b.c renamed b.cpp under *.c - no pattern takes the new name, and the
    // project lost the file, its one C++ file; its group takes it as Add to Project writes it
    Fake fr;
    fr.put("C:\\p\\a.c"); fr.put("C:\\p\\c.c"); fr.put("C:\\p\\b.cpp");
    Project rc = projectOf(fr, "{\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]}}");
    note.clear();
    check(renameFile(rc, fr, defs, "C:\\p\\b.c", "C:\\p\\b.cpp", note), "rename: a file renamed out of its pattern's reach is written");
    equal(entriesOf(rc, "Sources") + " / " + filesOf(resolveFiles(rc, fr, neverMatched(rc)), "Sources"), "*.c|*.cpp / a.c c.c b.cpp", "rename: its group takes the new name, and the build has it");
    Project rs = projectOf(fr, "{\"groups\":{\"Sources\":[\"*.c\",\"*.cpp\"]}}");
    check(!renameFile(rs, fr, defs, "C:\\p\\b.c", "C:\\p\\b.cpp", note), "rename: where another pattern takes the new name, nothing is written");
    Project rx = projectOf(fr, "{\"groups\":{\"Sources\":[\"*.c\"]},\"exclude\":[\"b.c\"]}");
    check(!renameFile(rx, fr, defs, "C:\\p\\b.c", "C:\\p\\b.cpp", note), "rename: a file excluded before stays out");

    // a language compiled as one run: the group's first file keeps its name in front of the pattern
    Fake fu;
    fu.put("C:\\p\\primes.u"); fu.put("C:\\p\\numbers.u");
    Project u = projectOf(fu, "{\"groups\":{\"Sources\":[]}}");
    check(addFile(u, fu, defs, "Sources", "C:\\p\\primes.u", note), "add: the first file of a language compiled as one");
    equal(entriesOf(u, "Sources"), "primes.u|*.u", "add: keeps its name in front of the pattern");
    equal(filesOf(resolveFiles(u, fu, neverMatched(u)), "Sources"), "primes.u numbers.u", "add: so it is the program's own, and the others follow");

    // names as patterns, as an outlook asks for it on a save
    Fake fn;
    fn.put("C:\\p\\a.cpp"); fn.put("C:\\p\\b.cpp"); fn.put("C:\\p\\a.h");
    Project c = projectOf(fn, "{\"groups\":{\"Sources\":[\"a.cpp\",\"b.cpp\"],\"Headers\":[\"a.h\"]}}");
    check(namesAsPatterns(c, fn, defs, note), "names as patterns: where the names are every file of the kind");
    equal(entriesOf(c, "Sources") + " / " + entriesOf(c, "Headers"), "*.cpp / *.h", "names as patterns: each list is its pattern");
    equal(note, "the project's lists of names are written as patterns, which give the same files - Sources: *.cpp; Headers: *.h", "names as patterns: Output's line");
    check(!namesAsPatterns(c, fn, defs, note), "names as patterns: a project already written so is left as it is");
}

const char *toolchainForTests =
    "{\"languages\":{\"C\":{\"role\":\"cCompiler\",\"extensions\":[\".c\"]},\"C++\":{\"role\":\"cppCompiler\",\"extensions\":[\".cpp\"]},"
    "\"Assembly\":{\"role\":\"assembler\",\"extensions\":[\".s\"]},\"Unit\":{\"role\":\"unitCompiler\",\"extensions\":[\".u\"]}},\"headerExtensions\":[\".h\"],"
    "\"libraries\":{\"urt\":{\"kind\":\"unitRuntime\",\"target\":\"box\",\"directory\":\"lib\",\"marker\":\"urt.lib\",\"files\":{\"Debug\":\"urtd.lib\",\"Release\":\"urt.lib\"},\"when\":\"unit\"}},"
    "\"folders\":{\"output\":\"out/$(Config)/$(TargetFolder)\",\"objects\":\"obj/$(Config)/$(TargetFolder)\"},"
    "\"compilerOptions\":{\"options\":{"
    "\"cc.opt\":{\"control\":\"choice\",\"choices\":[\"-O0\",\"-O1\",\"-O2\"],\"default\":{\"Debug\":\"-O0\",\"Release\":\"-O2\"},\"flag\":\"$(Value)\",\"silent\":\"-O0\"},"
    "\"cc.g\":{\"control\":\"check\",\"default\":{\"Debug\":\"1\",\"Release\":\"0\"},\"flagOn\":\"-g\",\"needs\":\"lineTable\"},"
    "\"cc.defines\":{\"control\":\"text\",\"default\":{\"Debug\":\"_DEBUG=1\",\"Release\":\"NDEBUG=1\"},\"flagEach\":\"-D$(Item)\"},"
    "\"cc.tell\":{\"control\":\"check\",\"default\":\"0\",\"environment\":\"CC_TELL\"}}},"
    "\"targets\":{\"box\":{\"ideTarget\":\"Box\",\"folder\":\"Box\",\"host\":true,\"debugInfo\":\"dwarf\",\"assemblyExtension\":\".s\",\"objectExtension\":\".o\","
    "\"programExtension\":\".exe\",\"libraryDirFlag\":\"-L\",\"libraryFlag\":\"-l \","
    "\"roles\":{\"cCompiler\":\"cc\",\"cppCompiler\":\"cxx\",\"unitCompiler\":\"uc\",\"assembler\":\"as\",\"linker\":\"ld\",\"archiver\":\"ar\"}},"
    "\"far\":{\"ideTarget\":\"Far\",\"folder\":\"Far\",\"host\":false,\"assemblyExtension\":\".s\",\"objectExtension\":\".o\","
    "\"roles\":{\"cCompiler\":\"cc\",\"assembler\":\"as\",\"linker\":\"ld\"}}},"
    "\"tools\":{"
    "\"cc\":{\"role\":\"cCompiler\",\"languages\":[\"C\"],\"exe\":\"cc.exe\",\"words\":[\"cc\"],\"lookup\":{\"installDir\":\"bin\"},\"archFlag\":\"-arch $(Arch)\","
    "\"includeFlag\":\"-I\",\"defineFlag\":\"-D\",\"options\":[\"cc.opt\",\"cc.g\",\"cc.defines\",\"cc.tell\"],"
    "\"operations\":{\"compileToAssembly\":{\"args\":\"-S \\\"$(Source)\\\" -o \\\"$(AsmFile)\\\" $(ArchFlag) $(ConfigFlags) $(IncludeFlags) $(DefineFlags) $(CompileFlags)\"}}},"
    "\"cxx\":{\"role\":\"cppCompiler\",\"languages\":[\"C++\"],\"exe\":\"cxx.exe\",\"words\":[\"cxx\"],\"lookup\":{\"installDir\":\"bin\"},"
    "\"configFlags\":{\"Debug\":\"-g\",\"Release\":\"-O2\"},"
    "\"operations\":{\"compileToAssembly\":{\"args\":\"-S \\\"$(Source)\\\" -o \\\"$(AsmFile)\\\" $(ConfigFlags)\"}}},"
    "\"uc\":{\"role\":\"unitCompiler\",\"languages\":[\"Unit\"],\"exe\":\"uc.exe\",\"lookup\":{\"installDir\":\"bin\"},"
    "\"operations\":{\"compileToAssembly\":{\"args\":\"-S $(Sources) -o \\\"$(AsmFile)\\\"\"}}},"
    "\"as\":{\"role\":\"assembler\",\"exe\":\"as.exe\",\"lookup\":{\"installDir\":\"bin\"},\"operations\":{\"assemble\":{\"args\":\"\\\"$(AsmFile)\\\" -o \\\"$(ObjFile)\\\" $(AsmFlags)\"}}},"
    "\"ld\":{\"role\":\"linker\",\"exe\":\"ld.exe\",\"lookup\":{\"installDir\":\"bin\"},\"linkFlags\":{\"Debug\":\"--debug\"},\"responseFile\":\"@$(File)\","
    "\"operations\":{\"link\":{\"args\":\"$(Objects) -o \\\"$(Output)\\\" $(LibDirFlags) $(LibFlags) $(LinkFlags)\"}}},"
    "\"ar\":{\"role\":\"archiver\",\"exe\":\"ar.exe\",\"lookup\":{\"installDir\":\"bin\"},\"operations\":{\"archive\":{\"args\":\"-r \\\"$(Output)\\\" $(Objects)\"}}}}}";

struct Bench {
    Fake fs;
    Paths paths;
    Bench() {
        paths.programFolder = "C:\\gride";
        paths.shippedToolchain = "C:\\gride\\toolchain.json";
        fs.put(paths.shippedToolchain, toolchainForTests);
        fs.put("C:\\gride\\compatibility.json", "{}");      // 1.20: beside it; one that is not there is said in every plan
        const char *tools[] = { "cc.exe", "cxx.exe", "as.exe", "ld.exe", "uc.exe", "ar.exe", "lib\\urt.lib", "lib\\urtd.lib" };
        for (int i = 0; i < 8; ++i) fs.put(std::string("C:\\gride\\") + tools[i]);
    }
    Plan plan(const std::string &pro, const std::string &config = "Debug", const std::string &target = "box", Action action = Build, const std::string &file = "") {
        fs.put("C:\\p\\demo.pro", pro);
        Workspace w = Workspace::load(paths, fs, fs);
        Request r;
        r.project = "C:\\p\\demo.pro";
        r.configuration = config;
        r.target = target;
        r.action = action;
        r.file = file;
        return w.plan(r);
    }
};

std::string line(const Step &s) { return leaf(s.program) + " " + join(s.argv, " "); }
std::string problemsOf(const Plan &p) {
    Words r;
    for (size_t i = 0; i < p.problems.size(); ++i) r.push_back(p.problems[i].severity + ": " + p.problems[i].text);
    return join(r, " / ");
}

// the same through the workspace, as an outlook calls it: the entries it holds, not the .pro's
void testEntriesHeld() {
    Bench b;
    b.fs.put("C:\\w\\demo.pro", "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}");
    b.fs.put("C:\\w\\main.c"); b.fs.put("C:\\w\\util.c"); b.fs.put("C:\\w\\obj\\Debug\\Box\\main.c");
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    ProjectEntries held;
    held.groups.resize(1);
    held.groups[0].name = "Sources";
    held.groups[0].entries.push_back("*.c");
    std::vector<Listed> listed = w.files("C:\\w\\demo.pro", held);
    check(listed.size() == 1 && listed[0].pattern && words(listed[0].files) == "main.c|util.c", "workspace: the files of the entries held, the object folder left out");
    EntriesChange gone = w.withoutFile("C:\\w\\demo.pro", held, "C:\\w\\util.c");
    check(gone.changed && words(gone.entries.exclude) == "util.c" && words(gone.entries.groups[0].entries) == "*.c", "workspace: a file removed is excluded");
    EntriesChange same1 = w.withFile("C:\\w\\demo.pro", held, "Sources", "C:\\w\\main.c");
    check(!same1.changed && words(same1.entries.groups[0].entries) == "*.c", "workspace: nothing to write gives the entries back as they were");
    ProjectEntries names;
    names.groups.resize(1);
    names.groups[0].name = "Sources";
    names.groups[0].entries.push_back("main.c"); names.groups[0].entries.push_back("util.c");
    EntriesChange compact = w.asPatterns("C:\\w\\demo.pro", names);
    check(compact.changed && words(compact.entries.groups[0].entries) == "*.c", "workspace: names as patterns");
    EntriesChange moved = w.renamed("C:\\w\\demo.pro", names, "C:\\w\\util.c", "C:\\w\\tools.c");
    check(moved.changed && words(moved.entries.groups[0].entries) == "main.c|tools.c", "workspace: a renamed file's entry follows");
    // 1.21: as Black and Grey rename a file - on disk first, then the entries - b.c to b.cpp under *.c stays in the project
    b.fs.put("C:\\w\\b.cpp");
    EntriesChange out = w.renamed("C:\\w\\demo.pro", held, "C:\\w\\b.c", "C:\\w\\b.cpp");
    check(out.changed && words(out.entries.groups[0].entries) == "*.c|*.cpp", "workspace: a file renamed out of its pattern's reach keeps its group: " + words(out.entries.groups[0].entries));
}

// One compiler to a project (1.12): a project with a C++ file in it compiles its .c files as C++, where the C++
// compiler can be told so; a project of .c files, .h headers and assembly stays the C compiler's.
void testOneCompiler() {
    Bench b;
    std::string tc = toolchainForTests;
    const std::string cxx = "\"cxx\":{\"role\":\"cppCompiler\",\"languages\":[\"C++\"],";
    tc.replace(tc.find(cxx), cxx.size(), cxx + "\"asLanguageFlags\":{\"C++\":\"-xc++\"},");
    b.fs.put(b.paths.shippedToolchain, tc);
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\util.c"); b.fs.put("C:\\p\\a.h"); b.fs.put("C:\\p\\x.cpp");
    b.fs.put("C:\\p\\b.hpp"); b.fs.put("C:\\p\\start.s"); b.fs.put("C:\\p\\CRC.C");

    Plan c = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"util.c\",\"CRC.C\",\"start.s\"],\"Headers\":[\"a.h\"]}}");
    bool allCc = c.runnable() && c.steps.size() >= 3;
    for (size_t i = 0; i < 3 && i < c.steps.size(); ++i) allCc = allCc && c.steps[i].tool == "cc" && line(c.steps[i]).find("-xc++") == std::string::npos;
    check(allCc, "one compiler: .c files (CRC.C too), a .h and assembly are a C project, all to the C compiler: " + problemsOf(c));

    Plan m = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"x.cpp\"],\"Headers\":[\"a.h\"]}}");
    check(m.runnable() && m.steps.size() >= 2 && m.steps[0].tool == "cxx" && m.steps[1].tool == "cxx",
          "one compiler: a .cpp makes it a C++ project, and main.c goes to the C++ compiler: " + problemsOf(m));
    if (m.steps.size() >= 2) {
        equal(line(m.steps[0]), "cxx.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -g -xc++", "one compiler: told it is C++");
        check(m.steps[0].why.find("a C++ project (x.cpp is C++)") != std::string::npos, "one compiler: the step says which file made it C++: " + m.steps[0].why);
        check(line(m.steps[1]).find("-xc++") == std::string::npos, "one compiler: a .cpp needs no telling");
    }

    Plan h = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"],\"Headers\":[\"b.hpp\"]}}");
    check(h.runnable() && !h.steps.empty() && h.steps[0].tool == "cxx" && h.steps[0].why.find("b.hpp") != std::string::npos,
          "one compiler: a C++ header makes it a C++ project too: " + problemsOf(h));

    // 1.21: a group that names the C compiler no longer keeps its files C - one C++ file binds the whole project to the
    // C++ compiler (the user, 2026-12-23), and the build says so once; since 1.24 as any group's word that gives way
    Plan n = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.cpp\"],\"C\":{\"files\":[\"main.c\"],\"toolchain\":\"cc\"}}}");
    bool bound = false;
    for (size_t i = 0; i < n.steps.size(); ++i) if (line(n.steps[i]).find("main.c ") != std::string::npos) bound = n.steps[i].tool == "cxx" && line(n.steps[i]).find("-xc++") != std::string::npos;
    check(n.runnable() && bound, "one compiler: a group that names the C compiler in a C++ project is bound to the C++ compiler: " + problemsOf(n));
    check(join(n.notes, " | ").find("the group C names cc, but a project has one compiler (the project's compiler is Automatic): its files are compiled by cxx") != std::string::npos,
          "one compiler: and a note says so: " + join(n.notes, " | "));

    Plan one = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"x.cpp\"]}}", "Debug", "box", CompileFile, "C:\\p\\main.c");
    check(one.runnable() && !one.steps.empty() && one.steps[0].tool == "cxx", "one compiler: Compile on a .c of a C++ project is the C++ compiler's too: " + problemsOf(one));
}

// 1.21 (the user's decision of 2026-12-23): the compiler the user selects wins. cxx stands for cpp11 (it can be told a
// .c is C++), cc for c90, uc for shalimar and both for cl.
void testSelectedCompiler() {
    Bench b;
    std::string tc = toolchainForTests;
    const std::string cxx = "\"cxx\":{\"role\":\"cppCompiler\",\"languages\":[\"C++\"],";
    tc.replace(tc.find(cxx), cxx.size(), cxx + "\"asLanguageFlags\":{\"C++\":\"-xc++\"},");
    const std::string tools = "\"tools\":{";
    tc.replace(tc.find(tools), tools.size(), tools + "\"both\":{\"role\":\"hostCompiler\",\"languages\":[\"C\",\"C++\"],\"exe\":\"both.exe\",\"words\":[\"both\"],\"lookup\":{\"installDir\":\"bin\"},"
               "\"operations\":{\"compileToAssembly\":{\"args\":\"-S \\\"$(Source)\\\" -o \\\"$(AsmFile)\\\" $(ConfigFlags)\"}}},");
    b.fs.put(b.paths.shippedToolchain, tc);
    b.fs.put("C:\\gride\\both.exe");
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\util.c"); b.fs.put("C:\\p\\x.cpp");
    struct Of {
        static std::string tools(const Plan &p) { Words r; for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == "compile") r.push_back(p.steps[i].tool + (line(p.steps[i]).find(" -xc++") != std::string::npos ? "+xc++" : "")); return join(r, " "); }
        static std::string said(const Plan &p) { return join(p.notes, " | "); }
    };
    const std::string allC = "\"Sources\":[\"main.c\",\"util.c\"]", mixed = "\"Sources\":[\"main.c\",\"util.c\",\"x.cpp\"]";

    // cpp11 selected on a project of .c files alone: every .c to it as C++ - by the project, a group, the settings
    Plan p = b.plan("{\"name\":\"demo\",\"toolchain\":\"cxx\",\"groups\":{" + allC + "}}");
    equal(Of::tools(p), "cxx+xc++ cxx+xc++", "selected: cpp11 named by the project compiles every .c as C++: " + problemsOf(p));
    if (!p.steps.empty()) {
        equal(line(p.steps[0]), "cxx.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -g -xc++", "selected: its command line");
        equal(p.steps[0].why, "chosen: the project names cxx, which reads .c files as C++", "selected: and the step says why");
    }
    // a group's compiler of C or C++ gives way to the project's (1.24): one compiler to a project, the override said
    // once a group - the project Automatic on .c files alone stays c90's, a project naming cpp11 takes the group's files
    Plan g = b.plan("{\"name\":\"demo\",\"groups\":{\"Mine\":{\"files\":[\"main.c\",\"util.c\"],\"toolchain\":\"cxx\"}}}");
    equal(Of::tools(g), "cc cc", "group: cpp11 named by a group gives way to Automatic: " + problemsOf(g));
    check(Of::said(g).find("the group Mine names cxx, but a project has one compiler (the project's compiler is Automatic): its files are compiled by cc") != std::string::npos,
          "group: the override said: " + Of::said(g));
    Plan gc = b.plan("{\"name\":\"demo\",\"toolchain\":\"cxx\",\"groups\":{\"Sources\":[\"main.c\"],\"Engine\":{\"files\":[\"util.c\"],\"toolchain\":\"cc\"}}}");
    equal(Of::tools(gc), "cxx+xc++ cxx+xc++", "group: c90 named by a group in a project naming cpp11 - one compiler: " + problemsOf(gc));
    check(Of::said(gc).find("the group Engine names cc, but a project has one compiler (the project names cxx): its files are compiled by cxx") != std::string::npos,
          "group: and said once: " + Of::said(gc));
    if (gc.steps.size() > 1) equal(gc.steps[1].why, "chosen: the project names cxx, which reads .c files as C++", "group: the file's reason is the project's");
    Plan gs = b.plan("{\"name\":\"demo\",\"toolchain\":\"cc\",\"groups\":{\"Sources\":[\"main.c\"],\"Engine\":{\"files\":[\"util.c\"],\"toolchain\":\"cc\"}}}");
    check(Of::tools(gs) == "cc cc" && Of::said(gs).find("the group") == std::string::npos, "group: a group naming the project's own compiler says nothing: " + Of::said(gs));
    Plan gu = b.plan("{\"name\":\"demo\",\"toolchain\":\"cxx\",\"groups\":{\"Sources\":[\"main.c\"],\"Engine\":{\"files\":[\"util.c\"],\"toolchain\":\"uc\"}}}");
    check(!gu.runnable() && problemsOf(gu).find("uc does not compile C: util.c (the group Engine names uc)") != std::string::npos,
          "group: a group naming shalimar keeps its word: " + problemsOf(gu));
    Plan f = b.plan("{\"name\":\"demo\",\"toolchain\":\"cxx\",\"groups\":{" + allC + "}}", "Debug", "box", CompileFile, "C:\\p\\util.c");
    equal(Of::tools(f), "cxx+xc++", "selected: Compile on one .c is cpp11's too: " + problemsOf(f));

    // c90 selected: a project of .c files alone is its; one C++ file binds the project to cpp11, with a note
    Plan c = b.plan("{\"name\":\"demo\",\"toolchain\":\"cc\",\"groups\":{" + allC + "}}");
    equal(Of::tools(c), "cc cc", "selected: c90 named on .c files alone: " + problemsOf(c));
    Plan m = b.plan("{\"name\":\"demo\",\"toolchain\":\"cc\",\"groups\":{" + mixed + "}}");
    check(m.runnable() && Of::tools(m) == "cxx+xc++ cxx+xc++ cxx", "selected: c90 named with a C++ file - not refused, every file cpp11's: " + Of::tools(m) + " " + problemsOf(m));
    check(Of::said(m).find("cc is selected (the project names cc), but x.cpp is C++, so the whole project is compiled by cxx, its .c files as C++") != std::string::npos,
          "selected: the note: " + Of::said(m));
    if (m.steps.size() > 2) check(m.steps[0].why.find("a C++ project (x.cpp is C++), bound to its C++ compiler: cc, which the project names, compiles C alone") != std::string::npos,
                                  "selected: a bound file's reason: " + m.steps[0].why);

    // Automatic: the rule of 1.12, both ways
    Plan a = b.plan("{\"name\":\"demo\",\"toolchain\":\"auto\",\"groups\":{" + allC + "}}");
    equal(Of::tools(a), "cc cc", "selected: Automatic on .c files alone is c90's");
    Plan am = b.plan("{\"name\":\"demo\",\"groups\":{" + mixed + "}}");
    equal(Of::tools(am), "cxx+xc++ cxx+xc++ cxx", "selected: Automatic with a C++ file is cpp11's, .c as C++");
    if (!am.steps.empty()) equal(am.steps[0].why, "chosen: a C++ project (x.cpp is C++), so its .c files are C++ too", "selected: Automatic's reason as it was");

    // shalimar and cl as they were
    Plan u = b.plan("{\"name\":\"demo\",\"toolchain\":\"uc\",\"groups\":{" + allC + "}}");
    check(!u.runnable() && problemsOf(u).find("uc does not compile C: main.c (the project names uc)") != std::string::npos, "selected: shalimar named on C is refused as before: " + problemsOf(u));
    Plan um = b.plan("{\"name\":\"demo\",\"toolchain\":\"uc\",\"groups\":{" + mixed + "}}");
    check(!um.runnable() && problemsOf(um).find("uc does not compile C++: main.c (the project names uc)") != std::string::npos, "selected: and on a C++ project: " + problemsOf(um));
    Plan l = b.plan("{\"name\":\"demo\",\"toolchain\":\"both\",\"groups\":{" + allC + "}}");
    equal(Of::tools(l), "both both", "selected: cl named on C compiles it, by its name");
    Plan lm = b.plan("{\"name\":\"demo\",\"toolchain\":\"both\",\"groups\":{" + mixed + "}}");
    equal(Of::tools(lm), "both both both", "selected: cl named on a C++ project compiles every file, each by its name: " + problemsOf(lm));

    // the settings' word: cpp11 there takes .c files as C++; c90 there gives way to a C++ file with the note
    b.paths.settings = "C:\\u\\settings.json";
    b.fs.put(b.paths.settings, "{\"build\":{\"compiler\":\"cxx\"}}");
    Plan s = b.plan("{\"name\":\"demo\",\"groups\":{" + allC + "}}");
    equal(Of::tools(s), "cxx+xc++ cxx+xc++", "selected: cpp11 named by the settings compiles every .c as C++: " + problemsOf(s) + " " + Of::said(s));
    if (!s.steps.empty()) equal(s.steps[0].why, "chosen: the settings name cxx, which reads .c files as C++", "selected: the settings' word, said");
    check(Of::said(s).find("does not compile") == std::string::npos, "selected: and no note passes it over: " + Of::said(s));
    b.fs.put(b.paths.settings, "{\"build\":{\"compiler\":\"cc\"}}");
    Plan sm = b.plan("{\"name\":\"demo\",\"groups\":{" + mixed + "}}");
    check(sm.runnable() && Of::tools(sm) == "cxx+xc++ cxx+xc++ cxx" &&
          Of::said(sm).find("cc is selected (the settings name cc), but x.cpp is C++, so the whole project is compiled by cxx, its .c files as C++") != std::string::npos,
          "selected: c90 named by the settings with a C++ file: " + Of::tools(sm) + " " + Of::said(sm));
    Plan sc = b.plan("{\"name\":\"demo\",\"groups\":{" + allC + "}}");
    equal(Of::tools(sc), "cc cc", "selected: c90 named by the settings on .c files alone");
    b.fs.put(b.paths.settings, "{\"build\":{\"compiler\":\"cxx\"}}");
    Plan sg = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"],\"Engine\":{\"files\":[\"util.c\"],\"toolchain\":\"cc\"}}}");
    check(Of::tools(sg) == "cxx+xc++ cxx+xc++" &&
          Of::said(sg).find("the group Engine names cc, but a project has one compiler (the settings name cxx): its files are compiled by cxx") != std::string::npos,
          "group: the settings' cpp11 takes a group naming c90 too: " + Of::tools(sg) + " " + Of::said(sg));
}

// a test toolchain with an emulated target (emu: its runtime, its flat memory) and ".asm" assembly beside ".s", for
// the checks of 1.21's assembly, linker command files and libraries
std::string emulatedToolchain() {
    std::string tc = toolchainForTests;
    const std::string cxx = "\"cxx\":{\"role\":\"cppCompiler\",\"languages\":[\"C++\"],";
    tc.replace(tc.find(cxx), cxx.size(), cxx + "\"asLanguageFlags\":{\"C++\":\"-xc++\"},");
    const std::string tools = "\"tools\":{";
    tc.replace(tc.find(tools), tools.size(), tools + "\"both\":{\"role\":\"hostCompiler\",\"languages\":[\"C\",\"C++\"],\"exe\":\"both.exe\",\"words\":[\"both\"],\"lookup\":{\"installDir\":\"bin\"},"
               "\"operations\":{\"compileToAssembly\":{\"args\":\"-S \\\"$(Source)\\\" -o \\\"$(AsmFile)\\\" $(ConfigFlags)\"}}},");
    const std::string asmExt = "\"extensions\":[\".s\"]";
    tc.replace(tc.find(asmExt), asmExt.size(), "\"extensions\":[\".s\",\".asm\"]");
    const std::string targets = "\"targets\":{";
    tc.replace(tc.find(targets), targets.size(), targets +
               "\"emu\":{\"ideTarget\":\"Emu\",\"folder\":\"Emu\",\"host\":false,\"emulated\":true,\"runtime\":\"ert\",\"linkerCommandFile\":\"flat\","
               "\"assemblyExtension\":\".s\",\"objectExtension\":\".o\",\"programExtension\":\".out\",\"libraryDirFlag\":\"-i\",\"libraryFlag\":\"-l \","
               "\"roles\":{\"cCompiler\":\"cc\",\"cppCompiler\":\"cxx\",\"unitCompiler\":\"uc\",\"assembler\":\"as\",\"linker\":\"ld\"}},");
    const std::string libs = "\"libraries\":{";
    tc.replace(tc.find(libs), libs.size(), libs + "\"ert\":{\"kind\":\"runtime\",\"target\":\"emu\",\"directory\":\"lib\",\"marker\":\"ert.lib\",\"files\":{\"Debug\":\"ertd.lib\",\"Release\":\"ert.lib\"}},");
    tc.replace(tc.rfind('}'), 1, ",\"linkerCommandFiles\":{\"flat\":{\"name\":\"flat.cmd\",\"lines\":[\"MEMORY { RAM : origin = 0, length = 0x1000 }\"]}}}");
    return tc;
}

// **.asm, .s and .cmd go with every compiler choice but Shalimar; a .lib among the files goes to the linker** (1.21,
// the user, 2026-12-23: ".cmd and .asm inside a .c project or .cpp project, would be acceptable to all of the options
// other than shalimar", "along with a .lib file going directly to linker"). An assembly file to the target's
// assembler, a linker command file to the linker, whatever compiler a group, the project or the settings name - and a
// library among the project's files linked, which the link never took (only "libraries" and a configuration's "libs").
void testAnyCompilerTakesAssembly() {
    Bench b;
    b.fs.put(b.paths.shippedToolchain, emulatedToolchain());
    b.fs.put("C:\\gride\\both.exe"); b.fs.put("C:\\gride\\lib\\ert.lib"); b.fs.put("C:\\gride\\lib\\ertd.lib");
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\x.s"); b.fs.put("C:\\p\\y.asm"); b.fs.put("C:\\p\\m.lib"); b.fs.put("C:\\p\\n.a");
    b.fs.put("C:\\p\\board.cmd", "MEMORY { SDRAM : origin = 0xC0000000, length = 0x4000000 }\nSECTIONS { .text > SDRAM }\n");
    struct Of {
        static std::string kinds(const Plan &p, const std::string &kind) {
            Words r;
            for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == kind) r.push_back(p.steps[i].tool + ":" + p.steps[i].shown);
            return join(r, " ");
        }
        static const Step *link(const Plan &p) { for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == "link") return &p.steps[i]; return 0; }
        static bool links(const Plan &p, const std::string &file) {
            const Step *l = link(p);
            if (!l) return false;
            for (size_t i = 0; i < l->argv.size(); ++i) if (endsWith(l->argv[i], file)) return true;
            for (size_t i = 0; i < l->inputs.size(); ++i) if (endsWith(l->inputs[i], file)) return true;
            return false;
        }
    };
    const char *words[] = { "cxx", "cc", "both", "auto" };
    const char *targets[] = { "box", "emu" };
    for (int t = 0; t < 2; ++t)
        for (int w = 0; w < 4; ++w)
            for (int cpp = 0; cpp < 2; ++cpp)
                for (int by = 0; by < 3; ++by) {
                    const std::string word = words[w], target = targets[t];
                    if (word == "both" && target == "emu") continue;          // cl builds for the machine it is on
                    if (cpp) b.fs.put("C:\\p\\z.cpp"); else b.fs.remove("C:\\p\\z.cpp");
                    const std::string sources = std::string("\"main.c\"") + (cpp ? ",\"z.cpp\"" : "");
                    // the word: by the project, by a group holding only the assembly, by the settings
                    std::string pro;
                    b.paths.settings.clear();
                    if (by == 0) pro = "{\"name\":\"demo\",\"toolchain\":\"" + word + "\",\"groups\":{\"Sources\":[" + sources + ",\"x.s\",\"y.asm\",\"board.cmd\",\"m.lib\",\"n.a\"]}}";
                    else if (by == 1) pro = "{\"name\":\"demo\",\"groups\":{\"Sources\":[" + sources + ",\"board.cmd\"],\"Asm\":{\"files\":[\"x.s\",\"y.asm\"],\"toolchain\":\"" + word + "\"},\"Libraries\":[\"*.lib\",\"*.a\"]}}";
                    else {
                        b.paths.settings = "C:\\u\\settings.json";
                        b.fs.put(b.paths.settings, "{\"build\":{\"compiler\":\"" + word + "\"}}");
                        pro = "{\"name\":\"demo\",\"groups\":{\"Sources\":[" + sources + ",\"x.s\",\"y.asm\",\"board.cmd\",\"m.lib\",\"n.a\"]}}";
                    }
                    Plan p = b.plan(pro, "Debug", target);
                    const std::string what = std::string("asm/lib: ") + (by == 0 ? "the project" : by == 1 ? "a group of the assembly" : "the settings") + " naming " +
                                             word + (cpp ? ", a C++ project" : ", a C project") + ", " + target + ": ";
                    check(p.runnable(), what + "not refused: " + problemsOf(p));
                    const std::string as = Of::kinds(p, "assemble");
                    check(as.find("as:x.s") != std::string::npos && as.find("as:y.asm") != std::string::npos, what + "x.s and y.asm to the target's assembler: " + as);
                    check(Of::links(p, "m.lib"), what + "m.lib linked");
                    check(Of::links(p, "n.a"), what + "n.a linked (not Windows)");
                    if (target == "emu") check(Of::links(p, "board.cmd") && !Of::links(p, "flat.cmd"), what + "the project's board.cmd linked, not GRIDE's flat memory");
                }
    b.paths.settings.clear();
    b.fs.remove("C:\\p\\z.cpp");

    // said once, among the notes
    Plan said = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"m.lib\"]}}");
    check(join(said.notes, " | ").find("m.lib is a library among the project's files: the link takes it") != std::string::npos, "asm/lib: the library said: " + join(said.notes, " | "));
    // a library named and not there: said as a source is, not handed to the linker
    Plan gone = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"gone.lib\"]}}");
    check(!gone.runnable() && problemsOf(gone).find("the build names gone.lib, and it is not there") != std::string::npos, "asm/lib: a library not there is said: " + problemsOf(gone));

    // Shalimar as it was: named by the project on C, refused as before; its program takes no library of the files
    Plan u = b.plan("{\"name\":\"demo\",\"toolchain\":\"uc\",\"groups\":{\"Sources\":[\"main.c\",\"x.s\",\"m.lib\"]}}");
    check(!u.runnable() && problemsOf(u).find("uc does not compile C: main.c (the project names uc)") != std::string::npos, "asm/lib: Shalimar named on C refused as before: " + problemsOf(u));
    b.fs.put("C:\\p\\a.u"); b.fs.put("C:\\p\\b.u");
    Plan uu = b.plan("{\"name\":\"demo\",\"toolchain\":\"uc\",\"groups\":{\"Sources\":[\"a.u\",\"b.u\",\"m.lib\"]}}");
    check(uu.runnable() && !Of::links(uu, "m.lib"), "asm/lib: a Shalimar program links no library of its files, as before: " + problemsOf(uu));
    Plan ua = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"a.u\",\"b.u\",\"m.lib\"]}}");
    check(ua.runnable() && !Of::links(ua, "m.lib"), "asm/lib: nor one Automatic makes: " + problemsOf(ua));
    // a group naming Shalimar on the assembly alone: assembled, as it was
    Plan ug = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"],\"Asm\":{\"files\":[\"x.s\"],\"toolchain\":\"uc\"}}}");
    check(ug.runnable() && Of::kinds(ug, "assemble").find("as:x.s") != std::string::npos, "asm/lib: a group naming Shalimar on assembly, assembled as before: " + problemsOf(ug));
    // Windows takes .lib, not .a
    b.fs.put(b.paths.shippedToolchain, replaceAll(emulatedToolchain(), "\"box\":{\"ideTarget\":\"Box\"", "\"x86_64-windows\":{\"ideTarget\":\"Win\""));
    Plan win = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"m.lib\",\"n.a\"]}}", "Debug", "x86_64-windows");
    check(win.runnable() && Of::links(win, "m.lib") && !Of::links(win, "n.a"), "asm/lib: Windows links .lib and not .a: " + problemsOf(win));
}

// **A Shalimar program that calls C and C++**: the compiler is asked which bridges it writes, and each is an output of the
// compile, a file for the assembler and an object of the link. The project's C stays C and its C++ is C++, whatever
// the project names, and its libraries are linked.
void testShalimarCallsC() {
    Bench b;
    b.fs.put(b.paths.shippedToolchain, replaceAll(toolchainForTests, "\"uc\":{\"role\":\"unitCompiler\",\"languages\":[\"Unit\"],\"exe\":\"uc.exe\",\"lookup\":{\"installDir\":\"bin\"},",
             "\"uc\":{\"role\":\"unitCompiler\",\"languages\":[\"Unit\"],\"exe\":\"uc.exe\",\"lookup\":{\"installDir\":\"bin\"},\"archFlag\":\"--target=$(Arch)\","));
    std::string tools;
    b.fs.read(b.paths.shippedToolchain, tools);
    const size_t uc = tools.find("\"uc\":{"), ops = tools.find("\"operations\":{", uc);
    b.fs.put(b.paths.shippedToolchain, tools.substr(0, ops) + "\"operations\":{\"listBridges\":{\"args\":\"--bridge $(ArchFlag) $(Sources)\"}," + tools.substr(ops + 14));
    b.fs.put("C:\\p\\a.u", "include \"sub/more.u\"\nfun <> = main() {\n}\n");
    b.fs.put("C:\\p\\sub\\more.u", "uses <real> = mean(v[n]: real)\nuses <> = geo::spread(v[n]: real)\n");
    b.fs.put("C:\\p\\sub\\mean.h"); b.fs.put("C:\\p\\sub\\spread.h");
    b.fs.put("C:\\p\\mean.c"); b.fs.put("C:\\p\\spread.cpp"); b.fs.put("C:\\p\\m.lib");
    const std::string sources = "\"groups\":{\"Sources\":[\"a.u\",\"mean.c\",\"spread.cpp\",\"m.lib\"]}}";
    b.fs.outputs[Fake::key("C:\\gride\\uc.exe")] = "// ---- mean\n#include <mean.h>\r\n// ---- spread\r\nint x;\n";
    const char *names[] = { "auto", "uc" };
    for (int n = 0; n < 2; ++n) {
        Plan p = b.plan(std::string("{\"name\":\"demo\",\"toolchain\":\"") + names[n] + "\"," + sources);
        const std::string what = std::string("shalimar calls C, the project says ") + names[n] + ": ";
        check(p.runnable(), what + "built: " + problemsOf(p));
        std::string compiled, assembled, objects, inputs, outputs;
        for (size_t i = 0; i < p.steps.size(); ++i) {
            const Step &s = p.steps[i];
            if (s.kind == "compile") compiled += s.tool + ":" + s.shown + " ";
            if (s.kind == "assemble") assembled += s.shown + " ";
            if (s.kind == "compile" && s.tool == "uc") for (size_t k = 0; k < s.inputs.size(); ++k) inputs += leaf(s.inputs[k]) + " ";
            if (s.kind == "compile" && s.tool == "uc") for (size_t k = 0; k < s.outputs.size(); ++k) outputs += leaf(s.outputs[k]) + " ";
            if (s.kind == "link") for (size_t k = 0; k < s.inputs.size(); ++k) objects += leaf(s.inputs[k]) + " ";
        }
        equal(compiled, "uc:a.u cc:mean.c cxx:spread.cpp ", what + "each file by its own compiler, the C as C beside a C++ file");
        check(assembled.find("a.bridge0.") != std::string::npos && assembled.find("a.bridge1.") != std::string::npos, what + "the bridges assembled: " + assembled);
        check(objects.find("a.bridge0.") != std::string::npos && objects.find("a.bridge1.") != std::string::npos && objects.find("m.lib") != std::string::npos,
              what + "the bridges and the library linked: " + objects);
        check(outputs.find("a.bridge1.") != std::string::npos, what + "the bridges are outputs of the compile: " + outputs);
        check(inputs.find("more.u") != std::string::npos && inputs.find("mean.h") != std::string::npos && inputs.find("spread.h") != std::string::npos,
              what + "an included file and the functions' headers are inputs: " + inputs);
        check(b.fs.askedLast.find("--bridge --target=") == 0 && b.fs.askedLast.find("a.u") != std::string::npos, what + "asked: " + b.fs.askedLast);
    }
    // one file compiled alone has its bridges too
    Plan alone = b.plan("{\"name\":\"demo\"," + sources, "Debug", "box", CompileFile, "C:\\p\\a.u");
    std::string shown;
    for (size_t i = 0; i < alone.steps.size(); ++i) shown += alone.steps[i].shown + " ";
    check(shown.find("a.bridge1.") != std::string::npos, "shalimar calls C, Compile File: the bridges: " + shown);
    // refused by its compiler, or calling nothing: planned as before, and a program with no "uses" is not asked about
    b.fs.outputs.clear();
    Plan none = b.plan("{\"name\":\"demo\"," + sources);
    std::string steps;
    for (size_t i = 0; i < none.steps.size(); ++i) steps += none.steps[i].shown + " ";
    check(none.runnable() && steps.find("bridge") == std::string::npos, "shalimar calls C, the compiler lists nothing: " + steps);
    b.fs.outputs[Fake::key("C:\\gride\\uc.exe")] = "// ---- mean\n";
    b.fs.askedLast.clear();
    b.fs.put("C:\\p\\a.u", "uses sqrt, abs\nfun <> = main() {\n}\n");
    Plan pure = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"a.u\",\"m.lib\"]}}");
    check(pure.runnable() && b.fs.askedLast.empty(), "shalimar, borrowing from the library alone: its compiler is not asked: " + b.fs.askedLast);
}

// **A library the project names by its file name alone is found in GRIDE's own library folders** (1.21, the user's
// report of 2026-12-23: "In 1.10.45, I'd to give the project the complete/absolute library path of GRIDE/lib").
// "libraries": ["printf6x.lib"] was linked as <project>\printf6x.lib. Now the project's folder first, then the folders
// toolchain.json names for the target's libraries (on Windows those of the C runtime in force), by the full path; a
// name found nowhere as before, with where it was looked for; a name with a folder, or absolute, as written.
void testBareLibraries() {
    Bench b;
    b.fs.put(b.paths.shippedToolchain, builtIn("toolchain.json"));
    b.fs.put("C:\\gride\\compatibility.json", builtIn("compatibility.json"));
    const char *files[] = { "c90.exe", "asm6x.exe", "lnk6x.exe", "masm.exe", "link.exe",
                            "lib\\tms6747\\rts6x.lib", "lib\\tms6747\\rts6xd.lib", "lib\\tms6747\\printf6x.lib", "lib\\tms6747\\printf6xd.lib",
                            "lib\\x86_64-windows\\grtstart.lib", "lib\\x86_64-windows\\grtcompat.lib", "lib\\x86_64-windows\\grtcxx.lib", "lib\\x86_64-windows\\grtc.lib",
                            "lib\\x86_64-windows\\grtwin.lib", "lib\\x86_64-windows\\grtstartd.lib", "lib\\x86_64-windows\\grtcompatd.lib", "lib\\x86_64-windows\\grtcxxd.lib",
                            "lib\\x86_64-windows\\grtcd.lib", "lib\\x86_64-windows\\grtwind.lib", "lib\\x86_64-windows\\kernel32.lib",
                            "lib\\x86_64-windows\\shmrt.lib", "lib\\x86_64-windows\\shmrtd.lib", "lib\\x86_64-windows\\msvc\\shmrt.lib", "lib\\x86_64-windows\\msvc\\shmrtd.lib" };
    for (size_t i = 0; i < sizeof files / sizeof *files; ++i) b.fs.put(std::string("C:\\gride\\") + files[i]);
    b.fs.put("C:\\p\\main.c");
    struct Of {
        static std::string link(const Plan &p) { for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == "link") return " " + join(p.steps[i].argv, " ") + " "; return std::string(); }
        static bool links(const Plan &p, const std::string &file) { return link(p).find(" " + file + " ") != std::string::npos; }
        static std::string pro(const std::string &library) { return "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"libraries\":[\"" + library + "\"]}"; }
    };
    const char *configs[] = { "Debug", "Release" };
    for (int c = 0; c < 2; ++c) {
        const std::string config = configs[c], at = std::string("bare library, tms6747 ") + config + ": ";
        // only in GRIDE's lib\tms6747: GRIDE's, by its full path, and said
        Plan g = b.plan(Of::pro("printf6x.lib"), config, "tms6747");
        check(g.runnable() && Of::links(g, "C:\\gride\\lib\\tms6747\\printf6x.lib") && !Of::links(g, "C:\\p\\printf6x.lib"),
              at + "GRIDE's printf6x.lib, not the project folder's - " + Of::link(g) + problemsOf(g));
        check(join(g.notes, " | ").find("printf6x.lib is GRIDE's, from C:\\gride\\lib\\tms6747 - it is not in the project's folder") != std::string::npos, at + "said - " + join(g.notes, " | "));
        // the project's own copy wins
        b.fs.put("C:\\p\\printf6x.lib");
        Plan own = b.plan(Of::pro("printf6x.lib"), config, "tms6747");
        check(Of::links(own, "C:\\p\\printf6x.lib") && !Of::links(own, "C:\\gride\\lib\\tms6747\\printf6x.lib"), at + "the project's own copy first - " + Of::link(own));
        b.fs.remove("C:\\p\\printf6x.lib");
        // nowhere: as before, and where it was looked for said
        Plan none = b.plan(Of::pro("mine.lib"), config, "tms6747");
        check(Of::links(none, "C:\\p\\mine.lib") && problemsOf(none).find("warning: the project's library mine.lib is not in its folder (C:\\p) or in GRIDE's library folders for tms6747 "
                                                                    "(C:\\gride\\lib\\tms6747) - the link is given C:\\p\\mine.lib") != std::string::npos,
              at + "found nowhere: as before, where it was looked for said - " + problemsOf(none));
        // a folder in the name: relative to the project as before, absolute as it is, though GRIDE has the file
        Plan rel = b.plan(Of::pro("..\\\\libs\\\\printf6x.lib"), config, "tms6747");
        check(Of::links(rel, "C:\\libs\\printf6x.lib") && !Of::links(rel, "C:\\gride\\lib\\tms6747\\printf6x.lib"), at + "a relative path is the project's - " + Of::link(rel));
        Plan abs = b.plan(Of::pro("D:\\\\x\\\\printf6x.lib"), config, "tms6747");
        check(Of::links(abs, "D:\\x\\printf6x.lib") && !Of::links(abs, "C:\\gride\\lib\\tms6747\\printf6x.lib"), at + "an absolute path is as written - " + Of::link(abs));

        // Windows: GRIDE's runtime's folder, and with Microsoft's runtime the folder of that one
        const std::string win = std::string("bare library, x86_64-windows ") + config + ": ";
        Plan w = b.plan(Of::pro("shmrt.lib"), config, "x86_64-windows");
        check(w.runnable() && Of::links(w, "C:\\gride\\lib\\x86_64-windows\\shmrt.lib") && !Of::links(w, "C:\\p\\shmrt.lib"),
              win + "GRIDE's runtime's shmrt.lib - " + Of::link(w) + problemsOf(w));
        b.paths.settings = "C:\\u\\settings.json";
        b.fs.put(b.paths.settings, "{\"build\":{\"windowsRuntime\":\"msvc\"}}");
        Plan m = b.plan(Of::pro("shmrt.lib"), config, "x86_64-windows");
        check(Of::links(m, "C:\\gride\\lib\\x86_64-windows\\msvc\\shmrt.lib") && !Of::links(m, "C:\\gride\\lib\\x86_64-windows\\shmrt.lib"),
              win + "with Microsoft's runtime, its shmrt.lib - " + Of::link(m) + problemsOf(m));
        b.paths.settings.clear();
        b.fs.put("C:\\p\\shmrt.lib");
        Plan wo = b.plan(Of::pro("shmrt.lib"), config, "x86_64-windows");
        check(Of::links(wo, "C:\\p\\shmrt.lib") && !Of::links(wo, "C:\\gride\\lib\\x86_64-windows\\shmrt.lib"), win + "the project's own copy first - " + Of::link(wo));
        b.fs.remove("C:\\p\\shmrt.lib");
        Plan wn = b.plan(Of::pro("mine.lib"), config, "x86_64-windows");
        check(Of::links(wn, "C:\\p\\mine.lib") && problemsOf(wn).find("warning: the project's library mine.lib is not in its folder (C:\\p) or in GRIDE's library folders for "
                                                                "x86_64-windows (C:\\gride\\lib\\x86_64-windows) - the link is given C:\\p\\mine.lib") != std::string::npos,
              win + "found nowhere: as before, where it was looked for said - " + problemsOf(wn));
        Plan wr = b.plan(Of::pro("sub\\\\shmrt.lib"), config, "x86_64-windows");
        check(Of::links(wr, "C:\\p\\sub\\shmrt.lib"), win + "a relative path is the project's - " + Of::link(wr));
    }
}

// **A source in the project's folders that no group takes: a warning** (1.21, the user's case of 2026-12-23: b.c
// renamed b.cpp outside GRIDE under "Sources": ["*.c"], left out of the build without a word)
void testUnlisted() {
    Bench b;
    b.fs.put(b.paths.shippedToolchain, emulatedToolchain());
    b.fs.put("C:\\gride\\lib\\ert.lib"); b.fs.put("C:\\gride\\lib\\ertd.lib");
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\b.cpp"); b.fs.put("C:\\p\\p.h"); b.fs.put("C:\\p\\notes.txt"); b.fs.put("C:\\p\\kept.lib");
    b.fs.put("C:\\p\\sub\\deep.c"); b.fs.put("C:\\p\\obj\\Debug\\Box\\old.c");
    struct Of {
        static Words warnings(const Plan &p) {
            Words r;
            for (size_t i = 0; i < p.problems.size(); ++i) if (p.problems[i].severity == "warning") r.push_back(p.problems[i].text);
            return r;
        }
        static std::string about(const Plan &p) { Words w = warnings(p); Words r; for (size_t i = 0; i < w.size(); ++i) if (w[i].find("no group takes") != std::string::npos) r.push_back(w[i]); return join(r, " / "); }
    };
    // the user's case: said once, naming the file; the header, the notes, the library, a folder no entry reaches and
    // the objects' folder are not
    Plan p = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]}}");
    equal(Of::about(p), "b.cpp is in the project's folder and no group takes it, so it is not built - add it to a group (Add to Project)", "unlisted: the renamed file said");
    check(p.runnable(), "unlisted: a warning, and the build goes on: " + problemsOf(p));
    // a group takes it - one the build does not build too: nothing said
    Plan taken = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"],\"Other\":[\"b.cpp\"]},\"build\":{\"groups\":[\"Sources\"]}}");
    equal(Of::about(taken), "", "unlisted: a file a group takes is not said");
    // left out by the project or by a configuration: nothing said
    Plan ex = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"]},\"exclude\":[\"b.cpp\"]}");
    equal(Of::about(ex), "", "unlisted: an excluded file is not said");
    Plan exb = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"]},\"excludeFromBuild\":[\"b.cpp\"]}");
    equal(Of::about(exb), "", "unlisted: a file the build leaves out is not said");
    Plan exr = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"]},\"configurations\":{\"Release|Box\":{\"excludeFromBuild\":[\"b.cpp\"]}}}");
    equal(Of::about(exr), "", "unlisted: a file Release leaves out is not said in Debug either");
    // named files, no pattern: a source beside them is said
    Plan named = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"b.cpp\"]}}");
    equal(Of::about(named), "", "unlisted: every source named, nothing said");
    b.fs.put("C:\\p\\util.c");
    Plan beside = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"b.cpp\"]}}");
    equal(Of::about(beside), "util.c is in the project's folder and no group takes it, so it is not built - add it to a group (Add to Project)", "unlisted: a source beside named files");
    // Compile File says nothing of the others
    Plan one = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}", "Debug", "box", CompileFile, "C:\\p\\main.c");
    equal(Of::about(one), "", "unlisted: Compile File says nothing of them");
    b.fs.remove("C:\\p\\util.c");
    // a folder a pattern reaches: its sources by their path; more than four: the first three and a count
    b.fs.put("C:\\p\\src\\a.c"); b.fs.put("C:\\p\\src\\b.cpp"); b.fs.put("C:\\p\\src\\c.s"); b.fs.put("C:\\p\\src\\d.asm"); b.fs.put("C:\\p\\src\\e.cpp"); b.fs.put("C:\\p\\src\\f.cpp");
    Plan many = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"b.cpp\",\"src/*.c\"]}}");
    equal(Of::about(many), "src/b.cpp, src/c.s, src/d.asm and 2 more are in the project's folders and no group takes them, so they are not built - add them to a group (Add to Project)",
          "unlisted: several, the first three and a count");
    check(Of::warnings(many).size() == 1, "unlisted: said once");
    // the emulated target: a linker command file that speaks of MEMORY is a source of the link; a batch script is not
    b.fs.put("C:\\p\\board.cmd", "MEMORY { RAM : origin = 0, length = 0x1000 }\n"); b.fs.put("C:\\p\\go.cmd", "@echo off\r\nbuild\r\n");
    Plan emu = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"b.cpp\"]}}", "Debug", "emu");
    equal(Of::about(emu), "board.cmd is in the project's folder and no group takes it, so it is not built - add it to a group (Add to Project)", "unlisted: an untaken board.cmd on the emulated target");
    Plan host = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"b.cpp\"]}}", "Debug", "box");
    equal(Of::about(host), "", "unlisted: a .cmd is no source of a host link");
}

// compile 1.13 and 1.14 (the review of 2026-12-14): the settings' own names, filled in, and the one C++-project rule the
// outlooks' planners ask
void testNamesAndCppRule() {
    Bench b;
    b.paths.settings = "C:\\u\\settings.json";
    b.fs.put(b.paths.settings, "{\"paths\":{\"TI\":\"C:/ti\",\"PDK\":\"$(TI)/pdk_1\",\"HOMEDIR\":\"%GTEST%/x\",\"LOOP\":\"$(LOOP)/a\"}}");
    b.fs.vars["GTEST"] = "D:/home";
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    std::map<std::string, std::string> n = w.userNames();
    equal(n["TI"], "C:/ti", "userNames: a name as written");
    equal(n["PDK"], "C:/ti/pdk_1", "userNames: a name of another filled in");
    equal(n["HOMEDIR"], "D:/home/x", "userNames: %NAME% from the environment");
    check(n.count("LOOP") == 1, "userNames: a name of itself is left, not looped on");

    std::vector<std::string> c1; c1.push_back("main.c"); c1.push_back("a.h"); c1.push_back("start.s");
    equal(w.cppFileOf(c1), "", "cppFileOf: .c, .h and assembly are no C++ project");
    std::vector<std::string> c2; c2.push_back("main.c"); c2.push_back("x.CPP");
    equal(w.cppFileOf(c2), "x.CPP", "cppFileOf: a C++ source by toolchain.json, in any case");
    const char *headers[] = { "u.hpp", "u.hh", "u.HXX", "u.h++" };
    for (int i = 0; i < 4; ++i) {
        std::vector<std::string> c3; c3.push_back("main.c"); c3.push_back(headers[i]);
        equal(w.cppFileOf(c3), headers[i], std::string("cppFileOf: a header of C++'s own spelling - ") + headers[i]);
    }
    c2.push_back("prog.u");
    equal(w.cppFileOf(c2), "", "cppFileOf: a program compiled as one keeps its C as C beside a C++ file");
}

void testPlan() {
    Bench b;
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\util.c"); b.fs.put("C:\\p\\start.s"); b.fs.put("C:\\p\\a.h");
    Plan p = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\",\"start.s\"],\"Headers\":[\"*.h\"]},\"include\":[\"inc\"]}");
    check(p.runnable(), "plan: a plain project plans (" + problemsOf(p) + ")");
    check(p.steps.size() == 6, "plan: two compiles, three assembles, one link - " + std::to_string(p.steps.size()) + " steps");
    if (p.steps.size() == 6) {
        equal(line(p.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -g -D_DEBUG=1 -IC:\\p\\inc", "plan: the compile of main.c");
        equal(line(p.steps[2]), "as.exe C:\\p\\obj\\Debug\\Box\\main.s -o C:\\p\\obj\\Debug\\Box\\main.o", "plan: its assembly");
        equal(line(p.steps[4]), "as.exe C:\\p\\start.s -o C:\\p\\obj\\Debug\\Box\\start.o", "plan: an assembly source is assembled where it is");
        equal(line(p.steps[5]), "ld.exe C:\\p\\obj\\Debug\\Box\\main.o C:\\p\\obj\\Debug\\Box\\util.o C:\\p\\obj\\Debug\\Box\\start.o -o C:\\p\\out\\Debug\\Box\\demo.exe --debug",
              "plan: the link, objects in the files' order, the linker's Debug flag from toolchain.json");
        check(p.steps[0].wave == 0 && p.steps[2].wave == 1 && p.steps[5].wave == 2, "plan: compiles, then assembles, then the link");
        check(p.steps[0].inputs.size() == 2 && p.steps[0].inputs[1] == "C:\\p\\a.h", "plan: the project's headers are inputs of every compile");
        check(p.steps[0].why.find("by extension (.c is C") != std::string::npos, "plan: the step says why its compiler was chosen: " + p.steps[0].why);
        check(!p.steps[0].stamp.empty() && p.steps[0].stamp != p.steps[1].stamp, "plan: every step has its own stamp");
    }
    // 1.8: the folders of the project's own files are include folders of its compiles, after the ones it names, in
    // the order its files are listed - where its files are in more than one folder; and two headers of one name are said
    {
        Bench s;
        s.fs.put("C:\\p\\src\\x\\a.c"); s.fs.put("C:\\p\\src\\y\\b.c"); s.fs.put("C:\\p\\include\\c.h"); s.fs.put("C:\\p\\src\\y\\c.h");
        Plan spread = s.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"src/x/a.c\",\"src/y/b.c\"],\"Headers\":[\"include/c.h\",\"src/y/c.h\"]},\"include\":[\"inc\"]}");
        if (spread.steps.size() >= 1)
            equal(line(spread.steps[0]), "cc.exe -S C:\\p\\src\\x\\a.c -o C:\\p\\obj\\Debug\\Box\\a.s -arch box -g -D_DEBUG=1 -IC:\\p\\inc "
                  "-IC:\\p\\src\\x -IC:\\p\\src\\y -IC:\\p\\include", "plan: the folders of the project's files are searched, after the ones it names");
        else check(false, "plan: a project over three folders plans - " + problemsOf(spread));
        check(problemsOf(spread).find("two headers named c.h: src/y/c.h and include") != std::string::npos,
              "plan: two headers of one name are said: " + problemsOf(spread));
    }
    // 1.8: a source of a group the build does not compile gives no folder, and a folder holding a header named as a
    // compiler's own (string.h) is left out and said - c90 and cpp11 read their own headers after every -I
    {
        Bench s;
        s.fs.put("C:\\p\\src\\x\\a.c"); s.fs.put("C:\\p\\src\\y\\b.c"); s.fs.put("C:\\p\\libc\\string.h"); s.fs.put("C:\\p\\libc\\extra.h");
        s.fs.put("C:\\p\\tools\\gen.c");
        Plan stdh = s.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"src/x/a.c\",\"src/y/b.c\"],\"Libc\":[\"libc/*.h\"],\"Tools\":[\"tools/gen.c\"]},"
                          "\"build\":{\"target\":\"demo\",\"groups\":[\"Sources\"]}}");
        if (stdh.steps.size() >= 1)
            equal(line(stdh.steps[0]), "cc.exe -S C:\\p\\src\\x\\a.c -o C:\\p\\obj\\Debug\\Box\\a.s -arch box -g -D_DEBUG=1 -IC:\\p\\src\\x -IC:\\p\\src\\y",
                  "plan: no folder of a source not built, none holding a standard header's name");
        else check(false, "plan: a project with its own string.h plans - " + problemsOf(stdh));
        std::string notes = join(stdh.notes, " | ");
        check(notes.find("libc holds a header named as the compiler's own") != std::string::npos, "plan: the folder left out is said: " + notes);
    }
    Plan rel = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}", "Release");
    if (!rel.steps.empty()) equal(line(rel.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Release\\Box\\main.s -arch box -O2 -DNDEBUG=1", "plan: Release takes the options' Release defaults");
    check(rel.steps.size() == 3 && line(rel.steps[2]).find("--debug") == std::string::npos, "plan: no Debug link flag in Release");

    Plan own = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"options\":{\"debug\":{\"cc.opt\":\"-O1\",\"cc.g\":\"0\",\"cc.defines\":\"A;B=2\",\"cc.tell\":\"1\"}}}");
    if (!own.steps.empty()) {
        equal(line(own.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -O1 -DA -DB=2", "plan: the project's own Compiler Options");
        check(own.steps[0].environment.size() == 1 && own.steps[0].environment[0].first == "CC_TELL" && own.steps[0].environment[0].second == "1",
              "plan: an option that sets a variable sets it on its step only");
        check(own.steps[0].stamp != p.steps[0].stamp, "plan: a changed option changes the stamp");
    }
    check(p.steps[0].environment.empty(), "plan: an option that is off sets no variable");
    // 1.4: an option's value is checked. A number and true, written by hand, are read; a choice the option does not list
    // is said and its default built - "-O3" went to the compiler, which refused every file.
    Plan hand = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"options\":{\"debug\":{\"cc.opt\":\"-O3\",\"cc.g\":0,\"cc.tell\":true}}}");
    if (!hand.steps.empty()) {
        equal(line(hand.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -D_DEBUG=1",
              "plan: a tick written as the number 0 is off, and an unlisted choice is not passed on");
        check(problemsOf(hand).find("warning: the project's option cc.opt is \"-O3\", which is not one of -O0, -O1, -O2") != std::string::npos,
              "plan: the unlisted choice is said: " + problemsOf(hand));
        check(hand.steps[0].environment.size() == 1, "plan: a tick written true is on");
        check(hand.runnable(), "plan: and the project still builds");
    } else check(false, "plan: a hand-written option value plans - " + problemsOf(hand));

    Plan cfg = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|Box\":{\"outDir\":\"bin\",\"objDir\":\"tmp/o\","
                      "\"includeDirs\":[\"$(ProjectDir)hdr\"],\"defines\":[\"MINE\"],\"libs\":[\"m\"],\"libDirs\":[\"L\"],\"compileFlags\":\"-x \\\"a b\\\"\",\"outputName\":\"prog\"}}}");
    if (cfg.steps.size() == 3) {
        equal(line(cfg.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\tmp\\o\\main.s -arch box -g -D_DEBUG=1 -IC:\\p\\hdr -DMINE -x a b", "plan: a stored configuration");
        equal(line(cfg.steps[2]), "ld.exe C:\\p\\tmp\\o\\main.o -o C:\\p\\bin\\prog.exe -LC:\\p\\L -l m --debug", "plan: its folders, name and libraries in the link");
    } else check(false, "plan: a stored configuration plans - " + problemsOf(cfg));

    // Grey's form of the configurations: a list, an entry by its name
    std::string greys = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"buildConfigurations\":["
                        "{\"name\":\"Debug\",\"defines\":[\"MINE\"],\"flags\":\"-w\",\"linkFlags\":\"--map\",\"outputDir\":\"build\\\\$(Target)\\\\$(Config)\"},"
                        "{\"name\":\"Release-small\",\"defines\":[],\"flags\":\"\",\"outputDir\":\"dist\\\\$(Config)\"}]}";
    Plan grey = b.plan(greys);
    if (grey.steps.size() == 3) {
        equal(line(grey.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -g -D_DEBUG=1 -DMINE -w",
              "plan: Grey's configuration list - its defines and flags; the folder Grey gave every project is not the project's choice");
        equal(line(grey.steps[2]), "ld.exe C:\\p\\obj\\Debug\\Box\\main.o -o C:\\p\\out\\Debug\\Box\\demo.exe --map --debug", "plan: and its link flags");
    } else check(false, "plan: Grey's configuration list plans - " + problemsOf(grey));
    Plan small = b.plan(greys, "Release-small");
    if (small.steps.size() == 3) {
        equal(line(small.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\dist\\Release-small\\obj\\main.s -arch box -O2 -DNDEBUG=1",
              "plan: a configuration by its own name is a Release by its kind, in the folder it names, objects in obj under it");
        check(small.program == "C:\\p\\dist\\Release-small\\demo.exe", "plan: and its program there: " + small.program);
    } else check(false, "plan: a named configuration plans - " + problemsOf(small));
    // 1.15: both forms of one configuration in one .pro (the audit's I1). Grey's entry is the base and Black's is laid
    // over it field by field - a field of Black's counts where it is there and not empty, and its folders count where
    // they are not the rule's; what each form gave is said
    {
        const std::string grey1 = "\"buildConfigurations\":[{\"name\":\"Debug\",\"defines\":[\"GREY_DEF\"],\"flags\":\"-DGREYFLAG\",\"linkFlags\":\"\","
                                  "\"outputDir\":\"greyout\\\\$(Config)\",\"asmFlags\":\"\"}]";
        Plan both = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"outDir\":\"bin\","
                           "\"objDir\":\"obj/Debug/Box\",\"defines\":[],\"includeDirs\":[],\"libDirs\":[],\"libs\":[],\"optimise\":\"O0\"}}}");
        if (both.steps.size() == 3) {
            equal(line(both.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\greyout\\Debug\\obj\\main.s -arch box -g -D_DEBUG=1 -DGREY_DEF -DGREYFLAG",
                  "forms: Grey's defines and flags stand where Black's entry has none, and Grey's object folder where Black's is the rule's");
            equal(both.program, "C:\\p\\bin\\demo.exe", "forms: Black's own output folder is laid over Grey's");
        } else check(false, "forms: a .pro with both forms plans - " + problemsOf(both));
        const std::string notes = join(both.notes, " | ");
        check(notes.find("demo.pro stores Debug in both forms - from Black's \"configurations\" Debug|Box: outDir; from Grey's "
                         "\"buildConfigurations\" Debug: defines, flags, outputDir (objects)") != std::string::npos, "forms: what each form gave is said: " + notes);
        check(notes.find("demo.pro's \"optimise\": \"O0\" of Debug|Box is not read - use Compiler Options") != std::string::npos,
              "forms: the entry's \"optimise\" is said: " + notes);

        // the entry Black's Properties dialog wrote unasked (Setup 1.10.36 and before): no choice of the project's, and Grey's values are planned
        Plan unasked = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"outDir\":\"out/Debug/Box\","
                              "\"objDir\":\"obj/Debug/Box\",\"defines\":[],\"includeDirs\":[],\"libDirs\":[],\"libs\":[],\"optimise\":\"O0\"}}}");
        if (unasked.steps.size() == 3) {
            equal(line(unasked.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\greyout\\Debug\\obj\\main.s -arch box -g -D_DEBUG=1 -DGREY_DEF -DGREYFLAG",
                  "forms: a Black entry of its defaults alone hides nothing of Grey's");
            equal(unasked.program, "C:\\p\\greyout\\Debug\\demo.exe", "forms: and Grey's output folder stands");
        } else check(false, "forms: a .pro with Black's unasked entry plans - " + problemsOf(unasked));
        check(unasked.notes.empty() || join(unasked.notes, " | ").find("both forms") == std::string::npos, "forms: nothing to say of an entry not read");
        // the same entry with one choice in it is read
        Plan edited = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"outDir\":\"out/Debug/Box\","
                             "\"objDir\":\"obj/Debug/Box\",\"defines\":[\"BLACK\"],\"includeDirs\":[],\"libDirs\":[],\"libs\":[]}}}");
        if (edited.steps.size() == 3)
            equal(line(edited.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\greyout\\Debug\\obj\\main.s -arch box -g -D_DEBUG=1 -DBLACK -DGREYFLAG",
                  "forms: Black's defines replace Grey's; Grey's flags and folder stand");
        else check(false, "forms: an edited Black entry plans - " + problemsOf(edited));
        check(join(edited.notes, " | ").find("from Black's \"configurations\" Debug|Box: defines; from Grey's \"buildConfigurations\" Debug: flags, outputDir") != std::string::npos,
              "forms: a field Black's replaced is Black's: " + join(edited.notes, " | "));

        // Grey's own default output folder is the rule's: its objects in obj\<Config>\<TargetFolder>, as Grey keeps them
        Plan greyRule = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"buildConfigurations\":[{\"name\":\"Debug\",\"defines\":[],"
                               "\"outputDir\":\"out\\\\$(Config)\\\\$(TargetFolder)\"}]}");
        check(greyRule.objectFolder == "C:\\p\\obj\\Debug\\Box" && greyRule.program == "C:\\p\\out\\Debug\\Box\\demo.exe",
              "forms: Grey's default output folder is the rule's: " + greyRule.objectFolder + " " + greyRule.program);
    }
    // 1.15: Black's "optimise" was saved and never read (the audit's I3); one still in a .pro is said, and changes nothing
    {
        Plan o3 = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|Box\":{\"optimise\":\"O3\"}}}");
        if (!o3.steps.empty()) equal(line(o3.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -g -D_DEBUG=1", "optimise: no flag of it");
        check(join(o3.notes, " | ").find("demo.pro's \"optimise\": \"O3\" of Debug|Box is not read - use Compiler Options") != std::string::npos,
              "optimise: said: " + join(o3.notes, " | "));
    }
    // 1.15: the assembler's flags of the configuration, Grey's Assembler flags (the audit's I4), reach its command; Black's
    // entry may hold them too
    {
        Plan asmGrey = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"start.s\"]},\"buildConfigurations\":[{\"name\":\"Debug\",\"asmFlags\":\"/GREYASM\"}]}");
        if (!asmGrey.steps.empty()) equal(line(asmGrey.steps[0]), "as.exe C:\\p\\start.s -o C:\\p\\obj\\Debug\\Box\\start.o /GREYASM", "asmFlags: Grey's on the assembler's line");
        else check(false, "asmFlags: Grey's plans - " + problemsOf(asmGrey));
        Plan asmBlack = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"buildConfigurations\":[{\"name\":\"Debug\",\"asmFlags\":\"/GREYASM\"}],"
                               "\"configurations\":{\"Debug|Box\":{\"asmFlags\":\"-k \\\"x y\\\"\"}}}");
        if (asmBlack.steps.size() == 3) equal(line(asmBlack.steps[1]), "as.exe C:\\p\\obj\\Debug\\Box\\main.s -o C:\\p\\obj\\Debug\\Box\\main.o -k x y",
                                              "asmFlags: Black's over Grey's, on the compiler's assembly too");
        else check(false, "asmFlags: Black's plans - " + problemsOf(asmBlack));
    }
    // 1.15, the approval review's corrections. A folder with a slash at its end is the same folder, and a list of
    // blank entries says nothing: neither makes a choice of an entry Black wrote unasked, nor hides Grey's
    {
        const std::string grey1 = "\"buildConfigurations\":[{\"name\":\"Debug\",\"defines\":[\"GREY_DEF\"],\"flags\":\"-DGREYFLAG\",\"outputDir\":\"greyout\\\\$(Config)\"}]";
        Plan slash = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"outDir\":\"OUT\\\\debug\\\\box\\\\\","
                            "\"objDir\":\"obj/Debug/Box/\",\"defines\":[\" \"],\"includeDirs\":[\"\"],\"libDirs\":[],\"libs\":[\"  \"],\"optimise\":\"O0\"}}}");
        check(slash.program == "C:\\p\\greyout\\Debug\\demo.exe" && join(slash.notes, " | ").find("both forms") == std::string::npos,
              "forms: the rule's folders with a slash at the end and lists of blanks are Black's defaults still: " + slash.program + " " + join(slash.notes, " | "));
        Plan blanks = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"defines\":[\" \"],\"includeDirs\":[\"\"],\"outputName\":\"named\"}}}");
        if (blanks.steps.size() == 3)
            equal(line(blanks.steps[0]), "cc.exe -S C:\\p\\main.c -o C:\\p\\greyout\\Debug\\obj\\main.s -arch box -g -D_DEBUG=1 -DGREY_DEF -DGREYFLAG",
                  "forms: a list of blank entries replaces none of Grey's and adds no folder");
        else check(false, "forms: an entry with blank lists plans - " + problemsOf(blanks));
        Plan greySlash = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"buildConfigurations\":[{\"name\":\"Debug\",\"outputDir\":\"out/$(Config)/$(TargetFolder)/\"}]}");
        check(greySlash.objectFolder == "C:\\p\\obj\\Debug\\Box", "forms: Grey's default output folder with a slash at its end is the rule's: " + greySlash.objectFolder);
        // Black's object folder alone over Grey's output folder: Grey's then gives the program's
        Plan objOnly = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}," + grey1 + ",\"configurations\":{\"Debug|Box\":{\"objDir\":\"myobj\"}}}");
        check(objOnly.program == "C:\\p\\greyout\\Debug\\demo.exe" && objOnly.objectFolder == "C:\\p\\myobj" &&
              join(objOnly.notes, " | ").find("Debug|Box: objDir; from Grey's \"buildConfigurations\" Debug: defines, flags, outputDir (program)") != std::string::npos,
              "forms: Black's object folder alone, and the note says which of the two Grey's folder gave: " + join(objOnly.notes, " | "));
    }
    // The C6747's half of the unasked rule, Release as well as Debug, a key by the arch, a named configuration - asked
    // of Project::configuration itself, the test toolchain having no C6747. "c6747.cmd" is Black's default only where
    // the project has no such file: Black's own template writes one, and 1.14 linked it
    {
        Fake pf;
        TargetDef c6;
        c6.arch = "tms6747"; c6.ideTarget = "TMS320C6747"; c6.folder = "C6747";
        const std::string unasked = "\"outDir\":\"out/$C/C6747\",\"objDir\":\"obj/$C/C6747\",\"defines\":[],\"includeDirs\":[],\"libDirs\":[],\"libs\":[\"rts6x.lib\"],"
                                    "\"optimise\":\"$O\",\"linkerCmd\":\"c6747.cmd\"";
        const std::string dbgE = replaceAll(replaceAll(unasked, "$C", "Debug"), "$O", "O0"), relE = replaceAll(replaceAll(unasked, "$C", "Release"), "$O", "O2");
        Project pu = projectOf(pf, "{\"name\":\"t\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|TMS320C6747\":{" + dbgE + "},\"release|tms6747\":{" + relE + "}}}");
        Configuration d = pu.configuration("Debug", c6), r = pu.configuration("Release", c6);
        check(!d.stored && d.linkerCmd.empty() && d.libs.empty() && d.optimise.empty(), "unasked: the C6747's Debug entry as 1.10.36 wrote it is not read");
        check(!r.stored && r.linkerCmd.empty() && r.libs.empty(), "unasked: nor its Release entry with O2, keyed by the arch in small letters");
        Configuration withCmd = pu.configuration("Debug", c6, true);
        check(withCmd.stored && withCmd.linkerCmd == "c6747.cmd" && withCmd.blackEntry == "Debug|TMS320C6747",
              "unasked: with a c6747.cmd in the project's folder the entry is read and names it: " + withCmd.linkerCmd);
        // an entry with a choice in it keeps the choice; the c6747.cmd beside it is the project's only where it is there
        Project e = projectOf(pf, "{\"name\":\"t\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|TMS320C6747\":{\"libs\":[\"rts6x.lib\",\"my.lib\"],\"linkerCmd\":\"c6747.cmd\"}}}");
        Configuration ed = e.configuration("Debug", c6), edOwn = e.configuration("Debug", c6, true);
        check(ed.stored && ed.libs.size() == 2 && ed.linkerCmd.empty(), "unasked: an edited C6747 entry is read, without the c6747.cmd the project has not");
        check(edOwn.linkerCmd == "c6747.cmd", "unasked: and with it where the project has the file");
        Project o = projectOf(pf, "{\"name\":\"t\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|TMS320C6747\":{\"linkerCmd\":\"board.cmd\"}}}");
        check(o.configuration("Debug", c6).linkerCmd == "board.cmd", "unasked: another command file is the project's whether or not it is there");
        TargetDef win;
        win.arch = "x86_64-windows"; win.ideTarget = "Windows"; win.folder = "Win";
        Project n = projectOf(pf, "{\"name\":\"t\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{"
                                  "\"Release-small|Windows\":{\"outDir\":\"out/Release-small/Win\",\"objDir\":\"obj/Release-small/Win\",\"defines\":[],\"libs\":[],\"optimise\":\"O2\"},"
                                  "\"Debug|x86_64-windows\":{\"linkerCmd\":\"c6747.cmd\",\"libs\":[\"rts6x.lib\"]}}}");
        check(!n.configuration("Release-small", win).stored, "unasked: a named configuration's entry of its defaults is not read");
        Configuration w = n.configuration("Debug", win);
        check(w.stored && w.linkerCmd == "c6747.cmd" && w.libs.size() == 1, "unasked: on another target c6747.cmd and rts6x.lib are choices: " + w.linkerCmd);
    }
    // $(Optimise) in a template of the user's: filled with nothing as 1.14 filled it, and said - not an error that stops
    // every build of that machine
    {
        Bench o;
        o.fs.put(o.paths.shippedToolchain, replaceAll(toolchainForTests, "-o \\\"$(AsmFile)\\\" $(ArchFlag)", "-o \\\"$(AsmFile)\\\" $(Optimise) $(ArchFlag)"));
        o.fs.put("C:\\p\\main.c");
        Plan opt = o.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}");
        check(opt.runnable() && !opt.steps.empty() && line(opt.steps[0]) == "cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -g -D_DEBUG=1",
              "optimise: a template naming $(Optimise) plans as before - " + problemsOf(opt) + (opt.steps.empty() ? std::string() : " " + line(opt.steps[0])));
        check(join(opt.notes, " | ").find("toolchain.json: $(Optimise) in cc's compileToAssembly is no longer filled - use Compiler Options") != std::string::npos,
              "optimise: and the template's $(Optimise) is said: " + join(opt.notes, " | "));
    }
    Plan named2 = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}", "Release-small");
    check(named2.program == "C:\\p\\out\\Release-small\\Box\\demo.exe", "plan: a configuration the project does not store goes by the rule, under its name: " + named2.program);

    b.fs.put("C:\\p\\src\\a\\util.c"); b.fs.put("C:\\p\\src\\b\\util.c");
    Plan two = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"src/a/util.c\",\"src/b/util.c\",\"main.c\"]}}");
    check(two.steps.size() == 7 && line(two.steps[0]).find("src_a_util.s") != std::string::npos && line(two.steps[1]).find("src_b_util.s") != std::string::npos &&
          line(two.steps[2]).find("\\main.s") != std::string::npos, "plan: two sources of one name get objects named from their paths");

    b.fs.put("C:\\p\\x.cpp");
    // 1.21: the C compiler named in a project with a C++ file is not refused - the C++ file goes to its own compiler, and
    // a note says so; here the C++ compiler cannot be told a .c is C++, so main.c stays the C compiler's
    Plan named = b.plan("{\"name\":\"demo\",\"toolchain\":\"cc\",\"groups\":{\"Sources\":[\"main.c\",\"x.cpp\"]}}");
    check(named.runnable() && named.steps.size() >= 2 && named.steps[0].tool == "cc" && named.steps[1].tool == "cxx" &&
          join(named.notes, " | ").find("cc is selected (the project names cc), but x.cpp is C++, so its C++ files are compiled by cxx") != std::string::npos,
          "plan: the C compiler named in a project with a C++ file gives that file to the C++ compiler, and says so: " + problemsOf(named) + " " + join(named.notes, " | "));
    Plan other1 = b.plan("{\"name\":\"demo\",\"toolchain\":\"uc\",\"groups\":{\"Sources\":[\"main.c\"]}}");
    check(!other1.runnable() && problemsOf(other1).find("uc does not compile C: main.c (the project names uc)") != std::string::npos, "plan: a named compiler of another language alone is refused, as before: " + problemsOf(other1));
    Plan group = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"],\"Cxx\":{\"files\":[\"x.cpp\"],\"toolchain\":\"cxx\"}}}");
    check(group.runnable() && group.steps.size() == 5 && group.steps[1].tool == "cxx" && join(group.notes, " | ").find("the group") == std::string::npos,
          "plan: a group naming the compiler its files get anyway says nothing (1.24): " + join(group.notes, " | "));
    if (group.steps.size() == 5) equal(line(group.steps[1]), "cxx.exe -S C:\\p\\x.cpp -o C:\\p\\obj\\Debug\\Box\\x.s -g", "plan: a compiler with no options takes its configFlags");

    Plan gone = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"lost.c\"]}}");
    check(!gone.runnable() && problemsOf(gone).find("lost.c") != std::string::npos, "plan: a named source that is gone is an error");
    Plan none = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.zzz\"]}}");
    check(!none.runnable() && problemsOf(none).find("no source files") != std::string::npos, "plan: a build with no source is an error");
    Plan other = b.plan("{\"name\":\"demo\",\"arch\":\"far\",\"groups\":{\"Sources\":[\"main.c\"]}}");
    check(other.steps.empty() && other.runnable() && problemsOf(other).find("builds for far only") != std::string::npos, "plan: a project that names its arch builds for no other: " + problemsOf(other));
    Plan cross = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}", "Debug", "far");
    check(cross.steps.size() == 1 && cross.steps[0].kind == "compile" && cross.program.empty(), "plan: another machine's target is compiled to assembly and no further");
    check(cross.steps.size() == 1 && line(cross.steps[0]).find(" -g") == std::string::npos, "plan: no -g where the target carries no line table");
    Plan build = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"],\"Extra\":[\"util.c\"]},\"build\":{\"target\":\"tool\",\"groups\":[\"Sources\"]}}");
    check(build.steps.size() == 3 && build.program == "C:\\p\\out\\Debug\\Box\\tool.exe", "plan: only the build's groups are built, and the program takes the build's name");
    Plan excl = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"]},\"excludeFromBuild\":[\"util.c\"]}");
    check(excl.steps.size() == 3, "plan: a file excluded from the build is not compiled");

    // a language compiled as one run: every file in one compile, named after the program; its library first in the link
    b.fs.put("C:\\p\\primes.u"); b.fs.put("C:\\p\\numbers.u");
    Plan unit = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"primes.u\",\"numbers.u\"]},\"build\":{\"target\":\"primes\"}}");
    check(unit.runnable() && unit.steps.size() == 3, "plan: a program compiled as one run plans - " + problemsOf(unit));
    if (unit.steps.size() == 3) {
        equal(line(unit.steps[0]), "uc.exe -S C:\\p\\primes.u C:\\p\\numbers.u -o C:\\p\\obj\\Debug\\Box\\primes.s", "plan: every file of it in one compile, in the order written");
        equal(line(unit.steps[2]), "ld.exe C:\\p\\obj\\Debug\\Box\\primes.o -o C:\\p\\out\\Debug\\Box\\primes.exe -l C:\\gride\\lib\\urtd.lib --debug",
              "plan: the library toolchain.json gives that language, the Debug one, in the link");
    }
    Plan unitByPattern = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"primes.u\",\"*.u\"]},\"build\":{\"target\":\"primes\"}}");
    if (!unitByPattern.steps.empty())
        equal(line(unitByPattern.steps[0]), "uc.exe -S C:\\p\\primes.u C:\\p\\numbers.u -o C:\\p\\obj\\Debug\\Box\\primes.s", "plan: the same from a name and a pattern");

    Plan clean = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}", "Debug", "box", Clean);
    check(clean.steps.empty() && clean.cleans.size() == 2, "plan: Clean names the two folders and runs nothing");
    Plan bad = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"configurations\":{\"Debug|Box\":{\"outDir\":\".\"}}}", "Debug", "box", Clean);
    check(!bad.runnable(), "plan: Clean refuses a folder that is the project's own");
    Plan onefile = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"util.c\"]}}", "Debug", "box", CompileFile, "C:\\p\\util.c");
    check(onefile.steps.size() == 2 && line(onefile.steps[0]).find("util.c") != std::string::npos, "plan: Compile File compiles and assembles the one file");

    std::string many = "{\"name\":\"demo\",\"groups\":{\"Sources\":[";
    for (int i = 0; i < 900; ++i) {
        std::string name = "a_rather_long_source_file_name_number_" + std::to_string(i) + ".c";
        b.fs.put("C:\\p\\" + name);
        many += (i ? ",\"" : "\"") + name + "\"";
    }
    Plan big = b.plan(many + "]}}");
    check(big.runnable() && !big.steps.empty() && big.steps.back().argv.size() == 1 && startsWith(big.steps.back().argv[0], "@C:\\p\\obj\\Debug\\Box\\"),
          "plan: a link line Windows would refuse goes into a file of arguments");
    check(big.files.size() == 1, "plan: and the file is among the plan's files to write");

    b.fs.files.erase(Fake::key("C:\\gride\\as.exe"));
    Plan lost = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}");
    check(!lost.runnable() && problemsOf(lost).find("as not found (looked in beside GRIDE.exe") != std::string::npos, "plan: a tool that is nowhere is an error naming the places: " + problemsOf(lost));
}

// G3 of the user trial of Setup 1.10.5: a key nothing reads is said, and a library target is refused by name
// 1.18: a tool's contract - what its compile writes, and the versions of it toolchain.json takes
void testToolContract() {
    const std::string project = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.cpp\"]}}", cxx = "\"cxx\":{\"role\":\"cppCompiler\",";
    {
        // the audit's trial of cppparse: the compiler names its own object, and the plan gave that to the assembler
        Bench b;
        b.fs.put("C:\\p\\x.cpp");
        check(b.plan(project).steps.size() == 3, "writes: a compiler that says nothing and names no $(ObjFile) is assembled, as before");
        b.fs.put(b.paths.shippedToolchain, replaceAll(toolchainForTests, cxx, cxx + "\"writes\":\"object\","));
        Plan p = b.plan(project);
        check(p.runnable() && p.steps.size() == 2 && p.steps[1].kind == "link" && p.steps[0].outputs.size() == 1 && endsWith(p.steps[0].outputs[0], "x.o"),
              "writes: \"object\" goes straight to the link - " + problemsOf(p));
        b.fs.put(b.paths.shippedToolchain, replaceAll(toolchainForTests, cxx, cxx + "\"writes\":\"listing\","));
        check(problemsOf(b.plan(project)).find("writes \"listing\"") != std::string::npos, "writes: a word that is neither is an error");
        b.fs.put(b.paths.shippedToolchain, replaceAll(toolchainForTests, cxx, cxx + "\"contract\":2,"));
        Plan other = b.plan(project);
        check(!other.runnable() && problemsOf(other).find("cxx keeps contract 2") != std::string::npos, "contract: another number is refused: " + problemsOf(other));
    }
    Bench b;
    b.fs.put("C:\\p\\x.cpp"); b.fs.put("C:\\p\\y.cpp");
    const std::string two = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.cpp\",\"y.cpp\"]}}";
    b.plan(two);
    check(b.fs.askedFor == 0, "version: a tool that names no version is not asked");
    b.fs.put(b.paths.shippedToolchain, replaceAll(toolchainForTests, cxx, cxx + "\"version\":{\"args\":\"--version\",\"min\":\"1.9\",\"tested\":\"2.3\"},"));
    struct { const char *line, *said; } cases[] = {
        { "cxx 2.5 - a compiler", "cxx is 2.5, newer than 2.3" }, { "cxx 1.8 - a compiler", "cxx is 1.8, older than 1.9" },
        { "cxx 1.10 - a compiler", "" }, { "cxx 2.3 - a compiler", "" }, { "no number here", "" }, { "", "" } };
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        b.fs.answers[Fake::key("C:\\gride\\cxx.exe")] = cases[i].line;
        b.fs.askedFor = 0;
        Plan p = b.plan(two);
        std::string notes = join(p.notes, " | ");
        check(p.runnable() && b.fs.askedFor == 1 && (*cases[i].said ? notes.find(cases[i].said) != std::string::npos : notes.find("toolchain.json)") == std::string::npos),
              std::string("version: \"") + cases[i].line + "\", asked once for two files - " + notes);
    }
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    b.fs.answers[Fake::key("C:\\gride\\cxx.exe")] = "cxx 2.5 - a compiler";
    std::string said;
    check(w.toolVersion("C:\\gride\\cxx.exe", said) == "2.5" && said.find("newer than 2.3") != std::string::npos, "toolVersion: the number, and that it is outside: " + said);
    check(w.toolVersion("C:\\gride\\as.exe", said).empty() && said.empty(), "toolVersion: nothing where none is asked");
}

// 1.19: the parts held to each other by their versions - the "interfaces", what each part needs and has. Here a
// toolchain.json says them itself, as the shipped file did until 1.20 and a user's own still may; the rules in their
// own file, compatibility.json, are testBuiltIn's
void testInterfaces() {
    const std::string two = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.cpp\",\"y.cpp\"]}}";
    std::string json = toolchainForTests;
    json = "{\"interfaces\":{\"asm\":{\"what\":\"the assembly cxx writes and as reads\",\"levels\":{\"2\":\"wide moves\"}},\"rt\":{\"what\":\"what a program asks of urt\"}}," + json.substr(1);
    json = replaceAll(json, "\"cxx\":{", "\"cxx\":{\"version\":{\"args\":\"--version\"},\"interfaces\":{\"needs\":{\"asm\":{\"1.0\":1,\"2.0\":2},\"rt\":{\"1.0\":1,\"2.4\":3}}},");
    json = replaceAll(json, "\"as\":{", "\"as\":{\"version\":{\"args\":\"--version\"},\"interfaces\":{\"has\":{\"asm\":{\"1.0\":1,\"1.5\":2}}},");
    json = replaceAll(json, "\"urt\":{", "\"urt\":{\"version\":{\"name\":\"urt\",\"file\":\"urt.lib\"},\"interfaces\":{\"has\":{\"rt\":{\"1.0\":1,\"1.2\":2}}},");
    Bench b;
    b.fs.put("C:\\p\\x.cpp"); b.fs.put("C:\\p\\y.cpp");
    b.fs.put(b.paths.shippedToolchain, json);
    // the library's line among its bytes, and not a longer name's
    b.fs.put("C:\\gride\\lib\\urt.lib", std::string("\x01\x02" "burt 9.9 - another\0", 20) + "xx" + std::string("\0urt 1.2 - a runtime\0", 21));
    struct { const char *cxx, *as, *said; } cases[] = {
        { "cxx 2.3 - a compiler", "as 1.5 - an assembler", "" },
        { "cxx 2.3 - a compiler", "as 1.4 - an assembler", "cxx 2.3 and as 1.4 do not go together: cxx 2.3 needs level 2 of the assembly cxx writes and as reads (wide moves), and as 1.4 has level 1 - as 1.5 or later has it" },
        { "cxx 1.9 - a compiler", "as 1.4 - an assembler", "" },
        { "cxx 2.5 - a compiler", "as 1.10 - an assembler", "cxx 2.5 and urt 1.2 do not go together: cxx 2.5 needs level 3 of what a program asks of urt, and urt 1.2 has level 2 - no urt this GRIDE knows has it" },
        { "no number here", "as 1.0 - an assembler", "" }, { "cxx 2.3 - a compiler", "", "" } };
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        b.fs.answers[Fake::key("C:\\gride\\cxx.exe")] = cases[i].cxx;
        b.fs.answers[Fake::key("C:\\gride\\as.exe")] = cases[i].as;
        Plan p = b.plan(two);
        std::string notes = join(p.notes, " | ");
        check(p.runnable() && (*cases[i].said ? notes.find(cases[i].said) != std::string::npos : notes.find("do not go together") == std::string::npos),
              std::string("interfaces: \"") + cases[i].cxx + "\" with \"" + cases[i].as + "\" - " + notes);
        if (*cases[i].said) check(notes.find("do not go together") == notes.rfind("do not go together"), "interfaces: a pair is said once for two files - " + notes);
    }
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    b.fs.answers[Fake::key("C:\\gride\\cxx.exe")] = "cxx 2.3 - a compiler";
    b.fs.answers[Fake::key("C:\\gride\\as.exe")] = "as 1.4 - an assembler";
    std::string said;
    check(w.toolVersion("C:\\gride\\as.exe", said) == "1.4" && said.find("cxx 2.3 and as 1.4 do not go together") == 0, "toolVersion: the assembler's row names the pair: " + said);
    check(w.toolVersion("C:\\gride\\cxx.exe", said) == "2.3" && said.find("cxx 2.3 and as 1.4 do not go together") == 0, "toolVersion: and the compiler's: " + said);
    check(w.toolVersion("C:\\gride\\ld.exe", said).empty() && said.empty(), "toolVersion: a tool that names no interface is not held to any");
    std::vector<std::string> table, apart = w.compatibility("", table);
    std::string rows = join(table, " | ");
    check(apart.size() == 1 && rows.find("asm - the assembly cxx writes and as reads |   needs level 2   cxx 2.3 |   has level 1     as 1.4") != std::string::npos &&
          rows.find("rt - what a program asks of urt |   needs level 1   cxx 2.3 |   has level 2     urt 1.2") != std::string::npos, "compatibility: the table and the one pair - " + rows);
    b.fs.answers[Fake::key("C:\\gride\\as.exe")] = "as 1.5 - an assembler";
    check(w.compatibility("C:\\gride", table).empty() && table.size() == 6, "compatibility: none when every level is had");
    // what is wrong with the table is said
    b.fs.put(b.paths.shippedToolchain, replaceAll(replaceAll(json, "\"needs\":{\"asm\":", "\"needs\":{\"asn\":"), "\"1.5\":2", "\"x\":0"));
    std::string wrong = problemsOf(b.plan(two));
    check(wrong.find("names the interface \"asn\", which \"interfaces\" does not have") != std::string::npos &&
          wrong.find("interface \"asm\": \"x\" - a version (1.16) and a level from 1 up are wanted") != std::string::npos, "interfaces: an unknown one and a bad level are said - " + wrong);
}

std::string problemsOf(const Workspace &w) {
    std::vector<Problem> all = w.problems();
    Words r;
    for (size_t i = 0; i < all.size(); ++i) r.push_back(all[i].severity + ": " + all[i].text);
    return join(r, " / ");
}

// 1.20: where the JSON reader says a file is wrong - a line and a column, as an editor counts them
void testJsonPlaces() {
    struct { const char *text, *said; } cases[] = {
        { "{\n  \"a\": 1\n  \"b\": 2\n}", "expected a comma or a closing brace at line 2, column 9" },      // where the comma belongs
        { "{\r\n  \"a\": [1, 2\r\n  \"b\": 2\r\n}", "expected a comma or a closing bracket at line 2, column 13" },
        { "{\n\t\"a\" 1\n}", "expected a colon at line 2, column 6" },
        { "{\n  \"a\": 1,\n}", "expected a string at line 3, column 1" },
        { "{\n  \"a\": tru\n}", "expected a value at line 2, column 8" },
        { "{\n  \"\xC3\xA9\xC3\xA9\": \"x\\q\"\n}", "unknown escape in a string at line 2, column 11" },   // two bytes a letter: one column
        { "{\n  \"a\": \"never\n}\n", "a string was never closed: it begins at line 2, column 8" },
        { "{\n  \"a\": 1", "expected a comma or a closing brace at line 2, column 9" },
        // a closing quote lost: what is wrong is found on the next line, and the string that ran on is named
        { "{\n  \"a\": { \"1.31: 2 },\n  \"b\": 3\n}", "expected a colon at line 3, column 4 - the string that begins at line 2, column 10 runs over the end of its line: "
                                                   "its closing quote may be missing" },
        { "{\n  \"a\": \"two\nlines\",\n  \"b\": 3,\n  \"c\" 4\n}", "expected a colon at line 5, column 7" },      // read as it always was, and not blamed later
        { "{}\n\n  x", "there is more text after the end of the value at line 3, column 3" },
        { "", "the file ended too early at line 1, column 1" },
        { "{\n  // a note\n  \"a\": 1\n}", "" } };
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        std::string error;
        Json::parse(cases[i].text, error);
        equal(error, cases[i].said, "json: the place of what is wrong, case " + std::to_string(i));
    }
}

// 1.20: toolchain.json and compatibility.json as the block carries them, which stand for a file that is not there or
// does not read; the compatibility rules a file of their own; and what could not be checked said as that
void testBuiltIn() {
    // (equal): two strings and a literal would be std::equal's by the arguments' namespace
    const std::string project = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.cpp\"]}}";
    const std::string number = GRIDE_COMPILE_NUMBER;
    // the copies are in this program, and they read: a build with a file that does not would carry one that does not
    std::string error;
    Words wrong, unruly;
    const Json tc = Json::parse(builtIn("toolchain.json"), error);
    check(error.empty() && tc.get("tools").size() > 10, "built in: toolchain.json is in the program and reads - " + error);
    const Json rules = Json::parse(builtIn("compatibility.json"), error);
    check(error.empty() && rules.get("interfaces").size() == 11, "built in: compatibility.json is in the program and reads - " + error);
    check(builtIn("nothing.json").empty(), "built in: a name the program does not hold is nothing");
    check(builtInDefinitions("toolchain.json") == builtIn("toolchain.json") && builtInDefinitions("compatibility.json").find("\"interfaces\"") != std::string::npos,
          "built in: a caller with its own reader is given the same bytes");
    check(!tc.has("interfaces") && !tc.get("tools").get("c90").has("interfaces") && !tc.get("libraries").get("rts6x").has("interfaces"),
          "the rules are out of toolchain.json");
    const Definitions real = readDefinitions(withCompatibility(tc, rules), wrong, &unruly);
    check(wrong.empty() && unruly.empty(), "built in: nothing is wrong with the two - " + words(wrong) + words(unruly));
    // every part the rules name is a part of toolchain.json, and the levels are those compile 1.19 read from it
    size_t named = 0;
    for (size_t i = 0; i < rules.get("tools").size(); ++i) named += real.tool(rules.get("tools").keyAt(i)) ? 1 : 0;
    for (size_t i = 0; i < rules.get("libraries").size(); ++i) named += real.library(rules.get("libraries").keyAt(i)) ? 1 : 0;
    check(named == rules.get("tools").size() + rules.get("libraries").size() && named == 16, "the rules name parts toolchain.json has");
    const ToolDef *c90 = real.tool("c90"), *cpp11 = real.tool("cpp11"), *masm = real.tool("masm"), *lnk = real.tool("lnk6x");
    // 1.28: c90 has one, the switches compile.dll gives it - -Zp from 1.40 on
    check(c90 && c90->has.size() == 1 && c90->has[0].id == "compile-switches" && c90->has[0].at("1.39") == 1 && c90->has[0].at("1.40") == 2,
          "the rules: c90 takes compile 1.28's -Zp from 1.40 on");
    check(c90 && c90->needs.size() == 3 && c90->needs[1].id == "win-asm" && c90->needs[1].at("1.30") == 1 && c90->needs[1].at("1.32") == 2,
          "the rules: c90 needs level 2 of win-asm from 1.31 on");
    check(cpp11 && cpp11->needs.size() == 5 && cpp11->needs[0].at("2.12") == 4 && cpp11->needs[4].at("2.7") == 1 && cpp11->needs[4].at("2.8") == 2, "the rules: cpp11's levels");
    check(masm && masm->has.size() == 1 && masm->has[0].at("1.1") == 1 && masm->has[0].at("1.2") == 2 && masm->needs.size() == 1, "the rules: masm has level 2 of win-asm from 1.2 on");
    check(lnk && lnk->needs.size() == 2 && lnk->needs[1].id == "c6x-runtime" && lnk->needs[1].at("1.16") == 4 && lnk->has.size() == 1, "the rules: lnk6x's levels");
    check(real.library("rts6x")->has.size() == 1 && real.library("rts6x")->has[0].at("1.13") == 4 && real.library("grt")->has[0].at("1.3") == 2, "the rules: the two libraries' levels");
    // shalimar's bridges to C and C++ are checked by cpp11, and one before 2.14 lets unsafe calls through
    const ToolDef *shalimar = real.tool("shalimar");
    check(shalimar && shalimar->needs.size() == 4 && shalimar->needs[2].id == "shalimar-bridge" && shalimar->needs[2].at("1.4") == 0 && shalimar->needs[2].at("2.0") == 1 &&
          cpp11 && cpp11->has.size() == 2 && cpp11->has[0].at("2.13") == 0 && cpp11->has[0].at("2.14") == 1, "the rules: shalimar 2.0 needs the cpp11 of 2.14 for its bridges");
    check(cpp11 && cpp11->has.size() == 2 && cpp11->has[1].id == "compile-switches" && cpp11->has[1].at("2.17") == 1 && cpp11->has[1].at("2.18") == 2,
          "the rules: cpp11 takes compile 1.28's -Zp from 2.18 on");

    {
        // a comma lost from toolchain.json: the built-in copy, a warning with the line and the column, and a plan
        Bench b;
        b.fs.put(b.paths.shippedToolchain, "{\r\n  \"format\": 1\r\n  \"languages\": {}\r\n}\r\n");
        b.fs.put("C:\\gride\\compatibility.json", builtIn("compatibility.json"));
        Workspace w = Workspace::load(b.paths, b.fs, b.fs);
        std::vector<Problem> said = w.problems();
        check(said.size() == 1 && said[0].severity == "warning" && said[0].file == "C:\\gride\\toolchain.json", "damaged toolchain.json: one warning, of the file - " + problemsOf(w));
        (equal)(said.empty() ? std::string() : said[0].text,
              "toolchain.json is not read - C:\\gride\\toolchain.json: expected a comma or a closing brace at line 2, column 14 - the built-in definitions of compile " + number + " are in use",
              "damaged toolchain.json: the file, what is wrong, its line and column, and what stands for it");
        (equal)(w.describe(), "compile " + number + ", toolchain.json as built in; from C:\\gride", "damaged toolchain.json: the log's tools line says which is read");
        std::vector<std::string> tabs;
        std::map<std::string, std::string> aliases;
        check(w.compilerOptions(tabs, aliases).size() > 10 && w.cppFileOf(Words(1, "a.cxx")) == "a.cxx", "damaged toolchain.json: the definitions are the block's own");
        // a build goes on: GRIDE's own tools planned from the built-in definitions, the warning in the plan
        const char *tools[] = { "c90.exe", "masm.exe", "link.exe", "lib\\x86_64-windows\\grtstart.lib", "lib\\x86_64-windows\\grtcompat.lib", "lib\\x86_64-windows\\grtcxx.lib",
                                "lib\\x86_64-windows\\grtc.lib", "lib\\x86_64-windows\\grtwin.lib", "lib\\x86_64-windows\\kernel32.lib" };
        for (size_t i = 0; i < sizeof tools / sizeof *tools; ++i) b.fs.put(std::string("C:\\gride\\") + tools[i]);
        b.fs.answers[Fake::key("C:\\gride\\c90.exe")] = "c90 1.32 - ISO C 90 compiler";
        b.fs.answers[Fake::key("C:\\gride\\masm.exe")] = "masm 1.2 - an assembler";
        b.fs.put("C:\\p\\x.c");
        Plan p = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"x.c\"]}}", "Release", "x86_64-windows");
        check(p.runnable() && p.steps.size() == 3 && p.steps[0].tool == "c90" && p.steps[2].kind == "link" &&
              problemsOf(p).find("warning: toolchain.json is not read - ") == 0, "damaged toolchain.json: the build is planned, with the warning - " + problemsOf(p));
        std::vector<std::string> table, unchecked;
        check(w.compatibility("C:\\gride", table, unchecked).empty() && unchecked.size() == 1 && unchecked[0] == said[0].text && table.size() > 3,
              "damaged toolchain.json: the parts are held to the block's rules, and the folder's own are said not to be checked - " + words(unchecked));

        // none at all
        b.fs.remove(b.paths.shippedToolchain);
        Workspace none = Workspace::load(b.paths, b.fs, b.fs);
        (equal)(problemsOf(none), "warning: toolchain.json is not read - there is no C:\\gride\\toolchain.json - the built-in definitions of compile " + number + " are in use",
              "no toolchain.json: the same, said as that");
        // and the user's own file is still laid over the block's copy
        b.paths.userToolchain = "C:\\user\\toolchain.json";
        b.fs.put(b.paths.userToolchain, "{\"languages\":{\"C++\":{\"extensions\":[\".cpp\",\".cc\",\".cxx\",\".c++\",\".mine\"]}}}");
        Workspace mine = Workspace::load(b.paths, b.fs, b.fs);
        check(mine.cppFileOf(Words(1, "a.mine")) == "a.mine" && mine.describe().find("toolchain.json as built in, with the user's changes;") != std::string::npos,
              "no toolchain.json: the user's file over the built-in copy - " + mine.describe());
    }
    {
        // compatibility.json damaged, and not there: a warning, the block's copy, and the build as ever
        Bench b;
        b.fs.put("C:\\p\\x.cpp");
        b.fs.put("C:\\gride\\compatibility.json", "{\n  \"interfaces\": {\n    \"asm\": { \"what\": \"x\" }\n    \"rt\": {}\n  }\n}\n");
        Plan p = b.plan(project);
        (equal)(problemsOf(p), "warning: compatibility.json is not read - C:\\gride\\compatibility.json: expected a comma or a closing brace at line 3, column 27 - "
                             "the built-in compatibility rules of compile " + number + " are in use", "damaged compatibility.json: a warning with the place");
        check(p.runnable() && p.steps.size() == 3, "damaged compatibility.json: the build is planned");
        Workspace w = Workspace::load(b.paths, b.fs, b.fs);
        (equal)(w.describe(), "compile " + number + ", toolchain.json as shipped; from C:\\gride", "damaged compatibility.json: toolchain.json is the folder's own");
        std::vector<std::string> table, unchecked;
        w.compatibility("", table, unchecked);
        check(unchecked.size() == 2 && unchecked[0].find("compatibility.json is not read - ") == 0 && unchecked[1].find("none of the 6 tools in C:\\gride said a version") == 0,
              "damaged compatibility.json: not checked, and why - " + words(unchecked));
        b.fs.remove("C:\\gride\\compatibility.json");
        Plan q = b.plan(project);
        (equal)(problemsOf(q), "warning: compatibility.json is not read - there is no C:\\gride\\compatibility.json - the built-in compatibility rules of compile " + number + " are in use",
              "no compatibility.json: a warning");
        check(q.runnable() && q.steps.size() == 3, "no compatibility.json: the build is planned");
    }

    // the rules in their own file, laid over a toolchain.json that says nothing of them: the verdicts of 1.19
    Bench b;
    b.fs.put("C:\\p\\x.cpp");
    std::string json = toolchainForTests;
    json = replaceAll(json, "\"cxx\":{", "\"cxx\":{\"version\":{\"args\":\"--version\"},");
    json = replaceAll(json, "\"as\":{", "\"as\":{\"version\":{\"args\":\"--version\"},");
    json = replaceAll(json, "\"urt\":{", "\"urt\":{\"version\":{\"name\":\"urt\",\"file\":\"urt.lib\"},");
    b.fs.put(b.paths.shippedToolchain, json);
    const std::string ruled =
        "{\"what\":[\"how to read it\"],\"format\":1,"
        "\"interfaces\":{\"asm\":{\"what\":\"the assembly cxx writes and as reads\",\"levels\":{\"2\":\"wide moves\"}},\"rt\":{\"what\":\"what a program asks of urt\"}},"
        "\"tools\":{\"cxx\":{\"needs\":{\"asm\":{\"1.0\":1,\"2.0\":2},\"rt\":{\"1.0\":1,\"2.4\":3}}},\"as\":{\"has\":{\"asm\":{\"1.0\":1,\"1.5\":2}}},"
        "\"nobody\":{\"has\":{\"asm\":{\"1.0\":1}}}},"
        "\"libraries\":{\"urt\":{\"has\":{\"rt\":{\"1.0\":1,\"1.2\":2}}}}}";
    b.fs.put("C:\\gride\\compatibility.json", ruled);
    b.fs.put("C:\\gride\\lib\\urt.lib", std::string("\0urt 1.2 - a runtime\0", 21));
    b.fs.answers[Fake::key("C:\\gride\\cxx.exe")] = "cxx 2.3 - a compiler";
    b.fs.answers[Fake::key("C:\\gride\\as.exe")] = "as 1.4 - an assembler";
    Plan apartPlan = b.plan(project);
    const std::string pair = "cxx 2.3 and as 1.4 do not go together: cxx 2.3 needs level 2 of the assembly cxx writes and as reads (wide moves), and as 1.4 has level 1 - "
                             "as 1.5 or later has it (compatibility.json)";
    check(apartPlan.runnable() && problemsOf(apartPlan).empty() && join(apartPlan.notes, " | ").find(pair) != std::string::npos,
          "the rules' own file: a build says the pair, and goes on - " + join(apartPlan.notes, " | ") + problemsOf(apartPlan));
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    std::vector<std::string> table, unchecked, apart = w.compatibility("C:\\gride", table, unchecked);
    check(apart.size() == 1 && apart[0] == pair && unchecked.empty() && table.size() == 6, "the rules' own file: the pair, checked - " + words(apart) + words(unchecked));
    b.fs.answers[Fake::key("C:\\gride\\as.exe")] = "as 1.5 - an assembler";
    check(w.compatibility("C:\\gride", table, unchecked).empty() && unchecked.empty() && table.size() == 6, "the rules' own file: none when every level is had, and checked");
    // a folder with no tool, and tools that say nothing: not "compatible"
    check(w.compatibility("C:\\empty", table, unchecked).empty() && unchecked.size() == 1 && unchecked[0] == "there is no tool in C:\\empty - nothing was held to anything",
          "an empty folder is not checked - " + words(unchecked));
    b.fs.answers.clear();
    check(w.compatibility("C:\\gride", table, unchecked).empty() && unchecked.size() == 1 &&
          unchecked[0] == "none of the 6 tools in C:\\gride said a version to hold it by - nothing was held to anything", "tools that say no version are not checked - " + words(unchecked));
    b.fs.put("C:\\one\\ld.exe");
    check(w.compatibility("C:\\one", table, unchecked).empty() && unchecked.size() == 1 && unchecked[0] == "the one tool in C:\\one said no version to hold it by - nothing was held to anything",
          "one tool that says no version is not checked - " + words(unchecked));
    // a rule that is wrong is said and stops nothing; a toolchain.json's own "interfaces" are read under the file's
    b.fs.put("C:\\gride\\compatibility.json", replaceAll(ruled, "\"needs\":{\"asm\":", "\"needs\":{\"asn\":"));
    Plan unruly2 = b.plan(project);
    check(unruly2.runnable() && problemsOf(unruly2) == "warning: compatibility.json: tool \"cxx\" names the interface \"asn\", which \"interfaces\" does not have",
          "a rule that is wrong is a warning - " + problemsOf(unruly2));
    b.fs.put(b.paths.shippedToolchain, replaceAll(json, "\"ld\":{", "\"ld\":{\"version\":{\"args\":\"--version\"},\"interfaces\":{\"needs\":{\"rt\":{\"1.0\":3}}},"));
    b.fs.put("C:\\gride\\compatibility.json", ruled);
    b.fs.answers[Fake::key("C:\\gride\\ld.exe")] = "ld 1.0 - a linker";
    Workspace both = Workspace::load(b.paths, b.fs, b.fs);
    apart = both.compatibility("C:\\gride", table, unchecked);
    check(apart.size() == 1 && apart[0].find("ld 1.0 and urt 1.2 do not go together") == 0 && unchecked.empty(), "a toolchain.json's own rule for its tool is read too - " + words(apart));
}

// the Compiler Options' neutral names (1.18): a file with the former ones - a project, the user's toolchain.json - plans the
// same, and an assembler takes the options its entry lists
void testOptionNames() {
    Bench b;
    b.fs.put("C:\\p\\main.c");
    std::string neutral = replaceAll(replaceAll(toolchainForTests, "\"cc.", "\"c."), "\"compilerOptions\":{", "\"compilerOptions\":{\"tabs\":[\"C\"],\"aliases\":{\"cc.opt\":\"c.opt\",\"cc.g\":\"c.g\",\"cc.defines\":\"c.defines\",\"cc.squeeze\":\"asm.squeeze\"},");
    neutral = replaceAll(replaceAll(neutral, "\"c.exe\"", "\"cc.exe\""), "\"options\":{\"c.opt\"", "\"options\":{\"asm.squeeze\":{\"tab\":\"C\",\"label\":\"Squeeze\",\"control\":\"check\",\"default\":\"1\",\"flagOff\":\"--loose\"},\"c.opt\"");
    neutral = replaceAll(neutral, "\"as\":{\"role\":\"assembler\",", "\"as\":{\"role\":\"assembler\",\"options\":[\"asm.squeeze\"],");
    b.fs.put(b.paths.shippedToolchain, neutral);
    const std::string head = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"options\":{\"debug\":";
    Plan now = b.plan(head + "{\"c.opt\":\"-O1\",\"c.g\":\"0\",\"c.defines\":\"A=1\",\"asm.squeeze\":\"0\"}}}");
    Plan was = b.plan(head + "{\"cc.opt\":\"-O1\",\"cc.g\":\"0\",\"cc.defines\":\"A=1\",\"cc.squeeze\":\"0\"}}}");
    check(now.runnable() && now.steps.size() == 3 && was.steps.size() == 3, "option names: both plan - " + problemsOf(now) + problemsOf(was));
    for (size_t i = 0; i < now.steps.size() && i < was.steps.size(); ++i) equal(line(was.steps[i]), line(now.steps[i]), std::string("option names: a former name plans the same"));
    check(line(now.steps[0]).find("-O1 -DA=1") != std::string::npos && line(now.steps[1]).find("as.exe --loose") == 0, "option names: they reach the compiler and the assembler - " + line(now.steps[0]) + " / " + line(now.steps[1]));
    check(line(b.plan(head + "{}}}").steps[1]).find("--loose") == std::string::npos, "option names: the assembler's default writes nothing");
    check(line(b.plan(head + "{\"cc.opt\":\"-O2\",\"c.opt\":\"-O1\"}}}").steps[0]).find("-O1") != std::string::npos, "option names: the name now wins where a project has both");
    b.paths.userToolchain = "C:\\user\\toolchain.json";
    b.fs.put(b.paths.userToolchain, "{\"compilerOptions\":{\"options\":{\"cc.opt\":{\"default\":{\"Debug\":\"-O2\"}}}},\"tools\":{\"cc\":{\"options\":[\"cc.opt\",\"cc.g\"]}}}");
    const std::string mine = line(b.plan(head + "{}}}").steps[0]);
    check(mine.find("-O2 -g") != std::string::npos && mine.find("-D_DEBUG") == std::string::npos, "option names: the user's toolchain.json with the former ones - " + mine);
    std::vector<std::string> tabs;
    std::map<std::string, std::string> names;
    const std::vector<CompilerOption> rows = Workspace::load(b.paths, b.fs, b.fs).compilerOptions(tabs, names);
    check(rows.size() == 5 && rows[0].id == "asm.squeeze" && rows[0].label == "Squeeze" && rows[1].choices.size() == 3 && rows[1].debugDefault == "-O2" &&
              rows[1].releaseDefault == "-O2" && tabs.size() == 1 && names["cc.g"] == "c.g", "compilerOptions: the table a dialog draws");
}

void testProjectKeys() {
    Bench b;
    b.fs.put("C:\\p\\main.c");
    Plan odd = b.plan("{\"name\":\"demo\",\"open\":\"main.c\",\"linkOptions\":\"/STACK:8000000\",\"groups\":{\"Sources\":[\"main.c\"]},"
                      "\"build\":{\"target\":\"demo\",\"flags\":\"-O3\"}}");
    const std::string said = problemsOf(odd);
    check(odd.runnable(), "plan: an unknown key does not stop the build");
    check(said.find("\"linkOptions\" is not a key GRIDE reads") != std::string::npos &&
          said.find("\"build.flags\" is not a key GRIDE reads") != std::string::npos, "plan: unknown keys are warned of: " + said);
    check(said.find("\"open\"") == std::string::npos, "plan: an outlook's own key is known");
    Plan lib = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"build\":{\"target\":\"maths.lib\"}}");
    check(!lib.runnable() && problemsOf(lib).find("names a library, and a project builds a program") != std::string::npos,
          "plan: a library target is refused by name: " + problemsOf(lib));
    // 1.10: a library project on a target with an archiver packs its objects - where its target says, or <name>.lib
    b.fs.put("C:\\p\\a.c"); b.fs.put("C:\\p\\b.c");
    Plan packed = b.plan("{\"name\":\"demo\",\"template\":\"Library\",\"groups\":{\"Sources\":[\"a.c\",\"b.c\"]},\"build\":{\"target\":\"..\\\\lib\\\\maths.lib\"}}");
    check(packed.runnable() && !packed.steps.empty() && packed.steps.back().kind == "archive", "plan: a library project ends in an archive step: " + problemsOf(packed));
    if (!packed.steps.empty())
        equal(line(packed.steps.back()), "ar.exe -r C:\\lib\\maths.lib C:\\p\\obj\\Debug\\Box\\a.o C:\\p\\obj\\Debug\\Box\\b.o", "plan: the archive is written where the target says, from every object");
    equal(packed.program, "C:\\lib\\maths.lib", "plan: the library is what the build writes");
    Plan named = b.plan("{\"name\":\"demo\",\"template\":\"Library\",\"groups\":{\"Sources\":[\"a.c\"]}}");
    equal(named.program, "C:\\p\\out\\Debug\\Box\\demo.lib", "plan: a library project with no library named writes <name>.lib among the outputs");

    // 1.16, the audit's I5: the keys the outlooks write - Grey's activeConfiguration, the project's indent and tabs
    Plan written = b.plan("{\"name\":\"demo\",\"activeConfiguration\":\"Release\",\"indent\":2,\"tabs\":false,\"groups\":{\"Sources\":[\"main.c\"]}}");
    check(written.runnable() && problemsOf(written).find("is not a key GRIDE reads") == std::string::npos,
          "plan: activeConfiguration, indent and tabs are known keys: " + problemsOf(written));
}

// **1.22: the four keys of the workspace design** - "kind", "references", "exports", "prebuilt" - read, known, and
// $(TargetFolder) a name a project's lists may use
void testReferencesRead() {
    Fake fs;
    Project p = projectOf(fs, "{\"name\":\"app\",\"kind\":\"Program\",\"template\":\"Static Library\",\"references\":[\"../filters/filters.pro\","
                              "{\"project\":\"../tools/gen.pro\",\"link\":false},{\"project\":\"$(WorkspaceDir)/report/report.pro\"},{\"link\":false}],"
                              "\"exports\":{\"include\":[\"inc\",\"api\"]},"
                              "\"prebuilt\":[{\"name\":\"scale\",\"include\":[\"../prebuilt/scale/include\"],\"libraries\":{"
                              "\"x86_64-windows\":{\"Debug\":[\"w/scaled.lib\"],\"Release\":[\"w/scale.lib\"]},\"tms6747\":[\"c/scale.lib\",\"c/more.lib\"],"
                              "\"Win\":\"one.lib\",\"C6747\":{\"Release\":[\"r.lib\"]}}},{\"libraries\":{\"tms6747\":[\"$(TI_PDK)/lib/csl.lib\"]}}]}");
    equal(p.kind, "program", "references read: \"kind\" wins over the template, in any case");
    check(!p.library() && p.kindWritten.empty(), "references read: a program, nothing to say of its kind");
    check(p.references.size() == 3, "references read: three entries; one with no project is none");
    if (p.references.size() == 3) {
        check(p.references[0].written == "../filters/filters.pro" && p.references[0].link, "references read: a bare string is a linked reference");
        check(p.references[1].written == "../tools/gen.pro" && !p.references[1].link, "references read: \"link\": false");
        check(p.references[2].written == "$(WorkspaceDir)/report/report.pro" && p.references[2].link, "references read: an object's link is true unless said");
    }
    check(p.exportsSaid && words(p.exports) == "inc|api", "references read: exports' include folders");
    check(p.prebuilt.size() == 2, "references read: two prebuilt entries");
    if (p.prebuilt.size() == 2) {
        const PrebuiltLibrary &s = p.prebuilt[0];
        check(s.name == "scale" && words(s.include) == "../prebuilt/scale/include", "prebuilt read: name and header folders");
        const PrebuiltFiles *w = s.forTarget("x86_64-windows", "Windows", "Win");
        check(w && words(w->debug) == "w/scaled.lib" && words(w->release) == "w/scale.lib", "prebuilt read: by target, then by configuration");
        const PrebuiltFiles *c = s.forTarget("tms6747", "TMS320C6747", "C6747");
        check(c && words(c->debug) == "c/scale.lib|c/more.lib" && words(c->release) == words(c->debug), "prebuilt read: a list is the same files for both, in order");
        Project q = projectOf(fs, "{\"name\":\"q\",\"prebuilt\":[{\"name\":\"a\",\"libraries\":{\"Win\":\"one.lib\",\"C6747\":{\"Release\":[\"r.lib\"]}}}]}");
        const PrebuiltFiles *byFolder = q.prebuilt.empty() ? 0 : q.prebuilt[0].forTarget("x86_64-windows", "Windows", "Win");
        check(byFolder && words(byFolder->debug) == "one.lib" && words(byFolder->release) == "one.lib", "prebuilt read: the target's folder name as the key, one string");
        const PrebuiltFiles *one = q.prebuilt.empty() ? 0 : q.prebuilt[0].forTarget("tms6747", "TMS320C6747", "C6747");
        check(one && words(one->debug) == "r.lib" && words(one->release) == "r.lib", "prebuilt read: one configuration of the two serves both");
        check(!s.forTarget("x86_64-linux", "Linux", "Linux"), "prebuilt read: no entry for a target");
        equal(p.prebuilt[1].name, "csl", "prebuilt read: an entry with no name is called by its first file");
    }
    Project lib = projectOf(fs, "{\"name\":\"fir\",\"template\":\"Static Library\"}");
    check(lib.library() && !lib.exportsSaid && lib.references.empty() && lib.prebuilt.empty(), "references read: no kind - a library by its template, as before");
    Project none = projectOf(fs, "{\"name\":\"fir\",\"exports\":{\"include\":[]}}");
    check(!none.library() && none.exportsSaid && none.exports.empty(), "references read: an empty exports list is said, and gives nothing");
    Project odd = projectOf(fs, "{\"name\":\"fir\",\"kind\":\"dll\",\"template\":\"Static Library\"}");
    check(odd.library() && odd.kindWritten == "dll", "references read: a kind that is neither - by its template, and kept to be said");

    Bench b;
    b.fs.put("C:\\p\\main.c");
    b.fs.put("C:\\p\\lib\\Box\\x.lib");
    Plan known = b.plan("{\"name\":\"demo\",\"kind\":\"program\",\"references\":[],\"exports\":{\"include\":[]},\"prebuilt\":[],"
                        "\"groups\":{\"Sources\":[\"main.c\"]},\"libraries\":[\"lib/$(TargetFolder)/x.lib\"]}");
    check(known.runnable() && problemsOf(known).find("is not a key GRIDE reads") == std::string::npos, "references read: none of the four warns as unknown: " + problemsOf(known));
    bool filled = false;
    for (size_t i = 0; i < known.steps.size(); ++i) if (known.steps[i].kind == "link") filled = join(known.steps[i].argv, " ").find("C:\\p\\lib\\Box\\x.lib") != std::string::npos;
    check(filled, "references read: $(TargetFolder) is the target's folder name");
    Plan wrong = b.plan("{\"name\":\"demo\",\"kind\":\"dll\",\"groups\":{\"Sources\":[\"main.c\"]}}");
    check(wrong.runnable() && problemsOf(wrong).find("demo.pro's \"kind\": \"dll\" is neither \"program\" nor \"library\" - it is built as a program") != std::string::npos,
          "references read: a kind that is neither is said: " + problemsOf(wrong));
}

// the shipped toolchain.json and compatibility.json, as the block carries them, and GRIDE's tools and libraries of both
// targets beside the program: the tests of 1.22 plan with the real definitions
void realTools(Bench &b) {
    b.fs.put(b.paths.shippedToolchain, builtIn("toolchain.json"));
    b.fs.put("C:\\gride\\compatibility.json", builtIn("compatibility.json"));
    const char *files[] = { "c90.exe", "cpp11.exe", "asm6x.exe", "lnk6x.exe", "ar6x.exe", "masm.exe", "link.exe",
                            "lib\\tms6747\\rts6x.lib", "lib\\tms6747\\rts6xd.lib",
                            "lib\\x86_64-windows\\grtstart.lib", "lib\\x86_64-windows\\grtcompat.lib", "lib\\x86_64-windows\\grtcxx.lib", "lib\\x86_64-windows\\grtc.lib",
                            "lib\\x86_64-windows\\grtwin.lib", "lib\\x86_64-windows\\grtstartd.lib", "lib\\x86_64-windows\\grtcompatd.lib", "lib\\x86_64-windows\\grtcxxd.lib",
                            "lib\\x86_64-windows\\grtcd.lib", "lib\\x86_64-windows\\grtwind.lib", "lib\\x86_64-windows\\kernel32.lib" };
    for (size_t i = 0; i < sizeof files / sizeof *files; ++i) b.fs.put(std::string("C:\\gride\\") + files[i]);
}

const Step *stepOf(const Plan &p, const std::string &kind) {
    for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == kind) return &p.steps[i];
    return 0;
}

// **1.22: a library project on Windows writes its library** - by GRIDE's link /LIB, toolchain.json's "archiver" of
// x86_64-windows; it kept its objects. A long line goes into the tool's response file, as the link's does.
void testLibraryWindows() {
    Bench b;
    realTools(b);
    b.fs.put("C:\\p\\a.c"); b.fs.put("C:\\p\\b.c");
    const char *configs[] = { "Debug", "Release" };
    for (int c = 0; c < 2; ++c) {
        const std::string config = configs[c], at = "library, x86_64-windows " + config + ": ";
        Plan p = b.plan("{\"name\":\"maths\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"a.c\",\"b.c\"]}}", config, "x86_64-windows");
        const Step *a = stepOf(p, "archive");
        check(p.runnable() && a && &p.steps.back() == a && a->tool == "link" && !stepOf(p, "link"), at + "ends in an archive step by link: " + problemsOf(p));
        if (a) {
            equal(line(*a), "link.exe /LIB /nologo /out:C:\\p\\out\\" + config + "\\Win\\maths.lib C:\\p\\obj\\" + config + "\\Win\\a.obj C:\\p\\obj\\" + config + "\\Win\\b.obj",
                  at + "/LIB and /out:, every object");
            check(a->inputs.size() == 2 && a->outputs.size() == 1 && a->outputs[0] == p.program && a->wave == 2, at + "its objects in, the library out, after the assembly");
        }
        equal(p.program, "C:\\p\\out\\" + config + "\\Win\\maths.lib", at + "out\\<Config>\\Win\\<name>.lib");
        check(join(p.notes, " | ").find("a library project: its objects are packed into out\\" + config + "\\Win\\maths.lib") != std::string::npos, at + "said: " + join(p.notes, " | "));
    }
    // a library by its template, as before; its target naming the file
    Plan t = b.plan("{\"name\":\"maths\",\"template\":\"Static Library\",\"groups\":{\"Sources\":[\"a.c\"]},\"build\":{\"target\":\"../lib/$(TargetFolder)/m.lib\"}}", "Debug", "x86_64-windows");
    equal(t.program, "C:\\lib\\Win\\m.lib", "library, x86_64-windows: \"target\" names the file, $(TargetFolder) filled");
    // a program project's library target is refused, and told how
    Plan r = b.plan("{\"name\":\"maths\",\"groups\":{\"Sources\":[\"a.c\"]},\"build\":{\"target\":\"x.lib\"}}", "Debug", "x86_64-windows");
    check(!r.runnable() && problemsOf(r).find("\"target\": \"x.lib\" names a library, and a project builds a program - make it a library project (\"kind\": \"library\")") != std::string::npos,
          "library, x86_64-windows: \"target\": \"x.lib\" in a program is refused: " + problemsOf(r));
    // four hundred objects with long names: a line past Windows' cap goes into the response file
    std::string many;
    for (int i = 0; i < 400; ++i) {
        char name[96];
        std::snprintf(name, sizeof name, "a_source_file_with_a_rather_long_name_to_fill_the_line_%03d.c", i);
        b.fs.put(std::string("C:\\p\\many\\") + name);
    }
    Plan big = b.plan("{\"name\":\"big\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"many/*.c\"]}}", "Release", "x86_64-windows");
    const Step *ba = stepOf(big, "archive");
    check(big.runnable() && ba && line(*ba) == "link.exe @C:\\p\\obj\\Release\\Win\\big.archive.rsp", "library, x86_64-windows: a long line goes into a response file: " + (ba ? line(*ba) : problemsOf(big)));
    bool written = false;
    for (size_t i = 0; i < big.files.size(); ++i)
        if (big.files[i].first == "C:\\p\\obj\\Release\\Win\\big.archive.rsp") written = startsWith(big.files[i].second, "/LIB\r\n/nologo\r\n/out:C:\\p\\out\\Release\\Win\\big.lib\r\n");
    check(written, "library, x86_64-windows: the response file starts with /LIB, which link takes first");
    check(ba && ba->inputs.size() == 400, "library, x86_64-windows: and every object is still among the step's inputs");
}

// **1.22: the C6747's library as compile 1.10 made it** - ar6x -r, unchanged by Windows' archiver
void testLibraryC6747() {
    Bench b;
    realTools(b);
    b.fs.put("C:\\p\\a.c"); b.fs.put("C:\\p\\b.c");
    const char *configs[] = { "Debug", "Release" };
    for (int c = 0; c < 2; ++c) {
        const std::string config = configs[c], at = "library, tms6747 " + config + ": ";
        Plan p = b.plan("{\"name\":\"maths\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"a.c\",\"b.c\"]}}", config, "tms6747");
        const Step *a = stepOf(p, "archive");
        check(p.runnable() && a && a->tool == "ar6x" && !stepOf(p, "link"), at + "an archive step by ar6x: " + problemsOf(p));
        if (a) equal(line(*a), "ar6x.exe -r C:\\p\\out\\" + config + "\\C6747\\maths.lib C:\\p\\obj\\" + config + "\\C6747\\a.obj C:\\p\\obj\\" + config + "\\C6747\\b.obj",
                     at + "-r, the library, every object");
        equal(p.program, "C:\\p\\out\\" + config + "\\C6747\\maths.lib", at + "out\\<Config>\\C6747\\<name>.lib");
    }
    Plan t = b.plan("{\"name\":\"maths\",\"template\":\"Library\",\"groups\":{\"Sources\":[\"a.c\"]},\"build\":{\"target\":\"..\\\\lib\\\\maths.a\"}}", "Debug", "tms6747");
    equal(t.program, "C:\\lib\\maths.a", "library, tms6747: a .a the target names, as 1.10");
    Plan r = b.plan("{\"name\":\"maths\",\"groups\":{\"Sources\":[\"a.c\"]},\"build\":{\"target\":\"x.lib\"}}", "Debug", "tms6747");
    check(!r.runnable() && problemsOf(r).find("make it a library project (\"kind\": \"library\")") != std::string::npos, "library, tms6747: a program's library target refused: " + problemsOf(r));
}

// **The design's example, the user's shape** (1.22): app -> filters, report; filters -> fir, iir, window; report ->
// window too in testGraphShape. Every library C, the program C++; written into the bench's machine at C:\ws.
void signalWorkspace(Bench &b) {
    b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"kind\":\"program\",\"groups\":{\"Sources\":[\"*.cpp\"]},"
                                     "\"references\":[{\"project\":\"../filters/filters.pro\"},\"../report/report.pro\"]}");
    b.fs.put("C:\\ws\\app\\main.cpp");
    b.fs.put("C:\\ws\\filters\\filters.pro", "{\"name\":\"filters\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"src/*.c\"],\"Headers\":[\"inc/*.h\"]},"
                                             "\"exports\":{\"include\":[\"inc\"]},\"references\":[\"fir/fir.pro\",\"iir/iir.pro\",\"window/window.pro\"]}");
    b.fs.put("C:\\ws\\filters\\src\\filters.c"); b.fs.put("C:\\ws\\filters\\inc\\filters.h");
    const char *leaves[] = { "fir", "iir", "window" };
    for (int i = 0; i < 3; ++i) {
        const std::string n = leaves[i], dir = "C:\\ws\\filters\\" + n + "\\";
        b.fs.put(dir + n + ".pro", "{\"name\":\"" + n + "\",\"template\":\"Static Library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]}}");
        b.fs.put(dir + n + ".c"); b.fs.put(dir + n + ".h");
    }
    b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]}}");
    b.fs.put("C:\\ws\\report\\report.c"); b.fs.put("C:\\ws\\report\\report.h");
}

Request requestFor(const std::string &project, const std::string &config = "Debug", const std::string &target = "x86_64-windows") {
    Request r;
    r.project = project;
    r.configuration = config;
    r.target = target;
    return r;
}

struct GraphOf {
    static std::string names(const Graph &g) { Words r; for (size_t i = 0; i < g.order.size(); ++i) r.push_back(g.order[i].name); return join(r, " "); }
    static std::string levels(const Graph &g) {
        Words r;
        for (size_t i = 0; i < g.order.size(); ++i) { char n[16]; std::snprintf(n, sizeof n, "%d", g.order[i].level); r.push_back(n); }
        return join(r, " ");
    }
    static std::string problems(const Graph &g) {
        Words r;
        for (size_t i = 0; i < g.problems.size(); ++i) r.push_back(g.problems[i].severity + ": " + g.problems[i].text);
        return join(r, " / ");
    }
    static size_t errors(const Graph &g) { size_t n = 0; for (size_t i = 0; i < g.problems.size(); ++i) if (g.problems[i].severity == "error") ++n; return n; }
    static const GraphProject *named(const Graph &g, const std::string &name) {
        for (size_t i = 0; i < g.order.size(); ++i) if (g.order[i].name == name) return &g.order[i];
        return 0;
    }
};

// the shape: dependencies first, the references of each in the order written; levels; a project reached twice is once
void testGraphShape() {
    Bench b;
    realTools(b);
    signalWorkspace(b);
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    Graph g = w.graph(requestFor("C:\\ws\\app\\app.pro"));
    check(g.usable(), "graph: the example reads: " + GraphOf::problems(g));
    equal(GraphOf::names(g), "fir iir window filters report app", "graph: dependencies first, in the order written, window once");
    equal(GraphOf::levels(g), "0 0 0 1 0 2", "graph: the levels");
    // report uses window too: window is reached twice and there once, and report is one level up
    b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"../filters/window/window.pro\"]}");
    Graph twice = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\app.pro"));
    check(twice.usable() && GraphOf::names(twice) == "fir iir window filters report app" && GraphOf::levels(twice) == "0 0 0 1 1 2",
          "graph: a project reached twice is there once: " + GraphOf::names(twice) + " / " + GraphOf::levels(twice));
    signalWorkspace(b);
    const GraphProject *app = GraphOf::named(g, "app"), *fir = GraphOf::named(g, "fir"), *filters = GraphOf::named(g, "filters");
    check(app && app->kind == "program" && app->output == "C:\\ws\\app\\out\\Debug\\Win\\app.exe" && app->builds, "graph: the program and what it writes");
    check(fir && fir->kind == "library" && fir->output == "C:\\ws\\filters\\fir\\out\\Debug\\Win\\fir.lib", "graph: a library by its template, its library on Windows: " + (fir ? fir->output : std::string()));
    check(app && app->references.size() == 2 && app->references[0].project == "C:\\ws\\filters\\filters.pro" && app->references[0].link &&
          app->references[1].project == "C:\\ws\\report\\report.pro", "graph: a reference's path is taken from its .pro's folder");
    check(filters && filters->references.size() == 3 && filters->references[2].project == "C:\\ws\\filters\\window\\window.pro", "graph: a path below the .pro's folder");
    // the workspace's projects as roots, in its list's order: the same order
    Words all;
    all.push_back("C:\\ws\\app\\app.pro"); all.push_back("C:\\ws\\filters\\filters.pro"); all.push_back("C:\\ws\\filters\\fir\\fir.pro");
    all.push_back("C:\\ws\\filters\\iir\\iir.pro"); all.push_back("C:\\ws\\filters\\window\\window.pro"); all.push_back("C:\\ws\\report\\report.pro");
    Graph whole = w.graph(all, requestFor(std::string()));
    equal(GraphOf::names(whole), "fir iir window filters report app", "graph: a workspace's six projects, the same order");
    // another root first: its graph first
    Words two;
    two.push_back("C:\\ws\\report\\report.pro"); two.push_back("C:\\ws\\app\\app.pro");
    equal(GraphOf::names(w.graph(two, requestFor(std::string()))), "report fir iir window filters app", "graph: the roots in the order given");
    // the C6747 and Release: the outputs follow
    Graph c = w.graph(requestFor("C:\\ws\\app\\app.pro", "Release", "tms6747"));
    const GraphProject *capp = GraphOf::named(c, "app"), *cfir = GraphOf::named(c, "fir");
    check(capp && capp->output == "C:\\ws\\app\\out\\Release\\C6747\\app.out" && cfir && cfir->output == "C:\\ws\\filters\\fir\\out\\Release\\C6747\\fir.lib",
          "graph: tms6747 Release outputs");
    // $(WorkspaceDir) in a reference: the request's workspace folder
    b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[\"$(WorkspaceDir)/report/report.pro\"]}");
    Request in = requestFor("C:\\ws\\app\\app.pro");
    in.workspaceFolder = "C:\\ws";
    Graph named = Workspace::load(b.paths, b.fs, b.fs).graph(in);
    equal(GraphOf::names(named), "report app", "graph: $(WorkspaceDir) in a reference: " + GraphOf::problems(named));
    // a program referenced, and "link": false: in the order, no error
    b.fs.put("C:\\ws\\tools\\gen\\gen.pro", "{\"name\":\"gen\",\"groups\":{\"Sources\":[\"gen.c\"]}}");
    b.fs.put("C:\\ws\\tools\\gen\\gen.c");
    b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[{\"project\":\"../tools/gen/gen.pro\",\"link\":false},\"../report/report.pro\"]}");
    Graph tool = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\app.pro"));
    const GraphProject *gen = GraphOf::named(tool, "gen");
    check(tool.usable() && GraphOf::names(tool) == "gen report app" && gen && gen->kind == "program" && gen->output == "C:\\ws\\tools\\gen\\out\\Debug\\Win\\gen.exe",
          "graph: a program first, by a build-order reference: " + GraphOf::names(tool) + " " + GraphOf::problems(tool));
    const GraphProject *tapp = GraphOf::named(tool, "app");
    check(tapp && tapp->references.size() == 2 && !tapp->references[0].link, "graph: \"link\": false kept");
}

// a ring: one error, the ring in the words, the graph not usable
void testGraphCycle() {
    Bench b;
    realTools(b);
    signalWorkspace(b);
    b.fs.put("C:\\ws\\filters\\fir\\fir.pro", "{\"name\":\"fir\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"../../app/app.pro\"]}");
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    Graph g = w.graph(requestFor("C:\\ws\\app\\app.pro"));
    check(!g.usable() && GraphOf::errors(g) == 1, "graph: a ring of three is one error: " + GraphOf::problems(g));
    equal(GraphOf::problems(g), "error: a cycle of references: app -> filters -> fir -> app - none of these is built (app\\app.pro, filters\\filters.pro, filters\\fir\\fir.pro)",
          "graph: the ring in the words");
    check(!g.problems.empty() && g.problems[0].file == "C:\\ws\\filters\\fir\\fir.pro", "graph: filed under the .pro that holds the reference that closes it");
    // asked from another project of the ring: the same ring, from there
    Graph f = w.graph(requestFor("C:\\ws\\filters\\filters.pro"));
    check(GraphOf::problems(f).find("a cycle of references: filters -> fir -> app -> filters") != std::string::npos, "graph: the ring from another of its projects: " + GraphOf::problems(f));
    // a ring of one
    b.fs.put("C:\\ws\\filters\\fir\\fir.pro", "{\"name\":\"fir\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"fir.pro\"]}");
    Graph self = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\filters\\fir\\fir.pro"));
    check(!self.usable() && GraphOf::errors(self) == 1, "graph: a project that references itself is one error");
    equal(GraphOf::problems(self), "error: a cycle of references: fir -> fir - none of these is built (fir.pro)", "graph: the shortest ring in the words");
    // the workspace's folder: the projects shown from it
    Request in = requestFor("C:\\ws\\app\\app.pro");
    in.workspaceFolder = "C:\\";
    Graph from = Workspace::load(b.paths, b.fs, b.fs).graph(in);
    check(GraphOf::problems(from).find("(ws\\filters\\fir\\fir.pro)") != std::string::npos, "graph: shown from the workspace's folder: " + GraphOf::problems(from));
}

// what else the graph says: a reference that is not there, two projects of one name, a linked library that does not
// build for the target
void testGraphProblems() {
    Bench b;
    realTools(b);
    signalWorkspace(b);
    b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"../nothere/x.pro\"]}");
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    Graph g = w.graph(requestFor("C:\\ws\\app\\app.pro"));
    check(!g.usable() && GraphOf::problems(g) == "error: report references ../nothere/x.pro, which is not there (C:\\ws\\nothere\\x.pro)",
          "graph: a reference that is not there: " + GraphOf::problems(g));
    check(!g.problems.empty() && g.problems[0].file == "C:\\ws\\report\\report.pro", "graph: filed under the .pro that names it");
    b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"bad.pro\"]}");
    b.fs.put("C:\\ws\\report\\bad.pro", "{ not json");
    Graph bad = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\app.pro"));
    check(GraphOf::problems(bad).find("error: report references bad.pro, which cannot be read: bad.pro is not a project file") != std::string::npos,
          "graph: a reference that does not read: " + GraphOf::problems(bad));
    // two projects of one name
    b.fs.put("C:\\ws\\other\\fir\\fir.pro", "{\"name\":\"fir\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]}}");
    b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"../other/fir/fir.pro\"]}");
    Graph twice = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\app.pro"));
    check(!twice.usable() && GraphOf::problems(twice) == "error: two projects are named fir: filters\\fir\\fir.pro and other\\fir\\fir.pro",
          "graph: two projects of one name: " + GraphOf::problems(twice));
    // a linked library that builds for Windows alone, asked for the C6747; a build-order reference to one is no error
    signalWorkspace(b);
    b.fs.put("C:\\ws\\filters\\fir\\fir.pro", "{\"name\":\"fir\",\"kind\":\"library\",\"targets\":[\"Windows\"],\"groups\":{\"Sources\":[\"*.c\"]}}");
    Workspace w2 = Workspace::load(b.paths, b.fs, b.fs);
    Graph c = w2.graph(requestFor("C:\\ws\\app\\app.pro", "Debug", "tms6747"));
    const GraphProject *fir = GraphOf::named(c, "fir");
    check(!c.usable() && GraphOf::problems(c) == "error: filters uses fir, which builds for Windows only - there is nothing to link for tms6747",
          "graph: a linked library that does not build for the target: " + GraphOf::problems(c));
    check(fir && !fir->builds && fir->output.empty(), "graph: it is in the order, not built, writing nothing");
    check(w2.graph(requestFor("C:\\ws\\app\\app.pro")).usable(), "graph: on Windows it builds");
    b.fs.put("C:\\ws\\filters\\filters.pro", "{\"name\":\"filters\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"src/*.c\"]},"
                                             "\"references\":[{\"project\":\"fir/fir.pro\",\"link\":false},\"iir/iir.pro\"]}");
    Graph order = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\app.pro", "Debug", "tms6747"));
    check(order.usable(), "graph: a build-order reference to it is no error: " + GraphOf::problems(order));
    // the root itself not there
    Graph none = w2.graph(requestFor("C:\\ws\\none\\none.pro"));
    check(!none.usable() && GraphOf::problems(none) == "error: none.pro is not there (C:\\ws\\none\\none.pro)", "graph: a root not there: " + GraphOf::problems(none));
}

// ---- 1.22: what a reference gives the project that makes it (the workspace design's 4.4 to 4.7) ----

const char *const bothTargets[] = { "x86_64-windows", "tms6747" };

std::string folderOf(const std::string &target) { return target == "tms6747" ? "C6747" : "Win"; }

// the libraries of the example built, as a run of the graph leaves them
void signalBuilt(Bench &b, const std::string &target, const std::string &config = "Debug") {
    const std::string f = "\\out\\" + config + "\\" + folderOf(target) + "\\";
    b.fs.put("C:\\ws\\filters\\fir" + f + "fir.lib"); b.fs.put("C:\\ws\\filters\\iir" + f + "iir.lib");
    b.fs.put("C:\\ws\\filters\\window" + f + "window.lib"); b.fs.put("C:\\ws\\filters" + f + "filters.lib");
    b.fs.put("C:\\ws\\report" + f + "report.lib");
}

struct PlanOf {
    static Plan of(Bench &b, const std::string &project, const std::string &target, const std::string &config = "Debug", bool withReferences = false) {
        Workspace w = Workspace::load(b.paths, b.fs, b.fs);
        Request r = requestFor(project, config, target);
        r.withReferences = withReferences;
        return w.plan(r);
    }
    static std::string link(const Plan &p) { const Step *s = stepOf(p, "link"); return s ? " " + join(s->argv, " ") + " " : std::string(); }
    static size_t at(const Plan &p, const std::string &file) { return link(p).find(" " + file + " "); }
    static bool links(const Plan &p, const std::string &file) { return at(p, file) != std::string::npos; }
    static bool reads(const Plan &p, const std::string &file) {
        const Step *s = stepOf(p, "link");
        if (!s) return false;
        for (size_t i = 0; i < s->inputs.size(); ++i) if (samePath(s->inputs[i], file)) return true;
        return false;
    }
    static bool includes(const Plan &p, const std::string &dir) {
        const Step *s = stepOf(p, "compile");
        if (!s) return false;
        for (size_t i = 0; i < s->argv.size(); ++i) if (endsWith(s->argv[i], dir) && s->argv[i].find("-I") != std::string::npos) return true;
        return false;
    }
    static std::string notes(const Plan &p) { return join(p.notes, " | "); }
};

// the parent's link takes the child's library, users before the libraries they use, each an input of the link; its
// compiles take the child's exports; through two levels; a library parent's archive holds no other library
void testReferenceLinks() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], f = "\\out\\Debug\\" + folderOf(target) + "\\", at = "reference links, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        Plan p = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(p.runnable(), at + "the program plans: " + problemsOf(p));
        const std::string filters = "C:\\ws\\filters" + f + "filters.lib", fir = "C:\\ws\\filters\\fir" + f + "fir.lib", iir = "C:\\ws\\filters\\iir" + f + "iir.lib",
                          window = "C:\\ws\\filters\\window" + f + "window.lib", report = "C:\\ws\\report" + f + "report.lib";
        const size_t a = PlanOf::at(p, filters), b1 = PlanOf::at(p, fir), c = PlanOf::at(p, iir), d = PlanOf::at(p, window), e = PlanOf::at(p, report);
        check(a != std::string::npos && b1 != std::string::npos && c != std::string::npos && d != std::string::npos && e != std::string::npos,
              at + "every library reached is linked, through two levels: " + PlanOf::link(p));
        check(a < b1 && b1 < c && c < d && d < e, at + "users first, then in the order written - filters fir iir window report: " + PlanOf::link(p));
        check(PlanOf::reads(p, filters) && PlanOf::reads(p, fir) && PlanOf::reads(p, report), at + "each is an input of the link");
        const std::string runtime = target == "tms6747" ? "rts6xd.lib" : "grtc";
        check(PlanOf::link(p).find(runtime) > e, at + "and they stand before GRIDE's runtime");
        check(PlanOf::includes(p, "C:\\ws\\filters\\inc") && PlanOf::includes(p, "C:\\ws\\filters\\fir") && PlanOf::includes(p, "C:\\ws\\report"),
              at + "the compiles take filters' exports and the header folders of fir and report");
        check(!PlanOf::includes(p, "C:\\ws\\filters\\src"), at + "not the folders of a library's sources");
        check(PlanOf::notes(p).find("uses filters (library): ..\\filters" + f + "filters.lib; include ..\\filters\\inc") != std::string::npos,
              at + "said in the plan's notes: " + PlanOf::notes(p));
        // a library that references libraries: their include folders, no library in its archive
        Plan lib = PlanOf::of(b, "C:\\ws\\filters\\filters.pro", target);
        const Step *ar = stepOf(lib, "archive");
        bool alone = ar != 0;
        for (size_t i = 0; ar && i < ar->argv.size(); ++i) if (endsWith(ar->argv[i], ".lib") && !endsWith(ar->argv[i], "filters.lib")) alone = false;
        for (size_t i = 0; ar && i < ar->inputs.size(); ++i) if (endsWith(ar->inputs[i], ".lib")) alone = false;
        check(lib.runnable() && alone, at + "a library's archive holds its own objects alone: " + (ar ? line(*ar) : problemsOf(lib)));
        check(PlanOf::includes(lib, "C:\\ws\\filters\\fir") && PlanOf::includes(lib, "C:\\ws\\filters\\window"), at + "and its compiles take what fir, iir and window give");
        check(PlanOf::notes(lib).find("uses fir (library): include fir (the folders of its headers: it says no \"exports\") - its library goes to the program that links this one") != std::string::npos,
              at + "a library's note: " + PlanOf::notes(lib));
        // a library linked that is planned alone with nothing built: a library parent needs none of them
        b.fs.remove("C:\\ws\\filters\\fir" + f + "fir.lib");
        check(PlanOf::of(b, "C:\\ws\\filters\\filters.pro", target).runnable(), at + "a library parent plans with its children not built");
    }
}

// a reference to a program, and one with "link": false: build order, nothing on the link, a note
void testReferenceProgram() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], f = "\\out\\Debug\\" + folderOf(target) + "\\", at = "reference to a program, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        b.fs.put("C:\\ws\\tools\\gen\\gen.pro", "{\"name\":\"gen\",\"groups\":{\"Sources\":[\"gen.c\"]}}");
        b.fs.put("C:\\ws\\tools\\gen\\gen.c");
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[\"../tools/gen/gen.pro\",{\"project\":\"../filters/fir/fir.pro\",\"link\":false}]}");
        Plan p = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(p.runnable(), at + "plans, nothing of them built: " + problemsOf(p));
        check(!PlanOf::links(p, "C:\\ws\\tools\\gen" + f + (target == "tms6747" ? "gen.out" : "gen.exe")) && PlanOf::link(p).find("fir.lib") == std::string::npos,
              at + "nothing of them on the link: " + PlanOf::link(p));
        check(!PlanOf::includes(p, "C:\\ws\\filters\\fir"), at + "nor in the compiles");
        check(PlanOf::notes(p).find("gen is a program: it is built first, and nothing of it is linked") != std::string::npos &&
              PlanOf::notes(p).find("fir is build order only (\"link\": false): nothing of it is linked") != std::string::npos, at + "said: " + PlanOf::notes(p));
    }
}

// the library a reference makes is not there: an error naming both projects - none where the caller builds the graph
void testReferenceNotBuilt() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], f = "\\out\\Debug\\" + folderOf(target) + "\\", at = "reference not built, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        b.fs.remove("C:\\ws\\filters\\fir" + f + "fir.lib");
        Plan p = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(!p.runnable() && problemsOf(p).find("error: app links fir's library ..\\filters\\fir" + f + "fir.lib, which is not built - build fir first "
                                                  "(Black builds it with app; gride-plan -references)") != std::string::npos, at + "said: " + problemsOf(p));
        check(stepOf(p, "link") == 0, at + "no link is planned");
        Plan with = PlanOf::of(b, "C:\\ws\\app\\app.pro", target, "Debug", true);
        check(with.runnable() && PlanOf::links(with, "C:\\ws\\filters\\fir" + f + "fir.lib"), at + "withReferences: no error, and it is on the link: " + problemsOf(with));
        // a ring stops the plan with the graph's words
        b.fs.put("C:\\ws\\filters\\fir\\fir.pro", "{\"name\":\"fir\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"]},\"references\":[\"../../app/app.pro\"]}");
        Plan ring = PlanOf::of(b, "C:\\ws\\app\\app.pro", target, "Debug", true);
        check(!ring.runnable() && problemsOf(ring).find("a cycle of references: app -> filters -> fir -> app") != std::string::npos, at + "a ring refuses the plan: " + problemsOf(ring));
    }
}

// **1.26: a header a referenced library lists is an input of the compiles that #include it** - a Build after it
// changes compiles them again (the workspace evaluation's F1: hlib.h changed, happ kept the old value); through the
// project's own headers and the library's, at every level, with "exports" or without, a header-only library's too; a
// file that includes none of them is not compiled again; an #include by a macro takes them all; "link": false gives none
void testReferenceHeaders() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], at = "reference headers, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        b.fs.put("C:\\ws\\app\\main.cpp", "#include \"app.h\"\n#include <stdio.h>\nint main() { return 0; }\n");
        b.fs.put("C:\\ws\\app\\app.h", "#  include \"filters.h\"\n");
        b.fs.put("C:\\ws\\app\\other.cpp", "#include <string.h>\nint other() { return 1; }\n");
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"kind\":\"program\",\"groups\":{\"Sources\":[\"*.cpp\"],\"Headers\":[\"*.h\"]},"
                                         "\"references\":[{\"project\":\"../filters/filters.pro\"},\"../report/report.pro\"]}");
        b.fs.put("C:\\ws\\filters\\inc\\filters.h", "#include \"fir.h\"\n#include \"../window/window.h\"\n");
        b.fs.put("C:\\ws\\filters\\src\\filters.c", "#include \"iir.h\"\n");
        // the files a step reads
        struct Reads {
            static const Step *of(const Plan &p, const std::string &source) {
                for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == "compile" && !p.steps[i].inputs.empty() && samePath(p.steps[i].inputs[0], source)) return &p.steps[i];
                return 0;
            }
            static bool has(const Step *s, const std::string &file) {
                for (size_t k = 0; s && k < s->inputs.size(); ++k) if (samePath(s->inputs[k], file)) return true;
                return false;
            }
        };
        Plan p = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        const Step *m = Reads::of(p, "C:\\ws\\app\\main.cpp"), *o = Reads::of(p, "C:\\ws\\app\\other.cpp");
        check(p.runnable() && m && o, at + "the program plans, a compile for each file: " + problemsOf(p));
        check(Reads::has(m, "C:\\ws\\filters\\inc\\filters.h"), at + "main.cpp reads filters.h through its own app.h: an input");
        check(Reads::has(m, "C:\\ws\\filters\\fir\\fir.h") && Reads::has(m, "C:\\ws\\filters\\window\\window.h"), at + "and fir.h and window.h, which filters.h includes, two levels down");
        check(!Reads::has(m, "C:\\ws\\filters\\iir\\iir.h") && !Reads::has(m, "C:\\ws\\report\\report.h"), at + "not iir.h or report.h, which nothing it reads includes");
        check(!Reads::has(o, "C:\\ws\\filters\\inc\\filters.h") && !Reads::has(o, "C:\\ws\\filters\\fir\\fir.h"), at + "other.cpp includes none of them: none is its input");
        // a library parent: its compiles read its children's headers they include
        Plan lib = PlanOf::of(b, "C:\\ws\\filters\\filters.pro", target);
        const Step *fc = Reads::of(lib, "C:\\ws\\filters\\src\\filters.c");
        check(lib.runnable() && Reads::has(fc, "C:\\ws\\filters\\iir\\iir.h"), at + "a library's compile reads the header it includes of a library it references");
        // a header-only library, with no "exports"
        b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Headers\":[\"*.h\"]}}");
        b.fs.remove("C:\\ws\\report\\report.c");
        b.fs.put("C:\\ws\\app\\other.cpp", "#include \"report.h\"\n");
        Plan only = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(only.runnable() && Reads::has(Reads::of(only, "C:\\ws\\app\\other.cpp"), "C:\\ws\\report\\report.h"), at + "a header-only library's header is an input: " + problemsOf(only));
        // an #include by a macro: every header of the libraries
        b.fs.put("C:\\ws\\app\\other.cpp", "#define WHICH \"report.h\"\n#include WHICH\n");
        Plan macro = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        const Step *mo = Reads::of(macro, "C:\\ws\\app\\other.cpp");
        check(Reads::has(mo, "C:\\ws\\filters\\iir\\iir.h") && Reads::has(mo, "C:\\ws\\report\\report.h"), at + "an #include by a macro takes every header of the libraries");
        // "link": false is build order alone: its headers are no input
        b.fs.put("C:\\ws\\app\\other.cpp", "#include \"fir.h\"\n");
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[{\"project\":\"../filters/fir/fir.pro\",\"link\":false}]}");
        Plan order = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        const Step *oo = Reads::of(order, "C:\\ws\\app\\other.cpp");
        check(order.runnable() && oo && !Reads::has(oo, "C:\\ws\\filters\\fir\\fir.h"), at + "a \"link\": false reference gives no header");
    }
}

// **1.27: two projects in one folder share out\ and obj\** - each one's Clean and Rebuild delete its own files there and
// empty no shared folder (the workspace evaluation's F2: tb's Rebuild emptied lib\out\Debug\Win, ta's library with it);
// a project alone empties its folders as before; the graph notes the two
void testSharedFolders() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], at = "shared folders, " + target + ": ";
        Bench b;
        realTools(b);
        b.fs.put("C:\\ws\\lib\\ta.pro", "{\"name\":\"ta\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"ta.c\"]}}");
        b.fs.put("C:\\ws\\lib\\tb.pro", "{\"name\":\"tb\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"tb.c\"]}}");
        b.fs.put("C:\\ws\\lib\\ta.c"); b.fs.put("C:\\ws\\lib\\tb.c");
        b.fs.put("C:\\ws\\app\\tapp.pro", "{\"name\":\"tapp\",\"groups\":{\"Sources\":[\"main.c\"]},\"references\":[\"../lib/ta.pro\",\"../lib/tb.pro\"]}");
        b.fs.put("C:\\ws\\app\\main.c");
        b.fs.put("C:\\ws\\solo\\solo.pro", "{\"name\":\"solo\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"solo.c\"]}}");
        b.fs.put("C:\\ws\\solo\\solo.c");
        // what a Build of each writes, there, and a file of the same stem beside its library
        const char *names[] = { "ta", "tb" };
        std::string libOf[2];
        for (int n = 0; n < 2; ++n) {
            Plan p = PlanOf::of(b, std::string("C:\\ws\\lib\\") + names[n] + ".pro", target);
            for (size_t i = 0; i < p.steps.size(); ++i) for (size_t k = 0; k < p.steps[i].outputs.size(); ++k) b.fs.put(p.steps[i].outputs[k]);
            libOf[n] = p.program;
            b.fs.put(p.program);
            b.fs.put(combine(parent(p.program), std::string(names[n]) + ".map"));
        }
        check(!libOf[0].empty() && samePath(parent(libOf[0]), parent(libOf[1])), at + "the two write into one folder: " + libOf[0] + " and " + libOf[1]);
        for (int a = 0; a < 2; ++a) {
            Request r = requestFor("C:\\ws\\lib\\tb.pro", "Debug", target);
            r.action = a == 0 ? Clean : Rebuild;
            const std::string what = a == 0 ? "Clean" : "Rebuild";
            Plan c = Workspace::load(b.paths, b.fs, b.fs).plan(r);
            check(c.runnable() && c.cleans.empty(), at + what + " of tb empties no shared folder: " + join(c.cleans, ", ") + problemsOf(c));
            bool own = !c.cleanFiles.empty(), lib = false, map = false;
            for (size_t i = 0; i < c.cleanFiles.size(); ++i) {
                if (!startsWith(lower(leaf(c.cleanFiles[i])), "tb.")) own = false;
                if (samePath(c.cleanFiles[i], libOf[1])) lib = true;
                if (endsWith(c.cleanFiles[i], "\\tb.map")) map = true;
            }
            check(own && lib && map, at + what + " deletes tb's own files alone - its library, its objects and tb.map: " + join(c.cleanFiles, ", "));
            check(PlanOf::notes(c).find("tb's own files there and empties no shared folder") != std::string::npos, at + what + " says so: " + PlanOf::notes(c));
            if (a == 1) check(stepOf(c, "archive") != 0 || stepOf(c, "link") != 0, at + "and Rebuild builds tb all the same");
        }
        // a project alone: its folders are emptied, as before
        Request r = requestFor("C:\\ws\\solo\\solo.pro", "Debug", target);
        r.action = Clean;
        Plan solo = Workspace::load(b.paths, b.fs, b.fs).plan(r);
        check(solo.runnable() && solo.cleans.size() == 2 && solo.cleanFiles.empty(), at + "a project alone in its folder empties its two folders: " + join(solo.cleans, ", "));
        // the graph says it
        Graph g = Workspace::load(b.paths, b.fs, b.fs).graph(requestFor("C:\\ws\\app\\tapp.pro", "Debug", target));
        check(g.usable() && GraphOf::problems(g).find("note: ta and tb share ") != std::string::npos &&
              GraphOf::problems(g).find("a Clean or Rebuild of either deletes its own files there") != std::string::npos, at + "the graph notes it: " + GraphOf::problems(g));
    }
}

// no "exports": the folders of the headers the library lists; an empty list: none
void testExportsDefault() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], at = "exports, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"api/*.h\",\"*.h\"]}}");
        b.fs.put("C:\\ws\\report\\api\\report_api.h");
        Plan p = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(PlanOf::includes(p, "C:\\ws\\report\\api") && PlanOf::includes(p, "C:\\ws\\report"), at + "none said: the folders of its listed headers, each once");
        b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"api/*.h\",\"*.h\"]},\"exports\":{\"include\":[]}}");
        Plan none = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(none.runnable() && !PlanOf::includes(none, "C:\\ws\\report\\api") && !PlanOf::includes(none, "C:\\ws\\report"), at + "an empty list gives nothing");
        check(PlanOf::links(none, "C:\\ws\\report\\out\\Debug\\" + folderOf(target) + "\\report.lib"), at + "and the library is linked all the same");
        check(PlanOf::notes(none).find("uses report (library): ..\\report\\out\\Debug\\" + folderOf(target) + "\\report.lib; include nothing") != std::string::npos,
              at + "said: " + PlanOf::notes(none));
        b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"api/*.h\",\"*.h\"]},\"exports\":{\"include\":[\"api\"]}}");
        Plan narrow = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(PlanOf::includes(narrow, "C:\\ws\\report\\api") && !PlanOf::includes(narrow, "C:\\ws\\report"), at + "exports narrow it");
    }
}

// an archive of one member, its object's first bytes given: an ELF object or a COFF one of a machine
std::string archiveOf(const std::string &object) {
    char header[61];
    std::snprintf(header, sizeof header, "%-16s%-12s%-6s%-6s%-8s%-10u`\n", "a.obj/", "0", "0", "0", "644", static_cast<unsigned>(object.size()));
    return std::string("!<arch>\n") + std::string(header, 60) + object + (object.size() & 1 ? "\n" : "");
}

// prebuilt libraries: by target and configuration, a list for both, $(GrideLib) and $(TargetFolder); a file not there is
// an error naming the .pro, the library, the target and configuration; no entry for the target and the other target's
// kind are warnings; a library's prebuilt goes up to the program that links it
void testPrebuilt() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], tf = folderOf(target), at = "prebuilt, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        signalBuilt(b, target, "Release-small");
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[\"../report/report.pro\"],"
                                         "\"prebuilt\":[{\"name\":\"scale\",\"include\":[\"../prebuilt/scale/include\"],\"libraries\":{"
                                         "\"x86_64-windows\":{\"Debug\":[\"../prebuilt/scale/lib/Win/scaled.lib\"],\"Release\":[\"../prebuilt/scale/lib/Win/scale.lib\"]},"
                                         "\"TMS320C6747\":[\"../prebuilt/scale/lib/$(TargetFolder)/scale.lib\"]}},"
                                         "{\"name\":\"gride\",\"libraries\":{\"Win\":[\"$(GrideLib)/x86_64-windows/extra.lib\"],\"C6747\":[\"$(GrideLib)/tms6747/extra.lib\"]}}]}");
        b.fs.put("C:\\ws\\prebuilt\\scale\\include\\scale.h");
        b.fs.put("C:\\ws\\prebuilt\\scale\\lib\\Win\\scaled.lib"); b.fs.put("C:\\ws\\prebuilt\\scale\\lib\\Win\\scale.lib");
        b.fs.put("C:\\ws\\prebuilt\\scale\\lib\\C6747\\scale.lib");
        b.fs.put("C:\\gride\\lib\\x86_64-windows\\extra.lib"); b.fs.put("C:\\gride\\lib\\tms6747\\extra.lib");
        const std::string debugFile = target == "tms6747" ? "C:\\ws\\prebuilt\\scale\\lib\\C6747\\scale.lib" : "C:\\ws\\prebuilt\\scale\\lib\\Win\\scaled.lib";
        const std::string releaseFile = target == "tms6747" ? "C:\\ws\\prebuilt\\scale\\lib\\C6747\\scale.lib" : "C:\\ws\\prebuilt\\scale\\lib\\Win\\scale.lib";
        Plan d = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(d.runnable() && PlanOf::links(d, debugFile) && PlanOf::reads(d, debugFile), at + "Debug's file linked, an input of the link: " + PlanOf::link(d) + problemsOf(d));
        check(PlanOf::links(d, "C:\\gride\\lib\\" + target + "\\extra.lib"), at + "$(GrideLib), by the target's folder name: " + PlanOf::link(d));
        check(PlanOf::at(d, "C:\\ws\\report\\out\\Debug\\" + tf + "\\report.lib") < PlanOf::at(d, debugFile), at + "after the referenced projects' libraries");
        check(PlanOf::includes(d, "C:\\ws\\prebuilt\\scale\\include"), at + "its header folder in the compiles");
        Plan r = PlanOf::of(b, "C:\\ws\\app\\app.pro", target, "Release-small");
        check(r.runnable() && PlanOf::links(r, releaseFile), at + "a configuration named Release-small takes Release's: " + PlanOf::link(r) + problemsOf(r));
        // not there: an error before any tool runs
        b.fs.remove(debugFile);
        Plan gone = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        const std::string shownGone = target == "tms6747" ? "..\\prebuilt\\scale\\lib\\C6747\\scale.lib" : "..\\prebuilt\\scale\\lib\\Win\\scaled.lib";
        check(!gone.runnable() && problemsOf(gone).find("error: prebuilt library scale: " + shownGone + " is not there (app.pro, \"prebuilt\", " + target + " Debug)") != std::string::npos,
              at + "a file not there: " + problemsOf(gone));
        b.fs.put(debugFile);
        // no entry for the target: a warning, nothing linked
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"prebuilt\":[{\"name\":\"board\",\"libraries\":{\"x86_64-linux\":[\"x.a\"]}}]}");
        Plan none = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(none.runnable() && problemsOf(none).find("warning: prebuilt library board names no file for " + target + " - nothing of it is linked (app.pro)") != std::string::npos,
              at + "no entry for the target: " + problemsOf(none));
        // the other target's kind, by its first object
        const std::string elf = std::string("\x7f" "ELF", 4) + std::string(16, '\0'), x64 = std::string("\x64\x86\x01\x00", 4) + std::string(16, '\0');
        b.fs.put("C:\\ws\\prebuilt\\other.lib", archiveOf(target == "tms6747" ? x64 : elf));
        b.fs.put("C:\\ws\\prebuilt\\right.lib", archiveOf(target == "tms6747" ? elf : x64));
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"prebuilt\":[{\"name\":\"other\",\"libraries\":{\"" + target +
                                         "\":[\"../prebuilt/other.lib\"]}},{\"name\":\"right\",\"libraries\":{\"" + target + "\":[\"../prebuilt/right.lib\"]}}]}");
        Plan kind = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        const std::string said = target == "tms6747" ? "warning: prebuilt library other: ..\\prebuilt\\other.lib holds COFF objects, a Windows library - lnk6x links TI ELF alone"
                                                      : "warning: prebuilt library other: ..\\prebuilt\\other.lib is a TI ELF library, of the C6747 - it cannot be linked for x86_64-windows";
        check(kind.runnable() && problemsOf(kind).find(said) != std::string::npos, at + "the other target's kind: " + problemsOf(kind));
        check(problemsOf(kind).find("prebuilt library right") == std::string::npos, at + "and nothing of the right kind");
        // a library's prebuilt goes up to the program; its own archive takes none of it
        b.fs.put("C:\\ws\\app\\app.pro", "{\"name\":\"app\",\"groups\":{\"Sources\":[\"*.cpp\"]},\"references\":[\"../report/report.pro\"]}");
        b.fs.put("C:\\ws\\report\\report.pro", "{\"name\":\"report\",\"kind\":\"library\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]},"
                                               "\"prebuilt\":[{\"name\":\"scale\",\"include\":[\"../prebuilt/scale/include\"],\"libraries\":{\"" + target + "\":[\"../prebuilt/right.lib\"]}}],"
                                               "\"libraries\":[\"../prebuilt/more.lib\"]}");
        b.fs.put("C:\\ws\\prebuilt\\more.lib");
        Plan up = PlanOf::of(b, "C:\\ws\\app\\app.pro", target);
        check(up.runnable() && PlanOf::at(up, "C:\\ws\\report\\out\\Debug\\" + tf + "\\report.lib") < PlanOf::at(up, "C:\\ws\\prebuilt\\right.lib") &&
              PlanOf::at(up, "C:\\ws\\prebuilt\\right.lib") < PlanOf::at(up, "C:\\ws\\prebuilt\\more.lib"),
              at + "a library's prebuilt and \"libraries\" go up to the program, after its library: " + PlanOf::link(up) + problemsOf(up));
        check(PlanOf::includes(up, "C:\\ws\\prebuilt\\scale\\include"), at + "and its prebuilt header folders to the program's compiles");
        Plan rep = PlanOf::of(b, "C:\\ws\\report\\report.pro", target);
        const Step *ar = stepOf(rep, "archive");
        check(rep.runnable() && ar && line(*ar).find("right.lib") == std::string::npos && line(*ar).find("more.lib") == std::string::npos && PlanOf::includes(rep, "C:\\ws\\prebuilt\\scale\\include"),
              at + "the library's archive holds none of it, its compiles take the header folder: " + (ar ? line(*ar) : problemsOf(rep)));
    }
}

// the old "libraries" key: a file it names that is not there is said
void testLibrariesMissing() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], at = "libraries missing, " + target + ": ";
        Bench b;
        realTools(b);
        b.fs.put("C:\\p\\main.c");
        Plan p = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"libraries\":[\"missing/Debug/none.lib\"]}", "Debug", target);
        check(p.runnable() && problemsOf(p).find("warning: the project's library missing/Debug/none.lib is not there (C:\\p\\missing\\Debug\\none.lib) - the link will miss it") != std::string::npos,
              at + "said: " + problemsOf(p));
        b.fs.put("C:\\p\\missing\\Debug\\none.lib");
        Plan there = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]},\"libraries\":[\"missing/Debug/none.lib\"]}", "Debug", target);
        check(problemsOf(there).find("is not there") == std::string::npos, at + "nothing said of one that is there");
    }
}

// the child's library made newer: the parent's link is not up to date, its compiles are
void testRelink() {
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t], f = "\\out\\Debug\\" + folderOf(target) + "\\", at = "relink, " + target + ": ";
        Bench b;
        realTools(b);
        signalWorkspace(b);
        signalBuilt(b, target);
        Workspace w = Workspace::load(b.paths, b.fs, b.fs);
        Request r = requestFor("C:\\ws\\app\\app.pro", "Debug", target);
        Plan p = w.plan(r);
        check(p.runnable() && !p.steps.empty() && p.steps.back().kind == "link", at + "planned: " + problemsOf(p));
        if (p.steps.empty()) continue;
        const int last = static_cast<int>(p.steps.size()) - 1;
        {
            Stamps s(w, r, p);
            for (int i = 0; i <= last; ++i) { for (size_t k = 0; k < p.steps[i].outputs.size(); ++k) b.fs.put(p.steps[i].outputs[k]); s.ran(i, true); }
            s.save();
        }
        {
            Stamps s(w, r, p);
            bool all = true;
            for (int i = 0; i <= last; ++i) if (!s.upToDate(i)) all = false;
            check(all, at + "after a build everything is up to date");
        }
        b.fs.put("C:\\ws\\filters\\fir" + f + "fir.lib");                 // fir built again
        Plan again = w.plan(r);
        {
            Stamps s(w, r, again);
            bool compiles = true;
            for (int i = 0; i < last; ++i) if (!s.upToDate(i)) compiles = false;
            check(compiles && !s.upToDate(last), at + "the child's library newer: the parent links again and compiles nothing");
        }
    }
}

// a .grws read for gride-plan: the projects the block plans, in the list's order; the active one by its name; an
// imported entry named and left out; a file that is no JSON
void testGrws() {
    Bench b;
    signalWorkspace(b);
    b.fs.put("C:\\ws\\Signal.grws", "{\"gride\":\"1.0\",\"type\":\"workspace\",\"name\":\"Signal\",\"projects\":["
                                    "{\"path\":\"app/app.pro\"},{\"path\":\"filters/filters.pro\"},{\"path\":\"tools/x.vcxproj\",\"kind\":\"vs\",\"readOnly\":true},"
                                    "{\"path\":\"filters/fir/fir.pro\",\"kind\":\"gride\"},{\"path\":\"ccs/board\",\"kind\":\"ccs7\"},{\"path\":\"old/old.pjt\"},"
                                    "{\"path\":\"report/report.pro\"}],\"startup\":\"report\",\"activeConfig\":\"Debug\",\"activeTarget\":\"Windows\"}");
    Words projects, skipped;
    std::string active, problem;
    check(workspaceProjectsFrom(b.fs, "C:\\ws\\Signal.grws", projects, active, skipped, problem), "grws: reads: " + problem);
    equal(join(projects, " "), "C:\\ws\\app\\app.pro C:\\ws\\filters\\filters.pro C:\\ws\\filters\\fir\\fir.pro C:\\ws\\old\\old.pjt C:\\ws\\report\\report.pro",
          "grws: the projects the block plans, in the list's order, full paths");
    equal(active, "C:\\ws\\report\\report.pro", "grws: the active project, by its name");
    equal(join(skipped, " / "), "tools/x.vcxproj (vs) / ccs/board (ccs7)", "grws: imported entries named and left out");
    // the name is the .pro's own, not its file's
    b.fs.put("C:\\ws\\Other.grws", "{\"projects\":[\"a/main.pro\"],\"startup\":\"Engine\"}");
    b.fs.put("C:\\ws\\a\\main.pro", "{\"name\":\"Engine\",\"groups\":{}}");
    check(workspaceProjectsFrom(b.fs, "C:\\ws\\Other.grws", projects, active, skipped, problem) && active == "C:\\ws\\a\\main.pro",
          "grws: a path written alone, and the active project by the .pro's name: " + active);
    b.fs.put("C:\\ws\\Other.grws", "{\"projects\":[\"a/main.pro\"],\"startup\":\"nobody\"}");
    check(workspaceProjectsFrom(b.fs, "C:\\ws\\Other.grws", projects, active, skipped, problem) && active.empty(), "grws: an active project not listed: none");
    b.fs.put("C:\\ws\\Bad.grws", "{ \"projects\": [ }");
    check(!workspaceProjectsFrom(b.fs, "C:\\ws\\Bad.grws", projects, active, skipped, problem) && startsWith(problem, "Bad.grws is not a workspace file: "),
          "grws: a file that is no JSON: " + problem);
    b.fs.put("C:\\ws\\Bad.grws", "[1, 2]");
    check(!workspaceProjectsFrom(b.fs, "C:\\ws\\Bad.grws", projects, active, skipped, problem) && problem == "Bad.grws is not a workspace file: it holds no JSON object",
          "grws: JSON that is no object: " + problem);
    check(!workspaceProjectsFrom(b.fs, "C:\\ws\\None.grws", projects, active, skipped, problem) && problem == "C:\\ws\\None.grws cannot be read",
          "grws: a file not there: " + problem);
}

// 1.17: GRIDE's own changes to a CCS 3.x project, kept in the outlook's workspace, laid over what the .pjt says - and a
// configuration's own excludeFromBuild
void testCcsEdits() {
    const std::string pjt =
        "; Code Composer Project File, Version 2.0 (do not modify or remove this line)\r\n\r\n"
        "[Project Settings]\r\nProjectType=Executable\r\nCPUFamily=TMS320C67XX\r\nConfig=\"Debug\"\r\nConfig=\"Release\"\r\n\r\n"
        "[Source Files]\r\nSource=\"main.c\"\r\nSource=\"old.c\"\r\nSource=\"spare.c\"\r\nSource=\"linker.cmd\"\r\n\r\n"
        "[\"Compiler\" Settings: \"Debug\"]\r\nOptions=-g -i\"..\\include\\\" -i\"C:\\csl\\inc\" -d\"_DEBUG\" -d\"BOARD=2\"\r\n\r\n"
        "[\"Compiler\" Settings: \"Release\"]\r\nOptions=-i\"..\\include\\\"\r\n\r\n"
        "[\"spare.c\" Settings: \"Debug\"]\r\nExcludeFromBuild=true\r\n\r\n"
        "[\"spare.c\" Settings: \"Release\"]\r\nExcludeFromBuild=true\r\n";
    Json pro;
    Words notes;
    std::string problem;
    check(ccs3AsPro(pjt, "C:\\w\\app\\app.pjt", pro, notes, problem), "edits: the .pjt reads: " + problem);
    const std::string edits =
        "{\"files\":{\"add\":[\"extra/util.c\",\"../libs/dsp.lib\"],\"remove\":[\"old.c\",\"gone.c\"]},"
        "\"configurations\":{\"Debug\":{\"includes\":{\"add\":[\"extra\",\"../include/\"],\"remove\":[\"C:/csl/inc\"]},"
        "\"defines\":{\"add\":[\"TRACE=1\"],\"remove\":[\"BOARD=2\"]},\"options\":{\"cpp11.opt\":\"-O1\"},\"exclude\":{\"add\":[\"main.c\"],\"remove\":[\"spare.c\"]}},"
        "\"Release\":{\"defines\":{\"add\":[\"FAST\"]},\"libraries\":{\"add\":[\"C:/ti/mylib.lib\"],\"remove\":[\"../libs/dsp.lib\"]}}}}";
    Words said;
    check(applyCcsEdits(pro, "C:\\w\\app", edits, said, problem), "edits: they apply: " + problem);
    const Json &src = pro.get("groups").get("Sources");
    Words files;
    for (size_t i = 0; i < src.size(); ++i) files.push_back(src.at(i).text());
    equal(join(files, " "), "main.c spare.c linker.cmd extra/util.c", "edits: a file taken out of the project and one added, after CCS's");
    check(!pro.has("libraries") && pro.get("configurations").get("Debug|tms6747").get("libs").size() == 1 &&
          pro.get("configurations").get("Debug|tms6747").get("libs").at(0).text() == "../libs/dsp.lib",
          "edits: a library added goes with the libraries - and Release, which does not link it, leaves it to Debug");
    check(pro.get("configurations").get("Release|tms6747").get("libs").size() == 1 &&
          pro.get("configurations").get("Release|tms6747").get("libs").at(0).text() == "C:/ti/mylib.lib", "edits: Release links a library of its own");
    const Json &dbg = pro.get("configurations").get("Debug|tms6747"), &rel = pro.get("configurations").get("Release|tms6747");
    Words inc;
    for (size_t i = 0; i < dbg.get("includeDirs").size(); ++i) inc.push_back(dbg.get("includeDirs").at(i).text());
    equal(join(inc, " "), "..\\include extra", "edits: CCS's folder kept (../include/ is ..\\include), one taken out, one added");
    Words def;
    for (size_t i = 0; i < dbg.get("defines").size(); ++i) def.push_back(dbg.get("defines").at(i).text());
    equal(join(def, " "), "_DEBUG TRACE=1", "edits: a define taken out, one added");
    check(rel.get("defines").size() == 1 && rel.get("defines").at(0).text() == "FAST" && rel.get("includeDirs").size() == 1,
          "edits: Release has its own changes, and keeps CCS's folder");
    equal(pro.get("options").get("debug").get("cpp11.opt").text(), "-O1", "edits: a Compiler Option of Debug's, by its former name");
    check(!pro.get("options").has("release"), "edits: Release's options are CCS's");
    check(dbg.get("excludeFromBuild").size() == 1 && dbg.get("excludeFromBuild").at(0).text() == "main.c", "edits: Debug leaves main.c out");
    check(!pro.has("excludeFromBuild") && rel.get("excludeFromBuild").size() == 1 && rel.get("excludeFromBuild").at(0).text() == "spare.c",
          "edits: spare.c, which CCS leaves out of both, is built in Debug and left out of Release alone");
    std::string s = join(said, " | ");
    check(s.find("gone.c out of the project, and the CCS project no longer has it") != std::string::npos, "edits: a file to take out that is not there is said: " + s);
    check(s.find("BOARD") == std::string::npos, "edits: what was there is not said");
    Json same;
    Words none;
    check(ccs3AsPro(pjt, "C:\\w\\app\\app.pjt", same, none, problem) && applyCcsEdits(same, "C:\\w\\app", "", none, problem) &&
          same.document() == [&] { Json p; Words n; std::string x; ccs3AsPro(pjt, "C:\\w\\app\\app.pjt", p, n, x); return p.document(); }(),
          "edits: none leave the project as CCS says it");
    check(!applyCcsEdits(same, "C:\\w\\app", "{not json", none, problem), "edits: changes that are no JSON are refused");

    // through the planner, as an outlook asks for a build: the request's edits, and the configuration's own exclusions
    Fake fs;
    fs.put("C:\\w\\app\\app.pjt", pjt);
    Project p;
    std::string why;
    check(readProject("C:\\w\\app\\app.pjt", fs, p, why, edits) && p.foreign, "edits: readProject takes them: " + why);
    check(p.groups.size() == 1 && words(p.groups[0].entries) == "main.c|spare.c|linker.cmd|extra/util.c", "edits: the project read holds the files as changed");
    Bench b;
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\debugonly.c");
    Plan d = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"debugonly.c\"]},\"configurations\":{\"Release|Box\":{\"excludeFromBuild\":[\"debugonly.c\"]}}}");
    Plan r = b.plan("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\",\"debugonly.c\"]},\"configurations\":{\"Release|Box\":{\"excludeFromBuild\":[\"debugonly.c\"]}}}", "Release");
    check(d.steps.size() == 5 && r.steps.size() == 3, "edits: a configuration's own excludeFromBuild leaves the file out of it alone - " +
          std::to_string(d.steps.size()) + " and " + std::to_string(r.steps.size()) + " steps");
}

// 1.17, the user's "file beside the project": GRIDE's changes to a CCS project kept in .gride\\edits.json in its folder
void testCcsEditsFile() {
    equal(ccsEditsFile("C:\\w\\app\\app.pjt"), "C:\\w\\app\\.gride\\app.edits.json", "edits file: a .pjt's is named after it");
    equal(ccsEditsFile("C:\\w\\Hello\\.project"), "C:\\w\\Hello\\.gride\\edits.json", "edits file: a CCS 7.4 project's, from its .project");
    equal(ccsEditsFile("C:\\w\\Hello"), "C:\\w\\Hello\\.gride\\edits.json", "edits file: a CCS 7.4 project's, from its folder");
    Fake fs;
    const std::string file = "C:\\w\\Hello\\.gride\\edits.json";
    std::string said, problem, back;
    check(writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", "{}", said, problem) && !fs.isFile(file) && said.empty(), "edits file: no change, no file");
    const std::string edits = "{\"configurations\":{\"Debug\":{\"includes\":{\"add\":[\"extra\"]}}}}";
    check(writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", edits, said, problem) && fs.isFile(file) && said.find("kept in") != std::string::npos,
          "edits file: written - " + said + problem);
    std::string text;
    fs.read(file, text);
    check(text.find("\"gride\": \"ccs-edits\"") != std::string::npos && text.find("\"project\": \"Hello\"") != std::string::npos &&
          text.find("\"kind\": \"ccs7\"") != std::string::npos, "edits file: says whose it is - " + text);
    std::string error;
    check(readCcsEditsFrom(fs, "C:\\w\\Hello\\.project", "Hello", "ccs7", back, problem) && Json::parse(back, error).write() == Json::parse(edits, error).write(),
          "edits file: read back the same - " + back);
    const long long when = fs.modified(file);
    check(writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", edits, said, problem) && said.empty() && fs.modified(file) == when, "edits file: the same again is not written");
    check(!readCcsEditsFrom(fs, "C:\\w\\Hello", "Other", "ccs7", back, problem) && back.empty() && problem.find("another project (Hello, ccs7)") != std::string::npos,
          "edits file: another project's is not taken - " + problem);
    fs.readOnly = true;
    check(!writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", "{\"files\":{\"add\":[\"x.c\"]}}", said, problem) && problem.find("cannot be written") != std::string::npos,
          "edits file: a folder that cannot be written is said - " + problem);
    fs.readOnly = false;
    fs.unreadable = file;
    check(!writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", "{\"files\":{\"add\":[\"x.c\"]}}", said, problem) && problem.find("cannot be read") != std::string::npos &&
          !fs.isFile(file + ".bad"), "edits file: one that cannot be read is neither put aside nor written over - " + problem);
    fs.unreadable.clear();
    fs.put(file, "{ not json");
    check(!readCcsEditsFrom(fs, "C:\\w\\Hello", "Hello", "ccs7", back, problem) && problem.find("is not JSON") != std::string::npos, "edits file: unreadable is said - " + problem);
    check(writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", edits, said, problem) && fs.isFile(file + ".bad") && said.find(".bad") != std::string::npos,
          "edits file: unreadable is kept as .bad, never written over - " + said);
    std::string bad;
    fs.read(file + ".bad", bad);
    equal(bad, "{ not json", "edits file: .bad holds what was there");
    check(writeCcsEditsTo(fs, "C:\\w\\Hello", "Hello", "ccs7", "{}", said, problem) && !fs.isFile(file) && said.find("taken away") != std::string::npos,
          "edits file: every change taken back, the file is taken away - " + said);
    // the planner of a .pjt reads it when the request gives none, and the request's win when it does
    Bench b;
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\spare.c");
    b.fs.put("C:\\p\\app.pjt", "; Code Composer Project File, Version 2.0\r\n[Project Settings]\r\nProjectType=Executable\r\nCPUFamily=TMS320C67XX\r\n"
             "Config=\"Debug\"\r\nConfig=\"Release\"\r\n\r\n[Source Files]\r\nSource=\"main.c\"\r\nSource=\"spare.c\"\r\n");
    Request q;
    q.project = "C:\\p\\app.pjt";
    q.configuration = "Debug";
    q.target = "box";
    // (the tests' toolchain builds no tms6747, so the plan stops after reading: its notes say what it read)
    b.fs.put("C:\\p\\.gride\\app.edits.json", "garbage");
    Plan g = Workspace::load(b.paths, b.fs, b.fs).plan(q);
    check(words(g.notes).find("app.edits.json is not JSON") != std::string::npos, "edits file: the plan of a .pjt reads it, and says one that is not JSON - " + words(g.notes));
    q.edits = "{}";
    Plan h = Workspace::load(b.paths, b.fs, b.fs).plan(q);
    check(words(h.notes).find("edits.json") == std::string::npos, "edits file: the request's edits stand before the file's");
    q.edits.clear();
    check(writeCcsEditsTo(b.fs, "C:\\p\\app.pjt", "other", "ccs3", "{\"files\":{\"add\":[\"x.c\"]}}", said, problem), "edits file: one of another name written over .bad");
    Plan o = Workspace::load(b.paths, b.fs, b.fs).plan(q);
    check(words(o.notes).find("another project (other, ccs3), not of app") != std::string::npos, "edits file: the plan takes no other project's - " + words(o.notes));
}

// 1.16, the audit's I6 and I17: the settings file read is the one Paths names - the one the outlook loaded, beside
// GRIDE.exe in a portable copy - and its "compilerOptions" bring no note
void testSettingsFile() {
    Bench b;
    b.fs.put("C:\\p\\main.c");
    b.fs.put("D:\\shared\\inc\\x.h");
    b.fs.put("C:\\elsewhere\\y.h");
    b.fs.put("C:\\u\\settings.json", "{\"includes\":[\"C:\\\\elsewhere\"]}");
    b.fs.put("D:\\portable\\settings.json", "{\"includes\":[\"D:\\\\shared\\\\inc\"],\"compilerOptions\":{\"cc.opt\":\"-O2\"}}");
    const std::string pro = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"main.c\"]}}";
    b.paths.settings = "D:\\portable\\settings.json";
    Plan portable = b.plan(pro);
    check(portable.runnable() && !portable.steps.empty(), "settings file: the plan is made: " + problemsOf(portable));
    const std::string cc = portable.steps.empty() ? std::string() : line(portable.steps.front());
    check(cc.find("D:\\shared\\inc") != std::string::npos && cc.find("elsewhere") == std::string::npos,
          "settings file: the shared include folder is the named file's: " + cc);
    const std::string notes = join(portable.notes, " | ");
    check(notes.find("compilerOptions") == std::string::npos, "settings file: its compilerOptions bring no note: " + notes);
    b.paths.settings = "C:\\u\\settings.json";
    Plan other = b.plan(pro);
    const std::string cc2 = other.steps.empty() ? std::string() : line(other.steps.front());
    check(cc2.find("elsewhere") != std::string::npos && cc2.find("D:\\shared\\inc") == std::string::npos,
          "settings file: another file named, its folder is given instead: " + cc2);
}

void testLog() {
    Bench b;
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\util.c");
    b.fs.put("C:\\p\\demo.pro", "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"]}}");
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    Request r;
    r.project = "C:\\p\\demo.pro";
    r.configuration = "Debug";
    r.target = "box";
    Plan p = w.plan(r);
    BuildLog log(w, r, p, "Test 1.0", "01-01-2026 00:00:00");
    std::string planned = log.planned();
    check(planned.find("GRIDE build   demo   Debug   box   01-01-2026 00:00:00   Test 1.0") == 0, "log: the head\n" + planned);
    check(planned.find("files         Sources: *.c -> main.c, util.c") != std::string::npos, "log: what each pattern gave");
    // one line a file on the screen (1.24): a compile and the assemble of what it wrote are one item; the kept log
    // numbers the items and has every step's line
    const std::string A = " \xE2\x86\x92 ";
    check(planned.find("main.c       cc" + A + "as\r\n      cc: chosen: ") != std::string::npos && planned.find("util.c       cc" + A + "as\r\n") != std::string::npos &&
          planned.find("demo.exe     ld\r\n") != std::string::npos && planned.find("[1/") == std::string::npos,
          "log: a file's compile and assemble are one item, each step's reason under it, no counter\n" + planned);
    check(planned.find("      cc.exe -S main.c -o obj\\Debug\\Box\\main.s") != std::string::npos, "log: a program by its name, a file from the project's folder");

    std::vector<std::string> lines = log.begin();
    check(lines.size() == 4, "log: begin gives the head");
    check(log.finished(1, 0, "util.c(3): warning: unused\r\n", 0.1).empty(), "log: a step that ends before an earlier one releases nothing");
    check(log.finished(0, 0, "", 0.2).empty(), "log: a compile waits for the assemble of what it wrote");
    lines = log.finished(2, 0, "", 0.1);
    check(lines.size() == 1 && lines[0] == "main.c       cc" + A + "as - 0 errors", "log: then the file is one line: " + join(lines, " / "));
    lines = log.finished(3, 0, "", 0.1);
    check(lines.size() == 2 && lines[0] == "util.c       cc" + A + "as - 0 errors, 1 warning" && lines[1] == "util.c(3): warning: unused",
          "log: a warning is a line of its own under its file, set in no further: " + join(lines, " / "));
    check(log.text().find("main.c       cc" + A + "as - 0 errors\r\n      cc: chosen: ") != std::string::npos && log.text().find("[1/") == std::string::npos &&
          log.text().find("      cc.exe -S main.c") != std::string::npos && log.text().find("      as.exe ") != std::string::npos,
          "log: the kept log has the screen's line, then every step's reason and command, no counter\n" + log.text());
    lines = log.finished(4, 0, "", 0.3);
    check(lines.size() == 1 && lines[0] == "demo.exe     ld - 0 errors", "log: the link, by what it writes: " + join(lines, " / "));
    lines = log.end();
    check(lines.size() == 1 && lines[0] == "Success!      out\\Debug\\Box\\demo.exe   0 errors, 1 warning   0.8 s", "log: the closing line: " + (lines.empty() ? std::string() : lines[0]));
    check(log.warnings() == 1 && log.errors() == 0, "log: the counts");
    check(b.fs.isFile("C:\\p\\obj\\Debug\\Box\\demo.build.log"), "log: kept as <project>.build.log in the object folder");
    std::string kept;
    b.fs.read("C:\\p\\obj\\Debug\\Box\\demo.build.log", kept);
    check(kept == log.text(), "log: the file is the text that was released");
    for (size_t i = 0; i < lines.size(); ++i) check(lines[i].find('[') == std::string::npos, "log: no counter on the screen");

    BuildLog second(w, r, p, "Test 1.0", "01-01-2026 00:00:01");
    second.begin();
    check(b.fs.isFile("C:\\p\\obj\\Debug\\Box\\demo.build.previous.log"), "log: the build before is kept as .build.previous.log");
    lines = second.finished(0, 1, "main.c(1): error: no\n", 0.1);
    check(lines.size() == 2 && lines[0] == "main.c       cc - 1 error" && lines[1] == "main.c(1): error: no",
          "log: a compile that failed is told at once, its tool alone: " + join(lines, " / "));
    lines = second.end();
    check(lines.size() == 3 && lines[0] == "not run       util.c       cc" + A + "as" && lines[1] == "not run       demo.exe     ld" &&
          startsWith(lines[2], "Failed!       1 error, 0 warnings"),
          "log: a failed step ends the log with the steps that were not run named: " + join(lines, " / "));
    check(second.text().find("not run       util.c       cc" + A + "as\r\n") != std::string::npos && second.text().find("[2/") == std::string::npos,
          "log: the same in the kept log, no counter\n" + second.text());
    // a compiler's three lines for a file compiled with nothing wrong - its (c) line, the file by its full name,
    // "compilation completed successfully" - are in the kept log as one line, and none on the screen
    {
        BuildLog clean(w, r, p, "Test 1.0", "t");
        clean.begin();
        check(clean.finished(0, 0, "\xC2\xA9" "2026 G. R. Akhtar - ISO C 90\r\nC:\\p\\obj\\Debug\\Box\\main.s\r\ncc: compilation completed successfully - 0 errors\r\n", 0.1).empty(),
              "log: a clean compile waits for its assemble");
        lines = clean.finished(2, 0, "", 0.1);
        check(lines.size() == 1 && lines[0] == "main.c       cc" + A + "as - 0 errors", "log: then one line: " + join(lines, " / "));
        check(clean.text().find("      cc: obj\\Debug\\Box\\main.s - 0 errors") != std::string::npos && clean.text().find("      cc: chosen: ") != std::string::npos,
              "log: the kept log has the file it wrote and the reason, as before\n" + clean.text());
        clean.finished(1, 0, "\xC2\xA9" "2026 G. R. Akhtar - ISO C 90\nutil.c(3): warning: unused\nC:\\p\\obj\\Debug\\Box\\util.s\n"
                              "cc: compilation completed successfully - 0 errors, 1 file compiled without -O because it uses 'volatile'\n", 0.1);
        lines = clean.finished(3, 0, "", 0.1);
        check(lines.size() == 2 && lines[0] == "util.c       cc" + A + "as - 0 errors, 1 warning" && lines[1] == "util.c(3): warning: unused",
              "log: what else the compiler wrote that counts is under the line: " + join(lines, " / "));
        check(clean.text().find("1 file compiled without -O because it uses 'volatile'") != std::string::npos, "log: and all it said is kept");
        check(clean.warnings() == 1 && clean.errors() == 0, "log: and is counted as it was");
        BuildLog failing(w, r, p, "Test 1.0", "t");
        failing.begin();
        lines = failing.finished(0, 1, "\xC2\xA9" "2026 G. R. Akhtar - ISO C 90\nmain.c(1): error: no\n    x = no;\n        ^\n", 0.1);
        check(lines.size() == 2 && lines[0] == "main.c       cc - 1 error" && lines[1] == "main.c(1): error: no",
              "log: a compile that failed: no banner, no source line and caret, no exit code on the screen: " + join(lines, " / "));
        check(failing.text().find("      \xC2\xA9") != std::string::npos && failing.text().find("      exit code 1") != std::string::npos &&
              failing.text().find("        ^") != std::string::npos, "log: all of it in the kept log\n" + failing.text());
        BuildLog other(w, r, p, "Test 1.0", "t");
        other.begin();
        other.finished(0, 0, "main.c\n", 0.1);
        lines = other.finished(2, 0, "", 0.1);
        check(lines.size() == 1 && other.text().find("      main.c\r\n") != std::string::npos, "log: another compiler's lines are kept: " + join(lines, " / "));
    }
    // G2 of the user trial of Setup 1.10.5: a step that failed without saying "error" - a linker's unresolved
    // symbol, a crashed compiler - is one error, and a crash is said as one
    {
        BuildLog quiet(w, r, p, "Test 1.0", "t");
        quiet.begin();
        lines = quiet.finished(0, -1073741571, "", 60.0);
        check(lines.size() == 2 && lines[1] == "main.c: error: cc crashed - a stack overflow stopped it (all it wrote is in demo.build.log)",
              "log: a step that failed saying nothing says so in a line of its own: " + join(lines, " / "));
        quiet.end();
        check(quiet.errors() == 1, "log: a step that failed saying nothing is one error");
        check(quiet.text().find("exit code -1073741571 (0xC00000FD: a stack overflow stopped the program - it crashed)") != std::string::npos,
              "log: a crash is named\n" + quiet.text());
        check(quiet.text().find("Failed!       1 error, 0 warnings") != std::string::npos, "log: and counted at the end");
        BuildLog said(w, r, p, "Test 1.0", "t");
        said.begin();
        said.finished(0, 1, "main.c(1): error: one\nmain.c(2): error: two\n", 0.1);
        said.end();
        check(said.errors() == 2, "log: a step's own errors are counted, not one more for its exit code");
    }
    // the dry run: the build as a script, and nothing touched
    {
        Fake before = b.fs;
        BuildLog dry(w, r, p, "Test 1.0", "t");
        std::string text = dry.dryRun();
        Words said = split(replaceAll(text, "\r", ""), "\n");
        check(!said.empty() && startsWith(said[0], "DRY RUN ONLY"), "dry run: the first line says so: " + (said.empty() ? std::string() : said[0]));
        check(!said.empty() && said.back() == "DRY RUN ONLY - end", "dry run: and the last");
        check(text.find("      C:\\gride\\cc.exe -S C:\\p\\main.c -o C:\\p\\obj\\Debug\\Box\\main.s -arch box -g -D_DEBUG=1\r\n") != std::string::npos,
              "dry run: a command is written whole, the program by its path and every file by its path\n" + text);
        check(text.find("as.exe C:\\p\\obj\\Debug\\Box\\util.s") != std::string::npos && text.find("ld.exe C:\\p\\obj\\Debug\\Box\\main.o") != std::string::npos,
              "dry run: compile, assemble and link are all there");
        check(text.find("folder        C:\\p") != std::string::npos && text.find("would build   C:\\p\\out\\Debug\\Box\\demo.exe") != std::string::npos,
              "dry run: the folder the commands run in, and what they would build");
        check(b.fs.files.size() == before.files.size() && b.fs.clock == before.clock, "dry run: nothing is written");
        check(dry.text().empty(), "dry run: and nothing is released as a build's log");
    }
    // commands on the screen when asked: under the file's line; off (the default), a failure shows none either
    {
        BuildLog shown(w, r, p, "Test 1.0", "t");
        shown.showCommands(true);
        shown.begin();
        shown.finished(0, 0, "", 0.1);
        std::vector<std::string> got = shown.finished(2, 0, "", 0.1);
        check(got.size() == 3 && startsWith(got[1], "      cc.exe -S main.c") && startsWith(got[2], "      as.exe "), "log: commands asked for are under the line: " + join(got, " / "));
        BuildLog quiet(w, r, p, "Test 1.0", "t");
        quiet.begin();
        got = quiet.finished(0, 2, "main.c(1): error: no\n", 0.1);
        check(got.size() == 2 && join(got, " ").find("cc.exe") == std::string::npos, "log: commands are off the screen by default, a failure's too: " + join(got, " / "));
        check(quiet.text().find("      cc.exe -S main.c") != std::string::npos, "log: and the kept text still has the command");
    }
    // the worker that ran a step, at the start of every line of it: "2> " (the user, 2026-12-24 and 2026-12-29)
    {
        BuildLog lanes(w, r, p, "Test 1.0", "t");
        lanes.begin();
        const std::string done = "\xC2\xA9" "2026 G. R. Akhtar - ISO C 90\nC:\\p\\obj\\Debug\\Box\\main.s\ncc: compilation completed successfully - 0 errors\n";
        check(lanes.finished(1, 0, done, 0.1, 2).empty() && lanes.finished(0, 0, done, 0.1, 1).empty() && lanes.finished(3, 0, "", 0.1, 2).empty(), "lanes: nothing before the first file's assemble");
        std::vector<std::string> got = lanes.finished(2, 0, "", 0.1, 1);
        check(got.size() == 2 && got[0] == "1> main.c       cc" + A + "as - 0 errors" && got[1] == "2> util.c       cc" + A + "as - 0 errors",
              "lanes: one line a file, its worker first: " + join(got, " / "));
        check(lanes.text().find("1> main.c       cc" + A + "as - 0 errors") != std::string::npos, "lanes: the kept log carries the mark too");
        BuildLog failing(w, r, p, "Test 1.0", "t");
        failing.begin();
        failing.finished(0, 0, done, 0.1, 1);
        failing.finished(2, 0, "", 0.1, 1);
        failing.finished(1, 0, done, 0.1, 2);
        got = failing.finished(3, 1, "util.s(2): error: bad\n", 0.1, 2);
        check(got.size() == 2 && got[0] == "2> util.c       cc" + A + "as - 1 error" && got[1] == "2> util.s(2): error: bad",
              "lanes: an assemble that failed, its error after the same worker: " + join(got, " / "));
        BuildLog linking(w, r, p, "Test 1.0", "t");
        linking.begin();
        linking.finished(0, 0, done, 0.1, 1);
        linking.finished(1, 0, done, 0.1, 2);
        linking.finished(2, 0, "", 0.1, 1);
        check(linking.finished(3, 0, "", 0.1, 2).size() == 1, "lanes: the second file, one line");
        got = linking.finished(4, 1, "unresolved\n", 0.1, 3);
        check(got.size() == 2 && got[0] == "3> demo.exe     ld - 1 error" && got[1] == "3> demo.exe: error: unresolved",
              "lanes: a link that did not end well carries its worker, and says what its tool said: " + join(got, " / "));
        BuildLog two(w, r, p, "Test 1.0", "t");
        two.begin();
        two.finished(0, 0, done, 0.1, 1); two.finished(1, 0, done, 0.1, 1); two.finished(2, 0, "", 0.1, 1); two.finished(3, 0, "", 0.1, 1);
        got = two.finished(4, 1, "ld: unresolved external symbol:\n  broken\n  gone\nld: note: the map says what the link had reached\n", 0.1, 1);
        check(got.size() == 3 && got[0] == "1> demo.exe     ld - 2 errors" && got[1] == "1> demo.exe: error: unresolved external symbol: broken" &&
              got[2] == "1> demo.exe: error: unresolved external symbol: gone",
              "log: a linker's list under a line ending in ':' is one error a name, its note left to the kept log: " + join(got, " / "));
        // the gate of Setup 1.10.50: a preprocessor's message is a caret line under the source line; the screen had the
        // source line alone ("main.c: error: C:\p\main.c:2: #include "cfg.h"", the reason lost) or "^ warning: ..." with
        // no file - now each is one line in the compilers' form, the column where the caret stands
        BuildLog caret(w, r, p, "Test 1.0", "t");
        caret.begin();
        got = caret.finished(0, 1, "\xC2\xA9" "2026 G. R. Akhtar - ISO C 90\nC:\\p\\main.c:1: #pragma DATA_SECTION(buf, \".far\")\n"
                                   "               ^ warning: '#pragma DATA_SECTION' is TI's\nC:\\p\\main.c:2: #include \"cfg.h\"\n"
                                   "                        ^ cannot find \"cfg.h\" - looked in C:\\p/cfg.h\n", 0.1);
        check(got.size() == 3 && got[0] == "main.c       cc - 1 error, 1 warning" && got[1] == "main.c:1:1: warning: '#pragma DATA_SECTION' is TI's" &&
              got[2] == "main.c:2:10: error: cannot find \"cfg.h\" - looked in C:\\p/cfg.h",
              "log: a preprocessor's caret line under its source line is one message, file:line:col: error: what it says: " + join(got, " / "));
        BuildLog hash(w, r, p, "Test 1.0", "t");
        hash.begin();
        got = hash.finished(0, 1, "C:\\p\\main.c:9: #error stop: here\n               ^ #error stop: here\n", 0.1);
        check(got.size() == 2 && got[0] == "main.c       cc - 1 error" && got[1] == "main.c:9:1: error: #error stop: here",
              "log: #error, the same: " + join(got, " / "));
    }
    BuildLog third(w, r, p, "Test 1.0", "t");
    third.begin();
    check(third.upToDate(0).empty(), "log: an up-to-date compile waits for its assemble too");
    lines = third.upToDate(2);
    check(lines.size() == 1 && lines[0] == "main.c       cc" + A + "as - up to date", "log: a file that was up to date says so in its place: " + (lines.empty() ? std::string() : lines[0]));
}

// which steps need to run
void testStamps() {
    Bench b;
    b.fs.put("C:\\p\\main.c"); b.fs.put("C:\\p\\util.c"); b.fs.put("C:\\p\\a.h");
    std::string pro = "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]}}";
    b.fs.put("C:\\p\\demo.pro", pro);
    Workspace w = Workspace::load(b.paths, b.fs, b.fs);
    Request r;
    r.project = "C:\\p\\demo.pro";
    r.configuration = "Debug";
    r.target = "box";
    Plan p = w.plan(r);
    check(p.steps.size() == 5, "stamps: the plan");
    if (p.steps.size() != 5) return;
    {
        Stamps s(w, r, p);
        bool none = true;
        for (int i = 0; i < 5; ++i) if (s.upToDate(i)) none = false;
        check(none, "stamps: nothing is up to date before the first build");
        for (int i = 0; i < 5; ++i) { b.fs.put(p.steps[i].outputs[0]); s.ran(i, true); }     // the build, in the plan's order
        s.save();
    }
    check(b.fs.isFile("C:\\p\\obj\\Debug\\Box\\demo.stamps"), "stamps: kept beside the objects");
    {
        Stamps s(w, r, p);
        bool all = true;
        for (int i = 0; i < 5; ++i) if (!s.upToDate(i)) all = false;
        check(all, "stamps: after a build every step is up to date");
    }
    b.fs.put("C:\\p\\util.c");                                 // one source edited
    {
        Stamps s(w, r, p);
        check(s.upToDate(0) && !s.upToDate(1), "stamps: an edited source's compile runs, the other's does not");
        b.fs.put(p.steps[1].outputs[0]); s.ran(1, true);       // util.s rewritten
        check(s.upToDate(2) && !s.upToDate(3), "stamps: then its assembly runs, the other's does not");
        b.fs.put(p.steps[3].outputs[0]); s.ran(3, true);
        check(!s.upToDate(4), "stamps: and the link");
        b.fs.put(p.steps[4].outputs[0]); s.ran(4, true);
        s.save();
    }
    b.fs.put("C:\\p\\a.h");                                    // a header edited: every compile runs
    {
        Stamps s(w, r, p);
        check(!s.upToDate(0) && !s.upToDate(1), "stamps: an edited header makes every compile run");
        for (int i = 0; i < 5; ++i) { b.fs.put(p.steps[i].outputs[0]); s.ran(i, true); }
        s.save();
    }
    b.fs.put("C:\\p\\demo.pro", "{\"name\":\"demo\",\"groups\":{\"Sources\":[\"*.c\"],\"Headers\":[\"*.h\"]},\"options\":{\"debug\":{\"cc.opt\":\"-O1\"}}}");
    Plan changed = w.plan(r);
    {
        Stamps s(w, r, changed);
        check(!s.upToDate(0) && !s.upToDate(1), "stamps: a changed Compiler Option makes every compile run");
        check(s.upToDate(2), "stamps: and by itself no assembly, whose command is the same");
    }
    b.fs.put("C:\\p\\demo.pro", pro);
    {
        Stamps s(w, r, p);
        check(s.upToDate(0), "stamps: the option put back, the compile is up to date again");
        s.ran(0, false);
        s.save();
    }
    {
        Stamps s(w, r, p);
        check(!s.upToDate(0), "stamps: a step that failed is not up to date the next time");
    }
    b.fs.files.erase(Fake::key(p.steps[4].outputs[0]));
    {
        Stamps s(w, r, p);
        check(!s.upToDate(4), "stamps: a program that is gone is linked again");
    }
    b.fs.put("C:\\p\\extra.c");                                // a file a pattern now takes
    Plan more = w.plan(r);
    {
        Stamps s(w, r, more);
        check(more.steps.size() == 7 && !s.upToDate(6), "stamps: a new file of a pattern changes the link's stamp");
    }
}

// ---- the census: Black's recorded builds against the block's plans ----

struct Recorded { std::string program; Words argv; };

std::string canon(const std::string &program, const Words &argv) {
    std::string r = lower(leaf(program));
    for (size_t i = 0; i < argv.size(); ++i) r += "\x1f" + lower(argv[i]);
    return r;
}

std::string shownLine(const std::string &c) { return replaceAll(c, "\x1f", " "); }

int census(const std::string &baseline, const std::string &examples, const std::string &tools, bool verbose) {
    FileSystem &fs = systemFileSystem();
    Paths paths = defaultPaths(tools, "Black");
    paths.userToolchain.clear();
    Workspace w = Workspace::load(paths, fs, systemEnvironment());
    std::vector<Problem> wrong = w.problems();
    for (size_t i = 0; i < wrong.size(); ++i) std::printf("%s: %s\n", wrong[i].severity.c_str(), wrong[i].text.c_str());

    Words names = fs.list(baseline);
    std::sort(names.begin(), names.end());
    int same_ = 0, fixed = 0, different = 0, skipped = 0, linkFiles = 0, linkFilesSame = 0;
    std::map<std::string, int> removedTokens, envOnlyRecorded;
    for (size_t n = 0; n < names.size(); ++n) {
        if (!endsWith(names[n], ".txt")) continue;
        std::string text;
        fs.read(combine(baseline, names[n]), text);
        Words lines = split(replaceAll(text, "\r", ""), "\n", true);
        std::string project, config, target;
        std::vector<Recorded> recorded;
        std::string writtenFile, written;
        for (size_t i = 0; i < lines.size(); ++i) {
            const std::string &l = lines[i];
            if (startsWith(l, "project:")) { size_t a = l.find('('), z = l.rfind(')'); if (a != std::string::npos && z != std::string::npos) project = l.substr(a + 1, z - a - 1); }
            else if (startsWith(l, "configuration:")) config = trim(l.substr(14));
            else if (startsWith(l, "target:")) target = trim(l.substr(7));
            else if (startsWith(l, "file written for a tool:")) writtenFile = trim(l.substr(24));
            else if (startsWith(l, "    | ")) written += l.substr(6) + "\r\n";
            else if (startsWith(l, "    |")) written += "\r\n";
        }
        if (!endsWith(project, ".pro")) { ++skipped; continue; }           // a CCS project: the design's step 8
        std::string pro = combine(parent(parent(examples)), project);      // examples\projects\x\y.pro, from the folder above examples
        std::string folder = parent(pro);
        for (size_t i = 0; i < lines.size(); ++i) {
            if (!startsWith(lines[i], "    cmd: ")) continue;
            std::string cmd = lines[i].substr(9);
            // the line is cut into words while the two folders are still tokens: a recording made in a folder with
            // no blank in its name has no quotes around a path that this machine's folder would need them for
            Words all = cutWords(cmd);
            for (size_t k = 0; k < all.size(); ++k) all[k] = replaceAll(replaceAll(all[k], "<proj>", folder), "<bin>", tidy(tools));
            if (all.empty()) continue;
            Recorded r;
            r.program = all[0];
            r.argv.assign(all.begin() + 1, all.end());
            recorded.push_back(r);
        }
        Request request;
        request.project = pro;
        request.configuration = config;
        request.target = target;
        request.action = Rebuild;
        Plan plan = w.plan(request);

        std::multiset<std::string> theirs, ours, theirsFixed;
        for (size_t i = 0; i < recorded.size(); ++i) theirs.insert(canon(recorded[i].program, recorded[i].argv));
        for (size_t i = 0; i < plan.steps.size(); ++i) ours.insert(canon(plan.steps[i].program, plan.steps[i].argv));
        // the two listed fixes: Black's invented configuration gave every project -I<project>\inc and -DDEBUG / -DNDEBUG
        std::string inc = lower("-I" + combine(folder, "inc"));
        for (size_t i = 0; i < recorded.size(); ++i) {
            Words kept;
            for (size_t k = 0; k < recorded[i].argv.size(); ++k) {
                std::string a = lower(recorded[i].argv[k]);
                if (a == inc || a == "-ddebug" || a == "-dndebug") { ++removedTokens[a == inc ? "-I<project>\\inc" : recorded[i].argv[k]]; continue; }
                kept.push_back(recorded[i].argv[k]);
            }
            theirsFixed.insert(canon(recorded[i].program, kept));
        }
        std::string verdict;
        if (ours == theirs) { ++same_; verdict = "same"; }
        else if (ours == theirsFixed) { ++fixed; verdict = "same after the listed fixes"; }
        else { ++different; verdict = "DIFFERENT"; }
        if (!writtenFile.empty()) {
            ++linkFiles;
            // the third listed fix (G5, 2026-11-25): the C6747's command file gives the program room for its
            // arguments, which sim6747 1.6 writes there - two lines Black's recording does not have
            std::string planned = plan.files.size() == 1 ? plan.files[0].second : std::string();
            bool argsFix = false;
            // the fourth (WP3.1, 2026-12-18): the stack in a memory range of its own at the bottom of the SDRAM, where
            // an overflow faults - Black wrote one flat RAM with .stack among the rest
            if (planned != written) {
                std::string flat = replaceAll(replaceAll(replaceAll(planned,
                    "/* the C6747 SDRAM: the stack alone in its bottom 16 MB (lnk6x places sections by size, not in this order), so that one that overflows runs off the memory and faults (sim6747: stack overflow below RAM); every other section above it - written by GRIDE */",
                    "/* one flat memory for the C6747 and every section in it - written by GRIDE, as White writes it */"),
                    "    STACK : origin = 0xC0000000, length = 0x01000000\r\n    RAM   : origin = 0xC1000000, length = 0x03000000\r\n",
                    "    RAM : origin = 0xC0000000, length = 0x04000000\r\n"), "    .stack       > STACK\r\n", "");
                flat = replaceAll(flat, "    .sysmem      > RAM\r\n", "    .stack       > RAM\r\n    .sysmem      > RAM\r\n");
                if (flat != planned) { argsFix = true; ++removedTokens["ti-link.cmd: .stack > STACK, at the bottom"]; planned = flat; }
            }
            if (planned != written) {
                std::string without = replaceAll(replaceAll(planned, "--args=0x1000\r\n", ""), "    .args        > RAM\r\n", "");
                if (without == written) { argsFix = true; ++removedTokens["ti-link.cmd: + --args, .args"]; planned = without; }
            }
            if (plan.files.size() == 1 && planned == written &&
                samePath(plan.files[0].first, replaceAll(writtenFile, "<proj>", folder))) {
                ++linkFilesSame;
                if (argsFix && verdict == "same") { verdict = "same after the listed fixes"; --same_; ++fixed; }
            }
            else if (verdict != "DIFFERENT") { verdict = "DIFFERENT (the written file)"; ++different; if (ours == theirs) --same_; else --fixed; }
        }
        if (verbose || startsWith(verdict, "DIFFERENT")) std::printf("%-58s %s\n", names[n].c_str(), verdict.c_str());
        if (startsWith(verdict, "DIFFERENT")) {
            for (size_t i = 0; i < plan.problems.size(); ++i) std::printf("      %s: %s\n", plan.problems[i].severity.c_str(), plan.problems[i].text.c_str());
            int shown = 0;
            for (std::multiset<std::string>::iterator it = theirsFixed.begin(); it != theirsFixed.end() && shown < 3; ++it)
                if (!ours.count(*it)) { std::printf("      Black only: %s\n", shownLine(*it).c_str()); ++shown; }
            shown = 0;
            for (std::multiset<std::string>::iterator it = ours.begin(); it != ours.end() && shown < 3; ++it)
                if (!theirsFixed.count(*it)) { std::printf("      block only: %s\n", shownLine(*it).c_str()); ++shown; }
        }
    }
    std::printf("\ncensus of Black, %d builds of .pro projects (%d of CCS projects left for step 8):\n", same_ + fixed + different, skipped);
    std::printf("  %3d  the same commands\n  %3d  the same after the listed fixes\n  %3d  different\n", same_, fixed, different);
    std::printf("  %3d of %d linker command files the same text at the same place\n", linkFilesSame, linkFiles);
    for (std::map<std::string, int>::iterator it = removedTokens.begin(); it != removedTokens.end(); ++it)
        std::printf("  fix: %-28s %s, %d times\n", it->first.c_str(), it->first.compare(0, 11, "ti-link.cmd") == 0 ? "given" : "no longer given", it->second);
    return different ? 1 : 0;
}

// every example's name lists written as patterns: does each group give the files it gave?
int patterns(const std::string &examples, const std::string &toolchain) {
    Definitions defs = definitionsIn(toolchain);
    FileSystem &fs = systemFileSystem();
    Words pros, folders(1, tidy(examples));
    for (size_t f = 0; f < folders.size(); ++f) {
        Words names = fs.list(folders[f]);
        for (size_t i = 0; i < names.size(); ++i) {
            if (names[i][names[i].size() - 1] == '\\') {
                std::string sub = names[i].substr(0, names[i].size() - 1);
                if (!same(sub, "obj") && !same(sub, "out") && !same(sub, "build")) folders.push_back(combine(folders[f], sub));
            } else if (endsWith(names[i], ".pro")) pros.push_back(combine(folders[f], names[i]));
        }
    }
    std::sort(pros.begin(), pros.end());
    int projects = 0, sameFiles = 0, differ = 0, entriesBefore = 0, entriesAfter = 0, reordered = 0, untouched = 0;
    for (size_t i = 0; i < pros.size(); ++i) {
        Project p;
        std::string why;
        if (!readProject(pros[i], fs, p, why)) { std::printf("%s: %s\n", pros[i].c_str(), why.c_str()); ++differ; continue; }
        ++projects;
        Words never;
        never.push_back(combine(p.folder, "obj")); never.push_back(combine(p.folder, "out")); never.push_back(combine(p.folder, "build"));
        Project q = p;
        q.groups = compacted(p, fs, never, defs);
        ProjectFiles before = resolveFiles(p, fs, never), after = resolveFiles(q, fs, never);
        bool ok = true, order = false, changed = false;
        for (size_t g = 0; g < p.groups.size(); ++g) {
            entriesBefore += static_cast<int>(p.groups[g].entries.size());
            entriesAfter += static_cast<int>(q.groups[g].entries.size());
            if (p.groups[g].entries != q.groups[g].entries) changed = true;
            Words a, b;
            for (size_t k = 0; k < before.files.size(); ++k) if (before.files[k].group == p.groups[g].name) a.push_back(lower(before.files[k].relative));
            for (size_t k = 0; k < after.files.size(); ++k) if (after.files[k].group == p.groups[g].name) b.push_back(lower(after.files[k].relative));
            if (a != b) order = true;
            std::sort(a.begin(), a.end());
            std::sort(b.begin(), b.end());
            if (a != b) { ok = false; std::printf("%s: group %s gives other files as patterns\n", leaf(pros[i]).c_str(), p.groups[g].name.c_str()); }
        }
        if (!ok) { ++differ; continue; }
        ++sameFiles;
        if (!changed) ++untouched;
        if (order) ++reordered;
        std::string shown;
        for (size_t g = 0; g < q.groups.size(); ++g) shown += (g ? "  " : "") + q.groups[g].name + ": " + join(q.groups[g].entries, ", ");
        std::printf("%-22s %s%s\n", leaf(pros[i]).c_str(), shown.size() > 150 ? (shown.substr(0, 150) + " ...").c_str() : shown.c_str(), order ? "   [order changes]" : "");
    }
    std::printf("\n%d projects: %d give the same files written as patterns, %d do not; %d keep their names as they are;\n"
                "%d entries become %d; in %d the order of a group's files changes (by name instead of as written)\n",
                projects, sameFiles, differ, untouched, entriesBefore, entriesAfter, reordered);
    return differ ? 1 : 0;
}

// a .pro written back with its name lists as patterns, where nothing is lost by it
int rewrite(const std::string &file, const std::string &toolchain) {
    Definitions defs = definitionsIn(toolchain);
    FileSystem &fs = systemFileSystem();
    Project p;
    std::string why, text, error;
    if (!readProject(file, fs, p, why) || !fs.read(file, text)) { std::printf("%s\n", why.c_str()); return 1; }
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    Json root = Json::parse(text, error);
    Words never;
    never.push_back(combine(p.folder, "obj")); never.push_back(combine(p.folder, "out")); never.push_back(combine(p.folder, "build"));
    std::vector<Group> groups = compacted(p, fs, never, defs);
    Json all = root.get("groups");
    if (!all.is(Json::Object)) return 0;
    for (size_t g = 0; g < groups.size(); ++g) {
        Json entries = Json::array();
        for (size_t e = 0; e < groups[g].entries.size(); ++e) entries.push(Json::fromText(groups[g].entries[e]));
        Json value = all.get(groups[g].name);
        if (value.is(Json::Object)) value.set("files", entries); else value = entries;
        all.set(groups[g].name, value);
    }
    root.set("groups", all);
    return fs.write(file, root.document()) ? 0 : 1;
}

// **1.28: Struct Member Alignment** (the user: "Yes, add it"; "struct alignment's default value would be 8"). A .pro's
// "structAlignment" is 1, 2, 4, 8 or 16 - none, or "default", is 8 - and c90 and cpp11 are given -Zp<n> where it is not 8,
// and nothing else is; the stamp follows it; another value is an error naming it, and the C6747 refuses 1, 2 and 4.
std::string compilesOf(const Plan &p, const std::string &tool) {
    Words r;
    for (size_t i = 0; i < p.steps.size(); ++i) if (p.steps[i].kind == "compile" && p.steps[i].tool == tool) r.push_back(join(p.steps[i].argv, " "));
    return join(r, " || ");
}

bool anyOtherHas(const Plan &p, const std::string &word) {
    for (size_t i = 0; i < p.steps.size(); ++i) {
        const Step &s = p.steps[i];
        if (s.kind == "compile" && (s.tool == "c90" || s.tool == "cpp11")) continue;
        for (size_t k = 0; k < s.argv.size(); ++k) if (s.argv[k].find(word) != std::string::npos) return true;
    }
    return false;
}

size_t errorsSaying(const Plan &p, const std::string &text) {
    size_t n = 0;
    for (size_t i = 0; i < p.problems.size(); ++i) if (p.problems[i].severity == "error" && p.problems[i].text.find(text) != std::string::npos) ++n;
    return n;
}

void testStructAlignment() {
    // ---- the key read: every value, "default", none, and what is none of them ----
    {
        Fake fs;
        struct { const char *json, *value, *written; } cases[] = {
            { "", "8", "" }, { ",\"structAlignment\":\"default\"", "8", "" }, { ",\"structAlignment\":\"Default\"", "8", "" },
            { ",\"structAlignment\":1", "1", "" }, { ",\"structAlignment\":2", "2", "" }, { ",\"structAlignment\":4", "4", "" },
            { ",\"structAlignment\":8", "8", "" }, { ",\"structAlignment\":16", "16", "" },
            { ",\"structAlignment\":3", "8", "3" }, { ",\"structAlignment\":32", "8", "32" }, { ",\"structAlignment\":4.5", "8", "4.5" },
            { ",\"structAlignment\":\"4\"", "8", "\"4\"" }, { ",\"structAlignment\":true", "8", "true" } };
        for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
            Project p = projectOf(fs, std::string("{\"name\":\"demo\",\"groups\":{\"Sources\":[\"a.c\"]}") + cases[i].json + "}");
            const std::string at = std::string("struct alignment: read from {") + cases[i].json + " }: ";
            equal(p.structAlignment, cases[i].value, at + "its value");
            equal(p.structAlignmentWritten, cases[i].written, at + "a value refused, as written");
            check(!contains(p.unknownKeys, "structAlignment"), at + "a key GRIDE reads");
        }
    }
    const char *values[] = { "absent", "\"default\"", "1", "2", "4", "8", "16" };
    const char *flags[] = { "", "", "-Zp1", "-Zp2", "-Zp4", "", "-Zp16" };
    for (int t = 0; t < 2; ++t) {
        const std::string target = bothTargets[t];
        const bool c6747 = target == "tms6747";
        Bench b;
        realTools(b);
        b.fs.put("C:\\gride\\shalimar.exe");
        b.fs.put("C:\\p\\c\\main.c"); b.fs.put("C:\\p\\c\\util.c"); b.fs.put("C:\\p\\c\\start.s");
        b.fs.put("C:\\p\\x\\main.cpp"); b.fs.put("C:\\p\\x\\util.c");
        for (int v = 0; v < 7; ++v) {
            const std::string key = std::string(values[v]) == "absent" ? std::string() : std::string(",\"structAlignment\":") + values[v];
            const std::string at = "struct alignment, " + target + ", " + values[v] + ": ";
            const bool refused = c6747 && (v == 2 || v == 3 || v == 4);
            b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\",\"util.c\",\"start.s\"]}" + key + "}");
            b.fs.put("C:\\p\\x\\x.pro", "{\"name\":\"x\",\"groups\":{\"Sources\":[\"main.cpp\",\"util.c\"]}" + key + "}");
            const Plan c = PlanOf::of(b, "C:\\p\\c\\c.pro", target), x = PlanOf::of(b, "C:\\p\\x\\x.pro", target);
            if (refused) {
                const std::string said = std::string("structAlignment ") + values[v] + " is not supported for the C6747: its loads are aligned only";
                check(!c.runnable() && errorsSaying(c, said) == 1 && c.problems.size() == 1, at + "c90's project: one error, \"" + said + "\" - " + problemsOf(c));
                check(!x.runnable() && errorsSaying(x, said) == 1, at + "cpp11's project: the same - " + problemsOf(x));
                check(compilesOf(c, "c90").find("-Zp") == std::string::npos, at + "and no compiler is given -Zp: " + compilesOf(c, "c90"));
                continue;
            }
            check(c.runnable() && x.runnable(), at + "the projects plan: " + problemsOf(c) + problemsOf(x));
            const std::string c90 = compilesOf(c, "c90"), cpp11 = compilesOf(x, "cpp11");
            check(!c90.empty() && !cpp11.empty() && compilesOf(x, "c90").empty(), at + "c90 compiles the C project, cpp11 the C++ one: " + c90 + " / " + cpp11);
            if (*flags[v]) {
                const std::string flag = flags[v];
                size_t count = 0;
                for (size_t i = 0; i < c.steps.size(); ++i)
                    if (c.steps[i].tool == "c90") count += std::count(c.steps[i].argv.begin(), c.steps[i].argv.end(), flag);
                check(count == 2, at + "c90 is given " + flag + ", once in each of its two commands: " + c90);
                // the C++ project's .c file too, which cpp11 compiles as C++
                for (size_t i = 0; i < x.steps.size(); ++i)
                    if (x.steps[i].kind == "compile") check(contains(x.steps[i].argv, flag), at + "each cpp11 compile, " + x.steps[i].shown + ": " + join(x.steps[i].argv, " "));
            } else check(c90.find("-Zp") == std::string::npos && cpp11.find("-Zp") == std::string::npos, at + "8 gives no -Zp: " + c90 + " / " + cpp11);
            check(!anyOtherHas(c, "-Zp") && !anyOtherHas(x, "-Zp"), at + "no assembler, linker or other step is given -Zp");
            // the dry run and the kept log have it
            Workspace w = Workspace::load(b.paths, b.fs, b.fs);
            BuildLog log(w, requestFor("C:\\p\\c\\c.pro", "Debug", target), c, "tests", "now");
            const std::string dry = log.dryRun(), planned = log.planned();
            if (*flags[v]) check(dry.find(std::string(" ") + flags[v]) != std::string::npos && planned.find(std::string(" ") + flags[v]) != std::string::npos,
                                 at + "the dry run and the kept log's commands have " + flags[v]);
            else check(dry.find("-Zp") == std::string::npos, at + "the dry run has no -Zp");
        }
        // Shalimar's compile is not told; its program's C is
        b.fs.put("C:\\p\\s\\prog.shl"); b.fs.put("C:\\p\\s\\helper.c");
        b.fs.put("C:\\p\\s\\s.pro", "{\"name\":\"s\",\"groups\":{\"Sources\":[\"prog.shl\",\"helper.c\"]},\"structAlignment\":16}");
        const Plan s = PlanOf::of(b, "C:\\p\\s\\s.pro", target);
        check(compilesOf(s, "shalimar").find("-Zp") == std::string::npos && !compilesOf(s, "shalimar").empty(),
              "struct alignment, " + target + ": shalimar is not given -Zp - " + compilesOf(s, "shalimar") + problemsOf(s));
        check(compilesOf(s, "c90").find(" -Zp16") != std::string::npos, "struct alignment, " + target + ": the Shalimar program's C file is - " + compilesOf(s, "c90"));
        // cl, selected, is not told: said in a note
        if (!c6747) {
            b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"toolchain\":\"cl\",\"groups\":{\"Sources\":[\"main.c\"]},\"structAlignment\":2}");
            const Plan cl = PlanOf::of(b, "C:\\p\\c\\c.pro", target);
            check(compilesOf(cl, "cl").find("Zp") == std::string::npos && !compilesOf(cl, "cl").empty() &&
                  PlanOf::notes(cl).find("structAlignment 2: cl is not told it - toolchain.json gives it no structAlignmentFlag") != std::string::npos,
                  "struct alignment: cl is given nothing, and the note says so - " + compilesOf(cl, "cl") + " | " + PlanOf::notes(cl));
        }
        // a value that is none of them: an error that names it
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\"]},\"structAlignment\":3}");
        const Plan bad = PlanOf::of(b, "C:\\p\\c\\c.pro", target);
        check(!bad.runnable() && errorsSaying(bad, "c.pro's \"structAlignment\" is 3, which is none of 1, 2, 4, 8 and 16") == 1,
              "struct alignment, " + target + ": 3 is refused by name - " + problemsOf(bad));
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\"]},\"structAlignment\":\"wide\"}");
        check(errorsSaying(PlanOf::of(b, "C:\\p\\c\\c.pro", target), "is \"wide\", which is none of") == 1, "struct alignment, " + target + ": and a word");
    }

    // ---- a configuration's own value, in either form, over the project's ----
    {
        Bench b;
        realTools(b);
        b.fs.put("C:\\p\\c\\main.c");
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\"]},\"structAlignment\":4,"
                                     "\"configurations\":{\"Debug|Windows\":{\"structAlignment\":2}},\"buildConfigurations\":[{\"name\":\"Release\",\"structAlignment\":1}]}");
        const std::string debug = compilesOf(PlanOf::of(b, "C:\\p\\c\\c.pro", "x86_64-windows", "Debug"), "c90");
        const std::string release = compilesOf(PlanOf::of(b, "C:\\p\\c\\c.pro", "x86_64-windows", "Release"), "c90");
        check(debug.find(" -Zp2") != std::string::npos && debug.find("-Zp4") == std::string::npos, "struct alignment: Black's configuration entry over the project's - " + debug);
        check(release.find(" -Zp1") != std::string::npos && release.find("-Zp4") == std::string::npos, "struct alignment: Grey's configuration entry over the project's - " + release);
        const std::string c6747 = compilesOf(PlanOf::of(b, "C:\\p\\c\\c.pro", "tms6747", "Debug"), "c90");
        check(c6747.empty() && errorsSaying(PlanOf::of(b, "C:\\p\\c\\c.pro", "tms6747", "Debug"), "structAlignment 4 is not supported for the C6747") == 1,
              "struct alignment: the C6747 has no entry of its own here, and the project's 4 is refused");
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\"]},\"structAlignment\":1,\"configurations\":{\"Debug|TMS320C6747\":{\"structAlignment\":\"default\"}}}");
        const Plan own = PlanOf::of(b, "C:\\p\\c\\c.pro", "tms6747", "Debug");
        check(own.runnable() && compilesOf(own, "c90").find("-Zp") == std::string::npos, "struct alignment: a C6747 entry's \"default\" is 8, over the project's 1 - " + problemsOf(own));
    }

    // ---- the up-to-date key: a change compiles every file again, and nothing else ----
    {
        Bench b;
        realTools(b);
        b.fs.put("C:\\p\\c\\main.c"); b.fs.put("C:\\p\\c\\util.c");
        const std::string pro = "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\",\"util.c\"]}";
        b.fs.put("C:\\p\\c\\c.pro", pro + "}");
        Workspace w = Workspace::load(b.paths, b.fs, b.fs);
        const Request r = requestFor("C:\\p\\c\\c.pro");
        const Plan before = w.plan(r);
        {
            Stamps s(w, r, before);
            for (size_t i = 0; i < before.steps.size(); ++i) {
                for (size_t k = 0; k < before.steps[i].outputs.size(); ++k) b.fs.put(before.steps[i].outputs[k]);
                s.ran(static_cast<int>(i), true);
            }
            s.save();
        }
        const char *same8[] = { "}", ",\"structAlignment\":8}", ",\"structAlignment\":\"default\"}" };
        for (int k = 0; k < 3; ++k) {
            b.fs.put("C:\\p\\c\\c.pro", pro + same8[k]);
            const Plan again = w.plan(r);
            Stamps s(w, r, again);
            bool all = again.steps.size() == before.steps.size();
            for (size_t i = 0; all && i < again.steps.size(); ++i) all = s.upToDate(static_cast<int>(i));
            check(all, std::string("struct alignment: up to date with ") + same8[k] + " - 8 is what was built");
        }
        b.fs.put("C:\\p\\c\\c.pro", pro + ",\"structAlignment\":1}");
        const Plan packed = w.plan(r);
        Stamps s(w, r, packed);
        int compiles = 0, stale = 0, others = 0;
        for (size_t i = 0; i < packed.steps.size(); ++i) {
            if (packed.steps[i].kind != "compile") { if (!s.upToDate(static_cast<int>(i))) ++others; continue; }
            ++compiles;
            if (!s.upToDate(static_cast<int>(i))) ++stale;
        }
        check(compiles == 2 && stale == 2, "struct alignment: 1 after 8 compiles both files again - " + std::to_string(stale) + " of " + std::to_string(compiles));
        check(others == 0, "struct alignment: their assembles and the link wait on what the compiles write - none is out of date by its own stamp");
    }

    // ---- a compiler older than the first to take -Zp is said, once (compatibility.json) ----
    {
        Bench b;
        realTools(b);
        b.fs.put("C:\\p\\c\\main.c"); b.fs.put("C:\\p\\c\\util.c");
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\",\"util.c\"]},\"structAlignment\":2}");
        b.fs.answers[Fake::key("C:\\gride\\c90.exe")] = "c90 1.39 - GRIDE's C 90 compiler";
        Plan old = PlanOf::of(b, "C:\\p\\c\\c.pro", "x86_64-windows");
        size_t warned = 0;
        for (size_t i = 0; i < old.problems.size(); ++i) if (old.problems[i].text.find("c90 1.39 does not take -Zp2") != std::string::npos) ++warned;
        check(old.runnable() && warned == 1 && problemsOf(old).find("c90 1.40 or later does (compatibility.json)") != std::string::npos,
              "struct alignment: c90 1.39 is said once, and the build goes on - " + problemsOf(old));
        b.fs.answers[Fake::key("C:\\gride\\c90.exe")] = "c90 1.40 - GRIDE's C 90 compiler";
        check(problemsOf(PlanOf::of(b, "C:\\p\\c\\c.pro", "x86_64-windows")).find("does not take") == std::string::npos, "struct alignment: c90 1.40 takes it");
        b.fs.answers[Fake::key("C:\\gride\\c90.exe")] = "c90 1.39 - GRIDE's C 90 compiler";
        b.fs.put("C:\\p\\c\\c.pro", "{\"name\":\"c\",\"groups\":{\"Sources\":[\"main.c\"]}}");
        check(problemsOf(PlanOf::of(b, "C:\\p\\c\\c.pro", "x86_64-windows")).find("does not take") == std::string::npos, "struct alignment: and 8 asks nothing of it");
    }

    // ---- written: gride-plan -patterns keeps a value, and writes none of 8 ----
    {
        const char *kept[] = { "1", "16", "8", "\"default\"" };
        for (int k = 0; k < 4; ++k) {
            Bench b;
            realTools(b);
            b.fs.put("C:\\p\\c\\a.c"); b.fs.put("C:\\p\\c\\b.c");
            b.fs.put("C:\\p\\c\\c.pro", std::string("{\"name\":\"c\",\"structAlignment\":") + kept[k] + ",\"groups\":{\"Sources\":[\"a.c\",\"b.c\"]}}");
            Workspace w = Workspace::load(b.paths, b.fs, b.fs);
            EntriesChange ch = w.writeAsPatterns("C:\\p\\c\\c.pro");
            std::string text, why;
            b.fs.read("C:\\p\\c\\c.pro", text);
            const Json root = Json::parse(text, why);
            const bool eight = k >= 2;
            check(ch.changed && root.get("groups").get("Sources").at(0).text() == "*.c", std::string("struct alignment: the .pro is rewritten (") + kept[k] + "): " + ch.note);
            if (eight) check(!root.has("structAlignment"), std::string("struct alignment: ") + kept[k] + " is not written - 8 is the default: " + text);
            else check(root.get("structAlignment").write() == kept[k], std::string("struct alignment: ") + kept[k] + " is written as it was: " + text);
            Project p;
            check(readProject("C:\\p\\c\\c.pro", b.fs, p, why) && p.structAlignment == (eight ? std::string("8") : std::string(kept[k])),
                  std::string("struct alignment: and reads back as ") + kept[k]);
        }
    }

    // ---- toolchain.json: who is told, the C6747's least, and Visual Studio's StructMemberAlignment ----
    {
        std::string error;
        const Json tc = Json::parse(builtIn("toolchain.json"), error);
        const Json &tools = tc.get("tools");
        check(tools.get("c90").get("structAlignmentFlag").text() == "-Zp$(Value)" && tools.get("cpp11").get("structAlignmentFlag").text() == "-Zp$(Value)",
              "struct alignment: toolchain.json tells c90 and cpp11 by -Zp$(Value)");
        const char *untold[] = { "shalimar", "sx", "cl", "masm", "link", "asm6x", "lnk6x", "ar6x" };
        for (size_t i = 0; i < sizeof untold / sizeof *untold; ++i)
            check(!tools.get(untold[i]).has("structAlignmentFlag"), std::string("struct alignment: toolchain.json tells ") + untold[i] + " nothing");
        check(tc.get("targets").get("tms6747").get("structAlignment").get("least").integer() == 8 &&
              tc.get("targets").get("tms6747").get("structAlignment").get("reason").text() == "its loads are aligned only" &&
              !tc.get("targets").get("x86_64-windows").has("structAlignment"), "struct alignment: the C6747 takes 8 and more, Windows any");
        const Json &map = tools.get("cl").get("projectSettings").get("StructMemberAlignment");
        const char *vs[][2] = { { "Default", "" }, { "1Byte", "/Zp1" }, { "2Bytes", "/Zp2" }, { "4Bytes", "/Zp4" }, { "8Bytes", "/Zp8" }, { "16Bytes", "/Zp16" } };
        check(map.size() == 6, "struct alignment: StructMemberAlignment has Visual Studio's six values");
        for (size_t i = 0; i < 6; ++i)
            check(map.has(vs[i][0]) && map.get(vs[i][0]).text("?") == vs[i][1], std::string("struct alignment: StructMemberAlignment ") + vs[i][0] + " -> \"" + vs[i][1] + "\"");
        const Json rules = Json::parse(builtIn("compatibility.json"), error);
        check(rules.get("tools").get("c90").get("has").get("compile-switches").get("1.40").integer() == 2 &&
              rules.get("tools").get("cpp11").get("has").get("compile-switches").get("2.18").integer() == 2,
              "struct alignment: compatibility.json says c90 1.40 and cpp11 2.18 take compile 1.28's -Zp");
    }
}

}

// **1.29: sx beside shalimar** - a project or a group that names sx is compiled by it, every other by shalimar, and both
// link the one shmrt, which sx asks more of.
void testSx() {
    const char *runtimes[][2] = { { "tms6747", "C:\\gride\\lib\\tms6747\\shmrt6x.lib" }, { "x86_64-windows", "C:\\gride\\lib\\x86_64-windows\\shmrt.lib" } };
    for (int t = 0; t < 2; ++t) {
        const std::string target = runtimes[t][0], runtime = runtimes[t][1], at = "sx, " + target + ": ";
        const Definitions defs = definitionsOf(builtIn("toolchain.json"));
        const TargetDef *machine = defs.target(target);
        const ToolDef *own = machine ? defs.toolFor(*machine, "sxCompiler") : 0, *first = machine ? defs.toolFor(*machine, "shalimarCompiler") : 0;
        check(own && own->name == "sx" && first && first->name == "shalimar", at + "a role of its own beside shalimar's, so an outlook does not take one for the other");
        Bench b;
        realTools(b);
        b.fs.put("C:\\gride\\shalimar.exe"); b.fs.put("C:\\gride\\sx.exe");
        b.fs.put(runtime, std::string("\0shmrt 2.2 - the Shalimar run-time library\0", 44));
        b.fs.answers[Fake::key("C:\\gride\\shalimar.exe")] = "shalimar 2.0 - the Shalimar language compiler";
        b.fs.answers[Fake::key("C:\\gride\\sx.exe")] = "sx 2.3 - the Shalimar language compiler";
        b.fs.put("C:\\p\\prog.shl"); b.fs.put("C:\\p\\helper.c");
        const std::string groups = "\"groups\":{\"Sources\":[\"prog.shl\",\"helper.c\"]}}";
        const char *words[][2] = { { "", "shalimar" }, { "\"toolchain\":\"auto\",", "shalimar" }, { "\"toolchain\":\"shalimar\",", "shalimar" }, { "\"toolchain\":\"sx\",", "sx" } };
        std::string links[4];
        for (int i = 0; i < 4; ++i) {
            const Plan p = b.plan("{\"name\":\"s\"," + std::string(words[i][0]) + groups, "Release", target);
            const std::string chosen = words[i][1], other = chosen == "sx" ? "shalimar" : "sx", mine = compilesOf(p, chosen);
            check(p.runnable() && mine.find("prog.shl") != std::string::npos && compilesOf(p, other).empty(), at + "a project saying {" + words[i][0] + "} is " + chosen + "'s - " + problemsOf(p));
            check(mine.find("--target=" + target) != std::string::npos && compilesOf(p, "c90").find("helper.c") != std::string::npos, at + "told its target, and the C goes to c90 - " + mine);
            check(join(p.notes, " | ").find("do not go together") == std::string::npos, at + "goes with shmrt 2.2 - " + join(p.notes, " | "));
            const Step *link = stepOf(p, "link");
            links[i] = link ? join(link->argv, " ") : std::string();
            check(links[i].find("shmrt") != std::string::npos && links[i] == links[0], at + "the same link, with the one runtime - " + links[i]);
        }
        const Plan group = b.plan("{\"name\":\"s\",\"groups\":{\"Sources\":{\"toolchain\":\"sx\",\"files\":[\"prog.shl\"]}}}", "Release", target);
        check(group.runnable() && compilesOf(group, "sx").find("prog.shl") != std::string::npos, at + "a group may name it - " + problemsOf(group));
        // the runtime of an earlier installation: shalimar goes with it, sx does not
        b.fs.put(runtime, std::string("\0shmrt 2.1 - the Shalimar run-time library\0", 44));
        const std::string last = join(b.plan("{\"name\":\"s\",\"toolchain\":\"sx\"," + groups, "Release", target).notes, " | ");
        check(last.find("sx 2.3 and shmrt 2.1 do not go together") != std::string::npos, at + "sx 2.3 does not go with shmrt 2.1 - " + last);
        b.fs.put(runtime, std::string("\0shmrt 2.0 - the Shalimar run-time library\0", 44));
        const std::string old = join(b.plan("{\"name\":\"s\"," + groups, "Release", target).notes, " | "),
                          sx = join(b.plan("{\"name\":\"s\",\"toolchain\":\"sx\"," + groups, "Release", target).notes, " | ");
        check(old.find("do not go together") == std::string::npos, at + "shalimar 2.0 goes with shmrt 2.0 - " + old);
        check(sx.find("sx 2.3 and shmrt 2.0 do not go together") != std::string::npos, at + "sx 2.3 does not - " + sx);
        b.fs.remove("C:\\gride\\sx.exe");
        const Plan none = b.plan("{\"name\":\"s\",\"toolchain\":\"sx\"," + groups, "Release", target);
        check(!none.runnable() && problemsOf(none).find("sx") != std::string::npos && compilesOf(none, "shalimar").empty(), at + "a project naming it where it is not installed is stopped - " + problemsOf(none));
    }
}

int main(int argc, char **argv) {
    if (argc >= 4 && std::strcmp(argv[1], "rewrite") == 0) return rewrite(argv[2], argv[3]);
    if (argc >= 5 && std::strcmp(argv[1], "census") == 0) return census(argv[2], argv[3], argv[4], argc > 5);
    if (argc >= 4 && std::strcmp(argv[1], "patterns") == 0) return patterns(argv[2], argv[3]);
    testWords();
    testFill();
    testPaths();
    testMerge();
    testSettings();
    testPatterns();
    testCAsCpp();
    testCcs3();
    testEntries();
    testEntriesHeld();
    testPlan();
    testOneCompiler();
    testSelectedCompiler();
    testAnyCompilerTakesAssembly();
    testShalimarCallsC();
    testBareLibraries();
    testUnlisted();
    testNamesAndCppRule();
    testLog();
    testToolContract();
    testOptionNames();
    testInterfaces();
    testJsonPlaces();
    testBuiltIn();
    testProjectKeys();
    testReferencesRead();
    testLibraryWindows();
    testLibraryC6747();
    testGraphShape();
    testGraphCycle();
    testGraphProblems();
    testReferenceLinks();
    testReferenceProgram();
    testReferenceNotBuilt();
    testExportsDefault();
    testReferenceHeaders();
    testSharedFolders();
    testPrebuilt();
    testLibrariesMissing();
    testRelink();
    testGrws();
    testSettingsFile();
    testCcsEdits();
    testCcsEditsFile();
    testStamps();
    testStructAlignment();
    testSx();
    std::printf("%d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
