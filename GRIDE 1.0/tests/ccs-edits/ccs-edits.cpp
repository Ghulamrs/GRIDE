// White's changes to a CCS project, without a window (the review of 2026-12-17; the file beside the project,
// 2026-12-18): kept in <folder>\.gride\edits.json, which the block reads and writes for the three outlooks - no file
// while nothing is changed, the file taken away when everything is changed back, nothing written when nothing
// changed; with the .gride folder made unwritable the change is still in effect, said NOT kept with the path tried,
// carried over the reload before a build, and written by the next change once the folder can be written; a file
// there that cannot be taken is said at open, CCS's own values stand, and the next write keeps it as edits.json.bad.
// Which devices are read (2026-12-23): copies of Hello named for an OMAP-L137 and an OMAP-L138, whose DSP is a C674x,
// load where each configuration stores the core 6740, and where one stores none (built for -mv6740, with a note -
// 2026-12-24: such a project was refused). Read on (2026-12-24, as Black and Grey): another core, another C6000
// device, another family, COFF (.ccsproject's or a configuration's), the COFF ABI and big endian were refusals; each
// project now loads, says each in a line of its own with what is built instead, and is built with GRIDE's flags -
// the same as the plain copy's. Only a .cproject with no configuration at all is still refused. A library the project
// names whose first object is not TI ELF - a COFF one, which lnk6x refuses - is said at open in Black's words (1.10.48).
// run.cmd builds this against White's sources and runs it on a copy of examples\projects\ccs\Hello with APPDATA and
// USERPROFILE in a folder under %TEMP%, so the user's own settings.json is neither read nor written.
//   ccs-edits.exe <the copy of Hello> <that folder's settings.json>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <windows.h>
#include "compile.h"
#include "path.h"
#include "project.h"
#include "settings.h"
#include "workspace.h"
using namespace editor;
static int checks = 0, failed = 0;
static void check(bool ok, const std::string& what) { ++checks; if (!ok) ++failed; std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str()); }
static std::string joined(const std::vector<std::string>& v) { std::string s; for (size_t i = 0; i < v.size(); ++i) s += (i ? ";" : "") + v[i]; return s; }
static std::string slurp(const std::string& f) { std::string t; FILE* in = std::fopen(f.c_str(), "rb"); if (!in) return t; char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, in)) > 0) t.append(b, n); std::fclose(in); return t; }
static void spill(const std::string& f, const std::string& text) { FILE* out = std::fopen(f.c_str(), "wb"); if (out) { std::fwrite(text.data(), 1, text.size(), out); std::fclose(out); } }
static bool exists(const std::string& f) { return GetFileAttributesA(f.c_str()) != INVALID_FILE_ATTRIBUTES; }
static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }
// the .gride folder made unwritable for this user - its files can still be read, none written or made - and writable
// again (run.cmd takes the denial away as well). Not W or D: denied on a file, either keeps it from being read too.
static void lock(const std::string& dir, bool on) {
    const std::string command = on ? "icacls \"" + dir + "\" /deny \"%USERNAME%:(OI)(CI)(WD,AD,DC)\" >nul"
                                   : "icacls \"" + dir + "\" /remove:d \"%USERNAME%\" /t >nul";
    std::system(command.c_str());
}
// A copy of the project beside it, named for another device: .ccsproject's deviceVariant is `device`, and the core
// each configuration stores (compilerID.SILICON_VERSION, Debug's first in the file) is `debug` and `release` - ""
// takes the option out, as a configuration left at CCS's default has none.
static std::string copyFor(const std::string& folder, const std::string& name, const std::string& device, const std::string& debug, const std::string& release) {
    const std::string to = folder + "\\..\\" + name, was = "TMS320C67XX.TMS320C6747";
    CreateDirectoryA(to.c_str(), 0);
    WIN32_FIND_DATAA found;
    HANDLE all = FindFirstFileA((folder + "\\*").c_str(), &found);
    if (all != INVALID_HANDLE_VALUE) {
        do {
            if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) CopyFileA((folder + "\\" + found.cFileName).c_str(), (to + "\\" + found.cFileName).c_str(), FALSE);
        } while (FindNextFileA(all, &found));
        FindClose(all);
    }
    std::string text = slurp(to + "\\.ccsproject");
    if (has(text, was)) text.replace(text.find(was), was.size(), device);
    spill(to + "\\.ccsproject", text);
    text = slurp(to + "\\.cproject");
    const std::string cores[2] = { debug, release };
    size_t from = 0;
    for (int i = 0; i < 2; ++i) {
        const size_t id = text.find("compilerID.SILICON_VERSION.", from);
        const size_t open = id == std::string::npos ? id : text.rfind("<option", id), close = id == std::string::npos ? id : text.find("/>", id);
        if (open == std::string::npos || close == std::string::npos) break;
        const size_t value = text.find("value=\"6740\"", id);
        if (cores[i].empty()) { text.erase(open, close + 2 - open); from = open; }
        else { if (value < close) text.replace(value + 7, 4, cores[i]); from = close; }
    }
    spill(to + "\\.cproject", text);
    return to;
}
// An ar archive of the members given, name (as the header spells it) and bytes, each padded to an even length.
static std::string archive(const std::vector<std::pair<std::string, std::string> >& members) {
    std::string out = "!<arch>\n";
    for (size_t i = 0; i < members.size(); ++i) {
        char header[61];
        std::snprintf(header, sizeof header, "%-16s%-12s%-6s%-6s%-8s%-10u`\n", members[i].first.c_str(), "0", "0", "0", "644",
                      static_cast<unsigned>(members[i].second.size()));
        out.append(header, 60);
        out += members[i].second;
        if (members[i].second.size() & 1) out += '\n';
    }
    return out;
}
// `from` replaced by `to` wherever it stands in one file of a copy
static void replaced(const std::string& file, const std::string& from, const std::string& to) {
    std::string text = slurp(file);
    for (size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + to.size())) text.replace(at, from.size(), to);
    spill(file, text);
}
// `option` put before each configuration's SILICON_VERSION option - one per configuration, in the compiler
static void beforeCore(const std::string& file, const std::string& option) {
    std::string text = slurp(file);
    for (size_t at = text.find("compilerID.SILICON_VERSION."); at != std::string::npos; at = text.find("compilerID.SILICON_VERSION.", at + option.size() + 1)) {
        const size_t open = text.rfind("<option", at);
        text.insert(open, option);
        at += option.size();
    }
    spill(file, text);
}
// what GRIDE reads on past - in the reading, and as the Console's lines at open
static std::string readOn(const Project& p) { return p.isCcs() ? joined(p.ccsReading().readOn) : std::string(); }
static std::string flags(const Project& p, Configuration c) { return options::flags(p.compilerOptions(), ToolCxx1, c, "tms6747"); }
// ---- the console of a CCS project's build (Setup 1.10.50) ----
// White builds a CCS project with its own planner (bridge.cpp, whyNotBlock), and that planner prints the console
// compile.dll's builds print: one line a file, its tools joined by the arrow, its errors and warnings under it after the
// worker that ran it, "not run" for what the build did not reach, no [n/m], no banner, no command line, and the last
// line Success! or Failed!. Run by run.cmd with GRIDE's tools beside a copy of this program:
//   ccs-edits.exe --builds <a folder holding copies of Hello and MathLib>
static std::vector<std::string> linesOf(const std::string& text) {
    std::vector<std::string> r;
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string l = text.substr(at, end - at);
        if (!l.empty() && l[l.size() - 1] == '\r') l.resize(l.size() - 1);
        r.push_back(l);
        at = end + 1;
    }
    return r;
}
static bool anyLine(const std::string& text, bool (*ok)(const std::string&)) {
    const std::vector<std::string> all = linesOf(text);
    for (size_t i = 0; i < all.size(); ++i) if (ok(all[i])) return true;
    return false;
}
static bool startsWith(const std::string& s, const std::string& head) { return s.compare(0, head.size(), head) == 0; }
static bool counter(const std::string& l) { return l.size() > 3 && l[0] == '[' && l.find('/') != std::string::npos && l.find("] ") != std::string::npos && l[1] >= '0' && l[1] <= '9'; }
static bool banner(const std::string& l) { return has(l, "\xC2\xA9") || has(l, "G. R. Akhtar"); }
static bool commandLine(const std::string& l) { return has(l, ".exe\" ") || startsWith(l, "$ ") || startsWith(l, "> "); }
static bool caret(const std::string& l) { const size_t at = l.find_first_not_of(' '); return at != std::string::npos && at > 0 && l[at] == '^'; }

