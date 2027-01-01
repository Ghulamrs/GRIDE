// **x86-64 instruction selection from the optimizer group's IR** (Setup 1.10.49, the design's stage S2; the contract
// is optimizer/lower/Lowering.h). Each function the IR holds - out of SSA, its registers allocated by the group's
// linear scan with the description below - is written here as the walker's spelling takes instructions, so the x86
// peephole optimizer (Optimizer.cpp) still runs after it; a function the IR declined, one with an instruction this
// lowering does not take, and one whose loops the walker writes four elements a turn or turn by turn is the walker's.
// The ABI, the frame's shape (rbp, the registers pushed under it, Microsoft's XMM saves) and the unwind data are the
// walker's own scheme; the frame's contents - the IR's slots, the spill slots, the outgoing arguments - are laid out
// here. The scheme is the usual one of a tree-less selector over virtual registers (operands folded into x86's
// addressing modes, compares into the branch or the cmov that reads their flags); the code is c90's.

#include "Peephole.h"
#include "X86_64Linux.h"
#include "X86_64Windows.h"

#include "../Ast.h"
#include "../Type.h"
#include "../ir/Ir.h"
#include "../ir/analysis/Dom.h"
#include "../ir/loop/Loops.h"
#include "../ir/Pipeline.h"
#include "../ir/Target.h"
#include "../ir/lower/Lowering.h"
#include "../ir/scalar/Passes.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {

enum Hw : int { RAX = 0, RCX, RDX, RBX, RSP, RBP, RSI, RDI, R8, R9, R10, R11, R12, R13, R14, R15, XMM0 = 16, X15 = 31 };

const char *const kGpr64[16] = { "%rax", "%rcx", "%rdx", "%rbx", "%rsp", "%rbp", "%rsi", "%rdi",
                                 "%r8", "%r9", "%r10", "%r11", "%r12", "%r13", "%r14", "%r15" };
const char *const kGpr32[16] = { "%eax", "%ecx", "%edx", "%ebx", "%esp", "%ebp", "%esi", "%edi",
                                 "%r8d", "%r9d", "%r10d", "%r11d", "%r12d", "%r13d", "%r14d", "%r15d" };
const char *const kGpr16[16] = { "%ax", "%cx", "%dx", "%bx", "%sp", "%bp", "%si", "%di",
                                 "%r8w", "%r9w", "%r10w", "%r11w", "%r12w", "%r13w", "%r14w", "%r15w" };
const char *const kGpr8[16] = { "%al", "%cl", "%dl", "%bl", "%spl", "%bpl", "%sil", "%dil",
                                "%r8b", "%r9b", "%r10b", "%r11b", "%r12b", "%r13b", "%r14b", "%r15b" };
const char *const kXmm[16] = { "%xmm0", "%xmm1", "%xmm2", "%xmm3", "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                               "%xmm8", "%xmm9", "%xmm10", "%xmm11", "%xmm12", "%xmm13", "%xmm14", "%xmm15" };

const char *gpr(int hw, int bytes) {
    switch (bytes) {
    case 1: return kGpr8[hw];
    case 2: return kGpr16[hw];
    case 4: return kGpr32[hw];
    default: return kGpr64[hw];
    }
}
const char *xmm(int hw) { return kXmm[hw - XMM0]; }

// A memcpy or memset written in place: a constant count, a multiple of 4, of at most 64 bytes; any other is a call.
bool memInline(const ir::Inst &i) {
    if (i.op() != ir::Op::MemCpy && i.op() != ir::Op::MemSet) return false;
    const ir::Value *n = i.op(2);
    if (!n->isConstInt()) return false;
    const std::int64_t k = static_cast<const ir::ConstInt *>(n)->value();
    if (k < 0 || k > 64 || k % 4 != 0) return false;
    return i.op() == ir::Op::MemCpy || i.op(1)->isConstInt();
}

// **The description the allocator works from.** Its order is its preference: the registers a call does not keep
// first (nothing to save in the prologue), then the ones it does. r10 and r11 are the lowering's own scratch registers
// (an operand reloaded from its spill slot, a constant of 64 bits, a cycle of moves broken), xmm15 the floating one.
class X86TargetInfo final : public ir::TargetInfo {
public:
    X86TargetInfo(const ir::DataLayout &dl, bool windows) : TargetInfo(dl), windows_(windows) {
        static const int kWin[] = { RAX, RCX, RDX, R8, R9, RBX, RSI, RDI, R12, R13, R14, R15, R10, R11, RSP, RBP };
        static const int kSysV[] = { RAX, RCX, RDX, RSI, RDI, R8, R9, RBX, R12, R13, R14, R15, R10, R11, RSP, RBP };
        const int *order = windows ? kWin : kSysV;
        for (int k = 0; k < 16; k++) {
            const int h = order[k];
            ir::PhysReg r;
            r.name = kGpr64[h] + 1;
            r.cls = ir::RegClass::Int;
            r.calleeSaved = h == RBX || h == RBP || h == RSP || h >= R12 || (windows && (h == RSI || h == RDI));
            r.allocatable = !(h == R10 || h == R11 || h == RSP || h == RBP);
            regs_.push_back(r);
            hw_.push_back(h);
        }
        for (int k = 0; k < 16; k++) {
            ir::PhysReg r;
            r.name = kXmm[k] + 1;
            r.cls = ir::RegClass::Float;
            r.calleeSaved = windows && k >= 6;
            // Microsoft: at most eight of xmm6-xmm15 saved, the most the prologue's unwind data says (one small allocation)
            r.allocatable = k != 15 && !(windows && k == 14);
            regs_.push_back(r);
            hw_.push_back(XMM0 + k);
        }
        for (std::size_t i = 0; i < hw_.size(); i++) index_[hw_[i]] = static_cast<int>(i);
        // the allocator's hints: arguments kept where they arrive, values made where a call or the return wants them
        if (windows)
            setCallingConvention({ "rcx", "rdx", "r8", "r9" }, { "xmm0", "xmm1", "xmm2", "xmm3" }, true, "rax", "xmm0");
        else
            setCallingConvention({ "rdi", "rsi", "rdx", "rcx", "r8", "r9" },
                                 { "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7" }, false, "rax", "xmm0");
    }
    const char *name() const override { return windows_ ? "x86_64-windows" : "x86_64-linux"; }
    bool windows() const { return windows_; }
    int hw(int index) const { return hw_[static_cast<std::size_t>(index)]; }
    int index(int hw) const { return index_[hw]; }

    void clobbers(const ir::Inst &i, std::vector<int> &regs) const override {
        if (i.op() == ir::Op::Call || ((i.op() == ir::Op::MemCpy || i.op() == ir::Op::MemSet) && !memInline(i))) {
            for (std::size_t k = 0; k < regs_.size(); k++)
                if (!regs_[k].calleeSaved && regs_[k].allocatable) regs.push_back(static_cast<int>(k));
            return;
        }
        switch (i.op()) {
        case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem:
            regs.push_back(index_[RAX]);
            regs.push_back(index_[RDX]);
            break;
        case ir::Op::Shl: case ir::Op::LShr: case ir::Op::AShr:
            if (!i.op(1)->isConstInt()) regs.push_back(index_[RCX]);
            break;
        default:
            break;
        }
    }
    bool hasInstruction(ir::Op op, ir::Type t) const override {
        if (op == ir::Op::Sqrt) return t == ir::f64();
        return TargetInfo::hasInstruction(op, t);
    }
    bool cheapSelect(ir::Type t) const override { return !t.isFloat() && !t.isVector(); }
    bool comparesSetFlags() const override { return true; }
    bool hasScaledIndex() const override { return true; }
    // a switch of up to 8 sparse cases is one chain of tests: a balanced tree's first branches predict worse
    // (text_scan: 1.5x the chain's time)
    int switchChainLimit() const override { return 8; }
    int vectorBits() const override { return 128; }
    // the IR's vectoriser on x86 is stage S5: until then the walker's loops of four elements a turn stay
    bool vectorizeAt(int level) const override { (void)level; return false; }

private:
    bool windows_;
    std::vector<int> hw_;
    int index_[32] = {};
};

// ---- the IR made ready for x86's addressing modes (a pass of the group's Late stage, x86 only) --------------------
// - An index `(i64) (i << k)` or `(i64) (i + c)` of an int i becomes `((i64) i) << k`, `((i64) i) + c`: then the
//   element's address is one `[base + index*scale + disp]`. The two differ only where the int arithmetic overflows,
//   which a valid subscript of an object under 2 GB never does.
// - A global array indexed by a variable has its address in a register: one copy at the entry, which a loop then
//   reads (x86 has no `rip`-relative address with an index).
ir::Value *widenIndex(ir::Function &f, ir::Value *v, ir::Inst *before, int depth) {
    ir::Inst *s = ir::asInst(v, ir::Op::SExt);
    if (s == nullptr || depth > 3 || s->type() != ir::i64() || s->op(0)->type() != ir::i32()) return nullptr;
    ir::Inst *in = ir::asInst(s->op(0));
    if (in == nullptr || in->numOps() != 2 || !in->op(1)->isConstInt()) return nullptr;
    const std::int64_t k = static_cast<ir::ConstInt *>(in->op(1))->value();
    if (in->op() == ir::Op::Shl) { if (k < 1 || k > 3) return nullptr; }
    // (not + INT_MIN: that is also i - INT_MIN, i + 2^31, which a valid subscript can be)
    else if (in->op() != ir::Op::Add || k == INT32_MIN) return nullptr;
    // the sign extension of i: one already made earlier in this block, else a new one
    ir::Inst *x = nullptr;
    for (ir::Inst *k = before->parent()->first(); k != nullptr && k != before && x == nullptr; k = k->next())
        if (k->op() == ir::Op::SExt && k->type() == ir::i64() && k->op(0) == in->op(0)) x = k;
    const bool made = x == nullptr;
    if (made) {
        x = f.newInst(ir::Op::SExt, ir::i64());
        x->addOp(in->op(0));
        before->parent()->insertBefore(x, before);
    }
    ir::Value *inner = widenIndex(f, x, before, depth + 1);
    ir::Value *base = x;
    if (inner != nullptr) { base = inner; if (made && !x->hasUses()) f.erase(x); }
    ir::Inst *w = f.newInst(in->op(), ir::i64());
    w->addOp(base);
    w->addOp(f.constInt(ir::i64(), k));
    before->parent()->insertBefore(w, before);
    return w;
}

bool x86Prepare(ir::Function &f, ir::PassContext &cx) {
    if (std::strncmp(cx.target.name(), "x86_64", 6) != 0) return false;
    bool changed = false;
    std::vector<ir::Inst *> adds;
    for (ir::Block *b : f.blockList())
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->op() == ir::Op::PtrAdd) adds.push_back(i);
    for (ir::Inst *p : adds) {
        ir::Value *old = p->op(1);
        ir::Value *w = widenIndex(f, old, p, 0);
        if (w == nullptr) continue;
        p->setOp(1, w);
        if (ir::Inst *o = ir::asInst(old)) if (!o->hasUses()) ir::eraseDead(f, o);
        changed = true;
    }
    const ir::DomTree dom(f);
    const ir::LoopInfo loops(f, dom);
    if (!loops.empty()) {
        const ir::Inst *enter = f.entry()->terminator();
        const ir::Block *code = enter != nullptr && enter->numTargets() > 1 && enter->numOps() == 0 ? enter->target(0) : f.entry();
        std::vector<std::pair<ir::Value *, std::vector<ir::Inst *> > > held;
        for (ir::Inst *p : adds) {
            if (p->parent() == nullptr || !p->op(0)->isGlobal() || p->op(1)->isConstInt() || !dom.dominates(code, p->parent())) continue;
            std::size_t k = 0;
            while (k < held.size() && held[k].first != p->op(0)) k++;
            if (k == held.size()) held.push_back(std::make_pair(p->op(0), std::vector<ir::Inst *>()));
            held[k].second.push_back(p);
        }
        for (const std::pair<ir::Value *, std::vector<ir::Inst *> > &h : held) {
            // where every use is reached through, outside any loop
            ir::Block *b = h.second[0]->parent();
            for (ir::Inst *p : h.second) b = dom.common(b, p->parent());
            while (loops.loopOf(b) != nullptr && dom.idom(b) != nullptr) b = dom.idom(b);
            ir::Inst *before = b->terminator();
            for (ir::Inst *i = b->first(); i != nullptr && before == b->terminator(); i = i->next())
                if (std::find(h.second.begin(), h.second.end(), i) != h.second.end()) before = i;
            ir::Inst *c = f.newInst(ir::Op::Copy, ir::ptrTy());
            c->addOp(h.first);
            b->insertBefore(c, before);
            for (ir::Inst *p : h.second) p->setOp(0, c);
            changed = true;
        }
    }
    return changed;
}

