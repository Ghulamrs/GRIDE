#pragma once

// TI's assembly macros, as far as the hand-written sources of a CCS project use them (SPRUI03, "Macro Language"):
//
//     VEC_ENTRY .macro addr            a definition: the name in the label column, the parameters after .macro
//         STW   B0, *--B15
//         MVKL  addr, B0
//         ...
//         .endm
//     vec4:  VEC_ENTRY timer_isr       a call: the body, each parameter replaced by its argument
//
// A parameter is replaced where it stands as a whole word, and between colons inside one (lab:n: with n = 4 is lab4).
// A call may carry a label, which is placed before the body. A body may call another macro; .mexit leaves the one it
// is in. An argument in double quotes loses them. `.copy "file"` and `.include "file"` bring in another file's lines.
// What is not read is refused by name rather than assembled wrongly:
// .mlib, .var, .loop inside a body. The same file is asm6x's and the emulators' assembler's (vm6747, sim6747), so that
// a source assembles to an object and runs from its text alike.
//
// expandMacros turns a file's lines into the lines to assemble; origin[k] is the line of the file that out[k] came
// from - a call's line for every line of its body - for the messages.

#include <cstdlib>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace ti_macros {

inline bool wordChar(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '$';
}
inline std::string trimmed(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
    return s.substr(a, b - a);
}
inline std::string upperCase(std::string s) {
    for (size_t i = 0; i < s.size(); i++) if (s[i] >= 'a' && s[i] <= 'z') s[i] = static_cast<char>(s[i] - 'a' + 'A');
    return s;
}
// The line without its comment: from a ; outside a string, or the whole of a line that starts with * or ;.
inline std::string withoutComment(const std::string &line) {
    if (!line.empty() && line[0] == '*') return std::string();
    bool quoted = false;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '"') quoted = !quoted;
        else if (line[i] == ';' && !quoted) return line.substr(0, i);
    }
    return line;
}
// A statement's parts: the label (a word in the first column, with or without its colon), the word after it, the rest.
struct Parts { std::string label, word, rest; };
inline Parts split(const std::string &line) {
    Parts p;
    // a line read where '\r' is kept (not Windows' text mode) ends a CRLF file's `.endm` with it
    std::string s = withoutComment(line);
    while (!s.empty() && s[s.size() - 1] == '\r') s.erase(s.size() - 1);
    size_t i = 0;
    if (!s.empty() && s[0] != ' ' && s[0] != '\t') {
        while (i < s.size() && s[i] != ' ' && s[i] != '\t' && s[i] != ':') i++;
        p.label = s.substr(0, i);
        if (i < s.size() && s[i] == ':') i++;
    }
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) i++;
    size_t w = i;
    while (i < s.size() && s[i] != ' ' && s[i] != '\t') i++;
    p.word = s.substr(w, i - w);
    p.rest = trimmed(s.substr(i));
    return p;
}
// Arguments, or parameters: separated by commas outside quotes and parentheses.
inline std::vector<std::string> items(const std::string &s) {
    std::vector<std::string> out;
    if (trimmed(s).empty()) return out;
    std::string cur;
    bool quoted = false;
    int depth = 0;
    for (size_t i = 0; i < s.size(); i++) {
        const char c = s[i];
        if (c == '"') quoted = !quoted;
        if (!quoted && c == '(') depth++;
        if (!quoted && c == ')') depth--;
        if (c == ',' && !quoted && depth == 0) { out.push_back(trimmed(cur)); cur.clear(); }
        else cur += c;
    }
    out.push_back(trimmed(cur));
    for (size_t k = 0; k < out.size(); k++)
        if (out[k].size() >= 2 && out[k][0] == '"' && out[k][out[k].size() - 1] == '"') out[k] = out[k].substr(1, out[k].size() - 2);
    return out;
}

struct Macro { std::vector<std::string> params, body; int line = 0; };