struct Built6 { Built made; std::string console; };
static Built6 buildCcs(const std::string& folder, const std::string& arch, Configuration config, bool emulating = false) {
    Built6 r;
    Project p; std::string error, why;
    if (!p.load(folder, error)) { r.console = "not loaded: " + error; return r; }
    std::vector<Part> parts;
    if (!p.targetParts(parts, why)) { r.console = "no parts: " + why; return r; }
    Toolchain tool;
    tool.cc1 = path::besideProgram("c90.exe");
    tool.cxx1 = path::besideProgram("cpp11.exe");
    tool.shc = path::besideProgram("shalimar.exe");
    tool.include = settings::includeDir();
    tool.lib = settings::libDir();
    tool.includes = p.absoluteIncludes();
    tool.libraries = p.absoluteLibraries();
    tool.tiLink = p.tiLink(config);
    tool.emulateOnly = p.emulateOnly();
    tool.emulating = emulating;
    BuildScope scope;
    r.made = buildParts(tool, parts, arch, config, p.targetProgram());
    r.console = r.made.output;
    std::printf("---- %s %s %s\n%s---- end\n", path::filename(folder).c_str(), arch.c_str(), config == ConfigDebug ? "Debug" : "Release",
                r.console.c_str());
    return r;
}
// what every build's console keeps to
static void shapeOf(const std::string& what, const std::string& console) {
    check(!anyLine(console, counter), what + ": no [n/m]");
    check(!anyLine(console, banner), what + ": no banner");
    check(!anyLine(console, commandLine), what + ": no command line - White shows none");
    check(!anyLine(console, caret), what + ": no source line and caret");
}
static std::string lastLine(const std::string& console) {
    std::vector<std::string> all = linesOf(console);
    while (!all.empty() && all.back().empty()) all.pop_back();
    // the native tools' question, where nothing can ask, follows the build's own last line
    while (!all.empty() && (has(all.back(), "nothing here can ask") || has(all.back(), "is not on this machine") ||
                            has(all.back(), "are not on this machine"))) all.pop_back();
    return all.empty() ? std::string() : all.back();
}
static void rewrite(const std::string& file, const std::string& text) { spill(file, text); }
static void retitle(const std::string& folder, const std::string& from, const std::string& to) {
    std::string text = slurp(folder + "\\.project");
    const std::string was = "<name>" + from + "</name>";
    if (has(text, was)) text.replace(text.find(was), was.size(), "<name>" + to + "</name>");
    spill(folder + "\\.project", text);
}