const ir::RegisterPass kX86Prepare("x86-addresses", ir::Stage::Late, 1, x86Prepare, 100);

// **How much of a function's work its walker loops are**: the operations of its statements, each times the turns its
// loops make - as written where both ends are constants, else 64.
class LoopWork final : public Visitor {
public:
    explicit LoopWork(std::function<bool(const For &)> own) : own_(std::move(own)) {}
    double own = 0, rest = 0;
    void visit(const Num &) override {}
    void visit(const Var &) override {}
    void visit(const Assign &n) override { op(); n.target().accept(*this); n.value().accept(*this); }
    void visit(const Unary &n) override { op(); n.operand().accept(*this); }
    void visit(const Binary &n) override { op(); n.lhs().accept(*this); n.rhs().accept(*this); }
    void visit(const Postfix &n) override { op(); n.target().accept(*this); }
    void visit(const Call &n) override { for (int k = 0; k < 8; k++) op(); for (const ExprPtr &a : n.args()) a->accept(*this); }
    void visit(const Cast &n) override { n.value().accept(*this); }
    void visit(const StrLit &) override {}
    void visit(const VaStart &) override { op(); }
    void visit(const VaArg &) override { op(); }
    void visit(const MemberAccess &n) override { n.object().accept(*this); }
    void visit(const ExprStmt &n) override { n.expr().accept(*this); }
    void visit(const Return &n) override { if (n.hasValue()) n.value().accept(*this); }
    void visit(const Block &n) override { for (const StmtPtr &s : n.body()) s->accept(*this); }
    void visit(const If &n) override {
        op();
        n.cond().accept(*this);
        n.thenArm().accept(*this);
        if (n.elseArm()) n.elseArm()->accept(*this);
    }
    void visit(const While &n) override { loop(64, false, &n.cond(), nullptr, n.body()); }
    void visit(const DoWhile &n) override { loop(64, false, &n.cond(), nullptr, n.body()); }
    void visit(const For &n) override {
        if (n.init()) n.init()->accept(*this);
        loop(turns(n), own_(n), n.cond(), n.step(), n.body());
    }
    void visit(const Switch &n) override { op(); n.cond().accept(*this); n.body().accept(*this); }
    void visit(const Case &n) override { n.body().accept(*this); }
    void visit(const Goto &) override {}
    void visit(const Label &n) override { n.body().accept(*this); }
    void visit(const Conditional &n) override {
        op();
        n.cond().accept(*this);
        n.thenArm().accept(*this);
        n.elseArm().accept(*this);
    }
    void visit(const Comma &n) override { n.left().accept(*this); n.right().accept(*this); }
    void visit(const Break &) override {}
    void visit(const Continue &) override {}
    void visit(const FuncletLeave &) override {}
    void visit(const Try &n) override { for (const StmtPtr &s : n.body()) s->accept(*this); }

private:
    std::function<bool(const For &)> own_;
    double times_ = 1;
    bool inOwn_ = false;
    void op() { (inOwn_ ? own : rest) += times_; }
    static bool constant(const Expr &e, long long &v) {
        const Cast *c = dynamic_cast<const Cast *>(&e);
        if (c != nullptr) return constant(c->value(), v);
        const Num *n = dynamic_cast<const Num *>(&e);
        if (n == nullptr || (n->type() != nullptr && n->type()->isFloating())) return false;
        v = n->value();
        return true;
    }
    static double turns(const For &n) {
        const ExprStmt *first = dynamic_cast<const ExprStmt *>(n.init());
        const Assign *set = first != nullptr ? dynamic_cast<const Assign *>(&first->expr()) : nullptr;
        const Binary *test = dynamic_cast<const Binary *>(n.cond());
        long long from, to;
        if (set == nullptr || test == nullptr || (test->op() != BinOp::Lt && test->op() != BinOp::Le)) return 64;
        if (!constant(set->value(), from) || !constant(test->rhs(), to)) return 64;
        return static_cast<double>(std::max(1LL, to - from + (test->op() == BinOp::Le ? 1 : 0)));
    }
    void loop(double turns, bool mine, const Expr *cond, const Expr *step, const Stmt &body) {
        const double times = times_;
        const bool in = inOwn_;
        times_ *= turns;
        inOwn_ = inOwn_ || mine;
        if (cond != nullptr) cond->accept(*this);
        if (step != nullptr) step->accept(*this);
        body.accept(*this);
        times_ = times;
        inOwn_ = in;
    }
};

int bytesOf(ir::Type t) {
    switch (t.kind) {
    case ir::Ty::I1: return 4;
    case ir::Ty::I8: return 1;
    case ir::Ty::I16: return 2;
    case ir::Ty::I32: return 4;
    case ir::Ty::F32: return 4;
    default: return 8;
    }
}
// the width an integer operation is done at: 32 bits for anything narrower
int opWidth(ir::Type t) { return bytesOf(t) == 8 ? 8 : 4; }
bool fits32(std::int64_t v) { return v >= INT32_MIN && v <= INT32_MAX; }
std::int64_t intValue(const ir::Value *v) {
    return v->isConstInt() ? static_cast<const ir::ConstInt *>(v)->value() : 0;
}

// A condition the flags hold: an integer one (its jcc/setcc/cmov suffix), or a floating equality, which needs ZF and PF.
struct Cc {
    const char *cc = "ne";
    int fp = 0;     // 1: equal and ordered (ZF and not PF); 2: not equal or unordered (not ZF, or PF)
};

const char *invert(const char *cc) {
    static const char *const kPairs[][2] = { { "e", "ne" }, { "l", "ge" }, { "le", "g" }, { "b", "ae" }, { "be", "a" }, { "p", "np" } };
    for (const auto &p : kPairs) {
        if (std::strcmp(cc, p[0]) == 0) return p[1];
        if (std::strcmp(cc, p[1]) == 0) return p[0];
    }
    return "ne";
}

const char *intCc(ir::Pred p) {
    switch (p) {
    case ir::Pred::Eq: return "e";
    case ir::Pred::Ne: return "ne";
    case ir::Pred::Slt: return "l";
    case ir::Pred::Sle: return "le";
    case ir::Pred::Sgt: return "g";
    case ir::Pred::Sge: return "ge";
    case ir::Pred::Ult: return "b";
    case ir::Pred::Ule: return "be";
    case ir::Pred::Ugt: return "a";
    case ir::Pred::Uge: return "ae";
    default: return "ne";
    }
}

} // namespace

std::unique_ptr<ir::TargetInfo> x86TargetInfo(const ir::DataLayout &layout, bool windows) {
    return std::unique_ptr<ir::TargetInfo>(new X86TargetInfo(layout, windows));
}

std::unique_ptr<ir::TargetInfo> X86_64LinuxBackend::irTarget(const ir::DataLayout &layout) const {
    return x86TargetInfo(layout, false);
}

std::unique_ptr<ir::TargetInfo> X86_64WindowsBackend::irTarget(const ir::DataLayout &layout) const {
    return x86TargetInfo(layout, true);
}

// ---- the lowering of one function ----------------------------------------------------------------------------------
class X86Lower {
public:
    X86Lower(X86_64Linux &g, const ir::LoweredFunction &lf, const X86TargetInfo &ti, const Function &fn)
        : g_(g), peep_(*g.plain_, g.irLevel_), a_(&peep_), f_(*lf.function), al_(lf.allocation), ti_(ti), fn_(fn), win_(ti.windows()) {}
    bool takes() const;
    void emit();

private:
    X86_64Linux &g_;
    Peephole peep_;
    Peephole *a_;
    ir::Function &f_;
    const ir::Allocation &al_;
    const X86TargetInfo &ti_;
    const Function &fn_;
    bool win_;

    std::deque<std::string> texts_;               // the text of every memory operand, alive while the function is
    std::map<const ir::Slot *, long long> slotAt_;  // a slot's offset from rbp
    long long spillBase_ = 0;
    std::string ret_;
    int labels_ = 0;
    bool flagsLive_ = false;                       // a compare's flags wait for the branch or cmov that reads them
    const ir::Inst *flagsOf_ = nullptr;            // the compare whose flags those are
    struct Decomp {
        ir::Value *base = nullptr;
        ir::Value *index = nullptr;
        int scale = 1;
        long long disp = 0;
        std::vector<const ir::Inst *> via;         // the shifts and adds the index, scale and disp were read through
    };
    std::map<const ir::Inst *, Decomp> decomp_;    // each address computed: its parts
    std::set<const ir::Inst *> folded_;            // addresses written into the loads and stores that use them
    std::map<const ir::Inst *, std::pair<ir::Value *, int> > rotates_;     // an or of two shifts: what it turns right, and by how much
    std::set<const ir::Inst *> skipped_;           // shifts written into the addresses that use them
    std::set<const ir::Inst *> fused_;             // compares whose flags their one user reads
    std::map<const ir::Inst *, Cc> cc_;
    std::map<const ir::Block *, std::size_t> pos_;
    std::vector<ir::Block *> order_;

    // places
    int regOf(const ir::Value *v) const {
        if (v == nullptr || !(v->isInst() || v->isArg())) return -1;
        const std::size_t id = static_cast<std::size_t>(v->id());
        if (id >= al_.reg.size() || al_.reg[id] < 0) return -1;
        return ti_.hw(al_.reg[id]);
    }
    int spillOf(const ir::Value *v) const {
        if (v == nullptr || !(v->isInst() || v->isArg())) return -1;
        const std::size_t id = static_cast<std::size_t>(v->id());
        if (id >= al_.reg.size() || al_.reg[id] != -1) return -1;
        return al_.spill[id];
    }
    bool hasPlace(const ir::Value *v) const { return regOf(v) >= 0 || spillOf(v) >= 0; }
    long long spillDisp(int s) const { return -(spillBase_ + 8 * (s + 1)); }
    ::Op spillMem(const ir::Value *v) const { return mem(spillDisp(spillOf(v)), "%rbp"); }
    bool isIntConst(const ir::Value *v) const { return v->isConstInt() || (v->isUndef() && !v->type().isFloat()); }
    std::string label() { return ".L." + f_.name() + ".ir." + std::to_string(labels_++); }
    std::string blockLabel(const ir::Block *b) const { return ".L." + f_.name() + ".b" + std::to_string(b->id()); }
    const ir::Block *next(const ir::Block *b) const {
        const std::size_t k = pos_.at(b) + 1;
        return k < order_.size() ? order_[k] : nullptr;
    }
    Str keep(const std::string &s) { texts_.push_back(s); return Str(texts_.back()); }

    // moving values
    void iload(int hw, ir::Value *v, int w);          // the value whole (w 4 or 8) into a general register
    void iext(int hw, ir::Value *v, bool sign);       // an i8/i16 value extended to 64 bits, an i32 to 32 or 64 bits
    ::Op isrc(ir::Value *v, int w, int scratch, bool allowImm, bool allowMem);
    void fload(int hw, ir::Value *v);
    ::Op fsrc(ir::Value *v, int scratch);
    void put(const ir::Value *d, int hw, int w);      // from a register to the value's place
    int dst(const ir::Value *d, int scratch) const { const int r = regOf(d); return r >= 0 ? r : scratch; }
    void move(ir::Value *d, ir::Value *s);
    void parallel(std::vector<std::pair<int, int> > moves);
    std::string pooled(double v, bool single);
    std::string mask(bool single, bool abs);

    // addresses
    bool intact(const ir::Value *v, const ir::Inst *from, const ir::Inst *to) const;
    Decomp decompose(const ir::Inst *p, const ir::Inst *at) const;
    ::Op address(ir::Value *a, long long disp, int scratch);
    void plan();
    void planAddresses();
    void planCompares();
    std::set<const ir::Inst *> written_;          // address parts that are written after all
    bool candidate(const ir::Inst *i) const {
        return i->op() == ir::Op::PtrAdd || ((i->op() == ir::Op::Shl || i->op() == ir::Op::Mul || i->op() == ir::Op::Add) &&
                                             i->type() == ir::i64() && i->numOps() == 2 && i->op(1)->isConstInt());
    }
    bool writes(const ir::Inst *i) const { return !candidate(i) || written_.count(i) != 0; }

