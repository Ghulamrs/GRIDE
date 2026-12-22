#ifndef EDITOR_OPTIONS_H
#define EDITOR_OPTIONS_H

#include <cstddef>
#include <map>
#include <string>

#include "json.h"
#include "toolchain.h"

namespace editor {

namespace options {

// **The compiler options a project sets, per configuration**, and the table both windowed front ends
// draw their Compiler Options dialog from: one row per option, the tab it sits on, its control and
// the flag it becomes. What is not set answers its default, and the defaults are the flags GRIDE passed before the dialog existed.
// What a menu already decides - the assembler, include paths, libraries, tool paths, the target - is not here.
enum Control { Check, Choice, Text };

// The table is toolchain.json's compilerOptions, read through the block (S3): White had a copy of it here.
struct Def {
    std::string id;        // "cxx.opt": the language, then the option; "asm.compress": the assembler's
    std::string tab;       // General, C (c90), C++ (cpp11), Shalimar
    std::string label;
    Control control;
    std::string choices;   // a Choice's values, '|' between them; the first is the compiler's default
    std::string hint;      // a line under the control, or ""
    std::string defaults[ConfigCount];
};

size_t count();
const Def& at(size_t index);
const Def* find(const std::string& id);          // a former name ("cpp11.opt") finds its option too
std::string nameNow(const std::string& id);     // the name an option has now, for one of its former names
size_t tabCount();
const char* tabName(size_t tab);

// One configuration's values, id to value; "1"/"0" for a Check, ';' between a Text list's entries
// (the dialog shows them one per line).
typedef std::map<std::string, std::string> Values;

class Store {
public:
    std::string value(Configuration config, const std::string& id) const;
    void set(Configuration config, const std::string& id, const std::string& value);
    void reset(Configuration config);
    // Only what differs from the default is written, so an untouched project's file is unchanged.
    Json toJson() const;
    void fromJson(const Json& json);
    bool empty() const;
private:
    Values values_[ConfigCount];
};

std::string defaultValue(Configuration config, const std::string& id);

// Whether an option means anything for this target, and why not when it does not.
bool available(const std::string& id, const std::string& arch, std::string& why);

// The flags a compiler is given for a configuration and target, from a store: what configFlags
// answers for c90, cpp11 and shalimar. MSVC and the host's c++ are not the dialog's.
// names: what a define or an undefine may use (path.h); none leaves them as they are written.
std::string flags(const Store& store, ToolchainKind kind, Configuration config, const std::string& arch,
                  const path::Names* names = 0);
// The environment a compile runs under, NAME=value pairs: CPP11_DECLINES where it is asked for.
std::map<std::string, std::string> environment(const Store& store, Configuration config);

// The store builds read: the open project's, else the installation's settings.json one.
const Store& active();
void setActive(const Store* store);   // null: the installation's
void release(const Store* store);     // the installation's again, if this one was active
Store& installation();
// What stands in for the installation's store where no project is open - a suite's own, so the
// machine's settings.json does not decide what it measures. Null: the installation's.
void setFallback(const Store* store);

}

}

#endif