// **Struct member alignment** (2026-12-30): a .pro's "structAlignment" - 1, 2, 4, 8 or 16 bytes, 8 the default and no
// key - read, kept as written, and given to c90 and cpp11 as -Zp<n> by White's own planner where it is not 8.
static void putPro(const std::string& dir, const std::string& name, const std::string& extra, const std::string& sources) {
    CreateDirectoryA(dir.c_str(), 0);
    spill(dir + "\\" + name + ".pro", "{\n  \"name\": \"" + name + "\",\n  \"groups\": {\n    \"Sources\": [\"" + sources + "\"]\n  },\n"
          "  \"build\": {\n    \"target\": \"" + name + "\",\n    \"groups\": [\"Sources\"]\n  },\n  \"toolchain\": \"auto\"" + extra + "\n}\n");
}
static int alignmentOf(const std::string& pro) {
    Project p; std::string error;
    return p.load(pro, error) ? p.structAlignment() : -1;
}
static void packingModel(const std::string& dir) {
    CreateDirectoryA(dir.c_str(), 0);
    const std::string pro = dir + "\\pack.pro";
    std::string error;
    // no key: 8, and a save writes none; another key the .pro has stays
    putPro(dir, "pack", ",\n  \"kept\": \"as written\"", "*.c");
    {
        Project p;
        check(p.load(pro, error) && p.structAlignment() == 8, "struct alignment: a .pro without the key is 8 bytes: " + error);
        check(p.save(error) && !has(slurp(pro), "structAlignment") && has(slurp(pro), "\"kept\""),
              "struct alignment: saved at 8, the .pro has no key and keeps its others: " + slurp(pro));
        p.setStructAlignment(4);
        check(p.save(error) && has(slurp(pro), "\"structAlignment\": 4") && has(slurp(pro), "\"kept\""),
              "struct alignment: 4 is written as \"structAlignment\": 4: " + slurp(pro));
    }
    check(alignmentOf(pro) == 4, "struct alignment: read back, 4");
    {
        Project p;
        p.load(pro, error);
        p.setStructAlignment(8);
        check(p.save(error) && !has(slurp(pro), "structAlignment"), "struct alignment: 8 chosen again takes the key away: " + slurp(pro));
    }
    // a value other outlooks or the user wrote: kept on a save that does not change it
    putPro(dir, "pack", ",\n  \"structAlignment\": 16", "*.c");
    {
        Project p;
        check(p.load(pro, error) && p.structAlignment() == 16, "struct alignment: 16 is read");
        check(p.save(error) && has(slurp(pro), "\"structAlignment\": 16"), "struct alignment: kept on write: " + slurp(pro));
    }
    putPro(dir, "pack", ",\n  \"structAlignment\": \"2\"", "*.c");
    {
        // a number written as text is none of the values, as compile.dll reads it (2026-12-31: it was 2 here)
        Project p;
        check(p.load(pro, error) && p.structAlignment() == 8 &&
                  p.structAlignmentProblem() == "pack.pro's \"structAlignment\" is \"2\", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)",
              "struct alignment: \"2\" as text is refused in compile.dll's words: " + p.structAlignmentProblem());
    }
    putPro(dir, "pack", ",\n  \"structAlignment\": \"default\"", "*.c");
    {
        Project p;
        check(p.load(pro, error) && p.structAlignment() == 8, "struct alignment: \"default\" is 8 bytes");
        check(p.save(error) && !has(slurp(pro), "structAlignment"), "struct alignment: \"default\" is never written back: " + slurp(pro));
    }
    putPro(dir, "pack", ",\n  \"structAlignment\": 3", "*.c");
    {
        Project p;
        check(p.load(pro, error) && p.structAlignment() == 8, "struct alignment: 3 is none of the values - built as 8");
        check(p.save(error) && has(slurp(pro), "\"structAlignment\": 3"), "struct alignment: and left in the .pro as written: " + slurp(pro));
    }
    check(!Project::isStructAlignment(0) && !Project::isStructAlignment(32) && Project::isStructAlignment(16), "struct alignment: 1 2 4 8 16 only");

    // the flags: c90's and cpp11's -Zp<n>, nothing to cl or shalimar, nothing for 8
    Toolchain tool;
    tool.structAlignment = 4;
    check(packingFlag(tool, ToolCc1) == " -Zp4" && packingFlag(tool, ToolCxx1) == " -Zp4", "struct alignment: c90 and cpp11 are given -Zp4");
    check(packingFlag(tool, ToolMsvc).empty() && packingFlag(tool, ToolShc).empty() && packingFlag(tool, ToolCxx).empty(),
          "struct alignment: cl, shalimar and the host's c++ are given nothing");
    check(has(configFlags(tool, ToolCc1, ConfigDebug, "x86_64-windows"), " -Zp4") && !has(configFlags(tool, ToolMsvc, ConfigDebug, "x86_64-windows"), "Zp"),
          "struct alignment: in c90's configuration flags, not cl's: " + configFlags(tool, ToolCc1, ConfigDebug, "x86_64-windows"));
    const std::string shown = shownCommand(tool, ToolCc1, "main.c", LangC, "x86_64-windows", ConfigDebug);
    check(has(shown, " -Zp4"), "struct alignment: c90's command: " + shown);
    check(has(shownCommand(tool, ToolCxx1, "main.cpp", LangCpp, "x86_64-windows", ConfigRelease), " -Zp4"), "struct alignment: cpp11's command has -Zp4");
    check(packingRefusal(tool, ToolCc1, "tms6747") == "structAlignment 4 is not supported for the C6747: its loads are aligned only" &&
              packingRefusal(tool, ToolCc1, "x86_64-windows").empty(), "struct alignment: 4 refused for the C6747 only");
    tool.structAlignment = 16;
    check(packingRefusal(tool, ToolCxx1, "tms6747").empty() && has(configFlags(tool, ToolCxx1, ConfigDebug, "tms6747"), " -Zp16"),
          "struct alignment: 16 for the C6747 is given");
    tool.structAlignment = 8;
    check(packingFlag(tool, ToolCc1).empty() && !has(configFlags(tool, ToolCc1, ConfigDebug, "x86_64-windows"), "Zp") &&
              packingRefusal(tool, ToolCc1, "tms6747").empty(), "struct alignment: 8, the default, is no flag");
}
// White's own planner on a .pro of one file: what it ran, from what it told (a failed step's command line is kept there)
static Built packedBuild(const std::string& dir, const std::string& source, const std::string& text, const std::string& extra,
                         const std::string& arch, Configuration config) {
    for (const char* old : { "main.c", "main.cpp" }) DeleteFileA((dir + "\\" + old).c_str());
    putPro(dir, "pack", extra, source);
    spill(dir + "\\" + source, text);
    Built made;
    Project p; std::string error, why;
    if (!p.load(dir + "\\pack.pro", error)) { made.output = "not loaded: " + error; return made; }
    std::vector<Part> parts;
    if (!p.targetParts(parts, why)) { made.output = "no parts: " + why; return made; }
    Toolchain tool;
    tool.cc1 = path::besideProgram("c90.exe");
    tool.cxx1 = path::besideProgram("cpp11.exe");
    tool.shc = path::besideProgram("shalimar.exe");
    tool.include = settings::includeDir();
    tool.lib = settings::libDir();
    tool.structAlignment = p.structAlignment();     // as bridge.cpp's toolFrom gives it
    tool.structAlignmentProblem = p.structAlignmentProblem();
    BuildScope scope;
    made = buildParts(tool, parts, arch, config, p.targetProgram());
    return made;
}
static std::string commandOf(const std::string& told, const std::string& tool) {
    const std::vector<std::string> all = linesOf(told);
    for (size_t i = 0; i < all.size(); ++i)
        if (startsWith(all[i], "> ") && has(all[i], tool)) return all[i];
    return std::string();
}
static void packingBuilds(const std::string& root) {
    const std::string dir = root + "\\packing";
    const std::string good = "#include <stdio.h>\nstruct s { char c; int i; };\nint main(void) { printf(\"%d\\n\", (int)sizeof(struct s)); return 0; }\n";
    // the commands are what is checked - the tools here may not know -Zp yet: the source fails, and the planner keeps
    // the failed step's command line among what it told
    const std::string bad = "int main(void) { return undeclared_name; }\n";
    Built b = packedBuild(dir, "main.c", good, "", "x86_64-windows", ConfigDebug);
    check(b.ok, "struct alignment: a default build (no key) builds:\n" + b.output);
    b = packedBuild(dir, "main.c", bad, ",\n  \"structAlignment\": 8", "x86_64-windows", ConfigDebug);
    check(!commandOf(b.told, "c90").empty() && !has(commandOf(b.told, "c90"), "Zp"), "struct alignment: 8 gives c90 no -Zp: " + commandOf(b.told, "c90"));
    b = packedBuild(dir, "main.c", bad, ",\n  \"structAlignment\": 4", "x86_64-windows", ConfigDebug);
    std::printf("c90's command (structAlignment 4): %s\n", commandOf(b.told, "c90").c_str());
    check(has(commandOf(b.told, "c90"), " -Zp4"), "struct alignment: White's own planner gives c90 -Zp4: " + commandOf(b.told, "c90"));
    b = packedBuild(dir, "main.cpp", bad, ",\n  \"structAlignment\": 4", "x86_64-windows", ConfigRelease);
    std::printf("cpp11's command (structAlignment 4): %s\n", commandOf(b.told, "cpp11").c_str());
    check(has(commandOf(b.told, "cpp11"), " -Zp4"), "struct alignment: and cpp11 -Zp4: " + commandOf(b.told, "cpp11"));
    b = packedBuild(dir, "main.c", bad, ",\n  \"structAlignment\": 16", "tms6747", ConfigDebug);
    std::printf("c90's command (C6747, structAlignment 16): %s\n", commandOf(b.told, "c90").c_str());
    check(has(commandOf(b.told, "c90"), "-arch tms6747") && has(commandOf(b.told, "c90"), " -Zp16"),
          "struct alignment: the C6747's c90 is given -Zp16: " + commandOf(b.told, "c90"));
    b = packedBuild(dir, "main.c", good, ",\n  \"structAlignment\": 4", "tms6747", ConfigDebug);
    check(!b.ok && has(b.output, "structAlignment 4 is not supported for the C6747: its loads are aligned only") && !has(b.output, "c90 \xE2\x86\x92"),
          "struct alignment: 4 for the C6747 is the plan error, and nothing is compiled:\n" + b.output);
    // a value that is none of 1 2 4 8 16, and a number written as text: refused as compile.dll refuses them, in its words,
    // nothing compiled (2026-12-31; White's own planner built with 8 and said nothing)
    for (const char* v : { "3", "\"4\"" }) {
        b = packedBuild(dir, "main.c", good, std::string(",\n  \"structAlignment\": ") + v, "x86_64-windows", ConfigDebug);
        const std::string want = std::string("pack.pro's \"structAlignment\" is ") + v + ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)";
        check(!b.ok && has(b.output, want) && !has(b.output, "c90 \xE2\x86\x92"),
              std::string("struct alignment: White's own planner refuses ") + v + ", nothing compiled:\n" + b.output);
    }
}

