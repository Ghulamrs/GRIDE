// log.cpp - the build log (the design's 5.1): planned whole from a plan before anything runs, released in the
// plan's order whatever order the steps end in, the same text in the three outlooks.
//
// A program is written by its name and a file of the project from the project's folder; a file beside the tools
// is written from <tools>, the folder the head names once. So two outlooks building one project give logs that
// differ in the lines of the head that name the outlook and its folder.
#include "context.h"

#include <cstdio>

namespace gride { namespace compile {

namespace {

// One line for each file (1.24): a compile and the assemble of what it wrote are one item, any other step one of its
// own. No counter, on the screen or in the kept log (the user, 2026-12-29: "Not required [1/x]").
struct Item {
    std::vector<int> steps;       // the plan's steps this item holds: a compile and its assemble, or one step
    std::string what;             // what the screen's line is about: "account.c", "c-bank.exe", "fir.lib"
    bool released;
    Item() : released(false) {}
};

// between the tools of a file on the screen: "c90 -> masm", the -> as U+2192 (in UTF-8)
const char *const arrow = " \xE2\x86\x92 ";

struct StepState {
    bool done, upToDate;
    int exitCode;
    std::string output;
    double seconds;
    int lane;                     // which of the runner's workers ran it, 1, 2, 3 ...; 0 not said
    StepState() : done(false), upToDate(false), exitCode(0), seconds(0), lane(0) {}
};

// A compiler of GRIDE's own that compiled with nothing wrong says so in three lines: its (c) line, the file it wrote
// by its full name, and "<name>: compilation completed successfully - 0 errors". With the step's line and the
// command that told one file's compile in five lines. Here they are taken out of what the step wrote and told
// as one: `name` the compiler, `files` what it wrote, `rest` what followed the dash ("0 errors", and what it
// adds about a file compiled without -O). False, and nothing taken, where the compiler did not say it was done:
// a compile that failed, a -nologo, another maker's compiler.
bool cleanCompile(Words &lines, std::string &name, Words &files, std::string &rest) {
    const std::string done = ": compilation completed successfully - ";
    size_t at = lines.size();
    for (size_t k = 0; k < lines.size(); ++k) {
        const std::string t = trim(lines[k]);
        const size_t d = t.find(done);
        if (d == std::string::npos || d == 0 || t.find_first_of(" \t") < d) continue;
        name = t.substr(0, d);
        rest = t.substr(d + done.size());
        at = k;
    }
    if (at == lines.size()) return false;
    Words kept;
    for (size_t k = 0; k < lines.size(); ++k) {
        const std::string t = trim(lines[k]);
        if (k == at) continue;
        if (t.compare(0, 2, "\xC2\xA9") == 0) continue;                                   // the (c) line
        // a file by its full name and nothing else: C:\...\main.s, \\server\..., /Users/.../main.s
        const bool full = (t.size() > 3 && t[1] == ':' && (t[2] == '\\' || t[2] == '/')) || t.compare(0, 2, "\\\\") == 0 || (!t.empty() && t[0] == '/');
        if (full && t.find(": ") == std::string::npos && t.find('(') == std::string::npos) { files.push_back(t); continue; }
        kept.push_back(lines[k]);
    }
    lines.swap(kept);
    return true;
}

std::string padded(const std::string &s, size_t width) { return s.size() + 2 > width ? s + "  " : s + std::string(width - s.size(), ' '); }

std::string trimmedRight(std::string s) { while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1); return s; }

// the worker that ran a step, at the line's start: "1> ", "12> " (the user, 2026-12-24: "only index 1, 2, 3, 4,
// etc be printed in the 0 column - like, 1>"); nothing where the runner did not say
std::string laneMark(int lane) {
    if (lane <= 0) return std::string();
    char b[16];
    std::snprintf(b, sizeof b, "%d> ", lane);
    return b;
}

// provisional until the diagnostics reader of the design's step 7: a line counts when it says "error" or
// "warning" the way the tools' dialects all do, before a colon or after one
int counts(const std::string &line, const char *word) {
    std::string l = lower(line), w = word;
    // A line set in from the margin is what a compiler shows of the source, or the second line of a message: it is a
    // message of its own only where the word begins it (TI's " error #10234-D: ...", the preprocessor's "^ warning: ...").
    // One error on a line holding printf("an error occurred: %d") was counted twice (the review of 2026-12-02).
    if (!l.empty() && (l[0] == ' ' || l[0] == '\t')) {
        size_t at = l.find_first_not_of(" \t>");
        if (at != std::string::npos && l[at] == '^') at = l.find_first_not_of(" \t", at + 1);
        if (at == std::string::npos) return 0;
        if (l.compare(at, w.size(), w) != 0 && !(l.compare(at, 6, "fatal ") == 0 && l.compare(at + 6, w.size(), w) == 0)) return 0;
    }
    for (size_t at = l.find(w); at != std::string::npos; at = l.find(w, at + 1)) {
        bool before = at == 0 || l[at - 1] == ' ' || l[at - 1] == ':' || l[at - 1] == '\t';
        size_t end = at + w.size();
        bool after = end < l.size() && (l[end] == ':' || l[end] == ' ');
        if (before && after && (l.find(':', end) != std::string::npos || (at > 0 && l.rfind(':', at) != std::string::npos))) return 1;
    }
    return 0;
}

}

struct BuildLogData {
    Plan plan;
    FileSystem *fs;
    std::string projectFolder, toolsFolder, file;
    std::vector<std::string> head;
    std::vector<Item> items;
    std::vector<StepState> states;
    size_t next;                  // the first item not yet released
    bool failed, opened, screenCommands;      // screenCommands: the lines handed back show each command line
    int errors, warnings;
    double seconds;
    std::string text;