    // instructions
    void instruction(ir::Inst *i);
    void binary(ir::Inst *i);
    void shift(ir::Inst *i);
    void divide(ir::Inst *i);
    void compare(ir::Inst *c);
    Cc condition(ir::Value *c);
    void setcc(ir::Inst *c, const Cc &cc);
    void planRotates();
    void select(ir::Inst *s);
    void fbinary(ir::Inst *i);
    void convert(ir::Inst *i);
    void minmax(ir::Inst *i);
    void load(ir::Inst *l);
    void store(ir::Inst *s);
    void ptradd(ir::Inst *p);
    void call(ir::Inst *c);
    void callWith(const std::string &sym, ir::Value *callee, const std::vector<ir::Value *> &args,
                  const std::vector<int> &signs, int named, const ir::Value *result);
    void memInPlace(ir::Inst *i);
    void branch(ir::Inst *t, const ir::Block *b);
    void jumpIf(const Cc &cc, const ir::Block *yes, const ir::Block *no, const ir::Block *b);
    void jumpTo(const ir::Block *to, const ir::Block *b) { to = resolve(to); if (next(b) != to) a_->ins("jmp", lbl(keep(blockLabel(to)))); }
    // a block of nothing but a jump (an edge out-of-SSA split and left empty) is not written: its jumps go on
    // (or copies the allocation made nothing of)
    bool forwards(const ir::Block *b) const {
        const ir::Inst *t = b->first();
        while (t != nullptr && t->op() == ir::Op::Copy && (!hasPlace(t) || (regOf(t) >= 0 && regOf(t) == regOf(t->op(0))))) t = t->next();
        return b != f_.entry() && t != nullptr && t->op() == ir::Op::Br && t->target(0) != b;
    }
    const ir::Block *resolve(const ir::Block *b) const {
        for (int k = 0; k < 8 && forwards(b); k++) b = b->terminator()->target(0);
        return b;
    }
    int outgoing() const;
    std::set<const ir::Block *> padBlocks() const;
    // the call-site range being written: its region, 0 where none is open, and the label it began at
    int open_ = 0, ranges_ = 0;
    std::string openedAt_;
    void range(int region);
    bool leaf() const;
    void rotate();
    void placeLatches();
    void copyOnce();
    bool fallsInto(const ir::Block *p, const ir::Block *b) const {
        const ir::Inst *t = p->terminator();
        if (t == nullptr || t->op() == ir::Op::Unreachable) return true;
        for (unsigned k = 0; k < t->numTargets(); k++) if (resolve(t->target(k)) == b) return true;
        return false;
    }
};

bool X86Lower::takes() const {
    for (ir::Block *b : f_.blockList())
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->type().isVector()) return false;
            for (ir::Value *v : i->ops()) {
                if (v->type().isVector()) return false;
                // another object's data: on ELF its address is the linker's table's to give, which the walker reads
                if (!win_ && v->isGlobal() && g_.definedHere_.count(static_cast<ir::Global *>(v)->name()) == 0) return false;
            }
            switch (i->op()) {
            case ir::Op::Splat: case ir::Op::Extract: case ir::Op::Insert: return false;
            case ir::Op::Load: case ir::Op::Store: if (i->memType.isVector()) return false; break;
            default: break;
            }
        }
    // what a landing pad reads it reads from the frame: no register of the function's code is its own there
    const std::set<const ir::Block *> pads = padBlocks();
    for (const ir::Block *b : pads)
        for (const ir::Inst *i = b->first(); i != nullptr; i = i->next())
            for (const ir::Value *v : i->ops()) {
                if (v->isArg()) return false;
                if (v->isInst() && pads.count(static_cast<const ir::Inst *>(v)->parent()) == 0) return false;
            }
    return true;
}

// The blocks only an exception comes to.
std::set<const ir::Block *> X86Lower::padBlocks() const {
    std::set<const ir::Block *> pads;
    const ir::Inst *enter = f_.entry()->terminator();
    if (enter == nullptr || enter->op() != ir::Op::Enter) return pads;
    std::vector<const ir::Block *> work(enter->targets().begin() + 1, enter->targets().end());
    while (!work.empty()) {
        const ir::Block *b = work.back();
        work.pop_back();
        if (pads.insert(b).second) for (const ir::Block *s : b->succs()) work.push_back(s);
    }
    return pads;
}

// ---- moving values -------------------------------------------------------------------------------------------------
std::string X86Lower::pooled(double v, bool single) {
    if (single) { const float f = static_cast<float>(v); return g_.pooled(&f, 4); }
    return g_.pooled(&v, 8);
}

std::string X86Lower::mask(bool single, bool abs) {
    unsigned char b[16];
    for (int k = 0; k < 16; k++) {
        const int lane = single ? 4 : 8;
        const bool top = k % lane == lane - 1;
        b[k] = abs ? (top ? 0x7f : 0xff) : (top ? 0x80 : 0x00);
    }
    return g_.pooled(b, 16);
}

void X86Lower::iload(int hw, ir::Value *v, int w) {
    if (isIntConst(v)) {
        const std::int64_t k = intValue(v);
        if (k == 0 && !flagsLive_) a_->ins("xor", reg(kGpr32[hw]), reg(kGpr32[hw]));
        else if (w == 4 || (k >= 0 && k <= 0xffffffffLL)) a_->ins("mov", imm(static_cast<long long>(static_cast<std::int32_t>(k))), reg(kGpr32[hw]));
        else if (fits32(k)) a_->ins("mov", imm(static_cast<long long>(k)), reg(kGpr64[hw]));
        else a_->ins("movabs", imm(static_cast<long long>(k)), reg(kGpr64[hw]));
        return;
    }
    if (v->isGlobal()) { a_->ins("lea", rip(Str(static_cast<ir::Global *>(v)->name())), reg(kGpr64[hw])); return; }
    if (v->isSlot()) { a_->ins("lea", mem(-slotAt_.at(static_cast<ir::Slot *>(v)), "%rbp"), reg(kGpr64[hw])); return; }
    const int r = regOf(v);
    if (r >= 0) {
        if (r != hw) a_->ins("mov", reg(w == 8 ? kGpr64[r] : kGpr32[r]), reg(w == 8 ? kGpr64[hw] : kGpr32[hw]));
        return;
    }
    if (spillOf(v) >= 0) { a_->ins("mov", spillMem(v), reg(kGpr64[hw])); return; }
    a_->ins("mov", imm(0), reg(kGpr32[hw]));       // a value with no place: never read
}

void X86Lower::iext(int hw, ir::Value *v, bool sign) {
    const int bytes = bytesOf(v->type());
    if (v->type() == ir::i1() || bytes == 8 || isIntConst(v) || v->isGlobal() || v->isSlot()) {
        if (isIntConst(v)) {
            std::int64_t k = intValue(v);
            if (!sign && bytes < 8) k &= (bytes == 4 ? 0xffffffffLL : (1LL << (8 * bytes)) - 1);
            a_->ins(fits32(k) ? "mov" : "movabs", imm(static_cast<long long>(k)), reg(fits32(k) && k >= 0 ? kGpr32[hw] : kGpr64[hw]));
            return;
        }
        iload(hw, v, 8);
        return;
    }
    const int r = regOf(v);
    ::Op src = r >= 0 ? reg(gpr(r, bytes)) : spillOf(v) >= 0 ? spillMem(v) : imm(0);
    if (r < 0 && spillOf(v) < 0) { a_->ins("mov", imm(0), reg(kGpr32[hw])); return; }
    if (bytes == 1) a_->ins(sign ? "movsbq" : "movzbl", src, reg(sign ? kGpr64[hw] : kGpr32[hw]));
    else if (bytes == 2) a_->ins(sign ? "movswq" : "movzwl", src, reg(sign ? kGpr64[hw] : kGpr32[hw]));
    else if (sign) a_->ins("movslq", src, reg(kGpr64[hw]));
    else a_->ins(r >= 0 ? "mov" : "movl", src, reg(kGpr32[hw]));
}

// An integer operand as an instruction of width w names it: a register, an immediate (allowImm, 32 bits), or its
// spill slot (allowMem); anything else is put in `scratch` first.
::Op X86Lower::isrc(ir::Value *v, int w, int scratch, bool allowImm, bool allowMem) {
    if (isIntConst(v) && allowImm && fits32(intValue(v))) return imm(static_cast<long long>(intValue(v)));
    const int r = regOf(v);
    if (r >= 0) return reg(gpr(r, w));
    if (spillOf(v) >= 0 && allowMem) return spillMem(v);
    iload(scratch, v, w);
    return reg(gpr(scratch, w));
}

void X86Lower::fload(int hw, ir::Value *v) {
    const bool single = v->type() == ir::f32();
    if (v->isConstFP() || v->isUndef()) {
        const double k = v->isConstFP() ? static_cast<ir::ConstFP *>(v)->value() : 0.0;
        if (k == 0.0 && !std::signbit(k)) { a_->ins("pxor", reg(xmm(hw)), reg(xmm(hw))); return; }
        a_->ins(single ? "movss" : "movsd", rip(keep(pooled(k, single))), reg(xmm(hw)));
        return;
    }
    const int r = regOf(v);
    if (r >= 0) { if (r != hw) a_->ins(single ? "movaps" : "movapd", reg(xmm(r)), reg(xmm(hw))); return; }
    if (spillOf(v) >= 0) { a_->ins(single ? "movss" : "movsd", spillMem(v), reg(xmm(hw))); return; }
    a_->ins("pxor", reg(xmm(hw)), reg(xmm(hw)));
}

::Op X86Lower::fsrc(ir::Value *v, int scratch) {
    const bool single = v->type() == ir::f32();
    if (v->isConstFP()) return rip(keep(pooled(static_cast<ir::ConstFP *>(v)->value(), single)));
    const int r = regOf(v);
    if (r >= 0) return reg(xmm(r));
    if (spillOf(v) >= 0) return spillMem(v);
    fload(scratch, v);
    return reg(xmm(scratch));
}

void X86Lower::put(const ir::Value *d, int hw, int w) {
    const int r = regOf(d);
    if (hw >= XMM0) {
        const bool single = d->type() == ir::f32();
        if (r >= 0) { if (r != hw) a_->ins(single ? "movaps" : "movapd", reg(xmm(hw)), reg(xmm(r))); }
        else if (spillOf(d) >= 0) a_->ins("movsd", reg(xmm(hw)), spillMem(d));
        return;
    }
    if (r >= 0) { if (r != hw) a_->ins("mov", reg(w == 8 ? kGpr64[hw] : kGpr32[hw]), reg(w == 8 ? kGpr64[r] : kGpr32[r])); }
    else if (spillOf(d) >= 0) a_->ins("mov", reg(kGpr64[hw]), spillMem(d));
}

void X86Lower::move(ir::Value *d, ir::Value *s) {
    if (!hasPlace(d)) return;
    if (d->type().isFloat()) {
        const int r = regOf(d);
        if (r >= 0) { fload(r, s); return; }
        const int sr = regOf(s);
        if (sr >= 0) { put(d, sr, 8); return; }
        fload(X15, s);
        put(d, X15, 8);
        return;
    }
    const int w = opWidth(d->type()) == 8 || s->isGlobal() || s->isSlot() ? 8 : 4;
    const int r = regOf(d);
    if (r >= 0) { iload(r, s, w); return; }
    const int sr = regOf(s);
    if (sr >= 0) { put(d, sr, 8); return; }
    if (isIntConst(s) && fits32(intValue(s))) { a_->ins("movq", imm(static_cast<long long>(intValue(s))), spillMem(d)); return; }
    iload(R11, s, 8);
    put(d, R11, 8);
}

// Register-to-register moves that all happen at once: each done when no move still to come reads its destination,
// a cycle broken through r11 or xmm15.
void X86Lower::parallel(std::vector<std::pair<int, int> > moves) {
    moves.erase(std::remove_if(moves.begin(), moves.end(), [](const std::pair<int, int> &m) { return m.first == m.second; }), moves.end());
    while (!moves.empty()) {
        bool done = false;
        for (std::size_t k = 0; k < moves.size(); k++) {
            const int d = moves[k].first;
            bool read = false;
            for (std::size_t j = 0; j < moves.size(); j++) if (j != k && moves[j].second == d) read = true;
            if (read) continue;
            const int s = moves[k].second;
            if (d >= XMM0) a_->ins("movapd", reg(xmm(s)), reg(xmm(d)));
            else a_->ins("mov", reg(kGpr64[s]), reg(kGpr64[d]));
            moves.erase(moves.begin() + static_cast<std::ptrdiff_t>(k));
            done = true;
            break;
        }
        if (done) continue;
        // a cycle: the first move's destination saved aside, its readers read it there
        const int d = moves[0].first;
        const int t = d >= XMM0 ? X15 : R11;
        if (d >= XMM0) a_->ins("movapd", reg(xmm(d)), reg(xmm(t)));
        else a_->ins("mov", reg(kGpr64[d]), reg(kGpr64[t]));
        for (std::pair<int, int> &m : moves) if (m.second == d) m.second = t;
    }
}

// ---- addresses -----------------------------------------------------------------------------------------------------
// Whether v's register still holds it at `to`, read at `from` before: nothing between them (one block) is given
// that register or clobbers it.
bool X86Lower::intact(const ir::Value *v, const ir::Inst *from, const ir::Inst *to) const {
    const int r = regOf(v);
    if (r < 0 || from->parent() != to->parent()) return false;
    std::vector<int> c;
    for (const ir::Inst *i = from->next(); i != to; i = i->next()) {
        if (i == nullptr || i->isTerminator()) return false;
        if (writes(i) && regOf(i) == r) return false;
        c.clear();
        ti_.clobbers(*i, c);
        if (std::find(c.begin(), c.end(), ti_.index(r)) != c.end()) return false;
    }
    return true;
}