static int builds(const std::string& root) {
    const std::string bank = root + "\\c-bank", lib = root + "\\MathLib", timer = root + "\\Timer";
    if (!exists(path::besideProgram("c90.exe"))) { std::printf("GRIDE's tools are not beside %s\n", path::programDirectory().c_str()); return 2; }
    // Hello made the two-file project of the user's report: account.c and main.c
    DeleteFileA((bank + "\\hello.c").c_str());
    retitle(bank, "Hello", "c-bank");
    rewrite(bank + "\\account.c", "int balance(int opening, int paid)\n{\n    return opening + paid;\n}\n");
    const std::string goodMain = "#include <stdio.h>\n\nint balance(int opening, int paid);\n\nint main(void)\n{\n    printf(\"%d\\n\", balance(100, 20));\n    return 0;\n}\n";
    rewrite(bank + "\\main.c", goodMain);

    const char* const arches[2] = { "x86_64-windows", "tms6747" };
    for (int a = 0; a < 2; ++a) {
        const std::string arch = arches[a], on = arch == "tms6747" ? " (C6747)" : " (Windows)";
        const std::string linker = arch == "tms6747" ? "lnk6x" : "link", assembler = arch == "tms6747" ? "asm6x" : "masm";
        const std::string program = arch == "tms6747" ? "c-bank.out" : "c-bank.exe";
        const std::string arrow = " \xE2\x86\x92 ";

        // a clean build
        rewrite(bank + "\\main.c", goodMain);
        Built6 b = buildCcs(bank, arch, ConfigDebug);
        const std::string& c = b.console;
        shapeOf("clean" + on, c);
        check(b.made.ok, "clean" + on + ": built");
        check(anyLine(c, [](const std::string& l) { return l.size() > 3 && l[0] >= '1' && l[0] <= '9' && has(l, "> account.c    c90"); }) &&
                  has(c, "account.c    c90" + arrow + assembler + " - 0 errors") && has(c, "main.c       c90" + arrow + assembler + " - 0 errors"),
              "clean" + on + ": one line a file, the worker first, c90" + arrow + assembler);
        check(has(c, "1> " + program + "   " + linker + " - 0 errors"), "clean" + on + ": the link one line by the file it writes, worker 1");
        // (the Windows link may warn: GRIDE's runtime's LNK4210 - the count says so)
        check(startsWith(lastLine(c), "Success!      ") && has(lastLine(c), program + "   0 errors, ") &&
                  lastLine(c).substr(lastLine(c).size() - 2) == " s", "clean" + on + ": the last line is Success!: " + lastLine(c));

        // a compile error: the error line after the worker, main.c not built, the link not run
        rewrite(bank + "\\main.c", "#include <stdio.h>\n\nint main(void)\n{\n    printf(\"%d\\n\", undeclared_name);\n    return 0;\n}\n");
        b = buildCcs(bank, arch, ConfigDebug);
        shapeOf("compile error" + on, b.console);
        check(!b.made.ok && b.made.diag.present && path::filename(b.made.diag.file) == "main.c" && b.made.diag.line == 5,
              "compile error" + on + ": the build failed at main.c:5: " + b.made.diag.file + ":" + std::to_string(b.made.diag.line));
        check(has(b.console, "main.c       c90 - 1 error") && anyLine(b.console, [](const std::string& l) {
                  return l.size() > 3 && l[0] >= '1' && l[0] <= '9' && has(l, "> ") && has(l, "main.c:5:") && has(l, ": error: ") && has(l, "undeclared_name"); }),
              "compile error" + on + ": main.c's line with only the tool that ran, and the error under it after the worker");
        check(has(b.console, "not run       " + program + "   " + linker), "compile error" + on + ": the link is not run");
        check(startsWith(lastLine(b.console), "Failed!       1 error, 0 warnings   "), "compile error" + on + ": the last line is Failed!: " + lastLine(b.console));

        // a failed link: a name nothing defines
        rewrite(bank + "\\main.c", "int broken(void);\n\nint main(void)\n{\n    return broken();\n}\n");
        b = buildCcs(bank, arch, ConfigDebug);
        shapeOf("failed link" + on, b.console);
        check(!b.made.ok && has(b.console, "main.c       c90" + arrow + assembler + " - 0 errors"), "failed link" + on + ": the files compiled");
        // lnk6x says it in a line of its own, "unresolved symbol: broken", made an error of the link's; link.exe's
        // LNK2019 line says "error" itself and is shown as it is
        check(has(b.console, "1> " + program + "   " + linker + " - ") &&
                  (arch == "tms6747" ? has(b.console, "1> " + program + ": error: unresolved symbol: broken")
                                     : has(b.console, "error LNK2019: unresolved external symbol broken")),
              "failed link" + on + ": the link's line and what it said, as an error naming broken");
        check(anyLine(b.console, [](const std::string& l) { return startsWith(l, "1> ") && has(l, "error") && has(l, "broken"); }),
              "failed link" + on + ": the error after the link's worker, 1>");
        check(startsWith(lastLine(b.console), "Failed!       ") && has(lastLine(b.console), " error"), "failed link" + on + ": Failed!: " + lastLine(b.console));
        // what the tools wrote is kept whole for the native tools' question, which reads the old planner's words
        check(has(b.made.told, arch == "tms6747" ? "lnk6x did not link it" : "the link failed - the command was:") && has(b.made.told, "broken") &&
                  !has(b.console, arch == "tms6747" ? "lnk6x did not link it" : "the link failed"),
              "failed link" + on + ": the planner's words kept among what the tools told, not on the screen");
    }
    rewrite(bank + "\\main.c", goodMain);

    // an error line as the console shows it, after its worker, read for the Errors tab: the same place
    {
        const Diagnostic d = parseDiagnostic("1> C:/p/c-bank/main.c:5:20: error: 'undeclared_name' was not declared\n12> b.c:3:1: error: x\n");
        check(d.present && d.file == "C:/p/c-bank/main.c" && d.line == 5 && d.col == 20 && d.message == "'undeclared_name' was not declared",
              "an error line after its worker reads as the file's: " + d.file + ":" + std::to_string(d.line));
    }

    // a CCS project's own assembly: a line of its own
    {
        Built6 b = buildCcs(timer, "tms6747", ConfigDebug);
        const std::string arrow = " \xE2\x86\x92 ";
        shapeOf("own assembly", b.console);
        check(b.made.ok && has(b.console, "main.c       c90" + arrow + "asm6x - 0 errors") && has(b.console, "1> vectors.asm  asm6x - 0 errors") &&
                  has(b.console, "1> Timer.out    lnk6x - 0 errors") && startsWith(lastLine(b.console), "Success!      "),
              "own assembly: main.c, vectors.asm and the link a line each");
        // an Emulate asked before the build: vm6747 runs the assembly, so nothing is assembled or linked
        b = buildCcs(timer, "tms6747", ConfigDebug, true);
        shapeOf("emulate", b.console);
        check(b.made.ok && has(b.console, "main.c       c90 - 0 errors") && has(b.console, "[no .out: Emulate on vm6747 runs the assembly]") &&
                  !has(b.console, "asm6x") && !has(b.console, "lnk6x") && startsWith(lastLine(b.console), "Success!      ") &&
                  has(lastLine(b.console), "Timer.vm   0 errors"),
              "emulate: the compile alone, the planner's note, Success! naming the assembly's folder");
    }

    // a C++ CCS project, Release: cpp11's line
    {
        Built6 b = buildCcs(root + "\\Sample", "tms6747", ConfigRelease);
        shapeOf("C++", b.console);
        check(b.made.ok && has(b.console, "> Math.cpp     cpp11 \xE2\x86\x92 asm6x - 0 errors") && has(b.console, "1> Sample.out   lnk6x - 0 errors") &&
                  startsWith(lastLine(b.console), "Success!      "), "C++: Math.cpp's line and the link's");
    }

    // a CCS library: archived by ar6x, nothing linked
    {
        Built6 b = buildCcs(lib, "tms6747", ConfigDebug);
        const std::string arrow = " \xE2\x86\x92 ";
        shapeOf("library", b.console);
        check(b.made.ok && has(b.console, "mathlib.c    c90" + arrow + "asm6x - 0 errors") && has(b.console, "stats.c      c90" + arrow + "asm6x - 0 errors"),
              "library: one line a file");
        check(has(b.console, "1> MathLib.lib  ar6x - 0 errors") && !has(b.console, "lnk6x"), "library: the archive one line, no link");
        check(startsWith(lastLine(b.console), "Success!      ") && has(lastLine(b.console), "MathLib.lib   0 errors, 0 warnings"),
              "library: Success! names the .lib: " + lastLine(b.console));
    }
    packingBuilds(root);
    std::printf("%d checks, %d failed (builds)\n", checks, failed);
    return failed ? 1 : 0;
}

