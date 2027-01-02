#include "project.h"

#include <algorithm>
#include <unordered_set>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "block.h"
#include "json.h"
#include "path.h"
#include "settings.h"
#include "ccs/ccsworkspace.h"

namespace editor {

namespace {

std::string withSlashes(const std::string& text) { return path::withSlashes(text); }

// ---- GRIDE's own changes to a CCS project (2026-12-17, the user's "Keep changes in workspace") ----------------
// Kept in the file beside the project, <folder>/.gride/edits.json (2026-12-18, the user's "one file beside the
// project", shared by the three outlooks; the block reads and writes it), laid over what CCS's files say each time
// they are read; CCS's files are never written. The shape is the one Black and Grey keep (project.h).

const char* const kCcsConfigNames[ConfigCount] = { "Debug", "Release" };

bool rootedPath(const std::string& p) { return !p.empty() && (p[0] == '/' || p[0] == '\\' || (p.size() > 1 && p[1] == ':')); }

// where an entry of the changes is: from the project's folder unless rooted; '/' between names, none at the end
std::string placeOf(const std::string& dir, const std::string& entry) {
    std::string e = withSlashes(entry);
    std::string out = withSlashes(path::absolute(rootedPath(e) ? e : path::join(dir, e)));
    while (out.size() > 3 && out[out.size() - 1] == '/') out.resize(out.size() - 1);
    return out;
}

// one place, however written: "../inc/", "..\inc" and "C:/p/inc" from C:/p/x are one, case aside
bool samePlace(const std::string& dir, const std::string& a, const std::string& b) {
    return path::lower(placeOf(dir, a)) == path::lower(placeOf(dir, b));
}

// how the changes name a place: relative to the project's folder inside it, else whole
std::string entryFor(const std::string& dir, const std::string& place) {
    const std::string whole = placeOf(dir, place);
    std::string rel = path::relativeTo(whole, dir);
    if (!rel.empty() && rel != "." && rel.compare(0, 2, "..") != 0) return withSlashes(rel);
    return whole;
}

std::vector<std::string> textsOf(const Json& list) {
    std::vector<std::string> out;
    for (size_t i = 0; i < list.size(); ++i) {
        std::string t = list.at(i).text(std::string());
        size_t a = t.find_first_not_of(" \t\r\n"), b = t.find_last_not_of(" \t\r\n");
        if (a != std::string::npos) out.push_back(t.substr(a, b - a + 1));
    }
    return out;
}

Json listJson(const std::vector<std::string>& items) {
    Json out = Json::array();
    for (size_t i = 0; i < items.size(); ++i) out.push(Json::fromText(items[i]));
    return out;
}

bool hasPlace(const std::vector<std::string>& list, const std::string& dir, const std::string& entry) {
    for (size_t i = 0; i < list.size(); ++i) if (samePlace(dir, list[i], entry)) return true;
    return false;
}

bool hasText(const std::vector<std::string>& list, const std::string& text) {
    return std::find(list.begin(), list.end(), text) != list.end();
}

// every entry of `list` at that place taken out; whether there was one
bool dropPlace(std::vector<std::string>& list, const std::string& dir, const std::string& entry) {
    bool found = false;
    for (size_t i = 0; i < list.size();) {
        if (samePlace(dir, list[i], entry)) { list.erase(list.begin() + static_cast<long>(i)); found = true; }
        else ++i;
    }
    return found;
}

// a configuration's object among the changes, by its name, case aside; null when it has none
const Json* ccsConfigEdits(const Json& edits, Configuration which) {
    const Json& all = edits.get("configurations");
    for (size_t i = 0; i < all.size(); ++i)
        if (path::lower(all.keyAt(i)) == path::lower(kCcsConfigNames[which]) && all.valueAt(i).is(Json::Object)) return &all.valueAt(i);
    return 0;
}

// what a file added to the project is: built, linked, or only shown (a header, a note)
enum EditKind { EditSource, EditLibrary, EditShown };
EditKind editKindOf(const std::string& name) {
    if (path::endsIn(name, ".lib") || path::endsIn(name, ".a") || path::endsIn(name, ".obj") || path::endsIn(name, ".o")) return EditLibrary;
    if (sourceLanguageFor(name) != LangPlain || path::endsIn(name, ".asm") || path::endsIn(name, ".s")) return EditSource;
    return EditShown;
}

bool isRuntimeName(const std::string& lib) {
    const std::string leaf = path::lower(path::filename(lib));
    return leaf == "libc.a" || leaf.compare(0, 7, "rts6740") == 0 || leaf == "rts6x.lib" || leaf == "rts6xd.lib";
}

// a library of the link, as Grey and the block read one: a bare name lying in the project's folder is that file, and
// compares by its place, as any path does; a bare name not lying there (libc.a) is the linker's to search for, and
// compares as text, case aside (the review of 2026-12-17: foo.lib in the folder never met C:/p/foo.lib)
bool bareName(const std::string& dir, const std::string& lib) {
    return lib.find('/') == std::string::npos && lib.find('\\') == std::string::npos && !path::exists(path::join(dir, lib));
}
bool sameLibrary(const std::string& dir, const std::string& a, const std::string& b) {
    const bool sa = bareName(dir, a), sb = bareName(dir, b);
    if (sa || sb) return sa && sb && path::lower(a) == path::lower(b);
    return samePlace(dir, a, b);
}
bool hasLibrary(const std::vector<std::string>& list, const std::string& dir, const std::string& entry) {
    for (size_t i = 0; i < list.size(); ++i) if (sameLibrary(dir, list[i], entry)) return true;
    return false;
}
bool dropLibrary(std::vector<std::string>& list, const std::string& dir, const std::string& entry) {
    bool found = false;
    for (size_t i = 0; i < list.size();) {
        if (sameLibrary(dir, list[i], entry)) { list.erase(list.begin() + static_cast<long>(i)); found = true; }
        else ++i;
    }
    return found;
}
// how the changes name a library: a bare name as written, a path as the other lists name a place
std::string libraryEntry(const std::string& dir, const std::string& lib) { return bareName(dir, lib) ? lib : entryFor(dir, lib); }

// a library the changes add: before the runtime, which the link takes last
void addLibrary(std::vector<std::string>& libraries, const std::string& place) {
    for (size_t i = 0; i < libraries.size(); ++i)
        if (isRuntimeName(libraries[i])) { libraries.insert(libraries.begin() + static_cast<long>(i), place); return; }
    libraries.push_back(place);
}

// CCS's list less the changes' "remove", then their "add" not already there; a remove CCS no longer has is said
void editPlaces(std::vector<std::string>& list, const Json& change, const std::string& dir, const std::string& what,
                std::vector<std::string>& notes) {
    const std::vector<std::string> remove = textsOf(change.get("remove")), add = textsOf(change.get("add"));
    for (size_t k = 0; k < remove.size(); ++k)
        if (!dropPlace(list, dir, remove[k])) notes.push_back(what + ": GRIDE's change takes " + remove[k] + " out, and the CCS project no longer has it there");
    for (size_t k = 0; k < add.size(); ++k)
        if (!hasPlace(list, dir, add[k])) list.push_back(placeOf(dir, add[k]));
}

void editTexts(std::vector<std::string>& list, const Json& change, const std::string& what, std::vector<std::string>& notes) {
    const std::vector<std::string> remove = textsOf(change.get("remove")), add = textsOf(change.get("add"));
    for (size_t k = 0; k < remove.size(); ++k) {
        std::vector<std::string>::iterator at = std::find(list.begin(), list.end(), remove[k]);
        if (at == list.end()) notes.push_back(what + ": GRIDE's change takes " + remove[k] + " out, and the CCS project no longer has it");
        else list.erase(std::remove(list.begin(), list.end(), remove[k]), list.end());
    }
    for (size_t k = 0; k < add.size(); ++k) if (!hasText(list, add[k])) list.push_back(add[k]);
}

// **The changes laid over a reading**: the files the project holds, then each configuration's include folders,
// defines and the files it leaves out. The options are the Project's (fillFromCcs).
void layCcsEdits(ccs::Reading& r, const Json& edits, std::vector<std::string>& notes) {
    if (!edits.is(Json::Object)) return;
    const std::string dir = r.dir;
    // out of the project: shown nowhere, built nowhere, linked nowhere
    const std::vector<std::string> gone = textsOf(edits.get("files").get("remove"));
    for (size_t k = 0; k < gone.size(); ++k) {
        bool found = dropPlace(r.headers, dir, gone[k]);
        found = dropPlace(r.linked, dir, gone[k]) || found;
        found = dropPlace(r.notBuilt, dir, gone[k]) || found;
        for (size_t c = 0; c < r.configs.size(); ++c) {
            found = dropPlace(r.configs[c].sources, dir, gone[k]) || found;
            found = dropPlace(r.configs[c].excluded, dir, gone[k]) || found;
            found = dropPlace(r.configs[c].link.libraries, dir, gone[k]) || found;
        }
        if (!found) notes.push_back("GRIDE's change takes " + gone[k] + " out of the project, and the CCS project no longer has it");
    }
    // into the project: a source built in every configuration, a library linked by every one, anything else shown
    const std::vector<std::string> added = textsOf(edits.get("files").get("add"));
    for (size_t k = 0; k < added.size(); ++k) {
        const std::string place = placeOf(dir, added[k]);
        const EditKind kind = editKindOf(place);
        if (kind == EditShown) {
            const std::string shown = entryFor(dir, place);
            if (!hasPlace(r.headers, dir, shown)) r.headers.push_back(shown);
            continue;
        }
        for (size_t c = 0; c < r.configs.size(); ++c) {
            ccs::Config& config = r.configs[c];
            dropPlace(config.excluded, dir, place);
            if (kind == EditSource && !hasPlace(config.sources, dir, place)) config.sources.push_back(place);
            if (kind == EditLibrary && !hasPlace(config.link.libraries, dir, place)) addLibrary(config.link.libraries, place);
        }
    }
    // each configuration's own
    for (size_t c = 0; c < r.configs.size(); ++c) {
        ccs::Config& config = r.configs[c];
        const Json* mine = ccsConfigEdits(edits, config.which);
        if (!mine) continue;
        editPlaces(config.includes, mine->get("includes"), dir, config.name + "'s include folders", notes);
        editTexts(config.defines, mine->get("defines"), config.name + "'s defines", notes);
        // the libraries it links (2026-12-17, Project > Libraries): CCS's, less "remove", then "add"
        {
            const std::vector<std::string> remove = textsOf(mine->get("libraries").get("remove")), add = textsOf(mine->get("libraries").get("add"));
            for (size_t k = 0; k < remove.size(); ++k)
                if (!dropLibrary(config.link.libraries, dir, remove[k]))
                    notes.push_back(config.name + "'s libraries: GRIDE's change takes " + remove[k] + " out, and the CCS project no longer links it");
            for (size_t k = 0; k < add.size(); ++k)
                if (!hasLibrary(config.link.libraries, dir, add[k])) addLibrary(config.link.libraries, bareName(dir, add[k]) ? add[k] : placeOf(dir, add[k]));
        }
        // left out of this configuration's build
        const std::vector<std::string> out = textsOf(mine->get("exclude").get("add"));
        for (size_t k = 0; k < out.size(); ++k) {
            bool built = dropPlace(config.sources, dir, out[k]);
            built = dropPlace(config.link.libraries, dir, out[k]) || built;
            if (!built) notes.push_back(config.name + ": GRIDE's change leaves " + out[k] + " out of the build, and the configuration does not build it");
            if (!hasPlace(config.excluded, dir, out[k])) config.excluded.push_back(entryFor(dir, out[k]));
        }
        // built here, where CCS leaves it out
        const std::vector<std::string> in = textsOf(mine->get("exclude").get("remove"));
        for (size_t k = 0; k < in.size(); ++k) {
            const std::string place = placeOf(dir, in[k]);
            dropPlace(config.excluded, dir, place);
            if (!path::exists(place)) { notes.push_back(config.name + ": GRIDE's change builds " + in[k] + ", and it is not on this machine"); continue; }
            const EditKind kind = editKindOf(place);
            if (kind == EditSource && !hasPlace(config.sources, dir, place)) config.sources.push_back(place);
            if (kind == EditLibrary && !hasPlace(config.link.libraries, dir, place)) addLibrary(config.link.libraries, place);
        }
    }
}

// whether CCS's reading holds a file anywhere: shown, built, left out, linked
bool ccsHolds(const ccs::Reading& r, const std::string& entry) {
    if (hasPlace(r.headers, r.dir, entry) || hasPlace(r.linked, r.dir, entry) || hasPlace(r.notBuilt, r.dir, entry)) return true;
    for (size_t c = 0; c < r.configs.size(); ++c)
        if (hasPlace(r.configs[c].sources, r.dir, entry) || hasPlace(r.configs[c].excluded, r.dir, entry) ||
            hasPlace(r.configs[c].link.libraries, r.dir, entry)) return true;
    return false;
}

bool configBuilds(const ccs::Config& config, const std::string& dir, const std::string& entry) {
    return hasPlace(config.sources, dir, entry) || hasPlace(config.link.libraries, dir, entry);
}

// {"add": [...], "remove": [...]} with what is empty left out
Json addRemove(const std::vector<std::string>& add, const std::vector<std::string>& remove) {
    Json out = Json::object();
    if (!add.empty()) out.set("add", listJson(add));
    if (!remove.empty()) out.set("remove", listJson(remove));
    return out;
}

// **The changes normalised** against a fresh reading of CCS's files: an add CCS already has, a remove CCS no longer has,
// an option equal to CCS's, an empty object - each dropped; nothing at all when nothing is changed.
Json normalisedCcsEdits(const ccs::Reading& raw, const Json& edits, const options::Store& ccsOptions) {
    const std::string& dir = raw.dir;
    Json out = Json::object();
    std::vector<std::string> filesAdd, filesRemove;
    {
        const std::vector<std::string> add = textsOf(edits.get("files").get("add")), remove = textsOf(edits.get("files").get("remove"));
        for (size_t k = 0; k < remove.size(); ++k)
            if (ccsHolds(raw, remove[k]) && !hasPlace(filesRemove, dir, remove[k])) filesRemove.push_back(entryFor(dir, remove[k]));
        for (size_t k = 0; k < add.size(); ++k)
            if (!ccsHolds(raw, add[k]) && !hasPlace(filesAdd, dir, add[k]) && !hasPlace(filesRemove, dir, add[k])) filesAdd.push_back(entryFor(dir, add[k]));
        Json files = addRemove(filesAdd, filesRemove);
        if (files.size() > 0) out.set("files", files);
    }
    Json configs = Json::object();
    for (size_t c = 0; c < raw.configs.size(); ++c) {
        const ccs::Config& rc = raw.configs[c];
        const Json* mine = ccsConfigEdits(edits, rc.which);
        if (!mine) continue;
        Json kept = Json::object();
        {
            std::vector<std::string> add, remove;
            const std::vector<std::string> a = textsOf(mine->get("includes").get("add")), r = textsOf(mine->get("includes").get("remove"));
            for (size_t k = 0; k < r.size(); ++k) if (hasPlace(rc.includes, dir, r[k]) && !hasPlace(remove, dir, r[k])) remove.push_back(entryFor(dir, r[k]));
            for (size_t k = 0; k < a.size(); ++k) if (!hasPlace(rc.includes, dir, a[k]) && !hasPlace(add, dir, a[k])) add.push_back(entryFor(dir, a[k]));
            Json j = addRemove(add, remove);
            if (j.size() > 0) kept.set("includes", j);
        }
        {
            std::vector<std::string> add, remove;
            const std::vector<std::string> a = textsOf(mine->get("defines").get("add")), r = textsOf(mine->get("defines").get("remove"));
            for (size_t k = 0; k < r.size(); ++k) if (hasText(rc.defines, r[k]) && !hasText(remove, r[k])) remove.push_back(r[k]);
            for (size_t k = 0; k < a.size(); ++k) if (!hasText(rc.defines, a[k]) && !hasText(add, a[k])) add.push_back(a[k]);
            Json j = addRemove(add, remove);
            if (j.size() > 0) kept.set("defines", j);
        }
        {
            std::vector<std::string> add, remove;
            const std::vector<std::string> a = textsOf(mine->get("libraries").get("add")), r = textsOf(mine->get("libraries").get("remove"));
            for (size_t k = 0; k < r.size(); ++k) if (hasLibrary(rc.link.libraries, dir, r[k]) && !hasLibrary(remove, dir, r[k])) remove.push_back(libraryEntry(dir, r[k]));
            for (size_t k = 0; k < a.size(); ++k) if (!hasLibrary(rc.link.libraries, dir, a[k]) && !hasLibrary(add, dir, a[k])) add.push_back(libraryEntry(dir, a[k]));
            Json j = addRemove(add, remove);
            if (j.size() > 0) kept.set("libraries", j);
        }
        {
            Json o = Json::object();
            const Json& given = mine->get("options");
            for (size_t i = 0; i < given.size(); ++i) {
                const std::string id = given.keyAt(i), value = given.valueAt(i).text(std::string());
                if (!options::find(id) || path::endsIn(id, ".defines")) continue;
                if (value != ccsOptions.value(rc.which, id)) o.set(id, Json::fromText(value));
            }
            if (o.size() > 0) kept.set("options", o);
        }
        {
            // left out: what this configuration would build; built again: what it would not
            std::vector<std::string> add, remove;
            const std::vector<std::string> a = textsOf(mine->get("exclude").get("add")), r = textsOf(mine->get("exclude").get("remove"));
            // a file taken out of the project, or gone from the disk, has nothing left to leave out or build again
            for (size_t k = 0; k < a.size(); ++k)
                if ((configBuilds(rc, dir, a[k]) || hasPlace(filesAdd, dir, a[k])) && !hasPlace(filesRemove, dir, a[k]) &&
                    !hasPlace(add, dir, a[k])) add.push_back(entryFor(dir, a[k]));
            for (size_t k = 0; k < r.size(); ++k)
                if (path::exists(placeOf(dir, r[k])) && !configBuilds(rc, dir, r[k]) && !hasPlace(filesAdd, dir, r[k]) && !hasPlace(filesRemove, dir, r[k]) &&
                    !hasPlace(remove, dir, r[k]) && !hasPlace(add, dir, r[k])) remove.push_back(entryFor(dir, r[k]));
            Json j = addRemove(add, remove);
            if (j.size() > 0) kept.set("exclude", j);
        }
        if (kept.size() > 0) configs.set(kCcsConfigNames[rc.which], kept);
    }
    if (configs.size() > 0) out.set("configurations", configs);
    return out;
}

// the object at `key` of `parent`, or a new one
// GRIDE's changes with the options they name by a former name ("cpp11.opt") under the names they have now
Json optionNamesNow(const Json& edits) {
    const Json& configs = edits.get("configurations");
    if (!configs.is(Json::Object)) return edits;
    Json all = configs;
    for (size_t c = 0; c < configs.size(); ++c) {
        const Json& given = configs.valueAt(c).get("options");
        if (!given.is(Json::Object)) continue;
        Json now = Json::object();
        for (size_t i = 0; i < given.size(); ++i) {
            const std::string id = options::nameNow(given.keyAt(i));
            if (id == given.keyAt(i) || !given.has(id)) now.set(id, given.valueAt(i));
        }
        Json one = configs.valueAt(c);
        one.set("options", now);
        all.set(configs.keyAt(c), one);
    }
    Json r = edits;
    r.set("configurations", all);
    return r;
}

Json objectAt(const Json& parent, const std::string& key) {
    return parent.get(key).is(Json::Object) ? parent.get(key) : Json::object();
}


const char* languageWord(Language lang) {
    if (lang == LangC) return "C";
    if (lang == LangCpp) return "C++";
    if (lang == LangShalimar) return "Shalimar";
    return "text";
}

}

Project::Project()
    : loaded_(false), toolchain_(ToolAuto),
      arch_(hostArch()) {
    indent_.width = settings::indentWidth();
    indent_.tabs = settings::indentTabs();
}


static bool namedPro(const std::string& name) {
    const std::string suffix = Project::suffix();
    if (name.size() <= suffix.size()) return false;

    size_t at = name.size() - suffix.size();
    for (size_t i = 0; i < suffix.size(); ++i) {
        char a = name[at + i], b = suffix[i];
        if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
        if (a != b) return false;
    }
    return true;
}

const char* Project::suffix() { return ".pro"; }

std::vector<std::string> Project::projectFilesIn(const std::string& directory) {
    std::vector<std::string> found;
    std::string base = path::absolute(directory);

    std::vector<path::Entry> here = path::entries(base);
    for (size_t i = 0; i < here.size(); ++i) {
        if (here[i].directory || !namedPro(here[i].name)) continue;
        found.push_back(base + "/" + here[i].name);
    }

    std::sort(found.begin(), found.end());
    return found;
}

std::string Project::fileIn(const std::string& directory) {
    std::vector<std::string> named = projectFilesIn(directory);
    if (!named.empty()) return named[0];
    return std::string();
}

std::string Project::absolute(const std::string& rel) const {
    if (root_.empty()) return rel;
    // A CCS project's linked file is named absolutely, and joins nothing.
    if (rel[0] == '/' || (rel.size() > 1 && rel[1] == ':')) return rel;
    return root_ + "/" + rel;
}

std::string Project::relative(const std::string& file) const {
    std::string out = path::relativeTo(file, root_);
    // A file outside the root - a CCS project's linked source, its program in the temporary
    // directory - is named whole rather than by a chain of "..", which is how its group holds it.
    if (out.empty() || out.compare(0, 2, "..") == 0) return withSlashes(file);
    return out;
}

void Project::begin(const std::string& dir, const std::string& name) {
    root_ = path::absolute(dir);
    file_ = root_ + "/" + name + suffix();
    name_ = name;
    read_ = Json();
    groups_.clear();
    exclude_.clear();
    note_.clear();
    includes_.clear();
    libraries_.clear();
    open_.clear();
    emulateOnly_ = false;
    structAlignment_ = 8;
    structAlignmentUnread_ = false;
    options_ = options::Store();
    options::setActive(&options_);
    ccs_ = false;
    ccsWorkspace_.clear();
    indentSaid_ = false;
    indent_.width = settings::indentWidth();
    indent_.tabs = settings::indentTabs();

    Group all;
    all.name = "Sources";
    groups_.push_back(all);

    // A new project builds what it holds: its one group, into a program of
    // its own name. Without this F4 refused every project made here and
    // sent its maker to write the entry by hand.
    target_ = Target();
    target_.name = name;
    target_.groups.push_back(all.name);

    loaded_ = true;
}

namespace {

// The line with its comments taken out - a block comment carried across
// lines by `inComment` - so that a `main(` inside one does not count.
std::string uncommented(const std::string& line, Language lang, bool& inComment) {
    std::string out;
    for (size_t i = 0; i < line.size(); ++i) {
        if (inComment) {
            if (line.compare(i, 2, "*/") == 0) { inComment = false; ++i; }
            continue;
        }
        if (lang != LangShalimar && line.compare(i, 2, "/*") == 0) { inComment = true; ++i; continue; }
        if (lang != LangShalimar && line.compare(i, 2, "//") == 0) break;
        out += line[i];
    }
    return out;
}

// Whether a line defines main: C and C++ spell it `main(` and not as a
// declaration ending in ';'; Shalimar as `fun <> = main()`.
bool definesMain(const std::string& line, Language lang) {
    size_t at = line.find("main");
    if (at == std::string::npos) return false;
    if (lang == LangShalimar) return line.find("fun") != std::string::npos && line.find("main()", at) == at;

    if (at > 0 && (std::isalnum(static_cast<unsigned char>(line[at - 1])) || line[at - 1] == '_')) return false;
    size_t paren = line.find_first_not_of(" \t", at + 4);
    if (paren == std::string::npos || line[paren] != '(') return false;
    size_t last = line.find_last_not_of(" \t\r");
    return last == std::string::npos || line[last] != ';';
}

}

// "Treat .c as .cpp": a C++ project's .c files are C++ where the settings say so, or the project itself does (a CCS
// project's --cpp_default, which needs no .cpp beside it). A C++ project is one that holds a C++ source.
bool Project::treatsCAsCpp() const {
    // a CCS project is compiled as CCS compiles it: its .c files C unless its --cpp_default says C++ (the review of
    // 2026-12-14 - a .cpp beside them made them C++, where the mapping said "a .c file is C, for c90")
    if (ccs_) {
        for (size_t c = 0; c < ccsReading_.configs.size(); ++c) if (ccsReading_.configs[c].cppDefault) return true;
        return false;
    }
    // one compiler to a project (compile 1.12, the user's rule of 2026-12-10): a C++ file makes its .c files C++, with
    // the setting or without it - the block's one rule (compile 1.14): a C++ source, or a .hpp .hh .hxx .h++ header
    std::vector<std::string> all;
    for (size_t i = 0; i < groups_.size(); ++i) all.insert(all.end(), groups_[i].files.begin(), groups_[i].files.end());
    if (block::problem().empty()) return !block::cppFileOf(all).empty();
    static const char* const cpp[] = { ".cpp", ".cc", ".cxx", ".c++", ".hpp", ".hh", ".hxx", ".h++" };
    for (size_t i = 0; i < all.size(); ++i)
        for (size_t k = 0; k < sizeof cpp / sizeof *cpp; ++k) if (path::endsIn(all[i], cpp[k])) return true;
    return false;
}

std::string Project::mainFile() const {
    for (size_t i = 0; i < groups_.size(); ++i)
        for (size_t j = 0; j < groups_[i].files.size(); ++j) {
            const std::string& relative = groups_[i].files[j];
            Language lang = sourceLanguageFor(relative);
            if (lang == LangPlain) continue;

            FILE* in = path::open(absolute(relative), "rb");
            if (!in) continue;
            char line[1024];
            bool found = false, inComment = false;
            while (!found && std::fgets(line, sizeof line, in))
                found = definesMain(uncommented(line, lang, inComment), lang);
            std::fclose(in);
            if (found) return relative;
        }
    return std::string();
}

std::string Project::fileToOpen() const {
    if (!open_.empty() && path::exists(absolute(open_))) return open_;
    std::string main = mainFile();
    if (!main.empty()) return main;
    for (size_t i = 0; i < groups_.size(); ++i)
        for (size_t j = 0; j < groups_[i].files.size(); ++j)
            if (path::exists(absolute(groups_[i].files[j]))) return groups_[i].files[j];
    return std::string();
}

std::vector<std::string> Project::absoluteIncludes(const path::Names* names) const {
    std::vector<std::string> out;
    // A CCS project's include folders are the configuration's own: both configurations' were given, Debug's first, so
    // a Release build read Debug's config.h where each had one (the review of 2026-12-02).
    if (ccs_) {
        const ccs::Config* one = ccsReading_.config(settings::configuration() == "release" ? ConfigRelease : ConfigDebug);
        if (one) {
            for (size_t i = 0; i < one->includes.size(); ++i) out.push_back(path::absolute(absolute(one->includes[i])));
            return out;
        }
    }
    for (size_t i = 0; i < includes_.size(); ++i)
        out.push_back(path::absolute(absolute(names ? names->expand(includes_[i]) : includes_[i])));
    return out;
}

std::vector<std::string> Project::absoluteLibraries(const path::Names* names) const {
    std::vector<std::string> out;
    for (size_t i = 0; i < libraries_.size(); ++i)
        out.push_back(path::absolute(absolute(names ? names->expand(libraries_[i]) : libraries_[i])));
    return out;
}

/*  **An argument that names a file is resolved; one that does not is left
 *  alone.** `-q` and `-run` are not paths and must reach the program as
 *  written, so only an entry that matches something on disk under the root is
 *  made absolute. The program is run from the root, so a relative path would
 *  usually work anyway - usually, because the emulated target runs the program
 *  somewhere else. */
std::vector<std::string> Project::absoluteTargetArgs() const {
    std::vector<std::string> out;
    for (size_t i = 0; i < target_.args.size(); ++i) {
        const std::string& one = target_.args[i];
        std::string full = path::absolute(absolute(one));
        out.push_back(path::exists(full) ? full : one);
    }
    return out;
}

namespace {

// A .pro beside a CCS project read all the same: which of the two opening the folder gives.
std::string besideNote(const std::string& pro) {
    return path::filename(pro) + " beside it is a GRIDE project of its own, and opening the folder (Project > Open on the folder, " +
           "Project > Recent) opens that one - rename or remove " + path::filename(pro) + " to have the folder open as this CCS project";
}

}

bool Project::load(const std::string& dir, std::string& error) {
    error.clear();
    loaded_ = false;
    ccsOpenNote_.clear();

    std::string base = path::absolute(dir);
    ccs_ = false;
    ccsWorkspace_.clear();

    // **A CCS project folder** - or one of its three files named outright. A .pro beside them wins when the folder is
    // opened: that is GRIDE's own. One of the three files named reads the CCS project whatever .pro is there - it is
    // what was chosen (the user's "Opening a ccs project's .ccsproject files, it was unable to load that project",
    // 2026-12-24). One registered in the workspace it sits in opens through <workspace>/<project>.pro, written if it
    // is not there, and needs no switch; one alone needs "ccs" on, unless named.
    {
        const bool named = !path::isDirectory(base) && ccs::isProjectFile(base);
        std::string folder = path::isDirectory(base) ? base : named ? path::parent(base) : std::string();
        if (!folder.empty() && ccs::isProject(folder) && (named || fileIn(folder).empty())) {
            std::string workspace = ccs::workspaceOf(folder);
            if (!workspace.empty()) {
                ccs::Workspace ws;
                if (!ccs::readWorkspace(workspace, ws, error)) return false;
                for (size_t i = 0; i < ws.projects.size(); ++i) {
                    if (!path::same(ws.projects[i].location, folder)) continue;
                    std::string pro;
                    if (ccs::writePro(workspace, ws.projects[i].name, pro, error)) return load(pro, error);
                    // a workspace that cannot be written (2026-12-24): the project read as its member all the same,
                    // where "cannot write" refused it
                    const std::string why = error;
                    error.clear();
                    if (!loadCcs(folder, error, workspace)) return false;
                    ccsOpenNote_ = "read as a member of the workspace " + ws.dir + " without " + path::filename(pro) + ", which could not be written there (" + why + ")";
                    return true;
                }
            }
            if (named || settings::ccsEnabled()) {
                if (!loadCcs(folder, error)) return false;
                const std::string pro = fileIn(folder);
                if (!pro.empty()) ccsOpenNote_ = besideNote(pro);
                return true;
            }
            error = folder + " is a CCS project, and White reads one by its folder only with \"ccs\": { \"enabled\": true } in "
                    "%APPDATA%\\GRIDE\\settings.json - Project > Import CCS project, or choosing its .project in Project > Open, reads it";
            return false;
        }
        // Eclipse's .project without CCS's .ccsproject: said, where a .pro was made of the folder's files instead
        if (!folder.empty() && fileIn(folder).empty() && !ccs::isProject(folder) &&
            (path::exists(path::join(folder, ".project")) || path::exists(path::join(folder, ".ccsproject")))) {
            ccs::Reading none;
            ccs::read(folder, none, error);
            return false;
        }
    }

    // **A CCS workspace is not a project**, even with .pro files in it: one of its projects is opened, through its .pro.
    if (path::isDirectory(base) && ccs::isWorkspace(base)) {
        ccs::Workspace ws;
        if (!ccs::readWorkspace(base, ws, error)) return false;
        std::string names;
        for (size_t i = 0; i < ws.projects.size(); ++i) names += (i ? ", " : "") + ws.projects[i].name;
        error = path::filename(base) + " is a CCS workspace, not a project - open one of its projects: " +
                (names.empty() ? std::string("it has none GRIDE can build") : names);
        return false;
    }

    std::string path;
    if (path::isDirectory(base)) {
        path = fileIn(base);
        if (path.empty()) return false;
    } else {

        // <workspace>/<project>.pro not written yet - named on a command line, where nothing lists them:
        // the workspace has that project, so the .pro is written and read.
        if (!path::exists(base) && namedPro(path::filename(base)) && ccs::isWorkspace(path::parent(base))) {
            std::string name = path::filename(base), pro;
            name.resize(name.size() - std::string(suffix()).size());
            ccs::Workspace ws;
            if (ccs::readWorkspace(path::parent(base), ws, error) && ws.project(name)) {
                if (!ccs::writePro(ws.dir, name, pro, error)) return false;
            } else if (error.empty()) {
                error = path::filename(path::parent(base)) + " is a CCS workspace with no project " + name;
                return false;
            }
        }
        if (!path::exists(base)) return false;
        path = base;
        base = path::parent(base);
    }

    FILE* in = path::open(path, "rb");
    if (!in) return false;

    std::string text;
    char chunk[4096];
    size_t got;
    while ((got = std::fread(chunk, 1, sizeof chunk, in)) > 0) text.append(chunk, got);
    std::fclose(in);

    std::string why;
    Json root = Json::parse(text, why);
    if (!why.empty()) {
        error = path::filename(path) + ": " + why;
        return false;
    }
    if (!root.is(Json::Object)) {
        error = path::filename(path) + ": the file should hold one object";
        return false;
    }

    // One project of a CCS workspace: the .pro names it, and the project is read as CCS keeps it.
    if (root.get("ccs").is(Json::Object)) return loadWorkspacePro(path, root.get("ccs"), error);

    root_ = base;
    file_ = path;
    read_ = root;
    name_ = root.get("name").text(path::filename(base));
    toolchain_ = toolchainFrom(root.get("toolchain").text("auto"));

    // **Another machine's host target means this machine's.** A project moves between the hosts
    // - CXX1Lab.pro, written on a Mac, opened on the Windows box - and `arm64-darwin` there only
    // reaches -S. The emulated target is bound to no machine and stays; the file is not rewritten until a target is chosen.
    arch_ = root.get("arch").text(hostArch());
    if (isHostArch(arch_) && arch_ != hostArch()) arch_ = hostArch();

    indentSaid_ = root.has("indent") || root.has("tabs");
    indent_.width = static_cast<size_t>(root.get("indent").integer(static_cast<long>(settings::indentWidth())));
    if (indent_.width < 1 || indent_.width > 16) indent_.width = 4;
    indent_.tabs = root.get("tabs").boolean(settings::indentTabs());

    groups_.clear();
    const Json& groups = root.get("groups");
    for (size_t i = 0; i < groups.size(); ++i) {
        Group group;
        group.name = groups.keyAt(i);

        const Json& entry = groups.valueAt(i);
        const Json& files = entry.is(Json::Object) ? entry.get("files") : entry;
        if (entry.is(Json::Object))
            group.toolchain = toolchainFrom(entry.get("toolchain").text("auto"));
        for (size_t j = 0; j < files.size(); ++j) {
            std::string relative = withSlashes(files.at(j).text());
            if (relative.empty()) continue;

            std::string reason;
            if (!allows(relative, reason)) {
                if (error.empty()) error = relative + ": " + reason;
                continue;
            }
            // the entry as written; a name is its own file until the block has said what the entries give
            group.entries.push_back(relative);
            if (relative.find_first_of("*?") == std::string::npos) group.files.push_back(relative);
        }
        groups_.push_back(group);
    }
    if (groups_.empty()) {
        Group all;
        all.name = "Sources";
        groups_.push_back(all);
    }
    exclude_.clear();
    const Json& excluded = root.get("exclude");
    for (size_t i = 0; i < excluded.size(); ++i)
        if (!excluded.at(i).text().empty()) exclude_.push_back(withSlashes(excluded.at(i).text()));
    note_.clear();
    resolveFiles();

    includes_.clear();
    const Json& includes = root.get("include");
    for (size_t i = 0; i < includes.size(); ++i) {
        std::string named = withSlashes(includes.at(i).text());
        if (!named.empty()) includes_.push_back(named);
    }
    open_ = withSlashes(root.get("open").text(std::string()));
    emulateOnly_ = root.get("emulateOnly").boolean(false);
    // "structAlignment": a value that is none of 1 2 4 8 16 builds as 8 and stays in the file as written
    {
        const int aligned = structAlignmentOf(root.get("structAlignment"));
        structAlignment_ = aligned == 0 ? 8 : aligned;
        structAlignmentUnread_ = aligned == 0;
        structAlignmentWritten_ = aligned == 0 ? root.get("structAlignment").write() : std::string();
    }
    options_.fromJson(root.get("options"));
    options::setActive(&options_);

    paths_.clear();
    const Json& named = root.get("paths");
    for (size_t i = 0; named.is(Json::Object) && i < named.size(); ++i)
        paths_.push_back(std::make_pair(named.keyAt(i), named.valueAt(i).text("")));

    libraries_.clear();
    const Json& libraries = root.get("libraries");
    for (size_t i = 0; i < libraries.size(); ++i) {
        std::string file = withSlashes(libraries.at(i).text());
        if (!file.empty()) libraries_.push_back(file);
    }

    target_ = Target();
    const Json& built = root.get("build");
    if (built.is(Json::Object)) {
        target_.name = built.get("target").text(name_);
        const Json& from = built.get("groups");
        for (size_t i = 0; i < from.size(); ++i) {
            std::string group = from.at(i).text();
            if (!group.empty()) target_.groups.push_back(group);
        }
        const Json& args = built.get("args");
        for (size_t i = 0; i < args.size(); ++i) {
            std::string one = args.at(i).text();
            if (!one.empty()) target_.args.push_back(one);
        }
    } else if (!root.has("build")) {
        // A file with no build entry at all - every project the window wrote before 2026-09-16 -
        // builds its Sources group into a program of its own name, as a project made today does.
        // An entry that is there but empty still means "nothing", as written.
        for (size_t i = 0; i < groups_.size(); ++i)
            if (groups_[i].name == "Sources") {
                target_.name = name_;
                target_.groups.push_back(groups_[i].name);
                break;
            }
    }

    loaded_ = true;
    return true;
}

bool Project::saveAs(const std::string& file, std::string& error) {
    error.clear();
    if (!loaded_) {
        error = "there is no project to save";
        return false;
    }

    std::string was = file_;
    file_ = file;
    if (save(error)) return true;

    file_ = was;
    return false;
}

bool Project::save(std::string& error) {
    error.clear();
    if (!loaded_) {
        error = "there is no project to save";
        return false;
    }
    // CCS's files are CCS's: which file is open goes to settings.json, keyed by the folder; GRIDE's changes are in the
    // file beside the project, written as they are made - and tried again here when an earlier write could not be.
    if (ccs_) {
        if (ccsUnkept_) writeCcsEditsFile();
        Json state = settings::ccsProjectState(root_);
        if (!state.is(Json::Object)) state = Json::object();
        state.set("open", Json::fromText(open_));
        const bool remembered = settings::rememberCcsProjectState(root_, state);
        // the changes are in effect and known not to be kept: said with the outcome, which stands
        if (ccsUnkept_) { note_ = ccsUnkeptNote(); return true; }
        // the changes are kept in their own file: a settings.json that cannot be written loses only the open file
        if (!remembered) note_ = "settings.json cannot be written - which file of the CCS project is open is not remembered";
        return true;
    }

    // A list of names is written as patterns when the names are every file of their kind in their folder: nothing
    // is lost by it at that moment, and the list no longer goes stale (the design's 3.4). The note says so.
    {
        block::Entries answer;
        if (block::asPatterns(file_, held(), answer) && answer.changed) apply(answer);
    }

    // **Started from the file as it was read** (2026-10-21), as Black and Grey start: a key keeps its place, a new
    // one goes at the end, one with nothing to say goes, and what the other two outlooks keep in the one .pro
    // format - Black's configurations and exclusions, Grey's language and configurations - stays as it was read.
    // So the three write a project in the same bytes.
    Json root = read_.is(Json::Object) ? read_ : Json::object();
    root.remove("ccs");
    root.set("name", Json::fromText(name_));
    root.set("toolchain", Json::fromText(toolchainWord(toolchain_)));
    // The arch as written while it still means this target - "arm64-darwin" read on Windows is this machine's host
    // too, and stays as written; none written for a project that names none and was given no other (to Black no
    // arch means any target), as Black and Grey write it.
    const std::string said = read_.is(Json::Object) ? read_.get("arch").text(std::string()) : std::string();
    if (said.empty() && arch_ == hostArch()) root.remove("arch");
    else if (!said.empty() && (said == arch_ || (isHostArch(said) && arch_ == hostArch()))) root.set("arch", Json::fromText(said));
    else root.set("arch", Json::fromText(arch_));
    if (indentSaid_) {
        root.set("indent", Json::fromNumber(static_cast<double>(indent_.width)));
        root.set("tabs", Json::fromBool(indent_.tabs));
    } else {
        root.remove("indent");
        root.remove("tabs");
    }

    Json groups = Json::object();
    for (size_t i = 0; i < groups_.size(); ++i) {
        Json files = Json::array();
        for (size_t j = 0; j < groups_[i].entries.size(); ++j)
            files.push(Json::fromText(groups_[i].entries[j]));

        if (groups_[i].toolchain == ToolAuto) {
            groups.set(groups_[i].name, files);
        } else {
            Json named = Json::object();
            named.set("files", files);
            named.set("toolchain", Json::fromText(toolchainWord(groups_[i].toolchain)));
            groups.set(groups_[i].name, named);
        }
    }
    root.set("groups", groups);
    if (exclude_.empty()) root.remove("exclude");
    else {
        Json out = Json::array();
        for (size_t i = 0; i < exclude_.size(); ++i) out.push(Json::fromText(exclude_[i]));
        root.set("exclude", out);
    }

    if (!includes_.empty()) {
        Json dirs = Json::array();
        for (size_t i = 0; i < includes_.size(); ++i) dirs.push(Json::fromText(includes_[i]));
        root.set("include", dirs);
    } else {
        root.remove("include");
    }
    if (!libraries_.empty()) {
        Json files = Json::array();
        for (size_t i = 0; i < libraries_.size(); ++i) files.push(Json::fromText(libraries_[i]));
        root.set("libraries", files);
    } else {
        root.remove("libraries");
    }
    if (!open_.empty()) root.set("open", Json::fromText(open_));
    else root.remove("open");
    if (emulateOnly_) root.set("emulateOnly", Json::fromBool(true));
    else root.remove("emulateOnly");
    // the default, 8, is no key ("default" read is never written back); a value White could not read stays as written
    if (structAlignment_ != 8) root.set("structAlignment", Json::fromNumber(static_cast<double>(structAlignment_)));
    else if (!structAlignmentUnread_) root.remove("structAlignment");
    if (!options_.empty()) root.set("options", options_.toJson());
    else root.remove("options");

    if (builds()) {
        Json target = Json::object();
        target.set("target", Json::fromText(target_.name.empty() ? name_ : target_.name));
        Json from = Json::array();
        for (size_t i = 0; i < target_.groups.size(); ++i)
            from.push(Json::fromText(target_.groups[i]));
        target.set("groups", from);
        if (!target_.args.empty()) {
            Json args = Json::array();
            for (size_t i = 0; i < target_.args.size(); ++i)
                args.push(Json::fromText(target_.args[i]));
            target.set("args", args);
        }
        root.set("build", target);
    } else {
        root.remove("build");
    }

    std::string text = root.document();

    FILE* out = path::open(file_, "wb");
    if (!out) {
        error = "cannot write " + file_;
        return false;
    }
    size_t written = std::fwrite(text.data(), 1, text.size(), out);
    bool trouble = (written != text.size()) || std::ferror(out) != 0;
    if (std::fclose(out) != 0) trouble = true;

    if (trouble) {
        error = "cannot write " + file_;
        return false;
    }
    return true;
}

bool Project::allows(const std::string& rel, std::string& why) {
    std::string path = withSlashes(rel);
    why.clear();

    if (path.empty()) {
        why = "a file needs a name";
        return false;
    }
    if (path[0] == '/' || (path.size() > 1 && path[1] == ':')) {
        why = "that is an absolute path - files live inside the project";
        return false;
    }
    if (path.find("..") != std::string::npos) {
        why = "no going up out of the project";
        return false;
    }
    if (path[path.size() - 1] == '/') {
        why = "that is a directory, not a file";
        return false;
    }
    // **Any depth under the project** (GRIDEx3, 2026-10-20). A file was once kept to one directory below the
    // .pro; the one .pro format the three outlooks share holds cppparse, whose sources are three deep
    // (cppparse/analyzer/report/Diagram.cpp), as Black and Grey take them.
    return true;
}

size_t Project::runsAsProject(const std::string& file) const {
    if (!loaded() || !builds() || file.empty()) return 0;
    std::vector<Part> parts;
    std::string why;
    if (!targetParts(parts, why)) return 0;
    size_t count = 0;
    bool mine = false;
    // Compared the way the pane names a file: relative to the root, slashes
    // one way - relative() answers the same for the file whichever way it came.
    std::string wanted = relative(path::absolute(file));
    for (size_t i = 0; i < parts.size(); ++i)
        for (size_t k = 0; k < parts[i].sources.size(); ++k) {
            ++count;
            if (relative(parts[i].sources[k]) == wanted) mine = true;   // parts hold full paths
        }
    return mine && count > 1 ? count : 0;
}

std::vector<std::string> Project::directories() const {
    std::vector<std::string> found;
    for (size_t i = 0; i < groups_.size(); ++i) {
        for (size_t j = 0; j < groups_[i].files.size(); ++j) {
            const std::string& file = groups_[i].files[j];
            size_t slash = file.find('/');
            if (slash == std::string::npos) continue;

            std::string dir = file.substr(0, slash);
            bool seen = false;
            for (size_t k = 0; k < found.size(); ++k)
                if (found[k] == dir) seen = true;
            if (!seen) found.push_back(dir);
        }
    }
    return found;
}

Project::~Project() { options::release(&options_); }

int Project::structAlignmentOf(const Json& value) {
    if (value.is(Json::Null)) return 8;
    long n = 0;
    if (value.is(Json::String)) {
        const std::string said = value.text();
        if (said == "default" || said == "Default" || said == "DEFAULT") return 8;
        return 0;   // "4" too: compile.dll takes a number only (2026-12-31)
    } else if (value.is(Json::Number)) {
        // a whole number only: 4.5 is none of the values
        if (value.write() != std::to_string(value.integer())) return 0;
        n = value.integer();
    } else return 0;
    return isStructAlignment(static_cast<int>(n)) ? static_cast<int>(n) : 0;
}

std::string Project::structAlignmentProblem() const {
    if (!structAlignmentUnread_ || ccs_) return std::string();
    return path::filename(file_) + "'s \"structAlignment\" is " + (structAlignmentWritten_.empty() ? std::string("?") : structAlignmentWritten_) +
           ", which is none of 1, 2, 4, 8 and 16 (8, the default, where the key is left out)";
}

void Project::close() {
    options_ = options::Store();
    options::release(&options_);
    structAlignment_ = 8;
    structAlignmentUnread_ = false;
    loaded_ = false;
    ccs_ = false;
    ccsWorkspace_.clear();
    root_.clear();
    file_.clear();
    name_.clear();
    read_ = Json();
    groups_.clear();
    target_ = Target();
}

void Project::addGroup(const std::string& group) {
    for (size_t i = 0; i < groups_.size(); ++i)
        if (groups_[i].name == group) return;

    Group made;
    made.name = group;
    groups_.push_back(made);
}

size_t Project::groupOf(const std::string& rel) const {
    std::string want = withSlashes(rel);
    for (size_t i = 0; i < groups_.size(); ++i)
        for (size_t j = 0; j < groups_[i].files.size(); ++j)
            if (groups_[i].files[j] == want) return i;
    return groups_.size();
}

// ---- files by pattern (the design's 3.4, step 5b) ----

namespace {

// an entry's own name gone from wherever it stands, or given another; false when no entry is that name
bool changeEntry(std::vector<Group>& groups, const std::string& was, const std::string* now) {
    for (size_t i = 0; i < groups.size(); ++i) {
        std::vector<std::string>& entries = groups[i].entries;
        for (size_t j = 0; j < entries.size(); ++j) {
            if (entries[j] != was) continue;
            if (now) entries[j] = *now; else entries.erase(entries.begin() + static_cast<long>(j));
            return true;
        }
    }
    return false;
}

}

// the groups and "exclude" as the project holds them, which may be ahead of the .pro on disk
block::Entries Project::held() const {
    block::Entries h;
    for (size_t i = 0; i < groups_.size(); ++i) {
        h.groups.push_back(groups_[i].name);
        h.entries.push_back(groups_[i].entries);
    }
    h.exclude = exclude_;
    return h;
}

bool Project::resolveFiles() {
    if (ccs_ || file_.empty()) return false;
    std::vector<std::vector<std::string> > given;
    const bool asked = block::files(file_, held(), given) && given.size() == groups_.size();
    bool changed = false;
    for (size_t i = 0; i < groups_.size(); ++i) {
        std::vector<std::string> now;
        if (asked) now = given[i];
        else {
            // without the block the names stand, and a pattern gives nothing
            for (size_t j = 0; j < groups_[i].entries.size(); ++j)
                if (groups_[i].entries[j].find_first_of("*?") == std::string::npos) now.push_back(groups_[i].entries[j]);
        }
        if (now != groups_[i].files) { groups_[i].files = now; changed = true; }
    }
    return changed;
}

// the block's answer taken: the entries as they are to be written, the files they give, its line kept to be said
void Project::apply(const block::Entries& answer) {
    for (size_t g = 0; g < answer.groups.size() && g < answer.entries.size(); ++g) {
        addGroup(answer.groups[g]);
        for (size_t i = 0; i < groups_.size(); ++i)
            if (groups_[i].name == answer.groups[g]) { groups_[i].entries = answer.entries[g]; break; }
    }
    exclude_ = answer.exclude;
    resolveFiles();
    if (!answer.note.empty()) note_ = answer.note;
}

bool Project::addFile(const std::string& rel, const std::string& group) {
    std::string want = withSlashes(rel);
    std::string why;
    // a CCS project links files from anywhere, as CCS's linked resources: one outside its folder is named whole
    if (!(ccs_ && rootedPath(want)) && !allows(want, why)) return false;
    if (groupOf(want) < groups_.size()) return false;

    // a CCS project's files are CCS's: the file goes into GRIDE's changes, kept in .gride/edits.json (2026-12-18)
    if (ccs_) {
        const std::string place = placeOf(root_, absolute(want));
        // a library is linked by every configuration: its "libraries", which Project > Libraries shows too
        if (editKindOf(place) == EditLibrary) {
            std::string error;
            if (!setCcsLibraryEverywhere(place, true, error)) { note_ = error; return false; }
            return groupOf(relative(place)) < groups_.size();
        }
        Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
        Json files = objectAt(edits, "files");
        std::vector<std::string> add = textsOf(files.get("add")), remove = textsOf(files.get("remove"));
        dropPlace(remove, root_, place);
        if (!hasPlace(add, root_, place)) add.push_back(entryFor(root_, place));
        files.set("add", listJson(add));
        files.set("remove", listJson(remove));
        edits.set("files", files);
        std::string error;
        if (!setCcsEdits(edits, error)) { note_ = error; return false; }
        return groupOf(relative(place)) < groups_.size();
    }

    std::string into = group.empty() ? std::string("Sources") : group;
    addGroup(into);

    // nothing is written where a pattern already gives the file; a folder no entry covers gets its pattern; else
    // the file's name (the block's rule, the same in the three outlooks)
    block::Entries answer;
    if (!ccs_ && block::withFile(file_, held(), into, absolute(want), answer)) {
        if (answer.changed) apply(answer);
        else resolveFiles();
        return true;
    }
    for (size_t i = 0; i < groups_.size(); ++i) {
        if (groups_[i].name != into) continue;
        groups_[i].entries.push_back(want);
        std::sort(groups_[i].entries.begin(), groups_[i].entries.end());
        groups_[i].files.push_back(want);
        std::sort(groups_[i].files.begin(), groups_[i].files.end());
        return true;
    }
    return false;
}

bool Project::removeFile(const std::string& rel) {
    std::string want = withSlashes(rel);
    // a CCS project's: taken out by GRIDE's changes, CCS's files untouched (2026-12-17)
    if (ccs_) {
        const std::string place = placeOf(root_, absolute(want));
        const bool held = groupOf(relative(place)) < groups_.size();
        // a library row (the Libraries group): no configuration links it any more
        if (editKindOf(place) == EditLibrary) {
            std::string error;
            if (!setCcsLibraryEverywhere(place, false, error)) { note_ = error; return false; }
            return held;
        }
        Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
        Json files = objectAt(edits, "files");
        std::vector<std::string> add = textsOf(files.get("add")), remove = textsOf(files.get("remove"));
        dropPlace(add, root_, place);
        if (!hasPlace(remove, root_, place)) remove.push_back(entryFor(root_, place));
        files.set("add", listJson(add));
        files.set("remove", listJson(remove));
        edits.set("files", files);
        std::string error;
        if (!setCcsEdits(edits, error)) { note_ = error; return false; }
        return held;
    }
    // a named entry is taken out; a file a pattern gives goes into "exclude"
    block::Entries answer;
    if (!ccs_ && block::withoutFile(file_, held(), absolute(want), answer)) {
        if (!answer.changed) return false;
        apply(answer);
        return true;
    }
    changeEntry(groups_, want, 0);
    for (size_t i = 0; i < groups_.size(); ++i) {
        std::vector<std::string>& files = groups_[i].files;
        for (size_t j = 0; j < files.size(); ++j) {
            if (files[j] != want) continue;
            files.erase(files.begin() + static_cast<long>(j));
            return true;
        }
    }
    return false;
}

bool Project::renameFile(const std::string& from, const std::string& to) {
    std::string was = withSlashes(from);
    std::string now = withSlashes(to);
    std::string why;
    if (!allows(now, why)) return false;
    // a CCS project's: the file is renamed on disk already; GRIDE's changes that name it follow it, and CCS's files
    // are read again (2026-12-17)
    if (ccs_) {
        Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
        auto follow = [&](Json& holder, const char* key) {
            Json change = objectAt(holder, key);
            for (int k = 0; k < 2; ++k) {
                const char* side = k == 0 ? "add" : "remove";
                std::vector<std::string> list = textsOf(change.get(side));
                for (size_t i = 0; i < list.size(); ++i) if (samePlace(root_, list[i], absolute(was))) list[i] = entryFor(root_, absolute(now));
                if (change.has(side)) change.set(side, listJson(list));
            }
            if (holder.has(key)) holder.set(key, change);
        };
        follow(edits, "files");
        Json configs = objectAt(edits, "configurations");
        for (size_t c = 0; c < configs.size(); ++c) {
            Json mine = configs.valueAt(c);
            follow(mine, "exclude");
            follow(mine, "libraries");
            configs.set(configs.keyAt(c), mine);
        }
        if (edits.has("configurations")) edits.set("configurations", configs);
        std::string error;
        if (!setCcsEdits(edits, error)) { note_ = error; return false; }
        return groupOf(now) < groups_.size();
    }
    // a named entry follows the file; a file a pattern gives needs nothing written, only looking again
    block::Entries answer;
    if (!ccs_ && block::renamed(file_, held(), absolute(was), absolute(now), answer)) {
        if (answer.changed) apply(answer);
        else resolveFiles();
        return groupOf(now) < groups_.size();
    }
    changeEntry(groups_, was, &now);
    for (size_t i = 0; i < groups_.size(); ++i) {
        std::vector<std::string>& files = groups_[i].files;
        for (size_t j = 0; j < files.size(); ++j) {
            if (files[j] != was) continue;
            files[j] = now;
            std::sort(files.begin(), files.end());
            return true;
        }
    }
    return false;
}

// A file is put into a group by its name there: a name beats a pattern, so the pattern that gave it lets it go.
bool Project::moveToGroup(const std::string& rel, const std::string& group) {
    std::string want = withSlashes(rel);
    size_t from = groupOf(want);
    if (from >= groups_.size()) return false;
    if (ccs_) return false;   // a CCS project's groups are what its files are, not names

    changeEntry(groups_, want, 0);
    addGroup(group);
    for (size_t i = 0; i < groups_.size(); ++i) {
        if (groups_[i].name != group) continue;
        groups_[i].entries.push_back(want);
        std::sort(groups_[i].entries.begin(), groups_[i].entries.end());
        break;
    }
    resolveFiles();
    return groupOf(want) < groups_.size();
}

ToolchainKind toolchainOf(const Toolchain& tool, const Part& part) {

    const ToolchainKind kind = part.toolchain != ToolAuto ? part.toolchain : resolve(tool, part.lang);
    // c90 selected for C++ - a project one C++ file binds to cpp11 (compile 1.21, the user: "if only one .cpp file exist
    // in a project, you find yourself bound to use cpp11"): cpp11 compiles the part, its .c files as C++
    if (kind == ToolCc1 && part.lang == LangCpp) return ToolCxx1;
    return kind;
}

ToolchainKind Project::toolchainFor(const std::string& group) const {
    for (size_t i = 0; i < groups_.size(); ++i)
        if (groups_[i].name == group) return groups_[i].toolchain;
    return ToolAuto;
}

void Project::setGroupToolchain(const std::string& group, ToolchainKind kind) {
    for (size_t i = 0; i < groups_.size(); ++i)
        if (groups_[i].name == group) { groups_[i].toolchain = kind; return; }
}

bool Project::targetParts(std::vector<Part>& parts, std::string& why,
                          std::string* detail) const {
    parts.clear();
    why.clear();
    if (detail) detail->clear();

    if (!builds()) {
        why = std::string("this project does not say what it builds");
        if (detail)
            *detail = std::string("Add a \"build\" entry to ") + path::filename(file_) +
                      " naming the program and the groups its sources are in, like "
                      "\"build\": { \"target\": \"" + name_ +
                      "\", \"groups\": [\"Sources\"] }. Until then, Ctrl-B still "
                      "compiles the file in front of you, which needs no project at all.";
        return false;
    }

    std::vector<std::string> gone;

    for (size_t i = 0; i < target_.groups.size(); ++i) {
        size_t at = groups_.size();
        for (size_t g = 0; g < groups_.size(); ++g)
            if (groups_[g].name == target_.groups[i]) { at = g; break; }

        if (at == groups_.size()) {
            why = "no such group in this project: " + target_.groups[i];
            if (detail)
                *detail = std::string("The \"build\" entry in ") + path::filename(file_) +
                          " names a group the project does not have. Groups are the "
                          "headings in the pane on the left.";
            parts.clear();
            return false;
        }

        const Group& group = groups_[at];
        // One compiler to a project (compile 1.24, the user's decision of 2026-12-29): a group's word for C or C++ gives
        // way to the project's choice; a group naming the Shalimar compiler keeps its files, and a CCS project is compiled
        // as CCS compiled it
        const ToolchainKind own = isShalimar(group.toolchain) || ccs_ ? group.toolchain : ToolAuto;

        std::vector<std::string> byLanguage[LangCount];
        bool sawShalimar = false, sawOther = false;
        const bool cAsCpp = treatsCAsCpp();
        // A CCS project's groups hold every configuration's sources: the build takes the ones of the configuration
        // being built. A file excluded from Debug alone was compiled in Debug too - two mains, or test code in the
        // Release program (the review of 2026-12-02).
        const ccs::Config* ccsNow = ccs_ ? ccsReading_.config(settings::configuration() == "release" ? ConfigRelease : ConfigDebug) : 0;
        for (size_t f = 0; f < group.files.size(); ++f) {
            Language lang = sourceLanguageFor(group.files[f]);
            if (lang == LangPlain) continue;
            if (ccsNow) {
                bool here = false;
                for (size_t s = 0; s < ccsNow->sources.size() && !here; ++s)
                    here = path::relativeTo(ccsNow->sources[s], root_) == group.files[f] || withSlashes(ccsNow->sources[s]) == group.files[f];
                if (!here) continue;
            }
            // Treat .c as .cpp: the C++ compiler's, with -xc++ - in a CCS project not a file its group or the project gives
            // to c90 by name. Elsewhere one C++ file binds the whole project to cpp11, c90 named or not, and cpp11 named
            // takes every .c as C++, in a project of .c files alone too (compile 1.21, the user's decision of 2026-12-23:
            // the compiler the user selects wins)
            const bool namesCpp11 = !ccs_ && (own == ToolCxx1 || (own == ToolAuto && toolchain_ == ToolCxx1));
            if (lang == LangC && (namesCpp11 || (cAsCpp && (!ccs_ || (own != ToolCc1 && toolchain_ != ToolCc1))))) lang = LangCpp;
            if (lang == LangShalimar) sawShalimar = true; else sawOther = true;
            std::string full = absolute(group.files[f]);
            if (!path::exists(full)) gone.push_back(group.files[f]);
            byLanguage[lang].push_back(full);
        }

        // compile.dll plans a Shalimar program with the C and C++ it calls; White's own planner takes Shalimar alone
        if (sawShalimar && sawOther && !block::problem().empty()) {
            why = target_.groups[i] + " holds Shalimar and C or C++ in one group";
            if (detail)
                *detail = "No compiler takes both, so this is not a matter of naming one: "
                          "shalimar reads Shalimar and nothing else, and c90 and cl read C and "
                          "C++ and not Shalimar. Put the Shalimar in a group of its own.";
            parts.clear();
            return false;
        }

        if (own != ToolAuto) {
            Part part;
            part.group = group.name;
            part.toolchain = own;
            part.lang = LangPlain;
            for (int l = 0; l < LangCount; ++l) {
                if (byLanguage[l].empty()) continue;
                if (part.lang == LangPlain || l == LangCpp)
                    part.lang = static_cast<Language>(l);
                for (size_t f = 0; f < byLanguage[l].size(); ++f)
                    part.sources.push_back(byLanguage[l][f]);
            }
            if (!part.sources.empty()) parts.push_back(part);
            continue;
        }

        for (int l = 0; l < LangCount; ++l) {
            if (byLanguage[l].empty()) continue;
            Part part;
            part.group = group.name;
            part.toolchain = ToolAuto;
            part.lang = static_cast<Language>(l);
            part.sources = byLanguage[l];
            parts.push_back(part);
        }
    }

    if (!gone.empty()) {
        why = gone[0] + " is in this project and not on disk";
        if (gone.size() > 1) {
            why += " (and " + std::to_string(gone.size() - 1) +
                   (gone.size() == 2 ? " other" : " others") + ")";
        }
        if (detail) {
            *detail = std::string("The build list in ") + path::filename(file_) +
                      " names files that are not there: ";
            for (size_t i = 0; i < gone.size(); ++i) {
                if (i) *detail += ", ";
                *detail += gone[i];
            }
            *detail += ". Put them back, or take them out of the group - a project that "
                       "lists a file it has not got cannot be built from.";
        }
        parts.clear();
        return false;
    }

    if (parts.empty()) {
        why = "the groups this project builds from hold no source";
        if (detail)
            *detail = "A group can hold anything - headers, notes, a Makefile - and none "
                      "of that is compiled. Name a group with .c, .cpp or .shl files in "
                      "it.";
        return false;
    }

    bool shalimar = false;
    for (size_t i = 0; i < parts.size(); ++i)
        if (parts[i].lang == LangShalimar) shalimar = true;

    if (shalimar && parts.size() > 1 && block::problem().empty()) {
        // the program first: what the window calls this target, and how it is debugged, is the Shalimar's
        std::stable_partition(parts.begin(), parts.end(), [](const Part& part) { return part.lang == LangShalimar; });
        // the project names shalimar: the C and the C++ its program calls go to their own compilers, as compile.dll plans them
        for (size_t i = 0; i < parts.size(); ++i)
            if (isShalimar(toolchain_) && parts[i].toolchain == ToolAuto && (parts[i].lang == LangC || parts[i].lang == LangCpp))
                parts[i].toolchain = parts[i].lang == LangCpp ? ToolCxx1 : ToolCc1;
    } else if (shalimar && parts.size() > 1) {
        why = "Shalimar makes a whole program, so it cannot be part of one";
        if (detail)
            *detail = "shc compiles, assembles and links in one step, and a Shalimar "
                      "object is not a piece of something larger: whichever file it came "
                      "from it exports the same three startup symbols, so two of them "
                      "collide, and the language has no declarations, so a call across a "
                      "link could not be checked. Give the Shalimar its own project, or "
                      "take it out of this target's groups and build it with Ctrl-B. "
                      "See Compiler-S/docs/LINKING.md.";
        parts.clear();
        return false;
    }

    if (shalimar) {
        std::vector<std::string>& only = parts[0].sources;
        if (!oneShalimarProgram(only, why, detail)) {
            parts.clear();
            return false;
        }
    }
    return true;
}

bool Project::targetSources(std::vector<std::string>& sources, Language& lang,
                            std::string& why, std::string* detail) const {
    sources.clear();
    lang = LangPlain;

    std::vector<Part> parts;
    if (!targetParts(parts, why, detail)) return false;

    if (parts.size() > 1) {
        std::vector<std::string> named;
        for (size_t i = 0; i < parts.size(); ++i) {
            std::string word = languageWord(parts[i].lang);
            bool already = false;
            for (size_t j = 0; j < named.size(); ++j)
                if (named[j] == word) already = true;
            if (!already) named.push_back(word);
        }
        std::string all = named.empty() ? std::string() : named[0];
        for (size_t i = 1; i < named.size(); ++i)
            all += (i + 1 == named.size() ? " and " : ", ") + named[i];
        why = "this target holds " + all + ", so it takes more than one compiler";
        if (detail)
            *detail = "That is built rather than refused - each group goes to the compiler "
                      "that can take it and the objects meet at the linker - but whatever "
                      "asked this question wanted one command and one language, and there "
                      "is no honest single answer to give it.";
        return false;
    }

    sources = parts[0].sources;
    lang = parts[0].lang;
    return true;
}

bool Project::oneShalimarProgram(std::vector<std::string>& sources, std::string& why,
                                 std::string* detail) const {
    if (sources.size() == 1) return true;

    const std::string wanted = target_.name.empty() ? name_ : target_.name;
    size_t at = sources.size();
    for (size_t i = 0; i < sources.size(); ++i) {
        std::string leaf = path::filename(sources[i]);
        size_t dot = leaf.find_last_of('.');
        if (dot != std::string::npos) leaf.resize(dot);
        if (leaf != wanted) continue;
        if (at != sources.size()) { at = sources.size(); break; }
        at = i;
    }

    if (at < sources.size()) {
        std::swap(sources[0], sources[at]);
        return true;
    }

    why = "this project has " + std::to_string(sources.size()) +
          " Shalimar programs and builds one";
    if (detail) {
        *detail = "Every Shalimar file has a main(), so the project is what says which "
                  "one is the program; the others are where shalimar looks for what it calls "
                  "and does not define. Name the target after the one to build - "
                  "\"build\": { \"target\": \"" +
                  (sources.empty() ? std::string("name")
                                   : stemOf(path::filename(sources[0]))) +
                  "\" } - or build any of them with Ctrl-B, which never asks what the "
                  "project says. This target is called \"" + wanted +
                  "\" and no source here is.";
    }
    sources.clear();
    return false;
}

std::string Project::stemOf(const std::string& leaf) {
    size_t dot = leaf.find_last_of('.');
    return dot == std::string::npos ? leaf : leaf.substr(0, dot);
}

std::string Project::targetProgram() const {
    std::string name = target_.name.empty() ? name_ : target_.name;
    if (name.empty()) name = "program";
#ifdef _WIN32
    if (name.size() < 4 || !path::endsIn(name, ".exe")) name += ".exe";
#endif
    // Never into a CCS folder: the .vm of assembly GRIDE would leave there is a directory of .s
    // files, which CCS's next build would take for assembly sources of the project.
    if (ccs_) {
        std::string dir = path::join(path::tempDir(), std::string("gride-ccs-") + name_);
        path::makeDirectories(dir);
        return path::join(dir, name);
    }
    return path::join(root_, name);
}

// **The CCS project, as read** - groups, target, options and includes filled from the reading
// and nothing of it written back. Files the folder holds go in Sources by their relative
// names, linked ones in Linked by their absolute ones, and what every configuration excludes in Excluded, which the target does not build.
bool Project::loadWorkspacePro(const std::string& pro, const Json& ccs, std::string& error) {
    std::string where = withSlashes(ccs.get("workspace").text("."));
    std::string name = ccs.get("project").text(std::string());
    std::string beside = path::parent(withSlashes(path::absolute(pro)));
    bool rooted = !where.empty() && (where[0] == '/' || (where.size() > 1 && where[1] == ':'));
    std::string workspace = rooted ? where : where == "." || where.empty() ? beside : path::join(beside, where);
    if (name.empty()) { error = path::filename(pro) + ": \"ccs\" names no project"; return false; }
    ccs::Workspace ws;
    if (!ccs::readWorkspace(workspace, ws, error)) { error = path::filename(pro) + ": " + error; return false; }
    const ccs::Member* member = ws.project(name);
    if (!member) {
        error = path::filename(pro) + ": the workspace " + ws.dir + " has no CCS project " + name;
        for (size_t i = 0; i < ws.notes.size(); ++i) if (ws.notes[i].compare(0, name.size(), name) == 0) error += " (" + ws.notes[i] + ")";
        return false;
    }
    if (!loadCcs(member->location, error, ws.dir)) return false;
    file_ = withSlashes(path::absolute(pro));
    return true;
}

bool Project::loadCcsProject(const std::string& where, std::string& error) {
    error.clear();
    loaded_ = false;
    ccsOpenNote_.clear();
    const std::string base = path::absolute(where);
    std::string folder = !path::isDirectory(base) && ccs::isProjectFile(base) ? path::parent(base) : base;
    if (!ccs::isProject(folder)) {
        // a folder chosen a level or two too high: the one CCS project below it is the one meant; more are named
        const std::vector<std::string> below = path::isDirectory(folder) && !path::exists(path::join(folder, ".project"))
                                                   ? ccs::projectsBelow(folder) : std::vector<std::string>();
        if (below.size() == 1) folder = path::join(folder, below[0]);
        else {
            ccs::Reading none;
            ccs::read(folder, none, error);   // which file is missing, or that the folder cannot be read
            if (!below.empty()) {
                error += "; it holds the CCS projects ";
                for (size_t i = 0; i < below.size() && i < 8; ++i) error += (i ? ", " : "") + below[i];
                if (below.size() > 8) error += " and " + std::to_string(below.size() - 8) + " more";
                error += " - choose one of their folders";
            }
            return false;
        }
    }
    if (!loadCcs(folder, error, ccs::workspaceOf(folder))) return false;
    const std::string pro = fileIn(folder);
    if (!pro.empty()) ccsOpenNote_ = besideNote(pro);
    return true;
}

bool Project::loadCcs(const std::string& folder, std::string& error, const std::string& workspace) {
    ccs::Reading reading;
    ccs::Workspace ws;
    if (!workspace.empty() && !ccs::readWorkspace(workspace, ws, error)) return false;
    if (!ccs::read(folder, reading, error, workspace.empty() ? 0 : &ws)) return false;
    for (size_t i = 0; i < ws.notes.size(); ++i) reading.notes.push_back("workspace: " + ws.notes[i]);
    ccsRaw_ = reading;
    ccs_ = true;
    ccsUnkept_ = false;
    emulateOnly_ = false;
    structAlignment_ = 8;            // TI's compiler has no such setting, and the C6747's loads are aligned only
    structAlignmentUnread_ = false;
    ccsWorkspace_ = workspace.empty() ? std::string() : ws.dir;
    root_ = reading.dir;
    file_ = path::join(root_, ".ccsproject");
    name_ = reading.name;
    toolchain_ = ToolAuto;
    arch_ = "tms6747";
    indentSaid_ = false;
    indent_.width = settings::indentWidth();
    indent_.tabs = settings::indentTabs();

    // GRIDE's own changes, read from the file beside the project at every open and reload (2026-12-18; settings.json's
    // "edits" are no longer read), laid over what was read. A file that cannot be taken - not JSON, not GRIDE's,
    // another project's - is said with the report, and CCS's own values stand; the next write puts it aside as .bad.
    Json state = settings::ccsProjectState(root_);
    ccsEdits_ = Json();
    ccsEditsProblem_.clear();
    {
        std::string text, problem;
        if (!block::readCcsEdits(root_, reading.name, "ccs7", text, problem)) {
            ccsEditsProblem_ = problem;
        } else if (!text.empty()) {
            std::string why;
            const Json parsed = Json::parse(text, why);
            if (why.empty() && parsed.is(Json::Object)) ccsEdits_ = optionNamesNow(parsed);
            else ccsEditsProblem_ = ccsEditsFile() + ": its changes cannot be read (" + why + ") - CCS's own values stand";
        }
    }
    fillFromCcs();

    open_ = withSlashes(state.get("open").text(std::string()));
    target_.args.clear();
    const Json& args = state.get("args");
    for (size_t i = 0; i < args.size(); ++i) target_.args.push_back(args.at(i).text(std::string()));
    loaded_ = true;
    return true;
}

// The groups, target, includes and options of a CCS project: CCS's reading with GRIDE's changes laid over it.
void Project::fillFromCcs() {
    ccs::Reading reading = ccsRaw_;
    ccsEditNotes_.clear();
    layCcsEdits(reading, ccsEdits_, ccsEditNotes_);
    ccsReading_ = reading;

    Group sources, headers, linked, excluded, libraries;
    sources.name = "Sources";
    headers.name = "Headers";
    // The folder's headers, as CCS's own Project Explorer lists them: opened by a click, never built.
    for (size_t i = 0; i < reading.headers.size(); ++i) headers.files.push_back(reading.headers[i]);
    linked.name = "Linked";
    excluded.name = "Excluded";
    // sets for what is asked of every file: a bigger project's thousands were each looked for in lists of thousands
    std::vector<std::string> built;
    std::unordered_set<std::string> inBuilt;
    const std::unordered_set<std::string> isLinkedFile(reading.linked.begin(), reading.linked.end());
    for (size_t c = 0; c < reading.configs.size(); ++c)
        for (size_t i = 0; i < reading.configs[c].sources.size(); ++i)
            if (inBuilt.insert(reading.configs[c].sources[i]).second) built.push_back(reading.configs[c].sources[i]);
    for (size_t i = 0; i < built.size(); ++i) {
        std::string rel = path::relativeTo(built[i], root_);
        bool isLinked = isLinkedFile.count(built[i]) != 0;
        if (isLinked || rel.empty() || rel.compare(0, 2, "..") == 0) linked.files.push_back(withSlashes(built[i]));
        else sources.files.push_back(rel);
    }
    for (size_t c = 0; c < reading.configs.size(); ++c)
        for (size_t i = 0; i < reading.configs[c].excluded.size(); ++i) {
            const std::string& rel = reading.configs[c].excluded[i];
            bool everywhere = true;
            for (size_t k = 0; k < reading.configs.size(); ++k)
                if (std::find(reading.configs[k].excluded.begin(), reading.configs[k].excluded.end(), rel) == reading.configs[k].excluded.end()) everywhere = false;
            if (everywhere && path::exists(absolute(rel)) && std::find(excluded.files.begin(), excluded.files.end(), rel) == excluded.files.end())
                excluded.files.push_back(rel);
        }
    // the libraries the link takes that are files here - the project's own, and those GRIDE's changes add - listed so
    // that one can be taken out again; never built
    libraries.name = "Libraries";
    for (size_t c = 0; c < reading.configs.size(); ++c)
        for (size_t i = 0; i < reading.configs[c].link.libraries.size(); ++i) {
            const std::string& lib = reading.configs[c].link.libraries[i];
            if (lib.find('/') == std::string::npos && lib.find('\\') == std::string::npos) continue;   // libc.a: the runtime's name
            if (!path::exists(lib)) continue;
            std::string shown = relative(withSlashes(lib));
            if (std::find(libraries.files.begin(), libraries.files.end(), shown) == libraries.files.end()) libraries.files.push_back(shown);
        }
    std::sort(sources.files.begin(), sources.files.end());
    groups_.clear();
    groups_.push_back(sources);
    if (!headers.files.empty()) groups_.push_back(headers);
    if (!linked.files.empty()) groups_.push_back(linked);
    if (!libraries.files.empty()) groups_.push_back(libraries);
    if (!excluded.files.empty()) groups_.push_back(excluded);

    // the program's arguments are GRIDE's state, kept whatever the changes
    const std::vector<std::string> args = target_.args;
    target_ = Target();
    target_.name = name_;
    target_.args = args;
    target_.groups.push_back(sources.name);
    if (!linked.files.empty()) target_.groups.push_back(linked.name);

    includes_.clear();
    libraries_.clear();
    for (size_t c = 0; c < reading.configs.size(); ++c) {
        const ccs::Config& config = reading.configs[c];
        for (size_t i = 0; i < config.includes.size(); ++i)
            if (std::find(includes_.begin(), includes_.end(), config.includes[i]) == includes_.end()) includes_.push_back(config.includes[i]);
    }
    // the Compiler Options CCS's reading gives - its defines with GRIDE's changes already among them - then the
    // options GRIDE's changes set
    options_ = ccsOptionsOf(reading);
    for (size_t c = 0; c < reading.configs.size(); ++c) {
        const Json* mine = ccsConfigEdits(ccsEdits_, reading.configs[c].which);
        if (!mine) continue;
        const Json& o = mine->get("options");
        for (size_t i = 0; i < o.size(); ++i)
            if (options::find(o.keyAt(i)) && !path::endsIn(o.keyAt(i), ".defines"))
                options_.set(reading.configs[c].which, o.keyAt(i), o.valueAt(i).text(std::string()));
    }
    options::setActive(&options_);
}

options::Store Project::ccsOptionsOf(const ccs::Reading& reading) {
    options::Store store;
    for (size_t c = 0; c < reading.configs.size(); ++c) {
        const ccs::Config& config = reading.configs[c];
        const char* tools[2] = { "c", "cxx" };
        for (int t = 0; t < 2; ++t) {
            std::string tool(tools[t]);
            if (!config.opt.empty()) store.set(config.which, tool + ".opt", config.opt);
            if (config.debugSaid) store.set(config.which, tool + ".g", config.debug ? "1" : "0");
            std::string defines, undefines;
            for (size_t i = 0; i < config.defines.size(); ++i) defines += (i ? ";" : "") + config.defines[i];
            for (size_t i = 0; i < config.undefines.size(); ++i) undefines += (i ? ";" : "") + config.undefines[i];
            // CCS's defines alone, none included: GRIDE's own _DEBUG=1 and NDEBUG=1 are no part of the project, and
            // NDEBUG took a Release's asserts out unasked (the review of 2026-12-02)
            store.set(config.which, tool + ".defines", defines);
            if (!config.undefines.empty()) store.set(config.which, tool + ".undefines", undefines);
        }
        store.set(config.which, "asm.compress", config.noCompress ? "0" : "1");
    }
    return store;
}

std::vector<std::string> Project::ccsReport(Configuration config) const {
    std::vector<std::string> lines;
    if (!ccs_) return lines;
    lines.push_back(ccs::report(ccsReading_, config));
    // what White refused the project for until 2026-12-24, and what GRIDE builds instead: a line each, at open
    for (size_t i = 0; i < ccsReading_.readOn.size(); ++i) lines.push_back("CCS project " + name_ + ": " + ccsReading_.readOn[i]);
    // a library lnk6x would refuse, said before the link does (1.10.48)
    for (size_t i = 0; i < ccsReading_.libraryNotes.size(); ++i) lines.push_back("CCS project " + name_ + ": " + ccsReading_.libraryNotes[i]);
    if (!ccsOpenNote_.empty()) lines.push_back("CCS project " + name_ + ": " + ccsOpenNote_);
    std::string sources = ccs::sourceReport(ccsReading_);
    if (!sources.empty()) lines.push_back(sources);
    // a library: said at open, with where its .lib goes (2026-12-17)
    const ccs::Config* one = ccsReading_.config(config);
    if (one && one->isLibrary)
        lines.push_back("CCS project " + name_ + " (" + one->name + ") is a library, " + one->libraryName +
                        ": GRIDE compiles and assembles it and archives the objects with ar6x into " + libraryFile(config) +
                        " - nothing is linked, and there is nothing to run");
    // GRIDE's own changes, kept in the file beside the project: how many, and any CCS no longer has the thing for;
    // a file that could not be taken, or not written
    if (!ccsEditsProblem_.empty()) lines.push_back("CCS project " + name_ + ": " + ccsEditsProblem_);
    const std::vector<std::string> changes = ccsChanges();
    if (!changes.empty())
        lines.push_back("CCS project " + name_ + ": " + std::to_string(changes.size()) + (changes.size() == 1 ? " change" : " changes") +
                        " made in GRIDE, kept in " + ccsEditsFile() + " and laid over CCS's files (Tools > Compiler Options, the CCS project page, lists them)");
    if (ccsUnkept_) lines.push_back("CCS project " + name_ + ": " + ccsUnkeptNote());
    for (size_t i = 0; i < ccsEditNotes_.size(); ++i) lines.push_back("CCS project " + name_ + ": " + ccsEditNotes_[i]);
    return lines;
}

std::string Project::ccsMapping(Configuration config) const {
    if (!ccs_) return std::string();
    std::string text = ccs::mappingText(ccsReading_, config);
    const std::vector<std::string> changes = ccsChanges();
    text += "\nChanged in GRIDE (" + std::to_string(changes.size()) + "):" + (changes.empty() ? " nothing - every value is CCS's\n" : "\n");
    for (size_t i = 0; i < changes.size(); ++i) text += "  " + changes[i].substr(changes[i].find('\t') + 1) + "\n";
    for (size_t i = 0; i < ccsEditNotes_.size(); ++i) text += "  [" + ccsEditNotes_[i] + "]\n";
    if (!ccsEditsProblem_.empty()) text += "  [" + ccsEditsProblem_ + "]\n";
    if (ccsUnkept_) text += "  [" + ccsUnkeptNote() + "]\n";
    return text;
}

TiLink Project::tiLink(Configuration config) const {
    const ccs::Config* one = ccs_ ? ccsReading_.config(config) : 0;
    if (!one) return TiLink();
    TiLink link = one->link;
    // the configuration's assembly sources, which no compiler part takes (sourceLanguageFor): the link assembles them
    for (size_t i = 0; i < one->sources.size(); ++i) {
        std::string s = one->sources[i];
        for (size_t k = 0; k < s.size(); ++k) if (s[k] >= 'A' && s[k] <= 'Z') s[k] = static_cast<char>(s[k] - 'A' + 'a');
        if (s.size() > 4 && s.compare(s.size() - 4, 4, ".asm") == 0) link.assembly.push_back(one->sources[i]);
        else if (s.size() > 2 && s.compare(s.size() - 2, 2, ".s") == 0) link.assembly.push_back(one->sources[i]);
    }
    // a library configuration's objects are archived, not linked (compile.cpp, makeTiProgram)
    link.library = libraryFile(config);
    return link;
}

int Project::ccsConfiguration() const {
    if (!ccs_) return -1;
    std::string said = settings::ccsProjectState(root_).get("config").text(std::string());
    return said == "release" ? ConfigRelease : said == "debug" ? ConfigDebug : -1;
}

std::vector<std::string> Project::splitArguments(const std::string& line) {
    std::vector<std::string> out;
    std::string one;
    bool inQuote = false, any = false;
    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (c == '"') { inQuote = !inQuote; any = true; continue; }
        if (!inQuote && (c == ' ' || c == '\t')) {
            if (any) out.push_back(one);
            one.clear();
            any = false;
            continue;
        }
        one += c;
        any = true;
    }
    if (any) out.push_back(one);
    return out;
}