X86Lower::Decomp X86Lower::decompose(const ir::Inst *p, const ir::Inst *at) const {
    Decomp d;
    d.base = p->op(0);
    ir::Value *x = p->op(1);
    if (x->isConstInt() && fits32(intValue(x))) { d.disp = intValue(x); return d; }
    d.index = x;
    // read through: `y << k` or `y * k` (k a scale), `y + c` (c a displacement), while y is still in its register at
    // `at` - the instruction read through not given y's own register, which it would overwrite where it is written
    for (int step = 0; step < 4; step++) {
        const ir::Inst *s = ir::asInst(d.index);
        if (s == nullptr || s->type() != ir::i64() || s->numOps() != 2 || !s->op(1)->isConstInt() || s->parent() != p->parent()) break;
        ir::Value *y = s->op(0);
        if (regOf(y) < 0 || (writes(s) && regOf(y) == regOf(s)) || !intact(y, s, at)) break;
        const std::int64_t k = intValue(s->op(1));
        if ((s->op() == ir::Op::Shl || s->op() == ir::Op::Mul) && d.scale == 1) {
            const int scale = s->op() == ir::Op::Shl ? (k >= 1 && k <= 3 ? 1 << k : 0) : (k == 2 || k == 4 || k == 8 ? static_cast<int>(k) : 0);
            if (scale == 0 || !fits32(d.disp * scale)) break;
            d.scale = scale;
        } else if (s->op() == ir::Op::Add) {
            const long long disp = d.disp + static_cast<long long>(k) * d.scale;
            if (!fits32(k) || !fits32(disp)) break;
            d.disp = disp;
        } else break;
        d.index = y;
        d.via.push_back(s);
    }
    return d;
}

// The operand [a + disp]; a spilled base or index is reloaded into `scratch` (and r11 for an index).
::Op X86Lower::address(ir::Value *a, long long disp, int scratch) {
    if (a->isGlobal()) return rip(Str(static_cast<ir::Global *>(a)->name()), disp);
    if (a->isSlot()) return mem(disp - slotAt_.at(static_cast<ir::Slot *>(a)), "%rbp");
    const ir::Inst *p = ir::asInst(a);
    if (p != nullptr && folded_.count(p) != 0) {
        const Decomp &d = decomp_.at(p);
        disp += d.disp;
        std::string base;
        if (d.base->isSlot()) { base = "%rbp"; disp -= slotAt_.at(static_cast<ir::Slot *>(d.base)); }
        else if (d.base->isGlobal() && d.index == nullptr) return rip(Str(static_cast<ir::Global *>(d.base)->name()), disp);
        else if (regOf(d.base) >= 0) base = kGpr64[regOf(d.base)];
        else { iload(scratch, d.base, 8); base = kGpr64[scratch]; }
        if (d.index == nullptr) return mem(disp, keep(base));
        return mem(disp, keep(base + "," + kGpr64[regOf(d.index)] + "," + std::to_string(d.scale)));
    }
    const int r = regOf(a);
    if (r >= 0) return mem(disp, kGpr64[r]);
    iload(scratch, a, 8);
    return mem(disp, kGpr64[scratch]);
}

// The addresses folded and the instructions they read through, which are then not written: first presumed of every
// candidate, then each one that could not be folded or skipped is written, until that holds of all that are not.
void X86Lower::plan() {
    for (;;) {
        folded_.clear();
        skipped_.clear();
        decomp_.clear();
        planAddresses();
        bool more = false;
        for (ir::Block *b : order_)
            for (ir::Inst *i = b->first(); i != nullptr; i = i->next())
                if (candidate(i) && written_.count(i) == 0 && folded_.count(i) == 0 && skipped_.count(i) == 0) {
                    written_.insert(i);
                    more = true;
                }
        if (!more) break;
    }
    planCompares();
    planRotates();
}

// **`x >> n | x << (width - n)`, unsigned, is one rotate**, where x is still in its register at the or.
void X86Lower::planRotates() {
    rotates_.clear();
    for (ir::Block *b : order_)
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            if ((i->op() != ir::Op::Or && i->op() != ir::Op::Xor && i->op() != ir::Op::Add) || bytesOf(i->type()) < 4) continue;
            ir::Inst *l = i->op(0)->isInst() ? static_cast<ir::Inst *>(i->op(0)) : nullptr;
            ir::Inst *r = i->op(1)->isInst() ? static_cast<ir::Inst *>(i->op(1)) : nullptr;
            if (l == nullptr || r == nullptr || l == r) continue;
            if (l->op() == ir::Op::LShr) std::swap(l, r);
            if (l->op() != ir::Op::Shl || r->op() != ir::Op::LShr || l->op(0) != r->op(0)) continue;
            if (l->parent() != b || r->parent() != b || l->useCount() != 1 || r->useCount() != 1) continue;
            if (!isIntConst(l->op(1)) || !isIntConst(r->op(1)) || skipped_.count(l) != 0 || skipped_.count(r) != 0) continue;
            const std::int64_t left = intValue(l->op(1)), right = intValue(r->op(1));
            if (left <= 0 || right <= 0 || left + right != 8 * bytesOf(i->type())) continue;
            ir::Value *x = l->op(0);
            if (regOf(x) < 0 || !intact(x, l, i) || !intact(x, r, i)) continue;
            rotates_[i] = std::make_pair(x, static_cast<int>(right));
            skipped_.insert(l);
            skipped_.insert(r);
        }
}

void X86Lower::planAddresses() {
    for (ir::Block *b : order_)
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->op() == ir::Op::PtrAdd) {
                // folded into every load and store that uses it, where its parts hold there
                bool all = i->hasUses();
                Decomp first;
                bool have = false;
                for (const ir::Use &u : i->uses()) {
                    const ir::Inst *l = u.user;
                    if (!((l->op() == ir::Op::Load || l->op() == ir::Op::Store) && u.index == 0) || l->parent() != b) { all = false; break; }
                    const Decomp d = decompose(i, l);
                    if (have && (d.index != first.index || d.scale != first.scale)) { all = false; break; }
                    first = d;
                    have = true;
                    if (d.base->isGlobal() && d.index != nullptr) { all = false; break; }
                    if (!d.base->isGlobal() && !d.base->isSlot() && regOf(d.base) >= 0 && !intact(d.base, i, l)) { all = false; break; }
                    if (d.index != nullptr && (regOf(d.index) < 0 || (d.via.empty() && !intact(d.index, i, l)))) { all = false; break; }
                }
                // folded, unless the address read where it is computed goes through more of its parts than where it
                // is used (a part's register taken in between): then one lea there, which the users read
                const Decomp here = decompose(i, i);
                if (all && have && first.via.size() >= here.via.size()) { folded_.insert(i); decomp_[i] = first; }
                else decomp_[i] = here;
            }
        }
    // a shift or add every user of which reads through it (an address, or another such one not written) is not written
    for (bool again = true; again;) {
        again = false;
        for (ir::Block *b : order_)
            for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
                if ((i->op() != ir::Op::Shl && i->op() != ir::Op::Mul && i->op() != ir::Op::Add) || !i->hasUses() || skipped_.count(i) != 0) continue;
                bool all = true;
                for (const ir::Use &u : i->uses()) {
                    if (skipped_.count(u.user) != 0) {
                        // read only by one not written: every address read through that one reads through this one too
                        for (const std::pair<const ir::Inst *const, Decomp> &d : decomp_) {
                            const std::vector<const ir::Inst *> &v = d.second.via;
                            if (std::find(v.begin(), v.end(), u.user) != v.end() && std::find(v.begin(), v.end(), i) == v.end()) all = false;
                        }
                        if (!all) break;
                        continue;
                    }
                    std::map<const ir::Inst *, Decomp>::const_iterator d = decomp_.find(u.user);
                    if (d == decomp_.end() || u.index != 1 || std::find(d->second.via.begin(), d->second.via.end(), i) == d->second.via.end()) { all = false; break; }
                }
                if (all) { skipped_.insert(i); again = true; }
            }
    }
}

void X86Lower::planCompares() {
    // compares read through the flags by their one user, with nothing but moves between
    for (ir::Block *b : order_)
        for (ir::Inst *c = b->first(); c != nullptr; c = c->next()) {
            if (c->op() != ir::Op::ICmp && c->op() != ir::Op::FCmp) continue;
            // an integer compare read by its block's branch and by others too: its value is set (setcc and the moves
            // after it leave the flags alone) and the branch still reads the flags
            if (c->op() == ir::Op::ICmp && c->useCount() > 1) {
                const ir::Inst *t = b->terminator();
                if (t == nullptr || t->op() != ir::Op::CondBr || t->op(0) != c) continue;
                bool ok = true;
                for (const ir::Inst *k = c->next(); k != t; k = k->next())
                    if (k == nullptr || k->op() != ir::Op::Copy) { ok = false; break; }
                if (ok) fused_.insert(c);
                continue;
            }
            if (c->useCount() != 1) continue;
            const ir::Use &u = c->uses()[0];
            ir::Inst *user = u.user;
            if (user->parent() != b || u.index != 0) continue;
            if (user->op() != ir::Op::CondBr && user->op() != ir::Op::Select) continue;
            const bool fpEq = c->op() == ir::Op::FCmp && (c->pred() == ir::Pred::FEq || c->pred() == ir::Pred::FNe);
            if (fpEq && user->op() == ir::Op::Select) continue;
            bool ok = true;
            for (const ir::Inst *k = c->next(); k != user; k = k->next())
                if (k == nullptr || k->op() != ir::Op::Copy) { ok = false; break; }
            if (ok) fused_.insert(c);
        }
}

// ---- instructions --------------------------------------------------------------------------------------------------
void X86Lower::binary(ir::Inst *i) {
    const ir::Op op = i->op();
    const int w = opWidth(i->type());
    const std::map<const ir::Inst *, std::pair<ir::Value *, int> >::const_iterator turn = rotates_.find(i);
    if (turn != rotates_.end()) {
        const int to = dst(i, R11);
        if (regOf(turn->second.first) != to) iload(to, turn->second.first, w);
        a_->ins("ror", imm(turn->second.second), reg(gpr(to, w)));
        put(i, to, w);
        return;
    }
    ir::Value *a = i->op(0), *b = i->op(1);
    const int d = dst(i, R11);
    const char *m = op == ir::Op::Add ? "add" : op == ir::Op::Sub ? "sub" : op == ir::Op::Mul ? "imul"
                  : op == ir::Op::And ? "and" : op == ir::Op::Or ? "or" : "xor";
    const bool comm = op != ir::Op::Sub;
    if (op == ir::Op::Add && regOf(a) >= 0 && regOf(a) != d) {
        if (isIntConst(b) && fits32(intValue(b))) {
            a_->ins("lea", mem(static_cast<long long>(intValue(b)), kGpr64[regOf(a)]), reg(gpr(d, w)));
            put(i, d, w);
            return;
        }
        if (regOf(b) >= 0 && regOf(b) != d) {
            a_->ins("lea", mem(keep(std::string(kGpr64[regOf(a)]) + "," + kGpr64[regOf(b)] + ",1")), reg(gpr(d, w)));
            put(i, d, w);
            return;
        }
    }
    if (op == ir::Op::Mul && isIntConst(b) && (intValue(b) == 3 || intValue(b) == 5 || intValue(b) == 9)) {
        const int r = regOf(a) >= 0 ? regOf(a) : d;
        if (regOf(a) < 0) iload(d, a, w);
        a_->ins("lea", mem(keep(std::string(kGpr64[r]) + "," + kGpr64[r] + "," + std::to_string(intValue(b) - 1))), reg(gpr(d, w)));
        put(i, d, w);
        return;
    }
    if (regOf(b) == d && regOf(a) != d) {
        if (comm) std::swap(a, b);
        else {
            // d = a - d: negated, then a added
            a_->ins("neg", reg(gpr(d, w)));
            a_->ins("add", isrc(a, w, R10, true, true), reg(gpr(d, w)));
            put(i, d, w);
            return;
        }
    }
    if (regOf(a) != d) iload(d, a, w);
    if (op == ir::Op::Mul && isIntConst(b)) {
        const std::int64_t k = intValue(b);
        if (k > 0 && (k & (k - 1)) == 0) {
            int s = 0;
            while ((1LL << s) != k) s++;
            if (s > 0) a_->ins("shl", imm(s), reg(gpr(d, w)));
            put(i, d, w);
            return;
        }
    }
    a_->ins(m, isrc(b, w, R10, true, true), reg(gpr(d, w)));
    put(i, d, w);
}

