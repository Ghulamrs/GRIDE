#pragma once

// **c90's mid-level IR** (Setup 1.10.49, the optimizer group's design, section 2): one function at a time, in SSA,
// three-address. Values are typed (i1 i8 i16 i32 i64, ptr, f32 f64, and vectors of them); integers carry no sign - the
// operations that care say which (sdiv/udiv, ashr/lshr, slt/ult, sext/zext). Each instruction lives in one block, in
// an intrusive list; each block ends in exactly one terminator, and a block's phis stand first, their operands in the
// order of the block's predecessors. Every value keeps the list of its uses, so replacing a value by another is one
// call.
//
// The IR is built from the AST (Build.h), checked (verify), printed (print, --dump-ir), transformed by the passes
// of Pipeline.h and lowered by each generator's instruction selector. Memory is reached through load and store of an
// address operand and a constant displacement; frame objects (slots) and globals are values of type ptr, so an alias
// test can find each access's base and offset (analysis/Alias.h).
//
// The code is the project's own: the scheme follows the published descriptions of GIMPLE and of LLVM's IR (much reduced);
// no code of either is copied, translated or paraphrased.

#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include "SmallVec.h"

class Call;          // the AST's call, which a call instruction keeps for its ABI (Ast.h)
struct Program;
class Target;

namespace ir {

// ---- types -------------------------------------------------------------------------------------------------------
enum class Ty : std::uint8_t { Void, I1, I8, I16, I32, I64, Ptr, F32, F64 };

struct Type {
    Ty kind = Ty::Void;
    std::uint8_t lanes = 1;       // more than 1: a vector of that many elements of kind

    Type() {}
    Type(Ty k, int n = 1) : kind(k), lanes(static_cast<std::uint8_t>(n)) {}
    bool operator==(const Type &o) const { return kind == o.kind && lanes == o.lanes; }
    bool operator!=(const Type &o) const { return !(*this == o); }