std::string Project::argumentsText() const {
    std::string line;
    for (size_t i = 0; i < target_.args.size(); ++i) {
        const std::string& one = target_.args[i];
        if (i) line += " ";
        if (one.empty() || one.find_first_of(" \t") != std::string::npos) line += "\"" + one + "\"";
        else line += one;
    }
    return line;
}

bool Project::rememberArguments(const std::string& line, std::string& error) {
    error.clear();
    if (!loaded_) { error = "there is no project to keep arguments for"; return false; }
    target_.args = splitArguments(line);
    if (!ccs_) return save(error);
    Json state = settings::ccsProjectState(root_);
    if (!state.is(Json::Object)) state = Json::object();
    Json list = Json::array();
    for (size_t i = 0; i < target_.args.size(); ++i) list.push(Json::fromText(target_.args[i]));
    state.set("args", list);
    if (settings::rememberCcsProjectState(root_, state)) return true;
    error = "cannot write settings.json, where a CCS project's state is kept";
    return false;
}

bool Project::rememberConfiguration(Configuration config) {
    if (!ccs_) return false;
    Json state = settings::ccsProjectState(root_);
    if (!state.is(Json::Object)) state = Json::object();
    state.set("config", Json::fromText(configName(config)));
    return settings::rememberCcsProjectState(root_, state);
}

