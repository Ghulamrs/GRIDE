#include "Build.h"
#include "Declines.h"
#include "FlatMap.h"

#include "../Ast.h"
#include "../Type.h"
#include "../backend/Walker.h"

#include <algorithm>
#include <cstring>
#include <unordered_map>

std::vector<bool> classifyEightbytes(const Type *t, const Target &target);     // X86_64Linux.cpp

namespace ir {

namespace {

// ---- what the IR makes of the C types ----------------------------------------------------------------------------
// The IR type that holds a value of C type t: void for void, for an aggregate (kept in memory) and for a long double
// the x87 unit keeps.
Type irTypeOf(const ::Type *t, const ::Target &target) {
    if (t == nullptr || t->isVoid()) return voidTy();
    if (t->isPointer() || t->isArray() || t->isFunction() || t->isReference() || t->isNullPtr()) return ptrTy();
    if (t->isInteger()) return intOfBits(target.sizeOf(t->kind()) * 8);
    if (t->isFloating()) {
        const int size = target.sizeOf(t->kind());
        if (size == 4) return f32();
        if (size == 8) return f64();
    }
    return voidTy();
}

bool isAggregate(const ::Type *t) { return t != nullptr && (t->isStructOrUnion() || t->isArray()); }

bool returnsTwice(const std::string &name) {
    std::size_t at = 0;
    while (at < 2 && at < name.size() && name[at] == '_') at++;
    static const char *const kNames[] = { "setjmp", "setjmpex", "sigsetjmp", "savectx", "vfork", "getcontext" };
    for (const char *k : kNames)
        if (name.compare(at, std::string::npos, k) == 0) return true;
    return false;
}

// ---- the walk before the build: what the body does with each local, and whether the IR takes it ----------------
struct LocalFacts {
    bool pinned = false;
    Type type;                // the IR type every mention of it agrees on
    const ::Type *ctype = nullptr;
    std::string name;
    bool addressed = false;   // its address is formed, or it is an aggregate, or two kinds of variable share it
    int size = 0, align = 1;  // the largest object seen on the slot
};

// **How a class travels**: in one register, whose type this is - void where it takes two, or none, or memory.
Type wordOf(const ::Type *t, const ::Target &target) {
    const int size = t->isComplete() ? t->size(target) : 0;
    const Type whole = size == 1 || size == 2 || size == 4 || size == 8 ? intOfBits(size * 8) : voidTy();
    if (target.microsoftNames()) return whole;
    // the C6000's: a word in A4, an aligned pair of them in A5:A4
    if (target.sizeOf(Kind::Pointer) != 8)
        return size == 8 && t->align(target) >= 4 ? f64() : size <= 4 && t->align(target) >= size ? whole : voidTy();
    if (size < 1 || size > 8) return voidTy();
    const std::vector<bool> lanes = classifyEightbytes(t, target);
    if (lanes.size() != 1) return voidTy();
    return !lanes[0] ? whole : size == 8 ? f64() : size == 4 ? f32() : voidTy();
}

// Whether a function's landing pads are written from the IR for this target.
bool padsHere(const ::Target &target) { return !target.microsoftNames(); }

// Whether a class given goes as the address of a copy the caller makes (the C6000's, over eight bytes).
bool byCopy(const ::Type *t, const ::Target &target) {
    return target.sizeOf(Kind::Pointer) != 8 && t->isStructOrUnion() && t->size(target) > 8 && !t->nonTrivialCopy() && !t->hasDestructor();
}

// The type a byte or a half travels as between functions: the C6000's caller, and its callee, extend it to a word.
Type carried(Type t, const ::Target &target) {
    return target.sizeOf(Kind::Pointer) != 8 && t.isInt() && !t.isVector() && t.bits(32) < 32 ? i32() : t;
}

// Whether a class returned goes where a hidden pointer says, and that pointer is an argument like the others.
bool byPointer(const ::Type *t, bool hasThis, const ::Target &target) {
    if (t->nonTrivialCopy() || t->hasDestructor()) return true;
    if (target.sizeOf(Kind::Pointer) != 8) return false;
    const int size = t->size(target);
    if (target.microsoftNames()) return hasThis || !(size == 1 || size == 2 || size == 4 || size == 8);
    return size > 16;
}

class Scan final : public ::Visitor {
public:
    Scan(const ::Target &t, bool quiet) : target_(t), quiet_(quiet) {}
    std::set<std::string> opened;               // the globals whose address is taken
    bool unseen = false;                        // a part of the body the walk does not go into
    bool pads = false;                          // a landing pad to be made
    // An offset inside a larger object of the frame -> that object's, and how far into it.
    std::map<int, std::pair<int, int> > within;
    void settle(const ::Function &fn) {
        for (const std::pair<const int, int> &o : fn.frameObjects()) {
            const std::map<int, LocalFacts>::iterator l = locals.find(o.first);
            if (l != locals.end() && l->second.addressed) l->second.size = std::max(l->second.size, o.second);
        }
        // the ones nearest the frame's top first: a home may lie in a home of its own, and holds all that lies in it
        std::set<int> all;
        for (const std::pair<const int, LocalFacts> &l : locals) all.insert(l.first);
        while (!all.empty()) {
            const int at = *all.begin();
            all.erase(all.begin());
            int home = at, size = locals[at].size;
            for (const std::pair<const int, int> &o : fn.frameObjects())
                if (o.first > at && o.first - at < o.second && o.second > size) { home = o.first; size = o.second; }
            if (home == at) continue;
            within[at] = std::make_pair(home, home - at);
            const LocalFacts part = locals[at];
            locals[at].addressed = true;
            LocalFacts &l = locals[home];
            l.addressed = true;
            l.pinned = l.pinned || part.pinned;
            l.size = std::max(l.size, std::max(size, home - at + part.size));
            l.align = std::max(l.align, part.align);
            all.insert(home);
        }
    }
    std::map<int, LocalFacts> locals;
    const char *decline = nullptr;