void X86Lower::shift(ir::Inst *i) {
    const int w = opWidth(i->type());
    const int bytes = bytesOf(i->type());
    const ir::Op op = i->op();
    const char *m = op == ir::Op::Shl ? "shl" : op == ir::Op::LShr ? "shr" : "sar";
    ir::Value *a = i->op(0), *b = i->op(1);
    if (isIntConst(b)) {
        const int d = dst(i, R11);
        const int k = static_cast<int>(intValue(b) & (8 * bytes - 1));
        if (bytes < 4 && op != ir::Op::Shl) iext(d, a, op == ir::Op::AShr);
        else if (regOf(a) != d) iload(d, a, w);
        if (k != 0) a_->ins(m, imm(k), reg(gpr(d, w)));
        put(i, d, w);
        return;
    }
    if (bytes < 4 && op != ir::Op::Shl) iext(R11, a, op == ir::Op::AShr);
    else iload(R11, a, w);
    iload(RCX, b, 4);
    a_->ins(m, reg("%cl"), reg(gpr(R11, w)));
    put(i, R11, w);
}

void X86Lower::divide(ir::Inst *i) {
    const int w = opWidth(i->type());
    const int bytes = bytesOf(i->type());
    const bool sign = i->op() == ir::Op::SDiv || i->op() == ir::Op::SRem;
    const bool rem = i->op() == ir::Op::SRem || i->op() == ir::Op::URem;
    ir::Value *a = i->op(0), *b = i->op(1);
    ::Op dv = reg("%r11");
    const int rb = regOf(b);
    if (rb >= 0 && rb != RAX && rb != RDX && bytes >= 4) dv = reg(gpr(rb, w));
    else { if (bytes < 4) iext(R11, b, sign); else iload(R11, b, w); dv = reg(gpr(R11, w)); }
    if (bytes < 4) iext(RAX, a, sign); else iload(RAX, a, w);
    if (sign) a_->ins(w == 8 ? "cqo" : "cdq");
    else a_->ins("xor", reg("%edx"), reg("%edx"));
    a_->ins(sign ? "idiv" : "div", dv);
    put(i, rem ? RDX : RAX, w);
}

void X86Lower::compare(ir::Inst *c) {
    Cc cc;
    ir::Value *a = c->op(0), *b = c->op(1);
    if (c->op() == ir::Op::FCmp) {
        ir::Pred p = c->pred();
        if (p == ir::Pred::FLt || p == ir::Pred::FLe) { std::swap(a, b); p = p == ir::Pred::FLt ? ir::Pred::FGt : ir::Pred::FGe; }
        const bool single = a->type() == ir::f32();
        int ra = regOf(a);
        if (ra < 0) { fload(X15, a); ra = X15; }
        a_->ins(single ? "ucomiss" : "ucomisd", fsrc(b, X15), reg(xmm(ra)));
        if (p == ir::Pred::FGt) cc.cc = "a";
        else if (p == ir::Pred::FGe) cc.cc = "ae";
        else if (p == ir::Pred::FEq) { cc.cc = "e"; cc.fp = 1; }
        else { cc.cc = "ne"; cc.fp = 2; }
    } else {
        ir::Pred p = c->pred();
        const int bytes = bytesOf(a->type());
        const int w = bytes >= 4 ? (bytes == 8 ? 8 : 4) : bytes;
        if ((isIntConst(a) || a->isGlobal() || a->isSlot()) && !(isIntConst(b) || b->isGlobal() || b->isSlot())) {
            std::swap(a, b);
            p = ir::swapPred(p);
        }
        ::Op x = reg("%r11");
        if (regOf(a) >= 0) x = reg(gpr(regOf(a), w));
        else if (spillOf(a) >= 0 && regOf(b) >= 0) x = spillMem(a);
        else { iload(R11, a, 8); x = reg(gpr(R11, w)); }
        if (isIntConst(b) && intValue(b) == 0 && x.kind == ::Op::Reg) {
            // against zero: test leaves OF and CF clear, so every order reads as cmp $0 would leave it
            a_->ins("test", x, x);
            cc.cc = intCc(p);
        } else {
            ::Op y = isrc(b, w, R10, true, x.kind == ::Op::Reg);
            if (y.kind == ::Op::Imm && w < 4) {
                // an immediate of the operand's own width
                const std::int64_t k = ir::normalize(intValue(b), 8 * w);
                y = imm(static_cast<long long>(k));
            }
            a_->ins("cmp", y, x);
            cc.cc = intCc(p);
        }
    }
    cc_[c] = cc;
    if (fused_.count(c) != 0) {
        if (c->useCount() > 1) setcc(c, cc);
        flagsLive_ = true;
        flagsOf_ = c;
        return;
    }
    setcc(c, cc);
}

void X86Lower::setcc(ir::Inst *c, const Cc &cc) {
    if (!hasPlace(c)) return;
    const int d = dst(c, R11);
    if (cc.fp == 0) {
        a_->ins(std::string("set") + cc.cc, reg(kGpr8[d]));
        a_->ins("movzbl", reg(kGpr8[d]), reg(kGpr32[d]));
    } else {
        a_->ins(cc.fp == 1 ? "sete" : "setne", reg("%r11b"));
        a_->ins(cc.fp == 1 ? "setnp" : "setp", reg("%r10b"));
        a_->ins(cc.fp == 1 ? "and" : "or", reg("%r10b"), reg("%r11b"));
        a_->ins("movzbl", reg("%r11b"), reg(kGpr32[d]));
    }
    put(c, d, 4);
}

// The flags for a condition value: a compare fused into its user already set them; any other i1 is tested.
Cc X86Lower::condition(ir::Value *c) {
    const ir::Inst *i = ir::asInst(c);
    // the flags only where that compare set them last, with nothing between (its other users read its value)
    if (i != nullptr && fused_.count(i) != 0 && flagsLive_ && flagsOf_ == i) return cc_.at(i);
    Cc cc;
    if (isIntConst(c)) {
        a_->ins("mov", imm(static_cast<long long>(intValue(c) != 0 ? 1 : 0)), reg("%r11d"));
        a_->ins("test", reg("%r11d"), reg("%r11d"));
        return cc;
    }
    const int r = regOf(c);
    if (r >= 0) a_->ins("test", reg(kGpr32[r]), reg(kGpr32[r]));
    else { iload(R11, c, 4); a_->ins("test", reg("%r11d"), reg("%r11d")); }
    return cc;
}

void X86Lower::select(ir::Inst *s) {
    Cc cc = condition(s->op(0));
    flagsLive_ = true;
    ir::Value *x = s->op(1), *y = s->op(2);
    if (s->type().isFloat()) {
        const int d = s->type().isFloat() && regOf(s) >= 0 ? regOf(s) : X15;
        const std::string skip = label();
        if (regOf(x) == d) {
            // d holds x already: y where the condition fails
            a_->ins(std::string("j") + cc.cc, lbl(keep(skip)));
            fload(d, y);
        } else {
            fload(d, y);
            a_->ins(std::string("j") + invert(cc.cc), lbl(keep(skip)));
            fload(d, x);
        }
        a_->defLabel(skip);
        flagsLive_ = false;
        put(s, d, 8);
        return;
    }
    const int w = opWidth(s->type()) == 8 || x->isGlobal() || x->isSlot() || y->isGlobal() || y->isSlot() ? 8 : 4;
    const int d = dst(s, R11);
    if (regOf(x) == d) {
        a_->ins(std::string("cmov") + invert(cc.cc), isrc(y, w, R10, false, false), reg(gpr(d, w)));
    } else {
        if (regOf(y) != d) iload(d, y, w);
        a_->ins(std::string("cmov") + cc.cc, isrc(x, w, R10, false, false), reg(gpr(d, w)));
    }
    flagsLive_ = false;
    put(s, d, w);
}

void X86Lower::fbinary(ir::Inst *i) {
    const bool single = i->type() == ir::f32();
    const ir::Op op = i->op();
    const int d = dst(i, X15);
    ir::Value *a = i->op(0);
    if (op == ir::Op::FNeg || op == ir::Op::FAbs) {
        fload(d, a);
        a_->ins(single ? (op == ir::Op::FNeg ? "xorps" : "andps") : (op == ir::Op::FNeg ? "xorpd" : "andpd"),
                rip(keep(mask(single, op == ir::Op::FAbs))), reg(xmm(d)));
        put(i, d, 8);
        return;
    }
    if (op == ir::Op::Sqrt) {
        a_->ins(single ? "sqrtss" : "sqrtsd", fsrc(a, X15), reg(xmm(d)));
        put(i, d, 8);
        return;
    }
    ir::Value *b = i->op(1);
    const char *base = op == ir::Op::FAdd ? "add" : op == ir::Op::FSub ? "sub" : op == ir::Op::FMul ? "mul" : "div";
    const std::string m = std::string(base) + (single ? "ss" : "sd");
    const bool comm = op == ir::Op::FAdd || op == ir::Op::FMul;
    int t = d;
    if (regOf(b) == d && regOf(a) != d) {
        if (comm) std::swap(a, b);
        else t = X15;
    }
    if (regOf(a) != t) fload(t, a);
    a_->ins(m, fsrc(b, t == X15 ? X15 : X15), reg(xmm(t)));
    if (t != d) a_->ins(single ? "movaps" : "movapd", reg(xmm(t)), reg(xmm(d)));
    put(i, d, 8);
}

void X86Lower::minmax(ir::Inst *i) {
    const ir::Op op = i->op();
    const bool sign = op == ir::Op::SMin || op == ir::Op::SMax || op == ir::Op::Abs;
    const int bytes = bytesOf(i->type());
    const int w = opWidth(i->type());
    if (bytes < 4) iext(R11, i->op(0), sign); else iload(R11, i->op(0), w);
    if (op == ir::Op::Abs) {
        // r10 = -a; where that is less than zero, a was the larger
        a_->ins("mov", reg(gpr(R11, w)), reg(gpr(R10, w)));
        a_->ins("neg", reg(gpr(R10, w)));
        a_->ins("cmovl", reg(gpr(R11, w)), reg(gpr(R10, w)));
        put(i, R10, w);
        return;
    }
    ::Op b = reg("%r10");
    if (bytes < 4) { iext(R10, i->op(1), sign); b = reg(gpr(R10, w)); }
    else b = isrc(i->op(1), w, R10, false, false);
    a_->ins("cmp", b, reg(gpr(R11, w)));
    const char *m = op == ir::Op::SMin ? "cmovg" : op == ir::Op::SMax ? "cmovl" : op == ir::Op::UMin ? "cmova" : "cmovb";
    a_->ins(m, b, reg(gpr(R11, w)));
    put(i, R11, w);
}

