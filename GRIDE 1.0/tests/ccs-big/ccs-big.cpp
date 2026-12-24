// White and a bigger CCS project, without a window (2026-12-24, the user's "Still the issue of not picking bigger
// projects in White is not solved" and "In White, even if a project import is used, it didn't take any action,
// Opening a ccs project's .ccsproject files, it was unable to load that project ... Any bigger project is completely
// declined"). We have never seen the user's project; this makes one with what such a project has - an OMAP-L137
// device named TMS320C67XX.OMAPL137, four configurations two of them copies, a source folder "src" with exclusions,
// linked folders under PARENT-1-PROJECT_LOC and under a PDK_INSTALL_PATH the .project itself defines, a linked file
// by a file: URI with %20, a virtual folder, a compiler tool with no superClass, a .project with a byte-order mark,
// 320 sources six folders deep, a path past 260 characters, a junction back into its own folder, an app.cfg - under
// a folder named with a blank and a u-umlaut, and a copy under one named in Urdu. Each is opened as Open and Import
// open one (Project::load, Project::loadCcsProject), with a stale .pro beside it, with "ccs" off and unsaid, through
// a workspace that cannot be written; the five examples\projects\ccs samples are opened with no .pro beside them.
// A copy built COFF by CCS 5 (isElfFormat false, OUTPUT_FORMAT=COFF, the COFF ABI) and one big-endian open, each
// with its note - refused until 2026-12-24, read on as Black and Grey read on.
// run.cmd builds this against White's sources and runs it in a folder under %TEMP%, with APPDATA and USERPROFILE
// there, so the user's own settings.json is neither read nor written; the installation's settings.json is the one
// GRIDE 1.0 ships, beside the program.
//   ccs-big.exe <the work folder> <the copy of examples\projects\ccs> [keep]
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <windows.h>
#include "path.h"
#include "project.h"
#include "settings.h"
#include "workspace.h"
#include "ccs/ccsproject.h"
#include "ccs/ccsxml.h"
using namespace editor;

static int checks = 0, failed = 0;
static void check(bool ok, const std::string& what) { ++checks; if (!ok) ++failed; std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str()); std::fflush(stdout); }
static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }
static std::string joined(const std::vector<std::string>& v, const char* sep = "; ") { std::string s; for (size_t i = 0; i < v.size(); ++i) s += (i ? sep : "") + v[i]; return s; }

static std::string utf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), 0, 0, 0, 0);
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), &out[0], n, 0, 0);
    return out;
}
static std::wstring wide(const std::string& s) {
    if (s.empty()) return std::wstring();
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), 0, 0);
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &out[0], n);
    return out;
}
// the names this program makes are absolute, with backslashes: past 247 characters they go as \\?\C:\...
static std::wstring sys(const std::wstring& p) { return p.size() >= 248 && p.compare(0, 4, L"\\\\?\\") != 0 ? L"\\\\?\\" + p : p; }
static void makeDirs(const std::wstring& dir) {
    for (size_t at = dir.find(L'\\', 3); ; at = dir.find(L'\\', at + 1)) {
        CreateDirectoryW(sys(dir.substr(0, at)).c_str(), 0);
        if (at == std::wstring::npos) break;
    }
}
static void put(const std::wstring& file, const std::string& bytes) {
    makeDirs(file.substr(0, file.find_last_of(L'\\')));
    FILE* out = _wfopen(sys(file).c_str(), L"wb");
    if (!out) { std::printf("cannot write %s\n", utf8(file).c_str()); return; }
    std::fwrite(bytes.data(), 1, bytes.size(), out);
    std::fclose(out);
}
static bool there(const std::wstring& p) { return GetFileAttributesW(sys(p).c_str()) != INVALID_FILE_ATTRIBUTES; }
// `from` replaced by `to` wherever it stands in a file this program made
static void replacedIn(const std::wstring& file, const std::string& from, const std::string& to) {
    std::string text;
    if (FILE* in = _wfopen(sys(file).c_str(), L"rb")) { char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, in)) > 0) text.append(b, n); std::fclose(in); }
    for (size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + to.size())) text.replace(at, from.size(), to);
    put(file, text);
}
// a tree away, a junction in it taken away as a link and never followed
static void removeTree(const std::wstring& dir) {
    WIN32_FIND_DATAW found;
    HANDLE all = FindFirstFileW(sys(dir + L"\\*").c_str(), &found);
    if (all != INVALID_HANDLE_VALUE) {
        do {
            const std::wstring name = found.cFileName, full = dir + L"\\" + name;
            if (name == L"." || name == L"..") continue;
            if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) RemoveDirectoryW(sys(full).c_str());
                else removeTree(full);
            } else {
                SetFileAttributesW(sys(full).c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(sys(full).c_str());
            }
        } while (FindNextFileW(all, &found));
        FindClose(all);
    }
    RemoveDirectoryW(sys(dir).c_str());
}
// file:/C:/a%20b/%C3%BC as Eclipse writes a place
static std::string uri(const std::wstring& place) {
    const std::string bytes = utf8(place);
    std::string out = "file:/";
    for (size_t i = 0; i < bytes.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(bytes[i]);
        if (c == '\\') out += '/';
        else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' || c == '~' || c == '/' || c == ':') out += static_cast<char>(c);
        else { char hex[4]; std::snprintf(hex, sizeof hex, "%%%02X", c); out += hex; }
    }
    return out;
}
static std::string number(size_t n) { return std::to_string(n); }