bool Project::reloadIfCcs(std::string& error) {
    error.clear();
    if (!ccs_) return true;
    std::string open = open_, folder = root_, file = file_, workspace = ccsWorkspace_;
    // changes the edits file could not take are not there to be read again: they are carried over the reload
    const bool unkept = ccsUnkept_;
    const Json edits = ccsEdits_;
    const std::string why = ccsUnkeptWhy_;
    if (!loadCcs(folder, error, workspace)) return false;
    file_ = file;
    open_ = open;
    if (unkept) {
        ccsEdits_ = edits;
        ccsUnkept_ = true;
        ccsUnkeptWhy_ = why;
        fillFromCcs();
    }
    return true;
}

// ---- GRIDE's own changes to a CCS project ------------------------------------------------------------------------

bool Project::setCcsEdits(const Json& edits, std::string& error) {
    error.clear();
    if (!ccs_) { error = "the project is not a CCS project"; return false; }
    // measured against CCS's files as they are now: a file put in the folder since, a folder CCS has since added
    if (!reloadIfCcs(error)) return false;
    const Json normal = normalisedCcsEdits(ccsRaw_, edits, ccsOptionsOf(ccsRaw_));
    // the edits file written only when the changes differ from what it holds (the review of 2026-12-17: an OK that
    // changed nothing wrote it again); what it holds was read again by the reload above
    const std::string now = normal.size() > 0 ? normal.write() : std::string();
    const std::string held = ccsEdits_.is(Json::Object) && ccsEdits_.size() > 0 ? ccsEdits_.write() : std::string();
    // A file that cannot be written (the review of 2026-12-17, F8: the change was refused, so a CCS project could not
    // be changed at all - the complaint this began with): the changes are laid over the project all the same, for as
    // long as GRIDE is open, and that they are not kept is said (ccsUnkept), with the path tried. The next change, or
    // the next save of the project's state, tries the write again.
    ccsWrote_ = false;
    const bool write = now != held || ccsUnkept_;
    ccsEdits_ = normal.size() > 0 ? normal : Json();
    if (write) writeCcsEditsFile();
    fillFromCcs();
    return true;
}

