#pragma once

// **What a generator tells the optimizer** (the design's section 3.1, Target.h): its registers and how values are
// kept in them, what instructions cost, the vector widths and the vector operations it has, which library calls are
// instructions, whether a select is cheap, whether loops are to be unrolled for a pipeliner. The passes ask through
// this and nothing else, so each is written once for every target.
//
// Each generator gives its own (X86_64Lower, Tms6747Lower: subclasses of TargetInfo). Until one does,
// defaultTargetInfo gives a description from the target's ABI as c90 1.33's generators keep it, which the passes and
// the allocator's tests use.

#include "Ir.h"

#include <memory>
#include <string>
#include <vector>

namespace ir {

enum class RegClass : std::uint8_t { Int, Float };

struct PhysReg {
    std::string name;
    RegClass cls = RegClass::Int;
    bool calleeSaved = false;
    bool allocatable = true;     // false: the stack pointer, the frame pointer, a scratch the generator keeps
    int side = 0;                // the C6747's register file: 0 A, 1 B
    int pairHigh = -1;           // an even register's odd partner, which holds the high word of a pair (C6747)
};

class TargetInfo {
public:
    explicit TargetInfo(const DataLayout &dl) : layout(dl) {}
    virtual ~TargetInfo() = default;
    DataLayout layout;
    virtual const char *name() const { return "generic"; }

    // ---- registers (lower/RegAlloc.h) ----
    // Every register the allocator may hand out, and the ones it must know of; indexes into this vector are the
    // register numbers the allocator's results use.
    virtual const std::vector<PhysReg> &registers() const { return regs_; }
    // The class that holds a value of type t: x86-64 keeps f32/f64 in XMM registers, the C6747 everything in A/B.
    virtual RegClass regClass(Type t) const { return t.isFloat() || t.isVector() ? RegClass::Float : RegClass::Int; }
    // Whether t takes an even/odd pair of its class (the C6747's i64 and f64).
    virtual bool needsPair(Type t) const { (void)t; return false; }
    // Registers an instruction leaves with other contents: a call the caller-saved ones; x86's division rax and rdx.
    // A value live across the instruction is not given one of them.
    virtual void clobbers(const Inst &i, std::vector<int> &regs) const;
    // A register an operand or the result is wanted in (an argument's, the return value's, a shift count's): a hint
    // the allocator follows where it can. -1: none. operand -1 asks for the result.
    virtual int preferredRegister(const Inst &i, int operand) const { (void)i; (void)operand; return -1; }

    // ---- the calling convention, as hints (lower/RegAlloc.cpp) ----
    // Where argument k of f arrives, where a call's argument k goes (k counts from Inst::firstArg), and where a value
    // of type t is returned: -1 on the stack or none. The allocator gives these registers to the values where it can,
    // so that an argument stays where it came (no move at the entry), a value computed for a call is computed where
    // the call wants it, and a returned value where the return wants it. Only hints: a wrong one costs a move.
    // The defaults read the convention given with setCallingConvention; a generator with an odder ABI overrides.
    virtual int argumentRegister(const Function &f, unsigned k) const;
    virtual int callArgumentRegister(const Inst &call, unsigned k) const;
    virtual int returnRegister(Type t) const;

    // ---- costs ----
    // Roughly the cycles an instruction takes on its own (the inliner's and if-conversion's measure).
    virtual int cost(const Inst &i) const;
    // Whether a compare leaves flags its branch or select reads: it is then kept just before that one.
    virtual bool comparesSetFlags() const { return false; }
    // Whether a select of type t is cheap (x86 cmov, C6747 predication) - phi-to-select and if-conversion ask.
    virtual bool cheapSelect(Type t) const { (void)t; return true; }
    // The most instructions if-conversion runs on both sides of a branch to remove it.
    virtual int ifConvertLimit() const { return 4; }
    // The most cases a sparse switch tests one after another before Switch.cpp splits it into a balanced tree
    // (x86: a chain predicts better than the first compare of a tree; the C6747 keeps 3).
    virtual int switchChainLimit() const { return 3; }
    // Whether a division of type t by a constant becomes a multiply by its reciprocal (Simplify: a 64-bit multiply
    // and shifts, Granlund and Montgomery's method). Default: 32-bit divisions on a machine of 64-bit registers,
    // where the multiply is one instruction and a divide tens of cycles.
    virtual bool divideByMultiply(Type t) const { return t == i32() && layout.ptrBits == 64; }
    // ... and by the operation that gives the product's high word alone
    virtual bool multipliesHigh() const { return false; }
    // a load beside one that is made anyway - another member of the object read - may be made where the program does not:
    // the machine keeps no memory from it
    virtual bool loadsAhead() const { return false; }
    // The widest switch range (in bits of a mask, 32 or 64; 0 none) that Switch.cpp may test with one shift and
    // mask per destination: `1 << (x - low)` against the cases of each. Default: the register's width.
    virtual int bitTestBits() const { return layout.ptrBits >= 64 ? 64 : 32; }
    // Whether the machine has op on t as one instruction (abs, min, max, sqrt, fabs); if not, Simplify leaves the
    // compare-and-select form.
    virtual bool hasInstruction(Op op, Type t) const;
    // Whether a call of the C library's name is an instruction here: sqrt as Op::Sqrt, fabs as Op::FAbs, abs as
    // Op::Abs. Op::Count_ when it stays a call.
    virtual Op callAsInstruction(const std::string &name, Type t) const;

    // ---- addressing ----
    virtual bool hasScaledIndex() const { return false; }     // x86's [base + index*scale + disp]
    virtual bool hasPostIncrement() const { return false; }   // the C6747's *A4++[n]
    // The largest displacement a load or store of t takes in one instruction.
    virtual std::int64_t maxDisplacement(Type t) const { (void)t; return 0x7fffffff; }

    // ---- vectors and loops (loop/) ----
    virtual int vectorBits() const { return 0; }             // x86 SSE2 128, the C6747's packed 32 or 64
    virtual bool legalVectorOp(Op op, Type t) const { (void)op; (void)t; return false; }
    virtual bool unrollForPipeliner() const { return false; }  // the C6747 at -O2
    virtual int unrollFactor() const { return 1; }
    virtual bool vectorizeAt(int level) const { (void)level; return false; }

protected:
    std::vector<PhysReg> regs_;

    // The convention by register names (of registers()): the integer argument registers in order, the floating ones
    // (none: floating arguments take the integer registers, as the C6747's do), whether argument k takes the k-th
    // register of its class's list whatever the others are (Windows x64) or the next free one of its class (System V,
    // the C6747), and the registers of an integer and a floating result.
    void setCallingConvention(const std::vector<std::string> &ints, const std::vector<std::string> &floats, bool positional,
                              const std::string &intResult, const std::string &floatResult);

private:
    std::vector<int> argInts_, argFloats_;
    bool positional_ = false;
    int intResult_ = -1, floatResult_ = -1;
    int regNamed(const std::string &name) const;
    // the register of the k-th of these argument types
    template <class TypeAt> int argumentIn(unsigned k, unsigned count, TypeAt typeAt) const;
};

// The description for a backend by name (x86_64-windows, x86_64-linux, tms6747, ...): its registers, saved sets and
// argument order as c90 1.33's generators use them.
std::unique_ptr<TargetInfo> defaultTargetInfo(const std::string &backend, const DataLayout &dl);

} // namespace ir