inline std::string substitute(const std::string &line, const Macro &m, const std::vector<std::string> &args) {
    std::string out;
    size_t i = 0;
    bool quoted = false;
    while (i < line.size()) {
        const char c = line[i];
        if (c == '"') { quoted = !quoted; out += c; i++; continue; }
        if (!quoted && c == ';') { out += line.substr(i); break; }
        // :name: inside a word
        if (!quoted && c == ':' && i + 1 < line.size() && wordChar(line[i + 1])) {
            size_t e = i + 1;
            while (e < line.size() && wordChar(line[e])) e++;
            if (e < line.size() && line[e] == ':') {
                const std::string name = line.substr(i + 1, e - i - 1);
                bool done = false;
                for (size_t k = 0; k < m.params.size(); k++)
                    if (m.params[k] == name) { out += k < args.size() ? args[k] : std::string(); done = true; break; }
                if (done) { i = e + 1; continue; }
            }
        }
        if (!quoted && wordChar(c) && (i == 0 || !wordChar(line[i - 1]))) {
            size_t e = i;
            while (e < line.size() && wordChar(line[e])) e++;
            const std::string word = line.substr(i, e - i);
            bool done = false;
            for (size_t k = 0; k < m.params.size(); k++)
                if (m.params[k] == word) { out += k < args.size() ? args[k] : std::string(); done = true; break; }
            if (!done) out += word;
            i = e;
            continue;
        }
        out += c;
        i++;
    }
    return out;
}

inline bool expand(const std::map<std::string, Macro> &macros, const std::string &line, int origin, int depth,
                   std::vector<std::string> &out, std::vector<int> &origins, std::string &error) {
    const Parts p = split(line);
    std::map<std::string, Macro>::const_iterator m = p.word.empty() ? macros.end() : macros.find(p.word);
    if (m == macros.end()) { out.push_back(line); origins.push_back(origin); return true; }
    if (depth > 32) { error = "line " + std::to_string(origin) + ": the macro '" + p.word + "' calls itself without end"; return false; }
    const std::vector<std::string> args = items(p.rest);
    if (args.size() > m->second.params.size()) {
        error = "line " + std::to_string(origin) + ": the macro '" + p.word + "' takes " + std::to_string(m->second.params.size()) +
                " argument" + (m->second.params.size() == 1 ? "" : "s") + ", and " + std::to_string(args.size()) + " were given";
        return false;
    }
    if (!p.label.empty()) { out.push_back(p.label + ":"); origins.push_back(origin); }
    for (size_t k = 0; k < m->second.body.size(); k++) {
        const std::string text = substitute(m->second.body[k], m->second, args);
        const std::string word = upperCase(split(text).word);
        if (word == ".MEXIT") break;
        if (word == ".LOOP" || word == ".VAR" || word == ".MLIB") {
            error = "line " + std::to_string(origin) + ": " + split(text).word + " in the macro '" + p.word + "' is not read by this assembler";
            return false;
        }
        if (!expand(macros, text, origin, depth + 1, out, origins, error)) return false;
    }
    return true;
}

}   // namespace ti_macros

namespace ti_macros {

// Conditional assembly (asm6x 1.8): .if / .elseif / .else / .endif, nested, as TI's assembler reads them - the user's TI
// intvecs.asm, written for COFF, renames its names for EABI under `.if $isdefed("__TI_EABI__")`, and 1.7 refused the
// .if by name. An expression is integers (C's 0x, TI's 100h), names, $isdefed("name") or $isdefed(name), ( ), and C's
// operators - ! ~ - * / % + - << >> < <= > >= == != (and TI's = for ==) & ^ | && ||. A name is what this file has
// .set, .equ or .asg before the line, or one the assembler predefines; any other is 0, and $isdefed of it is 0. The
// predefined names are EABI's, the only ABI these assemblers write: __TI_EABI__, __TI_ELFABI__, _TMS320C6X,
// _TMS320C6740, .TMS320C6X and .TMS320C6740, each 1.
struct Conditions {
    struct Level { bool parent, active, taken, sawElse; int line; };
    std::vector<Level> stack;
    std::map<std::string, long long> names;
    Conditions() {
        const char *pre[] = { "__TI_EABI__", "__TI_ELFABI__", "_TMS320C6X", "_TMS320C6740", ".TMS320C6X", ".TMS320C6740" };
        for (size_t i = 0; i < sizeof pre / sizeof pre[0]; i++) names[pre[i]] = 1;
    }
    bool active() const { return stack.empty() || stack.back().active; }