std::string Project::ccsEditsFile() const {
    return block::ccsEditsFile(root_);
}

std::string Project::ccsUnkeptNote() const {
    return "NOT kept: " + (ccsUnkeptWhy_.empty() ? ccsEditsFile() + " cannot be written" : ccsUnkeptWhy_) +
           " - GRIDE's changes to the CCS project stay in effect until GRIDE closes";
}

void Project::writeCcsEditsFile() {
    std::string said, problem;
    const std::string text = ccsEdits_.is(Json::Object) && ccsEdits_.size() > 0 ? ccsEdits_.write() : std::string();
    ccsWrote_ = block::writeCcsEdits(root_, ccsRaw_.name, "ccs7", text, said, problem);
    ccsUnkept_ = !ccsWrote_;
    ccsUnkeptWhy_ = ccsWrote_ ? std::string() : problem;
    // a file that could not be taken at open has been put aside as .bad by a write that succeeded
    if (ccsWrote_) ccsEditsProblem_.clear();
    const std::string line = ccsWrote_ ? said : ccsUnkeptNote();
    if (!line.empty()) ccsSaid_ += (ccsSaid_.empty() ? "" : "\n") + line;
}

bool Project::setCcsCompilerOptions(const options::Store& draft, std::string& error) {
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    Json configs = objectAt(edits, "configurations");
    const options::Store theirs = ccsOptionsOf(ccsRaw_);
    for (size_t c = 0; c < ccsRaw_.configs.size(); ++c) {
        const ccs::Config& rc = ccsRaw_.configs[c];
        const std::string name = kCcsConfigNames[rc.which];
        Json mine = objectAt(configs, name);
        // an option where the draft is not what CCS's reading gives; the defines apart, as the changes keep them
        Json o = Json::object();
        for (size_t i = 0; i < options::count(); ++i) {
            const std::string id = options::at(i).id;
            if (path::endsIn(id, ".defines")) continue;
            const std::string value = draft.value(rc.which, id);
            if (value != theirs.value(rc.which, id)) o.set(id, Json::fromText(value));
        }
        mine.set("options", o);
        // the defines: the C++ tab's list where it was changed, else the C tab's - both are CCS's one list
        std::string now = draft.value(rc.which, "cxx.defines");
        if (now == options_.value(rc.which, "cxx.defines")) now = draft.value(rc.which, "c.defines");
        std::vector<std::string> want;
        size_t from = 0;
        while (from <= now.size()) {
            size_t semi = now.find(';', from);
            if (semi == std::string::npos) semi = now.size();
            std::string one = now.substr(from, semi - from);
            size_t a = one.find_first_not_of(" \t"), b = one.find_last_not_of(" \t");
            if (a != std::string::npos && !hasText(want, one.substr(a, b - a + 1))) want.push_back(one.substr(a, b - a + 1));
            from = semi + 1;
        }
        std::vector<std::string> add, remove;
        for (size_t i = 0; i < want.size(); ++i) if (!hasText(rc.defines, want[i])) add.push_back(want[i]);
        for (size_t i = 0; i < rc.defines.size(); ++i) if (!hasText(want, rc.defines[i])) remove.push_back(rc.defines[i]);
        mine.set("defines", addRemove(add, remove));
        configs.set(name, mine);
    }
    edits.set("configurations", configs);
    return setCcsEdits(edits, error);
}

