// AsmWords.hpp - the words of the assembly text that X86.cpp writes and Coff.cpp reads: the registers, the size and
// operator words and the directive words (rows G317, G320).
//
// A C name may be one of these words: a variable cx, a function proc, a variable end. Written as it is, the object
// writer read [cx] as the register cx and "call proc" as the start of a PROC, and took a line that begins with end,
// db or align for a directive. X86.cpp writes such a name between backquotes (`cx`, asmName) and Coff.cpp takes a
// token that holds a backquote for a symbol and drops the quotes (asmUnquoted), wherever a field names a symbol. The
// list is this one, read by both; matching ignores case, as the object writer does. ml64 takes no backquote: a
// listing that holds a quoted name carries an .ERR line (X86Module::finish).
//
// Strict C++98.
#ifndef CPPPARSE_ASMWORDS_HPP
#define CPPPARSE_ASMWORDS_HPP

#include <cctype>
#include <cstddef>
#include <string>

namespace cppparse {

struct AsmRegister { const char* name; int num; int size; };

// the general registers the object writer knows, of every size (r8l..r15l are MASM's other names of r8b..r15b)
inline const AsmRegister* asmRegisters(size_t& count)
{
    static const AsmRegister k[] = {
        {"rax",0,8},{"rcx",1,8},{"rdx",2,8},{"rbx",3,8},{"rsp",4,8},{"rbp",5,8},{"rsi",6,8},{"rdi",7,8},
        {"r8",8,8},{"r9",9,8},{"r10",10,8},{"r11",11,8},{"r12",12,8},{"r13",13,8},{"r14",14,8},{"r15",15,8},
        {"eax",0,4},{"ecx",1,4},{"edx",2,4},{"ebx",3,4},{"esp",4,4},{"ebp",5,4},{"esi",6,4},{"edi",7,4},
        {"r8d",8,4},{"r9d",9,4},{"r10d",10,4},{"r11d",11,4},{"r12d",12,4},{"r13d",13,4},{"r14d",14,4},{"r15d",15,4},
        {"ax",0,2},{"cx",1,2},{"dx",2,2},{"bx",3,2},{"sp",4,2},{"bp",5,2},{"si",6,2},{"di",7,2},
        {"r8w",8,2},{"r9w",9,2},{"r10w",10,2},{"r11w",11,2},{"r12w",12,2},{"r13w",13,2},{"r14w",14,2},{"r15w",15,2},
        {"al",0,1},{"cl",1,1},{"dl",2,1},{"bl",3,1},{"spl",4,1},{"bpl",5,1},{"sil",6,1},{"dil",7,1},
        {"r8b",8,1},{"r9b",9,1},{"r10b",10,1},{"r11b",11,1},{"r12b",12,1},{"r13b",13,1},{"r14b",14,1},{"r15b",15,1},
        {"r8l",8,1},{"r9l",9,1},{"r10l",10,1},{"r11l",11,1},{"r12l",12,1},{"r13l",13,1},{"r14l",14,1},{"r15l",15,1}
    };
    count = sizeof k / sizeof k[0];
    return k;
}

// a register name in lower case: its number and size in bytes
inline bool asmRegister(const std::string& lname, int& num, int& size)
{
    size_t count = 0;
    const AsmRegister* k = asmRegisters(count);
    for (size_t i = 0; i < count; ++i)
        if (lname == k[i].name) { num = k[i].num; size = k[i].size; return true; }
    return false;
}

// xmm and digits only, any number of them (the object writer reads xmm16 as a register it rejects)
inline bool asmXmmName(const std::string& lname)
{
    if (lname.size() < 4 || lname.compare(0, 3, "xmm") != 0) return false;
    for (size_t i = 3; i < lname.size(); ++i) if (!isdigit(static_cast<unsigned char>(lname[i]))) return false;
    return true;
}

// a name the object writer or MASM would read as a register or a word of its own, whatever its case: the registers
// above, xmm<digits>, ah..dh and rip (MASM's), the size and operator words, and the directive words
inline bool asmReserved(const std::string& name)
{
    // first without a copy, as nearly every symbol is no word: a decorated name ('?'), one with '_', '$' or '@', one
    // longer than ten that is not xmm<digits> (every symbol of a unit comes here: release 6.1.68's bench)
    const size_t n = name.size();
    if (n < 2 || !isalpha(static_cast<unsigned char>(name[0]))) return false;
    for (size_t i = 1; i < n; ++i) if (!isalnum(static_cast<unsigned char>(name[i]))) return false;
    if (n > 10 && (tolower(static_cast<unsigned char>(name[0])) != 'x' || tolower(static_cast<unsigned char>(name[1])) != 'm'
                   || tolower(static_cast<unsigned char>(name[2])) != 'm')) return false;
    std::string l(name);
    for (size_t i = 0; i < l.size(); ++i) l[i] = static_cast<char>(tolower(static_cast<unsigned char>(l[i])));
    if (asmXmmName(l)) return true;
    if (l.size() > 10) return false;
    int num = 0, size = 0;
    if (asmRegister(l, num, size)) return true;
    static const char* const kWords[] = {
        "ah", "bh", "ch", "dh", "rip",
        "byte", "word", "dword", "qword", "xmmword", "real4", "real8", "ptr", "offset", "sectionrel", "imagerel", "dup", "flat",
        "db", "dw", "dd", "dq", "label", "align", "proc", "endp", "frame", "public", "extern", "extrn", "end", "option",
        "include", "includelib", "segment", "ends"
    };
    for (size_t i = 0; i < sizeof kWords / sizeof kWords[0]; ++i) if (l == kWords[i]) return true;
    return false;
}

// a symbol as the text writes it: quoted if it is a word of the list
inline std::string asmName(const std::string& name) { return asmReserved(name) ? "`" + name + "`" : name; }

// a symbol as the text gave it, without its quotes (a name derived from a quoted one, "`cx`$default", has them inside)
inline std::string asmUnquoted(const std::string& token)
{
    if (token.find('`') == std::string::npos) return token;
    std::string out;
    for (size_t i = 0; i < token.size(); ++i) if (token[i] != '`') out += token[i];
    return out;
}

} // namespace cppparse

#endif