    void visit(const Num &n) override { checkType(n.type()); }
    void visit(const Var &n) override { checkType(n.type()); note(n); }
    void visit(const StrLit &) override {}
    void visit(const VaStart &) override { refuse("va_start"); }
    void visit(const VaArg &) override { refuse("va_arg"); }
    void visit(const Assign &n) override {
        checkType(n.type());
        const Var *v = dynamic_cast<const Var *>(&n.target());
        if (v != nullptr && v->isLocal()) note(*v); else address(n.target());
        n.value().accept(*this);
    }
    void visit(const Unary &n) override {
        checkType(n.type());
        if (n.op() == '&') {
            const Var *v = dynamic_cast<const Var *>(&n.operand());
            if (v != nullptr && !v->isLocal()) opened.insert(v->symbol());
            address(n.operand());
        } else n.operand().accept(*this);
    }
    void visit(const Binary &n) override {
        // a long chain of one operator down its left side, as `a + a + ... + a`, walked without recursion
        const Binary *at = &n;
        SmallVec<const Binary *, 8> spine;
        for (;;) {
            spine.push_back(at);
            const Binary *l = dynamic_cast<const Binary *>(&at->lhs());
            if (l == nullptr) break;
            at = l;
        }
        spine.back()->lhs().accept(*this);
        for (std::size_t i = spine.size(); i-- > 0;) {
            checkType(spine[i]->type());
            spine[i]->rhs().accept(*this);
        }
    }
    void visit(const Postfix &n) override {
        checkType(n.type());
        const Var *v = dynamic_cast<const Var *>(&n.target());
        if (v != nullptr && v->isLocal()) note(*v); else address(n.target());
    }
    void visit(const Call &n) override {
        if (n.isAlloca()) refuse("alloca");
        if (n.isAsm()) { unseen = true; refuse("asm"); }
        if (n.callee() == nullptr && returnsTwice(n.name())) refuse("setjmp");
        if (n.type() != nullptr && n.type()->isStructOrUnion()) {
            if (n.resultSlot() == 0 || (!byPointer(n.type(), n.hasThis(), target_) && wordOf(n.type(), target_).isVoid()))
                refuse("a struct returned by value");
            LocalFacts &l = locals[n.resultSlot()];
            mention(l, n.type());
            l.addressed = true;
        }
        checkType(n.type());
        if (n.callee() != nullptr) n.callee()->accept(*this);
        for (std::size_t k = 0; k < n.args().size(); k++) {
            const ExprPtr &a = n.args()[k];
            if (a->type() != nullptr && a->type()->isStructOrUnion() && wordOf(a->type(), target_).isVoid()) {
                if (byCopy(a->type(), target_) && n.argSlot(k) != 0) {
                    LocalFacts &l = locals[n.argSlot(k)];
                    mention(l, a->type());
                    l.addressed = true;
                } else refuse("a struct passed by value");
            }
            a->accept(*this);
        }
    }
    void visit(const Cast &n) override { checkType(n.type()); n.value().accept(*this); }
    void visit(const MemberAccess &n) override {
        if (n.isBitField()) refuse("a bit-field");
        checkType(n.type());
        address(n.object());
    }
    void visit(const Comma &n) override { n.left().accept(*this); n.right().accept(*this); }
    void visit(const Conditional &n) override {
        checkType(n.type());
        n.cond().accept(*this); n.thenArm().accept(*this); n.elseArm().accept(*this);
    }
    void visit(const ExprStmt &n) override { n.expr().accept(*this); }
    void visit(const Return &n) override { if (n.hasValue()) n.value().accept(*this); }
    void visit(const ::Block &n) override { for (const StmtPtr &s : n.body()) s->accept(*this); }
    void visit(const If &n) override { n.cond().accept(*this); n.thenArm().accept(*this); if (n.elseArm()) n.elseArm()->accept(*this); }
    void visit(const While &n) override { n.cond().accept(*this); n.body().accept(*this); }
    void visit(const For &n) override {
        if (n.init()) n.init()->accept(*this);
        if (n.cond()) n.cond()->accept(*this);
        if (n.step()) n.step()->accept(*this);
        n.body().accept(*this);
    }
    void visit(const DoWhile &n) override { n.body().accept(*this); n.cond().accept(*this); }
    void visit(const Switch &n) override { n.cond().accept(*this); n.body().accept(*this); }
    void visit(const Case &n) override { n.body().accept(*this); }
    void visit(const Goto &) override {}
    void visit(const Label &n) override { n.body().accept(*this); }
    void visit(const Break &) override {}
    void visit(const Continue &) override {}
    void visit(const FuncletLeave &) override { refuse("a funclet"); }
    // What cannot be thrown needs no pad: the statements alone.
    void visit(const Try &n) override {
        for (const StmtPtr &s : n.body()) s->accept(*this);
        if (quiet_) return;
        if (!n.hasPad() || !padsHere(target_)) { unseen = true; refuse("exceptions"); return; }
        pads = true;
        inPad_++;
        for (const int slot : { n.pointerSlot(), n.selectorSlot() }) {
            LocalFacts &l = locals[slot];
            l.addressed = l.pinned = true;
            l.size = std::max(l.size, target_.sizeOf(Kind::Pointer));
            l.align = std::max(l.align, target_.sizeOf(Kind::Pointer));
        }
        n.pad().accept(*this);
        inPad_--;
    }

    void param(const Param &p) {
        LocalFacts &l = locals[p.offset];
        mention(l, p.type);
    }

private:
    const ::Target &target_;
    const bool quiet_;
    int inPad_ = 0;

    void refuse(const char *why) { if (decline == nullptr) decline = why; }
    void checkType(const ::Type *t) {
        if (t == nullptr || t->isVoid() || isAggregate(t) || !irTypeOf(t, target_).isVoid()) return;
        refuse(t->isFloating() ? "long double in the x87 unit" : "a type the IR has none for");
    }
    void mention(LocalFacts &l, const ::Type *t) {
        if (inPad_ > 0) l.addressed = l.pinned = true;      // what a pad reads is in memory, and what is written to it stays
        if (t == nullptr) { l.addressed = true; return; }
        if (!t->isVoid() && !t->isFunction() && t->isComplete()) {
            const int size = t->size(target_);
            const int align = t->align(target_);
            if (size > l.size) l.size = size;
            if (align > l.align) l.align = align;
        }
        const Type it = irTypeOf(t, target_);
        if (isAggregate(t) || it.isVoid()) { l.addressed = true; if (l.ctype == nullptr) l.ctype = t; return; }
        if (l.ctype == nullptr) { l.ctype = t; l.type = it; return; }
        if (l.type != it) l.addressed = true;     // two kinds of variable on one slot
    }
    void note(const Var &v) {
        if (v.isThreadLocal() || v.viaWrapper()) refuse("a thread_local");
        if (!v.isLocal()) return;
        LocalFacts &l = locals[v.offset()];
        if (l.name.empty()) l.name = v.name();
        mention(l, v.type());
    }
    // The expression as its address is formed: a local named there is in memory.
    void address(const Expr &e) {
        if (const Var *v = dynamic_cast<const Var *>(&e)) {
            checkType(v->type());
            if (v->isThreadLocal() || v->viaWrapper()) refuse("a thread_local");
            if (v->isLocal()) {
                LocalFacts &l = locals[v->offset()];
                if (l.name.empty()) l.name = v->name();
                mention(l, v->type());
                l.addressed = true;
            }
            return;
        }
        if (const Unary *u = dynamic_cast<const Unary *>(&e))
            if (u->op() == '*') { u->operand().accept(*this); return; }
        if (const MemberAccess *m = dynamic_cast<const MemberAccess *>(&e)) {
            if (m->isBitField()) refuse("a bit-field");
            address(m->object());
            return;
        }
        e.accept(*this);
    }
};

// ---- the builder -------------------------------------------------------------------------------------------------
class Builder final : public ::Visitor {
public:
    Builder(Module &m, const ::Target &target, const ::Function &fn, const Scan &scan, const std::set<std::string> &quiet)
        : m_(m), target_(target), fn_(fn), scan_(scan), quiet_(quiet) {}

    std::unique_ptr<Function> build(std::string *why);

    // expressions: each sets result_ (null for void)
    void visit(const Num &n) override;
    void visit(const Var &n) override;
    void visit(const StrLit &n) override { result_ = f_->global(n.label(), false); }
    void visit(const VaStart &) override { fail("va_start"); }
    void visit(const VaArg &) override { fail("va_arg"); }
    void visit(const Assign &n) override;
    void visit(const Unary &n) override;
    void visit(const Binary &n) override;
    void visit(const Postfix &n) override;
    void visit(const Call &n) override;
    void visit(const Cast &n) override;
    void visit(const MemberAccess &n) override;
    void visit(const Comma &n) override { rvalue(n.left()); result_ = rvalue(n.right()); }
    void visit(const Conditional &n) override;
    // statements
    void visit(const ExprStmt &n) override { rvalue(n.expr()); }
    void visit(const Return &n) override;
    void visit(const ::Block &n) override;
    void visit(const If &n) override;
    void visit(const While &n) override;
    void visit(const For &n) override;
    void visit(const DoWhile &n) override;
    void visit(const Switch &n) override;
    void visit(const Case &n) override;
    void visit(const Goto &n) override;
    void visit(const Label &n) override;
    void visit(const Break &) override;
    void visit(const Continue &) override;
    void visit(const FuncletLeave &) override { fail("a funclet"); }
    void visit(const Try &n) override;

private:
    Module &m_;
    const ::Target &target_;
    const ::Function &fn_;
    const Scan &scan_;
    Function *f_ = nullptr;
    Block *cur_ = nullptr;
    Value *result_ = nullptr;
    const char *failed_ = nullptr;

    struct Jumps { Block *brk; Block *cont; };
    std::vector<Jumps> jumps_;
    std::map<std::string, Block *> labels_;
    std::map<const Case *, Block *> cases_;
    std::map<int, Slot *> slots_;               // by the AST's frame offset
    const std::set<std::string> &quiet_;        // the functions nothing is thrown out of
    Inst *enter_ = nullptr;                     // the entry's, of a function with landing pads
    std::vector<int> within_;                   // the regions around this point, innermost last
    int ends_ = 0;                              // the region whose pad ends the program
    int openRegion(const Function::Region &r);
    Value *hidden_ = nullptr;                   // where the class returned goes

    // Braun et al.: the definition of each variable at the end of each block (by block id and variable), the phis
    // waiting for a block's sealing, and where a removed phi went (by its id)
    U64Map<Value *> defs_;
    std::vector<std::vector<std::pair<int, Inst *> > > incomplete_;
    std::vector<Inst *> filling_;               // phis whose operands are being added
    std::vector<Value *> forward_;
    static std::uint64_t defKey(int var, const Block *b) {
        return static_cast<std::uint64_t>(static_cast<std::uint32_t>(b->id())) << 32 | static_cast<std::uint32_t>(var);
    }