std::vector<std::string> Project::ccsIncludes(Configuration config) const {
    std::vector<std::string> out;
    const ccs::Config* one = ccs_ ? ccsReading_.config(config) : 0;
    if (one) for (size_t i = 0; i < one->includes.size(); ++i) out.push_back(entryFor(root_, one->includes[i]));
    return out;
}

bool Project::setCcsIncludes(Configuration config, const std::vector<std::string>& dirs, std::string& error) {
    const ccs::Config* rc = ccs_ ? ccsRaw_.config(config) : 0;
    if (!rc) { error = std::string("the CCS project has no ") + kCcsConfigNames[config] + " configuration"; return false; }
    std::vector<std::string> add, remove;
    for (size_t i = 0; i < dirs.size(); ++i)
        if (!hasPlace(rc->includes, root_, dirs[i]) && !hasPlace(add, root_, dirs[i])) add.push_back(entryFor(root_, dirs[i]));
    for (size_t i = 0; i < rc->includes.size(); ++i)
        if (!hasPlace(dirs, root_, rc->includes[i])) remove.push_back(entryFor(root_, rc->includes[i]));
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    Json configs = objectAt(edits, "configurations");
    Json mine = objectAt(configs, kCcsConfigNames[config]);
    mine.set("includes", addRemove(add, remove));
    configs.set(kCcsConfigNames[config], mine);
    edits.set("configurations", configs);
    return setCcsEdits(edits, error);
}