    // The expression reader: s, at i, with err set on the first fault.
    struct Reader {
        const std::string &s; size_t i; const std::map<std::string, long long> &names; std::string err;
        Reader(const std::string &t, const std::map<std::string, long long> &n) : s(t), i(0), names(n) {}
        void ws() { while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) i++; }
        bool eat(const char *op) {
            ws();
            size_t n = 0; while (op[n]) n++;
            if (s.compare(i, n, op) != 0) return false;
            // `<` is not `<<` or `<=`, `=` is not `==`, `&` is not `&&`, `|` is not `||`
            if (n == 1 && i + 1 < s.size() && (((op[0] == '<' || op[0] == '>') && (s[i + 1] == op[0] || s[i + 1] == '=')) ||
                ((op[0] == '&' || op[0] == '|' || op[0] == '=') && s[i + 1] == op[0]) || (op[0] == '!' && s[i + 1] == '='))) return false;
            i += n; return true;
        }
        std::string word() {
            ws();
            size_t b = i;
            if (i < s.size() && (s[i] == '.' || s[i] == '$')) i++;
            while (i < s.size() && wordChar(s[i])) i++;
            return s.substr(b, i - b);
        }
        long long primary() {
            ws();
            if (i >= s.size()) { if (err.empty()) err = "the expression ends early"; return 0; }
            if (eat("(")) { long long v = orOr(); if (!eat(")") && err.empty()) err = "a ( is not closed"; return v; }
            if (eat("!")) return !primary();
            if (eat("~")) return ~primary();
            if (eat("-")) return -primary();
            if (eat("+")) return primary();
            if (s[i] >= '0' && s[i] <= '9') {
                size_t b = i;
                while (i < s.size() && wordChar(s[i])) i++;
                std::string n = s.substr(b, i - b);
                const char last = n[n.size() - 1];
                if (last == 'h' || last == 'H') return static_cast<long long>(std::strtoull(n.substr(0, n.size() - 1).c_str(), 0, 16));
                char *e = 0;
                long long v = static_cast<long long>(std::strtoull(n.c_str(), &e, 0));
                if (e && *e && err.empty()) err = "'" + n + "' is not a number";
                return v;
            }
            std::string w = word();
            if (w.empty()) { if (err.empty()) err = std::string("'") + s[i] + "' is not read in an expression"; i = s.size(); return 0; }
            if (upperCase(w) == "$ISDEFED" || upperCase(w) == "$DEFINED") {
                if (!eat("(")) { if (err.empty()) err = w + " takes a name in ( )"; return 0; }
                ws();
                std::string n;
                if (i < s.size() && s[i] == '"') { size_t e = s.find('"', i + 1); n = s.substr(i + 1, e == std::string::npos ? std::string::npos : e - i - 1); i = e == std::string::npos ? s.size() : e + 1; }
                else n = word();
                if (!eat(")") && err.empty()) err = w + "( is not closed";
                return names.count(n) ? 1 : 0;
            }
            std::map<std::string, long long>::const_iterator f = names.find(w);
            return f == names.end() ? 0 : f->second;
        }
        long long mul() { long long v = primary(); for (;;) { if (eat("*")) v *= primary(); else if (eat("/")) { long long d = primary(); v = d ? v / d : 0; } else if (eat("%")) { long long d = primary(); v = d ? v % d : 0; } else return v; } }
        long long add() { long long v = mul(); for (;;) { if (eat("+")) v += mul(); else if (eat("-")) v -= mul(); else return v; } }
        long long shift() { long long v = add(); for (;;) { if (eat("<<")) v <<= add(); else if (eat(">>")) v >>= add(); else return v; } }
        long long rel() { long long v = shift(); for (;;) { if (eat("<=")) v = v <= shift(); else if (eat(">=")) v = v >= shift(); else if (eat("<")) v = v < shift(); else if (eat(">")) v = v > shift(); else return v; } }
        long long eq() { long long v = rel(); for (;;) { if (eat("==")) v = v == rel(); else if (eat("!=")) v = v != rel(); else if (eat("=")) v = v == rel(); else return v; } }
        long long band() { long long v = eq(); while (eat("&")) v &= eq(); return v; }
        long long bxor() { long long v = band(); while (eat("^")) v ^= band(); return v; }
        long long bor() { long long v = bxor(); while (eat("|")) v |= bxor(); return v; }
        long long andAnd() { long long v = bor(); while (eat("&&")) { long long r = bor(); v = v && r; } return v; }
        long long orOr() { long long v = andAnd(); while (eat("||")) { long long r = andAnd(); v = v || r; } return v; }
    };
    bool value(const std::string &text, long long &v, std::string &err) const {
        Reader r(text, names);
        v = r.orOr();
        r.ws();
        if (r.err.empty() && r.i < text.size()) r.err = "'" + text.substr(r.i) + "' is left over after the expression";
        err = r.err;
        return err.empty();
    }