    bool isVoid() const { return kind == Ty::Void; }
    bool isVector() const { return lanes > 1; }
    bool isInt() const { return kind >= Ty::I1 && kind <= Ty::I64; }       // element kind; see isVector
    bool isPtr() const { return kind == Ty::Ptr; }
    bool isFloat() const { return kind == Ty::F32 || kind == Ty::F64; }
    bool isIntOrPtr() const { return isInt() || isPtr(); }
    bool isScalar() const { return !isVoid() && !isVector(); }
    Type element() const { return Type(kind); }
    // Bits of one element; a pointer's are the target's (Module::ptrBits).
    int bits(int ptrBits) const;
    // Bytes the whole value takes in memory (an i1 takes one).
    int bytes(int ptrBits) const;
};

inline Type voidTy() { return Type(Ty::Void); }
inline Type i1() { return Type(Ty::I1); }
inline Type i8() { return Type(Ty::I8); }
inline Type i16() { return Type(Ty::I16); }
inline Type i32() { return Type(Ty::I32); }
inline Type i64() { return Type(Ty::I64); }
inline Type ptrTy() { return Type(Ty::Ptr); }
inline Type f32() { return Type(Ty::F32); }
inline Type f64() { return Type(Ty::F64); }

std::string typeName(const Type &t);
// The integer type of n bits (1, 8, 16, 32, 64), or void
Type intOfBits(int n);

// ---- opcodes -----------------------------------------------------------------------------------------------------
enum class Op : std::uint8_t {
    // integer arithmetic (both operands and the result of one type; shifts too)
    Add, Sub, Mul, SDiv, UDiv, SRem, URem, Shl, LShr, AShr, And, Or, Xor,
    // floating point
    FAdd, FSub, FMul, FDiv, FNeg,
    // compares (i1 result; the predicate is Inst::pred) and select (cond, if-true, if-false)
    ICmp, FCmp, Select,
    // conversions
    Trunc, ZExt, SExt, FPTrunc, FPExt, SIToFP, UIToFP, FPToSI, FPToUI, PtrToInt, IntToPtr,
    // memory: load [addr + disp], store value to [addr + disp]; ptradd p, n is p + n bytes (n of pointer width)
    Load, Store, PtrAdd,
    // a call: direct when Inst::sym names the callee, else operand 0 is the callee's address; the arguments follow
    Call,
    // SSA: phi (one operand per predecessor of its block, in order); copy (a move, as out of SSA writes them)
    Phi, Copy,
    // intrinsics
    Abs, SMin, SMax, UMin, UMax,
    MulHiS, MulHiU,   // the high word of a 32-bit product: the first operand signed (MulHiS) or not, the second not
    FAbs, Sqrt,
    MemCpy,       // dst, src, byte count (a constant where known); Inst::imm the alignment both share
    MemSet,       // dst, byte (i8), byte count; Inst::imm the alignment
    // vectors: splat (scalar to every lane), extract (vector, lane index const), insert (vector, scalar, lane const)
    Splat, Extract, Insert,
    // where an exception arrives: what the runtime hands over, stored to two objects of the frame (the exception, the selector)
    Landing,
    // terminators; enter closes the entry block of a function with landing pads: target 0 is its code, target k the pad
    // of region k (Function::regions), which only the runtime goes to
    Ret, Br, CondBr, Switch, Enter, Unreachable,
    Count_
};

// Compare predicates. Integer: signed and unsigned orders; floating: C's - ==, <, <=, >, >= false when either side is a
// NaN, != true then.
enum class Pred : std::uint8_t { None, Eq, Ne, Slt, Sle, Sgt, Sge, Ult, Ule, Ugt, Uge, FEq, FNe, FLt, FLe, FGt, FGe };

const char *opName(Op op);
const char *predName(Pred p);
bool isTerminator(Op op);
bool isCommutative(Op op);
bool isBinaryArith(Op op);       // Add..Xor, FAdd..FDiv, SMin..UMax
bool isCast(Op op);              // Trunc..IntToPtr
Pred swapPred(Pred p);           // a < b as b > a
Pred invertPred(Pred p);         // !(a < b) as a >= b (floating: the NaN-aware inverse is not one of C's; None)

class Block;
class Function;
class Inst;

// ---- values ------------------------------------------------------------------------------------------------------
struct Use {
    Inst *user;
    unsigned index;      // which operand of user
};

class Value {
public:
    enum class Kind : std::uint8_t { Inst, Arg, ConstInt, ConstFP, Global, Slot, Undef };

    Value(Kind k, Type t) : kind_(k), type_(t) {}
    virtual ~Value() = default;
    Value(const Value &) = delete;
    Value &operator=(const Value &) = delete;

    Kind kind() const { return kind_; }
    Type type() const { return type_; }
    void setType(Type t) { type_ = t; }
    int id() const { return id_; }
    void setId(int i) { id_ = i; }

    bool isInst() const { return kind_ == Kind::Inst; }
    bool isConst() const { return kind_ == Kind::ConstInt || kind_ == Kind::ConstFP; }
    bool isConstInt() const { return kind_ == Kind::ConstInt; }
    bool isConstFP() const { return kind_ == Kind::ConstFP; }
    bool isUndef() const { return kind_ == Kind::Undef; }
    bool isGlobal() const { return kind_ == Kind::Global; }
    bool isSlot() const { return kind_ == Kind::Slot; }
    bool isArg() const { return kind_ == Kind::Arg; }