static std::string link(const std::string& name, const char* type, const std::string& where) {
    return "\t\t<link>\n\t\t\t<name>" + name + "</name>\n\t\t\t<type>" + type + "</type>\n\t\t\t<locationURI>" + where + "</locationURI>\n\t\t</link>\n";
}

// One configuration of .cproject. `compilerClass` "" leaves the compiler tool's superClass out (its id says it);
// `core` "" stores no SILICON_VERSION, else the value as written.
static std::string configuration(const std::string& id, const std::string& name, const std::string& parent, bool compilerClass,
                                 const std::string& core, const std::string& define) {
    const std::string cg = "com.ti.ccstudio.buildDefinitions.C6000_8.2.";
    const bool debug = has(parent, ".Debug");
    std::string text =
        "\t\t<cconfiguration id=\"" + id + "\">\n"
        "\t\t\t<storageModule moduleId=\"cdtBuildSystem\" version=\"4.0.0\">\n"
        "\t\t\t\t<configuration artifactExtension=\"out\" artifactName=\"${ProjName}\" cleanCommand=\"${CG_CLEAN_CMD}\" id=\"" + id + "\" name=\"" + name + "\" parent=\"" + parent + "\">\n"
        "\t\t\t\t\t<folderInfo id=\"" + id + ".\" name=\"/\" resourcePath=\"\">\n"
        "\t\t\t\t\t\t<toolChain id=\"" + id + ".tc\" name=\"TI Build Tools\" superClass=\"" + cg + "exe." + (debug ? "Debug" : "Release") + "Toolchain\">\n"
        "\t\t\t\t\t\t\t<option id=\"" + id + ".tags\" superClass=\"com.ti.ccstudio.buildDefinitions.core.OPT_TAGS\" valueType=\"stringList\">"
        "<listOptionValue builtIn=\"false\" value=\"DEVICE_CONFIGURATION_ID=TMS320C67XX.OMAPL137\"/><listOptionValue builtIn=\"false\" value=\"OUTPUT_FORMAT=ELF\"/>"
        "<listOptionValue builtIn=\"false\" value=\"OUTPUT_TYPE=executable\"/></option>\n"
        "\t\t\t\t\t\t\t<tool id=\"" + cg + "exe.compiler" + (debug ? "Debug" : "Release") + "." + id + "\" name=\"C6000 Compiler\"" +
        (compilerClass ? " superClass=\"" + cg + "exe.compiler" + (debug ? "Debug" : "Release") + "\"" : std::string()) + ">\n";
    if (!core.empty()) text += "\t\t\t\t\t\t\t\t<option id=\"" + id + ".mv\" superClass=\"" + cg + "compilerID.SILICON_VERSION\" value=\"" + core + "\" valueType=\"enumerated\"/>\n";
    text += "\t\t\t\t\t\t\t\t<option id=\"" + id + ".inc\" superClass=\"" + cg + "compilerID.INCLUDE_PATH\" valueType=\"includePath\">"
            "<listOptionValue builtIn=\"false\" value=\"${PDK_INSTALL_PATH}\"/><listOptionValue builtIn=\"false\" value=\"${PROJECT_ROOT}/src/include\"/></option>\n"
            "\t\t\t\t\t\t\t\t<option id=\"" + id + ".def\" superClass=\"" + cg + "compilerID.DEFINE\" valueType=\"definedSymbols\">"
            "<listOptionValue builtIn=\"false\" value=\"" + define + "\"/></option>\n"
            "\t\t\t\t\t\t\t</tool>\n"
            "\t\t\t\t\t\t\t<tool id=\"" + cg + "exe.linker." + id + "\" name=\"C6000 Linker\" superClass=\"" + cg + "exe.linker" + (debug ? "Debug" : "Release") + "\">\n"
            "\t\t\t\t\t\t\t\t<option id=\"" + id + ".stack\" superClass=\"" + cg + "linkerID.STACK_SIZE\" value=\"0x800\" valueType=\"string\"/>\n"
            "\t\t\t\t\t\t\t</tool>\n"
            "\t\t\t\t\t\t</toolChain>\n"
            "\t\t\t\t\t</folderInfo>\n"
            "\t\t\t\t\t<sourceEntries>\n"
            "\t\t\t\t\t\t<entry excluding=\"old|pdkall\" flags=\"VALUE_WORKSPACE_PATH|RESOLVED\" kind=\"sourcePath\" name=\"src\"/>\n"
            "\t\t\t\t\t</sourceEntries>\n"
            "\t\t\t\t</configuration>\n"
            "\t\t\t</storageModule>\n"
            "\t\t</cconfiguration>\n";
    return text;
}