void X86Lower::convert(ir::Inst *i) {
    ir::Value *a = i->op(0);
    const ir::Type from = a->type(), to = i->type();
    switch (i->op()) {
    case ir::Op::Trunc: {
        const int d = dst(i, R11);
        if (to == ir::i1()) { iload(d, a, 4); a_->ins("and", imm(1), reg(kGpr32[d])); put(i, d, 4); return; }
        if (regOf(a) != d) iload(d, a, opWidth(to));
        put(i, d, opWidth(to));
        return;
    }
    case ir::Op::ZExt: case ir::Op::SExt: case ir::Op::PtrToInt: case ir::Op::IntToPtr: {
        const int d = dst(i, R11);
        const bool sign = i->op() == ir::Op::SExt || i->op() == ir::Op::IntToPtr;
        if (from == ir::i1()) {
            iload(d, a, 4);
            if (sign) a_->ins("neg", reg(gpr(d, opWidth(to))));
            put(i, d, opWidth(to));
            return;
        }
        if (bytesOf(from) == 8) { if (regOf(a) != d) iload(d, a, 8); put(i, d, opWidth(to)); return; }
        // a byte or a half loaded is zero-extended already (movzbl, movzwl): to 32 bits nothing more, to 64 neither
        const ir::Inst *l = ir::asInst(a, ir::Op::Load);
        if (!sign && bytesOf(from) < 4 && l != nullptr && bytesOf(l->memType) == bytesOf(from) && !l->memType.isFloat()) {
            if (regOf(a) != d) iload(d, a, 4);
            put(i, d, opWidth(to));
            return;
        }
        // an int known not negative, written by a 32-bit instruction here (the upper half zero): its sign extension
        // to 64 bits is a 32-bit move or nothing - a narrow value zero-extended, masked, or shifted right
        if (sign && i->op() == ir::Op::SExt && bytesOf(from) == 4 && from != ir::i1()) {
            const ir::Inst *x = ir::asInst(a);
            const bool positive = x != nullptr && x->type() == ir::i32() &&
                ((x->op() == ir::Op::ZExt && bytesOf(x->op(0)->type()) < 4) ||
                 (x->op() == ir::Op::And && x->op(1)->isConstInt() && intValue(x->op(1)) >= 0 && intValue(x->op(1)) <= INT32_MAX) ||
                 (x->op() == ir::Op::LShr && x->op(1)->isConstInt() && (intValue(x->op(1)) & 31) != 0));
            if (positive) {
                if (regOf(a) != d) iload(d, a, 4);
                put(i, d, 8);
                return;
            }
        }
        iext(d, a, sign);
        put(i, d, opWidth(to));
        return;
    }
    case ir::Op::FPExt: case ir::Op::FPTrunc: {
        const int d = dst(i, X15);
        a_->ins(i->op() == ir::Op::FPExt ? "cvtss2sd" : "cvtsd2ss", fsrc(a, X15), reg(xmm(d)));
        put(i, d, 8);
        return;
    }
    case ir::Op::SIToFP: case ir::Op::UIToFP: {
        const bool single = to == ir::f32();
        const int d = dst(i, X15);
        const bool sign = i->op() == ir::Op::SIToFP;
        const int bytes = bytesOf(from);
        ::Op src = reg("%r11");
        bool wide = true;
        if (sign && bytes == 4 && regOf(a) >= 0) { src = reg(kGpr32[regOf(a)]); wide = false; }
        else if (sign && bytes == 8 && regOf(a) >= 0) src = reg(kGpr64[regOf(a)]);
        else if (bytes == 8) iload(R11, a, 8);
        else iext(R11, a, sign);
        if (!sign && bytes == 8) {
            // a whole number of 64 bits without its sign: halved (the low bit kept) where the top bit is set, then doubled
            const std::string small = label(), done = label();
            a_->ins("pxor", reg(xmm(d)), reg(xmm(d)));
            a_->ins("test", reg("%r11"), reg("%r11"));
            a_->ins("jns", lbl(keep(small)));
            a_->ins("mov", reg("%r11"), reg("%r10"));
            a_->ins("shr", imm(1), reg("%r10"));
            a_->ins("and", imm(1), reg("%r11d"));
            a_->ins("or", reg("%r11"), reg("%r10"));
            a_->ins(single ? "cvtsi2ssq" : "cvtsi2sdq", reg("%r10"), reg(xmm(d)));
            a_->ins(single ? "addss" : "addsd", reg(xmm(d)), reg(xmm(d)));
            a_->ins("jmp", lbl(keep(done)));
            a_->defLabel(small);
            a_->ins(single ? "cvtsi2ssq" : "cvtsi2sdq", reg("%r11"), reg(xmm(d)));
            a_->defLabel(done);
            put(i, d, 8);
            return;
        }
        a_->ins("pxor", reg(xmm(d)), reg(xmm(d)));
        a_->ins(single ? (wide ? "cvtsi2ssq" : "cvtsi2ssl") : (wide ? "cvtsi2sdq" : "cvtsi2sdl"), src, reg(xmm(d)));
        put(i, d, 8);
        return;
    }
    case ir::Op::FPToSI: case ir::Op::FPToUI: {
        const bool single = from == ir::f32();
        const int d = dst(i, R11);
        const int bytes = bytesOf(to);
        const char *m = single ? "cvttss2si" : "cvttsd2si";
        if (i->op() == ir::Op::FPToUI && bytes == 8) {
            // at 2^63 and above: 2^63 taken off first, the top bit set after
            const std::string big = label(), done = label();
            const double two63 = 9223372036854775808.0;
            fload(X15, a);
            a_->ins(single ? "ucomiss" : "ucomisd", rip(keep(pooled(two63, single))), reg("%xmm15"));
            a_->ins("jae", lbl(keep(big)));
            a_->ins(m, reg("%xmm15"), reg(kGpr64[d]));
            a_->ins("jmp", lbl(keep(done)));
            a_->defLabel(big);
            a_->ins(single ? "subss" : "subsd", rip(keep(pooled(two63, single))), reg("%xmm15"));
            a_->ins(m, reg("%xmm15"), reg(kGpr64[d]));
            a_->ins("movabs", imm(static_cast<long long>(INT64_MIN)), reg("%r10"));
            a_->ins("xor", reg("%r10"), reg(kGpr64[d]));
            a_->defLabel(done);
            put(i, d, 8);
            return;
        }
        const bool wide = bytes == 8 || (i->op() == ir::Op::FPToUI && bytes == 4);
        a_->ins(m, fsrc(a, X15), reg(wide ? kGpr64[d] : kGpr32[d]));
        put(i, d, opWidth(to));
        return;
    }
    default:
        return;
    }
}

void X86Lower::load(ir::Inst *l) {
    const ::Op m = address(l->op(0), l->imm, R10);
    const ir::Type t = l->memType;
    if (t.isFloat()) {
        const int d = dst(l, X15);
        a_->ins(t == ir::f32() ? "movss" : "movsd", m, reg(xmm(d)));
        put(l, d, 8);
        return;
    }
    const int d = dst(l, R11);
    switch (bytesOf(t)) {
    case 1: a_->ins("movzbl", m, reg(kGpr32[d])); break;
    case 2: a_->ins("movzwl", m, reg(kGpr32[d])); break;
    case 4: a_->ins("movl", m, reg(kGpr32[d])); break;
    default: a_->ins("movq", m, reg(kGpr64[d])); break;
    }
    put(l, d, opWidth(t));
}

void X86Lower::store(ir::Inst *s) {
    ir::Value *v = s->op(1);
    const ir::Type t = s->memType;
    if (t.isFloat()) {
        int r = regOf(v);
        if (r < 0) { fload(X15, v); r = X15; }
        const ::Op m = address(s->op(0), s->imm, R10);
        a_->ins(t == ir::f32() ? "movss" : "movsd", reg(xmm(r)), m);
        return;
    }
    const int bytes = bytesOf(t);
    static const char *const kMov[] = { nullptr, "movb", "movw", nullptr, "movl", nullptr, nullptr, nullptr, "movq" };
    if (isIntConst(v) && fits32(intValue(v))) {
        const ::Op m = address(s->op(0), s->imm, R10);
        a_->ins(kMov[bytes], imm(static_cast<long long>(ir::normalize(intValue(v), bytes == 8 ? 64 : 8 * bytes))), m);
        return;
    }
    int r = regOf(v);
    if (r < 0) { iload(R11, v, 8); r = R11; }
    const ::Op m = address(s->op(0), s->imm, R10);
    a_->ins(kMov[bytes], reg(gpr(r, bytes)), m);
}

void X86Lower::ptradd(ir::Inst *p) {
    const Decomp &dc = decomp_.at(p);
    const int d = dst(p, R11);
    long long disp = dc.disp;
    std::string base;
    if (dc.base->isGlobal()) {
        if (dc.index == nullptr) { a_->ins("lea", rip(Str(static_cast<ir::Global *>(dc.base)->name()), disp), reg(kGpr64[d])); put(p, d, 8); return; }
        iload(R10, dc.base, 8);
        base = "%r10";
    } else if (dc.base->isSlot()) {
        base = "%rbp";
        disp -= slotAt_.at(static_cast<ir::Slot *>(dc.base));
    } else if (regOf(dc.base) >= 0) {
        base = kGpr64[regOf(dc.base)];
    } else {
        iload(R10, dc.base, 8);
        base = "%r10";
    }
    if (dc.index == nullptr) {
        // (rbp + 0 is the end of the frame's top object, and on Windows no copy of rbp: the spelling adds the frame)
        if (disp == 0 && !dc.base->isSlot()) { if (base != kGpr64[d]) a_->ins("mov", reg(keep(base)), reg(kGpr64[d])); }
        else a_->ins("lea", mem(disp, keep(base)), reg(kGpr64[d]));
        put(p, d, 8);
        return;
    }
    int ri = regOf(dc.index);
    if (ri < 0) { iload(R11, dc.index, 8); ri = R11; }
    a_->ins("lea", mem(disp, keep(base + "," + kGpr64[ri] + "," + std::to_string(dc.scale))), reg(kGpr64[d]));
    put(p, d, 8);
}

// Whether the function calls nothing: with nothing in memory either, it needs no frame.
bool X86Lower::leaf() const {
    for (ir::Block *b : order_)
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next())
            if (i->op() == ir::Op::Call || ((i->op() == ir::Op::MemCpy || i->op() == ir::Op::MemSet) && !memInline(*i))) return false;
    int ints = 0, sses = 0;
    for (const ir::Arg *x : f_.args()) (x->type().isFloat() ? sses : ints)++;
    return win_ ? f_.args().size() <= 4 : ints <= 6 && sses <= 8;
}

int X86Lower::outgoing() const {
    int most = 0;
    for (ir::Block *b : order_)
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            int n = -1;
            if (i->op() == ir::Op::Call) n = static_cast<int>(i->numOps() - i->firstArg());
            else if ((i->op() == ir::Op::MemCpy || i->op() == ir::Op::MemSet) && !memInline(*i)) n = 3;
            if (n < 0) continue;
            int bytes;
            if (win_) bytes = 32 + 8 * std::max(0, n - 4);
            else {
                int ints = 0, sses = 0, stack = 0;
                for (unsigned k = i->op() == ir::Op::Call ? i->firstArg() : 0; k < i->numOps(); k++) {
                    const bool fl = i->op() == ir::Op::Call && i->op(k)->type().isFloat();
                    if (fl ? sses++ >= 8 : ints++ >= 6) stack++;
                }
                bytes = 8 * stack;
            }
            most = std::max(most, bytes);
        }
    return (most + 15) / 16 * 16;
}

void X86Lower::call(ir::Inst *c) {
    std::vector<ir::Value *> args;
    std::vector<int> signs;
    const ::Call *ac = c->astCall;
    // the hidden pointer of a class returned is no argument of the program's
    const std::size_t more = ac != nullptr && c->numOps() - c->firstArg() == ac->args().size() + 1 ? 1 : 0, hidden = win_ && ac != nullptr && ac->hasThis() ? 1 : 0;
    for (unsigned k = c->firstArg(); k < c->numOps(); k++) {
        std::size_t at = k - c->firstArg();
        if (more != 0 && at > hidden) at--;
        int sign = 1;
        if (ac != nullptr && at < ac->args().size() && ac->args()[at]->type() != nullptr && ac->args()[at]->type()->isInteger())
            sign = ac->args()[at]->type()->isSigned(g_.target_) ? 1 : 0;
        args.push_back(c->op(k));
        signs.push_back(sign);
    }
    const int named = ac != nullptr && ac->isVariadic() ? ac->namedArgs() : -1;
    callWith(c->sym, c->sym.empty() ? c->op(0) : nullptr, args, signs, named, c);
}

void X86Lower::callWith(const std::string &sym, ir::Value *callee, const std::vector<ir::Value *> &args,
                        const std::vector<int> &signs, int named, const ir::Value *result) {
    static const int kWinInt[] = { RCX, RDX, R8, R9 };
    static const int kSysVInt[] = { RDI, RSI, RDX, RCX, R8, R9 };
    struct Place { int reg = -1; int stack = -1; int also = -1; };
    std::vector<Place> at(args.size());
    int ints = 0, sses = 0, stack = 0;
    for (std::size_t k = 0; k < args.size(); k++) {
        const bool fl = args[k]->type().isFloat();
        if (win_) {
            if (k < 4) {
                at[k].reg = fl ? XMM0 + static_cast<int>(k) : kWinInt[k];
                if (fl && named >= 0 && static_cast<int>(k) >= named) at[k].also = kWinInt[k];
            } else at[k].stack = 32 + 8 * static_cast<int>(k - 4);
        } else {
            if (fl && sses < 8) at[k].reg = XMM0 + sses++;
            else if (!fl && ints < 6) at[k].reg = kSysVInt[ints++];
            else at[k].stack = 8 * stack++;
        }
    }
    // the arguments that go on the stack, while every register still holds what it did
    for (std::size_t k = 0; k < args.size(); k++) {
        if (at[k].stack < 0) continue;
        ir::Value *v = args[k];
        const ::Op m = mem(at[k].stack, "%rsp");
        if (v->type().isFloat()) {
            int r = regOf(v);
            if (r < 0) { fload(X15, v); r = X15; }
            a_->ins(v->type() == ir::f32() ? "movss" : "movsd", reg(xmm(r)), m);
        } else {
            if (bytesOf(v->type()) < 4 && v->type() != ir::i1()) iext(R11, v, signs[k] != 0);
            else iload(R11, v, opWidth(v->type()) == 8 || v->isGlobal() || v->isSlot() ? 8 : 4);
            a_->ins("movq", reg("%r11"), m);
        }
    }
    if (callee != nullptr) iload(R10, callee, 8);
    // the registers: first those read from registers, all at once, then the rest
    std::vector<std::pair<int, int> > moves;
    for (std::size_t k = 0; k < args.size(); k++)
        if (at[k].reg >= 0 && regOf(args[k]) >= 0) moves.push_back(std::make_pair(at[k].reg, regOf(args[k])));
    parallel(moves);
    for (std::size_t k = 0; k < args.size(); k++) {
        if (at[k].reg < 0 || regOf(args[k]) >= 0) continue;
        if (at[k].reg >= XMM0) fload(at[k].reg, args[k]);
        else iload(at[k].reg, args[k], 8);
    }
    for (std::size_t k = 0; k < args.size(); k++) {
        if (at[k].reg < 0 || at[k].reg >= XMM0) continue;
        const int bytes = bytesOf(args[k]->type());
        if (bytes < 4 && args[k]->type() != ir::i1()) {
            const int r = at[k].reg;
            if (bytes == 1) a_->ins(signs[k] ? "movsbq" : "movzbl", reg(kGpr8[r]), reg(signs[k] ? kGpr64[r] : kGpr32[r]));
            else a_->ins(signs[k] ? "movswq" : "movzwl", reg(kGpr16[r]), reg(signs[k] ? kGpr64[r] : kGpr32[r]));
        }
    }
    for (std::size_t k = 0; k < args.size(); k++)
        if (at[k].also >= 0) a_->ins("movq", reg(xmm(at[k].reg)), reg(kGpr64[at[k].also]));
    // System V: al counts the vector registers given to a call through `...`; every function has its prototype here
    if (!win_ && named >= 0) a_->ins("mov", imm(sses), reg("%eax"));
    if (callee != nullptr) a_->ins("call", ind("%r10"));
    else a_->ins("call", lbl(keep(sym)));
    if (result != nullptr && hasPlace(result) && !result->type().isVoid()) {
        if (result->type().isFloat()) put(result, XMM0, 8);
        else put(result, RAX, opWidth(result->type()));
    }
}

