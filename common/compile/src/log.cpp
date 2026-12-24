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

struct Item {
    std::vector<int> steps;       // the plan's steps this numbered item holds (the assembles of a build are one)
    std::string head, brief;      // its line in the log; the same without the tool and the reason
    std::string number, shown;    // "[3/14] "; its line on the screen without the reason (1.22: one line a file)
    bool released;
    Item() : released(false) {}
};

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

    BuildLogData() : fs(0), next(0), failed(false), opened(false), screenCommands(true), errors(0), warnings(0), seconds(0) {}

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

    // a line of the log: always into the text that is kept; handed back for the screen unless it is a command
    // line and the screen does not show those
    void add(std::vector<std::string> &into, const std::string &line, bool isCommand = false) {
        if (!isCommand || screenCommands) into.push_back(line);
        text += line + "\r\n";
    }
    void kept(const std::string &line) { text += line + "\r\n"; }      // the kept log only, not the screen

    // **One line a file on the screen** (1.22; the user, 2026-12-24: "make it one/two liner, one compiler, one
    // assembler (may skip assembler, if it could be)"). A compile that ended well and said nothing but its own
    // "compilation completed successfully" is one line, the worker's mark first and what the compiler said last:
    // "1> [3/14] compile   main.c       c90 - 0 errors". The kept log holds what it always held - the reason the
    // compiler was chosen, the file written, the command - under the same mark.
    bool quietCompile(const Item &item, std::vector<std::string> &into) {
        if (item.steps.size() != 1) return false;
        const Step &s = plan.steps[item.steps[0]];
        const StepState &st = states[item.steps[0]];
        if (s.kind != "compile" || !st.done || st.upToDate || st.exitCode != 0) return false;
        Words lines = split(replaceAll(st.output, "\r", ""), "\n", true);
        while (!lines.empty() && trim(lines.back()).empty()) lines.pop_back();
        std::string compiler, rest;
        Words written;
        if (!cleanCompile(lines, compiler, written, rest)) return false;
        const std::string mark = laneMark(st.lane);
        into.push_back(mark + item.shown + " - " + rest);
        kept(mark + item.head);
        std::string files;
        for (size_t k = 0; k < written.size(); ++k) files += (k ? ", " : "") + shownPath(written[k]);
        kept("      " + compiler + ": " + (files.empty() ? "" : files + " - ") + rest);
        add(into, command(s), true);
        for (size_t k = 0; k < lines.size(); ++k) {        // a warning stays under its file, on the screen too
            errors += counts(lines[k], "error");
            warnings += counts(lines[k], "warning");
            add(into, "      " + shownPath(lines[k]));
        }
        seconds += st.seconds;
        return true;
    }

    // The assembles of a build that all ended well and said nothing that counts are one line on the screen -
    // "[13/14] assemble  12 files     masm - 0 errors" - and whole in the kept log.
    bool quietAssembles(const Item &item, std::vector<std::string> &into) {
        const Step &first = plan.steps[item.steps[0]];
        if (first.kind != "assemble") return false;
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const StepState &st = states[item.steps[i]];
            if (!st.done || st.upToDate || st.exitCode != 0) return false;
            Words lines = split(replaceAll(st.output, "\r", ""), "\n", true);
            for (size_t k = 0; k < lines.size(); ++k)
                if (counts(lines[k], "error") || counts(lines[k], "warning")) return false;
        }
        char many[32];
        std::snprintf(many, sizeof many, "%d files", static_cast<int>(item.steps.size()));
        const std::string what = item.steps.size() == 1 ? first.shown : std::string(many);
        // one file: its worker's mark, as a compile's line has; the files of many workers: none
        const std::string mark = item.steps.size() == 1 ? laneMark(states[item.steps[0]].lane) : std::string();
        into.push_back(trimmedRight(mark + item.number + padded(first.kind, 10) + padded(what, 13) + first.tool) + " - 0 errors");
        kept(mark + item.head);
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const Step &s = plan.steps[item.steps[i]];
            const StepState &st = states[item.steps[i]];
            kept((item.steps.size() == 1 ? std::string() : laneMark(st.lane)) + command(s));   // one file: the mark is on its head
            if (screenCommands) into.push_back(command(s));
            Words lines = split(replaceAll(st.output, "\r", ""), "\n", true);
            while (!lines.empty() && trim(lines.back()).empty()) lines.pop_back();
            for (size_t k = 0; k < lines.size(); ++k) kept("      " + shownPath(lines[k]));
            seconds += st.seconds;
        }
        return true;
    }

    void save() { if (fs && opened && !file.empty()) fs->write(file, text); }

    // the lines of one item, with what its steps wrote
    void release(Item &item, std::vector<std::string> &into) {
        item.released = true;
        bool allUpToDate = true;
        for (size_t i = 0; i < item.steps.size(); ++i) if (!states[item.steps[i]].upToDate) allUpToDate = false;
        if (allUpToDate) { add(into, item.brief + " - up to date"); return; }
        if (quietCompile(item, into) || quietAssembles(item, into)) return;
        // a step of its own shows the worker that ran it; the assembles of a build, run by several, none
        add(into, (item.steps.size() == 1 ? laneMark(states[item.steps[0]].lane) : std::string()) + item.head);
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const Step &s = plan.steps[item.steps[i]];
            const StepState &st = states[item.steps[i]];
            if (st.upToDate) { add(into, "      " + s.shown + " - up to date"); continue; }
            if (!st.done) { add(into, "      " + s.shown + " - not run"); continue; }
            Words lines = split(replaceAll(st.output, "\r", ""), "\n", true);
            while (!lines.empty() && trim(lines.back()).empty()) lines.pop_back();
            // what came of the file first, in one line, then how it was asked: "c90: obj\Debug\Win\main.s - 0 errors"
            std::string compiler, rest;
            Words written;
            if (s.kind == "compile" && st.exitCode == 0 && cleanCompile(lines, compiler, written, rest)) {
                std::string files;
                for (size_t k = 0; k < written.size(); ++k) files += (k ? ", " : "") + shownPath(written[k]);
                add(into, "      " + compiler + ": " + (files.empty() ? "" : files + " - ") + rest);
            }
            add(into, command(s), true);
            const int errorsBefore = errors;
            for (size_t k = 0; k < lines.size(); ++k) {
                errors += counts(lines[k], "error");
                warnings += counts(lines[k], "warning");
                add(into, "      " + shownPath(lines[k]));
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
                add(into, b);
                // **A step that failed is an error, whether or not it said so**: a linker's "unresolved external
                // symbol", a compiler that crashed - the build ended "failed 0 errors" (the user trial of Setup
                // 1.10.5, G2). Its own lines that say "error" are counted instead where it wrote any.
                if (errors == errorsBefore) ++errors;
                if (!screenCommands) into.push_back(command(s));      // a step that failed shows its command after all
                failed = true;
            }
        }
    }

    std::vector<std::string> due() {
        std::vector<std::string> r;
        while (!failed && next < items.size()) {
            Item &item = items[next];
            bool ready = true;
            for (size_t i = 0; i < item.steps.size(); ++i) if (!states[item.steps[i]].done) ready = false;
            if (!ready) break;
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
    for (size_t i = 0; i < plan.problems.size(); ++i)
        d.head.push_back(padded(plan.problems[i].severity, 14) + d.shownPath(plan.problems[i].text));
    for (size_t i = 0; i < plan.notes.size(); ++i)
        if (!startsWith(plan.notes[i], "runtime: ")) d.head.push_back(padded("note", 14) + d.shownPath(plan.notes[i]));

    // the numbered items: one per step, the assembles of one tool together
    for (size_t i = 0; i < plan.steps.size(); ++i) {
        const Step &s = plan.steps[i];
        if (s.kind == "assemble" && !d.items.empty()) {
            const Step &before = plan.steps[d.items.back().steps[0]];
            if (before.kind == "assemble" && before.tool == s.tool) { d.items.back().steps.push_back(static_cast<int>(i)); continue; }
        }
        Item item;
        item.steps.push_back(static_cast<int>(i));
        d.items.push_back(item);
    }
    for (size_t i = 0; i < d.items.size(); ++i) {
        Item &item = d.items[i];
        const Step &s = plan.steps[item.steps[0]];
        Words shown;
        for (size_t k = 0; k < item.steps.size(); ++k) shown.push_back(plan.steps[item.steps[k]].shown);
        char number[32];
        std::snprintf(number, sizeof number, "[%d/%d] ", static_cast<int>(i + 1), static_cast<int>(d.items.size()));
        item.head = number + padded(s.kind, 10) + padded(join(shown, ", "), 13) + padded(s.tool, 10) + s.why;
        item.brief = number + padded(s.kind, 10) + join(shown, ", ");
        item.number = number;
        item.shown = trimmedRight(number + padded(s.kind, 10) + padded(join(shown, ", "), 13) + s.tool);
        while (!item.head.empty() && item.head[item.head.size() - 1] == ' ') item.head.erase(item.head.size() - 1);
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
    for (size_t i = 0; i < d.items.size(); ++i) {
        r += d.items[i].head + "\r\n";
        for (size_t k = 0; k < d.items[i].steps.size(); ++k) r += d.command(d.plan.steps[d.items[i].steps[k]]) + "\r\n";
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
        r += d.items[i].head + "\r\n";
        for (size_t k = 0; k < d.items[i].steps.size(); ++k) {
            const Step &s = d.plan.steps[d.items[i].steps[k]];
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
    if (whole) {
        d.add(r, padded(d.plan.program.empty() ? "done" : "built", 14) +
                 (d.plan.program.empty() ? std::string() : d.shownPath(d.plan.program) + "   ") + count);
    } else {
        // An item of several steps of which one ran and failed - the assembles of a build, when the first stops the
        // rest - is shown with what that step wrote and counted: it was "not run", the build "failed 0 errors", and the
        // assembler's message nowhere (the review of 2026-12-02).
        for (size_t i = d.next; i < d.items.size(); ++i) {
            if (d.items[i].released) continue;
            bool any = false;
            for (size_t k = 0; k < d.items[i].steps.size(); ++k) if (d.states[d.items[i].steps[k]].done) any = true;
            if (any) d.release(d.items[i], r);
            else d.add(r, padded("not run", 14) + d.items[i].brief);
        }
        std::snprintf(count, sizeof count, "%d error%s, %d warning%s   %.1f s", d.errors, d.errors == 1 ? "" : "s",
                      d.warnings, d.warnings == 1 ? "" : "s", elapsed >= 0 ? elapsed : d.seconds);
        d.add(r, padded("failed", 14) + count);
    }
    d.save();
    return r;
}

std::string BuildLog::text() const { return data_->text; }
std::string BuildLog::file() const { return data_->file; }
int BuildLog::errors() const { return data_->errors; }
int BuildLog::warnings() const { return data_->warnings; }

}}
