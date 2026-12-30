// EhEmitter.hpp - the interface the exception models write assembly through.
//
// The classes of this folder know which runtime entry a model calls and in what order; where a value is (a register, a
// frame slot) is the code generator's knowledge. X86.cpp's function emitter implements this interface and hands the
// operands over as text.
//
// Strict C++98.
#ifndef CPPPARSE_EHEMITTER_HPP
#define CPPPARSE_EHEMITTER_HPP

#include "AsmWords.hpp"

#include <string>

namespace cppparse {

// The name of a label inside a function or a thunk: its symbol, '@', and a tag ("B12", "exit", "T3"). No identifier of
// a program contains '@' and no decorated name ends in '@' and such a tag, so a label never meets another symbol's name
// (row G316: "f_exit" was the label of f's exit and could be a C function's name as well). Every local label of the
// back end and of the exception models is made here. A symbol the text quotes (`cx`, a C name that is a word of the
// assembly text: backend\AsmWords.hpp) gives its labels without the quotes: cx@B0 is no such word.
inline std::string localLabel(const std::string& symbol, const std::string& tag) { return asmUnquoted(symbol) + "@" + tag; }

class EhEmitter {
public:
    virtual ~EhEmitter() {}
    virtual void        ehLine(const std::string& instruction) = 0;    // one instruction of the function being emitted
    virtual void        ehText(const std::string& text) = 0;           // text as it is: a label's line, a ";@" line for the object writer
    virtual void        ehExtern(const std::string& symbol) = 0;       // the module refers to this external symbol
    virtual std::string ehString(const std::string& quoted) = 0;       // the label of a string literal (given with its quotes)
};

} // namespace cppparse

#endif
