#pragma once

// common\CommentMarkers.h - the comments of a file the outlooks have no language for, so that its comments are greyed
// and nothing else is coloured (the user, 2026-12-18: "comment coloring in all files be very distinctive, that is faint
// enough to see the source easily"). The markers its kind of file writes, by its name: a makefile's or a script's `#`,
// an .ini's `;` and `#`, a .pro's or JSON's `//` and `/* */`, XML's `<!-- -->`, SQL's `--`, a batch file's REM and `::`.
// A file with none of these - .txt, .md, .map, .log, .csv - has no comment syntax to grey. GRIDEm's
// Sources/UI/Editor/Highlighter.mm (GRCommentMarkersFor) is the same table in Objective-C: change the two together.
// A .cmd is a linker command file here (TI's, `/* */` and `//`), never a Windows batch file: GRIDE builds for the C6747.
//
// Native C++ and header only, plain ASCII: Black's and Grey's C++/CLI and White's core include it.

#include <cctype>
#include <cstring>
#include <string>
#include <vector>

namespace gride { namespace comments {

struct Markers {
    const char *line;         // a line comment, "" for none
    const char *line2;        // a second one (an .ini's `#` beside `;`)
    const char *blockStart;   // a block comment, "" for none
    const char *blockEnd;
    bool lineFirst;           // the line markers only as a line's first word, in any case (a batch file's REM and ::)
    bool any() const { return *line != 0 || *blockStart != 0; }
};

namespace detail {
inline bool among(const std::string &ext, const char *const *list) {
    for (; *list; ++list) if (ext == *list) return true;
    return false;
}
}

inline Markers markersFor(const std::string &path) {
    std::string name = path;
    const std::size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name = name.substr(slash + 1);
    for (std::size_t i = 0; i < name.size(); ++i) name[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(name[i])));
    const std::size_t dot = name.rfind('.');
    const std::string ext = dot == std::string::npos ? std::string() : name.substr(dot + 1);
    static const char *const hash[] = { "mk", "mak", "sh", "bash", "zsh", "py", "cmake", "yml", "yaml", "toml", "conf",
                                        "properties", "rb", "pl", "ps1", "r", "tcl", "gitignore", 0 };
    // the dotfiles that write `#`; another (CCS's .project and .cproject are XML) goes by its extension
    static const char *const hashDot[] = { ".gitignore", ".gitattributes", ".gitmodules", ".editorconfig", ".bashrc", ".zshrc",
                                           ".bash_profile", ".profile", ".env", ".npmrc", ".dockerignore", ".clang-format",
                                           ".clang-tidy", 0 };
    static const char *const ini[] = { "ini", "inf", "reg", 0 };
    static const char *const dash[] = { "sql", "lua", "hs", "vhd", "vhdl", "ada", "adb", "ads", 0 };
    static const char *const percent[] = { "tex", "m4", 0 };
    static const char *const xml[] = { "xml", "html", "htm", "xaml", "vcxproj", "filters", "props", "targets", "plist", "svg",
                                       "resx", "manifest", "xsd", "xsl", "project", "cproject", "ccsproject", 0 };
    static const char *const slashes[] = { "pro", "json", "js", "ts", "java", "cs", "rc", "idl", "m", "mm", "swift", "go", "rs",
                                           "kt", "glsl", "hlsl", "metal", "vert", "frag", "css", "scss", "proto", "gradle",
                                           "dart", "php", "cmd", "ld", "cfg", "gel", 0 };   // TI's XDC .cfg is JavaScript
    const Markers none = { "", "", "", "", false };
    if (detail::among(ext, xml)) { const Markers m = { "", "", "<!--", "-->", false }; return m; }
    if (name == "makefile" || name == "gnumakefile" || name == "cmakelists.txt" || detail::among(name, hashDot) ||
        detail::among(ext, hash)) { const Markers m = { "#", "", "", "", false }; return m; }
    if (detail::among(ext, ini)) { const Markers m = { ";", "#", "", "", false }; return m; }
    if (ext == "def") { const Markers m = { ";", "", "", "", false }; return m; }
    if (ext == "bat") { const Markers m = { "REM", "::", "", "", true }; return m; }
    if (detail::among(ext, dash)) { const Markers m = { "--", "", "", "", false }; return m; }
    if (detail::among(ext, percent)) { const Markers m = { "%", "", "", "", false }; return m; }
    if (detail::among(ext, slashes)) { const Markers m = { "//", "", "/*", "*/", false }; return m; }
    return none;
}

// a line marker at line[i]: `#` only at the line's start or after a blank (`http://x/#frag` is no comment); with
// lineFirst only as a command's first word - the line's, or one after `&`, `&&`, `||` or `(` - past blanks and a batch
// file's `@`, in any case, a word marker ended by a blank (`echo a & REM b`)
inline bool lineMarkerAt(const std::string &line, std::size_t i, const char *marker, bool lineFirst) {
    const std::size_t n = std::strlen(marker);
    if (n == 0 || i + n > line.size()) return false;
    if (!lineFirst) {
        if (line.compare(i, n, marker) != 0) return false;
        return std::strcmp(marker, "#") != 0 || i == 0 || line[i - 1] == ' ' || line[i - 1] == '\t';
    }
    std::size_t p = i;
    while (p > 0 && (line[p - 1] == ' ' || line[p - 1] == '\t' || line[p - 1] == '@')) --p;
    if (p > 0 && line[p - 1] != '&' && line[p - 1] != '(' && !(line[p - 1] == '|' && p > 1 && line[p - 2] == '|'))
        return false;
    for (std::size_t k = 0; k < n; ++k)
        if (std::tolower(static_cast<unsigned char>(line[i + k])) != std::tolower(static_cast<unsigned char>(marker[k]))) return false;
    const bool word = std::isalpha(static_cast<unsigned char>(marker[n - 1])) != 0;
    return !word || i + n == line.size() || line[i + n] == ' ' || line[i + n] == '\t' || line[i + n] == '\r';
}

// where the line comment is `#` or `//`, a string in single quotes is a string (`echo ' # x'`, `url('http://x')`)
inline bool quotesSingle(const Markers &m) { return std::strcmp(m.line, "#") == 0 || std::strcmp(m.line, "//") == 0; }

// one line's comments: comment[i] is 1 where character i is in a comment; `inBlock` is carried from line to line.
// A string in double quotes is stepped over (`"http://x"` is no comment), one in single quotes as quotesSingle says;
// elsewhere an apostrophe is prose (an .ini's, a batch file's, XML's).
inline void mark(const std::string &line, const Markers &m, bool &inBlock, std::vector<unsigned char> &comment) {
    comment.assign(line.size(), 0);
    const bool quoted = quotesSingle(m);
    const std::size_t nbs = std::strlen(m.blockStart), nbe = std::strlen(m.blockEnd);
    std::size_t i = 0;
    while (i < line.size()) {
        if (inBlock) {
            const std::size_t e = nbe ? line.find(m.blockEnd, i) : std::string::npos;
            const std::size_t stop = e == std::string::npos ? line.size() : e + nbe;
            for (std::size_t k = i; k < stop; ++k) comment[k] = 1;
            if (e != std::string::npos) inBlock = false;
            i = stop;
            continue;
        }
        if (nbs && line.compare(i, nbs, m.blockStart) == 0) { inBlock = true; continue; }
        if (lineMarkerAt(line, i, m.line, m.lineFirst) || lineMarkerAt(line, i, m.line2, m.lineFirst)) {
            for (std::size_t k = i; k < line.size(); ++k) comment[k] = 1;
            return;
        }
        if (line[i] == '"' || (quoted && line[i] == '\'')) {
            const char q = line[i];
            std::size_t j = i + 1;
            while (j < line.size() && line[j] != q) { if (line[j] == '\\') ++j; ++j; }
            i = j < line.size() ? j + 1 : line.size();
            continue;
        }
        ++i;
    }
}

} } // namespace gride::comments
