#include "asm.h"
#include "Macros.h"

#include <fstream>

Assembler::Assembler(const std::string &in, const std::string &out, bool cmp) : input(in), output(out), compress(cmp)
{
}

/* one job: read the file, run the target over it until the layout settles, resolve the
   fixups, write the object. A pass sees every forward label as the previous pass placed
   it, so two passes place everything and a third confirms nothing moved. */
bool Assembler::run()
{
    std::ifstream f(input.c_str());
    if (!f) { unit.errors.push_back(input + ": cannot open"); return false; }
    std::vector<std::string> lines;
    std::string text;
    while (std::getline(f, text)) {
        if (!text.empty() && text[text.size() - 1] == '\r') text.erase(text.size() - 1);
        lines.push_back(text);
    }
    /* 1.5: TI's macros are expanded before anything is read (Macros.h); origin is the line of the file each line
       to assemble came from, for the messages */
    std::vector<int> origin;
    {
        std::vector<std::string> expanded;
        std::string why;
        const size_t cut = input.find_last_of("/\\");
        if (!expandMacros(lines, expanded, origin, why, cut == std::string::npos ? std::string() : input.substr(0, cut))) { unit.errors.push_back(input + ": " + why); return false; }
        lines.swap(expanded);
    }
    size_t slash = input.find_last_of("/\\");
    unit.source = slash == std::string::npos ? input : input.substr(slash + 1);

    C6xTarget target;
    std::vector<Token> tokens;
    for (int pass = 1; ; pass++) {
        unit.begin_pass(pass);
        target.begin_pass(pass);
        for (size_t i = 0; i < lines.size() && !target.finished(); i++) {
            unit.line = origin[i];
            std::string err;
            if (!split_line(lines[i], tokens, err)) { unit.error(err); continue; }
            if (!tokens.empty()) target.statement(unit, tokens);
        }
        target.end_of_file(unit);
        unit.resolve();
        if (!unit.moved() && pass > 1) break;
        if (pass >= 50) { unit.error("the layout did not settle in 50 passes"); break; }
    }
    if (!unit.errors.empty()) return false;
    if (compress) {
        /* one more pass, left unresolved, for the compressor: it moves the labels and the
           fixups of every code section it can lay out in header-based fetch packets. Should
           the pass fail for want of a folded label difference, the object is the one above. */
        Unit settled = unit;
        unit.compressing = true;
        int pass = unit.pass + 1;
        unit.begin_pass(pass);
        target.begin_pass(pass);
        for (size_t i = 0; i < lines.size() && !target.finished(); i++) {
            unit.line = origin[i];
            std::string err;
            if (!split_line(lines[i], tokens, err)) { unit.error(err); continue; }
            if (!tokens.empty()) target.statement(unit, tokens);
        }
        target.end_of_file(unit);
        if (unit.errors.empty()) {
            compress_sections(unit);
            unit.resolve();
        }
        /* asm6x warns from the layout before compression - a scope past 16 bits in the plain
           layout is the warning, whatever the compressed one comes to - and so does this */
        if (!unit.errors.empty()) unit = settled;
        else unit.warnings = settled.warnings;
    }
    if (!unit.dwRows.empty()) build_debug_line(unit);
    if (!unit.dwTags.empty()) {
        /* the variables the compilers name with .dwtag (-g), as text in a section of their own that is not
           loaded: lnk6x carries it into the image as it carries .debug_line, and sim6747 --debug reads it */
        Section s;
        s.name = ".gride.dwtag";
        s.code = false; s.hasCode = false; s.bss = false; s.writable = false; s.alloc = false;
        s.kind = SEC_PROGBITS; s.align = 0; s.dataLast = false; s.dataEnd = 0; s.dataBytes = 0; s.compressed = false; s.codeEnd = 0;
        s.bytes.assign(unit.dwTags.begin(), unit.dwTags.end());
        unit.sections.push_back(s);
    }
    std::string err;
    if (!write_elf(unit, output, err)) { unit.errors.push_back(err); return false; }
    return true;
}
