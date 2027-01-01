#include "Ir.h"

#include <algorithm>
#include <cstring>

namespace ir {

// ---- types -------------------------------------------------------------------------------------------------------
int Type::bits(int ptrBits) const {
    switch (kind) {
    case Ty::Void: return 0;
    case Ty::I1:   return 1;
    case Ty::I8:   return 8;
    case Ty::I16:  return 16;
    case Ty::I32:  return 32;
    case Ty::I64:  return 64;
    case Ty::Ptr:  return ptrBits;
    case Ty::F32:  return 32;
    case Ty::F64:  return 64;
    }
    return 0;
}

int Type::bytes(int ptrBits) const {
    const int b = kind == Ty::I1 ? 8 : bits(ptrBits);
    return b / 8 * lanes;
}

Type intOfBits(int n) {
    switch (n) {
    case 1:  return i1();
    case 8:  return i8();
    case 16: return i16();
    case 32: return i32();
    case 64: return i64();
    default: return voidTy();
    }
}

std::string typeName(const Type &t) {
    static const char *const kNames[] = { "void", "i1", "i8", "i16", "i32", "i64", "ptr", "f32", "f64" };
    const std::string e = kNames[static_cast<int>(t.kind)];
    if (t.lanes > 1) return "<" + std::to_string(t.lanes) + " x " + e + ">";
    return e;
}

std::int64_t normalize(std::int64_t v, int bits) {
    if (bits >= 64 || bits <= 0) return v;
    if (bits == 1) return v & 1;
    const std::uint64_t mask = (std::uint64_t(1) << bits) - 1;
    std::uint64_t u = static_cast<std::uint64_t>(v) & mask;
    if (u & (std::uint64_t(1) << (bits - 1))) u |= ~mask;
    return static_cast<std::int64_t>(u);
}

std::uint64_t ConstInt::uvalue(int ptrBits) const {
    const int b = type().bits(ptrBits);
    const std::uint64_t u = static_cast<std::uint64_t>(value_);
    if (b >= 64) return u;
    return u & ((std::uint64_t(1) << b) - 1);
}

// ---- opcodes -----------------------------------------------------------------------------------------------------
const char *opName(Op op) {
    static const char *const kNames[] = {
        "add", "sub", "mul", "sdiv", "udiv", "srem", "urem", "shl", "lshr", "ashr", "and", "or", "xor",
        "fadd", "fsub", "fmul", "fdiv", "fneg",
        "icmp", "fcmp", "select",
        "trunc", "zext", "sext", "fptrunc", "fpext", "sitofp", "uitofp", "fptosi", "fptoui", "ptrtoint", "inttoptr",
        "load", "store", "ptradd",
        "call",
        "phi", "copy",
        "abs", "smin", "smax", "umin", "umax", "mulhis", "mulhiu", "fabs", "sqrt", "memcpy", "memset",
        "splat", "extract", "insert", "landing",
        "ret", "br", "condbr", "switch", "enter", "unreachable",
    };
    static_assert(sizeof kNames / sizeof kNames[0] == static_cast<int>(Op::Count_), "every opcode named");
    return kNames[static_cast<int>(op)];
}

const char *predName(Pred p) {
    static const char *const kNames[] = { "none", "eq", "ne", "slt", "sle", "sgt", "sge", "ult", "ule", "ugt", "uge",
                                          "feq", "fne", "flt", "fle", "fgt", "fge" };
    return kNames[static_cast<int>(p)];
}

bool isTerminator(Op op) { return op >= Op::Ret && op <= Op::Unreachable; }

bool isCommutative(Op op) {
    switch (op) {
    case Op::Add: case Op::Mul: case Op::And: case Op::Or: case Op::Xor:
    case Op::FAdd: case Op::FMul:
    case Op::SMin: case Op::SMax: case Op::UMin: case Op::UMax:
        return true;
    default:
        return false;
    }
}

bool isBinaryArith(Op op) {
    return (op >= Op::Add && op <= Op::Xor) || (op >= Op::FAdd && op <= Op::FDiv) || (op >= Op::SMin && op <= Op::UMax);
}

bool isCast(Op op) { return op >= Op::Trunc && op <= Op::IntToPtr; }

Pred swapPred(Pred p) {
    switch (p) {
    case Pred::Slt: return Pred::Sgt;
    case Pred::Sle: return Pred::Sge;
    case Pred::Sgt: return Pred::Slt;
    case Pred::Sge: return Pred::Sle;
    case Pred::Ult: return Pred::Ugt;
    case Pred::Ule: return Pred::Uge;
    case Pred::Ugt: return Pred::Ult;
    case Pred::Uge: return Pred::Ule;
    case Pred::FLt: return Pred::FGt;
    case Pred::FLe: return Pred::FGe;
    case Pred::FGt: return Pred::FLt;
    case Pred::FGe: return Pred::FLe;
    default:        return p;      // eq, ne, feq, fne
    }
}

Pred invertPred(Pred p) {
    switch (p) {
    case Pred::Eq:  return Pred::Ne;
    case Pred::Ne:  return Pred::Eq;
    case Pred::Slt: return Pred::Sge;
    case Pred::Sle: return Pred::Sgt;
    case Pred::Sgt: return Pred::Sle;
    case Pred::Sge: return Pred::Slt;
    case Pred::Ult: return Pred::Uge;
    case Pred::Ule: return Pred::Ugt;
    case Pred::Ugt: return Pred::Ule;
    case Pred::Uge: return Pred::Ult;
    case Pred::FEq: return Pred::FNe;
    case Pred::FNe: return Pred::FEq;
    default:        return Pred::None;   // !(a < b) is not a C compare when a NaN may be there
    }
}

// ---- values ------------------------------------------------------------------------------------------------------
void Value::replaceAllUsesWith(Value *v) {
    if (v == this) return;
    while (!uses_.empty()) {
        const Use u = uses_.back();
        u.user->setOp(u.index, v);
    }
}

Inst::~Inst() {}

void Inst::addOp(Value *v) {
    const unsigned i = static_cast<unsigned>(ops_.size());
    ops_.push_back(v);
    usePos_.push_back(static_cast<unsigned>(v->uses_.size()));
    v->uses_.push_back(Use{ this, i });
}

void Inst::setOp(unsigned i, Value *v) {
    Value *old = ops_[i];
    if (old == v) return;
    Value *o = old;
    const unsigned pos = usePos_[i];
    const Use last = o->uses_.back();
    o->uses_[pos] = last;
    last.user->usePos_[last.index] = pos;
    o->uses_.pop_back();
    ops_[i] = v;
    usePos_[i] = static_cast<unsigned>(v->uses_.size());
    v->uses_.push_back(Use{ this, i });
}

void Inst::removeOp(unsigned i) {
    {
        Value *o = ops_[i];
        const unsigned pos = usePos_[i];
        const Use last = o->uses_.back();
        o->uses_[pos] = last;
        last.user->usePos_[last.index] = pos;
        o->uses_.pop_back();
    }
    ops_.erase(ops_.begin() + i);
    usePos_.erase(usePos_.begin() + i);
    for (unsigned j = i; j < ops_.size(); j++) ops_[j]->uses_[usePos_[j]].index = j;
}

void Inst::dropOps() {
    while (!ops_.empty()) removeOp(static_cast<unsigned>(ops_.size() - 1));
}

bool Inst::hasSideEffects() const {
    switch (op_) {
    case Op::Store: case Op::Call: case Op::MemCpy: case Op::MemSet: case Op::Landing:
        return true;
    default:
        return isTerminator();
    }
}

bool Inst::readsMemory() const { return op_ == Op::Load || op_ == Op::Call || op_ == Op::MemCpy; }

bool Inst::writesMemory() const {
    return op_ == Op::Store || op_ == Op::Call || op_ == Op::MemCpy || op_ == Op::MemSet || op_ == Op::Landing;
}

bool Inst::mayTrap() const {
    switch (op_) {
    case Op::SDiv: case Op::SRem: {
        const Value *d = ops_[1];
        if (!d->isConstInt()) return true;
        const std::int64_t v = static_cast<const ConstInt *>(d)->value();
        return v == 0 || v == -1;          // INT_MIN / -1 overflows
    }
    case Op::UDiv: case Op::URem: {
        const Value *d = ops_[1];
        return !d->isConstInt() || static_cast<const ConstInt *>(d)->value() == 0;
    }
    default:
        return false;
    }
}

bool Inst::isPure() const { return !hasSideEffects() && !readsMemory() && !mayTrap(); }

// ---- blocks ------------------------------------------------------------------------------------------------------
Inst *Block::firstNonPhi() const {
    Inst *i = first_;
    while (i != nullptr && i->isPhi()) i = i->next_;
    return i;
}

std::size_t Block::size() const {
    std::size_t n = 0;
    for (Inst *i = first_; i != nullptr; i = i->next_) n++;
    return n;
}

void Block::append(Inst *i) { insertBefore(i, nullptr); }

void Block::insertBefore(Inst *i, Inst *before) {
    i->parent_ = this;
    if (before == nullptr) {
        i->prev_ = last_;
        i->next_ = nullptr;
        if (last_ != nullptr) last_->next_ = i; else first_ = i;
        last_ = i;
        return;
    }
    i->next_ = before;
    i->prev_ = before->prev_;
    if (before->prev_ != nullptr) before->prev_->next_ = i; else first_ = i;
    before->prev_ = i;
}

void Block::insertAfter(Inst *i, Inst *after) {
    if (after == nullptr) { insertBefore(i, first_); return; }
    insertBefore(i, after->next_);
}

void Block::unlink(Inst *i) {
    if (i->prev_ != nullptr) i->prev_->next_ = i->next_; else first_ = i->next_;
    if (i->next_ != nullptr) i->next_->prev_ = i->prev_; else last_ = i->prev_;
    i->prev_ = i->next_ = nullptr;
    i->parent_ = nullptr;
}

int Block::predIndex(const Block *p) const {
    for (std::size_t i = 0; i < preds_.size(); i++)
        if (preds_[i] == p) return static_cast<int>(i);
    return -1;
}

std::vector<Block *> Block::succs() const {
    Inst *t = terminator();
    if (t == nullptr) return std::vector<Block *>();
    return std::vector<Block *>(t->targets().begin(), t->targets().end());
}

void Block::removePred(unsigned i) {
    preds_.erase(preds_.begin() + i);
    for (Inst *p = first_; p != nullptr && p->isPhi(); p = p->next_)
        if (i < p->numOps()) p->removeOp(i);
}

std::vector<Inst *> Block::phis() const {
    std::vector<Inst *> out;
    for (Inst *p = first_; p != nullptr && p->isPhi(); p = p->next_) out.push_back(p);
    return out;
}

// ---- functions ---------------------------------------------------------------------------------------------------
Function::~Function() {
    for (Value *v : values_) v->~Value();
}

void *Function::allocate(std::size_t bytes) {
    bytes = (bytes + 15) & ~std::size_t(15);
    if (bytes > left_) {
        // chunks grow with the function: a small one first, so that a function of a few instructions takes little
        const std::size_t want = chunks_.empty() ? 4096 : chunks_.size() < 4 ? 16384 : 65536;
        const std::size_t size = bytes > want ? bytes : want;
        chunks_.push_back(std::unique_ptr<unsigned char[]>(new unsigned char[size + 15]));
        const std::uintptr_t p = reinterpret_cast<std::uintptr_t>(chunks_.back().get());
        free_ = reinterpret_cast<unsigned char *>((p + 15) & ~std::uintptr_t(15));
        left_ = size;
    }
    void *at = free_;
    free_ += bytes;
    left_ -= bytes;
    return at;
}

Arg *Function::addArg(Type t) {
    Arg *a = make<Arg>(t, static_cast<int>(args_.size()));
    args_.push_back(a);
    return a;
}

Block *Function::newBlock() {
    blocks_.push_back(std::unique_ptr<Block>(new Block(this, nextBlock_++)));
    return blocks_.back().get();
}

std::vector<Block *> Function::blockList() const {
    std::vector<Block *> out;
    out.reserve(blocks_.size());
    for (const std::unique_ptr<Block> &b : blocks_) out.push_back(b.get());
    return out;
}

void Function::eraseBlock(Block *b) {
    if (Inst *t = b->terminator())
        while (t->numTargets() > 0) removeEdge(b, t->numTargets() - 1);
    for (Inst *i = b->first(); i != nullptr;) {
        Inst *n = i->next();
        if (i->hasUses()) i->replaceAllUsesWith(undef(i->type()));
        erase(i);
        i = n;
    }
    for (std::size_t k = 0; k < blocks_.size(); k++)
        if (blocks_[k].get() == b) {
            dead_.push_back(std::move(blocks_[k]));
            blocks_.erase(blocks_.begin() + k);
            break;
        }
}

void Function::reorderBlocks(const std::vector<Block *> &order) {
    std::vector<std::unique_ptr<Block> > out;
    out.reserve(blocks_.size());
    for (Block *b : order)
        for (std::unique_ptr<Block> &p : blocks_)
            if (p.get() == b) { out.push_back(std::move(p)); break; }
    for (std::unique_ptr<Block> &p : blocks_)
        if (p) out.push_back(std::move(p));       // any the order left out keep their place at the end
    blocks_ = std::move(out);
}

void Function::moveBlockAfter(Block *b, Block *after) {
    std::size_t from = 0;
    while (from < blocks_.size() && blocks_[from].get() != b) from++;
    if (from == blocks_.size()) return;
    std::unique_ptr<Block> keep = std::move(blocks_[from]);
    blocks_.erase(blocks_.begin() + from);
    std::size_t to = 0;
    while (to < blocks_.size() && blocks_[to].get() != after) to++;
    blocks_.insert(blocks_.begin() + (to == blocks_.size() ? to : to + 1), std::move(keep));
}

Inst *Function::newInst(Op op, Type t) {
    Inst *i = make<Inst>(op, t);
    if (op == Op::Load) i->memType = t;
    return i;
}

void Function::erase(Inst *i) {
    if (i->parent() != nullptr) i->parent()->unlink(i);
    i->dropOps();
    i->targets_.clear();
    i->erased_ = true;
}

// ---- the constants: an open hash table (linear probing) of the values themselves -------------------------------
static std::uint64_t constKey(Value::Kind kind, Type t, std::uint64_t bits) {
    std::uint64_t h = bits * 0x9e3779b97f4a7c15ull;
    h ^= (static_cast<std::uint64_t>(kind) << 16 | static_cast<std::uint64_t>(t.kind) << 8 | t.lanes) * 0xc2b2ae3d27d4eb4full;
    return h ^ (h >> 29);
}

static std::uint64_t constBits(const Value *v) {
    if (v->isConstInt()) return static_cast<std::uint64_t>(static_cast<const ConstInt *>(v)->value());
    if (v->isConstFP()) {
        const double d = static_cast<const ConstFP *>(v)->value();
        std::uint64_t b;
        std::memcpy(&b, &d, sizeof b);
        return b;
    }
    return 0;
}

Value *Function::findConst(std::uint64_t key, Type t, std::uint64_t bits, Value::Kind kind) {
    if (consts_.empty()) return nullptr;
    const std::size_t mask = consts_.size() - 1;
    for (std::size_t k = static_cast<std::size_t>(key) & mask;; k = (k + 1) & mask) {
        Value *c = consts_[k];
        if (c == nullptr) return nullptr;
        if (c->kind() == kind && c->type() == t && constBits(c) == bits) return c;
    }
}

void Function::addConst(std::uint64_t key, Value *v) {
    if ((constCount_ + 1) * 2 > consts_.size()) {
        std::vector<Value *> old;
        old.swap(consts_);
        consts_.assign(old.empty() ? 32 : old.size() * 2, nullptr);
        constCount_ = 0;
        for (Value *c : old)
            if (c != nullptr) addConst(constKey(c->kind(), c->type(), constBits(c)), c);
    }
    const std::size_t mask = consts_.size() - 1;
    std::size_t k = static_cast<std::size_t>(key) & mask;
    while (consts_[k] != nullptr) k = (k + 1) & mask;
    consts_[k] = v;
    constCount_++;
}

Value *Function::constInt(Type t, std::int64_t v) {
    v = normalize(v, t.bits(module_ != nullptr ? module_->ptrBits() : 64));
    const std::uint64_t bits = static_cast<std::uint64_t>(v);
    const std::uint64_t key = constKey(Value::Kind::ConstInt, t, bits);
    if (Value *c = findConst(key, t, bits, Value::Kind::ConstInt)) return c;
    Value *c = make<ConstInt>(t, v);
    addConst(key, c);
    return c;
}

Value *Function::constFP(Type t, double v) {
    if (t.kind == Ty::F32) v = static_cast<double>(static_cast<float>(v));
    std::uint64_t bits;
    std::memcpy(&bits, &v, sizeof bits);
    const std::uint64_t key = constKey(Value::Kind::ConstFP, t, bits);
    if (Value *c = findConst(key, t, bits, Value::Kind::ConstFP)) return c;
    Value *c = make<ConstFP>(t, v);
    addConst(key, c);
    return c;
}

Value *Function::undef(Type t) {
    const std::uint64_t key = constKey(Value::Kind::Undef, t, 0);
    if (Value *u = findConst(key, t, 0, Value::Kind::Undef)) return u;
    Value *u = make<Undef>(t);
    addConst(key, u);
    return u;
}

Global *Function::global(const std::string &name, bool isFunction) {
    std::map<std::string, Global *>::iterator it = globals_.find(name);
    if (it != globals_.end()) return it->second;
    Global *g = make<Global>(name, isFunction);
    globals_[name] = g;
    return g;
}

Slot *Function::newSlot(int size, int align) {
    Slot *s = make<Slot>(static_cast<int>(slots_.size()), size, align);
    slots_.push_back(s);
    return s;
}

int Function::renumber() {
    int n = 0;
    for (Arg *a : args_) a->setId(n++);
    for (const std::unique_ptr<Block> &b : blocks_)
        for (Inst *i = b->first(); i != nullptr; i = i->next()) i->setId(n++);
    for (Value *v : values_) {
        if (v->isArg()) continue;
        if (v->isInst()) {
            const Inst *i = static_cast<const Inst *>(v);
            if (i->parent() != nullptr) continue;
        }
        v->setId(n++);
    }
    nextId_ = n;
    return n;
}

std::size_t Function::instCount() const {
    std::size_t n = 0;
    for (const std::unique_ptr<Block> &b : blocks_) n += b->size();
    return n;
}

Function *Module::find(const std::string &name) const {
    if (byName_.size() != functions.size()) {
        byName_.clear();
        for (const std::unique_ptr<Function> &f : functions) byName_.emplace(f->name(), f.get());
        if (byName_.size() != functions.size()) {
            // two of one name (cannot be in C, but then the first, as before)
            for (const std::unique_ptr<Function> &f : functions)
                if (f->name() == name) return f.get();
            return nullptr;
        }
    }
    std::unordered_map<std::string, Function *>::const_iterator it = byName_.find(name);
    return it != byName_.end() ? it->second : nullptr;
}

Function *Module::add(std::unique_ptr<Function> f) {
    functions.push_back(std::move(f));
    return functions.back().get();
}

// ---- editing the CFG ---------------------------------------------------------------------------------------------
void replaceTerminator(Block *b, Inst *term) {
    if (Inst *old = b->terminator()) b->parent()->erase(old);
    b->append(term);
}

void removeEdge(Block *b, unsigned targetIndex) {
    Inst *t = b->terminator();
    Block *to = t->target(targetIndex);
    t->removeTarget(targetIndex);
    if (t->op() == Op::Switch && targetIndex > 0) t->caseValues.erase(t->caseValues.begin() + (targetIndex - 1));
    const int k = to->predIndex(b);
    if (k >= 0) to->removePred(static_cast<unsigned>(k));
}

void redirectEdge(Block *b, unsigned targetIndex, Block *to, const std::function<Value *(Inst *)> &phiValue) {
    Inst *t = b->terminator();
    Block *old = t->target(targetIndex);
    const int k = old->predIndex(b);
    if (k >= 0) old->removePred(static_cast<unsigned>(k));
    t->setTarget(targetIndex, to);
    to->addPred(b);
    if (phiValue)
        for (Inst *p : to->phis()) p->addOp(phiValue(p));
}

Block *splitEdge(Block *b, unsigned targetIndex) {
    Function *f = b->parent();
    Inst *t = b->terminator();
    Block *to = t->target(targetIndex);
    Block *mid = f->newBlock();
    f->moveBlockAfter(mid, b);
    Inst *br = f->newInst(Op::Br, voidTy());
    br->addTarget(to);
    mid->append(br);
    mid->addPred(b);
    mid->sealed = true;
    t->setTarget(targetIndex, mid);
    const int k = to->predIndex(b);
    if (k >= 0) to->replacePred(static_cast<unsigned>(k), mid);
    return mid;
}

std::vector<Block *> reversePostOrder(const Function &f) {
    std::vector<Block *> post;
    Block *entry = f.entry();
    if (entry == nullptr) return post;
    for (std::size_t i = 0; i < f.numBlocks(); i++) f.block(i)->mark = 0;
    // an explicit stack of (block, next successor to visit)
    std::vector<std::pair<Block *, unsigned> > stack;
    entry->mark = 1;
    stack.push_back(std::make_pair(entry, 0u));
    while (!stack.empty()) {
        Block *b = stack.back().first;
        Inst *t = b->terminator();
        const unsigned n = t != nullptr ? t->numTargets() : 0;
        if (stack.back().second < n) {
            // the last successor first, so that the first - a branch's taken arm, a loop's body - comes first in the
            // reverse post-order
            Block *s = t->target(n - 1 - stack.back().second++);
            if (s->mark == 0) {
                s->mark = 1;
                stack.push_back(std::make_pair(s, 0u));
            }
            continue;
        }
        post.push_back(b);
        stack.pop_back();
    }
    std::reverse(post.begin(), post.end());
    return post;
}

bool removeUnreachable(Function &f) {
    std::vector<Block *> live = reversePostOrder(f);     // marks reachable blocks 1
    if (live.size() == f.numBlocks()) return false;
    std::vector<Block *> dead;
    for (std::size_t i = 0; i < f.numBlocks(); i++)
        if (f.block(i)->mark == 0) dead.push_back(f.block(i));
    // first the edges out of the dead blocks, so that live phis lose their operands for them
    for (Block *b : dead)
        if (Inst *t = b->terminator())
            while (t->numTargets() > 0) removeEdge(b, t->numTargets() - 1);
    for (Block *b : dead)
        for (Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->hasUses()) i->replaceAllUsesWith(f.undef(i->type()));
    for (Block *b : dead) f.eraseBlock(b);
    return true;
}

} // namespace ir