    BuildLogData() : fs(0), next(0), failed(false), opened(false), screenCommands(false), errors(0), warnings(0), seconds(0) {}

    std::string shownPath(const std::string &word) const {
        // a path inside a word (/out:C:\..., -IC:\...) is shortened where it starts
        std::string r = word;
        struct Short { const std::string *folder; const char *as; } shorts[2] = { { &projectFolder, "" }, { &toolsFolder, "<tools>\\" } };
        for (int i = 0; i < 2; ++i) {
            const std::string &f = *shorts[i].folder;
            if (f.empty()) continue;
            std::string lr = lower(r), lf = lower(f) + "\\";
            size_t at = lr.find(lf);
            if (at != std::string::npos) r = r.substr(0, at) + shorts[i].as + r.substr(at + lf.size());
        }
        return r;
    }

    std::string command(const Step &s) const {
        Words shown;
        for (size_t i = 0; i < s.argv.size(); ++i) shown.push_back(shownPath(s.argv[i]));
        return "      " + commandLine(leaf(s.program), shown);
    }


    // the tools of an item's first `ran` steps, "c90 -> masm"; all of them when `ran` is 0
    std::string toolsOf(const Item &item, size_t ran) const {
        if (ran == 0 || ran > item.steps.size()) ran = item.steps.size();
        std::string r;
        for (size_t i = 0; i < ran; ++i) r += (i ? arrow : "") + plan.steps[item.steps[i]].tool;
        return r;
    }

    // the screen's line of an item without its worker: "account.c    c90 -> masm"
    std::string brief(const Item &item, size_t ran = 0) const { return padded(item.what, 13) + toolsOf(item, ran); }

    static std::string counted(int errors, int warnings) {
        char b[64];
        std::snprintf(b, sizeof b, "%d error%s", errors, errors == 1 ? "" : "s");
        std::string r = b;
        if (warnings > 0) { std::snprintf(b, sizeof b, ", %d warning%s", warnings, warnings == 1 ? "" : "s"); r += b; }
        return r;
    }

    // a line of the log: always into the text that is kept; handed back for the screen unless it is a command
    // line and the screen does not show those
    void add(std::vector<std::string> &into, const std::string &line, bool isCommand = false) {
        if (!isCommand || screenCommands) into.push_back(line);
        text += line + "\r\n";
    }
    void kept(const std::string &line) { text += line + "\r\n"; }      // the kept log only, not the screen


    void save() { if (fs && opened && !file.empty()) fs->write(file, text); }

