#pragma once

// common\SymbolScan.h - the symbols of C and C++ sources, for the three outlooks' editors: what a name is (a local, a
// global, a function ...) to colour it, and where it is declared or defined, for Go to Definition.
//
// **Why a scanner of GRIDE's own** (the user, 2026-12-11: "the variables (local/global), functions/methods,
// differently colored as well as ... 'Goto definition' ... in all GRIDE Outlooks", and "The cppparse compiler is
// rich in this context ... however if the feature is simple and be easily added then you may exempt the cppparse
// option"). cppparse (Examples\projects\cppparse) reads a whole project into a model of its functions, locals and
// classes, but it is an example program, not a library or a tool Setup installs; it reads C as C++98; and it is run
// over a project, where an editor asks again at every keystroke. This reads one file's text in one pass - tokens,
// braces and statements - and keeps what it declares: enough to tell a local from a global from a function, and to
// find each one's line, not a compiler's understanding of the program. It does not expand macros or follow #if, and
// a statement such as `a * b;` reads as a declaration of b: an editor's colour, not a diagnosis.
//
// Native C++ and header only, plain ASCII: White's core, and Black's, Grey's and White's C++/CLI (common\Symbols.h)
// include it; tests\symbols\ tests it on its own.

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace gride { namespace symbols {

enum Kind {
    KindFunction,     // a function or a method, defined (with its body) or declared (a prototype)
    KindVariable,     // an object at file or namespace scope: a global
    KindLocal,        // an object declared in a function's body
    KindParameter,    // a function's parameter
    KindField,        // a member of a struct, class or union
    KindType,         // a struct, class, union or enum's tag, or a typedef's name
    KindEnumerator,   // an enumeration's constant
    KindMacro         // a #define
};

struct Symbol {
    std::string name;
    Kind kind;
    int line;           // 1-based
    int column;         // 0-based, in the line
    bool definition;    // a function with its body, an object that is not extern, a tag with its members
    std::string owner;  // the class a method or field belongs to, where it is written (A::f, or in A's body)
    bool fileStatic;    // `static` at file scope: the name is its own file's, not the project's
    bool inNamespace;   // written inside `namespace N { }` or `namespace { }` (not `extern "C" { }`): N::name, not the global one
    int scopeFrom;      // a local or parameter: the lines it can be named on; 0 for everything else
    int scopeTo;
    std::string raw;    // an assembly label as written (`_main`), where `name` is its C name; "" in C and C++
    Symbol() : kind(KindVariable), line(0), column(0), definition(false), fileStatic(false), inNamespace(false), scopeFrom(0), scopeTo(0) {}
};

// ------------------------------------------------------------------------------------------------ the tokens
namespace detail {

enum TokKind { TokIdent, TokNumber, TokString, TokPunct, TokBraces };   // TokBraces: a class body already read

struct Token {
    TokKind kind;
    std::string text;
    int line;
    int column;
};

inline bool identStart(char c) { return std::isalpha(static_cast<unsigned char>(c)) || c == '_' || c == '$'; }
inline bool identChar(char c)  { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$'; }

// The file's tokens, its comments and strings' contents left out, and its macros' names; a directive's line is not
// read further (a #define's body is the macro's, not the file's).
//
// **#if and #else** (the review of 2026-12-11): of a conditional's branches only the first is read - both opened a
// brace in `#ifdef W / void f(int a, int b) { / #else / void f(int a) { / #endif`, and the rest of the file was read
// as f's body - and `#if 0` reads its #else instead. A quote left open ends at its line (`don't` in prose under
// #if 0, a C++14 `1'000` was a quote, and every later line was counted one short), and a string or comment in a
// directive is skipped as one (`#define GLOB "src/*.c"` opened a comment).
//
// `named` (Find All References, 2026-12-16): where given, the names a directive's line uses - a macro's body, an
// #if's and #ifdef's condition, an #undef - for the uses of a name, as the code's own tokens are; not a #define's own
// name (a symbol), its parameters, nor what an #include, #pragma, #error or #line says.
inline void tokenize(const std::string &s, std::vector<Token> &out, std::vector<Symbol> &macros,
                     std::vector<Token> *named = 0) {
    int line = 1;
    std::size_t lineStart = 0, i = 0;
    const std::size_t n = s.size();
    bool lineHasCode = false;
    // the conditionals open here: each level's branch being read or skipped, and whether one has been taken
    struct Level { bool skipping; bool taken; };
    std::vector<Level> levels;
    std::size_t skippingLevels = 0;           // how many open levels skip: no token is kept while any does
    while (i < n) {
        char c = s[i];
        if (c == '\n') { ++line; lineStart = ++i; lineHasCode = false; continue; }
        if (c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v') { ++i; continue; }
        if (c == '\\' && i + 1 < n && (s[i + 1] == '\n' || s[i + 1] == '\r')) { ++i; continue; }   // a line continued
        if (c == '/' && i + 1 < n && s[i + 1] == '/') { while (i < n && s[i] != '\n') ++i; continue; }
        if (c == '/' && i + 1 < n && s[i + 1] == '*') {
            i += 2;
            while (i < n && !(s[i] == '*' && i + 1 < n && s[i + 1] == '/')) { if (s[i] == '\n') { ++line; lineStart = i + 1; } ++i; }
            i = i + 2 <= n ? i + 2 : n;
            continue;
        }
        if (c == '#' && !lineHasCode) {
            // a directive: #define NAME is kept; #if, #else and #endif choose what is read; the rest of the line, and
            // its continuations, are not code here
            std::size_t j = i + 1;
            while (j < n && (s[j] == ' ' || s[j] == '\t')) ++j;
            std::size_t w = j;
            while (j < n && identChar(s[j])) ++j;
            const std::string word = s.substr(w, j - w);
            // the names of this line are uses where its branch is read: an #if's and #elif's condition where the
            // conditional itself is read, a #define's body and an #undef where the line is
            bool live = false;
            if (named != 0) {
                if (word == "if" || word == "ifdef" || word == "ifndef" || word == "define" || word == "undef") live = skippingLevels == 0;
                else if (word == "elif") live = skippingLevels == (!levels.empty() && levels.back().skipping ? 1u : 0u);
            }
            std::vector<std::string> parameters;     // a function-like macro's: its own, not uses
            if (word == "if" || word == "ifdef" || word == "ifndef") {
                Level lv;
                if (skippingLevels > 0) { lv.skipping = true; lv.taken = true; }        // inside a skipped branch
                else {
                    std::size_t k = j;
                    while (k < n && (s[k] == ' ' || s[k] == '\t')) ++k;
                    const bool zero = word == "if" && k < n && s[k] == '0' && (k + 1 >= n || !identChar(s[k + 1]));
                    lv.skipping = zero;
                    lv.taken = !zero;
                }
                if (lv.skipping) ++skippingLevels;
                levels.push_back(lv);
            } else if ((word == "else" || word == "elif") && !levels.empty()) {
                Level &lv = levels.back();
                const bool parentSkips = skippingLevels > (lv.skipping ? 1u : 0u);
                if (!parentSkips) {
                    const bool skipNow = lv.taken;
                    if (skipNow != lv.skipping) { if (skipNow) ++skippingLevels; else --skippingLevels; }
                    lv.skipping = skipNow;
                    lv.taken = true;
                }
            } else if (word == "endif" && !levels.empty()) {
                if (levels.back().skipping) --skippingLevels;
                levels.pop_back();
            } else if (word == "define" && skippingLevels == 0) {
                while (j < n && (s[j] == ' ' || s[j] == '\t')) ++j;
                std::size_t m = j;
                while (j < n && identChar(s[j])) ++j;
                if (j > m && identStart(s[m])) {
                    Symbol sym;
                    sym.name = s.substr(m, j - m);
                    sym.kind = KindMacro;
                    sym.line = line;
                    sym.column = static_cast<int>(m - lineStart);
                    sym.definition = true;
                    macros.push_back(sym);
                    if (live && j < n && s[j] == '(') {
                        for (std::size_t k = j + 1; k < n && s[k] != ')' && s[k] != '\n'; ) {
                            if (identStart(s[k])) {
                                std::size_t e = k;
                                while (e < n && identChar(s[e])) ++e;
                                parameters.push_back(s.substr(k, e - k));
                                k = e;
                            } else ++k;
                        }
                    }
                }
            }
            while (j < n && s[j] != '\n') {
                if (s[j] == '\\' && j + 1 < n && (s[j + 1] == '\n' || (s[j + 1] == '\r' && j + 2 < n && s[j + 2] == '\n'))) {
                    j += s[j + 1] == '\r' ? 3 : 2;
                    ++line;
                    lineStart = j;
                    continue;
                }
                if (s[j] == '"' || s[j] == '\'') {                  // a string of the directive: its '/*' is text
                    const char q = s[j++];
                    while (j < n && s[j] != q && s[j] != '\n') { if (s[j] == '\\' && j + 1 < n && s[j + 1] != '\n') ++j; ++j; }
                    if (j < n && s[j] == q) ++j;
                    continue;
                }
                if (s[j] == '/' && j + 1 < n && s[j + 1] == '/') { while (j < n && s[j] != '\n') ++j; continue; }
                if (s[j] == '/' && j + 1 < n && s[j + 1] == '*') {     // a comment may run past the directive's line
                    j += 2;
                    while (j < n && !(s[j] == '*' && j + 1 < n && s[j + 1] == '/')) { if (s[j] == '\n') { ++line; lineStart = j + 1; } ++j; }
                    j = j + 2 <= n ? j + 2 : n;
                    continue;
                }
                if (live && identStart(s[j]) && (j == 0 || !identChar(s[j - 1]))) {    // a name, not a number's suffix
                    std::size_t e = j;
                    while (e < n && identChar(s[e])) ++e;
                    const std::string name = s.substr(j, e - j);
                    if (name != "defined" && std::find(parameters.begin(), parameters.end(), name) == parameters.end()) {
                        Token t;
                        t.kind = TokIdent;
                        t.text = name;
                        t.line = line;
                        t.column = static_cast<int>(j - lineStart);
                        named->push_back(t);
                    }
                    j = e;
                    continue;
                }
                ++j;
            }
            i = j;
            continue;
        }
        lineHasCode = true;
        Token t;
        t.line = line;
        t.column = static_cast<int>(i - lineStart);
        if (identStart(c)) {
            std::size_t j = i;
            while (j < n && identChar(s[j])) ++j;
            // a prefixed string or character: L"..", u8"..", R"(..)" is not met here, its contents are left as code
            if (j < n && (s[j] == '"' || s[j] == '\'') && (j - i <= 2) &&
                (s.compare(i, j - i, "L") == 0 || s.compare(i, j - i, "u") == 0 || s.compare(i, j - i, "U") == 0 || s.compare(i, j - i, "u8") == 0)) {
                i = j;
                continue;
            }
            t.kind = TokIdent;
            t.text = s.substr(i, j - i);
            i = j;
        } else if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(s[i + 1])))) {
            std::size_t j = i + 1;
            while (j < n && (identChar(s[j]) || s[j] == '.' || ((s[j] == '+' || s[j] == '-') && (s[j - 1] == 'e' || s[j - 1] == 'E')) ||
                             (s[j] == '\'' && j + 1 < n && std::isxdigit(static_cast<unsigned char>(s[j + 1])))))   // 1'000 (C++14)
                ++j;
            t.kind = TokNumber;
            t.text = s.substr(i, j - i);
            i = j;
        } else if (c == '"' || c == '\'') {
            // to its closing quote, or the end of its line where it is left open: the newline is the next token's
            std::size_t j = i + 1;
            while (j < n && s[j] != c && s[j] != '\n') {
                if (s[j] == '\\' && j + 1 < n) {
                    if (s[j + 1] == '\n') { ++line; lineStart = j + 2; }                       // a string continued
                    else if (s[j + 1] == '\r' && j + 2 < n && s[j + 2] == '\n') { ++line; lineStart = j + 3; ++j; }
                    ++j;
                }
                ++j;
            }
            t.kind = TokString;
            const bool closed = j < n && s[j] == c;
            if (!closed && c == '\'') {
                // a character left open, `'x;` as it is typed: the quote alone - a character is a letter or two, and
                // the rest of its line is code (its ';' ends the statement)
                t.text = "'";
                ++i;
            } else {
                t.text = s.substr(i, (closed ? j + 1 : j) - i);
                i = closed ? j + 1 : j;
            }
        } else {
            t.kind = TokPunct;
            static const char *const two[] = { "::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
                                               "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=" };
            t.text = std::string(1, c);
            if (i + 1 < n)
                for (std::size_t k = 0; k < sizeof two / sizeof *two; ++k)
                    if (c == two[k][0] && s[i + 1] == two[k][1]) { t.text = two[k]; break; }
            if (t.text == "." && i + 2 < n && s[i + 1] == '.' && s[i + 2] == '.') t.text = "...";
            i += t.text.size();
        }
        if (skippingLevels == 0) out.push_back(t);
    }
}

inline bool among(const std::string &w, const char *const *list) {
    for (; *list; ++list) if (w == *list) return true;
    return false;
}
inline bool builtinType(const std::string &w) {
    static const char *const k[] = { "void", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
        "bool", "_Bool", "wchar_t", "char16_t", "char32_t", "__int8", "__int16", "__int32", "__int64", 0 };
    return among(w, k);
}
inline bool specifier(const std::string &w) {
    static const char *const k[] = { "static", "extern", "const", "volatile", "register", "auto", "inline", "typedef",
        "mutable", "constexpr", "virtual", "explicit", "thread_local", "__inline", "__forceinline", "far", "near",
        "interrupt", "cregister", "restrict", "__restrict", "__far", "__near", "_Thread_local", "static_assert", 0 };
    return among(w, k);
}
inline bool classKey(const std::string &w) { return w == "struct" || w == "class" || w == "union" || w == "enum"; }
// a word no declaration starts with, nor names
inline bool statementWord(const std::string &w) {
    static const char *const k[] = { "return", "if", "else", "for", "while", "do", "switch", "case", "default", "break",
        "continue", "goto", "try", "catch", "throw", "new", "delete", "sizeof", "using", "namespace", "template",
        "typename", "operator", "this", "public", "private", "protected", "asm", "__asm", "__asm__", "friend",
        "true", "false", "nullptr", "NULL", "alignof", "decltype", "typeid", "static_cast", "dynamic_cast",
        "reinterpret_cast", "const_cast", 0 };
    return among(w, k);
}
inline bool keyword(const std::string &w) { return builtinType(w) || specifier(w) || classKey(w) || statementWord(w); }

// ------------------------------------------------------------------------------------------------ the scanner
class Scanner {
public:
    explicit Scanner(std::vector<Symbol> &out) : out_(out) {}

    void run(const std::vector<Token> &toks) {
        Scope file;
        file.kind = ScopeFile;
        scopes_.push_back(file);
        for (std::size_t i = 0; i < toks.size(); ++i) {
            const Token &t = toks[i];
            Scope &top = scopes_.back();
            // **An initialiser's braces keep nothing** (the review of 2026-12-11): a table of rows, { {0,2,3}, ... },
            // copied the statement at each row and took 1.8 s for 8,000 rows; its contents declare nothing
            if (top.kind == ScopeInit) {
                if (t.kind == TokPunct && t.text == "{") open(t);
                else if (t.kind == TokPunct && t.text == "}") close(t);
                continue;
            }
            if (t.kind == TokPunct && t.text == "(") ++top.parens;
            else if (t.kind == TokPunct && t.text == ")") { if (top.parens > 0) --top.parens; }
            if (t.kind == TokPunct && t.text == "{") { open(t); continue; }
            if (t.kind == TokPunct && t.text == "}") { close(t); continue; }
            if (top.kind == ScopeEnum && top.parens == 0 && t.kind == TokPunct && t.text == ",") { enumerator(); continue; }
            if (top.parens == 0 && t.kind == TokPunct && t.text == ";") {
                if (oldStyleParameters(top)) { top.st.push_back(t); continue; }
                statement(t);
                top.st.clear();
                continue;
            }
            top.st.push_back(t);
        }
        while (scopes_.size() > 1) {           // an unclosed brace at the end: what it opened runs to the last line
            Token end;
            end.kind = TokPunct;
            end.text = "}";
            end.line = toks.empty() ? 1 : toks.back().line;
            end.column = 0;
            close(end);
        }
    }

private:
    enum ScopeKind { ScopeFile, ScopeNamespace, ScopeClass, ScopeEnum, ScopeFunction, ScopeBlock, ScopeInit };
    struct Scope {
        ScopeKind kind;
        std::vector<Token> st;            // the statement read so far at this level
        std::vector<Token> saved;         // a class or initialiser's statement, taken up again after its '}'
        int parens;
        bool named;                       // a namespace scope: a real `namespace`, not `extern "C" { }`
        std::string owner;                // a class scope's name
        std::vector<std::size_t> locals;  // the symbols whose scope ends with this one's '}'
        Scope() : kind(ScopeFile), parens(0), named(false) {}
    };
    std::vector<Symbol> &out_;
    std::vector<Scope> scopes_;

    // **A K&R definition's parameter declarations**, `int f(a, b) int a; char *b; {`: their ';' does not end the
    // statement at file scope - the definition goes on to its '{'.
    bool oldStyleParameters(const Scope &top) {
        if ((top.kind != ScopeFile && top.kind != ScopeNamespace) || top.st.empty()) return false;
        const std::size_t at = lead(top.st);
        std::size_t nameAt = 0, paren = 0;
        std::string owner, name;
        if (!functionName(top.st, at, nameAt, paren, owner, name)) return false;
        int close = matching(top.st, paren);
        if (close < 0 || static_cast<std::size_t>(close) + 1 >= top.st.size()) return false;
        const Token &next = top.st[static_cast<std::size_t>(close) + 1];
        if (next.kind != TokIdent || !(builtinType(next.text) || classKey(next.text) || next.text == "register" ||
                                       next.text == "const" || next.text == "unsigned" || next.text == "signed")) return false;
        // and its list is names alone
        for (std::size_t i = paren + 1; i < static_cast<std::size_t>(close); ++i)
            if (!(top.st[i].text == "," || (top.st[i].kind == TokIdent && !keyword(top.st[i].text)))) return false;
        return true;
    }

    bool inCode() const {                  // a function's body, or a block of one
        for (std::size_t k = scopes_.size(); k-- > 0; ) {
            if (scopes_[k].kind == ScopeFunction) return true;
            if (scopes_[k].kind == ScopeClass || scopes_[k].kind == ScopeNamespace || scopes_[k].kind == ScopeFile) return false;
        }
        return false;
    }
    std::string currentClass() const {
        for (std::size_t k = scopes_.size(); k-- > 0; ) if (scopes_[k].kind == ScopeClass) return scopes_[k].owner;
        return std::string();
    }
    std::size_t add(const Token &at, const std::string &name, Kind kind, bool definition, const std::string &owner = std::string(),
                    bool fileStatic = false) {
        Symbol s;
        s.name = name;
        s.kind = kind;
        s.line = at.line;
        s.column = at.column;
        s.definition = definition;
        s.owner = owner;
        s.fileStatic = fileStatic;
        for (std::size_t k = 0; k < scopes_.size() && !s.inNamespace; ++k) s.inNamespace = scopes_[k].kind == ScopeNamespace && scopes_[k].named;
        out_.push_back(s);
        return out_.size() - 1;
    }
    // a local or parameter: named from its line to the end of the scope that holds it
    void addLocal(const Token &at, Kind kind, std::size_t scope) {
        std::size_t k = add(at, at.text, kind, true);
        out_[k].scopeFrom = at.line;
        scopes_[scope].locals.push_back(k);
    }

    static int topLevel(const std::vector<Token> &st, const char *what, std::size_t from = 0) {
        int depth = 0;
        for (std::size_t i = from; i < st.size(); ++i) {
            const std::string &w = st[i].text;
            if (st[i].kind != TokPunct) continue;
            if (depth == 0 && w == what) return static_cast<int>(i);
            if (w == "(" || w == "[") ++depth;
            else if ((w == ")" || w == "]") && depth > 0) --depth;
        }
        return -1;
    }
    static int matching(const std::vector<Token> &st, std::size_t open) {
        int depth = 0;
        for (std::size_t i = open; i < st.size(); ++i) {
            if (st[i].kind != TokPunct) continue;
            if (st[i].text == "(") ++depth;
            else if (st[i].text == ")" && --depth == 0) return static_cast<int>(i);
        }
        return -1;
    }
    static bool hasWord(const std::vector<Token> &st, const char *w, std::size_t upTo, std::size_t from = 0) {
        for (std::size_t i = from; i < st.size() && i < upTo; ++i) if (st[i].kind == TokIdent && st[i].text == w) return true;
        return false;
    }
    // the class key of a class's definition - after what leads the statement (`template <class T>` is not one)
    static int classKeyAt(const std::vector<Token> &st, std::size_t from) {
        int paren = topLevel(st, "(", from);
        for (std::size_t i = from; i < st.size(); ++i) {
            if (paren >= 0 && static_cast<int>(i) > paren) break;
            if (st[i].kind == TokIdent && classKey(st[i].text)) return static_cast<int>(i);
        }
        return -1;
    }
    // what leads a statement and is not part of it: a label, an access specifier, template<...>, extern "C"
    static std::size_t lead(const std::vector<Token> &st) {
        std::size_t i = 0;
        for (;;) {
            if (i + 1 < st.size() && st[i].kind == TokIdent && st[i + 1].text == ":" &&
                (st[i].text == "public" || st[i].text == "private" || st[i].text == "protected" || st[i].text == "default" ||
                 !keyword(st[i].text))) { i += 2; continue; }
            if (i < st.size() && st[i].text == "case") {
                std::size_t j = i;
                while (j < st.size() && st[j].text != ":") ++j;
                if (j < st.size()) { i = j + 1; continue; }
            }
            if (i < st.size() && st[i].text == "template" && i + 1 < st.size() && st[i + 1].text == "<") {
                int depth = 0;
                std::size_t j = i + 1;
                for (; j < st.size(); ++j) {
                    if (st[j].text == "<") ++depth;
                    else if (st[j].text == ">" && --depth == 0) break;
                    else if (st[j].text == ">>") { depth -= 2; if (depth <= 0) break; }
                }
                if (j < st.size()) { i = j + 1; continue; }
            }
            if (i + 1 < st.size() && st[i].text == "extern" && st[i + 1].kind == TokString) { i += 2; continue; }
            // __declspec(dllexport), __attribute__((...)), alignas(8): not a type and not a name
            if (i + 1 < st.size() && st[i].kind == TokIdent && (st[i].text == "__declspec" || st[i].text == "__attribute__" ||
                                                                st[i].text == "alignas") && st[i + 1].text == "(") {
                int close = matching(st, i + 1);
                if (close > 0) { i = static_cast<std::size_t>(close) + 1; continue; }
            }
            return i;
        }
    }

    // **Declarators** after a type: `int a, *b = 0, c[4], (*f)(int);` gives a, b, c and f. `from` is the type's
    // first token; nothing is given where what follows the specifiers is not a type and a name.
    void declarators(const std::vector<Token> &st, std::size_t from, std::vector<const Token *> &names, bool /*code*/) {
        std::size_t i = from;
        bool spec = false, core = false, realType = false;
        while (i < st.size() && st[i].kind == TokIdent && specifier(st[i].text)) { ++i; spec = true; }
        // the type: builtin words, a class key and its name, or a (qualified, templated) name
        if (i < st.size() && st[i].kind == TokIdent && builtinType(st[i].text)) {
            while (i < st.size() && st[i].kind == TokIdent && (builtinType(st[i].text) || specifier(st[i].text))) ++i;
            core = realType = true;
        } else if (i + 1 < st.size() && st[i].kind == TokIdent && classKey(st[i].text) &&
                   (st[i + 1].kind == TokIdent || st[i + 1].kind == TokBraces)) {
            i += st[i + 1].kind == TokBraces ? 2 : 2 + (i + 2 < st.size() && st[i + 2].kind == TokBraces ? 1 : 0);
            core = realType = true;
        } else if (i < st.size() && st[i].kind == TokBraces) {
            ++i;                                // struct S { ... } s;  - the class already read
            core = realType = true;
        } else if (spec && i < st.size() && (st[i].text == "*" || st[i].text == "&" || st[i].text == "&&")) {
            core = realType = true;             // auto &x, auto *p: the type is the specifier's
        } else if (i < st.size() && ((st[i].kind == TokIdent && !keyword(st[i].text)) || st[i].text == "::")) {
            // a name of a type - or the declarator itself after `static x` (C's implicit int) or `auto x`
            std::size_t j = i;
            if (st[j].text == "::") ++j;
            while (j < st.size() && st[j].kind == TokIdent && !keyword(st[j].text)) {
                ++j;
                if (j < st.size() && st[j].text == "<") {           // template arguments
                    int depth = 0;
                    for (; j < st.size(); ++j) {
                        if (st[j].text == "<") ++depth;
                        else if (st[j].text == ">" && --depth == 0) { ++j; break; }
                        else if (st[j].text == ">>") { depth -= 2; if (depth <= 0) { ++j; break; } }
                        else if (st[j].text == ";" || st[j].text == "{") return;
                    }
                }
                if (j < st.size() && st[j].text == "::") { ++j; continue; }
                break;
            }
            const bool lastIsName = j < st.size() && (st[j].text == "=" || st[j].text == ";" || st[j].text == "," ||
                                                      st[j].text == "[" || st[j].text == ":" || st[j].text == "{}");
            if (spec && lastIsName && j == i + 1) { names.push_back(&st[i]); i = j; core = false; goto rest; }
            i = j;
            core = true;
            realType = spec;
        }
        if (!core) return;
        while (i < st.size() && st[i].kind == TokIdent && specifier(st[i].text)) ++i;
        for (;;) {
            // one declarator: pointers and references, then a name, or (*name)
            while (i < st.size() && (st[i].text == "*" || st[i].text == "&" || st[i].text == "&&" ||
                                     (st[i].kind == TokIdent && specifier(st[i].text)))) ++i;
            if (i + 2 < st.size() && st[i].text == "(" && (st[i + 1].text == "*" || st[i + 1].text == "&")) {
                std::size_t j = i + 1;
                while (j < st.size() && (st[j].text == "*" || st[j].text == "&" || (st[j].kind == TokIdent && specifier(st[j].text)))) ++j;
                if (!(j < st.size() && st[j].kind == TokIdent && !keyword(st[j].text))) return;
                // **(*name)** is a declarator only after a real type, or where a list or a size follows it:
                // `use(&cfg);` and `free(*pp);` are calls (the review of 2026-12-11), `T (*fp)(int);` is not
                const bool shaped = j + 2 < st.size() && st[j + 1].text == ")" && (st[j + 2].text == "(" || st[j + 2].text == "[");
                if (!realType && !shaped) return;
                names.push_back(&st[j]);
                i = j + 1;
            } else if (i < st.size() && st[i].kind == TokIdent && !keyword(st[i].text)) {
                // a local's name is followed by what ends a declarator; a function's call is not a declaration
                std::size_t j = i + 1;
                const std::string next = j < st.size() ? st[j].text : std::string(";");
                if (!(j >= st.size() || next == "=" || next == "," || next == "[" || next == ":" || next == ")" ||
                      next == "(" || next == "{" || next == "{}")) return;
                names.push_back(&st[i]);
                ++i;
            } else {
                return;
            }
        rest:
            // what follows the name, to the next top-level comma
            int depth = 0;
            while (i < st.size()) {
                const std::string &w = st[i].text;
                if (st[i].kind == TokPunct) {
                    if (w == "(" || w == "[" || w == "{") ++depth;
                    else if ((w == ")" || w == "]" || w == "}") && depth > 0) --depth;
                    else if (w == "," && depth == 0) break;
                }
                ++i;
            }
            if (i >= st.size()) return;
            ++i;                                 // the comma
        }
    }

    // **A function's name and its parameter list**: the identifier before the first top-level '(' of a declaration
    // that is not __declspec(...)'s or __attribute__((...))'s; `operator==`, `operator()`, `operator bool` and a
    // destructor's `~A` by those names; `A::` before it its owner.
    bool functionName(const std::vector<Token> &st, std::size_t from, std::size_t &nameAt, std::size_t &open,
                      std::string &owner, std::string &name) {
        int p = topLevel(st, "(", from);
        while (p > static_cast<int>(from) && st[p - 1].kind == TokIdent &&
               (st[p - 1].text.compare(0, 2, "__") == 0 || st[p - 1].text == "alignas")) {
            int close = matching(st, static_cast<std::size_t>(p));
            if (close < 0) return false;
            p = topLevel(st, "(", static_cast<std::size_t>(close) + 1);
        }
        if (p <= static_cast<int>(from)) return false;
        std::size_t k = static_cast<std::size_t>(p) - 1;
        // an operator: the word `operator` and what follows it to the list
        for (std::size_t m = k + 1; m-- > from; ) {
            if (st[m].kind == TokIdent && st[m].text == "operator") {
                std::size_t q = static_cast<std::size_t>(p);
                if (m + 1 == q && q + 2 < st.size() && st[q + 1].text == ")" && st[q + 2].text == "(") q += 2;   // operator()
                name = "operator";
                for (std::size_t r = m + 1; r < q; ++r) name += (st[r].kind == TokIdent ? " " : "") + st[r].text;
                if (q == static_cast<std::size_t>(p) && m + 1 == q) return false;
                nameAt = m;
                open = q;
                if (m >= 2 && st[m - 1].text == "::" && st[m - 2].kind == TokIdent) owner = st[m - 2].text;
                return true;
            }
            if (k - m > 4) break;
        }
        if (st[k].kind != TokIdent || keyword(st[k].text)) return false;
        name = st[k].text;
        if (k >= 1 && st[k - 1].text == "~") {                          // a destructor
            name = "~" + name;
            if (k >= 3 && st[k - 2].text == "::" && st[k - 3].kind == TokIdent) owner = st[k - 3].text;
        } else if (k >= 2 && st[k - 1].text == "::" && st[k - 2].kind == TokIdent) {
            owner = st[k - 2].text;
        }
        // a pointer declarator, `int (*f)(int);`, is an object, not a function
        if (p + 1 < static_cast<int>(st.size()) && (st[p + 1].text == "*" || st[p + 1].text == "&") && k == from) return false;
        nameAt = k;
        open = static_cast<std::size_t>(p);
        return true;
    }

    void parameters(const std::vector<Token> &st, std::size_t open, std::size_t scope) {
        int close = matching(st, open);
        if (close < 0) return;
        std::vector<Token> list(st.begin() + open + 1, st.begin() + close);
        std::size_t from = 0;
        for (std::size_t i = 0; i <= list.size(); ++i) {
            bool end = i == list.size();
            if (!end) {
                if (list[i].text == "(" || list[i].text == "[" || list[i].text == "<") {
                    // skip a nested list: a function pointer parameter's own parameters, an array's size, a template
                    const char *closeWith = list[i].text == "(" ? ")" : list[i].text == "[" ? "]" : ">";
                    int depth = 0;
                    std::size_t j = i;
                    for (; j < list.size(); ++j) {
                        if (list[j].text == list[i].text) ++depth;
                        else if (list[j].text == closeWith && --depth == 0) break;
                    }
                    // (*name) of a function pointer parameter: its name is inside
                    if (list[i].text == "(" && i + 1 < list.size() && list[i + 1].text == "*") {
                        for (std::size_t m = i + 1; m < j && m < list.size(); ++m)
                            if (list[m].kind == TokIdent && !keyword(list[m].text)) { addLocal(list[m], KindParameter, scope); break; }
                        from = list.size() + 1;            // named already
                    }
                    i = j;
                    continue;
                }
                if (list[i].text != ",") continue;
            }
            if (from <= list.size()) {
                // the parameter's name: the last identifier before '=' or the end that is not a type's word, its
                // array sizes stepped over - `char *argv[]`, `int m[3][4]` (the review of 2026-12-11)
                std::size_t stop = i;
                for (std::size_t m = from; m < i; ++m) if (list[m].text == "=") { stop = m; break; }
                while (stop > from && list[stop - 1].text == "]") {
                    std::size_t m = stop - 1;
                    while (m > from && list[m].text != "[") --m;
                    if (list[m].text != "[") break;
                    stop = m;
                }
                std::size_t count = 0;
                for (std::size_t m = from; m < stop; ++m) if (list[m].kind == TokIdent && !specifier(list[m].text)) ++count;
                if (stop > from) {
                    const Token &last = list[stop - 1];
                    // `int x`, `char *s`, and a K&R list's bare `a` (a name alone, where no type is a builtin word)
                    bool bare = count == 1 && stop - from == 1 && !builtinType(last.text);
                    if (last.kind == TokIdent && !keyword(last.text) && (count >= 2 || bare)) addLocal(last, KindParameter, scope);
                }
            }
            from = i + 1;
        }
    }

    // ---- at '{'
    void open(const Token &) {
        Scope &top = scopes_.back();
        Scope next;
        next.kind = ScopeBlock;
        if (top.kind == ScopeInit) {               // an initialiser's inner braces: nothing to keep
            next.kind = ScopeInit;
            scopes_.push_back(next);
            return;
        }
        if (top.parens > 0 || top.kind == ScopeEnum) {
            next.kind = ScopeInit;                // a lambda's or an initialiser's braces inside a statement
            next.saved.swap(top.st);
            scopes_.push_back(next);
            return;
        }
        std::vector<Token> st;
        st.swap(top.st);                          // the statement is this '{''s now; the level starts afresh
        const std::size_t at = lead(st);
        const bool code = inCode();
        const int eq = topLevel(st, "=", at);
        const int key = classKeyAt(st, at);
        const bool hasParen = topLevel(st, "(", at) >= 0;
        if (!code && at < st.size() && st[at].text == "namespace") {
            next.kind = ScopeNamespace;
            next.named = true;
            scopes_.push_back(next);
            return;
        }
        if (!code && at == st.size() && !st.empty() && st.back().kind == TokString) {   // extern "C" {
            next.kind = ScopeNamespace;
            scopes_.push_back(next);
            return;
        }
        if (eq >= 0) {                           // int a[] = { ... }; - the statement goes on after its '}'
            next.kind = ScopeInit;
            next.saved.swap(st);
            scopes_.push_back(next);
            return;
        }
        if (key >= 0 && !hasParen) {             // struct S { ... } s;  enum E { ... };
            pushClass(st, static_cast<std::size_t>(key), next);
            return;
        }
        // a brace initialiser, `int x{5};`, `std::vector<int> v{1, 2};`, a constructor's `b_{1}`: a name before it
        if (!st.empty() && st.back().kind == TokIdent && !keyword(st.back().text) && st.back().text != "override" &&
            st.back().text != "final" && st.back().text != "noexcept" && !(code && at < st.size() && statementWord(st[at].text))) {
            next.kind = ScopeInit;
            next.saved.swap(st);
            scopes_.push_back(next);
            return;
        }
        if (code) {
            // a block of a function: for (int i = 0; ...) { declares i in it, catch (E &e) { declares e
            std::size_t self = scopes_.size();
            scopes_.push_back(next);
            if (at + 1 < st.size() && (st[at].text == "for" || st[at].text == "catch") && st[at + 1].text == "(") forLocals(st, at, self);
            return;
        }
        std::size_t nameAt = 0, paren = 0;
        std::string owner, name;
        // a function - `struct node *find(struct node *head) {` too: a class key before a list is its return type
        if (functionName(st, at, nameAt, paren, owner, name)) {
            const std::string cls = currentClass();
            if (owner.empty()) owner = cls;
            add(st[nameAt], name, KindFunction, true, owner, cls.empty() && hasWord(st, "static", nameAt, at));
            next.kind = ScopeFunction;
            std::size_t self = scopes_.size();
            scopes_.push_back(next);
            parameters(st, paren, self);
            // K&R, `int f(a, b) int a; char *b; {`: the list named them; the declarations after it give their types
            return;
        }
        if (key >= 0) { pushClass(st, static_cast<std::size_t>(key), next); return; }
        // **A body not understood** - `int (*getcb(int which))(int) {`, a macro's - is read as a function's, so what
        // it declares stays local to it, not the project's globals (the review of 2026-12-11)
        next.kind = ScopeFunction;
        scopes_.push_back(next);
    }

    void pushClass(std::vector<Token> &st, std::size_t key, Scope &next) {
        next.kind = st[key].text == "enum" ? ScopeEnum : ScopeClass;
        std::size_t name = key + 1;
        if (name < st.size() && st[name].kind == TokIdent && (st[name].text == "class" || st[name].text == "struct")) ++name; // enum class
        if (name < st.size() && st[name].kind == TokIdent && !keyword(st[name].text)) {
            add(st[name], st[name].text, KindType, true);
            next.owner = st[name].text;
        }
        next.saved.swap(st);
        scopes_.push_back(next);
    }

    // the names a for's first part or a catch's parameter declares: `for (int i = 0; ...)`, `for (auto &x : v)`
    void forLocals(const std::vector<Token> &st, std::size_t at, std::size_t scope) {
        int close = matching(st, at + 1);
        std::vector<Token> init(st.begin() + at + 2, st.begin() + (close > 0 ? close : static_cast<int>(st.size())));
        int semi = topLevel(init, ";");
        if (semi >= 0) init.resize(static_cast<std::size_t>(semi));
        else {
            int colon = topLevel(init, ":");                // a range-for: what is declared before its ':'
            if (colon >= 0) init.resize(static_cast<std::size_t>(colon));
        }
        std::vector<const Token *> names;
        declarators(init, 0, names, true);
        for (std::size_t k = 0; k < names.size(); ++k) addLocal(*names[k], KindLocal, scope);
    }

    // ---- at '}'
    void close(const Token &t) {
        if (scopes_.size() < 2) return;            // a stray '}'
        if (scopes_.back().kind == ScopeEnum && !scopes_.back().st.empty()) enumerator();
        Scope done;
        std::swap(done, scopes_.back());
        scopes_.pop_back();
        for (std::size_t k = 0; k < done.locals.size(); ++k) out_[done.locals[k]].scopeTo = t.line;
        Scope &top = scopes_.back();
        if (done.kind == ScopeInit && top.kind == ScopeInit) return;    // an inner initialiser's: nothing to give back
        if (done.kind == ScopeClass || done.kind == ScopeEnum || done.kind == ScopeInit) {
            top.st.swap(done.saved);                // the statement goes on: `} s;`, `};`
            Token braces = t;
            braces.kind = done.kind == ScopeInit ? TokPunct : TokBraces;
            braces.text = "{}";
            top.st.push_back(braces);
        } else {
            top.st.clear();
        }
    }

    void enumerator() {
        Scope &top = scopes_.back();
        if (!top.st.empty() && top.st[0].kind == TokIdent) add(top.st[0], top.st[0].text, KindEnumerator, true, top.owner);
        top.st.clear();
    }

    // ---- at ';'
    void statement(const Token &) {
        Scope &top = scopes_.back();
        std::vector<Token> &st = top.st;
        if (st.empty()) return;
        const std::size_t at = lead(st);
        if (at >= st.size()) return;
        const std::string &first = st[at].text;
        const bool code = inCode();
        if (code && first == "for" && at + 1 < st.size() && st[at + 1].text == "(") {
            // for (int i = 0; i < n; ++i) total += i;  - i, for the rest of the block (no braces of its own)
            forLocals(st, at, scopes_.size() - 1);
            return;
        }
        if (st[at].kind != TokIdent && st[at].text != "::" && st[at].kind != TokBraces) return;
        if (st[at].kind == TokIdent && statementWord(first) && first != "operator") return;
        const bool typedefs = hasWord(st, "typedef", st.size());
        if (code) {
            // a function's statement: a declaration of locals, or nothing here
            if (typedefs) { typedefNames(st, at); return; }
            std::vector<const Token *> names;
            declarators(st, at, names, true);
            for (std::size_t k = 0; k < names.size(); ++k) addLocal(*names[k], KindLocal, scopes_.size() - 1);
            return;
        }
        if (typedefs) { typedefNames(st, at); return; }
        const bool inClass = top.kind == ScopeClass;
        const bool isExtern = hasWord(st, "extern", st.size());
        const bool isStatic = !inClass && hasWord(st, "static", st.size(), at);
        // a prototype: `int f(int);`, `void A::g() const;` - not `int (*fp)(int);`, nor `int x = f(1);`
        const int eq = topLevel(st, "=", at);
        std::size_t nameAt = 0, paren = 0;
        std::string owner, name;
        if (functionName(st, at, nameAt, paren, owner, name) && (eq < 0 || static_cast<int>(paren) < eq) &&
            (nameAt > at || inClass)) {
            add(st[nameAt], name, KindFunction, false, owner.empty() ? currentClass() : owner, isStatic);
            return;
        }
        std::vector<const Token *> names;
        declarators(st, at, names, false);
        for (std::size_t k = 0; k < names.size(); ++k)
            add(*names[k], names[k]->text, inClass ? KindField : KindVariable, !isExtern, inClass ? currentClass() : std::string(), isStatic);
    }

    void typedefNames(const std::vector<Token> &st, std::size_t at) {
        // typedef unsigned int u32;  typedef struct S { } S, *PS;  typedef int (*handler)(int);
        std::vector<Token> rest;
        for (std::size_t i = at; i < st.size(); ++i) if (!(st[i].kind == TokIdent && st[i].text == "typedef")) rest.push_back(st[i]);
        std::vector<const Token *> names;
        declarators(rest, 0, names, false);
        if (names.empty()) {
            // typedef int (*handler)(int) is read by declarators; a function type, `typedef int fn(int);`, is not
            int p = topLevel(rest, "(");
            if (p > 0 && rest[p - 1].kind == TokIdent && !keyword(rest[p - 1].text)) add(rest[p - 1], rest[p - 1].text, KindType, true);
            return;
        }
        for (std::size_t k = 0; k < names.size(); ++k) add(*names[k], names[k]->text, KindType, true);
    }
};


} // namespace detail

// One file's symbols, in the order they are met.
inline std::vector<Symbol> scan(const std::string &text) {
    std::vector<detail::Token> toks;
    std::vector<Symbol> out;
    detail::tokenize(text, toks, out);
    detail::Scanner(out).run(toks);
    return out;
}

// ------------------------------------------------------------------------------------------------ assembly
// **An assembly file's labels, under their C names** (the user, 2026-12-18): `_name` is C's `name` (COFF, Mach-O),
// `.asg name, _name` says so under EABI, `_Z...` keeps its underscore. An exported label is kept as written too;
// a label is its file's own unless `.global`, `.def` or `PUBLIC` names it (a MASM proc unless PROC:PRIVATE).

inline bool assemblyPath(const std::string &path) {
    const std::size_t slash = path.find_last_of("/\\"), dot = path.rfind('.');
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash)) return false;
    std::string ext = path.substr(dot);
    for (std::size_t i = 0; i < ext.size(); ++i) ext[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(ext[i])));
    return ext == ".s" || ext == ".asm" || ext == ".sa";
}

