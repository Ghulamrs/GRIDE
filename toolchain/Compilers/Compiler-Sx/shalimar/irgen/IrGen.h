// IrGen.h - 2026-12-23 - G. R. Akhtar
// From the checked syntax tree to the intermediate representation. What the
// language does to arrays, text, numbers and the console becomes runtime calls.
// ISO C++14.
#pragma once

#include "Ast.h"
#include "Ir.h"
#include "Keeping.h"
#include "Source.h"
#include "Target.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace shalimar {

// What emits code never stands twice among the arguments of one call: C++ leaves their order to the compiler
// that builds this one, and the program made would depend on it.
class IrGen {
public:
    // A target that is not hosted has no files, so no prelude, and its own names for a few library functions.
    explicit IrGen(const Target& target);

    void run(Program& program, const Source& source, IrModule& module);

private:
    struct Loop {
        int breakTo;
        int continueTo;
        Loop(int breakBlock, int continueBlock) : breakTo(breakBlock), continueTo(continueBlock) {}
    };

    const Source*                lines_ = nullptr;
    IrModule*                    module_ = nullptr;
    IrFunction*                  fn_ = nullptr;
    int                          kept_ = 0;                // text literals the runtime keeps, so far
    int                          line_ = 0;                // of the statement or condition being built
    const Function*              source_ = nullptr;        // 0 while the globals' initializer is built
    int                          block_ = 0;
    int                          exit_ = 0;
    int                          resultSlot_ = -1;
    int                          outBase_ = -1;            // the slots holding the pointers to a function's several outputs
    bool                         checksGlobals_ = false;   // the globals' initializer can reach this function
    bool                         isHosted_;
    std::map<const Symbol*, int> slots_;
    std::map<std::pair<std::string, const Type*>, int> named_;   // the slots of the function's variables, by name and type
    std::vector<Loop>            loops_;
    std::set<std::string>        initializerReaches_;
    Keeping                      keeping_;
    std::map<int, int>           joined_;                  // the slots a join hands its texts over in, by their number
    std::set<int>                owned_;                   // the slots whose arrays the function gives back
    std::vector<int>             lent_;                    // the room the statement in hand works its matrices out in
    std::map<int, std::vector<int>> spare_;                // room that earlier statements have done with, by its size
    std::set<const Symbol*>      handed_;                  // the matrices given by value: their slots hold where the copy is

    // IrGen.cpp: functions, and the instructions' builders
    void nameFiles();
    void findInitializerReach(const Program& program);
    void begin(const std::string& name);
    void clearOwned(IrBlock::size_type at);
    void function(const Function& function);
    void initializer(const Program& program);

    int     temp(IrKind kind);
    int     slot(IrKind kind, int count = 1);
    int     newBlock();
    void    enter(int block);
    IrInst& emit(IrInst::Op op, IrKind kind);
    int     define(IrInst::Op op, IrKind kind, std::int64_t value = 0);
    void    jump(int block);
    void    branch(int condition, int then, int otherwise);

    int  constant(std::int64_t value) { return define(IrInst::Const, IrI32, value); }
    int  stack(IrInst::Need need) { return define(IrInst::Stack, IrI32, need); }
    int  noArray() { return define(IrInst::Const, IrPtr); }
    int  real(double value);
    int  bytes(const std::string& text);
    int  loadLocal(IrKind kind, int slot) { return define(IrInst::LoadLocal, kind, slot); }
    void storeLocal(IrKind kind, int slot, int value);
    int  addressOf(int slot) { return define(IrInst::AddrLocal, IrPtr, slot); }
    int  reference(const Symbol& symbol);
    int  widen(int value) { return unary(IrInst::Sext, IrI64, value); }
    int  narrow(int value) { return unary(IrInst::Trunc, IrI32, value); }
    int  unary(IrInst::Op op, IrKind kind, int value);
    int  makeArray(int elementCode, int rank, int extents);
    int  call(const std::string& name, IrKind kind, const std::vector<int>& args);
    int  call(const std::string& name, IrKind kind, int a = -1, int b = -1, int c = -1);

    int  slotOf(const Symbol& symbol);
    void describe(const Symbol& symbol, int slot);
    int  read(const Symbol& symbol);
    void write(const Symbol& symbol, int value);

    // IrGenExpr.cpp
    int value(Expr& node);
    int condition(Expr& node);
    int variable(Expr& node);
    int literal(Expr& node);
    int blankRow(const Type* type, int written);
    int binary(Expr& node);
    std::vector<int> makeParts(const std::vector<Expr*>& parts);
    void join(int into, int first, const std::vector<Expr*>& parts, const std::vector<int>& made);
    int convert(int value, const Type* from, const Type* to);
    int libraryCall(Expr& node);
    std::string library(const std::string& cName) const;
    std::string foreignOrOwn(const Prototype& proto) const;
    int userCall(Expr& node, int& outputs);
    int element(const Type* type, int base, int index);
    void setElement(const Type* type, int base, int index, int value);

    // IrGenMatrix.cpp
    int  matrixRoom(const Type* type);
    void giveBackRoom(std::vector<int>::size_type from);
    void matrixCopy(int into, int from, const Type* type);
    int  matrixAddress(const Symbol& symbol, bool isBeingMade = false);
    int  matrixPlace(Expr& node);
    int  matrixOperand(Expr& node, const Expr* later);
    int  matrixKept(Expr& node, int found);
    int  matrixList(Expr& list);
    int  matrixValue(Expr& node);
    int  matrixBinary(Expr& node);
    int  matrixUnary(Expr& node);
    int  matrixCast(Expr& node);
    int  matrixMethod(Expr& node);
    int  matrixScalar(Expr& node);
    int  matrixDim(Expr& node);
    void matrixDeclare(Stmt& node);
    void matrixAssign(Stmt& node);
    void matrixCompound(Stmt& node);
    void matrixPrint(Expr& item);

    // IrGenStmt.cpp
    void statement(Stmt& node);
    void at(int line, const char* teller);
    int  reading(Expr& node);
    void replace(const Type* type, int base, int index, Expr& given);
    void fitting(const Expr& node, int given, int array);
    void spent(const Expr& node, int text, bool made = false);
    void renew(const Symbol& symbol);
    void block(Block& body);
    void declare(Stmt& node);
    void assign(Stmt& node);
    void compoundAssign(Stmt& node);
    void multiAssign(Stmt& node);
    void print(Stmt& node);
    void branches(Stmt& node);
    void whileLoop(Stmt& node);
    void intLoop(Stmt& node);
    void realLoop(Stmt& node);
    void returns(Stmt& node);
    void loopBody(Stmt& node, int continueTo, int done);
};

IrType      typeOf(const Type* type);
IrKind      kindOf(const Type* type);
std::string symbolOf(const std::string& function);
bool        handsBack(const Prototype& proto);   // its outputs go through addresses: several, or a matrix
int         slotsOf(const Type* type);           // what a value of the type takes in a frame or among the globals

}