    // **One line a file on the screen** (1.24; the user, 2026-12-29). A file's compile and the assemble of what it
    // wrote are one line, the worker that ran them first, the tools, and what came of it:
    //     1> account.c    c90 -> masm - 0 errors
    // (the -> as U+2192); a link, an archive, a lone assemble the same: "1> c-bank.exe   link - 0 errors". Under it
    // each error and warning the tools wrote, one line each, after the same worker - "1> account.c(30,27): error:
    // ..." - and nothing else of what they wrote: no banner, no source line and caret, no exit code. A step that
    // failed with no line that says so is said in one line in the same form. The kept log has the same line, with no
    // counter, and under it everything: the reason each tool was chosen (the link's runtime among them), the file
    // written, each command, all the tools wrote and how a step that failed ended.
    void release(Item &item, std::vector<std::string> &into) {
        item.released = true;
        bool allUpToDate = true;
        for (size_t i = 0; i < item.steps.size(); ++i) if (!states[item.steps[i]].upToDate) allUpToDate = false;
        if (allUpToDate) {
            into.push_back(brief(item) + " - up to date");
            kept(brief(item) + " - up to date");
            return;
        }
        int itemErrors = 0, itemWarnings = 0, lane = 0;
        size_t ran = 0;
        bool stepFailed = false;
        Words said, commands, details;     // details: the kept log's, under the line
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const Step &s = plan.steps[item.steps[i]];
            const StepState &st = states[item.steps[i]];
            if (!s.why.empty()) details.push_back("      " + s.tool + ": " + s.why);
            if (st.upToDate) { details.push_back("      " + s.shown + " - up to date"); ++ran; continue; }
            if (!st.done) { details.push_back("      " + s.shown + " - not run"); break; }
            ++ran;
            if (lane == 0) lane = st.lane;
            Words lines = split(replaceAll(st.output, "\r", ""), "\n", true);
            while (!lines.empty() && trim(lines.back()).empty()) lines.pop_back();
            // what came of the file first, in one line, then how it was asked: "c90: obj\Debug\Win\main.s - 0 errors"
            std::string compiler, rest;
            Words written;
            if (s.kind == "compile" && st.exitCode == 0 && cleanCompile(lines, compiler, written, rest)) {
                std::string files;
                for (size_t k = 0; k < written.size(); ++k) files += (k ? ", " : "") + shownPath(written[k]);
                details.push_back("      " + compiler + ": " + (files.empty() ? "" : files + " - ") + rest);
            }
            details.push_back(command(s));
            if (screenCommands) commands.push_back(command(s));
            const int errorsBefore = itemErrors;
            for (size_t k = 0; k < lines.size(); ++k) {
                int e = counts(lines[k], "error"), w = counts(lines[k], "warning");
                // **A preprocessor's message under its source line** (the gate of Setup 1.10.50): c90 and cpp11 say a
                // missing header, #error and a conditional never closed as the source line, "C:\p\main.c:2: #include
                // "cfg.h"", and under it a caret and the message, "^ cannot find "cfg.h" - looked in ...". The screen
                // had the source line alone, from a failed step's own lines, or "^ warning: ..." with no file; now one
                // line in the compilers' own form - "main.c:2:10: error: cannot find "cfg.h" - looked in ..." - an
                // error unless the message says warning.
                std::string located;
                const bool caret = k > 0 && caretMessage(lines[k - 1], lines[k], located);
                if (caret && !w) e = 1;
                itemErrors += e;
                itemWarnings += w;
                details.push_back("      " + shownPath(lines[k]));
                if (caret) said.push_back(trim(shownPath(located)));
                else if (e || w) said.push_back(trim(shownPath(lines[k])));
            }
            seconds += st.seconds;
            if (st.exitCode != 0) {
                char b[160];
                // A program that crashed ends with a Windows status, not a code of its own: said as one.
                const unsigned status = static_cast<unsigned>(st.exitCode);
                const char *crash = status == 0xC00000FDu ? "a stack overflow"
                                  : status == 0xC0000005u ? "an access violation"
                                  : status == 0xC0000409u ? "a stack buffer overrun"
                                  : status == 0xC000001Du ? "an illegal instruction"
                                  : status == 0xC0000094u ? "an integer division by zero"
                                  : status == 0xC000013Au ? "Ctrl+C"
                                  : (status & 0xF0000000u) == 0xC0000000u ? "a Windows exception" : 0;
                if (crash != 0)
                    std::snprintf(b, sizeof b, "      exit code %d (0x%08X: %s stopped the program - it crashed)", st.exitCode,
                                  status, crash);
                else
                    std::snprintf(b, sizeof b, "      exit code %d", st.exitCode);
                details.push_back(b);
                // **A step that failed is an error, whether or not it said so**: a linker's "unresolved external
                // symbol", a compiler that crashed - the build ended "failed 0 errors" (the user trial of Setup
                // 1.10.5, G2). Its own lines that say "error" are counted instead where it wrote any.
                if (itemErrors == errorsBefore) {
                    const Words told = crash != 0 ? Words() : toldOf(lines, s.tool);
                    for (size_t k = 0; k < told.size(); ++k) said.push_back(item.what + ": error: " + told[k]);
                    itemErrors += told.empty() ? 1 : static_cast<int>(told.size());
                    if (told.empty())
                        said.push_back(item.what + ": error: " + s.tool + (crash != 0 ? std::string(" crashed - ") + crash + " stopped it" : std::string(" failed"))
                                       + (file.empty() ? std::string() : " (all it wrote is in " + leaf(file) + ")"));
                }
                stepFailed = true;
                break;
            }
        }
        const std::string mark = laneMark(lane);
        into.push_back(mark + brief(item, ran) + " - " + counted(itemErrors, itemWarnings));
        kept(mark + brief(item, ran) + " - " + counted(itemErrors, itemWarnings));
        for (size_t k = 0; k < details.size(); ++k) kept(details[k]);
        for (size_t k = 0; k < commands.size(); ++k) into.push_back(commands[k]);
        for (size_t k = 0; k < said.size(); ++k) into.push_back(mark + said[k]);
        errors += itemErrors;
        warnings += itemWarnings;
        if (stepFailed) failed = true;
    }