    const SmallVec<Use, 2> &uses() const { return uses_; }
    bool hasUses() const { return !uses_.empty(); }
    std::size_t useCount() const { return uses_.size(); }
    // Every use of this value becomes a use of v.
    void replaceAllUsesWith(Value *v);

private:
    friend class Inst;
    Kind kind_;
    Type type_;
    int id_ = -1;
    SmallVec<Use, 2> uses_;
};

// An integer constant: the value sign-extended from its width (a ptr constant is an address, the null pointer 0).
class ConstInt final : public Value {
public:
    ConstInt(Type t, std::int64_t v) : Value(Kind::ConstInt, t), value_(v) {}
    std::int64_t value() const { return value_; }
    std::uint64_t uvalue(int ptrBits) const;      // zero-extended from the width
private:
    std::int64_t value_;
};

// A floating constant (an f32's held as the double it rounds to).
class ConstFP final : public Value {
public:
    ConstFP(Type t, double v) : Value(Kind::ConstFP, t), value_(v) {}
    double value() const { return value_; }
private:
    double value_;
};

// A function's parameter, as it arrives.
class Arg final : public Value {
public:
    Arg(Type t, int index) : Value(Kind::Arg, t), index_(index) {}
    int index() const { return index_; }
private:
    int index_;
};

// The address of a symbol: a global object, a string, or a function.
class Global final : public Value {
public:
    Global(std::string name, bool isFunction) : Value(Kind::Global, ptrTy()), name_(std::move(name)), function_(isFunction) {}
    const std::string &name() const { return name_; }
    bool isFunction() const { return function_; }
private:
    std::string name_;
    bool function_;
};

// The address of one object of the frame: a local that stays in memory (an array, a struct, a scalar whose address
// is taken).
class Slot final : public Value {
public:
    Slot(int index, int size, int align) : Value(Kind::Slot, ptrTy()), index_(index), size_(size), align_(align) {}
    int index() const { return index_; }
    int size() const { return size_; }
    int align() const { return align_; }
    void grow(int size, int align) { if (size > size_) size_ = size; if (align > align_) align_ = align; }
    bool pinned = false;          // read by a landing pad: every write to it counts where a call may throw
    int astOffset = 0;            // the AST's frame offset of the object (Var::offset), 0 for one made here
    std::string name;             // the C name, for the printer
private:
    int index_, size_, align_;
};

class Undef final : public Value {
public:
    explicit Undef(Type t) : Value(Kind::Undef, t) {}
};

// ---- instructions ------------------------------------------------------------------------------------------------
class Inst final : public Value {
public:
    Inst(Op op, Type t) : Value(Kind::Inst, t), op_(op) {}
    ~Inst() override;

    Op op() const { return op_; }
    Pred pred() const { return pred_; }
    void setPred(Pred p) { pred_ = p; }
    Block *parent() const { return parent_; }
    Inst *next() const { return next_; }
    Inst *prev() const { return prev_; }
    bool isTerminator() const { return ir::isTerminator(op_); }
    bool isPhi() const { return op_ == Op::Phi; }
    bool erased() const { return erased_; }

    // operands
    unsigned numOps() const { return static_cast<unsigned>(ops_.size()); }
    Value *op(unsigned i) const { return ops_[i]; }
    const SmallVec<Value *, 3> &ops() const { return ops_; }
    void addOp(Value *v);
    void setOp(unsigned i, Value *v);
    void removeOp(unsigned i);           // the later operands move down one
    void dropOps();                      // every operand let go (before erasing)

    // successors (terminators): br [0]; condbr [true, false]; switch [default, case 0, case 1, ...]
    unsigned numTargets() const { return static_cast<unsigned>(targets_.size()); }
    Block *target(unsigned i) const { return targets_[i]; }
    const SmallVec<Block *, 2> &targets() const { return targets_; }
    // The successor list alone: the blocks' predecessor lists are the caller's to keep in step (the edge helpers
    // below do both).
    void setTarget(unsigned i, Block *b) { targets_[i] = b; }
    void addTarget(Block *b) { targets_.push_back(b); }
    void removeTarget(unsigned i) { targets_.erase(targets_.begin() + i); }

