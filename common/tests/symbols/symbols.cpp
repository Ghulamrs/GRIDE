// symbols - common\SymbolScan.h over the files in cases\: every symbol each declares, then what the editors ask of the
// index (queries.txt: a file, a line and a name - its colour class, and where Go to Definition goes). run.cmd builds
// it and compares with expected.txt.
#include "../../SymbolScan.h"
#include <cstdio>
#include <fstream>
#include <sstream>

using namespace gride::symbols;

static std::string readAll(const std::string &path) {
    std::ifstream in(path.c_str(), std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}

static const char *kindName(Kind k) {
    static const char *const n[] = { "function", "variable", "local", "parameter", "field", "type", "enumerator", "macro" };
    return n[k];
}
static const char *className(Class c) {
    static const char *const n[] = { "none", "local", "global", "function", "type", "macro", "field", "enumerator" };
    return n[c];
}

int main(int argc, char **argv) {
    if (argc < 3) { std::fprintf(stderr, "symbols <queries.txt> <file>...\n"); return 2; }
    Index index;
    for (int i = 2; i < argc; ++i) {
        const std::string text = readAll(argv[i]);
        index.set(argv[i], text);
        std::printf("== %s\n", argv[i]);
        const std::vector<Symbol> *all = index.symbolsOf(argv[i]);
        for (std::size_t k = 0; k < all->size(); ++k) {
            const Symbol &s = (*all)[k];
            std::printf("%4d:%-3d %-10s %-14s%s%s%s", s.line, s.column, kindName(s.kind), s.name.c_str(),
                        s.definition ? " def" : " decl", s.owner.empty() ? "" : " of ", s.owner.c_str());
            if (s.fileStatic) std::printf(" static");
            if (s.scopeFrom) std::printf(" [%d-%d]", s.scopeFrom, s.scopeTo);
            std::printf("\n");
        }
    }
    std::printf("== queries\n");
    std::ifstream q(argv[1]);
    std::string file, name;
    int line;
    while (q >> file >> line >> name) {
        // "&count" (References, 2026-12-16): every use of the name met there that is the symbol Go to Definition finds
        if (name.size() > 1 && name[0] == '&') {
            const bool member = name.size() > 2 && name[1] == '.';
            const std::string bare = index.lookupName(file, name.substr(member ? 2 : 1), line, member);   // `_add` is C's add
            Place p;
            const bool found = index.definition(bare, file, line, p, member);
            std::vector<Reference> refs;
            index.references(bare, found ? &p : 0, refs);
            std::printf("%s:%d %-12s references %d:", file.c_str(), line, name.c_str(), static_cast<int>(refs.size()));
            for (std::size_t k = 0; k < refs.size(); ++k)
                std::printf(" %s:%d:%d%s", refs[k].file.c_str(), refs[k].line, refs[k].column,
                            refs[k].definition ? "=def" : refs[k].declaration ? "=decl" : "");
            std::printf("\n");
            continue;
        }
        // ".count": the name after `.` or `->`, a member
        const bool member = name.size() > 1 && name[0] == '.';
        const std::string bare = index.lookupName(file, member ? name.substr(1) : name, line, member);
        Place p;
        const bool found = index.definition(bare, file, line, p, member);
        std::printf("%s:%d %-12s %-10s -> ", file.c_str(), line, name.c_str(), className(index.classify(bare, file, line, member)));
        if (found) std::printf("%s:%d:%d %s\n", p.file.c_str(), p.symbol.line, p.symbol.column, kindName(p.symbol.kind));
        else std::printf("not found\n");
    }
    // where a program starts (the project tree's mark, 2026-12-17): every definition of main, wmain, WinMain ... - not
    // entry.c's prototype and call, nor its c_int00, nor entry.cpp's App::main or static main
    std::printf("== entry points\n");
    std::vector<Place> entries;
    index.entryPoints(entries);
    for (std::size_t k = 0; k < entries.size(); ++k)
        std::printf("%s:%d:%d %s\n", entries[k].file.c_str(), entries[k].symbol.line, entries[k].symbol.column, entries[k].symbol.name.c_str());
    return 0;
}