std::vector<std::string> Project::ccsLibraries(Configuration config) const {
    std::vector<std::string> out;
    const ccs::Config* one = ccs_ ? ccsReading_.config(config) : 0;
    if (one) for (size_t i = 0; i < one->link.libraries.size(); ++i) out.push_back(libraryEntry(root_, one->link.libraries[i]));
    return out;
}

bool Project::setCcsLibraries(Configuration config, const std::vector<std::string>& libraries, std::string& error) {
    const ccs::Config* rc = ccs_ ? ccsRaw_.config(config) : 0;
    if (!rc) { error = std::string("the CCS project has no ") + kCcsConfigNames[config] + " configuration"; return false; }
    std::vector<std::string> add, remove;
    for (size_t i = 0; i < libraries.size(); ++i)
        if (!hasLibrary(rc->link.libraries, root_, libraries[i]) && !hasLibrary(add, root_, libraries[i])) add.push_back(libraryEntry(root_, libraries[i]));
    for (size_t i = 0; i < rc->link.libraries.size(); ++i)
        if (!hasLibrary(libraries, root_, rc->link.libraries[i])) remove.push_back(libraryEntry(root_, rc->link.libraries[i]));
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    Json configs = objectAt(edits, "configurations");
    Json mine = objectAt(configs, kCcsConfigNames[config]);
    mine.set("libraries", addRemove(add, remove));
    configs.set(kCcsConfigNames[config], mine);
    edits.set("configurations", configs);
    return setCcsEdits(edits, error);
}