typedef std::map<std::string, std::string> Aliases;   // an assembly file's .asg: `_name` -> `name`

// the C name an assembly name stands for: the file's .asg first, then one leading underscore taken off
inline std::string cNameOf(const std::string &name, const Aliases &aliases) {
    Aliases::const_iterator a = aliases.find(name);
    if (a != aliases.end()) return a->second;
    if (name.size() > 1 && name[0] == '_') {
        const bool mangled = name.size() > 2 && name[1] == 'Z' &&
                             (std::isdigit(static_cast<unsigned char>(name[2])) || std::isupper(static_cast<unsigned char>(name[2])));
        if (!mangled) return name.substr(1);
    }
    return name;
}

namespace detail {

inline std::string upper(const std::string &s) {
    std::string u = s;
    for (std::size_t i = 0; i < u.size(); ++i) u[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(u[i])));
    return u;
}

struct AsmWord { std::string text; int column; bool bracketed; };   // bracketed: in `[ ]`, a TI predicate or an address

// a line of assembly with its comments blanked and its columns kept, as the editors grey them: `;`, `//` and `/* */`
// anywhere (`inBlock` carried from line to line), `*` in the first column, `#` first on the line or standing alone
// between blanks (` # note`; `#1` is an immediate). A string in double quotes is stepped over.
inline std::string asmCode(const std::string &line, bool &inBlock) {
    std::string code = line;
    if (!inBlock && !line.empty() && line[0] == '*') return std::string(line.size(), ' ');
    bool lead = !inBlock;
    std::size_t i = 0;
    while (i < line.size()) {
        if (inBlock) {
            const std::size_t e = line.find("*/", i);
            const std::size_t stop = e == std::string::npos ? line.size() : e + 2;
            for (std::size_t k = i; k < stop; ++k) code[k] = ' ';
            if (e != std::string::npos) inBlock = false;
            i = stop;
            continue;
        }
        const char c = line[i];
        if (c == '"') {
            std::size_t j = i + 1;
            while (j < line.size() && line[j] != '"') { if (line[j] == '\\') ++j; ++j; }
            i = j < line.size() ? j + 1 : line.size();
            lead = false;
            continue;
        }
        if (c == '/' && i + 1 < line.size() && line[i + 1] == '*') { inBlock = true; lead = false; continue; }
        const bool blankAfter = i + 1 == line.size() || line[i + 1] == ' ' || line[i + 1] == '\t';
        const bool hash = c == '#' && (lead || ((line[i - 1] == ' ' || line[i - 1] == '\t') && blankAfter));
        if (c == ';' || hash || (c == '/' && i + 1 < line.size() && line[i + 1] == '/')) {
            for (std::size_t k = i; k < line.size(); ++k) code[k] = ' ';
            break;
        }
        if (c != ' ' && c != '\t') lead = false;
        ++i;
    }
    return code;
}