    // One line: true when it was a conditional directive (and is not to be assembled); keep says whether any other
    // line is assembled where it stands. A name .set, .equ or .asg in an active line is noted for the expressions.
    bool line(const Parts &p, int at, bool &keep, std::string &error) {
        const std::string w = upperCase(p.word);
        const std::string where = "line " + std::to_string(at) + ": ";
        keep = active();
        if (w == ".IF") {
            Level l; l.parent = active(); l.active = false; l.taken = false; l.sawElse = false; l.line = at;
            if (l.parent) {
                long long v = 0; std::string e;
                if (!value(trimmed(p.rest), v, e)) { error = where + ".if: " + e; return true; }
                l.active = l.taken = v != 0;
            }
            stack.push_back(l);
            return true;
        }
        if (w == ".ELSEIF" || w == ".ELSE" || w == ".ENDIF") {
            if (stack.empty()) { error = where + p.word + " without an .if before it"; return true; }
            Level &l = stack.back();
            if (w == ".ENDIF") { stack.pop_back(); return true; }
            if (l.sawElse) { error = where + p.word + " after the .else of the .if on line " + std::to_string(l.line); return true; }
            if (w == ".ELSE") { l.sawElse = true; l.active = l.parent && !l.taken; l.taken = l.taken || l.active; return true; }
            l.active = false;
            if (l.parent && !l.taken) {
                long long v = 0; std::string e;
                if (!value(trimmed(p.rest), v, e)) { error = where + ".elseif: " + e; return true; }
                l.active = l.taken = v != 0;
            }
            return true;
        }
        if (keep && !p.label.empty() && (w == ".SET" || w == ".EQU")) {
            long long v = 0; std::string e;
            names[p.label] = value(trimmed(p.rest), v, e) ? v : 1;
        }
        if (keep && w == ".ASG") {
            const std::vector<std::string> it = items(p.rest);
            if (it.size() == 2) {
                long long v = 0; std::string e;
                names[trimmed(it[1])] = value(trimmed(it[0]), v, e) ? v : 1;
            }
        }
        return false;
    }
    bool finish(std::string &error) const {
        if (stack.empty()) return true;
        error = "line " + std::to_string(stack.back().line) + ": the .if has no .endif";
        return false;
    }
};

