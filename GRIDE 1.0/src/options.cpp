#include "options.h"

#include <vector>

#include "block.h"
#include "settings.h"

namespace editor {

namespace options {

namespace {

struct Table {
    std::vector<Def> rows;
    std::vector<std::string> tabs;
    std::map<std::string, std::string> names;      // former name -> the name now
};

// toolchain.json's table, read once. Empty when the block cannot be used - nothing builds then - and a store keeps
// what it was given unread, so that a project saved meanwhile loses no option.
const Table& table() {
    static Table* found = 0;                        // a pointer: see activeStore below
    if (found) return *found;
    Table* t = new Table();
    std::vector<block::OptionRow> given;
    if (block::compilerOptions(given, t->tabs, t->names)) {
        for (size_t i = 0; i < given.size(); ++i) {
            Def d;
            d.id = given[i].id; d.tab = given[i].tab; d.label = given[i].label; d.hint = given[i].hint;
            d.control = given[i].control == "choice" ? Choice : given[i].control == "text" ? Text : Check;
            for (size_t k = 0; k < given[i].choices.size(); ++k) d.choices += (k ? "|" : "") + given[i].choices[k];
            const std::string own = d.control == Choice && !given[i].choices.empty() ? given[i].choices[0] : d.control == Check ? "0" : "";
            d.defaults[ConfigDebug] = given[i].debugDefault.empty() ? own : given[i].debugDefault;
            d.defaults[ConfigRelease] = given[i].releaseDefault.empty() ? own : given[i].releaseDefault;
            t->rows.push_back(d);
        }
    }
    found = t;
    return *found;
}

}

size_t count() { return table().rows.size(); }
const Def& at(size_t index) { return table().rows[index]; }
std::string nameNow(const std::string& id) {
    std::map<std::string, std::string>::const_iterator it = table().names.find(id);
    return it == table().names.end() ? id : it->second;
}
const Def* find(const std::string& id) {
    const std::string now = nameNow(id);
    for (size_t i = 0; i < count(); ++i) if (now == at(i).id) return &at(i);
    return 0;
}
size_t tabCount() { return table().tabs.size(); }
const char* tabName(size_t tab) { return tab < tabCount() ? table().tabs[tab].c_str() : ""; }

std::string defaultValue(Configuration config, const std::string& id) {
    const Def* def = find(id);
    return def ? def->defaults[config] : std::string();
}

std::string Store::value(Configuration config, const std::string& id) const {
    const Values& v = values_[config];
    Values::const_iterator it = v.find(nameNow(id));
    return it == v.end() ? defaultValue(config, id) : it->second;
}

void Store::set(Configuration config, const std::string& id, const std::string& value) {
    const std::string now = nameNow(id);
    if (value == defaultValue(config, now)) values_[config].erase(now);
    else values_[config][now] = value;
}

void Store::reset(Configuration config) { values_[config].clear(); }

bool Store::empty() const {
    for (int c = 0; c < ConfigCount; ++c) if (!values_[c].empty()) return false;
    return true;
}

Json Store::toJson() const {
    Json root = Json::object();
    for (int c = 0; c < ConfigCount; ++c) {
        if (values_[c].empty()) continue;
        Json one = Json::object();
        for (Values::const_iterator it = values_[c].begin(); it != values_[c].end(); ++it)
            one.set(it->first, Json::fromText(it->second));
        root.set(configName(static_cast<Configuration>(c)), one);
    }
    return root;
}

void Store::fromJson(const Json& json) {
    for (int c = 0; c < ConfigCount; ++c) {
        values_[c].clear();
        const Json& one = json.get(configName(static_cast<Configuration>(c)));
        for (size_t i = 0; i < one.size(); ++i) {
            // a former name reads as the name now, which wins where a file has both
            const std::string id = one.keyAt(i), now = nameNow(id);
            if (now != id && one.has(now)) continue;
            if (count() == 0) values_[c][id] = one.valueAt(i).text();
            else if (find(now)) set(static_cast<Configuration>(c), now, one.valueAt(i).text());
        }
    }
}

bool available(const std::string& given, const std::string& arch, std::string& why) {
    const std::string id = nameNow(given);
    why.clear();
    if (id == "c.g" || id == "cxx.g" || id == "shc.g") {
        if (emitsDebugInfo(id == "c.g" ? ToolCc1 : id == "cxx.g" ? ToolCxx1 : ToolShc, arch)) return true;
        why = "no line table for " + arch + " (x86_64-linux and arm64-darwin have one)";
        return false;
    }
    if (id == "asm.compress" && !isEmulated(arch)) {
        why = "compact instructions are the C6000's; tms6747 only";
        return false;
    }
    // tms6747: a Debug build links shmrt6xd.lib itself, and its session runs through sim6747 (M9);
    // the shalimar compiler links nothing for the C6000, so --debug has nothing to choose there.
    if (id == "shc.debugrt" && isEmulated(arch)) {
        why = "tms6747 takes the Debug runtime from the configuration - a Debug build links shmrt6xd.lib";
        return false;
    }
    return true;
}

// A Text list's entries: ';' between them - or a line break, the dialog's box having one entry per line -
// blanks trimmed, empty ones dropped.
static std::vector<std::string> entries(const std::string& list) {
    std::vector<std::string> out;
    size_t at = 0;
    while (at <= list.size()) {
        size_t semi = list.find_first_of(";\r\n", at);
        std::string one = list.substr(at, semi == std::string::npos ? std::string::npos : semi - at);
        size_t a = one.find_first_not_of(" \t"), b = one.find_last_not_of(" \t");
        if (a != std::string::npos) out.push_back(one.substr(a, b - a + 1));
        if (semi == std::string::npos) break;
        at = semi + 1;
    }
    return out;
}

// An entry as one argument: as it is, unless it holds a space, a tab or a quote - then in quotes, a quote
// inside escaped as \" and the backslashes in front of a quote, or of the closing one, doubled, as the C
// runtime splits a command line: MSG="hi there" -> "MSG=\"hi there\"".
static std::string quoted(const std::string& s) {
    if (s.find_first_of(" \t\"") == std::string::npos) return s;
    std::string out = "\"";
    size_t slashes = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\') { ++slashes; continue; }
        out.append(s[i] == '"' ? 2 * slashes + 1 : slashes, '\\');
        out += s[i];
        slashes = 0;
    }
    out.append(2 * slashes, '\\');
    return out + "\"";
}

std::string flags(const Store& store, ToolchainKind kind, Configuration config, const std::string& arch,
                  const path::Names* names) {
    std::string why, out;
    const char* tool = kind == ToolCc1 ? "c" : kind == ToolCxx1 ? "cxx" : kind == ToolShc ? "shc" : 0;
    if (!tool) return out;
    const std::string t(tool);
    std::string opt = store.value(config, t + ".opt");
    if (!opt.empty() && opt != "-O0") out += " " + opt;
    if (kind == ToolShc) {
        if (store.value(config, "shc.debugrt") == "1" && available("shc.debugrt", arch, why)) out += " --debug";
        if (store.value(config, "shc.g") == "1" && available("shc.g", arch, why)) out += " -g";
        if (store.value(config, "shc.search") == "0") out += " --no-search";
        if (store.value(config, "general.nologo") == "1") out += " -nologo";
        return out;
    }
    if (store.value(config, t + ".g") == "1" && available(t + ".g", arch, why)) out += " -g";
    if (kind == ToolCxx1 && store.value(config, "asm.compress") == "0" && available("asm.compress", arch, why))
        out += " --no_compress";
    std::vector<std::string> defs = entries(store.value(config, t + ".defines"));
    for (size_t i = 0; i < defs.size(); ++i) out += " -D" + quoted(names ? names->expand(defs[i]) : defs[i]);
    std::vector<std::string> undefs = entries(store.value(config, t + ".undefines"));
    for (size_t i = 0; i < undefs.size(); ++i) out += " -U" + quoted(names ? names->expand(undefs[i]) : undefs[i]);
    if (store.value(config, "general.nologo") == "1") out += " -nologo";
    std::string jobs = store.value(config, "general.jobs");
    if (!jobs.empty() && jobs != "Auto") out += " -j" + jobs;
    if (store.value(config, "general.time") == "1") out += " -time";
    return out;
}

std::map<std::string, std::string> environment(const Store& store, Configuration config) {
    std::map<std::string, std::string> env;
    env["CPP11_DECLINES"] = store.value(config, "cxx.declines") == "1" ? "1" : "";
    return env;
}

// Pointers, not objects: a native global with a destructor corrupts the window's onexit table
// (settings.cpp, "Pointers, never std::string globals").
static const Store* activeStore = 0;
static Store* installStore = 0;
static const Store* fallbackStore = 0;

Store& installation() {
    if (!installStore) installStore = new Store();
    installStore->fromJson(settings::compilerOptions());
    return *installStore;
}

const Store& active() { return activeStore ? *activeStore : fallbackStore ? *fallbackStore : installation(); }
void setFallback(const Store* store) { fallbackStore = store; }
void setActive(const Store* store) { activeStore = store; }
void release(const Store* store) { if (activeStore == store) activeStore = 0; }

}

}