// a line's words, its strings left out (asmCode has blanked its comments); a directive's leading `.` kept with its name
inline void asmWords(const std::string &line, std::vector<AsmWord> &out, std::vector<std::string> &strings) {
    out.clear();
    strings.clear();
    std::size_t i = 0;
    int depth = 0;
    while (i < line.size()) {
        const char c = line[i];
        if (c == ';') break;
        if (c == '[') ++depth;
        if (c == ']' && depth > 0) --depth;
        if (c == '"' || c == '\'') {
            std::size_t j = i + 1;
            while (j < line.size() && line[j] != c) ++j;
            strings.push_back(line.substr(i + 1, j - i - 1));
            i = j < line.size() ? j + 1 : j;
            continue;
        }
        if (identStart(c) || (c == '.' && i + 1 < line.size() && identStart(line[i + 1]))) {
            std::size_t j = i + 1;
            while (j < line.size() && (identChar(line[j]) || line[j] == '.')) ++j;
            AsmWord w = { line.substr(i, j - i), static_cast<int>(i), depth > 0 };
            out.push_back(w);
            i = j;
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(c))) {       // a number, 0x1F and 10h alike: no name
            while (i < line.size() && identChar(line[i])) ++i;
            continue;
        }
        ++i;
    }
}

inline bool masmData(const std::string &u) {
    static const char *const words[] = { "DB", "DW", "DD", "DQ", "DT", "BYTE", "SBYTE", "WORD", "SWORD", "DWORD", "SDWORD",
                                         "QWORD", "SQWORD", "REAL4", "REAL8", "REAL10", "OWORD", "XMMWORD", "LABEL" };
    for (std::size_t k = 0; k < sizeof words / sizeof words[0]; ++k) if (u == words[k]) return true;
    return false;
}
// MASM's words that may stand in the first column and name nothing
inline bool masmNoLabel(const std::string &u) {
    static const char *const words[] = { "PUBLIC", "EXTERN", "EXTRN", "END", "INCLUDE", "INCLUDELIB", "OPTION", "TITLE",
                                         "SUBTITLE", "ALIGN", "IF", "IFDEF", "IFNDEF", "ELSE", "ELSEIF", "ENDIF", "ASSUME",
                                         "COMMENT", "EVEN", "ORG", "PAGE", "COMM", "COMMON", "EXTERNDEF" };
    for (std::size_t k = 0; k < sizeof words / sizeof words[0]; ++k) if (u == words[k]) return true;
    return false;
}