bool Project::setCcsLibraryEverywhere(const std::string& place, bool linked, std::string& error) {
    if (!ccs_) { error = "the project is not a CCS project"; return false; }
    const std::string entry = libraryEntry(root_, place);
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    // an older change that put the library among the files: it is the libraries' now
    {
        Json files = objectAt(edits, "files");
        std::vector<std::string> add = textsOf(files.get("add"));
        if (dropPlace(add, root_, entry)) { files.set("add", listJson(add)); edits.set("files", files); }
    }
    Json configs = objectAt(edits, "configurations");
    for (size_t c = 0; c < ccsRaw_.configs.size(); ++c) {
        const ccs::Config& rc = ccsRaw_.configs[c];
        Json mine = objectAt(configs, kCcsConfigNames[rc.which]);
        Json libs = objectAt(mine, "libraries");
        std::vector<std::string> add = textsOf(libs.get("add")), remove = textsOf(libs.get("remove"));
        dropLibrary(add, root_, entry);
        dropLibrary(remove, root_, entry);
        const bool theirs = hasLibrary(rc.link.libraries, root_, entry);
        if (linked && !theirs) add.push_back(entry);
        if (!linked && theirs) remove.push_back(entry);
        mine.set("libraries", addRemove(add, remove));
        configs.set(kCcsConfigNames[rc.which], mine);
    }
    edits.set("configurations", configs);
    return setCcsEdits(edits, error);
}

