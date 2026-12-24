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
int main(int argc, char** argv) {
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
        check(options::count() == 17 && options::tabCount() == 4 && options::find("cpp11.opt") && std::string(options::find("cpp11.opt")->label) == "Optimization" &&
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
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