// the common mnemonics an unindented line may begin with (`ret`, `NOP`, `push rbp`); the first three take no operand
inline bool asmMnemonic(const std::string &u) {
    static const char *const words[] = { "RET", "NOP", "IDLE", "PUSH", "POP", "CALL", "JMP", "MOV", "B", "BNOP", "CALLP",
                                         "ADD", "SUB", "LDW", "STW", "MVK", "MVKL", "MVKH", "END" };
    for (std::size_t k = 0; k < sizeof words / sizeof words[0]; ++k) if (u == words[k]) return true;
    return false;
}
inline bool asmNoOperand(const std::string &u) { return u == "RET" || u == "NOP" || u == "IDLE"; }

// a column-0 word with no `:` is a label unless it is a mnemonic with its operands after it: so `NOP`, `ret` and
// `push rbp` are none, while `add` alone on its line, or `add MVK ...` (a label, then a mnemonic or a directive), is one.
// u1: the next word, upper-cased; alone: nothing follows the word on its line. A TI unit (`.S2`) is no directive.
inline bool asmColumnLabel(const std::string &u0, const std::string &u1, bool alone) {
    if (!asmMnemonic(u0)) return true;
    if (alone) return !asmNoOperand(u0);
    const bool unit = u1.size() >= 3 && u1[0] == '.' && std::strchr("SLDM", u1[1]) != 0 && (u1[2] == '1' || u1[2] == '2');
    return asmMnemonic(u1) || (!u1.empty() && u1[0] == '.' && !unit);
}

} // namespace detail