const size_t kDeep = 320, kShared = 20, kUart = 30;
const size_t kBuilt = kDeep + 1 /* the long one */ + 2 /* .asm */ + kShared + kUart + 1 /* x.c */ + 2 /* virtual */;

// The project, and the places it links, under `base`: base\<name>, base\shared, base\pdk x\packages, base\with space,
// base\vfiles. `copies` false writes the two-configuration .cproject of a project whose two are copies.
static std::wstring makeProject(const std::wstring& base, const std::wstring& name, bool copies) {
    const std::wstring p = base + L"\\" + name;
    for (size_t i = 0; i < kShared; ++i) put(base + L"\\shared\\s" + std::to_wstring(i) + L".c", "int s" + number(i) + "(void) { return " + number(i) + "; }\n");
    for (size_t i = 0; i < kUart; ++i) put(base + L"\\pdk x\\packages\\ti\\drv\\uart\\u" + std::to_wstring(i) + L".c", "int u" + number(i) + "(void) { return 0; }\n");
    put(base + L"\\pdk x\\packages\\ti\\csl\\other.c", "int other(void) { return 0; }\n");
    put(base + L"\\with space\\x.c", "int x(void) { return 0; }\n");
    put(base + L"\\vfiles\\v1.c", "int v1(void) { return 1; }\n");
    put(base + L"\\vfiles\\v2.c", "int v2(void) { return 2; }\n");
    const std::string n = utf8(name);
    std::string project = "\xEF\xBB\xBF<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<projectDescription>\n\t<name>" + n + "</name>\n\t<comment></comment>\n"
                          "\t<projects>\n\t</projects>\n\t<buildSpec>\n\t</buildSpec>\n\t<natures>\n\t</natures>\n\t<linkedResources>\n";
    project += link("src/shared", "2", "PARENT-1-PROJECT_LOC/shared");
    project += link("src/uart", "2", "PDK_INSTALL_PATH/ti/drv/uart");
    project += link("src/pdkall", "2", "PDK_INSTALL_PATH");
    project += link("src/x.c", "1", uri(base + L"\\with space\\x.c"));
    project += link("src/virt", "2", "virtual:/virtual");
    project += link("src/virt/v1.c", "1", "PARENT-1-PROJECT_LOC/vfiles/v1.c");
    project += link("src/virt/v2.c", "1", "$%7BPARENT-1-PROJECT_LOC%7D/vfiles/v2.c");
    project += link("src/gone", "2", "NOPE_VARIABLE/x");
    project += link("src/missing", "2", "PARENT-1-PROJECT_LOC/not%20here");
    project += "\t</linkedResources>\n\t<variableList>\n\t\t<variable>\n\t\t\t<name>PDK_INSTALL_PATH</name>\n\t\t\t<value>" + uri(base + L"\\pdk x\\packages") +
               "</value>\n\t\t</variable>\n\t</variableList>\n</projectDescription>\n";
    put(p + L"\\.project", project);
    put(p + L"\\.ccsproject", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n<?ccsproject version=\"1.0\"?>\n<projectOptions>\n\t<ccsVersion value=\"7.4.0\"/>\n"
                              "\t<deviceVariant value=\"TMS320C67XX.OMAPL137\"/>\n\t<deviceFamily value=\"C6000\"/>\n\t<deviceEndianness value=\"little\"/>\n"
                              "\t<codegenToolVersion value=\"8.2.2\"/>\n\t<isElfFormat value=\"true\"/>\n\t<rts value=\"libc.a\"/>\n</projectOptions>\n");
    const std::string c = "com.ti.ccstudio.buildDefinitions.C6000.", mv = "com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.SILICON_VERSION.6740";
    std::string cproject = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"no\"?>\n<?fileVersion 4.0.0?><cproject storage_type_id=\"org.eclipse.cdt.core.XmlProjectDescriptionStorage\">\n"
                           "\t<storageModule moduleId=\"org.eclipse.cdt.core.settings\">\n";
    if (!copies) {
        cproject += configuration(c + "Debug.1", "Debug", c + "Debug", true, mv, "DEBUG_DEF");
        cproject += configuration(c + "Release.2", "Release", c + "Release", false, "", "RELEASE_FOUND_BY_ID");
        cproject += configuration(c + "Debug.123", "DSP_Flash", c + "Debug.123", true, "6740", "FLASH_DEF");
        cproject += configuration(c + "Release.456", "LCDK_Rel", c + "Release.456", true, "6740", "LCDK_DEF");
    } else {
        cproject += configuration(c + "Debug.123", "DSP_Flash", c + "Debug.123", true, "6740", "FLASH_DEF");
        cproject += configuration(c + "Other.9", "Flash", "", true, "6740", "OTHER_DEF");
    }
    cproject += "\t</storageModule>\n</cproject>\n";
    put(p + L"\\.cproject", cproject);
    for (size_t g = 0; g < 8; ++g)
        for (size_t f = 0; f < kDeep / 8; ++f)
            put(p + L"\\src\\a\\b\\c\\d\\g" + std::to_wstring(g) + L"\\f" + std::to_wstring(f) + L".c", "int f" + number(g) + "_" + number(f) + "(void) { return 0; }\n");
    put(p + L"\\src\\long\\" + std::wstring(120, L'L') + L"\\" + std::wstring(120, L'M') + L"\\deep.c", "int deep(void) { return 0; }\n");
    put(p + L"\\src\\asm\\vectors.asm", "\t.sect \".vecs\"\n");
    put(p + L"\\src\\asm\\boot.asm", "\t.text\n");
    for (size_t i = 0; i < 5; ++i) put(p + L"\\src\\old\\o" + std::to_wstring(i) + L".c", "int o(void) { return 0; }\n");
    for (size_t i = 0; i < 40; ++i) put(p + L"\\src\\include\\h" + std::to_wstring(i) + L".h", "#define H" + number(i) + "\n");
    put(p + L"\\src\\OMAPL137.cmd", "-stack 0x800\n");
    put(p + L"\\src\\app.cfg", "var BIOS = xdc.useModule('ti.sysbios.BIOS');\n");
    put(p + L"\\src\\lib\\x.lib", "!<arch>\n");
    put(p + L"\\outside.c", "int outside(void) { return 0; }\n");
    // a junction back into its own folder: a walk that followed it never ended
    const std::wstring command = L"mklink /J \"" + p + L"\\src\\loop\" \"" + p + L"\\src\" >nul";
    _wsystem(command.c_str());
    return p;
}