    // what each kind carries
    std::int64_t imm = 0;                // load/store: displacement; memcpy/memset: alignment
    Type memType;                        // load: the type read (== type()); store: the type written
    std::string sym;                     // call: the callee's name when direct
    std::vector<std::int64_t> caseValues;    // switch: one per target after the default
    const ::Call *astCall = nullptr;     // call: the AST's call, for the ABI (named arguments, C types)
    bool tail = false;                   // call: in tail position, marked by TailRec
    int region = 0;                      // call: where an exception out of it goes, one of Function::regions; 0 the caller
    // A call's arguments start after the callee operand of an indirect call.
    unsigned firstArg() const { return sym.empty() ? 1u : 0u; }
    bool isIndirectCall() const { return op_ == Op::Call && sym.empty(); }

    // what the passes ask
    bool hasSideEffects() const;         // store, call, memcpy, memset, terminators
    bool readsMemory() const;            // load, call, memcpy
    bool writesMemory() const;           // store, call, memcpy, memset
    bool mayTrap() const;                // a division whose divisor is not a known non-zero constant (and -1 for signed)
    bool isPure() const;                 // neither effects nor memory nor a trap: removable when unused, movable

private:
    friend class Block;
    friend class Function;
    Op op_;
    Pred pred_ = Pred::None;
    Block *parent_ = nullptr;
    Inst *prev_ = nullptr, *next_ = nullptr;
    bool erased_ = false;
    SmallVec<Value *, 3> ops_;
    SmallVec<unsigned, 3> usePos_;       // where each operand's Use stands in that value's list
    SmallVec<Block *, 2> targets_;
};

// ---- blocks ------------------------------------------------------------------------------------------------------
class Block {
public:
    explicit Block(Function *f, int id) : parent_(f), id_(id) {}
    Function *parent() const { return parent_; }
    int id() const { return id_; }
    void setId(int id) { id_ = id; }

    Inst *first() const { return first_; }
    Inst *last() const { return last_; }
    bool empty() const { return first_ == nullptr; }
    Inst *terminator() const { return last_ != nullptr && last_->isTerminator() ? last_ : nullptr; }
    Inst *firstNonPhi() const;
    std::size_t size() const;

    void append(Inst *i);
    void insertBefore(Inst *i, Inst *before);   // before null: at the end
    void insertAfter(Inst *i, Inst *after);
    void unlink(Inst *i);                       // taken out of the list, operands kept

    const SmallVec<Block *, 2> &preds() const { return preds_; }
    unsigned numPreds() const { return static_cast<unsigned>(preds_.size()); }
    int predIndex(const Block *p) const;        // the first, -1 if none
    std::vector<Block *> succs() const;
    // The edge from preds()[i] is gone: the predecessor and each phi's operand i removed.
    void removePred(unsigned i);
    // A new predecessor at the end; each phi needs an operand for it (Inst::addOp), which the caller gives.
    void addPred(Block *p) { preds_.push_back(p); }
    void replacePred(unsigned i, Block *p) { preds_[i] = p; }
    std::vector<Inst *> phis() const;

    // Braun et al.'s construction: a block is sealed when every predecessor it will have is known.
    bool sealed = false;
    // free for a pass (numbering, marks)
    int mark = 0;
    int order = -1;

private:
    friend class Inst;
    Function *parent_;
    int id_;
    Inst *first_ = nullptr, *last_ = nullptr;
    SmallVec<Block *, 2> preds_;
};

// ---- functions and the unit --------------------------------------------------------------------------------------
// **The order of a table that is walked: as its keys were made.** By address, the code written would change with where
// the compiler was loaded.
struct InOrder {
    bool operator()(const Slot *a, const Slot *b) const { return a->index() < b->index(); }
    bool operator()(const Inst *a, const Inst *b) const { return a->id() < b->id(); }
    bool operator()(const Block *a, const Block *b) const { return a->id() < b->id(); }
    template <class A, class B> bool operator()(const std::pair<A *, B> &a, const std::pair<A *, B> &b) const {
        return a.first != b.first ? (*this)(a.first, b.first) : a.second < b.second;
    }
    template <class A> bool operator()(const std::pair<A *, Block *> &a, const std::pair<A *, Block *> &b) const {
        return a.first != b.first ? (*this)(a.first, b.first) : (*this)(a.second, b.second);
    }
};

class Module;

class Function {
public:
    Function(Module *m, std::string name, Type ret) : module_(m), name_(std::move(name)), ret_(ret) {}
    ~Function();
    Function(const Function &) = delete;
    Function &operator=(const Function &) = delete;