void X86Lower::memInPlace(ir::Inst *i) {
    const std::int64_t n = intValue(i->op(2));
    if (i->op() == ir::Op::MemSet) {
        const std::uint32_t byte = static_cast<std::uint32_t>(intValue(i->op(1)) & 0xff);
        const std::int64_t word = static_cast<std::int32_t>(byte * 0x01010101u);
        for (std::int64_t k = 0; k < n; k += 4) {
            const ::Op m = address(i->op(0), k, R10);
            a_->ins("movl", imm(static_cast<long long>(word)), m);
        }
        return;
    }
    // memcpy: eight bytes at a time through xmm15, four for what is left
    iload(R10, i->op(0), 8);
    iload(R11, i->op(1), 8);
    for (std::int64_t k = 0; k < n;) {
        const bool eight = n - k >= 8;
        a_->ins(eight ? "movsd" : "movss", mem(k, "%r11"), reg("%xmm15"));
        a_->ins(eight ? "movsd" : "movss", reg("%xmm15"), mem(k, "%r10"));
        k += eight ? 8 : 4;
    }
}

void X86Lower::jumpIf(const Cc &cc, const ir::Block *yes, const ir::Block *no, const ir::Block *b) {
    yes = resolve(yes);
    no = resolve(no);
    const std::string ly = blockLabel(yes), ln = blockLabel(no);
    if (cc.fp == 1) {
        // equal and ordered
        a_->ins("jp", lbl(keep(ln)));
        if (next(b) == yes) a_->ins("jne", lbl(keep(ln)));
        else { a_->ins("je", lbl(keep(ly))); jumpTo(no, b); }
        return;
    }
    if (cc.fp == 2) {
        a_->ins("jp", lbl(keep(ly)));
        a_->ins("jne", lbl(keep(ly)));
        jumpTo(no, b);
        return;
    }
    if (next(b) == yes) { a_->ins(std::string("j") + invert(cc.cc), lbl(keep(ln))); return; }
    a_->ins(std::string("j") + cc.cc, lbl(keep(ly)));
    jumpTo(no, b);
}

// The calls from here on are of region `region`: the range open closed after the last of its calls.
void X86Lower::range(int region) {
    if (region == open_) return;
    if (open_ != 0) {
        const ir::Function::Region &r = f_.regions[static_cast<std::size_t>(open_ - 1)];
        const std::string end = ".L." + f_.name() + ".ce" + std::to_string(ranges_);
        a_->mark(end);
        Walker::CallSite row;
        row.begin = openedAt_;
        row.end = end;
        row.pad = blockLabel(resolve(f_.entry()->terminator()->target(static_cast<unsigned>(open_))));
        row.types = r.types;
        row.indices = r.indices;
        row.cleanup = r.cleanup;
        row.terminate = r.terminate;
        row.at = ranges_;
        g_.addCallSite(row);
    }
    open_ = region;
    if (region == 0) return;
    openedAt_ = ".L." + f_.name() + ".cb" + std::to_string(++ranges_);
    a_->mark(openedAt_);
}

void X86Lower::branch(ir::Inst *t, const ir::Block *b) {
    switch (t->op()) {
    case ir::Op::Enter:
        if (next(b) != resolve(t->target(0))) a_->ins("jmp", lbl(keep(blockLabel(resolve(t->target(0))))));
        return;
    case ir::Op::Br: {
        // a join of a copy or two and a jump (out-of-SSA's moves for a loop's next turn) written again here, rather
        // than jumped to: one jump a turn, not two
        const ir::Block *to = resolve(t->target(0));
        const ir::Inst *last = to->terminator();
        if (to != b && next(b) != to && last != nullptr && last->op() == ir::Op::Br && resolve(last->target(0)) != to) {
            int copies = 0;
            for (const ir::Inst *i = to->firstNonPhi(); i != last && copies >= 0; i = i->next())
                copies = i->op() != ir::Op::Copy ? -1 : !hasPlace(i) || (regOf(i) >= 0 && regOf(i) == regOf(i->op(0))) ? copies : copies + 1;
            if (copies > 0 && copies <= 2) {
                for (ir::Inst *i = to->firstNonPhi(); i != last; i = i->next()) instruction(i);
                jumpTo(last->target(0), b);
                return;
            }
        }
        jumpTo(to, b);
        return;
    }
    case ir::Op::CondBr: {
        const Cc cc = condition(t->op(0));
        flagsLive_ = false;
        jumpIf(cc, t->target(0), t->target(1), b);
        return;
    }
    case ir::Op::Switch: {
        ir::Value *v = t->op(0);
        const int w = bytesOf(v->type()) == 8 ? 8 : 4;
        int r = regOf(v);
        if (r < 0) { iload(R11, v, 8); r = R11; }
        const int bytes = bytesOf(v->type());
        for (std::size_t k = 0; k < t->caseValues.size(); k++) {
            std::int64_t c = t->caseValues[k];
            if (bytes < 4) {
                // compared at the value's own width
                a_->ins("cmp", imm(static_cast<long long>(ir::normalize(c, 8 * bytes))), reg(gpr(r, bytes)));
            } else if (fits32(c)) a_->ins("cmp", imm(static_cast<long long>(c)), reg(gpr(r, w)));
            else { a_->ins("movabs", imm(static_cast<long long>(c)), reg("%r10")); a_->ins("cmp", reg("%r10"), reg(gpr(r, w))); }
            a_->ins("je", lbl(keep(blockLabel(resolve(t->target(static_cast<unsigned>(k + 1)))))));
        }
        jumpTo(t->target(0), b);
        return;
    }
    case ir::Op::Ret: {
        if (t->numOps() == 1) {
            ir::Value *v = t->op(0);
            if (v->type().isFloat()) fload(XMM0, v);
            else if (bytesOf(v->type()) < 4 && v->type() != ir::i1()) {
                const ::Type *rt = fn_.returns();
                iext(RAX, v, rt != nullptr && rt->isInteger() && rt->isSigned(g_.target_));
            } else iload(RAX, v, opWidth(v->type()) == 8 || v->isGlobal() || v->isSlot() ? 8 : 4);
        }
        if (next(b) != nullptr) a_->ins("jmp", lbl(keep(ret_)));
        return;
    }
    default:
        return;    // unreachable: nothing
    }
}

void X86Lower::instruction(ir::Inst *i) {
    if (i->isPhi() || folded_.count(i) != 0 || skipped_.count(i) != 0) return;
    const bool effect = i->hasSideEffects() || i->op() == ir::Op::ICmp || i->op() == ir::Op::FCmp;
    if (!effect && !hasPlace(i)) return;
    switch (i->op()) {
    case ir::Op::Add: case ir::Op::Sub: case ir::Op::Mul: case ir::Op::And: case ir::Op::Or: case ir::Op::Xor:
        binary(i); return;
    case ir::Op::Shl: case ir::Op::LShr: case ir::Op::AShr:
        shift(i); return;
    case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem:
        divide(i); return;
    case ir::Op::FAdd: case ir::Op::FSub: case ir::Op::FMul: case ir::Op::FDiv: case ir::Op::FNeg:
    case ir::Op::FAbs: case ir::Op::Sqrt:
        fbinary(i); return;
    case ir::Op::ICmp: case ir::Op::FCmp:
        compare(i); return;
    case ir::Op::Select:
        select(i); return;
    case ir::Op::Abs: case ir::Op::SMin: case ir::Op::SMax: case ir::Op::UMin: case ir::Op::UMax:
        minmax(i); return;
    case ir::Op::Load:
        load(i); return;
    case ir::Op::Store:
        store(i); return;
    case ir::Op::PtrAdd:
        ptradd(i); return;
    case ir::Op::Call:
        range(i->region);
        call(i);
        return;
    case ir::Op::Landing:
        a_->ins("mov", reg("%rax"), mem(-slotAt_.at(static_cast<ir::Slot *>(i->op(0))), "%rbp"));
        a_->ins("movl", reg("%edx"), mem(-slotAt_.at(static_cast<ir::Slot *>(i->op(1))), "%rbp"));
        return;
    case ir::Op::Copy:
        move(i, i->op(0)); return;
    case ir::Op::MemCpy: case ir::Op::MemSet:
        if (memInline(*i)) memInPlace(i);
        else callWith(i->op() == ir::Op::MemCpy ? "memcpy" : "memset", nullptr, { i->op(0), i->op(1), i->op(2) }, { 1, 1, 0 }, -1, nullptr);
        return;
    default:
        if (ir::isCast(i->op())) convert(i);
        return;
    }
}

// A loop tested at its top is laid out tested at its bottom: its header (the test) moved after its latch, so a turn
// takes one jump, the header's branch back to the body, and the latch falls into the test; the way out, where only
// the header reaches it, follows the header. The way in jumps to the test once.
void X86Lower::rotate() {
    std::set<const ir::Block *> done;
    for (bool again = true; again;) {
        again = false;
        std::map<const ir::Block *, std::size_t> at;
        for (std::size_t k = 0; k < order_.size(); k++) at[order_[k]] = k;
        for (std::size_t h = 1; h < order_.size() && !again; h++) {
            ir::Block *head = order_[h];
            const ir::Inst *t = head->terminator();
            if (done.count(head) != 0 || t == nullptr || t->op() != ir::Op::CondBr) continue;
            // the latch: the last block laid out after the header that branches back to it, unconditionally
            std::size_t l = 0;
            for (ir::Block *p : head->preds()) if (at.count(p) != 0 && at[p] > h) l = std::max(l, at[p]);
            if (l == 0) continue;
            const ir::Inst *lt = order_[l]->terminator();
            if (lt == nullptr || lt->op() != ir::Op::Br) continue;
            // the loop: the blocks that reach the latch without passing the header
            std::set<const ir::Block *> body = { head };
            std::vector<const ir::Block *> work = { order_[l] };
            while (!work.empty()) {
                const ir::Block *x = work.back();
                work.pop_back();
                if (!body.insert(x).second) continue;
                for (const ir::Block *p : x->preds()) work.push_back(p);
            }
            const ir::Block *t0 = t->target(0), *t1 = t->target(1);
            const bool in0 = t0 != head && body.count(t0) != 0, in1 = t1 != head && body.count(t1) != 0;
            if (in0 == in1) continue;
            ir::Block *out = const_cast<ir::Block *>(in0 ? t1 : t0);
            std::vector<ir::Block *> moved = { head };
            if (at.count(out) != 0 && at[out] > h && at[out] < l && out->preds().size() == 1) moved.push_back(out);
            std::vector<ir::Block *> next;
            for (std::size_t k = 0; k < order_.size(); k++) {
                if (std::find(moved.begin(), moved.end(), order_[k]) == moved.end()) next.push_back(order_[k]);
                if (k == l) next.insert(next.end(), moved.begin(), moved.end());
            }
            order_ = next;
            done.insert(head);
            again = true;
        }
    }
}