    // A caret line under a source line - "C:\p\main.c:2: #include "cfg.h"" and "        ^ cannot find ..." - as one
    // message in the compilers' form: "C:\p\main.c:2:10: error: cannot find ...", the column where the caret stands
    // under the source; "warning: " at the message's head makes it a warning. False for any other pair of lines.
    static bool caretMessage(const std::string &source, const std::string &line, std::string &out) {
        const size_t at = line.find_first_not_of(" \t");
        if (at == std::string::npos || at == 0 || line[at] != '^' || source.empty() || source[0] == ' ' || source[0] == '\t') return false;
        // the place: the first ":<digits>: " after the file's name (a drive's colon is followed by no digit)
        size_t end = std::string::npos;
        for (size_t c = source.find(':', 1); c != std::string::npos; c = source.find(':', c + 1)) {
            size_t d = c + 1;
            while (d < source.size() && source[d] >= '0' && source[d] <= '9') ++d;
            if (d > c + 1 && d + 1 < source.size() && source[d] == ':' && source[d + 1] == ' ') { end = d; break; }
        }
        if (end == std::string::npos) return false;
        std::string message = trim(line.substr(at + 1)), kind = "error";
        if (message.compare(0, 9, "warning: ") == 0) { kind = "warning"; message = message.substr(9); }
        else if (message.compare(0, 7, "error: ") == 0) message = message.substr(7);
        if (message.empty()) return false;
        const long column = static_cast<long>(at) - static_cast<long>(end + 2) + 1;
        out = source.substr(0, end) + ":" + std::to_string(column < 1 ? 1 : column) + ": " + kind + ": " + message;
        return true;
    }