int main(int argc, char** argv) {
    if (argc == 3 && std::string(argv[1]) == "--builds") return builds(argv[2]);
    if (argc < 3) return 2;
    const std::string folder = argv[1], settingsFile = argv[2];
    const std::string gride = folder + "\\.gride", file = gride + "\\edits.json";
    Project p; std::string error;
    check(p.load(folder, error) && p.isCcs(), "the CCS project loads: " + error);
    check(path::withSlashes(p.ccsEditsFile()) == path::withSlashes(file), "its changes are kept in " + p.ccsEditsFile());
    check(!exists(file) && p.ccsEditsProblem().empty(), "nothing changed: no edits file, nothing said");
    const std::string before = joined(p.ccsIncludes(ConfigDebug));
    // the same list: nothing written, still no file
    check(p.setCcsIncludes(ConfigDebug, p.ccsIncludes(ConfigDebug), error) && !p.ccsWrote() && !exists(file), "CCS's own list again: no file made");

    // the round trip through the file
    std::vector<std::string> dirs = p.ccsIncludes(ConfigDebug); dirs.push_back("extra");
    check(p.setCcsIncludes(ConfigDebug, dirs, error) && p.ccsWrote() && !p.ccsUnkept(), "an include folder added and kept: " + error);
    const std::string held = slurp(file);
    check(has(held, "\"extra\"") && has(held, "\"ccs-edits\"") && has(held, "\"Hello\"") && has(held, "\"ccs7\""), "edits.json holds it, as GRIDE's, Hello's, ccs7");
    check(!has(slurp(settingsFile), "\"edits\""), "settings.json holds no \"edits\"");
    check(has(p.takeCcsSaid(), "edits.json"), "the write is said for the Console");
    check(p.setCcsIncludes(ConfigDebug, dirs, error) && !p.ccsWrote(), "the same list again writes nothing");
    std::vector<std::string> slashed = p.ccsIncludes(ConfigDebug); slashed.back() = "extra/";
    check(p.setCcsIncludes(ConfigDebug, slashed, error) && !p.ccsWrote(), "extra/ is extra: nothing written");
    {
        Project q;
        check(q.load(folder, error) && joined(q.ccsIncludes(ConfigDebug)) == joined(p.ccsIncludes(ConfigDebug)), "opened again: read from the file");
    }

    // the .gride folder cannot be written
    lock(gride, true);
    dirs.push_back("more");
    check(p.setCcsIncludes(ConfigDebug, dirs, error), "unwritable: the change is not refused: " + error);
    check(p.ccsUnkept() && !p.ccsWrote(), "unwritable: it is known not to be kept");
    check(has(p.ccsUnkeptNote(), "NOT kept") && has(p.ccsUnkeptNote(), "edits.json"), "unwritable: said NOT kept, with the path: " + p.ccsUnkeptNote());
    check(has(p.takeCcsSaid(), "NOT kept"), "unwritable: said for the Console too");
    check(has(joined(p.ccsIncludes(ConfigDebug)), "more"), "unwritable: it is in effect: " + joined(p.ccsIncludes(ConfigDebug)));
    check(p.reloadIfCcs(error) && has(joined(p.ccsIncludes(ConfigDebug)), "more") && p.ccsUnkept(), "unwritable: it survives the reload before a build");
    check(!has(slurp(file), "\"more\""), "unwritable: edits.json is as it was");
    std::string saveError;
    check(p.save(saveError) && has(p.takeNote(), "NOT kept"), "unwritable: saving the state says NOT kept, and does not fail: " + saveError);
    Outcome o = addExisting(p, folder + "/../shared/added.c", "Sources");
    check(o.ok && has(o.message, "NOT kept"), "unwritable: a file added is added, and said not kept: " + o.message);
    check(p.builds(folder + "/../shared/added.c", ConfigDebug), "unwritable: the file added is built");
    p.takeCcsSaid();

    // writable again: the next change writes what was held back with it
    lock(gride, false);
    dirs = p.ccsIncludes(ConfigDebug); dirs.push_back("third");
    check(p.setCcsIncludes(ConfigDebug, dirs, error) && p.ccsWrote() && !p.ccsUnkept(), "writable: the next change is kept: " + error);
    const std::string now = slurp(file);
    check(has(now, "\"more\"") && has(now, "\"third\"") && has(now, "added.c"), "writable: edits.json holds what was held back too");
    {
        Project q;
        check(q.load(folder, error) && joined(q.ccsIncludes(ConfigDebug)) == joined(p.ccsIncludes(ConfigDebug)) && q.builds(folder + "/../shared/added.c", ConfigDebug), "opened again: the same project");
        // everything back to CCS's: the file taken away, the folder left
        check(q.ccsRevert("", error) && joined(q.ccsIncludes(ConfigDebug)) == before, "all back to CCS's: " + joined(q.ccsIncludes(ConfigDebug)));
        check(!exists(file) && exists(gride), "and edits.json is taken away, .gride stays");
        check(has(q.takeCcsSaid(), "taken away"), "which is said for the Console");
    }

    // a file there that cannot be taken: said, CCS's values stand, kept as .bad by the next write
    spill(file, "{ this is not JSON");
    {
        Project r;
        check(r.load(folder, error) && has(r.ccsEditsProblem(), "not JSON"), "unparseable: said at open: " + r.ccsEditsProblem());
        check(joined(r.ccsIncludes(ConfigDebug)) == before, "unparseable: CCS's own values");
        const std::vector<std::string> report = r.ccsReport(ConfigDebug);
        check(has(joined(report), "not JSON"), "unparseable: in the report the Console shows");
        std::vector<std::string> d = r.ccsIncludes(ConfigDebug); d.push_back("fresh");
        check(r.setCcsIncludes(ConfigDebug, d, error) && r.ccsWrote(), "unparseable: the next change is written: " + error);
        check(slurp(file + ".bad") == "{ this is not JSON" && has(slurp(file), "\"fresh\""), "unparseable: kept as edits.json.bad, edits.json written afresh");
        check(has(r.takeCcsSaid(), ".bad") && r.ccsEditsProblem().empty(), "unparseable: the .bad is said, the problem gone");
        check(r.ccsRevert("", error) && !exists(file), "and back to CCS's");
    }
    // a file written before the options had neutral names (compile 1.18), and the table, which is toolchain.json's
    spill(file, "{ \"gride\": \"ccs-edits\", \"project\": \"Hello\", \"kind\": \"ccs7\", \"edits\": { \"configurations\": { \"Debug\": { \"options\": { \"c90.opt\": \"-O1\", \"cpp11.compress\": \"0\" } } } } }");
    {
        Project r;
        check(r.load(folder, error) && r.ccsEditsProblem().empty() && r.compilerOptions().value(ConfigDebug, "c.opt") == "-O1" &&
                  r.compilerOptions().value(ConfigDebug, "asm.compress") == "0" && r.compilerOptions().value(ConfigDebug, "c90.opt") == "-O1",
              "former option names in edits.json are read: " + r.compilerOptions().value(ConfigDebug, "c.opt") + " " + r.ccsEditsProblem());
        options::Store s;
        s.fromJson(Json::parse("{\"debug\":{\"cpp11.opt\":\"-O2\",\"cxx.opt\":\"-O1\",\"cpp11.g\":\"0\"}}", error));
        check(s.value(ConfigDebug, "cxx.opt") == "-O1" && s.value(ConfigDebug, "cxx.g") == "0" && has(options::flags(s, ToolCxx1, ConfigDebug, "tms6747"), "-O1 -D_DEBUG=1"),
              "a project's options by either name; the present one wins where it has both:" + options::flags(s, ToolCxx1, ConfigDebug, "tms6747"));
        // 16 since Setup 1.10.49 (408eff1): Shalimar 2.0 has no search to turn off, and shc.search left the table
        check(options::count() == 16 && options::tabCount() == 4 && options::find("cpp11.opt") && std::string(options::find("cpp11.opt")->label) == "Optimization" &&
                  options::defaultValue(ConfigRelease, "c.opt") == "-O2" && options::defaultValue(ConfigDebug, "general.jobs") == "Auto", "the options' table is toolchain.json's");
    }
    // another project's file
    spill(file, "{ \"gride\": \"ccs-edits\", \"project\": \"Other\", \"kind\": \"ccs7\", \"edits\": { \"configurations\": { \"Debug\": { \"includes\": { \"add\": [\"stray\"] } } } } }");
    {
        Project r;
        check(r.load(folder, error) && has(r.ccsEditsProblem(), "another project") && !has(joined(r.ccsIncludes(ConfigDebug)), "stray"),
              "another project's file: not taken, said: " + r.ccsEditsProblem());
    }
    DeleteFileA(file.c_str());
    // the devices: a C6000 project is GRIDE's by its name (C674) or by the core every configuration read stores (6740);
    // any other loads all the same (2026-12-24), each thing White refused it for said with what is built instead
    Project plain;
    {
        Project l137, l138, mv, none, c64none, c66, c6748, unstored, arm;
        check(plain.load(copyFor(folder, "Plain", "TMS320C67XX.TMS320C6747", "6740", "6740"), error) && plain.isCcs() && readOn(plain).empty(),
              "a plain copy of Hello loads, nothing read on past: " + error + readOn(plain));
        check(l137.load(copyFor(folder, "L137", "TMS320C67XX.OMAPL137", "6740", "6740"), error) && l137.isCcs() && readOn(l137).empty(),
              "an OMAP-L137 project storing 6740 in Debug and Release loads, nothing read on past: " + error + readOn(l137));
        check(l138.load(copyFor(folder, "L138", "TMS320C67XX.OMAPL138", "6740", "6740"), error) && l138.isCcs(), "an OMAP-L138 one too: " + error);
        error.clear();
        check(mv.load(copyFor(folder, "L137-mv", "TMS320C67XX.OMAPL137", "6740", "6700"), error) && mv.isCcs() &&
                  readOn(mv) == "Hello (Release) is built for -mv6700, and GRIDE's C6000 toolchain is the C674x's (-mv6740) - built for -mv6740 here",
              "OMAP-L137 with Release at -mv6700: loads, the core said: " + error + readOn(mv));
        check(has(joined(mv.ccsReport(ConfigRelease)), "CCS project Hello: Hello (Release) is built for -mv6700"), "and said on the Console at open: " + joined(mv.ccsReport(ConfigRelease)));
        check(flags(mv, ConfigRelease) == flags(plain, ConfigRelease), "and Release is built with GRIDE's flags, the plain copy's: " + flags(mv, ConfigRelease));
        error.clear();
        check(none.load(copyFor(folder, "L137-none", "TMS320C67XX.OMAPL137", "", "6740"), error) && none.isCcs() && readOn(none).empty() &&
                  has(joined(none.ccsReport(ConfigDebug)), "stores no core, and is built for the C674x's -mv6740 - the DSP of TMS320C67XX.OMAPL137"),
              "OMAP-L137 with no core stored in Debug: loads, with a note: " + error + joined(none.ccsReport(ConfigDebug)));
        error.clear();
        check(c64none.load(copyFor(folder, "C6455-none", "TMS320C64XX.TMS320C6455", "", "6740"), error) && c64none.isCcs() &&
                  readOn(c64none) == "Hello is for TMS320C64XX.TMS320C6455 (C6000), and GRIDE builds only C6000 C674x/C6747 projects - built for the C674x (-mv6740) here" &&
                  !has(joined(c64none.ccsReport(ConfigDebug)), "the DSP of"),
              "a C6455 project with no core stored in Debug: loads, the device said: " + error + readOn(c64none));
        error.clear();
        check(c66.load(copyFor(folder, "C6678", "TMS320C66XX.TMS320C6678", "6600", "6600"), error) && c66.isCcs() &&
                  c66.ccsReading().readOn.size() == 3 && has(c66.ccsReading().readOn[0], "is for TMS320C66XX.TMS320C6678 (C6000)") &&
                  has(readOn(c66), "Hello (Debug) is built for -mv6600") && has(readOn(c66), "Hello (Release) is built for -mv6600"),
              "a C6678 project at -mv6600: loads, the device first, then each configuration's core: " + error + readOn(c66));
        check(flags(c66, ConfigDebug) == flags(plain, ConfigDebug), "and is built with GRIDE's flags, the plain copy's: " + flags(c66, ConfigDebug));
        check(c6748.load(copyFor(folder, "C6748", "TMS320C67XX.TMS320C6748", "6740", "6740"), error) && c6748.isCcs() && readOn(c6748).empty(), "a C6748 project loads, as it did: " + error);
        check(unstored.load(copyFor(folder, "C6747-none", "TMS320C67XX.TMS320C6747", "", ""), error) && unstored.isCcs() && readOn(unstored).empty(), "a C6747 project storing no core loads, as it did: " + error);
        const std::string tms470 = copyFor(folder, "TMS470", "Cortex R.TMS570LS3137", "6740", "6740");
        replaced(tms470 + "\\.ccsproject", "<deviceFamily value=\"C6000\"/>", "<deviceFamily value=\"TMS470\"/>");
        error.clear();
        check(arm.load(tms470, error) && arm.isCcs() &&
                  readOn(arm) == "Hello is for Cortex R.TMS570LS3137 (TMS470), and GRIDE builds only C6000 C674x/C6747 projects - built for the C674x (-mv6740) here",
              "another family: loads, said whatever core is stored: " + error + readOn(arm));
    }
    // COFF, the COFF ABI, big endian: refused until 2026-12-24, now read on - one line each, with what is built
    {
        // a CCS 5 project built COFF, as the user's OMAP-L137 one likely is: .ccsproject's isElfFormat false, and
        // OUTPUT_FORMAT=COFF in each configuration's tags - said once, for the project
        const std::string coff = copyFor(folder, "COFF", "TMS320C67XX.OMAPL137", "6740", "6740");
        replaced(coff + "\\.ccsproject", "<isElfFormat value=\"true\"/>", "<isElfFormat value=\"false\"/>");
        replaced(coff + "\\.cproject", "OUTPUT_FORMAT=ELF", "OUTPUT_FORMAT=COFF");
        Project c;
        error.clear();
        check(c.load(coff, error) && c.isCcs() && readOn(c) == "Hello builds COFF, and GRIDE's C6000 toolchain makes ELF only - built as ELF here",
              "a COFF project loads, COFF said once: " + error + readOn(c));
        check(has(joined(c.ccsReport(ConfigDebug)), "CCS project Hello: Hello builds COFF, and GRIDE's C6000 toolchain makes ELF only - built as ELF here"),
              "and said on the Console at open: " + joined(c.ccsReport(ConfigDebug)));
        check(flags(c, ConfigDebug) == flags(plain, ConfigDebug) && flags(c, ConfigRelease) == flags(plain, ConfigRelease),
              "and built with GRIDE's flags, the plain copy's: " + flags(c, ConfigDebug));
        // COFF in the configurations' tags alone: said for each
        const std::string tags = copyFor(folder, "COFF-tags", "TMS320C67XX.OMAPL137", "6740", "6740");
        replaced(tags + "\\.cproject", "OUTPUT_FORMAT=ELF", "OUTPUT_FORMAT=COFF");
        Project t;
        error.clear();
        check(t.load(tags, error) && t.isCcs() && t.ccsReading().readOn.size() == 2 &&
                  has(readOn(t), "Hello (Debug) builds COFF, and GRIDE's C6000 toolchain makes ELF only - built as ELF here") && has(readOn(t), "Hello (Release) builds COFF"),
              "COFF in the tags alone: loads, said for Debug and Release: " + error + readOn(t));
        // the COFF ABI stored in each configuration's compiler
        const std::string abi = copyFor(folder, "COFF-ABI", "TMS320C67XX.OMAPL137", "6740", "6740");
        beforeCore(abi + "\\.cproject", "<option id=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.ABI.1\" superClass=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.ABI\" "
                                        "value=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.ABI.coffabi\" valueType=\"enumerated\"/>");
        Project a;
        error.clear();
        check(a.load(abi, error) && a.isCcs() && a.ccsReading().readOn.size() == 2 &&
                  has(readOn(a), "Hello (Debug) uses the COFF ABI, and GRIDE's C6000 toolchain makes ELF only - built as ELF here") && has(readOn(a), "Hello (Release) uses the COFF ABI"),
              "a COFF-ABI project loads, the ABI said for Debug and Release: " + error + readOn(a));
        const ccs::Config* debug = a.isCcs() ? a.ccsReading().config(ConfigDebug) : 0;
        check(debug && has(joined(debug->ownInstead), "ABI") && flags(a, ConfigDebug) == flags(plain, ConfigDebug),
              "and its ABI is GRIDE's own, the flags the plain copy's: " + (debug ? joined(debug->ownInstead) : std::string("-")));
        // big-endian: .ccsproject's deviceEndianness and the tags say it, and the compiler's BIG_ENDIAN - said once
        const std::string big = copyFor(folder, "Big", "TMS320C67XX.OMAPL137", "6740", "6740");
        replaced(big + "\\.ccsproject", "<deviceEndianness value=\"little\"/>", "<deviceEndianness value=\"big\"/>");
        replaced(big + "\\.cproject", "DEVICE_ENDIANNESS=little", "DEVICE_ENDIANNESS=big");
        beforeCore(big + "\\.cproject", "<option id=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.BIG_ENDIAN.1\" superClass=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.BIG_ENDIAN\" "
                                        "value=\"true\" valueType=\"boolean\"/>");
        Project b;
        error.clear();
        check(b.load(big, error) && b.isCcs() && readOn(b) == "Hello is big-endian, and GRIDE's C6000 toolchain is little-endian only - built little-endian here",
              "a big-endian project loads, said once: " + error + readOn(b));
        check(has(joined(b.ccsReport(ConfigDebug)), "CCS project Hello: Hello is big-endian"), "and said on the Console at open: " + joined(b.ccsReport(ConfigDebug)));
        // the compiler's BIG_ENDIAN alone: said for each configuration
        const std::string option = copyFor(folder, "Big-option", "TMS320C67XX.OMAPL137", "6740", "6740");
        beforeCore(option + "\\.cproject", "<option id=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.BIG_ENDIAN.1\" superClass=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.BIG_ENDIAN\" "
                                           "value=\"true\" valueType=\"boolean\"/>");
        Project o;
        error.clear();
        check(o.load(option, error) && o.isCcs() && o.ccsReading().readOn.size() == 2 &&
                  has(readOn(o), "Hello (Debug) is big-endian, and GRIDE's C6000 toolchain is little-endian only - built little-endian here"),
              "BIG_ENDIAN alone: loads, said for Debug and Release: " + error + readOn(o));
        // nothing to read: a .cproject with no configuration at all is still refused, with the reason
        const std::string empty = copyFor(folder, "No-configuration", "TMS320C67XX.OMAPL137", "6740", "6740");
        std::string text = slurp(empty + "\\.cproject");
        const size_t first = text.find("<cconfiguration"), last = text.rfind("</cconfiguration>");
        if (first != std::string::npos && last != std::string::npos) text.erase(first, last + 17 - first);
        spill(empty + "\\.cproject", text);
        Project n;
        error.clear();
        check(!n.load(empty, error) && has(error, "no configuration GRIDE can build in .cproject - it has none"), "no configuration at all: still refused: " + error);
    }
    // the linker's --define=: CCS gives an OMAP-L137 project --define=DSP_CORE=1, and its OMAPL137.cmd keeps the DSP's
    // own memory under #ifdef DSP_CORE - the name is lnk6x's too, so it is the link's and not an option left out
    {
        const std::string l137 = copyFor(folder, "L137-define", "TMS320C67XX.OMAPL137", "6740", "6740"), id = "linkerID.STACK_SIZE.";
        const std::string option = "<option id=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.linkerID.DEFINE.1\" superClass=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.linkerID.DEFINE\" valueType=\"definedSymbols\"><listOptionValue builtIn=\"false\" value=\"DSP_CORE=1\"/></option>";
        std::string text = slurp(l137 + "\\.cproject");
        for (size_t at = text.find(id); at != std::string::npos; at = text.find(id, at + option.size() + id.size()))
            text.insert(text.rfind("<option", at), option);
        spill(l137 + "\\.cproject", text);
        Project d;
        const bool loaded = d.load(l137, error) && d.isCcs();
        const ccs::Config* debug = loaded ? d.ccsReading().config(ConfigDebug) : 0;
        const ccs::Config* release = loaded ? d.ccsReading().config(ConfigRelease) : 0;
        check(debug && release && !has(joined(debug->unsupported), "DSP_CORE") && !has(joined(release->unsupported), "DSP_CORE"),
              "the linker's --define=DSP_CORE=1 is not among the options left out: " + (debug ? joined(debug->unsupported) : error));
        check(loaded && joined(d.tiLink(ConfigDebug).defines) == "DSP_CORE=1" && joined(d.tiLink(ConfigRelease).defines) == "DSP_CORE=1",
              "and is among what the link is handed, in Debug and Release: " + (loaded ? joined(d.tiLink(ConfigDebug).defines) : error));
    }
    // a library the project names whose member is not TI ELF - a COFF one, which lnk6x refuses: said at open, in Black's
    // words, once whatever configurations link it (1.10.48); an ELF one, one not there and one not an archive say nothing
    {
        const std::string libs = copyFor(folder, "Libs", "TMS320C67XX.TMS320C6747", "6740", "6740");
        CreateDirectoryA((libs + "\\libs").c_str(), 0);
        CreateDirectoryA((libs + "\\search").c_str(), 0);
        const std::string coff("\xC2\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 22);
        const std::string elf("\x7F" "ELF\x01\x01\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00", 16);
        spill(libs + "\\libs\\coff6x.lib", archive({{"/", std::string(4, '\0')}, {"coff.obj/", coff}}));
        spill(libs + "\\libs\\elf6x.lib", archive({{"/", std::string(4, '\0')}, {"elf.obj/", elf}}));
        spill(libs + "\\libs\\text.lib", "not an archive\n");
        // a bare name, found in the search path; its member's name in the long names, //
        const std::string longName = "a_rather_long_member_name.obj";
        spill(libs + "\\search\\bare6x.lib", archive({{"/", std::string(4, '\0')}, {"//", longName + "/\n"}, {"/0", coff}}));
        const std::string named = "<listOptionValue builtIn=\"false\" value=\"libc.a\"/>";
        replaced(libs + "\\.cproject", named, named +
                 "<listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/libs/coff6x.lib\"/>"
                 "<listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/libs/elf6x.lib\"/>"
                 "<listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/libs/text.lib\"/>"
                 "<listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/libs/gone.lib\"/>"
                 "<listOptionValue builtIn=\"false\" value=\"bare6x.lib\"/>");
        replaced(libs + "\\.cproject", "<listOptionValue builtIn=\"false\" value=\"${CG_TOOL_ROOT}/lib\"/>",
                 "<listOptionValue builtIn=\"false\" value=\"${CG_TOOL_ROOT}/lib\"/><listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/search\"/>");
        Project q;
        error.clear();
        const bool loaded = q.load(libs, error) && q.isCcs();
        check(loaded, "a project naming libraries loads: " + error);
        const std::string notes = loaded ? joined(q.ccsReading().libraryNotes) : std::string();
        const std::string tail = " is not TI ELF (a COFF library?) - lnk6x refuses it; rebuild it with cl6x --abi=eabi or from its sources";
        check(loaded && joined(q.tiLink(ConfigDebug).libraries).find("coff6x.lib") != std::string::npos,
              "the libraries are among what the link is handed: " + (loaded ? joined(q.tiLink(ConfigDebug).libraries) : error));
        check(has(notes, "libs/coff6x.lib: its member coff.obj" + tail), "the COFF library is named, with its member: " + notes);
        check(has(notes, "bare6x.lib: its member " + longName + tail), "and one named bare, found in the search path, its member a long name: " + notes);
        check(loaded && q.ccsReading().libraryNotes.size() == 2, "once each though Debug and Release both link them; the ELF one, the text and the one not there say nothing: " + notes);
        const std::string console = loaded ? joined(q.ccsReport(ConfigDebug)) : std::string();
        // the copy keeps .project's name, Hello
        check(has(console, "CCS project Hello: " + libs.substr(0, 2)) && has(console, "coff6x.lib: its member coff.obj" + tail) &&
                  has(console, "CCS project Hello: bare6x.lib: its member " + longName + tail), "said on the Console at open, a line each: " + console);
    }
    check(!has(slurp(settingsFile), "\"edits\""), "settings.json never held \"edits\"");
    check(p.structAlignment() == 8, "struct alignment: a CCS project's is 8 bytes");
    packingModel(folder + "\\..\\packing");
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