// A block of nothing but copies that jumps back to a block laid out before it (an edge split for a loop's copies: the
// way back of a loop whose test is at its bottom) is laid out just before that block, so that it falls into it: one
// taken jump a turn instead of two. Not where no block falls into it now and where the block before its target falls
// into that target.
void X86Lower::placeLatches() {
    for (std::size_t x = 1; x < order_.size(); x++) {
        ir::Block *b = order_[x];
        const ir::Inst *t = b->terminator();
        if (t == nullptr || t->op() != ir::Op::Br) continue;
        bool copies = true;
        for (const ir::Inst *i = b->first(); i != t; i = i->next()) if (i->op() != ir::Op::Copy) copies = false;
        if (!copies) continue;
        const ir::Block *to = resolve(t->target(0));
        std::size_t at = 0;
        while (at < order_.size() && order_[at] != to) at++;
        if (at == 0 || at >= x) continue;
        if (fallsInto(order_[x - 1], b)) continue;
        const ir::Inst *before = order_[at - 1]->terminator();
        if (fallsInto(order_[at - 1], to) && !(before != nullptr && before->op() == ir::Op::Br)) continue;
        order_.erase(order_.begin() + static_cast<std::ptrdiff_t>(x));
        order_.insert(order_.begin() + static_cast<std::ptrdiff_t>(at), b);
    }
}

// ---- the function --------------------------------------------------------------------------------------------------
// **What both ways out of a branch copy first is copied once, before its compare**: a block of copies alone on either
// way is then nothing, and its jump goes.
void X86Lower::copyOnce() {
    for (ir::Block *b : f_.blockList()) {
        ir::Inst *t = b->terminator();
        if (t == nullptr || t->op() != ir::Op::CondBr) continue;
        ir::Block *s[2] = { t->target(0), t->target(1) };
        if (s[0] == s[1] || s[0]->numPreds() != 1 || s[1]->numPreds() != 1) continue;
        ir::Inst *test = t->op(0)->isInst() ? static_cast<ir::Inst *>(t->op(0)) : nullptr;
        const bool beside = test != nullptr && test->next() == t && (test->op() == ir::Op::ICmp || test->op() == ir::Op::FCmp);
        for (;;) {
            ir::Inst *c[2];
            for (int k = 0; k < 2; k++) {
                c[k] = s[k]->first();
                while (c[k] != nullptr && c[k]->op() == ir::Op::Copy && (!hasPlace(c[k]) || (regOf(c[k]) >= 0 && regOf(c[k]) == regOf(c[k]->op(0))))) c[k] = c[k]->next();
            }
            if (c[0] == nullptr || c[1] == nullptr || c[0]->op() != ir::Op::Copy || c[1]->op() != ir::Op::Copy) break;
            const int to = regOf(c[0]);
            if (to < 0 || to != regOf(c[1]) || c[0]->type() != c[1]->type()) break;
            ir::Value *const x = c[0]->op(0), *const y = c[1]->op(0);
            if (x != y && (regOf(x) < 0 || regOf(x) != regOf(y))) break;
            bool read = !(beside && test->useCount() == 1) && regOf(t->op(0)) == to;
            if (beside) for (unsigned k = 0; k < test->numOps(); k++) read = read || regOf(test->op(k)) == to;
            if (read) break;
            s[0]->unlink(c[0]);
            b->insertBefore(c[0], beside ? test : t);
            c[1]->setOp(0, c[0]);
        }
    }
}

void X86Lower::emit() {
    copyOnce();
    order_ = f_.blockList();
    const std::set<const ir::Block *> pads = padBlocks();
    std::stable_partition(order_.begin(), order_.end(), [&](const ir::Block *b) { return pads.count(b) == 0; });
    bool rows = false;
    for (ir::Block *b : order_)
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) rows = rows || (i->op() == ir::Op::Call && i->region != 0);
    rotate();
    {
        std::vector<ir::Block *> kept;
        for (ir::Block *b : order_) if (!forwards(b) || forwards(resolve(b))) kept.push_back(b);
        order_ = kept;
    }
    placeLatches();
    for (std::size_t k = 0; k < order_.size(); k++) pos_[order_[k]] = k;
    ret_ = ".L.return." + f_.name();

    // the frame from rbp down: the registers saved, XMM first (each on 16), the objects, the spill slots
    std::vector<SavedReg> saves;
    long long at = 0;
    for (int pass = 0; pass < 2; pass++)
        for (int r : al_.calleeSaved) {
            const int h = ti_.hw(r);
            if ((h >= XMM0) != (pass == 0)) continue;
            at += pass == 0 ? 16 : 8;
            saves.push_back(SavedReg{ pass == 0 ? kXmm[h - XMM0] : kGpr64[h], -at });
        }
    for (ir::Slot *s : f_.slots()) {
        if (!s->hasUses()) continue;
        const int align = std::max(1, std::min(16, s->align()));
        at = (at + s->size() + align - 1) / align * align;
        slotAt_[s] = at;
    }
    spillBase_ = at = (at + 7) / 8 * 8;
    at += 8 * al_.spillSlots;
    const int frame = static_cast<int>((at + 15) / 16 * 16);

    plan();

    if (g_.irLevel_ >= 2) g_.plain_->startOnBlock();
    g_.beginFromIr(fn_);
    if (rows) g_.plain_->defLabel(".Lfunc.begin." + f_.name());
    unsigned kept = 0;
    for (const SavedReg &r : saves) kept |= 1u << static_cast<unsigned>(Peephole::canonical(r.reg));
    a_->preserved(kept);
    a_->callIgnores(win_ ? ((1u << 0) | (1u << 10) | (1u << 11)) : ((1u << 10) | (1u << 11)));
    a_->returnUsesRax(!(f_.returnType().isVoid() || f_.returnType().isFloat()));
    if (!saves.empty()) g_.plain_->calleeSaves(saves);
    const bool frameless = saves.empty() && frame == 0 && leaf();
    if (frameless) g_.plain_->noPrologue();
    else g_.plain_->prologue(frame, rows ? ".Lexception." + f_.name() : std::string(), outgoing());

    // the parameters from where the ABI puts them to where the allocation keeps them
    {
        static const int kWinInt[] = { RCX, RDX, R8, R9 };
        static const int kSysVInt[] = { RDI, RSI, RDX, RCX, R8, R9 };
        int ints = 0, sses = 0, stack = 0;
        std::vector<std::pair<int, int> > moves;
        std::vector<std::pair<const ir::Arg *, long long> > fromStack;
        std::vector<std::pair<const ir::Arg *, int> > toSpill;
        for (std::size_t k = 0; k < f_.args().size(); k++) {
            const ir::Arg *x = f_.args()[k];
            const bool fl = x->type().isFloat();
            int r = -1;
            long long s = 0;
            if (win_) {
                if (k < 4) r = fl ? XMM0 + static_cast<int>(k) : kWinInt[k];
                else s = 16 + 32 + 8 * static_cast<long long>(k - 4);
            } else {
                if (fl && sses < 8) r = XMM0 + sses++;
                else if (!fl && ints < 6) r = kSysVInt[ints++];
                else s = 16 + 8 * static_cast<long long>(stack++);
            }
            if (!hasPlace(x) || !x->hasUses()) continue;      // one nothing reads may share its register with one that is read
            if (r >= 0 && regOf(x) >= 0) moves.push_back(std::make_pair(regOf(x), r));
            else if (r >= 0) toSpill.push_back(std::make_pair(x, r));
            else fromStack.push_back(std::make_pair(x, s));
        }
        for (const std::pair<const ir::Arg *, int> &t : toSpill) put(t.first, t.second, 8);
        parallel(moves);
        for (const std::pair<const ir::Arg *, long long> &t : fromStack) {
            const bool fl = t.first->type().isFloat();
            const int r = regOf(t.first) >= 0 ? regOf(t.first) : (fl ? X15 : R11);
            if (fl) a_->ins(t.first->type() == ir::f32() ? "movss" : "movsd", mem(t.second, "%rbp"), reg(xmm(r)));
            else a_->ins("movq", mem(t.second, "%rbp"), reg(kGpr64[r]));
            put(t.first, r, 8);
        }
    }

    // each loop's first block laid out (its header, or its body's top where the test is laid out at the bottom) on a
    // 16-byte line: the loops by their back edges, an edge to a block that dominates its source
    std::set<const ir::Block *> tops;
    {
        const ir::DomTree dom(f_);
        for (ir::Block *h : f_.blockList())
            for (ir::Block *p : h->preds()) {
                if (!dom.dominates(h, p)) continue;
                std::set<const ir::Block *> body = { h };
                std::vector<const ir::Block *> work = { p };
                while (!work.empty()) {
                    const ir::Block *x = work.back();
                    work.pop_back();
                    if (!body.insert(x).second) continue;
                    for (const ir::Block *q : x->preds()) work.push_back(q);
                }
                const ir::Block *top = nullptr;
                for (const ir::Block *x : body)
                    if (pos_.count(x) != 0 && (top == nullptr || pos_.at(x) < pos_.at(top))) top = x;
                if (top != nullptr) tops.insert(top);
            }
    }
    for (std::size_t k = 0; k < order_.size(); k++) {
        ir::Block *b = order_[k];
        // a loop's head on a 16-byte line, as the walker's
        const bool head = tops.count(b) != 0;
        // (the padding is an event the peephole optimizer puts at the head of the run still open, which a block falling
        // into the loop leaves open: a jump closes it first, as the walker's loops always enter by one)
        if (head && k > 0) {
            const ir::Inst *t = order_[k - 1]->terminator();
            const bool falls = t == nullptr || t->op() == ir::Op::Unreachable || (t->op() == ir::Op::Br && resolve(t->target(0)) == b) ||
                               (t->op() == ir::Op::CondBr && (resolve(t->target(0)) == b || resolve(t->target(1)) == b)) ||
                               (t->op() == ir::Op::Switch && resolve(t->target(0)) == b);
            if (falls) a_->ins("jmp", lbl(keep(blockLabel(b))));
            a_->alignLoop();
        }
        a_->defLabel(blockLabel(b));
        for (ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->isTerminator()) { range(0); branch(i, b); }
            else instruction(i);
        }
    }

    a_->defLabel(ret_);
    for (const SavedReg &r : saves)
        a_->ins(r.reg[1] == 'x' ? "movaps" : "mov", mem(r.disp, "%rbp"), reg(keep(r.reg)));
    if (!frameless) {
        if (g_.localsAboveFrameBase()) a_->ins("lea", mem(0, "%rbp"), reg("%rsp"));
        // (rsp by the frame's size, which nothing here changes: taken from rbp, each return waits for the last one's load)
        else if (g_.irLevel_ >= 2) { if (frame + outgoing() > 0) a_->ins("add", imm(frame + outgoing()), reg("%rsp")); }
        else a_->ins("mov", reg("%rbp"), reg("%rsp"));
        a_->ins("pop", reg("%rbp"));
    }
    a_->ins("ret");
    a_->flush();
    if (rows) g_.plain_->defLabel(".Lfunc.end." + f_.name());
    g_.plain_->functionEnd(f_.name());
    if (rows) g_.emitExceptionTables(fn_);
    g_.finishChunk();
}

// ---- the generator's side ------------------------------------------------------------------------------------------
// Whether the walker keeps fn: its own loops, two vectors a turn, are most of the work.
bool X86_64Linux::walkerLoops(const Function &fn) {
    if (optimizer_->costs().loopLine() == 0) return false;
    current_ = &fn;
    fnSymbol_ = fn.symbol();
    LoopWork work([this](const For &n) { return vectorizes(n); });
    fn.body().accept(work);
    return work.own * 2 >= work.rest && work.own > 0;
}

// The function's names and section, as emit() writes them for the walker's.
void X86_64Linux::beginFromIr(const Function &fn) {
    optimizer_->finish();
    clearCallSites();
    clearMsTries();
    plain_->functionBegin(fn.symbol(), !fn.isStatic(), fn.isInline());
    if (fn.isInline()) plain_->weakDefinition(fn.symbol());
    if (!fn.alias().empty()) {
        if (!fn.isStatic() && !(fn.isInline() && plain_->weakBindsGlobal())) plain_->globl(fn.alias());
        if (fn.isInline()) plain_->weakDefinition(fn.alias());
        plain_->defLabel(fn.alias());
    }
    if (target_.microsoftNames()) plain_->noteHasEh(false);
}

bool X86_64Linux::emitFromIr(const Function &fn) {
    if (ir_ == nullptr || !optimizing() || lineSource() != nullptr) return false;
    const ir::LoweredFunction *lf = ir_->find(fn.symbol());
    if (lf == nullptr || lf->function == nullptr) return false;
    const X86TargetInfo *ti = dynamic_cast<const X86TargetInfo *>(ir_->target.get());
    if (ti == nullptr) return false;
    X86Lower lower(*this, *lf, *ti, fn);
    if (!lower.takes() || walkerLoops(fn)) return false;
    lower.emit();
    return true;
}