// One file's lines: its macros defined, its calls expanded, and `.copy "file"` / `.include "file"` replaced by that
// file's lines, read the same way - beside the file that names it, where the name is not a whole path. `top` is the
// line of the outermost file every line here is charged to, or 0 for that file itself.
inline bool process(const std::vector<std::string> &in, int top, const std::string &dir, int depth, std::map<std::string, Macro> &macros,
                    std::vector<std::string> &out, std::vector<int> &origin, std::string &error, Conditions &cond) {
    for (size_t i = 0; i < in.size(); i++) {
        const int at = top != 0 ? top : static_cast<int>(i) + 1;
        const std::string where = "line " + std::to_string(at) + ": ";
        const Parts p = split(in[i]);
        const std::string word = upperCase(p.word);
        {   // 1.8: .if / .elseif / .else / .endif, and the lines they leave out
            bool keep = true;
            if (cond.line(p, at, keep, error)) { if (!error.empty()) return false; continue; }
            if (!error.empty()) return false;
            if (!keep) continue;
        }
        if (word == ".MACRO") {
            if (p.label.empty()) { error = where + ".macro needs the macro's name before it, in the first column"; return false; }
            Macro m;
            m.params = items(p.rest);
            m.line = at;
            size_t k = i + 1;
            for (; k < in.size(); k++) {
                const std::string w = upperCase(split(in[k]).word);
                if (w == ".ENDM") break;
                if (w == ".MACRO") { error = where + "a macro defined inside the macro '" + p.label + "' is not read by this assembler"; return false; }
                m.body.push_back(in[k]);
            }
            if (k == in.size()) { error = where + "the macro '" + p.label + "' has no .endm"; return false; }
            macros[p.label] = m;
            i = k;
            continue;
        }
        if (word == ".ENDM") { error = where + ".endm without a .macro before it"; return false; }
        if (word == ".MLIB") { error = where + ".mlib, a library of macros, is not read by this assembler"; return false; }
        if (word == ".COPY" || word == ".INCLUDE") {
            std::vector<std::string> names = items(p.rest);
            if (names.size() != 1 || names[0].empty()) { error = where + p.word + " takes one file name"; return false; }
            if (depth > 16) { error = where + p.word + " of '" + names[0] + "': the files include one another without end"; return false; }
            std::string path = names[0];
            const bool whole = path.size() > 1 && (path[0] == '/' || path[0] == '\\' || path[1] == ':');
            if (!whole && !dir.empty()) path = dir + "/" + path;
            std::ifstream f(path.c_str());
            if (!f) { error = where + p.word + ": cannot open '" + path + "'"; return false; }
            std::vector<std::string> lines;
            std::string text;
            while (std::getline(f, text)) {
                if (!text.empty() && text[text.size() - 1] == '\r') text.erase(text.size() - 1);
                lines.push_back(text);
            }
            const size_t slash = path.find_last_of("/\\");
            if (!process(lines, at, slash == std::string::npos ? std::string() : path.substr(0, slash), depth + 1, macros, out, origin, error, cond)) {
                error += " (in " + names[0] + ")";
                return false;
            }
            continue;
        }
        if (macros.empty()) { out.push_back(in[i]); origin.push_back(at); continue; }
        // A macro's body may hold .if lines of its own, its arguments already in them: they are read here, as the
        // body is laid out.
        std::vector<std::string> body;
        std::vector<int> bodyOrigin;
        if (!expand(macros, in[i], at, 0, body, bodyOrigin, error)) return false;
        for (size_t k = 0; k < body.size(); k++) {
            bool keep = true;
            if (cond.line(split(body[k]), bodyOrigin[k], keep, error)) { if (!error.empty()) return false; continue; }
            if (!error.empty()) return false;
            if (keep) { out.push_back(body[k]); origin.push_back(bodyOrigin[k]); }
        }
    }
    return true;
}

}   // namespace ti_macros

// `dir` is the directory of the file the lines came from, for .copy and .include.
inline bool expandMacros(const std::vector<std::string> &in, std::vector<std::string> &out, std::vector<int> &origin, std::string &error,
                         const std::string &dir = std::string()) {
    std::map<std::string, ti_macros::Macro> macros;
    ti_macros::Conditions cond;
    out.clear(); origin.clear();
    return ti_macros::process(in, 0, dir, 0, macros, out, origin, error, cond) && cond.finish(error);
}
