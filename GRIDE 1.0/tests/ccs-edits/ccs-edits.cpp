// White's changes to a CCS project, without a window (the review of 2026-12-17; the file beside the project,
// 2026-12-18): kept in <folder>\.gride\edits.json, which the block reads and writes for the three outlooks - no file
// while nothing is changed, the file taken away when everything is changed back, nothing written when nothing
// changed; with the .gride folder made unwritable the change is still in effect, said NOT kept with the path tried,
// carried over the reload before a build, and written by the next change once the folder can be written; a file
// there that cannot be taken is said at open, CCS's own values stand, and the next write keeps it as edits.json.bad.
// Which devices are read (2026-12-23): copies of Hello named for an OMAP-L137 and an OMAP-L138, whose DSP is a C674x,
// load where each configuration stores the core 6740 and are refused where one stores another or none.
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
    // the devices: a C6000 project is GRIDE's by its name (C674) or by the core every configuration read stores (6740)
    {
        const std::string other = "is for TMS320C67XX.OMAPL137 (C6000), and GRIDE builds only C6000 C674x/C6747 projects";
        Project l137, l138, mv, none, c66, c6748, unstored, arm;
        check(l137.load(copyFor(folder, "L137", "TMS320C67XX.OMAPL137", "6740", "6740"), error) && l137.isCcs(), "an OMAP-L137 project storing 6740 in Debug and Release loads: " + error);
        check(l138.load(copyFor(folder, "L138", "TMS320C67XX.OMAPL138", "6740", "6740"), error) && l138.isCcs(), "an OMAP-L138 one too: " + error);
        error.clear();
        check(!mv.load(copyFor(folder, "L137-mv", "TMS320C67XX.OMAPL137", "6740", "6700"), error) && has(error, "(Release) is built for -mv6700"), "OMAP-L137 with Release at -mv6700: refused for the core: " + error);
        error.clear();
        check(!none.load(copyFor(folder, "L137-none", "TMS320C67XX.OMAPL137", "", "6740"), error) && has(error, other), "OMAP-L137 with no core stored in Debug: refused for the device: " + error);
        error.clear();
        check(!c66.load(copyFor(folder, "C6678", "TMS320C66XX.TMS320C6678", "6600", "6600"), error) && !error.empty(), "a C6678 project at -mv6600 is refused: " + error);
        check(c6748.load(copyFor(folder, "C6748", "TMS320C67XX.TMS320C6748", "6740", "6740"), error) && c6748.isCcs(), "a C6748 project loads, as it did: " + error);
        check(unstored.load(copyFor(folder, "C6747-none", "TMS320C67XX.TMS320C6747", "", ""), error) && unstored.isCcs(), "a C6747 project storing no core loads, as it did: " + error);
        const std::string tms470 = copyFor(folder, "TMS470", "Cortex R.TMS570LS3137", "6740", "6740"), family = "<deviceFamily value=\"C6000\"/>";
        std::string text = slurp(tms470 + "\\.ccsproject");
        if (has(text, family)) text.replace(text.find(family), family.size(), "<deviceFamily value=\"TMS470\"/>");
        spill(tms470 + "\\.ccsproject", text);
        error.clear();
        check(!arm.load(tms470, error) && has(error, "(TMS470), and GRIDE builds only C6000 C674x/C6747 projects"), "another family is refused whatever core is stored: " + error);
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
    check(!has(slurp(settingsFile), "\"edits\""), "settings.json never held \"edits\"");
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