    // What a tool that failed said, where no line of it reads as an error: one message a line, without the tool's name
    // before it - "unresolved symbol: broken" (lnk6x), and a line ending in ':' with each line set in under it,
    // "unresolved external symbol: broken" (link). Its banner and its notes are left to the kept log.
    static Words toldOf(const Words &lines, const std::string &tool) {
        Words r;
        for (size_t k = 0; k < lines.size(); ++k) {
            const std::string &l = lines[k];
            if (l.empty() || l[0] == ' ' || l[0] == '\t') continue;
            std::string t = trim(l);
            if (t.compare(0, 2, "\xC2\xA9") == 0) continue;                                 // the (c) line
            if (t.size() > tool.size() + 2 && same(t.substr(0, tool.size() + 2), tool + ": ")) t = t.substr(tool.size() + 2);
            if (t.compare(0, 6, "note: ") == 0 || t.empty()) continue;
            if (t[t.size() - 1] != ':') { r.push_back(t); continue; }
            bool any = false;
            for (size_t n = k + 1; n < lines.size() && !lines[n].empty() && (lines[n][0] == ' ' || lines[n][0] == '\t'); ++n) {
                r.push_back(t + " " + trim(lines[n]));
                any = true;
            }
            if (!any) r.push_back(t.substr(0, t.size() - 1));
        }
        return r;
    }

    // an item is due when its steps have all ended, or one of them ended badly: the steps after it will not run
    bool ready(const Item &item) const {
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const StepState &st = states[item.steps[i]];
            if (!st.done) return false;
            if (!st.upToDate && st.exitCode != 0) return true;
        }
        return true;
    }

    std::vector<std::string> due() {
        std::vector<std::string> r;
        while (!failed && next < items.size()) {
            Item &item = items[next];
            if (!ready(item)) break;
            release(item, r);
            ++next;
        }
        if (!r.empty()) save();
        return r;
    }
};

BuildLog::BuildLog(const Workspace &w, const Request &r, const Plan &plan, const std::string &outlook, const std::string &when)
    : data_(new BuildLogData()) {
    BuildLogData &d = *data_;
    d.plan = plan;
    d.fs = w.data_->fs;
    d.projectFolder = parent(tidy(r.project));
    d.toolsFolder = tidy(w.data_->paths.programFolder);
    d.states.resize(plan.steps.size());
    std::string project = stem(r.project);
    if (!plan.objectFolder.empty()) d.file = combine(plan.objectFolder, project + ".build.log");

    const char *what = r.action == Rebuild ? "GRIDE rebuild" : r.action == Clean ? "GRIDE clean" : r.action == CompileFile ? "GRIDE compile" : "GRIDE build";
    std::string configuration = trim(r.configuration).empty() ? std::string("Debug") : trim(r.configuration);
    d.head.push_back(padded(what, 14) + project + "   " + configuration + "   " + r.target + "   " + when + "   " + outlook);
    d.head.push_back(padded("tools", 14) + w.describe());
    d.head.push_back(padded("project", 14) + tidy(r.project));
    for (size_t i = 0; i < plan.listed.size(); ++i) {
        const Listed &l = plan.listed[i];
        if (!l.pattern) continue;
        d.head.push_back(padded("files", 14) + l.group + ": " + l.entry + (l.files.empty() ? " matches no file" : " -> " + join(l.files, ", ")));
    }
    if (!plan.cleans.empty()) {
        Words shown;
        for (size_t i = 0; i < plan.cleans.size(); ++i) shown.push_back(d.shownPath(plan.cleans[i]));
        d.head.push_back(padded("clean", 14) + join(shown, ", "));
    }
    if (!plan.cleanFiles.empty()) {
        Words shown;
        for (size_t i = 0; i < plan.cleanFiles.size(); ++i) shown.push_back(d.shownPath(plan.cleanFiles[i]));
        d.head.push_back(padded("clean", 14) + "its own files: " + join(shown, ", "));
    }
    for (size_t i = 0; i < plan.problems.size(); ++i)
        d.head.push_back(padded(plan.problems[i].severity, 14) + d.shownPath(plan.problems[i].text));
    for (size_t i = 0; i < plan.notes.size(); ++i)
        if (!startsWith(plan.notes[i], "runtime: ")) d.head.push_back(padded("note", 14) + d.shownPath(plan.notes[i]));

    // the items: a compile with the assemble of what it wrote (1.24), every other step on its own - a link or an
    // archive by what it writes, "c-bank.exe", "fir.lib"
    for (size_t i = 0; i < plan.steps.size(); ++i) {
        const Step &s = plan.steps[i];
        bool paired = false;
        if (s.kind == "assemble")
            for (size_t k = 0; k < d.items.size() && !paired; ++k) {
                Item &item = d.items[k];
                const Step &c = plan.steps[item.steps[0]];
                if (item.steps.size() != 1 || c.kind != "compile") continue;
                for (size_t o = 0; o < c.outputs.size() && !paired; ++o)
                    for (size_t n = 0; n < s.inputs.size() && !paired; ++n)
                        if (same(c.outputs[o], s.inputs[n])) { item.steps.push_back(static_cast<int>(i)); paired = true; }
            }
        if (paired) continue;
        Item item;
        item.steps.push_back(static_cast<int>(i));
        item.what = s.kind == "compile" || s.kind == "assemble" || s.outputs.empty() ? s.shown : leaf(s.outputs[0]);
        if (item.what.empty()) item.what = s.shown;
        d.items.push_back(item);
    }
    d.errors = 0;
    for (size_t i = 0; i < plan.problems.size(); ++i) {
        if (plan.problems[i].severity == "error") ++d.errors;
        if (plan.problems[i].severity == "warning") ++d.warnings;
    }
}