// ------------------------------------------------------------------------------------------------ a project's index
// What the editor asks: the files a project names, each scanned, and the one being edited kept as typed.
//
// **Kept up to date a file at a time** (the review of 2026-12-11): the names of the whole project were gathered
// again after every edit - 84 ms on the window's thread at 2,000 files - where now a file's own names are taken out
// and put in again. The last file asked about is kept, so the names of a line are looked up without finding their
// file each time.
enum Class { ClassNone, ClassLocal, ClassGlobal, ClassFunction, ClassType, ClassMacro, ClassField, ClassEnumerator };

struct Place {
    std::string file;   // as it was given to set()
    Symbol symbol;
};

// a use of a name, for References: where, and whether a symbol of the name is declared there
struct Reference {
    std::string file;   // as it was given to set()
    int line;           // 1-based
    int column;         // 0-based
    bool definition;    // a symbol's definition is there
    bool declaration;   // a symbol's declaration (a prototype, an extern) is there
    Reference() : line(0), column(0), definition(false), declaration(false) {}
    static bool before(const Reference &a, const Reference &b) {
        if (a.file != b.file) return a.file < b.file;
        return a.line != b.line ? a.line < b.line : a.column < b.column;
    }
};

class Index {
public:
    Index() : last_(0) {}
    Index(const Index &) = delete;
    Index &operator=(const Index &) = delete;