namespace {
// the archive's first object member, and whether it is TI ELF: "!<arch>\n", 60-byte headers, the symbol table "/"
// and the long names "//" skipped. False with no name when the file is no archive or has no member.
bool firstMember(const std::string& file, std::string& name, bool& elf) {
    name.clear();
    elf = false;
    FILE* in = path::open(file, "rb");
    if (!in) return false;
    char magic[8];
    bool ok = std::fread(magic, 1, 8, in) == 8 && std::memcmp(magic, "!<arch>\n", 8) == 0;
    std::string longNames;
    while (ok) {
        char header[60];
        if (std::fread(header, 1, 60, in) != 60) { ok = false; break; }
        std::string id(header, 16);
        while (!id.empty() && id[id.size() - 1] == ' ') id.resize(id.size() - 1);
        const long size = std::strtol(std::string(header + 48, 10).c_str(), 0, 10);
        if (size < 0) { ok = false; break; }
        if (id == "/" || id == "//" || id == "/SYM64/") {
            if (id == "//") { longNames.resize(static_cast<size_t>(size)); if (size > 0 && std::fread(&longNames[0], 1, static_cast<size_t>(size), in) != static_cast<size_t>(size)) { ok = false; break; } }
            else std::fseek(in, size, SEEK_CUR);
            if (size % 2) std::fseek(in, 1, SEEK_CUR);
            continue;
        }
        if (id.size() > 1 && id[0] == '/' && std::isdigit(static_cast<unsigned char>(id[1]))) {
            const size_t at = static_cast<size_t>(std::strtol(id.c_str() + 1, 0, 10));
            const size_t end = longNames.find_first_of("/\n", at);
            id = at < longNames.size() ? longNames.substr(at, end == std::string::npos ? std::string::npos : end - at) : id;
        } else if (!id.empty() && id[id.size() - 1] == '/') id.resize(id.size() - 1);
        name = id;
        unsigned char head[4] = {0, 0, 0, 0};
        elf = size >= 4 && std::fread(head, 1, 4, in) == 4 && head[0] == 0x7F && head[1] == 'E' && head[2] == 'L' && head[3] == 'F';
        break;
    }
    std::fclose(in);
    return ok && !name.empty();
}
}

std::vector<std::string> Project::libraryWarnings(const std::vector<std::string>& libraries) const {
    std::vector<std::string> said;
    for (size_t i = 0; i < libraries.size(); ++i) {
        const std::string& lib = libraries[i];
        if (!(path::endsIn(lib, ".lib") || path::endsIn(lib, ".a"))) continue;
        const std::string file = ccs_ ? (bareName(root_, lib) ? std::string() : placeOf(root_, lib)) : path::absolute(absolute(withSlashes(lib)));
        if (file.empty() || !path::exists(file)) continue;
        std::string member;
        bool elf = false;
        if (firstMember(file, member, elf) && !elf)
            said.push_back(path::filename(lib) + ": its member " + member + " is not TI ELF (a COFF library?) - lnk6x refuses it; "
                           "rebuild it with cl6x --abi=eabi or from its sources");
    }
    return said;
}

bool Project::setCcsExcluded(const std::string& file, Configuration config, bool excluded, std::string& error) {
    if (!ccs_ || !ccsRaw_.config(config)) { error = std::string("the CCS project has no ") + kCcsConfigNames[config] + " configuration"; return false; }
    const std::string entry = entryFor(root_, file);
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    Json configs = objectAt(edits, "configurations");
    Json mine = objectAt(configs, kCcsConfigNames[config]);
    Json exclude = objectAt(mine, "exclude");
    std::vector<std::string> add = textsOf(exclude.get("add")), remove = textsOf(exclude.get("remove"));
    if (excluded) { dropPlace(remove, root_, entry); if (!hasPlace(add, root_, entry)) add.push_back(entry); }
    else { dropPlace(add, root_, entry); if (!hasPlace(remove, root_, entry)) remove.push_back(entry); }
    mine.set("exclude", addRemove(add, remove));
    configs.set(kCcsConfigNames[config], mine);
    edits.set("configurations", configs);
    return setCcsEdits(edits, error);
}

std::vector<std::string> Project::ccsChanges() const {
    std::vector<std::string> rows;
    if (!ccs_ || !ccsEdits_.is(Json::Object)) return rows;
    const std::vector<std::string> added = textsOf(ccsEdits_.get("files").get("add")), gone = textsOf(ccsEdits_.get("files").get("remove"));
    for (size_t i = 0; i < added.size(); ++i) rows.push_back("files|add|" + added[i] + "\tadded to the project: " + added[i]);
    for (size_t i = 0; i < gone.size(); ++i) rows.push_back("files|remove|" + gone[i] + "\ttaken out of the project: " + gone[i]);
    const options::Store theirs = ccsOptionsOf(ccsRaw_);
    for (int w = 0; w < ConfigCount; ++w) {
        const Json* mine = ccsConfigEdits(ccsEdits_, static_cast<Configuration>(w));
        if (!mine) continue;
        const std::string name = kCcsConfigNames[w];
        const struct { const char* key; const char* added; const char* removed; } lists[] = {
            {"includes", "include folder added", "CCS's include folder taken out"},
            {"defines", "define added", "CCS's define taken out"},
            {"exclude", "left out of the build", "built, where CCS leaves it out"},
            {"libraries", "library linked", "CCS's library not linked"},
        };
        for (size_t l = 0; l < sizeof lists / sizeof lists[0]; ++l) {
            const std::vector<std::string> a = textsOf(mine->get(lists[l].key).get("add")), r = textsOf(mine->get(lists[l].key).get("remove"));
            for (size_t i = 0; i < a.size(); ++i) rows.push_back(name + "|" + lists[l].key + "|add|" + a[i] + "\t" + name + ": " + lists[l].added + ": " + a[i]);
            for (size_t i = 0; i < r.size(); ++i) rows.push_back(name + "|" + lists[l].key + "|remove|" + r[i] + "\t" + name + ": " + lists[l].removed + ": " + r[i]);
        }
        const Json& o = mine->get("options");
        for (size_t i = 0; i < o.size(); ++i) {
            const options::Def* def = options::find(o.keyAt(i));
            const std::string was = theirs.value(static_cast<Configuration>(w), o.keyAt(i));
            rows.push_back(name + "|options|" + o.keyAt(i) + "\t" + name + ": " + (def ? std::string(def->label) + " (" + o.keyAt(i) + ")" : o.keyAt(i)) +
                           " = " + (o.valueAt(i).text(std::string()).empty() ? std::string("(none)") : o.valueAt(i).text(std::string())) +
                           " - CCS's: " + (was.empty() ? std::string("(none)") : was));
        }
    }
    return rows;
}

bool Project::ccsRevert(const std::string& key, std::string& error) {
    if (key.empty()) return setCcsEdits(Json(), error);
    Json edits = ccsEdits_.is(Json::Object) ? ccsEdits_ : Json::object();
    std::vector<std::string> part;
    for (size_t from = 0;;) {
        size_t bar = key.find('|', from);
        if (bar == std::string::npos || part.size() == 3) { part.push_back(key.substr(from)); break; }
        part.push_back(key.substr(from, bar - from));
        from = bar + 1;
    }
    if (part.size() == 3 && part[0] == "files") {
        Json files = objectAt(edits, "files");
        std::vector<std::string> list = textsOf(files.get(part[1]));
        dropPlace(list, root_, part[2]);
        files.set(part[1], listJson(list));
        edits.set("files", files);
    } else if (part.size() >= 3) {
        Json configs = objectAt(edits, "configurations");
        Json mine = objectAt(configs, part[0]);
        if (part[1] == "options") {
            Json o = objectAt(mine, "options");
            o.remove(part.size() == 4 ? part[2] + "|" + part[3] : part[2]);
            mine.set("options", o);
        } else if (part.size() == 4) {
            Json change = objectAt(mine, part[1]);
            std::vector<std::string> list = textsOf(change.get(part[2]));
            if (part[1] == "defines") list.erase(std::remove(list.begin(), list.end(), part[3]), list.end());
            else if (part[1] == "libraries") dropLibrary(list, root_, part[3]);
            else dropPlace(list, root_, part[3]);
            change.set(part[2], listJson(list));
            mine.set(part[1], change);
        }
        configs.set(part[0], mine);
        edits.set("configurations", configs);
    }
    return setCcsEdits(edits, error);
}

bool Project::builds(const std::string& file, Configuration config) const {
    if (!loaded_) return false;
    if (ccs_) {
        const ccs::Config* one = ccsReading_.config(config);
        return one && configBuilds(*one, root_, file);
    }
    const std::string rel = relative(withSlashes(file));
    const size_t g = groupOf(rel);
    if (g >= groups_.size()) return false;
    bool inTarget = target_.groups.empty();
    for (size_t i = 0; i < target_.groups.size(); ++i) if (target_.groups[i] == groups_[g].name) inTarget = true;
    if (!inTarget) return false;
    // what Black and the block leave out of a build: the .pro's "excludeFromBuild", and a configuration's own
    std::vector<std::string> out = textsOf(read_.get("excludeFromBuild"));
    const Json& configurations = read_.get("configurations");
    for (size_t i = 0; i < configurations.size(); ++i) {
        const std::string k = path::lower(configurations.keyAt(i)), want = path::lower(kCcsConfigNames[config]);
        if (k == want || k.compare(0, want.size() + 1, want + "|") == 0) {
            std::vector<std::string> more = textsOf(configurations.valueAt(i).get("excludeFromBuild"));
            out.insert(out.end(), more.begin(), more.end());
        }
    }
    return !hasPlace(out, root_, file);
}

bool Project::isLibrary(Configuration config) const {
    if (!loaded_) return false;
    if (ccs_) {
        const ccs::Config* one = ccsReading_.config(config);
        return one && one->isLibrary;
    }
    return path::lower(read_.get("template").text(std::string())).find("library") != std::string::npos;
}

std::string Project::libraryFile(Configuration config) const {
    const ccs::Config* one = ccs_ ? ccsReading_.config(config) : 0;
    if (!one || !one->isLibrary || one->libraryName.empty()) return std::string();
    // GRIDE's own folder for the project - never CCS's, whose next build would take what is left there for its own
    return path::join(path::join(path::parent(targetProgram()), one->name), one->libraryName);
}

}