static std::vector<std::string> names(const std::vector<std::string>& files) {
    std::vector<std::string> out;
    for (size_t i = 0; i < files.size(); ++i) out.push_back(path::filename(files[i]));
    std::sort(out.begin(), out.end());
    return out;
}
static size_t prosIn(const std::wstring& dir) {
    size_t n = 0;
    WIN32_FIND_DATAW found;
    HANDLE all = FindFirstFileW((dir + L"\\*.pro").c_str(), &found);
    if (all != INVALID_HANDLE_VALUE) { do ++n; while (FindNextFileW(all, &found)); FindClose(all); }
    return n;
}
static std::wstring settingsFile() { return wide(path::environment("APPDATA")) + L"\\GRIDE\\settings.json"; }

// The big project, opened every way: what it holds, what it says.
static void bigProject(const std::wstring& p, const std::string& where) {
    const std::string folder = utf8(p);
    {
        Project q;
        std::string error;
        const auto start = std::chrono::steady_clock::now();
        const bool loaded = q.load(folder, error);
        const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        check(loaded && q.isCcs(), where + ": the folder opens as a CCS project: " + error);
        if (!loaded) return;
        char took[64];
        std::snprintf(took, sizeof took, "%.3f s", seconds);
        check(seconds < 2.0, where + ": in under 2 s: " + took);
        const ccs::Reading& r = q.ccsReading();
        const ccs::Config* debug = r.config(ConfigDebug);
        const ccs::Config* release = r.config(ConfigRelease);
        check(debug && release && debug->name == "Debug" && release->name == "Release", where + ": Debug and Release are CCS's Debug and Release");
        if (!debug || !release) return;
        check(debug->sources.size() == kBuilt && release->sources.size() == kBuilt,
              where + ": " + number(kBuilt) + " sources in each: " + number(debug->sources.size()) + " and " + number(release->sources.size()));
        const std::string all = joined(debug->sources, "\n");
        check(has(all, "/shared/s19.c") && has(all, "/pdk x/packages/ti/drv/uart/u29.c") && has(all, "/with space/x.c") && has(all, "/vfiles/v1.c") && has(all, "/vfiles/v2.c"),
              where + ": the linked folders, the file by a URI with %20 and the virtual folder's two (one by $%7B...%7D) are among them");
        check(!has(all, "/src/old/") && !has(all, "outside.c") && !has(all, "/ti/csl/other.c"), where + ": src/old (excluded under src), outside.c (outside src) and src/pdkall (excluded) are not");
        check(has(all, "/deep.c") && has(all, "vectors.asm") && has(all, "boot.asm"), where + ": the source past 260 characters and the two .asm are");
        check(!has(all, "/loop/"), where + ": nothing through the junction src/loop");
        size_t longest = 0;
        for (size_t i = 0; i < debug->sources.size(); ++i) longest = std::max(longest, debug->sources[i].size());
        check(longest > 300, where + ": its longest source name has " + number(longest) + " characters");
        check(debug->link.cmdFiles.size() == 1 && path::filename(debug->link.cmdFiles[0]) == "OMAPL137.cmd", where + ": OMAPL137.cmd is the link's: " + joined(debug->link.cmdFiles));
        check(has(joined(debug->link.libraries), "src/lib/x.lib"), where + ": src/lib/x.lib is linked: " + joined(debug->link.libraries));
        check(r.headers.size() == 40, where + ": 40 headers listed: " + number(r.headers.size()));
        check(has(joined(debug->defines), "DEBUG_DEF") && has(joined(release->defines), "RELEASE_FOUND_BY_ID"),
              where + ": Release's compiler, with no superClass, found by its id: " + joined(release->defines));
        check(has(joined(debug->includes), "pdk x/packages"), where + ": ${PDK_INSTALL_PATH} of .project's variableList in the include path: " + joined(debug->includes));
        const std::string notes = joined(r.notes);
        check(has(notes, "configuration DSP_Flash is a second Debug one") && has(notes, "configuration LCDK_Rel is a second Release one"), where + ": the copies are named, the first taken");
        check(has(notes, "configuration Release stores no core, and is built for the C674x's -mv6740 - the DSP of TMS320C67XX.OMAPL137"), where + ": Release storing no core is a note, not a refusal");
        check(has(notes, "linked folder src/gone uses ${NOPE_VARIABLE}, a name GRIDE does not know"), where + ": the linked folder of an unknown variable is said");
        check(has(notes, "linked folder src/missing = ") && has(notes, "not here is not on this machine"), where + ": the linked folder not there is said");
        check(has(notes, "src/app.cfg is an RTSC configuration"), where + ": app.cfg is said: XDCtools is not run");
        check(has(notes, "src/loop"), where + ": the junction is said, not followed");
        size_t built = 0;
        for (size_t g = 0; g < q.groups().size(); ++g) if (q.groups()[g].name == "Sources" || q.groups()[g].name == "Linked") built += q.groups()[g].files.size();
        check(built == kBuilt, where + ": the pane's Sources and Linked hold " + number(built));
        check(prosIn(p) == 0, where + ": no .pro in its folder");
        std::printf("      notes: %s\n", notes.c_str());
    }
    {
        Project q;
        std::string error;
        check(q.load(folder + "/.ccsproject", error) && q.isCcs(), where + ": its .ccsproject named in Open opens it: " + error);
        Project i;
        check(i.loadCcsProject(folder, error) && i.isCcs(), where + ": Import of its folder opens it: " + error);
        Project parent;
        check(parent.loadCcsProject(utf8(p.substr(0, p.find_last_of(L'\\'))), error) && parent.isCcs() && parent.name() == utf8(p.substr(p.find_last_of(L'\\') + 1)),
              where + ": Import of the folder above opens the one CCS project below it: " + error);
    }
    // a stale .pro beside the CCS files: the folder opens it, Import and the named .ccsproject read CCS's, and say so
    put(p + L"\\OMAPL137_Big.pro", "{\n  \"name\": \"OMAPL137_Big\",\n  \"groups\": { \"Sources\": [\"outside.c\"] },\n  \"build\": { \"target\": \"OMAPL137_Big\", \"groups\": [\"Sources\"] },\n  \"toolchain\": \"auto\"\n}\n");
    {
        Project q, i, n;
        std::string error;
        check(q.load(folder, error) && !q.isCcs(), where + ": with OMAPL137_Big.pro beside it, the folder opens the .pro, GRIDE's own: " + error);
        check(i.loadCcsProject(folder, error) && i.isCcs() && i.ccsReading().config(ConfigDebug) && i.ccsReading().config(ConfigDebug)->sources.size() == kBuilt,
              where + ": Import reads the CCS project all the same: " + error);
        check(has(joined(i.ccsReport(ConfigDebug)), "OMAPL137_Big.pro beside it is a GRIDE project of its own"), where + ": and says the .pro is there, and what opening the folder gives");
        check(n.load(folder + "/.ccsproject", error) && n.isCcs(), where + ": its .ccsproject chosen in Open reads the CCS project too: " + error);
    }
    DeleteFileW(sys(p + L"\\OMAPL137_Big.pro").c_str());
    // no .pro made of its files, nor of the folder above
    {
        Project q;
        Outcome here = beginFromWhatIsThere(q, folder);
        check(!here.ok && has(here.message, "is a CCS project") && prosIn(p) == 0, where + ": no .pro is made in the CCS project's folder: " + here.message);
        const std::wstring above = p.substr(0, p.find_last_of(L'\\'));
        Project a;
        Outcome up = beginFromWhatIsThere(a, utf8(above));
        check(!up.ok && has(up.message, "OMAPL137_Big") && prosIn(above) == 0, where + ": nor in the folder above, which names it: " + up.message);
    }
}

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) return 2;
    const std::wstring work = argv[1], examples = argv[2];

    // ---- the XML reader -------------------------------------------------------------------------------------
    {
        ccs::XmlNode root;
        std::string why;
        const std::string sixteen("\xFF\xFE<\0a\0 \0x\0=\0'\0\xFC\0'\0>\0<\0b\0/\0>\0<\0/\0a\0>\0", 36);
        check(ccs::parseXml(sixteen, root, why) && root.name == "a" && root.attribute("x") == "\xC3\xBC" && root.child("b"), "XML: UTF-16 with its mark is read: " + why);
        check(ccs::parseXml("\xEF\xBB\xBF<a>t</a>", root, why) && root.text == "t", "XML: UTF-8 with its mark is read: " + why);
        check(ccs::parseXml("<a><![CDATA[x & <y>]]></a>", root, why) && root.text == "x & <y>", "XML: CDATA is text: " + root.text + why);
        check(ccs::parseXml("<?xml version=\"1.0\"?><!DOCTYPE a [ <!ENTITY e \"v\"> <!ELEMENT a ANY> ]><a>t</a>", root, why) && root.text == "t", "XML: a DOCTYPE with its subset is passed over: " + why);
        check(ccs::parseXml("<a>&#xFC;&#1575;</a>", root, why) && root.text == "\xC3\xBC\xD8\xA7", "XML: a character past ASCII by its number is kept");
    }

    // ---- the names: Urdu, a blank, past 260 -------------------------------------------------------------------
    const std::wstring latin = work + L"\\Proj \u00FC with space", urdu = work + L"\\\u0622\u063A\u0627\u0632";
    removeTree(latin);
    removeTree(urdu);
    removeTree(work + L"\\ws");
    const std::wstring big = makeProject(latin, L"OMAPL137_Big", false);
    const std::wstring other = makeProject(urdu, L"OMAPL137_Big", false);
    {
        const std::string u = utf8(other);
        check(path::isDirectory(u) && path::exists(u + "/.ccsproject") && ccs::isProject(u), "a folder named in Urdu is there, and a CCS project: " + u);
        std::vector<path::Entry> in = path::entries(utf8(urdu));
        bool seen = false;
        for (size_t i = 0; i < in.size(); ++i) seen = seen || in[i].name == "OMAPL137_Big";
        check(seen, "its entries are read");
        const std::string deep = utf8(big) + "/src/long/" + std::string(120, 'L') + "/" + std::string(120, 'M') + "/deep.c";
        FILE* f = path::open(deep, "rb");
        check(path::exists(deep) && f != 0, "a file past 260 characters is there and opens (" + number(deep.size()) + " characters)");
        if (f) std::fclose(f);
    }
    bigProject(big, "u-umlaut");
    bigProject(other, "Urdu");

    // ---- two configurations that are both copies: neither plainly Debug nor Release ---------------------------
    {
        const std::wstring copies = makeProject(work + L"\\Proj \u00FC with space", L"OMAPL137_Copies", true);
        Project q;
        std::string error;
        check(q.load(utf8(copies), error) && q.isCcs(), "copied configurations only: the project opens: " + error);
        const ccs::Config* debug = q.isCcs() ? q.ccsReading().config(ConfigDebug) : 0;
        const ccs::Config* release = q.isCcs() ? q.ccsReading().config(ConfigRelease) : 0;
        check(debug && release && debug->name == "DSP_Flash" && release->name == "Flash", "DSP_Flash (made from Debug) is GRIDE's Debug, Flash its Release");
        const std::string notes = q.isCcs() ? joined(q.ccsReading().notes) : std::string();
        check(has(notes, "configuration DSP_Flash is built as GRIDE's Debug") && has(notes, "configuration Flash is built as GRIDE's Release: the project has no Release configuration of its own"),
              "and both are said: " + notes);
        removeTree(copies);
    }

    // ---- the bigger project built COFF by CCS 5, and one big-endian: read on and opened (2026-12-24) ----------
    // White refused either outright, where Black and Grey read on with a note; the user's OMAP-L137 project is likely
    // a CCS 5 one built COFF - .ccsproject's isElfFormat false, OUTPUT_FORMAT=COFF in the tags, the COFF ABI stored
    {
        const std::wstring base = work + L"\\CCS5 \u00FC";
        const std::wstring coff = makeProject(base, L"OMAPL137_Coff", false);
        replacedIn(coff + L"\\.ccsproject", "<ccsVersion value=\"7.4.0\"/>", "<ccsVersion value=\"5.5.0\"/>");
        replacedIn(coff + L"\\.ccsproject", "<isElfFormat value=\"true\"/>", "<isElfFormat value=\"false\"/>");
        replacedIn(coff + L"\\.cproject", "OUTPUT_FORMAT=ELF", "OUTPUT_FORMAT=COFF");
        // the COFF ABI, in each compiler after its include path
        replacedIn(coff + L"\\.cproject", "/src/include\"/></option>\n",
                   "/src/include\"/></option>\n\t\t\t\t\t\t\t\t<option id=\"abi\" superClass=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.ABI\" "
                   "value=\"com.ti.ccstudio.buildDefinitions.C6000_8.2.compilerID.ABI.coffabi\" valueType=\"enumerated\"/>\n");
        const std::string folder = utf8(coff);
        Project q, byFile, byImport;
        std::string error;
        const bool loaded = q.load(folder, error) && q.isCcs();
        const std::string said = loaded ? joined(q.ccsReading().readOn) : error;
        check(loaded, "CCS 5, COFF: the folder opens as a CCS project: " + error);
        check(loaded && has(said, "OMAPL137_Coff builds COFF, and GRIDE's C6000 toolchain makes ELF only - built as ELF here") &&
                  has(said, "OMAPL137_Coff (Debug) uses the COFF ABI, and GRIDE's C6000 toolchain makes ELF only - built as ELF here") &&
                  has(said, "OMAPL137_Coff (Release) uses the COFF ABI") && !has(said, "(Debug) builds COFF") && q.ccsReading().readOn.size() == 3,
              "CCS 5, COFF: COFF said once, the COFF ABI for Debug and Release: " + said);
        check(loaded && has(joined(q.ccsReport(ConfigDebug)), "CCS project OMAPL137_Coff: OMAPL137_Coff builds COFF"), "CCS 5, COFF: said on the Console at open");
        const ccs::Config* debug = loaded ? q.ccsReading().config(ConfigDebug) : 0;
        check(debug && debug->sources.size() == kBuilt, "CCS 5, COFF: every source read, " + std::to_string(debug ? debug->sources.size() : 0));
        check(byFile.load(folder + "/.ccsproject", error) && byFile.isCcs(), "CCS 5, COFF: its .ccsproject chosen in Open opens it: " + error);
        check(byImport.loadCcsProject(folder, error) && byImport.isCcs(), "CCS 5, COFF: Import of its folder opens it: " + error);
        check(prosIn(coff) == 0, "CCS 5, COFF: no .pro made");

        const std::wstring big = makeProject(work + L"\\Big endian", L"OMAPL137_BE", false);
        replacedIn(big + L"\\.ccsproject", "<deviceEndianness value=\"little\"/>", "<deviceEndianness value=\"big\"/>");
        Project b;
        error.clear();
        check(b.load(utf8(big), error) && b.isCcs() &&
                  joined(b.ccsReading().readOn) == "OMAPL137_BE is big-endian, and GRIDE's C6000 toolchain is little-endian only - built little-endian here",
              "big-endian: the project opens, said once: " + error + (b.isCcs() ? joined(b.ccsReading().readOn) : std::string()));
        removeTree(base);
        removeTree(work + L"\\Big endian");
    }

    // ---- "ccs" in the user's settings.json ------------------------------------------------------------------
    {
        const std::string folder = utf8(big);
        Project fresh;
        std::string error;
        check(settings::ccsEnabled(), "a fresh settings.json: reading CCS projects is on (the installation's)");
        put(settingsFile(), "{ \"ccs\": { \"enabled\": false } }\n");
        Project off, named, imported, unsaid;
        check(!settings::ccsEnabled() && !off.load(folder, error) && has(error, "\"ccs\": { \"enabled\": true }") && has(error, "Import CCS project"),
              "\"ccs\" off: the folder is refused with the reason and the way round it: " + error);
        error.clear();
        check(named.load(folder + "/.project", error) && named.isCcs(), "\"ccs\" off: its .project chosen in Open reads it: " + error);
        check(imported.loadCcsProject(folder, error) && imported.isCcs(), "\"ccs\" off: Import reads it: " + error);
        check(prosIn(big) == 0, "\"ccs\" off: no .pro made");
        put(settingsFile(), "{ \"ccs\": { \"projects\": {} } }\n");
        check(settings::ccsEnabled() && unsaid.load(folder, error) && unsaid.isCcs(), "\"ccs\" holding no \"enabled\": the installation's on stands: " + error);
        DeleteFileW(settingsFile().c_str());
    }

    // ---- through a workspace whose folder cannot be written ---------------------------------------------------
    {
        const std::wstring ws = work + L"\\ws";
        const std::wstring member = makeProject(ws, L"OMAPL137_Big", false);
        makeDirs(ws + L"\\.metadata\\.plugins\\org.eclipse.core.resources\\.projects\\OMAPL137_Big");
        Project q, r;
        std::string error;
        check(q.load(utf8(member), error) && q.isCcs() && path::endsIn(q.file(), "OMAPL137_Big.pro") && there(ws + L"\\OMAPL137_Big.pro"),
              "a workspace's member opens through <workspace>\\OMAPL137_Big.pro: " + error + q.file());
        DeleteFileW((ws + L"\\OMAPL137_Big.pro").c_str());
        const std::wstring deny = L"icacls \"" + ws + L"\" /deny \"%USERNAME%:(WD,AD)\" >nul", allow = L"icacls \"" + ws + L"\" /remove:d \"%USERNAME%\" >nul";
        _wsystem(deny.c_str());
        check(r.load(utf8(member), error) && r.isCcs() && !there(ws + L"\\OMAPL137_Big.pro") && has(joined(r.ccsReport(ConfigDebug)), "could not be written"),
              "the workspace unwritable: read as its member all the same, and said: " + error);
        _wsystem(allow.c_str());
    }

    // ---- the five samples, with no .pro and no .gride beside them ---------------------------------------------
    {
        const char* const samples[] = { "Hello", "MathLib", "Sample", "SampleExt", "Timer" };
        const char* const built[] = { "hello.c", "mathlib.c;stats.c", "Math.cpp", "Math.cpp", "main.c;vectors.asm" };
        for (int s = 0; s < 5; ++s) {
            const std::wstring dir = examples + L"\\" + wide(samples[s]);
            removeTree(dir + L"\\.gride");
            WIN32_FIND_DATAW found;
            HANDLE all = FindFirstFileW((dir + L"\\*.pro").c_str(), &found);
            if (all != INVALID_HANDLE_VALUE) { do DeleteFileW((dir + L"\\" + found.cFileName).c_str()); while (FindNextFileW(all, &found)); FindClose(all); }
            const std::string folder = utf8(dir), name = samples[s];
            Project byFolder, byFile, byImport;
            std::string error;
            const bool a = byFolder.load(folder, error) && byFolder.isCcs();
            check(a, name + ": the folder, no .pro beside it, opens as a CCS project: " + error);
            if (a) {
                const ccs::Config* debug = byFolder.ccsReading().config(ConfigDebug);
                const ccs::Config* release = byFolder.ccsReading().config(ConfigRelease);
                check(debug && release && joined(names(debug->sources), ";") == built[s] && joined(names(release->sources), ";") == built[s],
                      name + ": Debug and Release build " + built[s] + ": " + (debug ? joined(names(debug->sources), ";") : std::string("-")));
            }
            check(byFile.load(folder + "/.ccsproject", error) && byFile.isCcs(), name + ": its .ccsproject chosen in Open: " + error);
            check(byImport.loadCcsProject(folder, error) && byImport.isCcs(), name + ": Import of its folder: " + error);
            check(prosIn(dir) == 0, name + ": no .pro made");
        }
        Project above;
        Outcome none = beginFromWhatIsThere(above, utf8(examples));
        check(!none.ok && has(none.message, "Hello") && prosIn(examples) == 0, "the samples' folder: no .pro made of it, its projects named: " + none.message);
    }

    // a third argument "keep" leaves the projects made, to be looked at
    if (argc < 4 || std::wstring(argv[3]) != L"keep") {
        removeTree(latin);
        removeTree(urdu);
        removeTree(work + L"\\ws");
    }
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