    // the file's symbols afresh from its text; a file is known by its path in any case, with / or \ . True when
    // they differ from what was known of it (a name, a kind or a line): the editor colours again only then.
    bool set(const std::string &path, const std::string &text) {
        std::vector<Symbol> fresh;
        Uses uses;
        Aliases aliases;
        const bool assembly = assemblyPath(path);
        try { if (assembly) readAssembly(text, fresh, uses, aliases); else read(text, fresh, uses); }
        catch (...) { return false; }             // out of memory on a giant file: what was known of it stays
        Entry &e = files_[key(path)];
        e.path = path;
        e.assembly = assembly;
        e.aliases.swap(aliases);
        e.uses.swap(uses);                        // a use added changes no colour, but References sees it
        last_ = 0;
        if (same(e.symbols, fresh) && !e.named.empty()) return false;
        unname(e);
        e.symbols.swap(fresh);
        e.locals.clear();
        for (std::size_t i = 0; i < e.symbols.size(); ++i) {
            const Symbol &s = e.symbols[i];
            if (s.kind == KindLocal || s.kind == KindParameter) e.locals.insert(std::make_pair(s.name, i));
            else e.named.push_back(byName_.insert(std::make_pair(s.name, std::make_pair(&e, i))));
        }
        if (e.named.empty()) e.named.push_back(byName_.end());     // known, if empty: a file with no names
        return true;
    }
    void remove(const std::string &path) {
        Files::iterator it = files_.find(key(path));
        if (it == files_.end()) return;
        unname(it->second);
        if (last_ == &it->second) last_ = 0;
        files_.erase(it);
    }
    void clear() { files_.clear(); byName_.clear(); last_ = 0; }
    bool has(const std::string &path) const { return files_.count(key(path)) != 0; }

    // `name` as the index keeps it: in an assembly file its C name (`_main` is `main`, or what the file's .asg says)
    std::string asC(const std::string &path, const std::string &name) {
        const Entry *e = entry(path);
        if (e != 0) return e->assembly ? cNameOf(name, e->aliases) : name;
        return assemblyPath(path) ? cNameOf(name, Aliases()) : name;
    }
    // `name` met in `path`, as the index knows it: asC's, or where that names nothing the name as written - a C
    // function that really begins with `_` (`_c_int00`) asked about from assembly. One place for every caller.
    std::string lookupName(const std::string &path, const std::string &name, int line, bool member = false) {
        const std::string c = asC(path, name);
        Place p;
        if (c == name || definition(c, path, line, p, member)) return c;
        return definition(name, path, line, p, member) ? name : c;
    }
    std::size_t files() const { return files_.size(); }

    // What `name`, met on `line` of `path`, is: a local or parameter of the function there first, then whatever the
    // project declares by that name - a function before a global, a global before a type. `member`: the name follows
    // `.` or `->`, and only a class's members answer (a field is no colour; a method is a function).
    Class classify(const std::string &name, const std::string &path, int line, bool member = false) {
        const Entry *here = entry(path);
        if (!member && local(here, name, line)) return ClassLocal;
        std::pair<Names::const_iterator, Names::const_iterator> r = byName_.equal_range(name);
        int best = 0;
        for (Names::const_iterator it = r.first; it != r.second; ++it) {
            const Symbol &s = it->second.first->symbols[it->second.second];
            if (s.fileStatic && it->second.first != here) continue;        // another file's own
            if (s.kind == KindFunction && s.owner == name) continue;      // a constructor: the name is its class's
            if (member && s.kind != KindField && !(s.kind == KindFunction && !s.owner.empty())) continue;
            int rank = s.kind == KindFunction ? 6 : s.kind == KindVariable ? 5 : s.kind == KindEnumerator ? 4
                     : s.kind == KindMacro ? 3 : s.kind == KindType ? 2 : s.kind == KindField ? 1 : 0;
            if (rank > best) best = rank;
        }
        switch (best) {
        case 6: return ClassFunction;
        case 5: return ClassGlobal;
        case 4: return ClassEnumerator;
        case 3: return ClassMacro;
        case 2: return ClassType;
        case 1: return ClassField;
        default: return ClassNone;
        }
    }

    // Where `name`, met on `line` of `path`, is declared or defined: a local or parameter of that function; else a
    // definition before a declaration, one in the same file before one elsewhere; and not the place asked from, where
    // another is known (on a function's definition, its prototype). `member`: a class's fields and methods only.
    // `declaration` (Go to Declaration, 2026-12-14): a declaration before a definition - a function's prototype, an
    // extern - and on a declaration its definition.
    bool definition(const std::string &name, const std::string &path, int line, Place &found, bool member = false,
                    bool declaration = false) {
        const Entry *here = entry(path);
        if (!member) {
            if (const Symbol *s = local(here, name, line)) {
                found.file = here->path;
                found.symbol = *s;
                return true;
            }
        }
        std::pair<Names::const_iterator, Names::const_iterator> r = byName_.equal_range(name);
        for (int pass = 0; pass < 2; ++pass) {             // the place asked from only where nothing else is known
            int best = -1;
            for (Names::const_iterator it = r.first; it != r.second; ++it) {
                const Entry *e = it->second.first;
                const Symbol &s = e->symbols[it->second.second];
                if (s.fileStatic && e != here) continue;
                if (member && s.kind != KindField && !(s.kind == KindFunction && !s.owner.empty())) continue;
                if (pass == 0 && e == here && s.line == line) continue;
                // a bare name is a field's last (References, 2026-12-16: `count` went to `struct node { int count; }`
                // before the global `int count;` of the same file)
                int score = (member || s.kind != KindField ? 8 : 0) + (s.definition != declaration ? 4 : 0) + (e == here ? 2 : 0) +
                            (s.kind == KindMacro ? 0 : 1);
                if (score > best) {
                    best = score;
                    found.file = e->path;
                    found.symbol = s;
                }
            }
            if (best >= 0) return true;
        }
        return false;
    }

    // a file's own symbols, for a test or an outline
    const std::vector<Symbol> *symbolsOf(const std::string &path) const {
        Files::const_iterator it = files_.find(key(path));
        return it == files_.end() ? 0 : &it->second.symbols;
    }

    // every file known, as it was given to set()
    std::vector<std::string> paths() const {
        std::vector<std::string> all;
        for (Files::const_iterator it = files_.begin(); it != files_.end(); ++it) all.push_back(it->second.path);
        return all;
    }