    Module *module() const { return module_; }
    const std::string &name() const { return name_; }
    Type returnType() const { return ret_; }
    bool isStatic = false;
    bool isVariadic = false;
    const void *ast = nullptr;           // the AST's ::Function it was built from

    // parameters
    Arg *addArg(Type t);
    const std::vector<Arg *> &args() const { return args_; }

    // blocks, entry first; the vector's order is the layout order
    Block *newBlock();
    Block *entry() const { return blocks_.empty() ? nullptr : blocks_.front().get(); }
    std::size_t numBlocks() const { return blocks_.size(); }
    int maxBlockId() const { return nextBlock_; }      // every block id is below it
    Block *block(std::size_t i) const { return blocks_[i].get(); }
    std::vector<Block *> blockList() const;
    // A block with no predecessor taken out: its instructions erased (their uses must be gone or be in it), every
    // successor edge removed.
    void eraseBlock(Block *b);
    // Blocks in this order from now on (every block once; the entry first).
    void reorderBlocks(const std::vector<Block *> &order);
    void moveBlockAfter(Block *b, Block *after);

    // instructions: made here, placed by the caller (Block::append, insertBefore)
    Inst *newInst(Op op, Type t);
    // Taken out of its block, operands let go, and kept dead until the function is freed; it must have no uses.
    void erase(Inst *i);

    // constants and addresses, one value each per function
    Value *constInt(Type t, std::int64_t v);
    Value *constFP(Type t, double v);
    Value *boolConst(bool b) { return constInt(i1(), b ? 1 : 0); }
    Value *undef(Type t);
    Global *global(const std::string &name, bool isFunction);
    Slot *newSlot(int size, int align);
    const std::vector<Slot *> &slots() const { return slots_; }

    // Value numbers for the printer and for maps sized by them: every live value gets 0..n-1 in block order.
    int renumber();
    int maxId() const { return nextId_; }
    std::size_t instCount() const;

    // what the pipeline keeps per function
    bool changed = false;

