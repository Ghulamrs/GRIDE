// Keeping.h - 2026-12-27 - G. R. Akhtar
// Which arrays a function may give back when it returns: those that nothing else can still hold. Rows of
// numbers are shared, so an array may live on as a row of a table, here or in a function it was passed to.
// ISO C++14.
#pragma once

#include "Ast.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace shalimar {

class Keeping {
public:
    // Over the functions that are compiled: where there are no files, the prelude's are left out.
    void find(const Program& program, bool hasPrelude);

    // Whether what the variable holds, or a row of it, may be held elsewhere too. Variables of one name and
    // type share a place in the frame, and so the answer.
    bool isKept(const Function& function, const Symbol& symbol) const;

    // Whether the function called may hold on to the array given for an input.
    bool keepsInput(const Expr& call, std::vector<Expr*>::size_type input) const;

private:
    using Name = std::pair<std::string, const Type*>;

    struct Passed {            // a variable, or a row of it, given to a function of the program
        const Function* to;
        std::vector<Expr*>::size_type input;
        const Function* from;
        Name name;
    };

    std::map<const Prototype*, const Function*>       functions_;
    std::map<const Function*, std::set<Name>>         kept_;
    std::vector<Passed>                               passed_;

    static Name nameOf(const Symbol& symbol) { return Name(symbol.name, symbol.type); }

    void block(const Function& function, const Block& body);
    void statement(const Function& function, const Stmt& node);
    void expression(const Function& function, const Expr* node);
    void keep(const Function& function, const Expr& node);
    static void holders(const Expr& node, std::vector<const Symbol*>& found);
};

// A row of text, or of rows of text, keeps the room its table was declared with: what is assigned is copied into it and cut
// to fit, as into any text. A row of numbers is replaced by the array assigned, and so shared with it.
// readall, which gives a row the whole of a line however long, replaces too.
bool keepsRoom(const Type* row, const Function* function);

// A list in braces that holds no array of the program's, but only what was made for it.
bool isNew(const Expr& node);

}