BuildLog::~BuildLog() { delete data_; }

std::string BuildLog::planned() const {
    const BuildLogData &d = *data_;
    std::string r;
    for (size_t i = 0; i < d.head.size(); ++i) r += d.head[i] + "\r\n";
    // each file's line, then for each of its steps the reason its tool was chosen and its command
    for (size_t i = 0; i < d.items.size(); ++i) {
        r += d.brief(d.items[i]) + "\r\n";
        for (size_t k = 0; k < d.items[i].steps.size(); ++k) {
            const Step &s = d.plan.steps[d.items[i].steps[k]];
            if (!s.why.empty()) r += "      " + s.tool + ": " + s.why + "\r\n";
            r += d.command(s) + "\r\n";
        }
    }
    for (size_t i = 0; i < d.plan.files.size(); ++i) r += padded("writes", 14) + d.shownPath(d.plan.files[i].first) + "\r\n";
    if (!d.plan.program.empty() && d.plan.runnable()) r += padded("builds", 14) + d.shownPath(d.plan.program) + "\r\n";
    return r;
}

// The dry run: every command a full build would run, in order, each written whole - the program's path, every
// argument, quoted as Windows wants them - so that the text is the script of the build. The folder the commands
// run in, the variables a command is given and the files written for a tool are part of it. Nothing is run and
// nothing is written; the first and the last line say so.
std::string BuildLog::dryRun() const {
    const BuildLogData &d = *data_;
    const char *banner = "DRY RUN ONLY - nothing was compiled, assembled or linked: these are the commands a full build would run";
    std::string r = std::string(banner) + "\r\n";
    for (size_t i = 0; i < d.head.size(); ++i) r += d.head[i] + "\r\n";
    if (!d.plan.steps.empty()) r += padded("folder", 14) + d.plan.steps[0].directory + "   (every command runs here)\r\n";
    for (size_t i = 0; i < d.plan.files.size(); ++i) {
        r += padded("writes", 14) + d.plan.files[i].first + "\r\n";
        Words lines = split(replaceAll(d.plan.files[i].second, "\r", ""), "\n", true);
        while (!lines.empty() && lines.back().empty()) lines.pop_back();
        for (size_t k = 0; k < lines.size(); ++k) r += "      | " + lines[k] + "\r\n";
    }
    for (size_t i = 0; i < d.items.size(); ++i) {
        r += d.brief(d.items[i]) + "\r\n";
        for (size_t k = 0; k < d.items[i].steps.size(); ++k) {
            const Step &s = d.plan.steps[d.items[i].steps[k]];
            if (!s.why.empty()) r += "      " + s.tool + ": " + s.why + "\r\n";
            for (size_t e = 0; e < s.environment.size(); ++e) r += "      set " + s.environment[e].first + "=" + s.environment[e].second + "\r\n";
            r += "      " + commandLine(s.program, s.argv) + "\r\n";
        }
    }
    if (!d.plan.runnable()) r += padded("not runnable", 14) + "the errors above stand in the way of this build\r\n";
    else if (d.plan.steps.empty()) r += padded("nothing", 14) + "this build has no command to run\r\n";
    else if (!d.plan.program.empty()) r += padded("would build", 14) + d.plan.program + "\r\n";
    return r + "DRY RUN ONLY - end\r\n";
}

