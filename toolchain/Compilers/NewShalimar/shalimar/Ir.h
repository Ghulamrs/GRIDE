// Ir.h - 2026-12-23 - G. R. Akhtar
// The intermediate representation: functions of basic blocks whose
// instructions assign each temporary once. Variables are frame slots.
// ISO C++14.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace shalimar {

// What a value is: an int or char, a 64-bit count, a real, an address. An
// address is as wide as the target makes it; every slot has room for any kind.
enum IrKind { IrNone, IrI32, IrI64, IrF64, IrPtr };

// Instructions (t is the destination temporary, a and b argument temporaries):
//   const / fconst      t = immediate
//   bytes               t = the address of the module's byte string [value]
//   loadlocal           t = slot[value]            storelocal    slot[value] = a
//   addrlocal           t = &slot[value]           addrglobal    t = &global[value]
//   loadglobal          t = global[value]          storeglobal   global[value] = a
//   loadmem             t = *a                     storemem      *a = b
//   stack               t = bytes of stack, those that [value] says: numbers that only the back end knows
//   sext                t = a widened to 64 bits   trunc         t = the low 32 bits of a
//   call                t = name(args) or name(args)
//   br                  to block [target]
//   condbr              to [target] when a is not zero, else to [otherwise]
//   ret                 with a, or with nothing
struct IrInst {
    // Of a Stack instruction: the largest frame among the functions called here, what the runtime's first calls
    // need, and all that the target gives a program.
    enum Need { Called, Start, Given };

    enum Op { Const, FConst, Bytes, LoadLocal, StoreLocal, AddrLocal, LoadGlobal, StoreGlobal, AddrGlobal,
              LoadMem, StoreMem, Stack, Sext, Trunc, Call, Br, CondBr, Ret };

    Op               op;
    IrKind           kind;        // of the value made, loaded or stored
    int              dst = -1;    // the temporary assigned, or -1
    std::vector<int> args;
    std::int64_t     value = 0;   // an int constant, a slot, a global, a byte string, a need
    double           real = 0.0;
    std::string      name;        // the function called
    int              target = -1;
    int              otherwise = -1;
    int              file = 0;    // the place in the source, of which line 0 is none
    int              line = 0;

    IrInst(Op operation, IrKind valueKind)
        : op(operation), kind(valueKind) {}

    bool isTerminator() const { return op == Br || op == CondBr || op == Ret; }
};

// What the program calls a value, and declares it to be: for a debugger.
struct IrType {
    enum Scalar { None, Int, Real, Char };

    Scalar scalar;
    int    rank;   // an array's dimensions

    IrType(Scalar typeScalar = None, int typeRank = 0) : scalar(typeScalar), rank(typeRank) {}
    std::string spelling() const;   // as the program writes it: real[][]
};

struct IrVariable {
    std::string name;
    IrType      type;
    int         slot;                  // in the frame, or among the globals
    bool        isReference = false;   // the slot holds the variable's address
};

using IrBlock = std::vector<IrInst>;

struct IrFunction {
    std::string          name;     // the symbol
    std::vector<IrKind>  slots;    // the frame: parameters first, then variables and scratch
    int                  paramCount = 0;
    std::vector<IrKind>  temps;    // the kind of each temporary
    std::vector<IrBlock> blocks;   // blocks[0] is the entry; each ends in a terminator
    IrKind               result;

    std::string             sourceName;   // what the program calls it; empty for the compiler's own
    IrType                  returns;      // its one result; None for no result, or several
    int                     file = 0;
    int                     line = 0;
    std::vector<IrVariable> variables;    // the parameters first

    IrFunction() : result(IrNone) {}
};

struct IrModule {
    std::string              source;
    std::vector<std::string> files;
    std::string              folder;   // what their names start from
    std::vector<IrVariable>  globals;
    int                      globalCount = 0;
    std::vector<std::string> bytes;
    std::vector<IrFunction>  functions;

    std::string text() const;   // a listing, for --ir
};

}