    // **References** (the user, 2026-12-16: every use of the name right-clicked, "searched out online, instead of
    // making the user wait for the response of the right-click"): a file's uses of names are kept with its symbols,
    // read as set() reads it - in the background as a project opens, after a pause in typing - so the question is a
    // look-up, not a read of the project. The uses of `name` that are `target`, where definition() went from the name
    // asked about; null where nothing the project declares is so named (a library's `printf`), and then every use that
    // is no local's nor a member's. A file's own tokens, so not in a comment, a string or a branch #if 0 leaves out; a
    // directive's names too (a macro's body, an #ifdef). Whole names only, as the scanner reads them:
    //   - a local or parameter: its own file, where that local is the one the name means (not another of its name);
    //   - a `static` of a file: that file's; and a file with a static of its own by the name is not searched for another;
    //   - elsewhere a local by the name hides it (a global's uses are not a parameter's of the same name);
    //   - a member - a field, a method - after `.` or `->`, and bare where nothing but members is so named (in a
    //     method's body); anything else, not after `.` or `->` (`n->count` is not the global count).
    // By file, then line and column.
    void references(const std::string &name, const Place *target, std::vector<Reference> &out) const {
        if (name.empty()) return;
        const Kind kind = target != 0 ? target->symbol.kind : KindVariable;
        const bool targetLocal = target != 0 && (kind == KindLocal || kind == KindParameter);
        const bool targetStatic = target != 0 && target->symbol.fileStatic;
        const bool targetMember = target != 0 && (kind == KindField || (kind == KindFunction && !target->symbol.owner.empty()));
        const std::string targetKey = target != 0 ? key(target->file) : std::string();
        const std::pair<Names::const_iterator, Names::const_iterator> r = byName_.equal_range(name);
        // a member's name used bare is the member's only where the project names nothing else so
        bool bareIsMember = targetMember;
        for (Names::const_iterator it = r.first; it != r.second && bareIsMember; ++it) {
            const Symbol &s = it->second.first->symbols[it->second.second];
            if (s.kind != KindField && !(s.kind == KindFunction && !s.owner.empty()) && !s.fileStatic) bareIsMember = false;
        }
        const std::size_t first = out.size();
        for (Files::const_iterator f = files_.begin(); f != files_.end(); ++f) {
            const Entry &e = f->second;
            const bool home = f->first == targetKey;
            if ((targetLocal || targetStatic) && !home) continue;
            if (target != 0 && !targetLocal && !home) {          // this file's own static of the name: not the target
                bool own = false;
                for (Names::const_iterator it = r.first; it != r.second && !own; ++it)
                    own = it->second.first == &e && e.symbols[it->second.second].fileStatic;
                if (own) continue;
            }
            Uses::const_iterator u = e.uses.find(name);
            if (u != e.uses.end())
                for (std::size_t k = 0; k < u->second.size(); ++k) {
                    const Use &use = u->second[k];
                    const bool member = use.how == UseMember;
                    const Symbol *mine = use.how == UseDirective ? 0 : local(&e, name, use.line);
                    // where a symbol of the name is declared, the use is that symbol's: a field's in its struct, a
                    // global's at file scope
                    if (!targetLocal && use.how == UseCode && (mine == 0 || mine->line != use.line || mine->column != use.column)) {
                        const Symbol *decl = 0;
                        for (Names::const_iterator it = r.first; it != r.second && decl == 0; ++it)
                            if (it->second.first == &e && e.symbols[it->second.second].line == use.line &&
                                e.symbols[it->second.second].column == use.column) decl = &e.symbols[it->second.second];
                        if (decl != 0) {
                            const bool declMember = decl->kind == KindField || (decl->kind == KindFunction && !decl->owner.empty());
                            if (declMember == targetMember || target == 0) add(e, r, name, use.line, use.column, out);
                            continue;
                        }
                    }
                    if (targetLocal) {
                        if (member || mine == 0 || mine->line != target->symbol.line || mine->column != target->symbol.column) continue;
                    } else {
                        if (mine != 0 && !member) continue;                          // a local of that name
                        if (member && !targetMember) continue;                       // another's member
                        if (!member && targetMember && !bareIsMember) continue;      // a global of that name
                    }
                    add(e, r, name, use.line, use.column, out);
                }
            // a #define's own name, where the name is a macro's: the directive is no token of the file's
            if (target == 0 || kind == KindMacro)
                for (Names::const_iterator it = r.first; it != r.second; ++it)
                    if (it->second.first == &e && e.symbols[it->second.second].kind == KindMacro)
                        add(e, r, name, e.symbols[it->second.second].line, e.symbols[it->second.second].column, out);
        }
        std::sort(out.begin() + static_cast<std::ptrdiff_t>(first), out.end(), Reference::before);
    }

    // **Where a program starts** (the user, 2026-12-17: "Among many files, how could we find which .c file contains the
    // main() function, the entry point to the project?"): every definition the index holds of a function that is an
    // entry point - main, and Windows' wmain, WinMain and wWinMain, and <tchar.h>'s _tmain and _tWinMain, which are one
    // of those by a macro the scanner does not expand. A definition, with its body: not a prototype, not a call (no
    // symbol at all). Not a method (App::main), nor a `static` one, which no linker starts, nor one written in a namespace
    // (app::main, or an unnamed namespace's: the review of 2026-12-17) - `extern "C" { int main() }` is the global one. Not the C6747's c_int00:
    // that is TI's runtime's boot (rts6740's boot.c), which sets up the C environment and calls main - a project
    // that writes its own is rare, and its main is still where its code starts. By file, then line.
    void entryPoints(std::vector<Place> &out) const {
        static const char *const names[] = { "main", "wmain", "WinMain", "wWinMain", "_tmain", "_tWinMain" };
        const std::size_t first = out.size();
        for (std::size_t n = 0; n < sizeof names / sizeof names[0]; ++n) {
            const std::pair<Names::const_iterator, Names::const_iterator> r = byName_.equal_range(names[n]);
            for (Names::const_iterator it = r.first; it != r.second; ++it) {
                const Symbol &s = it->second.first->symbols[it->second.second];
                if (s.kind != KindFunction || !s.definition || !s.owner.empty() || s.fileStatic || s.inNamespace) continue;
                // in assembly only the label written as the entry's own name: `_main:` is no main under EABI
                if (it->second.first->assembly && s.raw != names[n]) continue;
                Place p;
                p.file = it->second.first->path;
                p.symbol = s;
                out.push_back(p);
            }
        }
        std::sort(out.begin() + static_cast<std::ptrdiff_t>(first), out.end(), placeBefore);
    }

private:
    static bool placeBefore(const Place &a, const Place &b) {
        const std::string ka = key(a.file), kb = key(b.file);
        if (ka != kb) return ka < kb;
        return a.symbol.line != b.symbol.line ? a.symbol.line < b.symbol.line : a.symbol.column < b.symbol.column;
    }

    struct Entry;
    typedef std::multimap<std::string, std::pair<const Entry *, std::size_t> > Names;
    // a name's use in a file: in its code, after `.` or `->`, or in a directive's line
    enum UseHow { UseCode, UseMember, UseDirective };
    struct Use { int line; int column; UseHow how; };
    typedef std::map<std::string, std::vector<Use> > Uses;
    struct Entry {
        std::string path;
        std::vector<Symbol> symbols;
        std::multimap<std::string, std::size_t> locals;   // a local's or parameter's name: one look-up, not a walk
        std::vector<Names::iterator> named;               // its entries in byName_, to take out when it changes
        Uses uses;                                        // every name it uses that is not a keyword, for References
        bool assembly;                                    // a .s, .asm or .sa: its names are kept under their C names
        Aliases aliases;                                  // its .asg, `_name` -> `name`
        Entry() : assembly(false) {}
    };