    void fail(const char *why) { if (failed_ == nullptr) failed_ = why; }

    Type irType(const ::Type *t) const { return irTypeOf(t, target_); }
    bool isSigned(const ::Type *t) const { return t != nullptr && t->isInteger() && t->isSigned(target_); }
    Type intPtr() const { return m_.intPtrType(); }
    void blockCopy(Value *to, Value *from, const ::Type *t);
    Value *objectWord(Value *at, const ::Type *t);
    void wordObject(Value *v, Value *at, const ::Type *t);
    int ptrBits() const { return m_.ptrBits(); }

    // blocks
    Block *newBlock() {
        Block *b = f_->newBlock();
        if (incomplete_.size() <= static_cast<std::size_t>(b->id())) incomplete_.resize(b->id() + 1);
        return b;
    }
    // Code after a jump is in a block of its own that nothing reaches (removed at the end).
    void ensureOpen() {
        if (cur_->terminator() != nullptr) {
            cur_ = newBlock();
            cur_->sealed = true;
        }
    }
    Inst *emit(Op op, Type t) {
        ensureOpen();
        Inst *i = f_->newInst(op, t);
        cur_->append(i);
        return i;
    }
    Value *emit1(Op op, Type t, Value *a) { Inst *i = emit(op, t); i->addOp(a); return i; }
    Value *emit2(Op op, Type t, Value *a, Value *b) { Inst *i = emit(op, t); i->addOp(a); i->addOp(b); return i; }
    Value *icmp(Pred p, Value *a, Value *b) { Inst *i = static_cast<Inst *>(emit2(Op::ICmp, i1(), a, b)); i->setPred(p); return i; }
    Value *fcmp(Pred p, Value *a, Value *b) { Inst *i = static_cast<Inst *>(emit2(Op::FCmp, i1(), a, b)); i->setPred(p); return i; }
    void br(Block *to) {
        Inst *i = emit(Op::Br, voidTy());
        i->addTarget(to);
        to->addPred(cur_);
    }
    void condBr(Value *c, Block *t, Block *f) {
        Inst *i = emit(Op::CondBr, voidTy());
        i->addOp(c);
        i->addTarget(t);
        t->addPred(cur_);
        i->addTarget(f);
        f->addPred(cur_);
    }
    Value *load(Type t, Value *addr) {
        Inst *i = emit(Op::Load, t);
        i->addOp(addr);
        i->memType = t;
        return i;
    }
    void store(Value *v, Value *addr) {
        Inst *i = emit(Op::Store, voidTy());
        i->addOp(addr);
        i->addOp(v);
        i->memType = v->type();
    }
    Value *ptrAdd(Value *p, std::int64_t bytes) {
        if (bytes == 0) return p;
        return emit2(Op::PtrAdd, ptrTy(), p, f_->constInt(intPtr(), bytes));
    }
    Value *zero(Type t) { return t.isFloat() ? f_->constFP(t, 0.0) : f_->constInt(t, 0); }

    // SSA construction
    Value *resolve(Value *v) const {
        for (;;) {
            const std::size_t id = static_cast<std::size_t>(v->id());
            if (!v->isInst() || id >= forward_.size() || forward_[id] == nullptr) return v;
            v = forward_[id];
        }
    }
    void writeVar(int var, Block *b, Value *v) { defs_[defKey(var, b)] = v; }
    Value *readVar(int var, Block *b);
    Value *readVarRec(int var, Block *b);
    Value *addPhiOperands(int var, Inst *phi);
    Value *tryRemoveTrivialPhi(Inst *phi);
    Inst *newPhi(Block *b, Type t) {
        Inst *p = f_->newInst(Op::Phi, t);
        b->insertBefore(p, b->firstNonPhi());
        return p;
    }
    void seal(Block *b);
    bool promoted(const Var &v) const {
        if (!v.isLocal()) return false;
        std::map<int, LocalFacts>::const_iterator it = scan_.locals.find(v.offset());
        return it != scan_.locals.end() && !it->second.addressed;
    }
    Type varType(int off) const { return scan_.locals.find(off)->second.type; }

