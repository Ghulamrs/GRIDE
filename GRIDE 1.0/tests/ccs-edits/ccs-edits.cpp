// White's changes to a CCS project, without a window (the review of 2026-12-17; the file beside the project,
// 2026-12-18): kept in <folder>\.gride\edits.json, which the block reads and writes for the three outlooks - no file
// while nothing is changed, the file taken away when everything is changed back, nothing written when nothing
// changed; with the .gride folder made unwritable the change is still in effect, said NOT kept with the path tried,
// carried over the reload before a build, and written by the next change once the folder can be written; a file
// there that cannot be taken is said at open, CCS's own values stand, and the next write keeps it as edits.json.bad.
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
    check(!has(slurp(settingsFile), "\"edits\""), "settings.json never held \"edits\"");
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