    // an assembly file's labels and its names' uses, every name under its C name (cNameOf): a label is a name before `:`
    // or in the first column by asmColumnLabel's rule, not `NAME .set`/`= 1`/`EQU`; `.bss`/`COMM name` a datum;
    // a line's uses are its label and operands, not its mnemonic (C's `add` is not `add eax, ebx`)
    static void readAssembly(const std::string &text, std::vector<Symbol> &symbols, Uses &uses, Aliases &aliases) {
        std::vector<std::string> lines;
        for (std::size_t from = 0; from <= text.size(); ) {
            std::size_t to = text.find('\n', from);
            if (to == std::string::npos) to = text.size();
            std::string l = text.substr(from, to - from);
            if (!l.empty() && l[l.size() - 1] == '\r') l.erase(l.size() - 1);
            lines.push_back(l);
            from = to + 1;
        }
        std::vector<detail::AsmWord> w;
        std::vector<std::string> strs;
        std::set<std::string> exported;
        bool procPrivate = false;                                     // MASM's `OPTION PROC:PRIVATE`
        bool inBlock = false;
        for (std::size_t i = 0; i < lines.size(); ++i) {              // the .asg and the names exported, wherever written
            detail::asmWords(detail::asmCode(lines[i], inBlock), w, strs);
            for (std::size_t k = 0; k < w.size(); ++k) {
                const std::string u = detail::upper(w[k].text);
                if (u == ".ASG") {                                    // a quoted string only where all of it is a name
                    if (k + 2 < w.size()) aliases[w[k + 2].text] = w[k + 1].text;
                    else if (k + 1 < w.size() && !strs.empty() && wholeName(strs[0])) aliases[w[k + 1].text] = strs[0];
                    break;
                }
                if (u == ".GLOBAL" || u == ".GLOBL" || u == ".DEF" || u == "PUBLIC") {
                    for (std::size_t n = k + 1; n < w.size(); ++n) exported.insert(w[n].text);
                    break;
                }
                if (u == "OPTION" && k + 2 < w.size() && detail::upper(w[k + 1].text) == "PROC" &&
                    detail::upper(w[k + 2].text) == "PRIVATE") { procPrivate = true; break; }
            }
        }
        bool data = false;
        inBlock = false;
        for (std::size_t i = 0; i < lines.size(); ++i) {
            const std::string line = detail::asmCode(lines[i], inBlock);
            detail::asmWords(line, w, strs);
            if (w.empty()) continue;
            const int lineNo = static_cast<int>(i) + 1;
            const std::string u0 = detail::upper(w[0].text);
            const std::string u1 = w.size() > 1 ? detail::upper(w[1].text) : std::string();
            for (std::size_t k = 0; k < w.size(); ++k) {              // the section the lines after this are in
                const std::string u = detail::upper(w[k].text);
                if (u == ".TEXT" || u == ".CODE") data = false;
                else if (u == ".DATA" || u == ".CONST" || u == ".RODATA" || u == ".CINIT" || u == ".FARDATA") data = true;
                else if (u == ".BSS" && k + 1 == w.size()) data = true;
                else if (u == ".SECT" || u == ".SECTION") {
                    data = detail::upper(sectionName(line, w, k)).find("TEXT") == std::string::npos;
                    break;
                }
                else if (u == "SEGMENT" && k == 1) data = u0 != "_TEXT";
            }
            std::size_t defined = w.size();                           // the word a label or datum is, if any
            const std::string &first = w[0].text;
            std::size_t after = static_cast<std::size_t>(w[0].column) + first.size();
            while (after < line.size() && (line[after] == ' ' || line[after] == '\t')) ++after;
            const bool colon = after < line.size() && line[after] == ':';
            const bool equated = (after < line.size() && line[after] == '=') || u1 == ".SET" || u1 == ".EQU" ||
                                 u1 == ".EQUIV" || u1 == "EQU" || u1 == "TEXTEQU";
            const bool alone = after == line.size();
            const bool labelField = !w[0].bracketed && (colon || (w[0].column == 0 && detail::asmColumnLabel(u0, u1, alone))) &&
                                    first[0] != '.' && !detail::masmNoLabel(u0);
            if (labelField && !equated && first.find('$') == std::string::npos &&
                u1 != "SEGMENT" && u1 != "ENDS" && u1 != "ENDP" && u1 != "MACRO" && u1 != "ENDM" &&
                u1 != "STRUCT" && u1 != "STRUC" && u1 != "RECORD" && u1 != "TYPEDEF" && u1 != "PROTO")
                defined = 0;
            Kind kind = data ? KindVariable : KindFunction;
            if (u1 == "PROC") kind = KindFunction;
            else if (detail::masmData(u1) || u1 == ".USECT" || u1 == ".WORD" || u1 == ".INT" || u1 == ".LONG" ||
                     u1 == ".FLOAT" || u1 == ".DOUBLE" || u1 == ".BYTE" || u1 == ".SHORT" || u1 == ".HALF" ||
                     u1 == ".STRING" || u1 == ".SPACE") kind = KindVariable;
            const bool common = u0 == ".COMM" || u0 == "COMM" || u0 == "COMMON";
            if (defined == w.size() && (u0 == ".BSS" || u0 == ".LCOMM" || common) && w.size() > 1) {
                defined = 1;                                          // `.bss name, size`: a datum, in no label
                kind = KindVariable;
            }
            if (defined < w.size()) {
                const std::string &raw = w[defined].text;
                Symbol s;
                s.name = cNameOf(raw, aliases);
                s.raw = raw;
                s.kind = kind;
                s.line = lineNo;
                s.column = w[defined].column;
                s.definition = true;
                const bool exports = exported.count(raw) != 0 || exported.count(s.name) != 0 || common ||
                                     (u1 == "PROC" && !procPrivate);
                s.fileStatic = !exports;
                symbols.push_back(s);
                if (exports && raw != s.name) { s.name = raw; symbols.push_back(s); }   // C's own `_c_int00`
            }
            // the uses: the label field, then past a TI predicate (`[A1]`) the mnemonic, left out, then the operands
            std::size_t op = labelField ? 1 : 0;
            while (op < w.size() && w[op].bracketed) ++op;
            if (after < line.size() && line[after] == '=') op = w.size();   // `tv64 = 32`: no mnemonic
            for (std::size_t k = 0; k < w.size(); ++k) {
                if (w[k].text[0] == '.' || k == op) continue;                    // a directive or a mnemonic
                Use use = { lineNo, w[k].column, UseCode };
                const std::string c = cNameOf(w[k].text, aliases);
                uses[c].push_back(use);
                if (c != w[k].text) uses[w[k].text].push_back(use);
            }
        }
    }

    // a whole name, as a quoted `.asg` string may give one (`.asg "*+B15(4)", temp` names no C name)
    static bool wholeName(const std::string &s) {
        if (s.empty() || !detail::identStart(s[0])) return false;
        for (std::size_t k = 1; k < s.size(); ++k) if (!detail::identChar(s[k])) return false;
        return true;
    }

    // the section `.sect`/`.section` names: TI's `.sect ".vecs"`, GNU's `.section .text.startup,"ax"` (its flags are no
    // name), Mach-O's `.section __TEXT,__text` (the section after the segment)
    static std::string sectionName(const std::string &line, const std::vector<detail::AsmWord> &w, std::size_t k) {
        std::size_t at = static_cast<std::size_t>(w[k].column) + w[k].text.size();
        while (at < line.size() && (line[at] == ' ' || line[at] == '\t')) ++at;
        if (at < line.size() && line[at] == '"') {
            const std::size_t end = line.find('"', at + 1);
            return line.substr(at + 1, end == std::string::npos ? std::string::npos : end - at - 1);
        }
        if (k + 1 >= w.size()) return std::string();
        std::size_t past = static_cast<std::size_t>(w[k + 1].column) + w[k + 1].text.size();
        while (past < line.size() && (line[past] == ' ' || line[past] == '\t')) ++past;
        if (past < line.size() && line[past] == ',' && k + 2 < w.size()) {
            std::size_t next = past + 1;
            while (next < line.size() && (line[next] == ' ' || line[next] == '\t')) ++next;
            if (static_cast<int>(next) == w[k + 2].column) return w[k + 2].text;
        }
        return w[k + 1].text;
    }

    // a file's symbols and its names' uses, from one reading of its tokens
    static void read(const std::string &text, std::vector<Symbol> &symbols, Uses &uses) {
        std::vector<detail::Token> toks, named;
        detail::tokenize(text, toks, symbols, &named);
        detail::Scanner(symbols).run(toks);
        for (std::size_t i = 0; i < toks.size(); ++i) {
            const detail::Token &t = toks[i];
            if (t.kind != detail::TokIdent || detail::keyword(t.text)) continue;
            const bool member = i > 0 && toks[i - 1].kind == detail::TokPunct && (toks[i - 1].text == "." || toks[i - 1].text == "->");
            Use u = { t.line, t.column, member ? UseMember : UseCode };
            uses[t.text].push_back(u);
        }
        for (std::size_t i = 0; i < named.size(); ++i) {
            if (detail::keyword(named[i].text)) continue;
            Use u = { named[i].line, named[i].column, UseDirective };
            uses[named[i].text].push_back(u);
        }
    }

    // a use found, with whether a symbol of the name is declared or defined just there
    static void add(const Entry &e, const std::pair<Names::const_iterator, Names::const_iterator> &r, const std::string &name,
                    int line, int column,
                    std::vector<Reference> &out) {
        Reference ref;
        ref.file = e.path;
        ref.line = line;
        ref.column = column;
        for (Names::const_iterator it = r.first; it != r.second; ++it) {
            if (it->second.first != &e) continue;
            const Symbol &s = e.symbols[it->second.second];
            if (s.line == line && s.column == column) { (s.definition ? ref.definition : ref.declaration) = true; break; }
        }
        typedef std::multimap<std::string, std::size_t>::const_iterator It;
        if (!ref.definition && !ref.declaration) {
            std::pair<It, It> l = e.locals.equal_range(name);
            for (It it = l.first; it != l.second; ++it)
                if (e.symbols[it->second].line == line && e.symbols[it->second].column == column) { ref.definition = true; break; }
        }
        // the same line and column, met twice (a #define's name is no token): one row
        for (std::size_t k = out.size(); k-- > 0 && out[k].file == e.path; )
            if (out[k].line == line && out[k].column == column) return;
        out.push_back(ref);
    }
    typedef std::map<std::string, Entry> Files;
    Files files_;
    Names byName_;
    const Entry *last_;          // the file asked about last, and its key
    std::string lastPath_;

    static std::string key(const std::string &path) {
        std::string k = path;
        for (std::size_t i = 0; i < k.size(); ++i) {
            if (k[i] == '/') k[i] = '\\';
            else if (k[i] >= 'A' && k[i] <= 'Z') k[i] = static_cast<char>(k[i] - 'A' + 'a');
        }
        return k;
    }
    const Entry *entry(const std::string &path) {
        if (last_ != 0 && path == lastPath_) return last_;
        Files::const_iterator it = files_.find(key(path));
        last_ = it == files_.end() ? 0 : &it->second;
        lastPath_ = path;
        return last_;
    }
    void unname(Entry &e) {
        for (std::size_t i = 0; i < e.named.size(); ++i) if (e.named[i] != byName_.end()) byName_.erase(e.named[i]);
        e.named.clear();
    }
    static bool same(const std::vector<Symbol> &a, const std::vector<Symbol> &b) {
        if (a.size() != b.size()) return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (a[i].name != b[i].name || a[i].kind != b[i].kind || a[i].line != b[i].line || a[i].column != b[i].column ||
                a[i].scopeTo != b[i].scopeTo || a[i].definition != b[i].definition) return false;
        return true;
    }
    // the innermost local or parameter of that name whose scope holds the line
    static const Symbol *local(const Entry *e, const std::string &name, int line) {
        if (e == 0) return 0;
        const Symbol *best = 0;
        typedef std::multimap<std::string, std::size_t>::const_iterator It;
        std::pair<It, It> r = e->locals.equal_range(name);
        for (It it = r.first; it != r.second; ++it) {
            const Symbol &s = e->symbols[it->second];
            if (line < s.scopeFrom || (s.scopeTo != 0 && line > s.scopeTo)) continue;
            if (!best || s.line >= best->line) best = &s;
        }
        return best;
    }
};

} } // namespace gride::symbols