    // expressions
    Value *rvalue(const Expr &e) {
        result_ = nullptr;
        e.accept(*this);
        Value *v = result_;
        result_ = nullptr;
        return v;
    }
    Value *address(const Expr &e);
    Value *slotAt(int offset, const std::string &name);
    Value *convert(Value *v, const ::Type *from, const ::Type *to);
    Value *toType(Value *v, Type to, bool fromSigned);
    Value *truth(const Expr &e);          // i1: e != 0
    void cond(const Expr &e, Block *t, Block *f);
    Value *binary(const Binary &n, Value *l, Value *r);
    Value *logical(const Binary &n);
    Value *step(Value *old, const ::Type *t, bool up, long long by);
};

// ---- SSA construction (Braun et al. 2013, section 2) --------------------------------------------------------------
Value *Builder::readVar(int var, Block *b) {
    if (Value *const *d = defs_.find(defKey(var, b))) return resolve(*d);
    return readVarRec(var, b);
}

Value *Builder::readVarRec(int var, Block *b) {
    Value *v;
    if (!b->sealed) {
        Inst *phi = newPhi(b, varType(var));
        incomplete_[b->id()].push_back(std::make_pair(var, phi));
        v = phi;
    } else if (b->numPreds() == 0) {
        v = f_->undef(varType(var));            // the entry, or code nothing reaches: read before written
    } else if (b->numPreds() == 1) {
        v = readVar(var, b->preds()[0]);
    } else {
        Inst *phi = newPhi(b, varType(var));
        writeVar(var, b, phi);                  // breaks the cycle through a loop
        v = addPhiOperands(var, phi);
    }
    writeVar(var, b, v);
    return v;
}

Value *Builder::addPhiOperands(int var, Inst *phi) {
    Block *b = phi->parent();
    filling_.push_back(phi);                    // half its operands say nothing about it yet
    for (Block *p : b->preds()) phi->addOp(readVar(var, p));
    filling_.pop_back();
    return tryRemoveTrivialPhi(phi);
}

Value *Builder::tryRemoveTrivialPhi(Inst *phi) {
    Value *same = nullptr;
    for (Value *op : phi->ops()) {
        op = resolve(op);
        if (op == same || op == phi) continue;
        if (same != nullptr) return phi;        // two different values meet: the phi stays
        same = op;
    }
    if (same == nullptr) same = f_->undef(phi->type());
    std::vector<Inst *> users;
    for (const Use &u : phi->uses())
        if (u.user != phi && u.user->isPhi()) users.push_back(u.user);
    phi->replaceAllUsesWith(same);
    const std::size_t id = static_cast<std::size_t>(phi->id());
    if (forward_.size() <= id) forward_.resize(id + id / 2 + 16, nullptr);
    forward_[id] = same;
    f_->erase(phi);
    for (Inst *u : users)
        if (!u->erased() && std::find(filling_.begin(), filling_.end(), u) == filling_.end()) tryRemoveTrivialPhi(u);
    return resolve(same);                       // a user removed just now may have been it
}

void Builder::seal(Block *b) {
    if (b->sealed) return;
    std::vector<std::pair<int, Inst *> > waiting;
    waiting.swap(incomplete_[b->id()]);
    b->sealed = true;
    for (const std::pair<int, Inst *> &w : waiting) addPhiOperands(w.first, w.second);
}

// ---- expressions -------------------------------------------------------------------------------------------------
void Builder::visit(const Num &n) {
    const Type t = irType(n.type());
    if (t.isFloat()) result_ = f_->constFP(t, static_cast<double>(n.dvalue()));
    else if (t.isVoid()) result_ = nullptr;
    else result_ = f_->constInt(t, n.value());
}

Value *Builder::slotAt(int offset, const std::string &name) {
    const std::map<int, std::pair<int, int> >::const_iterator in = scan_.within.find(offset);
    if (in != scan_.within.end()) return ptrAdd(slotAt(in->second.first, std::string()), in->second.second);
    std::map<int, Slot *>::iterator it = slots_.find(offset);
    if (it != slots_.end()) return it->second;
    std::map<int, LocalFacts>::const_iterator l = scan_.locals.find(offset);
    int size = 1, align = 1;
    if (l != scan_.locals.end()) { size = l->second.size; align = l->second.align; }
    for (const ::Local &d : fn_.locals()) if (d.offset == offset && d.staticName.empty()) align = std::max(align, d.align);     // alignas
    if (size < 1) size = 1;
    Slot *s = f_->newSlot(size, align);
    s->astOffset = offset;
    if (l != scan_.locals.end()) s->pinned = l->second.pinned;
    s->name = name;
    slots_[offset] = s;
    return s;
}

void Builder::visit(const Var &n) {
    const ::Type *t = n.type();
    if (t != nullptr && (isAggregate(t) || t->isFunction())) { result_ = address(n); return; }
    if (promoted(n)) { result_ = readVar(n.offset(), cur_); return; }
    result_ = load(irType(t), address(n));
}

Value *Builder::address(const Expr &e) {
    if (const Var *v = dynamic_cast<const Var *>(&e)) {
        if (!v->isLocal()) return f_->global(v->symbol(), v->type() != nullptr && v->type()->isFunction());
        if (promoted(*v)) { fail("the address of a value"); return f_->undef(ptrTy()); }
        return slotAt(v->offset(), v->name());
    }
    if (const Unary *u = dynamic_cast<const Unary *>(&e))
        if (u->op() == '*') return rvalue(u->operand());
    if (const MemberAccess *m = dynamic_cast<const MemberAccess *>(&e))
        return ptrAdd(address(m->object()), m->offset());
    if (const StrLit *s = dynamic_cast<const StrLit *>(&e)) return f_->global(s->label(), false);
    // a struct an assignment, a comma, a '?:' or a call gives: its value is its address here
    if (isAggregate(e.type())) {
        Value *v = rvalue(e);
        return v != nullptr ? v : f_->undef(ptrTy());
    }
    fail("an address of something with none");
    return f_->undef(ptrTy());
}

Value *Builder::toType(Value *v, Type to, bool fromSigned) {
    const Type from = v->type();
    if (from == to) return v;
    if (from.isPtr() && to.isPtr()) return v;
    if (from.isInt() && to.isInt()) {
        const int fb = from.bits(ptrBits()), tb = to.bits(ptrBits());
        if (fb == tb) return v;
        if (tb < fb) return emit1(Op::Trunc, to, v);
        return emit1(fromSigned ? Op::SExt : Op::ZExt, to, v);
    }
    if (from.isInt() && to.isFloat()) return emit1(fromSigned ? Op::SIToFP : Op::UIToFP, to, v);
    if (from.isFloat() && to.isFloat())
        return emit1(to.bits(64) > from.bits(64) ? Op::FPExt : Op::FPTrunc, to, v);
    if (from.isInt() && to.isPtr()) return emit1(Op::IntToPtr, to, toType(v, intPtr(), fromSigned));
    if (from.isPtr() && to.isInt()) return toType(emit1(Op::PtrToInt, intPtr(), v), to, false);
    fail("a conversion the IR has no form for");
    return f_->undef(to);
}

Value *Builder::convert(Value *v, const ::Type *from, const ::Type *to) {
    if (to == nullptr || to->isVoid()) return nullptr;
    if (v == nullptr) { fail("a void value used"); return f_->undef(irType(to)); }
    const Type t = irType(to);
    if (t.isVoid()) return v;                   // to an aggregate: the address stays
    if (v->type().isFloat() && t.isInt())
        return emit1(isSigned(to) ? Op::FPToSI : Op::FPToUI, t, v);
    if (v->type().isFloat() && t.isPtr()) {
        fail("a floating value to a pointer");
        return f_->undef(t);
    }
    return toType(v, t, isSigned(from));
}

void Builder::visit(const Cast &n) {
    Value *v = rvalue(n.value());
    result_ = convert(v, n.value().type(), n.type());
}

Value *Builder::truth(const Expr &e) {
    if (const Binary *b = dynamic_cast<const Binary *>(&e)) {
        switch (b->op()) {
        case BinOp::Eq: case BinOp::Ne: case BinOp::Lt: case BinOp::Le: case BinOp::Gt: case BinOp::Ge: {
            Value *l = rvalue(b->lhs());
            Value *r = rvalue(b->rhs());
            Value *c = binary(*b, l, r);
            if (Inst *z = c != nullptr && c->isInst() ? static_cast<Inst *>(c) : nullptr)
                if (z->op() == Op::ZExt) {
                    Value *inner = z->op(0);
                    if (inner->type() == i1() && !z->hasUses()) { f_->erase(z); return inner; }
                }
            return icmp(Pred::Ne, c, zero(c->type()));
        }
        default:
            break;
        }
    }
    Value *v = rvalue(e);
    if (v == nullptr) { fail("a void value tested"); return f_->boolConst(false); }
    if (v->type().isFloat()) return fcmp(Pred::FNe, v, zero(v->type()));
    if (v->type().isPtr()) return icmp(Pred::Ne, v, f_->constInt(ptrTy(), 0));
    return icmp(Pred::Ne, v, zero(v->type()));
}

void Builder::cond(const Expr &e, Block *t, Block *f) {
    if (const Binary *b = dynamic_cast<const Binary *>(&e)) {
        if (b->op() == BinOp::LAnd || b->op() == BinOp::LOr) {
            Block *mid = newBlock();
            if (b->op() == BinOp::LAnd) cond(b->lhs(), mid, f);
            else cond(b->lhs(), t, mid);
            seal(mid);
            cur_ = mid;
            cond(b->rhs(), t, f);
            return;
        }
    }
    if (const Unary *u = dynamic_cast<const Unary *>(&e))
        if (u->op() == '!') { cond(u->operand(), f, t); return; }
    if (const Comma *c = dynamic_cast<const Comma *>(&e)) {
        rvalue(c->left());
        cond(c->right(), t, f);
        return;
    }
    if (const Num *n = dynamic_cast<const Num *>(&e)) {
        const bool yes = n->type() != nullptr && n->type()->isFloating() ? n->dvalue() != 0 : n->value() != 0;
        br(yes ? t : f);
        return;
    }
    condBr(truth(e), t, f);
}

void Builder::visit(const Assign &n) {
    const ::Type *t = n.type();
    if (t != nullptr && t->isStructOrUnion()) {
        Value *dst = address(n.target());
        Value *src = rvalue(n.value());
        if (src == nullptr) { fail("a struct with no address"); return; }
        Inst *c = emit(Op::MemCpy, voidTy());
        c->addOp(dst);
        c->addOp(src);
        c->addOp(f_->constInt(intPtr(), t->size(target_)));
        c->imm = t->align(target_);
        result_ = dst;
        return;
    }
    const Var *v = dynamic_cast<const Var *>(&n.target());
    if (v != nullptr && promoted(*v)) {
        Value *val = rvalue(n.value());
        if (val == nullptr) { fail("a void value assigned"); return; }
        ensureOpen();       // after a jump: the value is the dead block's, not the one that jumped
        writeVar(v->offset(), cur_, val);
        result_ = val;
        return;
    }
    Value *a = address(n.target());
    Value *val = rvalue(n.value());
    if (val == nullptr) { fail("a void value assigned"); return; }
    store(val, a);
    result_ = val;
}

Value *Builder::step(Value *old, const ::Type *t, bool up, long long by) {
    const Type it = old->type();
    if (it.isPtr()) return emit2(Op::PtrAdd, ptrTy(), old, f_->constInt(intPtr(), up ? by : -by));
    if (it.isFloat()) return emit2(up ? Op::FAdd : Op::FSub, it, old, f_->constFP(it, 1.0));
    (void)t;
    return emit2(up ? Op::Add : Op::Sub, it, old, f_->constInt(it, by));
}

void Builder::visit(const Postfix &n) {
    const Var *v = dynamic_cast<const Var *>(&n.target());
    if (v != nullptr && promoted(*v)) {
        ensureOpen();
        Value *old = readVar(v->offset(), cur_);
        writeVar(v->offset(), cur_, step(old, n.type(), n.increment(), n.step()));
        result_ = old;
        return;
    }
    Value *a = address(n.target());
    Value *old = load(irType(n.target().type()), a);
    store(step(old, n.type(), n.increment(), n.step()), a);
    result_ = old;
}

void Builder::visit(const Unary &n) {
    switch (n.op()) {
    case '-': {
        Value *v = rvalue(n.operand());
        if (v == nullptr) { fail("a void value negated"); return; }
        result_ = v->type().isFloat() ? emit1(Op::FNeg, v->type(), v) : emit2(Op::Sub, v->type(), zero(v->type()), v);
        return;
    }
    case '!': {
        Value *t = truth(n.operand());
        Value *notT = emit2(Op::Xor, i1(), t, f_->boolConst(true));
        result_ = emit1(Op::ZExt, irType(n.type()), notT);
        return;
    }
    case '&':
        result_ = address(n.operand());
        return;
    case '*': {
        const ::Type *t = n.type();
        Value *p = rvalue(n.operand());
        if (p == nullptr) { fail("a void value dereferenced"); return; }
        if (t != nullptr && (isAggregate(t) || t->isFunction())) { result_ = p; return; }
        result_ = load(irType(t), p);
        return;
    }
    default:
        fail("an operator the IR does not know");
        return;
    }
}

Value *Builder::logical(const Binary &n) {
    Block *yes = newBlock(), *no = newBlock(), *end = newBlock();
    cond(n, yes, no);
    seal(yes);
    seal(no);
    cur_ = yes;
    br(end);
    cur_ = no;
    br(end);
    seal(end);
    cur_ = end;
    const Type t = irType(n.type());
    Inst *phi = newPhi(end, t);
    for (Block *p : end->preds()) phi->addOp(f_->constInt(t, p == yes ? 1 : 0));
    return phi;
}

// The operation of a Binary on its operands' values (the C types say which signedness).
Value *Builder::binary(const Binary &n, Value *l, Value *r) {
    if (l == nullptr || r == nullptr) { fail("a void operand"); return f_->undef(irType(n.type())); }
    const ::Type *lt = n.lhs().type();
    const Type t = irType(n.type());
    // pointer arithmetic: p + n (n already scaled to bytes by the parser) and p - q
    if (n.op() == BinOp::Add && l->type().isPtr())
        return emit2(Op::PtrAdd, ptrTy(), l, toType(r, intPtr(), isSigned(n.rhs().type())));
    if (n.op() == BinOp::Add && r->type().isPtr())
        return emit2(Op::PtrAdd, ptrTy(), r, toType(l, intPtr(), isSigned(lt)));
    if (n.op() == BinOp::Sub && l->type().isPtr() && r->type().isPtr()) {
        Value *a = emit1(Op::PtrToInt, intPtr(), l);
        Value *b = emit1(Op::PtrToInt, intPtr(), r);
        return toType(emit2(Op::Sub, intPtr(), a, b), t, true);
    }
    switch (n.op()) {
    case BinOp::Eq: case BinOp::Ne: case BinOp::Lt: case BinOp::Le: case BinOp::Gt: case BinOp::Ge: {
        // a pointer against an integer (the null pointer constant): the integer as a pointer
        if (l->type().isPtr() && !r->type().isPtr()) r = toType(r, ptrTy(), isSigned(n.rhs().type()));
        if (r->type().isPtr() && !l->type().isPtr()) l = toType(l, ptrTy(), isSigned(lt));
        if (l->type() != r->type()) { fail("a compare of two types"); return f_->undef(t); }
        Value *c;
        if (l->type().isFloat()) {
            static const Pred kF[] = { Pred::FEq, Pred::FNe, Pred::FLt, Pred::FLe, Pred::FGt, Pred::FGe };
            c = fcmp(kF[static_cast<int>(n.op()) - static_cast<int>(BinOp::Eq)], l, r);
        } else {
            const bool s = !l->type().isPtr() && isSigned(lt);
            static const Pred kS[] = { Pred::Eq, Pred::Ne, Pred::Slt, Pred::Sle, Pred::Sgt, Pred::Sge };
            static const Pred kU[] = { Pred::Eq, Pred::Ne, Pred::Ult, Pred::Ule, Pred::Ugt, Pred::Uge };
            const int k = static_cast<int>(n.op()) - static_cast<int>(BinOp::Eq);
            c = icmp(s ? kS[k] : kU[k], l, r);
        }
        return emit1(Op::ZExt, t, c);
    }
    default:
        break;
    }
    const bool fp = t.isFloat();
    const bool s = isSigned(n.type());
    Op op;
    switch (n.op()) {
    case BinOp::Add:    op = fp ? Op::FAdd : Op::Add; break;
    case BinOp::Sub:    op = fp ? Op::FSub : Op::Sub; break;
    case BinOp::Mul:    op = fp ? Op::FMul : Op::Mul; break;
    case BinOp::Div:    op = fp ? Op::FDiv : s ? Op::SDiv : Op::UDiv; break;
    case BinOp::Mod:    op = s ? Op::SRem : Op::URem; break;
    case BinOp::Shl:    op = Op::Shl; break;
    case BinOp::Shr:    op = isSigned(lt) ? Op::AShr : Op::LShr; break;
    case BinOp::BitAnd: op = Op::And; break;
    case BinOp::BitOr:  op = Op::Or; break;
    case BinOp::BitXor: op = Op::Xor; break;
    default: fail("an operator the IR does not know"); return f_->undef(t);
    }
    if (n.op() == BinOp::Shl || n.op() == BinOp::Shr) {
        l = toType(l, t, isSigned(lt));
        r = toType(r, t, false);       // the count: its low bits are what counts
    }
    if (l->type() != t || r->type() != t) { fail("operands of two types"); return f_->undef(t); }
    if (fp && (op == Op::SRem || op == Op::URem)) { fail("a floating remainder"); return f_->undef(t); }
    return emit2(op, t, l, r);
}

void Builder::visit(const Binary &n) {
    if (n.op() == BinOp::LAnd || n.op() == BinOp::LOr) { result_ = logical(n); return; }
    // a long chain of one operator down its left side, as `a + a + ... + a`, built without recursion
    SmallVec<const Binary *, 8> spine;
    const Binary *at = &n;
    for (;;) {
        spine.push_back(at);
        const Binary *l = dynamic_cast<const Binary *>(&at->lhs());
        if (l == nullptr || l->op() == BinOp::LAnd || l->op() == BinOp::LOr) break;
        at = l;
    }
    Value *acc = rvalue(spine.back()->lhs());
    for (std::size_t i = spine.size(); i-- > 0;) {
        Value *r = rvalue(spine[i]->rhs());
        acc = binary(*spine[i], acc, r);
    }
    result_ = acc;
}

void Builder::visit(const Call &n) {
    if (n.isAlloca() || n.isAsm()) { fail("alloca or asm"); return; }
    Value *callee = nullptr;
    std::string sym;
    if (n.callee() == nullptr) sym = n.symbol();
    else {
        callee = rvalue(*n.callee());
        if (callee == nullptr) { fail("a call of nothing"); return; }
        if (callee->isGlobal() && static_cast<Global *>(callee)->isFunction()) {
            sym = static_cast<Global *>(callee)->name();
            callee = nullptr;
        }
    }
    std::vector<Value *> args;
    for (std::size_t k = 0; k < n.args().size(); k++) {
        const ExprPtr &a = n.args()[k];
        Value *v = rvalue(*a);
        if (v == nullptr) { fail("a void argument"); return; }
        if (a->type() != nullptr && a->type()->isStructOrUnion()) {
            if (byCopy(a->type(), target_)) {
                Value *own = slotAt(n.argSlot(k), std::string());
                blockCopy(own, v, a->type());
                v = own;
            } else v = objectWord(v, a->type());
        }
        v = toType(v, carried(v->type(), target_), isSigned(a->type()));
        args.push_back(v);
    }
    const ::Type *rt = n.type();
    const bool object = rt != nullptr && rt->isStructOrUnion(), hidden = object && byPointer(rt, n.hasThis(), target_);
    Value *place = object ? slotAt(n.resultSlot(), std::string()) : nullptr;
    if (hidden) args.insert(args.begin() + (target_.microsoftNames() && n.hasThis() && !args.empty() ? 1 : 0), place);
    const Type back = hidden ? ptrTy() : object ? wordOf(rt, target_) : irType(rt);
    Inst *c = emit(Op::Call, carried(back, target_));
    c->sym = sym;
    c->astCall = &n;
    if (callee != nullptr) c->addOp(callee);
    for (Value *a : args) c->addOp(a);
    if (!within_.empty() && (sym.empty() || quiet_.count(sym) == 0)) c->region = within_.back();
    if (enter_ != nullptr && (sym == "_Unwind_Resume" || sym == "_ZSt9terminatev" || sym == "__cxa_end_cleanup")) {
        emit(Op::Unreachable, voidTy());
        result_ = nullptr;
        return;
    }
    if (object && !hidden) wordObject(toType(c, back, false), place, rt);
    result_ = object ? place : c->type().isVoid() ? nullptr : toType(c, back, false);
}

void Builder::visit(const MemberAccess &n) {
    if (n.isBitField()) { fail("a bit-field"); return; }
    Value *a = address(n);
    const ::Type *t = n.type();
    if (t != nullptr && isAggregate(t)) { result_ = a; return; }
    result_ = load(irType(t), a);
}

void Builder::visit(const Conditional &n) {
    Block *yes = newBlock(), *no = newBlock(), *end = newBlock();
    cond(n.cond(), yes, no);
    seal(yes);
    seal(no);
    cur_ = yes;
    Value *a = rvalue(n.thenArm());
    ensureOpen();
    Block *yesEnd = cur_;
    br(end);
    cur_ = no;
    Value *b = rvalue(n.elseArm());
    ensureOpen();
    Block *noEnd = cur_;
    br(end);
    seal(end);
    cur_ = end;
    const ::Type *t = n.type();
    if (t == nullptr || t->isVoid() || a == nullptr || b == nullptr) { result_ = nullptr; return; }
    if (a->type() != b->type()) { fail("arms of two types"); return; }
    Inst *phi = newPhi(end, a->type());
    for (Block *p : end->preds()) phi->addOp(p == yesEnd ? a : (p == noEnd ? b : f_->undef(a->type())));
    result_ = phi;
}

// ---- statements --------------------------------------------------------------------------------------------------
void Builder::blockCopy(Value *to, Value *from, const ::Type *t) {
    Inst *copy = emit(Op::MemCpy, voidTy());
    copy->addOp(to);
    copy->addOp(from);
    copy->addOp(f_->constInt(intPtr(), t->size(target_)));
    copy->imm = t->align(target_);
}

// An object as the register it travels in, and back. The C6000's pair is read and written on eight, which an object of
// two words need not be on: it goes through one of the function's own.
Value *Builder::objectWord(Value *at, const ::Type *t) {
    const Type w = wordOf(t, target_);
    if (target_.sizeOf(Kind::Pointer) == 8 || t->size(target_) != 8 || t->align(target_) >= 8) return load(w, at);
    Value *own = f_->newSlot(8, 8);
    blockCopy(own, at, t);
    return load(w, own);
}

void Builder::wordObject(Value *v, Value *at, const ::Type *t) {
    if (target_.sizeOf(Kind::Pointer) == 8 || t->size(target_) != 8 || t->align(target_) >= 8) { store(v, at); return; }
    Value *own = f_->newSlot(8, 8);
    store(v, own);
    blockCopy(at, own, t);
}

void Builder::visit(const Return &n) {
    Inst *r;
    if (n.hasValue()) {
        Value *v = rvalue(n.value());
        const Type want = f_->returnType();
        if (v != nullptr && n.value().type() != nullptr && n.value().type()->isStructOrUnion()) {
            if (hidden_ != nullptr) {
                blockCopy(hidden_, v, n.value().type());
                v = hidden_;
            } else {
                v = objectWord(v, n.value().type());
            }
        }
        if (v == nullptr && !want.isVoid()) { fail("a void value returned"); return; }
        if (v != nullptr && !want.isVoid() && want != v->type() && want == carried(v->type(), target_)) v = toType(v, want, isSigned(fn_.returns()));
        r = emit(Op::Ret, voidTy());
        if (v != nullptr && !want.isVoid()) {
            if (v->type() != want) { fail("a return of another type"); return; }
            r->addOp(v);
        }
    } else {
        r = emit(Op::Ret, voidTy());
        if (!f_->returnType().isVoid()) r->addOp(f_->undef(f_->returnType()));
    }
}

void Builder::visit(const If &n) {
    Block *yes = newBlock(), *end = newBlock();
    Block *no = n.elseArm() != nullptr ? newBlock() : end;
    cond(n.cond(), yes, no);
    seal(yes);
    cur_ = yes;
    n.thenArm().accept(*this);
    br(end);
    if (n.elseArm() != nullptr) {
        seal(no);
        cur_ = no;
        n.elseArm()->accept(*this);
        br(end);
    }
    seal(end);
    cur_ = end;
}

void Builder::visit(const While &n) {
    Block *head = newBlock(), *body = newBlock(), *end = newBlock();
    br(head);
    cur_ = head;
    cond(n.cond(), body, end);
    seal(body);
    cur_ = body;
    jumps_.push_back(Jumps{ end, head });
    n.body().accept(*this);
    jumps_.pop_back();
    br(head);
    seal(head);
    seal(end);
    cur_ = end;
}

void Builder::visit(const For &n) {
    if (n.init() != nullptr) n.init()->accept(*this);
    Block *head = newBlock(), *body = newBlock(), *next = newBlock(), *end = newBlock();
    br(head);
    cur_ = head;
    if (n.cond() != nullptr) cond(*n.cond(), body, end);
    else br(body);
    seal(body);
    cur_ = body;
    jumps_.push_back(Jumps{ end, next });
    n.body().accept(*this);
    jumps_.pop_back();
    br(next);
    seal(next);
    cur_ = next;
    if (n.step() != nullptr) rvalue(*n.step());
    br(head);
    seal(head);
    seal(end);
    cur_ = end;
}

void Builder::visit(const DoWhile &n) {
    Block *body = newBlock(), *test = newBlock(), *end = newBlock();
    br(body);
    cur_ = body;
    jumps_.push_back(Jumps{ end, test });
    n.body().accept(*this);
    jumps_.pop_back();
    br(test);
    seal(test);
    cur_ = test;
    cond(n.cond(), body, end);
    seal(body);
    seal(end);
    cur_ = end;
}

void Builder::visit(const Switch &n) {
    Value *v = rvalue(n.cond());
    if (v == nullptr || !v->type().isInt()) { fail("a switch on no integer"); return; }
    Block *end = newBlock();
    std::vector<Block *> blocks;
    for (const Case *c : n.cases()) {
        Block *b = newBlock();
        cases_[c] = b;
        blocks.push_back(b);
    }
    Block *deflt = end;
    if (n.defaultCase() != nullptr) {
        deflt = newBlock();
        cases_[n.defaultCase()] = deflt;
    }
    Inst *sw = emit(Op::Switch, voidTy());
    sw->addOp(v);
    sw->addTarget(deflt);
    deflt->addPred(cur_);
    for (std::size_t i = 0; i < blocks.size(); i++) {
        sw->addTarget(blocks[i]);
        blocks[i]->addPred(cur_);
        sw->caseValues.push_back(normalize(n.cases()[i]->value(), v->type().bits(ptrBits())));
    }
    jumps_.push_back(Jumps{ end, nullptr });
    n.body().accept(*this);
    jumps_.pop_back();
    br(end);
    for (Block *b : blocks) seal(b);
    if (deflt != end) seal(deflt);
    seal(end);
    cur_ = end;
}

void Builder::visit(const Case &n) {
    std::map<const Case *, Block *>::iterator it = cases_.find(&n);
    if (it == cases_.end()) { fail("a case outside its switch"); return; }
    br(it->second);
    cur_ = it->second;
    n.body().accept(*this);
}

void Builder::visit(const Goto &n) {
    Block *&b = labels_[n.label()];
    if (b == nullptr) b = newBlock();
    br(b);
}

void Builder::visit(const Label &n) {
    Block *&b = labels_[n.name()];
    if (b == nullptr) b = newBlock();
    br(b);
    cur_ = b;
    n.body().accept(*this);
}

void Builder::visit(const Break &) {
    if (jumps_.empty()) { fail("a break outside a loop"); return; }
    br(jumps_.back().brk);
}

void Builder::visit(const Continue &) {
    for (std::size_t i = jumps_.size(); i-- > 0;)
        if (jumps_[i].cont != nullptr) { br(jumps_[i].cont); return; }
    fail("a continue outside a loop");
}

// ---- landing pads --------------------------------------------------------------------------------------------------
// A region's pad is a block only the runtime reaches, so nothing in it is a value the function's code computed: what it
// reads it reads from the frame (Slot::pinned). It is a target of the entry's `enter`, which keeps it in the graph.
int Builder::openRegion(const Function::Region &r) {
    f_->regions.push_back(r);
    Block *pad = newBlock();
    pad->sealed = true;
    enter_->addTarget(pad);
    pad->addPred(enter_->parent());
    return static_cast<int>(f_->regions.size());
}

void Builder::visit(const Try &n) {
    if (enter_ == nullptr || !n.hasPad()) { for (const StmtPtr &s : n.body()) s->accept(*this); return; }
    Function::Region r;
    r.types = n.types();
    r.indices = n.typeIndices();
    // the types of the regions around it follow its own, as Walker::visit(Try) has them
    for (std::size_t k = within_.size(); k-- > 0;) {
        const Function::Region &outer = f_->regions[static_cast<std::size_t>(within_[k] - 1)];
        for (std::size_t t = 0; t < outer.types.size() && t < outer.indices.size(); t++) {
            bool have = false;
            for (std::size_t c = 0; c < r.types.size() && c < r.indices.size(); c++)
                have = have || (r.types[c] == outer.types[t] && r.indices[c] == outer.indices[t]);
            if (have) continue;
            r.types.push_back(outer.types[t]);
            r.indices.push_back(outer.indices[t]);
        }
    }
    r.cleanup = n.alsoCleanup() || (n.types().empty() && !r.types.empty());
    r.around.assign(within_.rbegin(), within_.rend());
    const int region = openRegion(r);
    Block *pad = enter_->target(static_cast<unsigned>(region)), *after = newBlock();
    within_.push_back(region);
    for (const StmtPtr &s : n.body()) s->accept(*this);
    within_.pop_back();
    if (f_->regions[static_cast<std::size_t>(region - 1)].handsOver || padHandsOver(n.pad())) {
        f_->regions[static_cast<std::size_t>(region - 1)].handsOver = true;
        for (const int outer : within_) f_->regions[static_cast<std::size_t>(outer - 1)].handsOver = true;
    }
    br(after);
    cur_ = pad;
    Inst *l = emit(Op::Landing, voidTy());
    // The landing writes objects of the frame's own: one lying in another object is written from there after it.
    const int at[2] = { n.pointerSlot(), n.selectorSlot() };
    const Type as[2] = { ptrTy(), i32() };
    Value *own[2];
    for (int k = 0; k < 2; k++) {
        own[k] = scan_.within.count(at[k]) != 0 ? f_->newSlot(8, 8) : slotAt(at[k], std::string());
        l->addOp(own[k]);
    }
    for (int k = 0; k < 2; k++)
        if (scan_.within.count(at[k]) != 0) { Value *const v = load(as[k], own[k]); store(v, slotAt(at[k], std::string())); }
    n.pad().accept(*this);
    br(after);
    seal(after);
    cur_ = after;
}

// A pad's own code, whose exceptions end the program.
void Builder::visit(const ::Block &n) {
    const bool scope = enter_ != nullptr && n.unwindCleanup();
    if (scope && ends_ == 0) {
        Function::Region r;
        r.terminate = true;
        ends_ = openRegion(r);
        Block *back = cur_;
        cur_ = enter_->target(static_cast<unsigned>(ends_));
        emit(Op::Call, voidTy())->sym = "_ZSt9terminatev";
        emit(Op::Unreachable, voidTy());
        cur_ = back;
    }
    if (scope) within_.push_back(ends_);
    for (const StmtPtr &s : n.body()) s->accept(*this);
    if (scope) within_.pop_back();
}

// ---- the function ------------------------------------------------------------------------------------------------
std::unique_ptr<Function> Builder::build(std::string *why) {
    const bool object = fn_.returns() != nullptr && fn_.returns()->isStructOrUnion();
    const Type ret = carried(fn_.sretSlot() != 0 ? ptrTy() : object ? wordOf(fn_.returns(), target_) : irType(fn_.returns()), target_);
    std::unique_ptr<Function> holder(new Function(&m_, fn_.symbol(), ret));
    f_ = holder.get();
    f_->isStatic = fn_.isStatic();
    f_->isVariadic = fn_.isVariadic();
    f_->ast = &fn_;
    cur_ = newBlock();
    cur_->sealed = true;
    if (scan_.pads) {
        Block *entry = cur_, *code = newBlock();
        enter_ = f_->newInst(Op::Enter, voidTy());
        enter_->addTarget(code);
        entry->append(enter_);
        code->addPred(entry);
        code->sealed = true;
        cur_ = code;
    }
    const std::size_t hiddenAt = target_.microsoftNames() && fn_.hasThis() && !fn_.params().empty() ? 1 : 0;
    std::size_t at = 0;
    for (const Param &p : fn_.params()) {
        if (fn_.sretSlot() != 0 && at++ == hiddenAt) hidden_ = f_->addArg(ptrTy());
        if (byCopy(p.type, target_)) { Value *const from = f_->addArg(ptrTy()); blockCopy(slotAt(p.offset, std::string()), from, p.type); continue; }
        if (p.type->isStructOrUnion()) {
            const Type own = wordOf(p.type, target_);
            Value *a = f_->addArg(carried(own, target_));
            Value *const word = toType(a, own, false);
            wordObject(word, slotAt(p.offset, std::string()), p.type);
            continue;
        }
        const Type own = irType(p.type);
        Value *a = f_->addArg(carried(own, target_));
        if (a->type() != own) a = toType(a, own, false);
        std::map<int, LocalFacts>::const_iterator l = scan_.locals.find(p.offset);
        if (l != scan_.locals.end() && !l->second.addressed) writeVar(p.offset, cur_, a);
        else store(a, slotAt(p.offset, l != scan_.locals.end() ? l->second.name : std::string()));
    }
    if (fn_.sretSlot() != 0 && hidden_ == nullptr) hidden_ = f_->addArg(ptrTy());
    // the parser reads it by its slot where it builds the result in place
    const std::map<int, LocalFacts>::const_iterator own = scan_.locals.find(fn_.sretSlot());
    if (hidden_ != nullptr && own != scan_.locals.end()) {
        if (!own->second.addressed) writeVar(fn_.sretSlot(), cur_, hidden_);
        else store(hidden_, slotAt(fn_.sretSlot(), std::string()));
    }
    fn_.body().accept(*this);
    // the end of the body: void returns, main returns 0, any other value is undefined there
    if (cur_->terminator() == nullptr) {
        Inst *r = emit(Op::Ret, voidTy());
        if (!ret.isVoid()) r->addOp(fn_.name() == "main" && ret.isInt() ? f_->constInt(ret, 0) : f_->undef(ret));
    }
    for (std::map<std::string, Block *>::iterator it = labels_.begin(); it != labels_.end(); ++it) seal(it->second);
    for (std::size_t i = 0; i < f_->numBlocks(); i++) {
        Block *b = f_->block(i);
        if (!b->sealed) seal(b);
        if (b->terminator() == nullptr) {
            cur_ = b;
            Inst *u = f_->newInst(Op::Unreachable, voidTy());
            b->append(u);
        }
    }
    if (failed_ != nullptr) { *why = failed_; return nullptr; }
    removeUnreachable(*f_);
    if (enter_ != nullptr) {
        // a pad that comes back into the function's code would bring it values the pad does not have
        std::set<const Block *> code;
        std::vector<Block *> work(1, enter_->target(0));
        while (!work.empty()) {
            Block *b = work.back();
            work.pop_back();
            if (code.insert(b).second) for (Block *s : b->succs()) work.push_back(s);
        }
        std::set<const Block *> pads;
        for (unsigned k = 1; k < enter_->numTargets(); k++) work.push_back(enter_->target(k));
        while (!work.empty()) {
            Block *b = work.back();
            work.pop_back();
            if (code.count(b)) { *why = "a handler that goes on"; return nullptr; }
            if (pads.insert(b).second) for (Block *s : b->succs()) work.push_back(s);
        }
    }
    std::vector<Block *> order = reversePostOrder(*f_);
    f_->reorderBlocks(order);
    return holder;
}

} // namespace

// ---- the decline rules -------------------------------------------------------------------------------------------
// **The functions nothing is thrown out of**: every call each makes, its pads' and handlers' apart, is to a function
// of the runtime that throws nothing, to a noexcept one of this unit, or to another of these.
class Calls final : public ::Visitor {
public:
    std::vector<const ::Call *> made;
    void visit(const Num &) override {}
    void visit(const Var &) override {}
    void visit(const StrLit &) override {}
    void visit(const Goto &) override {}
    void visit(const Break &) override {}
    void visit(const Continue &) override {}
    void visit(const FuncletLeave &) override {}
    void visit(const ::Call &n) override {
        made.push_back(&n);
        if (n.callee() != nullptr) n.callee()->accept(*this);
        for (const ExprPtr &a : n.args()) a->accept(*this);
    }
    void visit(const VaStart &n) override { n.list().accept(*this); }
    void visit(const VaArg &n) override { n.list().accept(*this); }
    void visit(const Assign &n) override { n.target().accept(*this); n.value().accept(*this); }
    void visit(const Unary &n) override { n.operand().accept(*this); }
    void visit(const Binary &n) override { n.lhs().accept(*this); n.rhs().accept(*this); }
    void visit(const Postfix &n) override { n.target().accept(*this); }
    void visit(const Cast &n) override { n.value().accept(*this); }
    void visit(const Comma &n) override { n.left().accept(*this); n.right().accept(*this); }
    void visit(const Conditional &n) override { n.cond().accept(*this); n.thenArm().accept(*this); n.elseArm().accept(*this); }
    void visit(const MemberAccess &n) override { n.object().accept(*this); }
    void visit(const ExprStmt &n) override { n.expr().accept(*this); }
    void visit(const Return &n) override { if (n.hasValue()) n.value().accept(*this); }
    void visit(const ::Block &n) override { for (const StmtPtr &s : n.body()) s->accept(*this); }
    void visit(const If &n) override { n.cond().accept(*this); n.thenArm().accept(*this); if (n.elseArm()) n.elseArm()->accept(*this); }
    void visit(const While &n) override { n.cond().accept(*this); n.body().accept(*this); }
    void visit(const DoWhile &n) override { n.body().accept(*this); n.cond().accept(*this); }
    void visit(const For &n) override {
        if (n.init()) n.init()->accept(*this);
        if (n.cond()) n.cond()->accept(*this);
        if (n.step()) n.step()->accept(*this);
        n.body().accept(*this);
    }
    void visit(const Switch &n) override { n.cond().accept(*this); n.body().accept(*this); }
    void visit(const Case &n) override { n.body().accept(*this); }
    void visit(const Label &n) override { n.body().accept(*this); }
    void visit(const Try &n) override { for (const StmtPtr &s : n.body()) s->accept(*this); }
};

std::set<std::string> quietFunctions(const ::Program &program) {
    static const char *const kRuntime[] = {
        "free", "malloc", "calloc", "realloc", "memcpy", "memmove", "memset", "memcmp", "memchr", "strlen", "strcmp", "strncmp",
        "strcpy", "strchr", "abs", "sqrt", "fabs", "_ZdlPv", "_ZdlPvm", "_ZdlPvj", "_ZdaPv", "_ZdaPvm", "_ZdaPvj",
        "??3@YAXPEAX@Z", "??3@YAXPEAX_K@Z", "??_V@YAXPEAX@Z", "??_V@YAXPEAX_K@Z" };
    std::set<std::string> quiet(kRuntime, kRuntime + sizeof kRuntime / sizeof kRuntime[0]);
    std::map<std::string, std::vector<const ::Call *> > calls;
    for (const ::Function &fn : program.functions) {
        Calls c;
        fn.body().accept(c);
        calls[fn.symbol()] = c.made;
        quiet.insert(fn.symbol());
        if (!fn.alias().empty()) { calls[fn.alias()] = c.made; quiet.insert(fn.alias()); }
    }
    std::set<std::string> sealed;
    for (const ::Function &fn : program.functions)
        if (fn.isNoexcept()) { sealed.insert(fn.symbol()); if (!fn.alias().empty()) sealed.insert(fn.alias()); }
    for (bool again = true; again;) {
        again = false;
        for (const std::pair<const std::string, std::vector<const ::Call *> > &f : calls) {
            if (!quiet.count(f.first)) continue;
            for (const ::Call *c : f.second) {
                if (c->callee() == nullptr && (quiet.count(c->symbol()) || sealed.count(c->symbol()))) continue;
                quiet.erase(f.first);
                again = true;
                break;
            }
        }
    }
    return quiet;
}

const char *declineReason(const ::Function &fn, const ::Target &target, bool debug, bool quiet) {
    if (debug) return "-g";
    if (fn.isVariadic()) return "variadic";
    if (((fn.hasLandingPads() && !padsHere(target)) || fn.msUnwindHelp() != 0 || !fn.exceptionSpec().empty()) && !quiet) return "exceptions";
    if (fn.returns() != nullptr && fn.returns()->isStructOrUnion() &&
        byPointer(fn.returns(), fn.hasThis(), target) != (fn.sretSlot() != 0)) return "a struct returned by value";
    if (fn.returns() != nullptr && fn.returns()->isStructOrUnion() && fn.sretSlot() == 0 && wordOf(fn.returns(), target).isVoid())
        return "a struct returned by value";
    if (fn.frameAlign() > 16) return "an over-aligned local";
    for (const Local &l : fn.locals())
        if (l.staticName.empty() && l.type != nullptr && (l.align > 16 || (l.type->isComplete() && !l.type->isVoid() && l.type->align(target) > 16)))
            return "an over-aligned local";
    if (callsAlloca(fn.body())) return "alloca";
    if (holdsAsm(fn.body())) return "asm";
    if (touchesVolatile(fn.body())) return "volatile";
    if (fn.interrupt() != 0) return "interrupt";
    if (fn.returns() != nullptr && fn.returns()->isFloating() && irTypeOf(fn.returns(), target).isVoid())
        return "long double in the x87 unit";
    for (const Param &p : fn.params()) {
        if (p.type == nullptr) return "a parameter the IR has no type for";
        if (p.type->isStructOrUnion()) { if (wordOf(p.type, target).isVoid() && !byCopy(p.type, target)) return "a struct passed by value"; continue; }
        if (irTypeOf(p.type, target).isVoid()) return "a parameter the IR has no type for";
    }
    return nullptr;
}

DataLayout layoutFor(const ::Target &target) {
    DataLayout dl;
    dl.ptrBits = target.sizeOf(Kind::Pointer) * 8;
    dl.intBits = target.sizeOf(Kind::Int) * 8;
    dl.longBits = target.sizeOf(Kind::Long) * 8;
    dl.charSigned = target.plainCharIsSigned();
    return dl;
}

// The unit's own scalars whose address no function takes and no object holds.
std::set<std::string> enclosedScalars(const ::Program &program, const ::Target &target) {
    std::set<std::string> own;
    if (!program.fileAsm.empty()) return own;
    for (const ::Global &g : program.globals)
        if (g.isStatic && g.type != nullptr && g.type->isScalar() && !g.type->isVolatile() && !g.isThreadLocal) own.insert(g.symbol);
    if (own.empty()) return own;
    for (const ::Function &fn : program.functions) {
        Scan scan(target, false);
        fn.body().accept(scan);
        if (scan.unseen) return std::set<std::string>();
        for (const std::string &s : scan.opened) own.erase(s);
    }
    for (const ::Global &g : program.globals) for (const GlobalPiece &x : g.init) own.erase(x.symbol);
    return own;
}

std::unique_ptr<Module> buildModule(const ::Program &program, const ::Target &target, const BuildOptions &options) {
    std::unique_ptr<Module> m(new Module(layoutFor(target)));
    m->program = &program;
    for (const StringLit &s : program.strings) if (s.width == 1) m->texts[s.label] = &s.bytes;
    m->enclosed = enclosedScalars(program, target);
    const std::set<std::string> quiets = quietFunctions(program);
    for (const ::Function &fn : program.functions) {
        const bool quiet = quiets.count(fn.symbol()) != 0;
        const char *why = declineReason(fn, target, options.debug, quiet);
        if (fn.symbol() == program.initFunction || fn.symbol() == program.tlsInitFunction) why = "run once, before main";
        Scan scan(target, quiet);
        if (why == nullptr) {
            for (const Param &p : fn.params()) scan.param(p);
            fn.body().accept(scan);
            scan.settle(fn);
            why = scan.decline;
        }
        if (why != nullptr) { m->declined[fn.symbol()] = why; continue; }
        Builder b(*m, target, fn, scan, quiets);
        std::string failed;
        std::unique_ptr<Function> f = b.build(&failed);
        if (!f) { m->declined[fn.symbol()] = failed; continue; }
        m->add(std::move(f));
    }
    return m;
}

} // namespace ir