void BuildLog::showCommands(bool onScreen) { data_->screenCommands = onScreen; }

// the head; the log of the build before is kept as .build.previous.log
std::vector<std::string> BuildLog::begin() {
    BuildLogData &d = *data_;
    std::vector<std::string> r;
    if (d.fs && !d.file.empty()) {
        std::string old;
        if (d.fs->isFile(d.file) && d.fs->read(d.file, old)) d.fs->write(d.file.substr(0, d.file.size() - 4) + ".previous.log", old);
        d.opened = true;
    }
    for (size_t i = 0; i < d.head.size(); ++i) d.add(r, d.head[i]);
    d.save();
    return r;
}

std::vector<std::string> BuildLog::finished(int step, int exitCode, const std::string &output, double seconds) {
    return finished(step, exitCode, output, seconds, 0);
}

std::vector<std::string> BuildLog::finished(int step, int exitCode, const std::string &output, double seconds, int lane) {
    BuildLogData &d = *data_;
    if (step < 0 || static_cast<size_t>(step) >= d.states.size()) return std::vector<std::string>();
    StepState &s = d.states[step];
    s.lane = lane;
    s.done = true;
    s.exitCode = exitCode;
    s.output = output;
    s.seconds = seconds;
    return d.due();
}

std::vector<std::string> BuildLog::upToDate(int step) {
    BuildLogData &d = *data_;
    if (step < 0 || static_cast<size_t>(step) >= d.states.size()) return std::vector<std::string>();
    d.states[step].done = true;
    d.states[step].upToDate = true;
    return d.due();
}

std::vector<std::string> BuildLog::end(double elapsed) {
    BuildLogData &d = *data_;
    std::vector<std::string> r;
    char count[96];
    std::snprintf(count, sizeof count, "%d error%s, %d warning%s   %.1f s", d.errors, d.errors == 1 ? "" : "s",
                  d.warnings, d.warnings == 1 ? "" : "s", elapsed >= 0 ? elapsed : d.seconds);
    bool whole = d.next == d.items.size() && !d.failed && d.plan.runnable();
    // a build that ended well says so in a word (1.24, the user: "Success!"), then what it built and the count
    if (whole) {
        d.add(r, padded("Success!", 14) + (d.plan.program.empty() ? std::string() : d.shownPath(d.plan.program) + "   ") + count);
    } else {
        // An item of several steps of which one ran and failed - the assembles of a build, when the first stops the
        // rest - is shown with what that step wrote and counted: it was "not run", the build "failed 0 errors", and the
        // assembler's message nowhere (the review of 2026-12-02).
        for (size_t i = d.next; i < d.items.size(); ++i) {
            if (d.items[i].released) continue;
            bool any = false;
            for (size_t k = 0; k < d.items[i].steps.size(); ++k) if (d.states[d.items[i].steps[k]].done) any = true;
            if (any) d.release(d.items[i], r);
            else d.add(r, padded("not run", 14) + d.brief(d.items[i]));
        }
        std::snprintf(count, sizeof count, "%d error%s, %d warning%s   %.1f s", d.errors, d.errors == 1 ? "" : "s",
                      d.warnings, d.warnings == 1 ? "" : "s", elapsed >= 0 ? elapsed : d.seconds);
        // and one that did not in the same way (the user, 2026-12-29: "Failed! with capital F too")
        d.add(r, padded("Failed!", 14) + count);
    }
    d.save();
    return r;
}

std::string BuildLog::text() const { return data_->text; }
std::string BuildLog::file() const { return data_->file; }
int BuildLog::errors() const { return data_->errors; }
int BuildLog::warnings() const { return data_->warnings; }

}}