    // A stretch of the program whose exceptions go to one pad: the types it names in the call-site table, by selector.
    struct Region {
        std::vector<std::string> types;
        std::vector<int> indices;
        bool cleanup = false, terminate = false;
        bool handsOver = false;           // its pad, or one inside it, goes on to another by a jump
        std::vector<int> around;          // the regions it stands in, innermost first
    };
    std::vector<Region> regions;          // region k is regions[k - 1]
    bool hasPads() const { return !regions.empty(); }

private:
    Module *module_;
    std::string name_;
    Type ret_;
    std::vector<Arg *> args_;
    std::vector<std::unique_ptr<Block> > blocks_;
    std::vector<std::unique_ptr<Block> > dead_;         // erased blocks, freed with the function
    // Every value made here, live or dead, lives in the function's own arena (chunks of memory handed out in turn
    // and freed together with the function), so that making one is no heap allocation of its own.
    std::vector<Value *> values_;
    std::vector<std::unique_ptr<unsigned char[]> > chunks_;
    unsigned char *free_ = nullptr;
    std::size_t left_ = 0;
    std::vector<Slot *> slots_;
    // the constants and undefs, one each: an open hash table of the values (constKey says what each is)
    std::vector<Value *> consts_;
    std::size_t constCount_ = 0;
    std::map<std::string, Global *> globals_;
    int nextBlock_ = 0;
    int nextId_ = 0;
    void *allocate(std::size_t bytes);
    template <class T, class... A> T *make(A &&...a) {
        T *v = new (allocate(sizeof(T))) T(static_cast<A &&>(a)...);
        v->setId(nextId_++);
        values_.push_back(v);
        return v;
    }
    Value *findConst(std::uint64_t key, Type t, std::uint64_t bits, Value::Kind kind);
    void addConst(std::uint64_t key, Value *v);
};

// What the IR knows of the machine it is built for: sizes alone. The rest is Target.h's.
struct DataLayout {
    int ptrBits = 64;
    int intBits = 32, longBits = 64;
    bool charSigned = true;
};

class Module {
public:
    Module(const DataLayout &dl) : layout(dl) {}
    DataLayout layout;
    const Program *program = nullptr;
    std::vector<std::unique_ptr<Function> > functions;
    // By name, through an index made again whenever the list has changed size (functions are added, not removed).
    Function *find(const std::string &name) const;
    Function *add(std::unique_ptr<Function> f);
    // Functions of the unit the IR declined, and why (Declines.h): kept on the walker's path.
    std::map<std::string, std::string> declined;
    // The program's string literals of one byte a character, by label: what a load from one gives is known.
    std::unordered_map<std::string, const std::string *> texts;
    // The unit's own scalars whose address nothing takes: no pointer reaches one.
    std::set<std::string> enclosed;
    bool isEnclosed(const Value *v) const { return !enclosed.empty() && v->isGlobal() && enclosed.count(static_cast<const Global *>(v)->name()) != 0; }
    int ptrBits() const { return layout.ptrBits; }
    Type intPtrType() const { return intOfBits(layout.ptrBits); }

private:
    mutable std::unordered_map<std::string, Function *> byName_;
};

// ---- editing the CFG ---------------------------------------------------------------------------------------------
// Each keeps successor lists, predecessor lists and phi operands in step; a phi of a block that gains a predecessor
// gets the operand given (null: the caller adds it).
// b's terminator becomes term (the old one erased); no edge changes - the new terminator must name the same
// successors with the same multiplicity, or the caller mends the edges itself.
void replaceTerminator(Block *b, Inst *term);
// The edge to b's terminator's target i is gone: the target loses that predecessor and its phis their operand.
void removeEdge(Block *b, unsigned targetIndex);
// The edge to target i now goes to to: the old target loses it (and its phis an operand); to gains b as a
// predecessor, each of its phis the operand phiValue gives (phiValue null: none is added).
void redirectEdge(Block *b, unsigned targetIndex, Block *to,
                  const std::function<Value *(Inst *phi)> &phiValue = std::function<Value *(Inst *)>());
// A new block on the edge from b's target i: b -> mid -> old target; the old target's phis keep their values, now
// for mid. Returns mid.
Block *splitEdge(Block *b, unsigned targetIndex);
// Blocks reachable from the entry, in reverse post-order.
std::vector<Block *> reversePostOrder(const Function &f);
// Blocks no path from the entry reaches are erased (their phi operands in reachable blocks with them). Whether any was.
bool removeUnreachable(Function &f);

// ---- checking and printing ---------------------------------------------------------------------------------------
// Whether f is well formed: types of every operand, one terminator closing each block, phis first and one operand
// per predecessor, edges agreeing with the predecessor lists, each use of an instruction dominated by its definition
// (in a reachable block), every use recorded. On a fault, what it is in *why.
bool verify(const Function &f, std::string *why);
void print(std::ostream &os, const Function &f);
void print(std::ostream &os, const Module &m);
std::string valueName(const Value *v);     // %12, 42, 1.5, @name, $slot3, undef

// The value of a constant as the given type's width keeps it: sign-extended from bits (an i1 is 0 or 1).
std::int64_t normalize(std::int64_t v, int bits);

} // namespace ir
