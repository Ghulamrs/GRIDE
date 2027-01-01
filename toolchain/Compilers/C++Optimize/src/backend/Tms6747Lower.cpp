// **The C6747's lowering of the optimizer group's IR** (Setup 1.10.49, the design's stage S3): what the generator
// tells the group of its registers (C6747Info), and each function the unit holds written from its IR and allocation
// as the serial text the walker writes - one instruction a line, every delay padded with NOPs - which then takes the
// same way out: the prologue and epilogue of emitFunction, c90's own C6000 scheduler and pipeliner (optimizer\c6x)
// and the slot filling after them. The contract is optimizer\lower\Lowering.h.
//
// What is lowered, for now: a function whose values are words, pointers, and bytes and halves on their way to and from
// memory; six parameters at most, in registers; calls the same. Anything else - a 64-bit or floating value, a switch
// left for a table, a variadic call - and the function is the walker's, whole, as before: lowerFunction answers false
// and has written nothing.
//
// How values are kept. Every value has the register or the spill slot the allocation gave it, all of the A side: one
// side keeps every instruction's sources on its destination's, so no form is refused for its cross paths, and the
// scheduler moves a loop's work to the B side where it pipelines one. A0, A2 and A31 are this file's scratch
// registers, A1 the condition of a block's branch, B0 to B2 free for the scheduler. A byte or a half in a register
// has no promised upper bits: the IR extends where it reads one as a number, and a load extends as its readers ask.
// An i1 is 0 or 1. A float is a word in a register; a double is a pair, the allocation's even register and the odd one
// above it, and the scratch pairs are A31:A30 and A1:A0.
//
// What has no place. A constant or an object's address is made where an instruction needs it - except one a loop
// reads: that is made once, after the entry's moves, in a register the allocation left alone (A30, or one of its own
// it did not hand out; a callee-saved one where the function calls), and read from there (keep()).

#include "Tms6747.h"

#include "../Ast.h"
#include "../ir/analysis/Dom.h"
#include "../ir/lower/Lowering.h"
#include "../optimizer/C6xSched.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>

namespace {

// The registers handed out, in the order they are tried: the caller's first, the callee-saved last.
const char *const kAllocatable[] = { "A4", "A5", "A6", "A7", "A8", "A9", "A3", "A16", "A17", "A18", "A19", "A20", "A21", "A22", "A23",
                                     "A24", "A25", "A26", "A27", "A28", "A29", "A10", "A11", "A12", "A13" };
const char *const kArgRegs[] = { "A4", "B4", "A6", "B6", "A8", "B8" };
const std::size_t kMaxArgs = sizeof kArgRegs / sizeof kArgRegs[0];

// A copy of a few words written where it stands: through B4, B5 and B16-B23, which hold no value.
bool copiedInPlace(const ir::Inst &i) {
    if (i.op() != ir::Op::MemCpy || !i.op(2)->isConstInt() || i.imm < 4) return false;
    const std::int64_t size = static_cast<const ir::ConstInt *>(i.op(2))->value();
    return size > 0 && size <= 48 && size % 4 == 0;
}

bool callLike(const ir::Inst &i) {
    if (copiedInPlace(i)) return false;
    switch (i.op()) {
    case ir::Op::Call: case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem: case ir::Op::MemCpy: case ir::Op::MemSet:
    case ir::Op::FDiv:
        return true;
    default:
        return false;
    }
}

class C6747Info final : public ir::TargetInfo {
public:
    explicit C6747Info(const ir::DataLayout &dl) : ir::TargetInfo(dl) {
        for (const char *n : kAllocatable) {
            ir::PhysReg r;
            r.name = n;
            r.cls = ir::RegClass::Int;
            r.side = 0;
            const int k = std::atoi(n + 1);
            r.calleeSaved = k >= 10 && k <= 13;
            regs_.push_back(r);
        }
        // an even register's partner, where the odd one above it is handed out too
        for (std::size_t i = 0; i < regs_.size(); i++) {
            const int k = std::atoi(regs_[i].name.c_str() + 1);
            if (k % 2 != 0) continue;
            const std::string high = "A" + std::to_string(k + 1);
            for (std::size_t j = 0; j < regs_.size(); j++) if (regs_[j].name == high) regs_[i].pairHigh = static_cast<int>(j);
        }
        // the EABI's argument registers as hints; the B side's are not handed out, so those arguments move at the entry
        setCallingConvention({ "A4", "B4", "A6", "B6", "A8", "B8" }, {}, false, "A4", "A4");
    }
    const char *name() const override { return "tms6747"; }
    ir::RegClass regClass(ir::Type t) const override { (void)t; return ir::RegClass::Int; }
    bool needsPair(ir::Type t) const override { return t.kind == ir::Ty::I64 || t.kind == ir::Ty::F64; }
    // a division and a block copy are calls here, as a call is
    void clobbers(const ir::Inst &i, std::vector<int> &regs) const override {
        if (!callLike(i)) return;
        for (std::size_t k = 0; k < regs_.size(); k++) if (!regs_[k].calleeSaved) regs.push_back(static_cast<int>(k));
    }
    int cost(const ir::Inst &i) const override {
        switch (i.op()) {
        case ir::Op::Load:                    return 5;
        case ir::Op::Mul: case ir::Op::MulHiS: case ir::Op::MulHiU: return 4;
        case ir::Op::FAdd: case ir::Op::FSub: return i.type().kind == ir::Ty::F64 ? 7 : 4;
        case ir::Op::FMul:                    return i.type().kind == ir::Ty::F64 ? 10 : 4;
        case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem: return 40;
        case ir::Op::Call:                    return 12;
        default:                              return ir::TargetInfo::cost(i);
        }
    }
    bool divideByMultiply(ir::Type t) const override { return t == ir::i32(); }
    bool multipliesHigh() const override { return true; }
    bool loadsAhead() const override { return true; }
    int ifConvertLimit() const override { return 7; }        // a branch is six cycles of eight instructions
    // every instruction takes a predicate: a select is two moves
    bool cheapSelect(ir::Type t) const override { return !t.isVector(); }
    bool hasInstruction(ir::Op op, ir::Type t) const override {
        if (op == ir::Op::Abs) return t == ir::i32();
        return ir::TargetInfo::hasInstruction(op, t);
    }
    // what a call or a division leaves in A4 is wanted there
    int preferredRegister(const ir::Inst &i, int operand) const override {
        if (operand >= 0 || i.type().isVoid()) return -1;
        switch (i.op()) {
        case ir::Op::Call: case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem: return 0;   // kAllocatable[0]
        default: return -1;
        }
    }
    // a taken branch is six cycles and a compare one: the cases are tested one after another, and the scheduler puts
    // short arms under their compares
    int switchChainLimit() const override { return 8; }
    int bitTestBits() const override { return std::getenv("CPP11_C6XBITS") != nullptr ? 32 : 0; }
    bool hasPostIncrement() const override { return std::getenv("CPP11_C6XSTEP") != nullptr; }
    bool hasScaledIndex() const override { return std::getenv("CPP11_C6XSTEP") == nullptr; }
    std::int64_t maxDisplacement(ir::Type t) const override { return 31LL * t.bytes(32); }
    int vectorBits() const override { return 64; }
    bool unrollForPipeliner() const override { return std::getenv("CPP11_C6XUNROLL") != nullptr; }
    int unrollFactor() const override { return 2; }
};

bool wordLike(ir::Type t) { return !t.isVector() && (t.kind == ir::Ty::I32 || t.kind == ir::Ty::Ptr); }
bool narrow(ir::Type t) { return !t.isVector() && (t.kind == ir::Ty::I8 || t.kind == ir::Ty::I16); }
bool bit(ir::Type t) { return !t.isVector() && t.kind == ir::Ty::I1; }
bool flt(ir::Type t) { return !t.isVector() && t.kind == ir::Ty::F32; }
bool wide(ir::Type t) { return !t.isVector() && t.kind == ir::Ty::F64; }
bool floating(ir::Type t) { return flt(t) || wide(t); }
bool passed(ir::Type t) { return wordLike(t) || floating(t); }        // a parameter, an argument, a result
bool held(ir::Type t) { return wordLike(t) || narrow(t) || bit(t) || floating(t); }

}   // namespace

std::unique_ptr<ir::TargetInfo> Tms6747Backend::irTarget(const ir::DataLayout &layout) const {
    return std::unique_ptr<ir::TargetInfo>(new C6747Info(layout));
}

// One function's text from its IR. Everything is written into `text`; nothing of the generator is touched until
// the whole function has been taken.
class C6747Lower {
public:
    C6747Lower(const ir::LoweredFunction &lf, const ir::TargetInfo &target, const std::string &prefix, const std::string &returnLabel,
               int frameBytes, int saveBytes, bool rootInPlace, const ::Target &ast)
        : f_(*lf.function), a_(lf.allocation), regs_(target.registers()), prefix_(prefix), returnLabel_(returnLabel),
          frame_(frameBytes), save_(saveBytes), rootInPlace_(rootInPlace), ast_(ast) {}

    std::string text;
    bool hasCall = false;
    bool usedSqrt = false;                  // a call of the library's sqrt went to the unit's own root
    int extraFrame = 0;                     // bytes below the AST's frame: the passes' own objects and the spill slots
    std::set<std::string> saved;            // the callee-saved registers the body writes

    struct Row { int region; std::string begin, end, pad; };
    std::vector<Row> rows;                  // the exception table's, in its order

    bool run() {
        findPads();
        if (!fits()) return false;
        dom_.reset(new ir::DomTree(f_));
        findLoops();
        layOut();
        house();
        keep();
        foldIndexes();
        rekeep();
        entry();
        // the constants first: a loop's first test waits for its bound, not for an address
        for (const std::pair<const ir::Value *, std::string> &k : keptOrder_) if (!k.first->isGlobal()) make(k.first, k.second);
        for (const std::pair<const ir::Value *, std::string> &k : keptOrder_) if (k.first->isGlobal()) make(k.first, k.second);
        std::vector<ir::Block *> blocks = f_.blockList();
        std::stable_partition(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return pads_.count(b) == 0; });
        // a block that writes nothing (an edge's block whose copies found their values in place) is not there: what
        // names it names where it goes
        for (std::size_t b = 1; b < blocks.size(); b++) {
            const ir::Inst *t = blocks[b]->terminator();
            if (t == nullptr || t->op() != ir::Op::Br || t->target(0) == blocks[b]) continue;
            bool nothing = makeAt_.count(blocks[b]) == 0;
            const At here(*this, blocks[b]);
            for (const ir::Inst *i = blocks[b]->first(); i != t && nothing; i = i->next()) nothing = silent(*i);
            if (nothing) through_[blocks[b]] = t->target(0);
        }
        blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return through_.count(b) != 0; }), blocks.end());
        // tests one after another that go the same way are one branch: a taken branch is six cycles, a compare one
        if (std::getenv("CPP11_C6XCHAIN") == nullptr) {
            std::set<const ir::Block *, ir::InOrder> absorbed;
            for (const ir::Block *b : blocks) {
                if (absorbed.count(b)) continue;
                const ir::Inst *t = b->terminator();
                if (t == nullptr || t->op() != ir::Op::CondBr || to(t, 0) == to(t, 1) || !fusedTest(t)) continue;
                for (unsigned s = 0; s < 2 && !chain_.count(b); s++) {
                    Chain c;
                    c.target = to(t, s);
                    c.side = s;
                    const ir::Block *x = t->target(1 - s);
                    while (c.tests.size() < 8 && x != b && x != blocks[0] && x != c.target && x->numPreds() == 1 && !through_.count(x) && testOnly(x)) {
                        const ir::Inst *tx = x->terminator();
                        unsigned sx = 2;
                        if (to(tx, 0) == c.target && to(tx, 1) != c.target) sx = 0;
                        else if (to(tx, 1) == c.target && to(tx, 0) != c.target) sx = 1;
                        if (sx == 2) break;
                        c.tests.push_back(std::make_pair(x, sx));
                        c.other = to(tx, 1 - sx);
                        c.otherRaw = tx->target(1 - sx);
                        x = tx->target(1 - sx);
                    }
                    if (c.tests.empty()) continue;
                    // compares that need no scratch register gather in A2 and A0, and A1 is written once, last: the
                    // packets before it can then fill the slots of a branch that comes here
                    c.plain = plainCompare(fusedTest(t)) && bare(b, false);
                    for (const std::pair<const ir::Block *, unsigned> &x2 : c.tests) c.plain = c.plain && plainCompare(fusedTest(x2.first->terminator())) && bare(x2.first, true);
                    for (const std::pair<const ir::Block *, unsigned> &x2 : c.tests) absorbed.insert(x2.first);
                    chain_[b] = c;
                }
            }
            blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return absorbed.count(b) != 0; }), blocks.end());
        }
        // a branch round a few instructions, or to one of two short arms that meet again, is no branch: each arm is
        // written under the condition
        if (std::getenv("CPP11_C6XARMS") == nullptr) {
            std::set<const ir::Block *, ir::InOrder> absorbed;
            for (const ir::Block *b : blocks) {
                if (absorbed.count(b)) continue;
                const ir::Inst *t = b->terminator();
                if (t == nullptr || t->op() != ir::Op::CondBr || !fusedTest(t)) continue;
                const std::map<const ir::Block *, Chain>::const_iterator ch = chain_.find(b);
                if (ch == chain_.end() && to(t, 0) == to(t, 1)) continue;
                const ir::Block *raw[2] = { ch != chain_.end() ? ch->second.target : t->target(0), ch != chain_.end() ? ch->second.otherRaw : t->target(1) };
                std::set<const ir::Block *, ir::InOrder> own;
                own.insert(b);
                if (ch != chain_.end()) for (const std::pair<const ir::Block *, unsigned> &x : ch->second.tests) own.insert(x.first);
                Arms a;
                const ir::Block *dest[2] = { nullptr, nullptr };
                for (int s = 0; s < 2; s++) a.side[s] = armOf(raw[s], own, blocks[0], dest[s]);
                if (dest[0] != dest[1] || (a.side[0].kind == 0 && a.side[1].kind == 0)) continue;
                std::vector<const ir::Block *> taken;
                for (int s = 0; s < 2; s++) { if (a.side[s].block != nullptr) taken.push_back(a.side[s].block); if (a.side[s].inner != nullptr) taken.push_back(a.side[s].inner); }
                bool ok = taken.size() < 2 || taken[0] != taken[1];
                for (const ir::Block *x : taken) if (x == dest[0] || x == b || absorbed.count(x) || own.count(x)) ok = false;
                if (!ok) continue;
                a.join = dest[0];
                arms_[b] = a;
                absorbed.insert(taken.begin(), taken.end());
            }
            blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return absorbed.count(b) != 0; }), blocks.end());
        }
        // a side of a branch that is a few register instructions and the return is taken under the condition, in
        // place: the scheduler's way out before the frame wants the function's first test so
        if (std::getenv("CPP11_C6XTAIL") == nullptr) {
            std::set<const ir::Block *, ir::InOrder> gone;
            for (const ir::Block *b : blocks) {
                const ir::Inst *t = b->terminator();
                if (t == nullptr || t->op() != ir::Op::CondBr || to(t, 0) == to(t, 1) || chain_.count(b) || arms_.count(b)) continue;
                // not out of a loop the pipeliner may take: the way out's instructions would stand in its body
                bool plain = false;
                for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &l : loops_) if (l.second.count(b) && !calling_.count(l.first)) plain = true;
                if (plain) continue;
                for (int s = 0; s < 2; s++) {
                    const ir::Block *out = to(t, static_cast<unsigned>(s));
                    if (out == b || !shortWayOut(out)) continue;
                    tail_[b] = s;
                    if (out->numPreds() == 1 && t->target(static_cast<unsigned>(s)) == out) gone.insert(out);
                    break;
                }
            }
            blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return gone.count(b) != 0; }), blocks.end());
        }
        // a side that is a few moves and a branch back (a loop's turn with the copies of its phis) is taken under the
        // condition: one branch a turn, not a branch to a branch
        if (std::getenv("CPP11_C6XLATCH") == nullptr) {
            std::set<const ir::Block *, ir::InOrder> gone;
            for (std::size_t at = 0; at < blocks.size(); at++) {
                const ir::Block *b = blocks[at];
                const ir::Inst *t = b->terminator();
                if (t == nullptr || t->op() != ir::Op::CondBr || t->target(0) == t->target(1) || chain_.count(b) || arms_.count(b) || tail_.count(b)) continue;
                for (int s = 0; s < 2; s++) {
                    const ir::Block *l = t->target(static_cast<unsigned>(s));
                    if (l == blocks[0] || l == b || through_.count(l) || gone.count(l) || l->numPreds() != 1 || !movesOnly(l, to(l->terminator(), 0) == b ? 12 : 4)) continue;
                    const ir::Block *d = to(l->terminator(), 0);
                    const std::size_t dAt = static_cast<std::size_t>(std::find(blocks.begin(), blocks.end(), d) - blocks.begin());
                    if (dAt > at || d == l || gone.count(d)) continue;
                    latch_[b] = s;
                    gone.insert(l);
                    break;
                }
            }
            blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const ir::Block *b) { return gone.count(b) != 0; }), blocks.end());
        }
        // a block has a label where a branch names it: one that is only fallen into has none, so a loop's body is
        // one stretch of text for the scheduler's loop passes
        std::set<const ir::Block *, ir::InOrder> named;
        for (std::size_t b = 0; b < blocks.size(); b++) {
            const ir::Inst *t = blocks[b]->terminator();
            const ir::Block *next = b + 1 < blocks.size() ? blocks[b + 1] : nullptr;
            if (t == nullptr) continue;
            if (t->op() == ir::Op::Enter) { if (to(t, 0) != next) named.insert(to(t, 0)); }
            else if (t->op() == ir::Op::Br) {
                if (to(t, 0) == next) continue;
                // a branch to a few moves and a branch on makes the moves and goes there itself
                if (onward(to(t, 0))) named.insert(to(to(t, 0)->terminator(), 0));
                else named.insert(to(t, 0));
            }
            else if (arms_.count(blocks[b])) { if (arms_[blocks[b]].join != next) named.insert(arms_[blocks[b]].join); }
            else if (chain_.count(blocks[b])) { named.insert(chain_[blocks[b]].target); named.insert(chain_[blocks[b]].other); }
            else if (tail_.count(blocks[b])) { if (to(t, static_cast<unsigned>(1 - tail_[blocks[b]])) != next) named.insert(to(t, static_cast<unsigned>(1 - tail_[blocks[b]]))); }
            else if (latch_.count(blocks[b])) {
                const int s = latch_[blocks[b]];
                named.insert(to(t->target(static_cast<unsigned>(s))->terminator(), 0));
                named.insert(to(t, static_cast<unsigned>(1 - s)));         // the way out of a loop has a name (the pipeliner's)
            }
            else if (t->op() == ir::Op::CondBr) {
                // the way out of a loop has a name too, where the loop's branch back falls into it (the pipeliner's)
                bool back = false;
                for (unsigned k = 0; k < 2; k++) for (std::size_t x = 0; x <= b; x++) if (blocks[x] == to(t, k)) back = true;
                if (to(t, 0) != next || back) named.insert(to(t, 0));
                if ((to(t, 1) != next || back) && to(t, 1) != to(t, 0)) named.insert(to(t, 1));
            } else for (unsigned k = 0; k < t->numTargets(); k++) named.insert(to(t, k));
        }
        std::vector<std::size_t> starts;                // where each block's text begins, its label first
        for (std::size_t b = 0; b < blocks.size() && ok_; b++) {
            starts.push_back(text.size());
            if (padAt_.count(blocks[b])) emitLabel(padLabel(padAt_[blocks[b]]));
            if (named.count(blocks[b])) emitLabel(blockLabel(blocks[b]));
            const ir::Block *next = b + 1 < blocks.size() ? blocks[b + 1] : nullptr;
            for (ir::Inst *i = blocks[b]->first(); i != nullptr && ok_; i = i->next()) {
                if (i->isTerminator() && makeAt_.count(blocks[b])) {
                    const At there(*this, blocks[b]->terminator()->target(0));
                    for (const std::pair<const ir::Value *, std::string> &k : makeAt_[blocks[b]]) if (!k.first->isGlobal()) make(k.first, k.second);
                    for (const std::pair<const ir::Value *, std::string> &k : makeAt_[blocks[b]]) if (k.first->isGlobal()) make(k.first, k.second);
                }
                emit(*i, next);
            }
        }
        range(0);
        if (ok_ && f_.regions.empty() && std::getenv("CPP11_C6XWHILE") == nullptr) whileForm(blocks, starts);
        return ok_;
    }

    // **A short loop tested at its foot behind the same test goes back to the test at its head.** The IR turns
    // `while (a[i] < p) i++` into a test, then a loop of the step and the test - and where the values sit in the same
    // registers, the two tests are the same lines:
    //
    //          LDW *+A10[A7], A9; CMPLT A9, A5, A1; [!A1] B out0
    //      L:  ADD 1, A7, A7; LDW *+A10[A7], A9; CMPLT A9, A5, A1; [A1] B L
    //      out1:
    //
    // The first test's lines go, and the loop is `L: test; [!A1] B out1; step; B L`: the lines run are the same ones
    // in the same order, where the two ways out do the same and go to the same place. It is the shape the scheduler
    // makes six cycles a turn of, with what follows read in the branch's slots; the other paid the test's branch and
    // a first turn written out.
    static std::vector<std::string> linesOf(const std::string &s) {
        std::vector<std::string> v;
        for (std::size_t a = 0; a < s.size(); ) {
            std::size_t e = s.find('\n', a);
            if (e == std::string::npos) e = s.size();
            v.push_back(s.substr(a, e - a));
            a = e + 1;
        }
        return v;
    }
    void whileForm(const std::vector<ir::Block *> &blocks, const std::vector<std::size_t> &starts) {
        const std::size_t n = blocks.size();
        if (starts.size() != n || n == 0) return;
        std::vector<std::vector<std::string> > piece(n);
        for (std::size_t b = 0; b < n; b++) piece[b] = linesOf(text.substr(starts[b], (b + 1 < n ? starts[b + 1] : text.size()) - starts[b]));
        auto labelled = [](const std::vector<std::string> &p) { return !p.empty() && !p[0].empty() && p[0][0] != '\t'; };
        auto indexOf = [&](const ir::Block *x) { return static_cast<std::size_t>(std::find(blocks.begin(), blocks.end(), x) - blocks.begin()); };
        auto special = [&](const ir::Block *x) { return chain_.count(x) || arms_.count(x) || tail_.count(x) || latch_.count(x) || makeAt_.count(x); };
        // a way out: its lines without the branch on, and the label it ends at
        auto wayOut = [&](std::size_t at, std::vector<std::string> &body, std::string &end) {
            const ir::Inst *t = blocks[at]->terminator();
            if (t == nullptr || t->op() != ir::Op::Br || special(blocks[at])) return false;
            body.assign(piece[at].begin() + (labelled(piece[at]) ? 1 : 0), piece[at].end());
            if (body.size() >= 2 && body.back() == "\tNOP\t5" && body[body.size() - 2].compare(0, 3, "\tB\t") == 0) {
                end = body[body.size() - 2].substr(3);
                body.resize(body.size() - 2);
            } else if (at + 1 < n && labelled(piece[at + 1])) end = piece[at + 1][0].substr(0, piece[at + 1][0].size() - 1);
            else return false;
            for (const std::string &l : body) if (l.empty() || l[0] != '\t' || l.find("\tB\t") != std::string::npos) return false;
            return true;
        };
        bool any = false;
        std::vector<bool> gone(n, false);
        for (std::size_t g = 0; g + 1 < n; g++) {
            // the loop next, or the first test's way out between them (fallen into, the loop branched to)
            const ir::Block *G = blocks[g];
            const ir::Inst *tg = G->terminator();
            if (tg == nullptr || tg->op() != ir::Op::CondBr || special(G) || gone[g]) continue;
            std::size_t lb = g + 1;
            bool between = false;
            if (to(tg, 0) != blocks[lb] && to(tg, 1) != blocks[lb]) continue;
            if (g + 2 < n && !labelled(piece[g + 1]) && blocks[g + 1]->numPreds() == 1 && blocks[g + 1]->terminator() != nullptr &&
                blocks[g + 1]->terminator()->op() == ir::Op::Br && (to(tg, 0) == blocks[g + 2] || to(tg, 1) == blocks[g + 2])) { lb = g + 2; between = true; }
            const ir::Block *B = blocks[lb];
            const ir::Inst *tb = B->terminator();
            if (tb == nullptr || tb->op() != ir::Op::CondBr || special(B)) continue;
            if (B->numPreds() != 2 || !labelled(piece[lb]) || gone[lb]) continue;
            int gs = -1, bs = -1;                           // the side of each that goes on into the loop
            for (unsigned k = 0; k < 2; k++) { if (to(tg, k) == B) gs = static_cast<int>(k); if (to(tb, k) == B) bs = static_cast<int>(k); }
            if (gs < 0 || bs < 0 || to(tg, static_cast<unsigned>(1 - gs)) == B || to(tb, static_cast<unsigned>(1 - bs)) == B) continue;
            const ir::Block *x0 = to(tg, static_cast<unsigned>(1 - gs)), *x1 = to(tb, static_cast<unsigned>(1 - bs));
            const std::string L = blockLabel(B), out0 = blockLabel(x0), out1 = blockLabel(x1);
            if (between && x0 != blocks[g + 1]) continue;
            std::vector<std::string> &pg = piece[g], &pb = piece[lb];
            // G ends `[!p] B out0; NOP 5`, B `[p] B L; NOP 5` and, where out1 is not what follows, `B out1; NOP 5`
            if (pg.size() < 3 || pb.size() < 4 || pg.back() != "\tNOP\t5" || pb.back() != "\tNOP\t5") continue;
            std::size_t be = pb.size() - 2;
            if (pb[be] == "\tB\t" + out1) { if (be < 3 || pb[be - 1] != "\tNOP\t5") continue; be -= 2; }
            const std::string &jg = pg[pg.size() - 2], &jb = pb[be];
            std::string p;
            if (jb == "\t[A1]\tB\t" + L) p = "A1"; else if (jb == "\t[!A1]\tB\t" + L) p = "!A1"; else continue;
            const std::string np = p == "A1" ? "!A1" : "A1";
            if (jg != (between ? "\t[" + p + "]\tB\t" + L : "\t[" + np + "]\tB\t" + out0)) continue;
            const std::size_t g0 = labelled(pg) ? 1 : 0, ge = pg.size() - 2;
            std::size_t k = 0;
            while (k < ge - g0 && k < be - 1 && pg[ge - 1 - k] == pb[be - 1 - k]) k++;
            const std::size_t steps = be - 1 - k;
            if (k == 0 || steps == 0 || steps > 4) continue;
            const std::string &last = pb[be - 1];
            if (last.size() < 4 || last.compare(last.size() - 4, 4, ", A1") != 0) continue;
            // a test of what it reads from memory: a count's test is better at the foot, where the pipeliner looks
            bool reads = false;
            for (std::size_t q = be - k; q < be; q++) if (pb[q].compare(0, 3, "\tLD") == 0) reads = true;
            if (!reads) continue;
            bool plain = true;
            for (std::size_t q = 1; q < be && plain; q++) plain = !pb[q].empty() && pb[q][0] == '\t' && pb[q].find("\tB\t") == std::string::npos;
            if (!plain) continue;
            // the two ways out
            const std::size_t a0 = indexOf(x0), a1 = indexOf(x1);
            if (a0 >= n || a1 >= n || (between && x0 == x1)) continue;
            if (x0 != x1) {
                std::vector<std::string> b0, b1;
                std::string e0, e1;
                if (gone[a0] || gone[a1] || !wayOut(a0, b0, e0) || !wayOut(a1, b1, e1) || b0 != b1 || e0 != e1) continue;
            }
            std::vector<std::string> test(pb.begin() + static_cast<long>(be - k), pb.begin() + static_cast<long>(be));
            std::vector<std::string> step(pb.begin() + 1, pb.begin() + static_cast<long>(be - k));
            pg.resize(ge - k);
            std::vector<std::string> loop(1, pb[0]);
            loop.insert(loop.end(), test.begin(), test.end());
            loop.push_back("\t[" + np + "]\tB\t" + out1);
            loop.push_back("\tNOP\t5");
            loop.insert(loop.end(), step.begin(), step.end());
            loop.push_back("\tB\t" + L);
            loop.push_back("\tNOP\t5");
            pb.swap(loop);
            // the first test's own way out: nothing else comes to it
            if (between) gone[g + 1] = true;
            else if (x0 != x1 && tg->target(static_cast<unsigned>(1 - gs)) == x0 && x0->numPreds() == 1 && a0 > 0 && a0 != g + 2) {
                const std::vector<std::string> &before = piece[a0 - 1];
                if (before.size() >= 2 && before.back() == "\tNOP\t5" && before[before.size() - 2].compare(0, 3, "\tB\t") == 0) gone[a0] = true;
            }
            any = true;
        }
        // **A branch on a test to the same test goes where that one would send it**: `CMPGT A7, A6, A1; [A1] B L` with
        // `L: CMPGT A7, A6, A1; [!A1] B M` then what follows L - the second test says what the first did (a join
        // the IR left between `if (i <= j)` and `while (i <= j)`), and its branch was six cycles to fall out of.
        if (std::getenv("CPP11_C6XSAME") == nullptr) {
            std::map<std::string, std::size_t> at;
            for (std::size_t b = 0; b < n; b++) if (!gone[b] && labelled(piece[b])) at[piece[b][0].substr(0, piece[b][0].size() - 1)] = b;
            for (std::size_t g = 0; g < n; g++) {
                if (gone[g]) continue;
                std::vector<std::string> &p = piece[g];
                for (std::size_t j = 1; j + 1 < p.size(); j++) {
                    const std::string &cmp = p[j - 1], &br = p[j];
                    if (cmp.compare(0, 4, "\tCMP") != 0 || cmp.size() < 4 || cmp.compare(cmp.size() - 4, 4, ", A1") != 0) continue;
                    const bool yes = br.compare(0, 8, "\t[A1]\tB\t") == 0, no = br.compare(0, 9, "\t[!A1]\tB\t") == 0;
                    if (!yes && !no) continue;
                    const std::map<std::string, std::size_t>::const_iterator t = at.find(br.substr(yes ? 8 : 9));
                    if (t == at.end() || t->second == g) continue;
                    const std::vector<std::string> &q = piece[t->second];
                    if (q.size() < 4 || q[1] != cmp || q[3] != "\tNOP\t5") continue;
                    const bool yes2 = q[2].compare(0, 8, "\t[A1]\tB\t") == 0, no2 = q[2].compare(0, 9, "\t[!A1]\tB\t") == 0;
                    if (!yes2 && !no2) continue;
                    std::string to;
                    if (yes2 == yes) to = q[2].substr(yes2 ? 8 : 9);
                    else if (q.size() == 6 && q[4].compare(0, 3, "\tB\t") == 0 && q[5] == "\tNOP\t5") to = q[4].substr(3);
                    else if (q.size() == 4) {
                        std::size_t nx = t->second + 1;
                        while (nx < n && gone[nx]) nx++;
                        if (nx < n && labelled(piece[nx])) to = piece[nx][0].substr(0, piece[nx][0].size() - 1);
                    }
                    if (to.empty() || !at.count(to)) continue;
                    p[j] = std::string(yes ? "\t[A1]\tB\t" : "\t[!A1]\tB\t") + to;
                    any = true;
                }
            }
        }
        if (!any) return;
        text.resize(starts[0]);                         // what stands before the first block stays
        for (std::size_t b = 0; b < n; b++) if (!gone[b]) for (const std::string &l : piece[b]) text += l + "\n";
    }

private:
    const ir::Function &f_;
    const ir::Allocation &a_;
    const std::vector<ir::PhysReg> &regs_;
    std::string prefix_, returnLabel_;
    int frame_, save_;
    bool rootInPlace_;
    const ::Target &ast_;
    bool ok_ = true;
    int labels_ = 0;
    std::set<const ir::Block *, ir::InOrder> pads_;                // the landing pads' blocks, and each pad's region
    std::map<const ir::Block *, int> padAt_;
    int open_ = 0, ranges_ = 0;                       // the region whose calls are being written, and where it began
    std::string openedAt_;
    std::map<int, std::string> home_;                 // a spill slot kept in a register of the B side
    std::map<const ir::Value *, int> slotAt_;        // a frame object: bytes below A15 where it starts
    int spillBase_ = 0;                              // spill slot k starts spillBase_ + 8 * (k + 1) bytes below A15
    std::map<const ir::Inst *, const char *> loadAs_;   // a narrow load: the mnemonic its readers ask for
    std::unique_ptr<ir::DomTree> dom_;
    std::map<const ir::Block *, std::set<const ir::Block *, ir::InOrder>, ir::InOrder> loops_;   // by head: the blocks of its loops
    std::set<const ir::Block *, ir::InOrder> calling_;            // the heads of loops that call
    bool calls_ = false;
    bool pairs_ = false;                             // a double somewhere: A31:A30 is a scratch pair
    struct Indexed { const ir::Value *base, *index; int size = 0; };
    std::map<const ir::Inst *, Indexed> remat_;      // a copy of an address not made: it makes it
    std::map<const ir::Inst *, Indexed> indexed_;    // a load or store through `*+base[index]`
    std::set<const ir::Inst *> folded_;              // the address and the scaled index such accesses took: not written
    std::map<const ir::Block *, const ir::Block *> through_;   // a block that writes nothing: where it goes
    // One side of a branch written in place: 0 nothing (it goes straight to where the two meet), 1 a block of a few
    // instructions, 2 a test and, on its side `innerSide`, such a block.
    struct Arm { int kind = 0; const ir::Block *block = nullptr, *inner = nullptr; unsigned innerSide = 0; };
    struct Arms { Arm side[2]; const ir::Block *join = nullptr; };
    std::map<const ir::Block *, Arms> arms_;
    struct Chain { const ir::Block *target, *other, *otherRaw; unsigned side; bool plain = false; std::vector<std::pair<const ir::Block *, unsigned> > tests; };
    std::map<const ir::Block *, Chain> chain_;       // by the first test's block: the tests after it that go to one place
    std::map<const ir::Block *, int> latch_;         // a block whose branch takes that side's moves and its branch on in place
    std::map<const ir::Block *, int> tail_;          // a block whose branch takes that side's short way out in place
    mutable const ir::Block *at_ = nullptr;          // the block looked at or written
    std::map<const ir::Block *, std::map<std::string, std::string> > local_;   // by head: what that loop alone keeps
    std::map<const ir::Block *, const ir::Block *> top_;                       // a block of such a loop: its head
    std::map<const ir::Block *, std::vector<std::pair<const ir::Value *, std::string> > > makeAt_;   // made at a block's end
    std::map<std::string, std::string> kept_;        // a constant or an address a loop reads: the register that holds it
    std::vector<std::pair<const ir::Value *, std::string> > keptOrder_;
    std::set<const ir::Inst *> fused_;               // a compare written into A1 for its block's branch
    std::map<const ir::Inst *, bool> fusedNeg_;

    // ---- what is taken ----
    // CPP11_C6XLOWER_WHY: the first thing that keeps a function on the walker, on stderr
    bool no(const std::string &why) const {
        if (std::getenv("CPP11_C6XLOWER_WHY") != nullptr) std::fprintf(stderr, "lower %s: %s\n", f_.name().c_str(), why.c_str());
        return false;
    }
    bool fits() const {
        if (f_.isVariadic || f_.args().size() > kMaxArgs) return no("variadic, or over six parameters");
        if (!f_.returnType().isVoid() && !passed(f_.returnType())) return no("returns " + ir::typeName(f_.returnType()));
        for (const ir::Arg *x : f_.args()) if (!passed(x->type())) return no("a parameter of type " + ir::typeName(x->type()));
        for (std::size_t b = 0; b < f_.numBlocks(); b++)
            for (const ir::Inst *i = f_.block(b)->first(); i != nullptr; i = i->next())
                if (!fitsInst(*i)) return no(std::string(ir::opName(i->op())) + " " + ir::typeName(i->type()) + (i->numOps() ? " of " + ir::typeName(i->op(0)->type()) : ""));
        // what a landing pad reads it reads from the frame: no register of the function's code is its own there
        for (const ir::Block *b : pads_)
            for (const ir::Inst *i = b->first(); i != nullptr; i = i->next())
                for (const ir::Value *v : i->ops())
                    if (v->isArg() || (v->isInst() && pads_.count(static_cast<const ir::Inst *>(v)->parent()) == 0)) return no("a pad that reads a register");
        return true;
    }
    // The blocks only an exception comes to.
    void findPads() {
        const ir::Inst *enter = f_.entry()->terminator();
        if (enter == nullptr || enter->op() != ir::Op::Enter) return;
        std::vector<const ir::Block *> work(enter->targets().begin() + 1, enter->targets().end());
        for (std::size_t k = 0; k < work.size(); k++) padAt_[work[k]] = static_cast<int>(k) + 1;
        while (!work.empty()) {
            const ir::Block *b = work.back();
            work.pop_back();
            if (pads_.insert(b).second) for (const ir::Block *x : b->succs()) work.push_back(x);
        }
    }
    std::string padLabel(int region) const { return prefix_ + "pad" + std::to_string(region); }
    // The calls from here on are of region `region`: the stretch open is closed after the last of its calls, with a
    // row for its pad and one for each clean-up around it, which TI's personality goes on to from the first.
    void range(int region) {
        if (region == open_) return;
        if (open_ != 0) {
            const std::string end = prefix_ + "tryend" + std::to_string(ranges_);
            emitLabel(end);
            const ir::Function::Region &own = f_.regions[static_cast<std::size_t>(open_ - 1)];
            row(open_, end);
            if (!own.terminate)
                for (const int o : own.around) {
                    const ir::Function::Region &r = f_.regions[static_cast<std::size_t>(o - 1)];
                    if (r.types.empty() && !r.terminate && !r.handsOver) row(o, end);
                }
        }
        open_ = region;
        if (region == 0) return;
        openedAt_ = prefix_ + "try" + std::to_string(++ranges_);
        emitLabel(openedAt_);
    }
    void row(int region, const std::string &end) { rows.push_back(Row{ region, openedAt_, end, padLabel(region) }); }
    static bool operandsAre(const ir::Inst &i, bool (*what)(ir::Type)) {
        for (unsigned k = 0; k < i.numOps(); k++) if (!what(i.op(k)->type())) return false;
        return true;
    }
    static bool wordOrBit(ir::Type t) { return wordLike(t) || bit(t); }
    bool fitsInst(const ir::Inst &i) const {
        const ir::Type t = i.type();
        switch (i.op()) {
        case ir::Op::Add: case ir::Op::Sub: case ir::Op::Mul: case ir::Op::Shl: case ir::Op::LShr: case ir::Op::AShr:
        case ir::Op::SDiv: case ir::Op::UDiv: case ir::Op::SRem: case ir::Op::URem: case ir::Op::MulHiS: case ir::Op::MulHiU:
        case ir::Op::Abs: case ir::Op::SMin: case ir::Op::SMax: case ir::Op::UMin: case ir::Op::UMax:
            return t == ir::i32() && operandsAre(i, wordLike);
        case ir::Op::And: case ir::Op::Or: case ir::Op::Xor:
            return (t == ir::i32() || bit(t)) && operandsAre(i, wordOrBit);
        case ir::Op::FAdd: case ir::Op::FSub: case ir::Op::FMul: case ir::Op::FDiv: case ir::Op::FNeg: case ir::Op::FAbs:
            for (unsigned k = 0; k < i.numOps(); k++) if (i.op(k)->type() != t) return false;
            return floating(t);
        case ir::Op::FCmp:
            return floating(i.op(0)->type()) && i.op(1)->type() == i.op(0)->type();
        case ir::Op::SIToFP: case ir::Op::UIToFP:
            return floating(t) && i.op(0)->type() == ir::i32();
        case ir::Op::FPToSI: case ir::Op::FPToUI:
            return t == ir::i32() && floating(i.op(0)->type());
        case ir::Op::FPExt:
            return wide(t) && flt(i.op(0)->type());
        case ir::Op::FPTrunc:
            return flt(t) && wide(i.op(0)->type());
        case ir::Op::ICmp:
            return operandsAre(i, wordLike) || (narrow(i.op(0)->type()) && i.op(1)->type() == i.op(0)->type());
        case ir::Op::Select:
            return held(t) && bit(i.op(0)->type());
        case ir::Op::Trunc:
            return (narrow(t) || bit(t)) && wordLike(i.op(0)->type());
        case ir::Op::ZExt: case ir::Op::SExt:
            return (t == ir::i32() && (narrow(i.op(0)->type()) || bit(i.op(0)->type()))) || (narrow(t) && bit(i.op(0)->type()));
        case ir::Op::Enter: case ir::Op::Landing:
            return true;
        case ir::Op::PtrToInt: case ir::Op::IntToPtr:
            return wordLike(t) && wordLike(i.op(0)->type());
        case ir::Op::Load:
            return (held(t) && !bit(t)) && wordLike(i.op(0)->type());
        case ir::Op::Store:
            return held(i.memType) && !bit(i.memType) && held(i.op(1)->type()) && wordLike(i.op(0)->type());
        case ir::Op::PtrAdd:
            return operandsAre(i, wordLike);
        case ir::Op::Call: {
            if (!(t.isVoid() || passed(t)) || !operandsAre(i, passed)) return false;
            if (i.astCall != nullptr && i.astCall->isAlloca()) return false;
            // a variadic callee's last named argument and all after it go on the stack; no other call passes one there yet
            if (i.astCall != nullptr && i.astCall->isVariadic()) return i.numOps() - i.firstArg() <= 12;
            if (i.numOps() - i.firstArg() > kMaxArgs) return false;
            return i.astCall != nullptr || !i.sym.empty();
        }
        case ir::Op::Phi: case ir::Op::Copy:
            return held(t);
        case ir::Op::MemCpy: case ir::Op::MemSet:
            return wordLike(i.op(0)->type()) && wordLike(i.op(2)->type()) && (i.op() == ir::Op::MemSet ? held(i.op(1)->type()) : wordLike(i.op(1)->type()));
        case ir::Op::Ret:
            return i.numOps() == 0 || passed(i.op(0)->type());
        case ir::Op::Switch:
            return i.op(0)->type() == ir::i32();
        case ir::Op::Br: case ir::Op::CondBr: case ir::Op::Unreachable:
            return true;
        default:
            return false;
        }
    }

    // ---- the frame ----
    void layOut() {
        int below = frame_;
        for (const ir::Slot *s : f_.slots()) {
            if (!s->hasUses()) continue;
            if (s->astOffset != 0) { slotAt_[s] = save_ + s->astOffset; continue; }
            below += (s->size() + 7) / 8 * 8;
            slotAt_[s] = save_ + below;
        }
        spillBase_ = save_ + below;
        extraFrame = below - frame_ + 8 * a_.spillSlots;
        for (int r : a_.calleeSaved) saved.insert(regs_[static_cast<std::size_t>(r)].name);
        for (const ir::Arg *x : f_.args()) if (wide(x->type())) pairs_ = true;
        for (std::size_t b = 0; b < f_.numBlocks(); b++)
            for (const ir::Inst *i = f_.block(b)->first(); i != nullptr; i = i->next()) {
                if (wide(i->type())) pairs_ = true;
                for (unsigned k = 0; k < i->numOps(); k++) if (wide(i->op(k)->type())) pairs_ = true;
            }
        // what each narrow load's readers ask of it: all one extension, and the load does it
        for (std::size_t b = 0; b < f_.numBlocks(); b++)
            for (const ir::Inst *i = f_.block(b)->first(); i != nullptr; i = i->next()) {
                if (i->op() != ir::Op::Load || !narrow(i->type())) continue;
                bool sign = false, zero = false, either = false, other = false;
                for (const ir::Use &u : i->uses()) {
                    if (u.user->op() == ir::Op::SExt) sign = true;
                    else if (u.user->op() == ir::Op::ZExt) zero = true;
                    else if (u.user->op() == ir::Op::ICmp) {
                        if (u.user->pred() == ir::Pred::Eq || u.user->pred() == ir::Pred::Ne) either = true;   // equal either way
                        else (signedOrder(u.user->pred()) ? sign : zero) = true;
                    } else if (u.user->op() != ir::Op::Store || u.index != 1) other = true;
                }
                const bool byte = i->type().kind == ir::Ty::I8;
                if (!other && (sign || zero || either) && !(sign && zero)) loadAs_[i] = sign ? (byte ? "LDB" : "LDH") : (byte ? "LDBU" : "LDHU");
            }
    }

    // Where a terminator's k-th way arrives, past the blocks that write nothing.
    const ir::Block *to(const ir::Inst *t, unsigned k) const {
        const ir::Block *b = t->target(k);
        for (std::size_t n = 0; n <= through_.size(); n++) {
            const std::map<const ir::Block *, const ir::Block *>::const_iterator it = through_.find(b);
            if (it == through_.end()) break;
            b = it->second;
        }
        return b;
    }
    // The compare a conditional branch reads, where it is written into A1 for it.
    const ir::Inst *fusedTest(const ir::Inst *t) const {
        const ir::Inst *c = t->op(0)->isInst() ? static_cast<const ir::Inst *>(t->op(0)) : nullptr;
        return c != nullptr && c->op() == ir::Op::ICmp && fusable(*c) ? c : nullptr;
    }
    // A block that is a test and a little register work nothing outside it reads: it may run where it was jumped over.
    bool testOnly(const ir::Block *b) const {
        const ir::Inst *t = b->terminator();
        if (t == nullptr || t->op() != ir::Op::CondBr) return false;
        const At here(*this, b);
        const ir::Inst *c = fusedTest(t);
        if (c == nullptr) return false;
        int count = 0;
        for (const ir::Inst *i = b->first(); i != t; i = i->next()) {
            if (silent(*i)) continue;
            if (i == c) { for (unsigned k = 0; k < 2; k++) if (!(inRegister(i->op(k)) || i->op(k)->isConstInt())) return false; continue; }
            switch (i->op()) {
            case ir::Op::Add: case ir::Op::Sub: case ir::Op::And: case ir::Op::Or: case ir::Op::Xor: case ir::Op::Shl: case ir::Op::LShr: case ir::Op::AShr:
            case ir::Op::SExt: case ir::Op::ZExt: case ir::Op::PtrAdd:
                break;
            default:
                return false;
            }
            if (!allocated(i) || ++count > 3) return false;
            for (unsigned k = 0; k < i->numOps(); k++) if (!(inRegister(i->op(k)) || i->op(k)->isConstInt() || i->op(k)->isGlobal())) return false;
            for (const ir::Use &u : i->uses()) if (u.user->parent() != b || u.user->op() == ir::Op::Phi) return false;
        }
        return true;
    }
    const ir::Block *past(const ir::Block *b) const {
        for (std::size_t n = 0; n <= through_.size(); n++) {
            const std::map<const ir::Block *, const ir::Block *>::const_iterator it = through_.find(b);
            if (it == through_.end()) break;
            b = it->second;
        }
        return b;
    }
    // A block of a few moves between registers that goes one way.
    bool movesOnly(const ir::Block *b, int most = 4) const {
        const ir::Inst *t = b->terminator();
        if (t == nullptr || t->op() != ir::Op::Br || makeAt_.count(b)) return false;
        const At here(*this, b);
        int count = 0;
        for (const ir::Inst *i = b->first(); i != t; i = i->next()) {
            if (silent(*i)) continue;
            if (i->op() != ir::Op::Copy || !allocated(i) || wide(i->type()) || ++count > most) return false;
            if (!(inRegister(i->op(0)) || i->op(0)->isConstInt())) return false;
        }
        return true;
    }
    // A block of a few moves and a branch on, which a branch to it can do for itself.
    bool onward(const ir::Block *b) const {
        if (std::getenv("CPP11_C6XONWARD") != nullptr || b == f_.block(0) || !movesOnly(b)) return false;
        const ir::Block *d = to(b->terminator(), 0);
        return d != b && !through_.count(b);
    }
    // A block of a few instructions that goes one way: what a branch round it would skip.
    bool shortArm(const ir::Block *b) const {
        const ir::Inst *t = b->terminator();
        if (t == nullptr || t->op() != ir::Op::Br || makeAt_.count(b)) return false;
        const At here(*this, b);
        int count = 0;
        for (const ir::Inst *i = b->first(); i != t; i = i->next()) {
            if (silent(*i)) continue;
            switch (i->op()) {
            case ir::Op::Copy: case ir::Op::Add: case ir::Op::Sub: case ir::Op::And: case ir::Op::Or: case ir::Op::Xor: case ir::Op::Shl: case ir::Op::LShr:
            case ir::Op::AShr: case ir::Op::PtrAdd: case ir::Op::Load: case ir::Op::Store:
                break;
            default:
                return false;
            }
            if ((!i->type().isVoid() && !allocated(i)) || ++count > 3) return false;
            for (unsigned k = 0; k < i->numOps(); k++) if (!(inRegister(i->op(k)) || i->op(k)->isConstInt() || i->op(k)->isGlobal())) return false;
        }
        return count > 0;
    }
    Arm armOf(const ir::Block *raw, const std::set<const ir::Block *, ir::InOrder> &own, const ir::Block *first, const ir::Block *&dest) const {
        Arm r;
        dest = past(raw);
        if (through_.count(raw) || raw == first || chain_.count(raw) || arms_.count(raw)) return r;
        for (const ir::Block *p : raw->preds()) if (!own.count(p)) return r;
        const ir::Inst *t = raw->terminator();
        if (shortArm(raw)) { r.kind = 1; r.block = raw; dest = to(t, 0); return r; }
        if (t == nullptr || t->op() != ir::Op::CondBr || !testOnly(raw)) return r;
        for (unsigned zs = 0; zs < 2; zs++) {
            const ir::Block *z = t->target(zs);
            if (z == raw || z == first || through_.count(z) || z->numPreds() != 1 || !shortArm(z) || to(z->terminator(), 0) != to(t, 1 - zs)) continue;
            r.kind = 2; r.block = raw; r.inner = z; r.innerSide = zs;
            dest = to(t, 1 - zs);
            return r;
        }
        return r;
    }
    // b's instructions, each under the predicate q (`A1`, `!A2`).
    void under(std::string q, const ir::Block *b, bool all) {
        std::string before, body;
        before.swap(text);
        for (const ir::Inst *x = b->first(); x != nullptr; x = x->next()) if (all || !x->isTerminator()) emit(*x, nullptr);
        body.swap(text);
        text.swap(before);
        // A2 is a scratch register too: where the arm names it, the condition moves out of its way
        if (q.find("A2") != std::string::npos && body.find("A2") != std::string::npos) { line("MV\tA2, B0"); q = q[0] == '!' ? "!B0" : "B0"; }
        for (std::size_t at = 0; at < body.size();) {
            const std::size_t end = body.find('\n', at);
            const std::string l = body.substr(at, end - at);
            at = end + 1;
            text += l.compare(0, 4, "\tNOP") == 0 ? l + "\n" : "\t[" + q + "]" + l + "\n";
        }
    }
    void arm(const Arm &a, const std::string &q) {
        if (a.kind == 1) { under(q, a.block, false); return; }
        if (a.kind != 2) return;
        // the inner test is made whatever the outer one said, and holds only where the outer one let it be made
        const ir::Inst *tx = a.block->terminator(), *cx = fusedTest(tx);
        std::string q2 = "A2";
        for (const ir::Inst *y = a.block->first(); y != tx; y = y->next()) {
            if (y != cx) { emit(*y, nullptr); continue; }
            const At here(*this, a.block);
            const bool n = compare(y->pred(), y->op(0), y->op(1), "A2") != (a.innerSide != 0);
            if (q == "A1") op3(n ? "CMPGT" : "AND", "A1", "A2", "A2");
            else if (!n) op3("CMPGT", "A2", "A1", "A2");
            else { op3("OR", "A1", "A2", "A2"); q2 = "!A2"; }
        }
        under(q2, a.inner, false);
    }
    void arms(const Arms &a, const std::string &yes, const ir::Block *next) {
        arm(a.side[0], yes);
        arm(a.side[1], yes[0] == '!' ? yes.substr(1) : "!" + yes);
        if (a.join != next) { line("B\t" + blockLabel(a.join)); line("NOP\t5"); }
    }
    bool plainCompare(const ir::Inst *c) {
        const At here(*this, c->parent());
        std::string before;
        before.swap(text);
        compare(c->pred(), c->op(0), c->op(1), "A1");
        const bool one = std::count(text.begin(), text.end(), '\n') == 1;
        text.swap(before);
        return one;
    }
    // An instruction that writes no text.
    bool silent(const ir::Inst &i) const {
        if (i.op() == ir::Op::Phi || folded_.count(&i)) return true;
        if (remat_.count(&i)) return false;
        if (i.op() != ir::Op::Copy && i.op() != ir::Op::PtrToInt && i.op() != ir::Op::IntToPtr) return false;
        return allocated(&i) && inRegister(i.op(0)) && regName(&i) == regName(i.op(0));
    }

    // ---- what a loop reads and no instruction makes: kept in a register of its own ----
    // any: a constant no instruction takes as a number of its own (what a store writes) - a small one too
    std::string keyOf(const ir::Value *v, bool any) const {
        if (v->isSlot()) {
            const std::map<const ir::Value *, int>::const_iterator at = slotAt_.find(v);
            return at != slotAt_.end() && at->second > 31 ? "s" + std::to_string(at->second) : std::string();
        }
        if (v->isGlobal()) return "g" + static_cast<const ir::Global *>(v)->name();
        if (v->isConstFP() && flt(v->type())) return "k" + std::to_string(static_cast<long>(static_cast<std::int32_t>(bits32(v))));
        if (v->isConstFP() && wide(v->type())) return "d" + std::to_string(bits64(v));
        if (v->isConstInt() && (any || wordLike(v->type()))) {
            const long k = static_cast<long>(static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(v)->value()));
            if (any || k < -16 || k > 15) return "k" + std::to_string(k);
        }
        return std::string();
    }
    const std::string *keptIn(const ir::Value *v) const { return keptAt(v, at_); }
    // in the block: what the whole function keeps, or the loop the block is in
    const std::string *keptAt(const ir::Value *v, const ir::Block *b) const {
        if ((kept_.empty() && local_.empty()) || !(v->isGlobal() || v->isConst() || v->isSlot()) || pads_.count(b)) return nullptr;
        const std::string key = keyOf(v, true);
        const std::map<std::string, std::string>::const_iterator it = kept_.find(key);
        if (it != kept_.end()) return &it->second;
        const std::map<const ir::Block *, const ir::Block *>::const_iterator top = top_.find(b);
        if (top == top_.end()) return nullptr;
        const std::map<std::string, std::string> &own = local_.find(top->second)->second;
        const std::map<std::string, std::string>::const_iterator l = own.find(key);
        return l == own.end() ? nullptr : &l->second;
    }
    // The block whose instructions are looked at or written: what is kept differs from loop to loop.
    struct At {
        const C6747Lower &me; const ir::Block *was;
        At(const C6747Lower &m, const ir::Block *b) : me(m), was(m.at_) { m.at_ = b; }
        ~At() { me.at_ = was; }
    };
    // The loops: a back edge is one to a block that dominates its source.
    void findLoops() {
        for (std::size_t b = 0; b < f_.numBlocks(); b++) {
            const ir::Block *from = f_.block(b);
            for (const ir::Inst *i = from->first(); i != nullptr; i = i->next()) if (callLike(*i)) calls_ = true;
            for (const ir::Block *head : from->succs()) {
                if (!dom_->dominates(head, from)) continue;
                std::set<const ir::Block *, ir::InOrder> &body = loops_[head];
                body.insert(head);
                std::vector<const ir::Block *> work(1, from);
                while (!work.empty()) {
                    const ir::Block *x = work.back();
                    work.pop_back();
                    if (!body.insert(x).second) continue;
                    for (const ir::Block *p : x->preds()) work.push_back(p);
                }
            }
        }
        for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &l : loops_)
            for (const ir::Block *b : l.second)
                for (const ir::Inst *i = b->first(); i != nullptr; i = i->next()) if (callLike(*i)) calling_.insert(l.first);
    }
    // **A value the allocator had no register for stays on the B side where one is free** - in B10 to B12 across calls, in
    // B24 to B31 where there are none - and is not stored and loaded: a move is a cycle, a load five.
    void house() {
        if (std::getenv("CPP11_C6XHOUSE") != nullptr) return;
        std::map<int, long> weight;
        std::set<int> two;
        auto count = [&](const ir::Value *v, long w) {
            if (!(v->isInst() || v->isArg()) || inRegister(v) || !hasPlace(v)) return;
            const int slot = a_.spill[static_cast<std::size_t>(v->id())];
            if (wide(v->type())) two.insert(slot); else weight[slot] += w;
        };
        for (const ir::Arg *x : f_.args()) count(x, 1);
        for (std::size_t b = 0; b < f_.numBlocks(); b++) {
            const ir::Block *at = f_.block(b);
            long w = 1;
            for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &l : loops_) if (l.second.count(at) && w < 1000) w *= 10;
            for (const ir::Inst *i = at->first(); i != nullptr; i = i->next()) {
                if (!i->type().isVoid()) count(i, w);
                for (const ir::Value *v : i->ops()) count(v, w);
            }
        }
        std::vector<std::pair<long, int> > order;
        for (const std::pair<const int, long> &x : weight) if (!two.count(x.first) && x.second >= 3) order.push_back(std::make_pair(-x.second, x.first));
        std::sort(order.begin(), order.end());
        static const char *const kAcross[] = { "B10", "B11", "B12" };
        static const char *const kWithin[] = { "B24", "B25", "B26", "B27", "B28", "B29", "B30", "B31" };
        const std::size_t n = calls_ ? 3 : 8;
        for (std::size_t k = 0; k < order.size() && k < n; k++) {
            home_[order[k].second] = calls_ ? kAcross[k] : kWithin[k];
            if (calls_) saved.insert(kAcross[k]);
        }
    }
    const std::string *homeOf(const ir::Value *v) const {
        const std::map<int, std::string>::const_iterator it = home_.find(a_.spill[static_cast<std::size_t>(v->id())]);
        return it == home_.end() ? nullptr : &it->second;
    }
    void keep() {
        if (std::getenv("CPP11_C6XKEEP") != nullptr) return;
        const std::map<const ir::Block *, std::set<const ir::Block *, ir::InOrder>, ir::InOrder> &loops = loops_;
        const bool calls = calls_;
        if (loops.empty()) return;
        std::map<std::string, long> weight;
        std::map<std::string, const ir::Value *> one;
        std::vector<std::string> order;
        const std::set<const ir::Block *, ir::InOrder> *within = nullptr;
        auto weigh = [&]() {
          weight.clear();
          order.clear();
          for (std::size_t b = 0; b < f_.numBlocks(); b++) {
            const ir::Block *at = f_.block(b);
            if ((within != nullptr && !within->count(at)) || pads_.count(at)) continue;
            long w = 1;
            for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &l : loops) if (l.second.count(at) && w < 1000) w *= 10;
            if (w == 1) continue;
            for (const ir::Inst *i = at->first(); i != nullptr; i = i->next()) {
                const bool shift = i->op() == ir::Op::Shl || i->op() == ir::Op::LShr || i->op() == ir::Op::AShr;
                for (unsigned k = 0; k < i->numOps(); k++) {
                    if ((shift || i->op() == ir::Op::Sub) && k == 1) continue;       // a count, or what is added negated
                    if (i->op() == ir::Op::Call && k < i->firstArg()) continue;
                    if (i->op(k)->isSlot() && k == 0 && (i->op() == ir::Op::Load || i->op() == ir::Op::Store) && slotAt_.count(i->op(k)) &&
                        reaches(slotAt_[i->op(k)] - static_cast<int>(i->imm), i->memType.bytes(32))) continue;
                    const std::string key = keyOf(i->op(k), i->op() == ir::Op::Store && k == 1);
                    if (key.empty()) continue;
                    if (!weight.count(key)) { order.push_back(key); one[key] = i->op(k); }
                    weight[key] += w;
                }
            }
          }
          std::stable_sort(order.begin(), order.end(), [&](const std::string &x, const std::string &y) { return weight[x] > weight[y]; });
        };
        weigh();
        // the registers nothing of the body is in
        std::set<std::string> taken;
        for (std::size_t id = 0; id < a_.reg.size(); id++) if (a_.reg[id] >= 0) {
            const ir::PhysReg &r = regs_[static_cast<std::size_t>(a_.reg[id])];
            taken.insert(r.name);
            if (r.pairHigh >= 0) taken.insert(regs_[static_cast<std::size_t>(r.pairHigh)].name);
        }
        std::vector<std::string> spare;
        if (!calls) {
            if (!pairs_) spare.push_back("A30");
            for (std::size_t k = regs_.size(); k-- > 0;) if (!regs_[k].calleeSaved && !taken.count(regs_[k].name) && regs_[k].name != "A4") spare.push_back(regs_[k].name);
        }
        const std::size_t callers = spare.size();
        for (std::size_t k = 0; k < regs_.size(); k++) if (regs_[k].calleeSaved && !taken.count(regs_[k].name)) spare.push_back(regs_[k].name);
        // and the B side's, which no value is in: what is kept there is read across (B13 is the return address's)
        if (calls && std::getenv("CPP11_C6XKEEPB") == nullptr) for (const char *r : { "B10", "B11", "B12" }) if (!saved.count(r)) spare.push_back(r);
        std::set<std::string> callees(spare.begin() + static_cast<long>(callers), spare.end());
        for (std::size_t k = 0, n = 0; k < order.size() && !spare.empty() && n < 8; k++) {
            const bool two = order[k][0] == 'd';
            std::size_t at = spare.size();
            for (std::size_t s = 0; s < spare.size() && at == spare.size(); s++) {
                // a save and a restore for it: an address is two instructions each time it is made, a number one
                if (callees.count(spare[s]) && weight[order[k]] < (order[k][0] == 'g' || order[k][0] == 's' ? 10 : two ? 40 : 20)) break;
                if (!two) { at = s; break; }
                if (spare[s][0] == 'A' && std::atoi(spare[s].c_str() + 1) % 2 == 0 && std::find(spare.begin(), spare.end(), high(spare[s])) != spare.end()) at = s;
            }
            if (at == spare.size()) continue;
            const std::string r = spare[at];
            kept_[order[k]] = r;
            keptOrder_.push_back(std::make_pair(one[order[k]], r));
            if (callees.count(r)) saved.insert(r);
            spare.erase(spare.begin() + static_cast<long>(at));
            if (two) { if (callees.count(high(r))) saved.insert(high(r)); spare.erase(std::find(spare.begin(), spare.end(), high(r))); }
            n++;
        }
        if (!calls || std::getenv("CPP11_C6XKEEPLOCAL") != nullptr) return;
        // A loop that does not call, in a function that does: what it reads is made in the blocks before it, in
        // registers a call may take - they hold it only while the loop runs.
        std::vector<std::string> open;
        if (!pairs_) open.push_back("A30");
        for (std::size_t k = regs_.size(); k-- > 0;) if (!regs_[k].calleeSaved && !taken.count(regs_[k].name) && regs_[k].name != "A4") open.push_back(regs_[k].name);
        if (open.empty()) return;
        for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &l : loops) {
            if (calling_.count(l.first)) continue;
            bool inner = false;
            for (const std::pair<const ir::Block *const, std::set<const ir::Block *, ir::InOrder> > &o : loops)
                if (o.first != l.first && !calling_.count(o.first) && o.second.count(l.first)) inner = true;
            if (inner) continue;
            std::vector<const ir::Block *> before;
            bool plain = true;
            for (const ir::Block *p : l.first->preds()) {
                if (l.second.count(p)) continue;
                const ir::Inst *t = p->terminator();
                if (t == nullptr || t->op() != ir::Op::Br) plain = false;
                before.push_back(p);
            }
            if (!plain || before.empty()) continue;
            within = &l.second;
            weigh();
            std::vector<std::string> left = open;
            std::map<std::string, std::string> &own = local_[l.first];
            for (std::size_t k = 0, n = 0; k < order.size() && !left.empty() && n < 8; k++) {
                if (kept_.count(order[k])) continue;
                const bool two = order[k][0] == 'd';
                std::size_t at = left.size();
                for (std::size_t s = 0; s < left.size() && at == left.size(); s++)
                    if (!two || (std::atoi(left[s].c_str() + 1) % 2 == 0 && std::find(left.begin(), left.end(), high(left[s])) != left.end())) at = s;
                if (at == left.size()) continue;
                const std::string r = left[at];
                own[order[k]] = r;
                for (const ir::Block *p : before) makeAt_[p].push_back(std::make_pair(one[order[k]], r));
                left.erase(left.begin() + static_cast<long>(at));
                if (two) left.erase(std::find(left.begin(), left.end(), high(r)));
                n++;
            }
            for (const ir::Block *b : l.second) top_[b] = l.first;
        }
    }
    // ---- `*+base[index]`: an address that is a register and an index scaled by what is read ----
    // A ptradd of two registers, or of one and a register shifted by the access's size, read by loads and stores
    // alone is not made: each access names the two registers - which must then still hold what the ptradd read, the
    // allocation knowing nothing of this.
    bool allocated(const ir::Value *v) const { return (v->isInst() || v->isArg()) && regOf(v) >= 0; }
    bool writes(const ir::Inst *x, const std::string &r) const {
        if (x->type().isVoid() || !allocated(x) || folded_.count(x)) return false;      // (one not made writes nothing)
        // a copy into the register its value is in already changes nothing
        if (x->op() == ir::Op::Copy && allocated(x->op(0)) && regOf(x) == regOf(x->op(0))) return false;
        const std::string &own = regs_[static_cast<std::size_t>(regOf(x))].name;
        return own == r || (wide(x->type()) && high(own) == r);
    }
    bool clearRun(const ir::Inst *from, const ir::Inst *to, const std::string &r1, const std::string &r2, const ir::Inst *skip) const {
        for (const ir::Inst *x = from; x != to; x = x->next()) {
            if (x == nullptr) return false;                              // `to` is not after `from`
            if (x == skip) continue;
            if ((callLike(*x) && !(kept(r1) && kept(r2))) || writes(x, r1) || writes(x, r2)) return false;
        }
        return true;
    }
    // A register a call leaves as it was.
    static bool kept(const std::string &r) { const int n = std::atoi(r.c_str() + 1); return n >= 10 && n <= 13; }
    // Nothing writes r1 or r2 on any way from `from` to `to`, which it dominates.
    bool clearBetween(const ir::Inst *from, const ir::Inst *to, const std::string &r1, const std::string &r2, const ir::Inst *skip) const {
        const ir::Block *fb = from->parent(), *tb = to->parent();
        if (fb == tb) return clearRun(from->next(), to, r1, r2, skip);
        if (!dom_->dominates(fb, tb)) return false;
        const bool held = kept(r1) && kept(r2);
        for (const ir::Inst *x = from->next(); x != nullptr; x = x->next()) if (x != skip && ((callLike(*x) && !held) || writes(x, r1) || writes(x, r2))) return false;
        std::set<const ir::Block *, ir::InOrder> ahead, behind;
        std::vector<const ir::Block *> work;
        for (const ir::Block *s : fb->succs()) work.push_back(s);
        while (!work.empty()) {
            const ir::Block *x = work.back();
            work.pop_back();
            if (x == fb || !ahead.insert(x).second) continue;
            for (const ir::Block *s : x->succs()) work.push_back(s);
        }
        for (const ir::Block *p : tb->preds()) work.push_back(p);
        while (!work.empty()) {
            const ir::Block *x = work.back();
            work.pop_back();
            if (x == fb || !behind.insert(x).second) continue;
            for (const ir::Block *p : x->preds()) work.push_back(p);
        }
        for (const ir::Block *x : behind) {
            if (!ahead.count(x) || x == tb) continue;
            for (const ir::Inst *y = x->first(); y != nullptr; y = y->next()) if (y != skip && ((callLike(*y) && !held) || writes(y, r1) || writes(y, r2))) return false;
        }
        // the access's own block: all of it where a way comes round to it again
        return clearRun(tb->first(), behind.count(tb) ? nullptr : to, r1, r2, skip);
    }
    void foldIndexes() {
        if (std::getenv("CPP11_C6XINDEX") != nullptr) return;
        struct Cand { const ir::Inst *p, *s; const ir::Value *base, *index; std::vector<const ir::Inst *> uses; bool with, without, partial; };
        std::vector<Cand> cands;
        std::vector<const ir::Inst *> shifts;
        for (std::size_t b = 0; b < f_.numBlocks(); b++)
            for (const ir::Inst *p = f_.block(b)->first(); p != nullptr; p = p->next()) {
                const At here(*this, p->parent());
                if (p->op() != ir::Op::PtrAdd || p->useCount() == 0 || !inRegister(p->op(0)) || !allocated(p->op(1))) continue;
                Cand c;
                c.p = p; c.s = nullptr; c.base = p->op(0); c.index = p->op(1); c.partial = false;
                int size = 0;
                bool ok = true;
                for (const ir::Use &u : p->uses()) {
                    const ir::Inst *l = u.user;
                    // read otherwise too (carried out of a loop, say): the address is made, and the accesses beside it
                    // do not wait for it
                    if (!((l->op() == ir::Op::Load || l->op() == ir::Op::Store) && u.index == 0) || l->imm != 0) { c.partial = true; continue; }
                    const int s = l->op() == ir::Op::Load ? l->type().bytes(32) : l->memType.bytes(32);
                    if (size != 0 && s != size) { ok = false; break; }
                    if (!allocated(c.base) && keptAt(c.base, l->parent()) != keptAt(c.base, p->parent())) { ok = false; break; }   // kept there too
                    size = s;
                    c.uses.push_back(l);
                }
                if (!ok) continue;
                if (size != 1) {
                    if (!c.index->isInst()) continue;
                    const ir::Inst *s = static_cast<const ir::Inst *>(c.index);
                    if (s->op() != ir::Op::Shl || !s->op(1)->isConstInt() || !allocated(s->op(0))) continue;
                    const std::int64_t by = static_cast<const ir::ConstInt *>(s->op(1))->value();
                    if (by < 1 || by > 3 || (1 << by) != size) continue;
                    c.s = s;
                    c.index = s->op(0);
                }
                const std::string rb = regName(c.base), ri = regName(c.index);
                if (c.partial) {
                    if (c.uses.empty()) continue;
                    // every other reader a copy in another block (the way out of a loop, say): each makes the address
                    // for itself, and the loop does not make it at all
                    bool sink = std::getenv("CPP11_C6XSINK") == nullptr;
                    std::vector<const ir::Inst *> copies;
                    for (const ir::Use &u : p->uses()) {
                        const ir::Inst *l = u.user;
                        if (std::find(c.uses.begin(), c.uses.end(), l) != c.uses.end()) { sink = sink && clearBetween(c.s != nullptr ? c.s : p, l, rb, ri, p); continue; }
                        if (l->op() == ir::Op::Copy && allocated(l) && l->parent() != p->parent() && clearBetween(c.s != nullptr ? c.s : p, l, rb, ri, p)) copies.push_back(l);
                        else sink = false;
                    }
                    if (sink) {
                        folded_.insert(p);
                        if (c.s != nullptr) shifts.push_back(c.s);
                        Indexed x; x.base = c.base; x.index = c.index; x.size = size;
                        for (const ir::Inst *l : c.uses) indexed_[l] = x;
                        for (const ir::Inst *l : copies) remat_[l] = x;
                        continue;
                    }
                    if (!allocated(p) || writes(p, rb) || writes(p, ri) || (c.s != nullptr && (writes(c.s, rb) || writes(c.s, ri)))) continue;
                    for (const ir::Inst *l : c.uses)
                        if (l->parent() == p->parent() && clearBetween(c.s != nullptr ? c.s : p, l, rb, ri, p)) { Indexed x; x.base = c.base; x.index = c.index; indexed_[l] = x; }
                    continue;
                }
                c.with = true;
                for (const ir::Inst *l : c.uses) c.with = c.with && clearBetween(c.s != nullptr ? c.s : p, l, rb, ri, p);
                // the shift left standing writes its own register on the way
                c.without = c.with && (c.s == nullptr || !(writes(c.s, rb) || writes(c.s, ri)));
                if (c.with) cands.push_back(c);
            }
        for (const Cand &c : cands) {
            bool all = c.s != nullptr;                      // every reader of the shift such an address
            if (c.s != nullptr)
                for (const ir::Use &u : c.s->uses()) {
                    bool one = false;
                    for (const Cand &o : cands) if (o.p == u.user && o.s == c.s) one = true;
                    all = all && one;
                }
            if (!(c.s == nullptr || all || c.without)) continue;
            folded_.insert(c.p);
            if (all) folded_.insert(c.s);
            for (const ir::Inst *l : c.uses) { Indexed x; x.base = c.base; x.index = c.index; indexed_[l] = x; }
        }
        // **An address that comes round a join beside its own index is not made at all**: `p = phi(&a[i1], &a[i0])`
        // where the same block has `i = phi(i1, i0)` is &a[i], and what reads through p names the base and i - the
        // ways in made the address each (an instruction on the way out of a scan of one block, in front of the load
        // that the scan's last branch could have begun).
        if (std::getenv("CPP11_C6XPHI") == nullptr)
            for (std::size_t b = 0; b < f_.numBlocks(); b++)
                for (const ir::Inst *p = f_.block(b)->first(); p != nullptr && p->op() == ir::Op::Phi; p = p->next()) {
                    if (!p->type().isPtr() || !allocated(p) || p->numOps() == 0 || p->useCount() == 0) continue;
                    const At here(*this, p->parent());
                    Indexed x;
                    std::vector<const ir::Inst *> copies;
                    std::vector<const ir::Value *> index;
                    bool ok = true;
                    for (unsigned k = 0; k < p->numOps() && ok; k++) {
                        const ir::Inst *c = p->op(k)->isInst() ? static_cast<const ir::Inst *>(p->op(k)) : nullptr;
                        const std::map<const ir::Inst *, Indexed>::const_iterator made = c != nullptr ? remat_.find(c) : remat_.end();
                        if (made == remat_.end() || c->useCount() != 1) { ok = false; break; }
                        if (k == 0) x = made->second;
                        else if (made->second.base != x.base || made->second.size != x.size) ok = false;
                        copies.push_back(c);
                        index.push_back(made->second.index);
                    }
                    if (!ok || !inRegister(x.base)) continue;
                    const ir::Inst *iv = nullptr;
                    for (const ir::Inst *q = f_.block(b)->first(); q != nullptr && q->op() == ir::Op::Phi && iv == nullptr; q = q->next()) {
                        if (q == p || q->numOps() != p->numOps() || !allocated(q) || q->type().isPtr()) continue;
                        bool same = true;
                        for (unsigned k = 0; k < q->numOps() && same; k++) {
                            const ir::Value *v = q->op(k);
                            if (v != index[k] && v->isInst() && static_cast<const ir::Inst *>(v)->op() == ir::Op::Copy && !remat_.count(static_cast<const ir::Inst *>(v))) v = static_cast<const ir::Inst *>(v)->op(0);
                            same = v == index[k];
                        }
                        if (same) iv = q;
                    }
                    if (iv == nullptr) continue;
                    const std::string rb = regName(x.base), ri = regName(iv);
                    std::vector<const ir::Inst *> readers;
                    const ir::Inst *last = p;                   // the join's phis are its ways in, not writes after them
                    while (last->next() != nullptr && last->next()->op() == ir::Op::Phi) last = last->next();
                    std::vector<ir::Use> uses;                  // its own, and those of the copy that leaves the join
                    for (const ir::Use &u : p->uses()) {
                        if (u.user->op() == ir::Op::Copy && allocated(u.user)) { copies.push_back(u.user); for (const ir::Use &w : u.user->uses()) uses.push_back(w); }
                        else uses.push_back(u);
                    }
                    for (const ir::Use &u : uses) {
                        const ir::Inst *l = u.user;
                        if (!((l->op() == ir::Op::Load || l->op() == ir::Op::Store) && u.index == 0) || l->imm != 0) { ok = false; break; }
                        if ((l->op() == ir::Op::Load ? l->type().bytes(32) : l->memType.bytes(32)) != x.size) { ok = false; break; }
                        if (!allocated(x.base) && keptAt(x.base, l->parent()) != keptAt(x.base, p->parent())) { ok = false; break; }
                        if (!clearBetween(last, l, rb, ri, nullptr)) { ok = false; break; }
                        readers.push_back(l);
                    }
                    if (!ok || readers.empty()) continue;
                    Indexed y; y.base = x.base; y.index = iv; y.size = x.size;
                    for (const ir::Inst *l : readers) indexed_[l] = y;
                    for (const ir::Inst *c : copies) { remat_.erase(c); folded_.insert(c); }
                }
        // a scaled index every reader of which is an address not made is not made either
        for (const ir::Inst *s : shifts) {
            bool all = true;
            for (const ir::Use &u : s->uses()) all = all && folded_.count(u.user) != 0;
            if (all) folded_.insert(s);
        }
    }
    // What is kept on the B side moves to an A register that calls leave alone, where the addresses not made left
    // one that nothing is written to: an access then names it with no copy across.
    void rekeep() {
        std::set<std::string> written;
        for (const ir::Arg *x : f_.args()) if (allocated(x)) { written.insert(regs_[static_cast<std::size_t>(regOf(x))].name); if (wide(x->type())) written.insert(high(regs_[static_cast<std::size_t>(regOf(x))].name)); }
        for (std::size_t b = 0; b < f_.numBlocks(); b++)
            for (const ir::Inst *i = f_.block(b)->first(); i != nullptr; i = i->next()) {
                if (i->type().isVoid() || !allocated(i) || folded_.count(i)) continue;
                const ir::PhysReg &r = regs_[static_cast<std::size_t>(regOf(i))];
                written.insert(r.name);
                if (wide(i->type())) written.insert(high(r.name));
            }
        for (const std::pair<const std::string, std::string> &k : kept_) { written.insert(k.second); if (k.first[0] == 'd') written.insert(high(k.second)); }
        for (std::pair<const std::string, std::string> &k : kept_) {
            if (k.second[0] != 'B') continue;
            for (std::size_t r = 0; r < regs_.size(); r++) {
                if (!regs_[r].calleeSaved || written.count(regs_[r].name)) continue;
                for (std::pair<const ir::Value *, std::string> &o : keptOrder_) if (o.second == k.second) o.second = regs_[r].name;
                saved.erase(k.second);
                k.second = regs_[r].name;
                saved.insert(k.second);
                written.insert(k.second);
                break;
            }
        }
    }
    // A block that is a few register instructions and the return.
    bool shortWayOut(const ir::Block *b) const {
        const At here(*this, b);
        int count = 0;
        for (const ir::Inst *i = b->first(); i != nullptr; i = i->next()) {
            if (i->op() == ir::Op::Phi) continue;                // its copies are the predecessors'
            for (unsigned k = 0; k < i->numOps(); k++) if (!(inRegister(i->op(k)) || i->op(k)->isConstInt() || i->op(k)->isGlobal())) return false;
            if (i->op() == ir::Op::Ret) return i->next() == nullptr;
            switch (i->op()) {
            case ir::Op::Copy: case ir::Op::Add: case ir::Op::Sub: case ir::Op::And: case ir::Op::Or: case ir::Op::Xor: case ir::Op::Shl: case ir::Op::LShr:
            case ir::Op::AShr: case ir::Op::PtrAdd: case ir::Op::PtrToInt: case ir::Op::IntToPtr:
                break;
            default:
                return false;
            }
            if (!allocated(i) || !wordLike(i->type()) || folded_.count(i) || ++count > 3) return false;
        }
        return false;
    }
    // v, which has no place, made in d.
    void make(const ir::Value *v, const std::string &d) {
        if (v->isSlot()) { frameAddress(slotAt_[v], d); return; }
        if (v->isGlobal()) {
            const std::string s = Tms6747::symName(static_cast<const ir::Global *>(v)->name());
            line("MVKL\t" + s + ", " + d);
            line("MVKH\t" + s + ", " + d);
        } else if (v->isConstFP() && wide(v->type())) {
            constant(static_cast<std::int32_t>(bits64(v) & 0xffffffffu), d);
            constant(static_cast<std::int32_t>(bits64(v) >> 32), high(d));
        } else if (v->isConstFP()) constant(static_cast<std::int32_t>(bits32(v)), d);
        else constant(static_cast<const ir::ConstInt *>(v)->value(), d);
    }

    // ---- doubles: a pair is named by its low register ----
    static std::string high(const std::string &low) { return low.substr(0, 1) + std::to_string(std::atoi(low.c_str() + 1) + 1); }
    static std::string both(const std::string &low) { return high(low) + ":" + low; }
    static std::uint32_t bits32(const ir::Value *v) {
        const float f = static_cast<float>(static_cast<const ir::ConstFP *>(v)->value());
        std::uint32_t b = 0;
        std::memcpy(&b, &f, sizeof b);
        return b;
    }
    static std::uint64_t bits64(const ir::Value *v) {
        const double d = static_cast<const ir::ConstFP *>(v)->value();
        std::uint64_t b = 0;
        std::memcpy(&b, &d, sizeof b);
        return b;
    }
    void intoWide(const ir::Value *v, const std::string &low) {
        if (inRegister(v)) { move(regName(v), low); move(high(regName(v)), high(low)); return; }
        if (v->isConstFP()) { make(v, low); return; }
        if (v->isUndef()) { line("ZERO\t" + low); line("ZERO\t" + high(low)); return; }
        if ((v->isInst() || v->isArg()) && hasPlace(v)) {
            line("LDDW\t" + frameOperand(spillOff(v), 8, low) + ", " + both(low));
            line("NOP\t4");
            return;
        }
        ok_ = false;
    }
    std::string useWide(const ir::Value *v, const std::string &scratch) {
        if (inRegister(v)) return regName(v);
        intoWide(v, scratch);
        return scratch;
    }
    std::string targetWide(const ir::Inst &i) const { return inRegister(&i) ? regName(&i) : "A30"; }
    void finishWide(const ir::Inst &i, const std::string &from) {
        if (inRegister(&i)) { move(from, regName(&i)); move(high(from), high(regName(&i))); return; }
        if (!hasPlace(&i)) return;
        line("STDW\t" + both(from) + ", " + frameOperand(spillOff(&i), 8, "A2"));
    }
    // a pred b of two floats or two doubles into d; true when d holds the opposite. Only ==, < and > are compares:
    // <= and >= are two of them, which keeps a NaN unordered, and != is not ==.
    bool compareFloats(ir::Pred p, const ir::Value *a, const ir::Value *b, const std::string &d) {
        const bool w = wide(a->type());
        const std::string x = w ? both(useWide(a, "A30")) : use(a, "A0"), y = w ? both(useWide(b, "A0")) : use(b, "A2");
        const std::string sfx = w ? "DP\t" : "SP\t", first = w ? "A2" : "A31";
        auto cmp = [&](const char *m, const std::string &to) { line(m + sfx + x + ", " + y + ", " + to); line("NOP\t1"); };
        switch (p) {
        case ir::Pred::FEq: cmp("CMPEQ", d); return false;
        case ir::Pred::FNe: cmp("CMPEQ", d); return true;
        case ir::Pred::FLt: cmp("CMPLT", d); return false;
        case ir::Pred::FGt: cmp("CMPGT", d); return false;
        case ir::Pred::FLe: cmp("CMPLT", first); cmp("CMPEQ", d); op3("OR", first, d, d); return false;
        case ir::Pred::FGe: cmp("CMPGT", first); cmp("CMPEQ", d); op3("OR", first, d, d); return false;
        default: ok_ = false; return false;
        }
    }
    // The floating instructions (C674x: ADDSP/SUBSP/MPYSP 3 cycles' wait, ADDDP/SUBDP 6, MPYDP 9, the conversions 3 or
    // 4, SPDP 1); a division and a float to an unsigned word are the EABI's calls.
    bool floatOp(const ir::Inst &i) {
        const ir::Type t = i.type();
        switch (i.op()) {
        case ir::Op::FAdd: case ir::Op::FSub: case ir::Op::FMul: {
            const std::string m = i.op() == ir::Op::FAdd ? "ADD" : i.op() == ir::Op::FSub ? "SUB" : "MPY";
            if (wide(t)) {
                const std::string x = useWide(i.op(0), "A30"), y = useWide(i.op(1), "A0"), d = targetWide(i);
                line(m + "DP\t" + both(x) + ", " + both(y) + ", " + both(d));
                line(i.op() == ir::Op::FMul ? "NOP\t9" : "NOP\t6");
                finishWide(i, d);
            } else {
                const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2"), d = target(i);
                line(m + "SP\t" + x + ", " + y + ", " + d);
                line("NOP\t3");
                finish(i, d);
            }
            return true;
        }
        case ir::Op::FDiv: helper(i, wide(t) ? "__c6xabi_divd" : "__c6xabi_divf", 2); return true;
        case ir::Op::FPToUI: {                                  // in line, as Tms6747.cpp's cast writes it (1.34)
            const std::string d = target(i);
            if (wide(i.op(0)->type())) {
                const std::string x = both(useWide(i.op(0), "A30"));
                constant(0, "A0");
                constant(0x41E00000, "A1");
                line("CMPLTDP\t" + x + ", A1:A0, A2"); line("NOP\t1");
                line("SUBDP\t" + x + ", A1:A0, A1:A0"); line("NOP\t6");
                line("DPTRUNC\tA1:A0, A0"); line("NOP\t3");
                line("DPTRUNC\t" + x + ", " + d); line("NOP\t3");
            } else {
                const std::string x = use(i.op(0), "A0");
                constant(0x4F000000, "A1");
                line("CMPLTSP\t" + x + ", A1, A2"); line("NOP\t1");
                line("SUBSP\t" + x + ", A1, A1"); line("NOP\t3");
                line("SPTRUNC\t" + x + ", " + d); line("NOP\t3");
                line("SPTRUNC\tA1, A0"); line("NOP\t3");
            }
            line("SET\tA0, 31, 31, A0");
            line("SHR\t" + d + ", 31, A1");
            line("XOR\t-1, A1, A1");
            line("AND\t" + d + ", A1, " + d);
            move("A0", d, "!A2");
            finish(i, d);
            return true;
        }
        case ir::Op::FNeg: {                                    // the sign bit turned
            if (wide(t)) {
                const std::string x = useWide(i.op(0), "A30"), d = targetWide(i);
                constant(INT32_MIN, "A2");
                op3("XOR", high(x), "A2", high(d));
                move(x, d);
                finishWide(i, d);
            } else {
                const std::string x = use(i.op(0), "A0"), d = target(i);
                constant(INT32_MIN, "A2");
                op3("XOR", x, "A2", d);
                finish(i, d);
            }
            return true;
        }
        case ir::Op::FAbs: {                                    // the sign bit cleared
            if (wide(t)) {
                const std::string x = useWide(i.op(0), "A30"), d = targetWide(i);
                line("ABSDP\t" + both(x) + ", " + both(d));
                line("NOP\t1");
                finishWide(i, d);
            } else {
                const std::string d = target(i);
                line("EXTU\t" + use(i.op(0), "A0") + ", 1, 1, " + d);
                finish(i, d);
            }
            return true;
        }
        case ir::Op::SIToFP: case ir::Op::UIToFP: {
            const std::string u = i.op() == ir::Op::UIToFP ? "U\t" : "\t", x = use(i.op(0), "A0");
            if (wide(t)) { const std::string d = targetWide(i); line("INTDP" + u + x + ", " + both(d)); line("NOP\t4"); finishWide(i, d); }
            else { const std::string d = target(i); line("INTSP" + u + x + ", " + d); line("NOP\t3"); finish(i, d); }
            return true;
        }
        case ir::Op::FPToSI: {                                  // toward zero, as C says
            const std::string d = target(i);
            if (wide(i.op(0)->type())) line("DPTRUNC\t" + both(useWide(i.op(0), "A30")) + ", " + d);
            else line("SPTRUNC\t" + use(i.op(0), "A0") + ", " + d);
            line("NOP\t3");
            finish(i, d);
            return true;
        }
        case ir::Op::FPExt: {
            const std::string d = targetWide(i);
            line("SPDP\t" + use(i.op(0), "A0") + ", " + both(d));
            line("NOP\t1");
            finishWide(i, d);
            return true;
        }
        case ir::Op::FPTrunc: {
            const std::string d = target(i);
            line("DPSP\t" + both(useWide(i.op(0), "A30")) + ", " + d);
            line("NOP\t3");
            finish(i, d);
            return true;
        }
        default:
            break;
        }
        if (!wide(t) && !(i.op() == ir::Op::Store && wide(i.memType))) return false;
        // a double moved, chosen, read and written
        switch (i.op()) {
        case ir::Op::Copy:
            if (inRegister(&i)) intoWide(i.op(0), regName(&i));
            else finishWide(i, useWide(i.op(0), "A30"));
            return true;
        case ir::Op::Select: {
            move(use(i.op(0), "A2"), "A2");
            const std::string x = useWide(i.op(1), "A30"), y = useWide(i.op(2), "A0"), d = targetWide(i);
            if (d == y) { move(x, d, "A2"); move(high(x), high(d), "A2"); }
            else { move(x, d); move(high(x), high(d)); move(y, d, "!A2"); move(high(y), high(d), "!A2"); }
            finishWide(i, d);
            return true;
        }
        case ir::Op::Load: {
            const std::string operand = access(i, 8), d = targetWide(i);
            line("LDDW\t" + operand + ", " + both(d));
            line("NOP\t4");
            finishWide(i, d);
            return true;
        }
        case ir::Op::Store: {
            const std::string v = useWide(i.op(1), "A30");
            line("STDW\t" + both(v) + ", " + access(i, 8));
            return true;
        }
        default:
            return false;
        }
    }

    // ---- text ----
    void line(const std::string &s) { text += "\t" + s + "\n"; }
    void emitLabel(const std::string &l) { text += l + ":\n"; }
    std::string blockLabel(const ir::Block *b) const { return prefix_ + "ir" + std::to_string(b->id()); }
    std::string freshLabel(const char *kind) { return prefix_ + kind + std::to_string(labels_++) + "$ir"; }
    void op3(const char *m, const std::string &a, const std::string &b, const std::string &d) { line(std::string(m) + "\t" + a + ", " + b + ", " + d); }
    void move(const std::string &s, const std::string &d, const std::string &pred = std::string()) {
        if (s != d) line((pred.empty() ? "" : "[" + pred + "]\t") + "MV\t" + s + ", " + d);
    }
    void constant(std::int64_t v, const std::string &d) {
        const long k = static_cast<long>(static_cast<std::int32_t>(v));
        if (k >= -32768 && k <= 32767) line("MVK\t" + std::to_string(k) + ", " + d);
        else { line("MVKL\t" + std::to_string(k) + ", " + d); line("MVKH\t" + std::to_string(k) + ", " + d); }
    }
    // A frame word `off` bytes below A15 as an operand; through `scratch` where the short form does not reach.
    static bool reaches(int off, int size) { return size > 0 && off % size == 0 && off / size <= 31 && off > 0; }
    std::string frameOperand(int off, int size, const std::string &scratch) {
        if (reaches(off, size)) return "*-A15(" + std::to_string(off) + ")";
        frameAddress(off, scratch);
        return "*" + scratch;
    }
    void frameAddress(int off, const std::string &d) {
        if (off >= 0 && off <= 31) { op3("SUB", "A15", std::to_string(off), d); return; }
        constant(off, d);                   // through d itself: no scratch an operand may be waiting in
        op3("SUB", "A15", d, d);
    }

    // ---- places ----
    int regOf(const ir::Value *v) const {
        const int id = v->id();
        return id >= 0 && static_cast<std::size_t>(id) < a_.reg.size() ? a_.reg[static_cast<std::size_t>(id)] : -2;
    }
    bool inRegister(const ir::Value *v) const { return ((v->isInst() || v->isArg()) && regOf(v) >= 0) || keptIn(v) != nullptr; }
    std::string regName(const ir::Value *v) const {
        if (const std::string *k = keptIn(v)) return *k;
        return regs_[static_cast<std::size_t>(regOf(v))].name;
    }
    int spillOff(const ir::Value *v) const { return spillBase_ + 8 * (a_.spill[static_cast<std::size_t>(v->id())] + 1); }
    bool hasPlace(const ir::Value *v) const {
        if (!(v->isInst() || v->isArg())) return false;
        const int id = v->id();
        if (id < 0 || static_cast<std::size_t>(id) >= a_.reg.size()) return false;
        return a_.reg[static_cast<std::size_t>(id)] >= 0 || (a_.reg[static_cast<std::size_t>(id)] == -1 && a_.spill[static_cast<std::size_t>(id)] >= 0);
    }
    // The register v is read from: its own, or `scratch` after what brings it there.
    std::string use(const ir::Value *v, const std::string &scratch) {
        if (inRegister(v)) {
            const std::string r = regName(v);
            if (r[0] != 'B') return r;
            move(r, scratch);              // kept on the B side: across, and the scheduler lets the reader take it there where it may
            return scratch;
        }
        into(v, scratch);
        return scratch;
    }
    // v's value into register d, whatever v is.
    void into(const ir::Value *v, const std::string &d) {
        if (inRegister(v)) { move(regName(v), d); return; }
        switch (v->kind()) {
        case ir::Value::Kind::ConstInt: case ir::Value::Kind::Global: case ir::Value::Kind::ConstFP:
            make(v, d);
            return;
        case ir::Value::Kind::Slot:
            frameAddress(slotAt_[v], d);
            return;
        case ir::Value::Kind::Undef:
            line("ZERO\t" + d);
            return;
        case ir::Value::Kind::Inst: case ir::Value::Kind::Arg:
            if (hasPlace(v)) {
                if (const std::string *h = homeOf(v)) { move(*h, d); return; }
                line("LDW\t" + frameOperand(spillOff(v), 4, d) + ", " + d);
                line("NOP\t4");
                return;
            }
            ok_ = false;
            return;
        default:
            ok_ = false;
            return;
        }
    }
    // Where i's result is computed: its register, or the scratch that finish() then stores.
    std::string target(const ir::Inst &i, const std::string &scratch = "A31") const { return inRegister(&i) ? regName(&i) : scratch; }
    void finish(const ir::Inst &i, const std::string &from) {
        if (inRegister(&i)) { move(from, regName(&i)); return; }
        if (!hasPlace(&i)) return;                           // a result nothing reads
        if (const std::string *h = homeOf(&i)) { move(from, *h); return; }
        line("STW\t" + from + ", " + frameOperand(spillOff(&i), 4, from == "A0" ? "A2" : "A0"));
    }
    bool smallConst(const ir::Value *v, std::int64_t lo, std::int64_t hi, std::int64_t &k) const {
        if (!v->isConstInt()) return false;
        k = static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(v)->value());
        return k >= lo && k <= hi;
    }

    // ---- moves that happen at once: each source read before any destination is written ----
    struct Move { const ir::Value *value; std::string from, to; };
    void moveAll(std::vector<Move> moves) {
        // registers first, a destination no pending source at a time; a ring goes round through A31. A pair's two
        // registers are two moves.
        std::vector<Move> regs, rest;
        for (const Move &m : moves) {
            if (m.from.empty()) { rest.push_back(m); continue; }
            regs.push_back(m);
            if (wide(m.value->type())) { Move h = m; h.from = high(m.from); h.to = high(m.to); regs.push_back(h); }
        }
        while (!regs.empty()) {
            bool moved = false;
            for (std::size_t k = 0; k < regs.size() && !moved; k++) {
                bool read = false;
                for (std::size_t j = 0; j < regs.size(); j++) if (j != k && regs[j].from == regs[k].to) read = true;
                if (read) continue;
                move(regs[k].from, regs[k].to);
                regs.erase(regs.begin() + static_cast<long>(k));
                moved = true;
            }
            if (moved) continue;
            move(regs[0].from, "A31");
            const std::string was = regs[0].from;
            for (Move &m : regs) if (m.from == was) m.from = "A31";
        }
        // then what is no register's: a constant, an address, a spilled value - made on the A side, where every form is
        for (const Move &m : rest) {
            const bool two = wide(m.value->type());
            if (m.to[0] == 'A') { if (two) intoWide(m.value, m.to); else into(m.value, m.to); continue; }
            if (two) intoWide(m.value, "A0"); else into(m.value, "A0");
            move("A0", m.to);
            if (two) move("A1", high(m.to));
        }
    }

    // ---- the entry: each argument from the ABI's register to its place ----
    void entry() {
        std::vector<Move> moves;
        for (const ir::Arg *x : f_.args()) {
            if (!x->hasUses()) continue;            // its register may be a live argument's
            const char *abi = kArgRegs[x->index()];
            if (inRegister(x)) { Move m; m.value = x; m.from = abi; m.to = regName(x); moves.push_back(m); }
            else if (hasPlace(x) && wide(x->type())) line("STDW\t" + both(abi) + ", " + frameOperand(spillOff(x), 8, "A0"));
            else if (hasPlace(x) && homeOf(x) != nullptr) move(abi, *homeOf(x));
            else if (hasPlace(x)) line(std::string("STW\t") + abi + ", " + frameOperand(spillOff(x), 4, "A0"));
        }
        moveAll(moves);
    }

    static bool signedOrder(ir::Pred p) { return p == ir::Pred::Slt || p == ir::Pred::Sle || p == ir::Pred::Sgt || p == ir::Pred::Sge; }
    // A byte or a half as the number a compare reads: where its load did not already extend it so, extended into
    // `scratch`; a constant as that number.
    // Whether the register of a byte or a half holds the whole number already, extended the way asked: a callee and a
    // caller extend what they hand over, a truth is 0 or 1, and a move keeps what it moves.
    bool wholeNumber(const ir::Value *v, bool sign, int depth = 0) const {
        if (v->isConstInt()) {
            const std::int64_t k = static_cast<const ir::ConstInt *>(v)->value();
            return depth > 0 && (sign || k >= 0);           // written as the signed number it is
        }
        if (!v->isInst() || depth > 4) return false;
        const ir::Inst *x = static_cast<const ir::Inst *>(v);
        switch (x->op()) {
        case ir::Op::Trunc: {
            if (!x->op(0)->isInst()) return false;
            const ir::Inst *c = static_cast<const ir::Inst *>(x->op(0));
            if (c->op() != ir::Op::Call || c->astCall == nullptr || c->astCall->type() == nullptr || !c->astCall->type()->isInteger()) return false;
            return c->astCall->type()->size(ast_) == x->type().bytes(32) && c->astCall->type()->isSigned(ast_) == sign;
        }
        case ir::Op::ZExt:
            return bit(x->op(0)->type());
        case ir::Op::Copy:
            return wholeNumber(x->op(0), sign, depth + 1);
        case ir::Op::Phi: case ir::Op::Select:
            for (unsigned k = x->op() == ir::Op::Select ? 1 : 0; k < x->numOps(); k++)
                if (x->op(k) != x && !wholeNumber(x->op(k), sign, depth + 1)) return false;
            return x->numOps() > 0;
        default:
            return false;
        }
    }
    std::string asNumber(const ir::Value *v, bool sign, const std::string &scratch) {
        const bool byte = v->type().kind == ir::Ty::I8;
        if (v->isConstInt()) {
            const std::int64_t k = static_cast<const ir::ConstInt *>(v)->value();
            constant(sign ? (byte ? static_cast<std::int8_t>(k) : static_cast<std::int16_t>(k))
                          : (byte ? static_cast<std::int64_t>(static_cast<std::uint8_t>(k)) : static_cast<std::int64_t>(static_cast<std::uint16_t>(k))), scratch);
            return scratch;
        }
        const ir::Inst *ld = v->isInst() ? static_cast<const ir::Inst *>(v) : nullptr;
        const std::map<const ir::Inst *, const char *>::const_iterator as = ld != nullptr ? loadAs_.find(ld) : loadAs_.end();
        if (as != loadAs_.end() && (std::string(as->second).back() == 'U') == !sign) return use(v, scratch);
        if (wholeNumber(v, sign)) return use(v, scratch);
        const std::string s = use(v, scratch);
        line(std::string(sign ? "EXT\t" : "EXTU\t") + s + (byte ? ", 24, 24, " : ", 16, 16, ") + scratch);
        return scratch;
    }

    // ---- compares ----
    // a pred b into d, 0 or 1; true when what d holds is the opposite and the caller is to turn it.
    bool compare(ir::Pred p, const ir::Value *a, const ir::Value *b, const std::string &d) {
        if (floating(a->type())) return compareFloats(p, a, b, d);
        const char *m = "CMPEQ";
        bool neg = false;
        switch (p) {
        case ir::Pred::Eq:  break;
        case ir::Pred::Ne:  neg = true; break;
        case ir::Pred::Slt: m = "CMPLT"; break;
        case ir::Pred::Sgt: m = "CMPGT"; break;
        case ir::Pred::Sle: m = "CMPGT"; neg = true; break;
        case ir::Pred::Sge: m = "CMPLT"; neg = true; break;
        case ir::Pred::Ult: m = "CMPLTU"; break;
        case ir::Pred::Ugt: m = "CMPGTU"; break;
        case ir::Pred::Ule: m = "CMPGTU"; neg = true; break;
        case ir::Pred::Uge: m = "CMPLTU"; neg = true; break;
        default: ok_ = false; return false;
        }
        // a byte or a half is compared as the number it is: signed for a signed order, unsigned for an unsigned one,
        // and for equality as its load already made it
        const bool isNarrow = narrow(a->type()), equality = p == ir::Pred::Eq || p == ir::Pred::Ne;
        const bool sign = equality ? isNarrow && (loadedSigned(a) || loadedSigned(b)) : signedOrder(p);
        std::int64_t k = 0;
        auto small = [&](const ir::Value *v, std::int64_t lo) -> bool {
            if (!v->isConstInt()) return false;
            if (!isNarrow) return smallConst(v, lo, 15, k) && keptIn(v) == nullptr;
            const std::int64_t raw = static_cast<const ir::ConstInt *>(v)->value();
            const bool byte = v->type().kind == ir::Ty::I8;
            k = sign ? (byte ? static_cast<std::int64_t>(static_cast<std::int8_t>(raw)) : static_cast<std::int64_t>(static_cast<std::int16_t>(raw)))
                     : (byte ? static_cast<std::int64_t>(static_cast<std::uint8_t>(raw)) : static_cast<std::int64_t>(static_cast<std::uint16_t>(raw)));
            return k >= lo && k <= 15;
        };
        auto reg = [&](const ir::Value *v, const char *scratch) { return isNarrow ? asNumber(v, sign, scratch) : use(v, scratch); };
        // against a small constant: `k < x` is CMPLT k, x and `x < k` CMPGT k, x
        const std::int64_t lo = equality || signedOrder(p) ? -16 : 0;
        if (small(b, lo)) {
            const std::string ks = std::to_string(k);
            const std::string other = equality ? std::string(m) : std::string(m[3] == 'L' ? "CMPGT" : "CMPLT") + (signedOrder(p) ? "" : "U");
            op3(other.c_str(), ks, reg(a, "A0"), d);
            return neg;
        }
        if (small(a, lo)) { const std::string ks = std::to_string(k); op3(m, ks, reg(b, "A0"), d); return neg; }
        const std::string x = reg(a, "A0"), y = reg(b, "A2");
        op3(m, x, y, d);
        return neg;
    }

    bool loadedSigned(const ir::Value *v) const {
        if (!v->isInst()) return false;
        const std::map<const ir::Inst *, const char *>::const_iterator as = loadAs_.find(static_cast<const ir::Inst *>(v));
        return as != loadAs_.end() && std::string(as->second).back() != 'U';
    }

    // ---- memory ----
    std::string access(const ir::Inst &i, int size) {
        const std::map<const ir::Inst *, Indexed>::const_iterator x = indexed_.find(&i);
        if (x != indexed_.end()) return "*+" + use(x->second.base, "A0") + "[" + regName(x->second.index) + "]";
        return memory(i.op(0), i.imm, size);
    }
    // The operand for [base + disp] of `size` bytes; the address through A0 where no short form reaches.
    std::string memory(const ir::Value *base, std::int64_t disp, int size) {
        if (base->isSlot() && (keptIn(base) == nullptr || reaches(slotAt_[base] - static_cast<int>(disp), size))) return frameOperand(slotAt_[base] - static_cast<int>(disp), size, "A0");
        const std::string b = use(base, "A0");
        if (disp == 0) return "*" + b;
        if (disp % size == 0 && disp / size >= -31 && disp / size <= 31)
            return std::string(disp > 0 ? "*+" : "*-") + b + "(" + std::to_string(disp > 0 ? disp : -disp) + ")";
        // further off: the count of elements in a register, which the access scales
        if (disp % size == 0 && disp / size >= -32767 && disp / size <= 32767) {
            const std::string t = b == "A0" ? "A2" : "A0";
            constant(disp > 0 ? disp / size : -disp / size, t);
            return std::string(disp > 0 ? "*+" : "*-") + b + "[" + t + "]";
        }
        addConst(b, disp, "A0");
        return "*A0";
    }
    void addConst(const std::string &s, std::int64_t k, const std::string &d) {
        if (k == 0) { move(s, d); return; }
        if (k >= -16 && k <= 15) { op3("ADD", std::to_string(k), s, d); return; }
        if (k >= -32768 && k <= 32767 && s == d) { line("ADDK\t" + std::to_string(k) + ", " + d); return; }
        const std::string t = s == "A2" ? "A0" : "A2";
        constant(k, t);
        op3("ADD", s, t, d);
    }

    // ---- calls ----
    void callTo(const std::string &to) {
        // (1.34) a control register: the MVC in line, as the walker writes it (Tms6747::call)
        if (to.compare(0, 16, "__cregister_get_") == 0) { line("MVC\t" + to.substr(16) + ", B4"); line("MV\tB4, A4"); return; }
        if (to.compare(0, 16, "__cregister_set_") == 0) { line("MV\tA4, B4"); line("MVC\tB4, " + to.substr(16)); return; }
        const std::string ret = freshLabel("ret");
        line("MVKL\t" + ret + ", B3");
        line("MVKH\t" + ret + ", B3");
        line("B\t" + to);
        line("NOP\t5");
        emitLabel(ret);
        hasCall = true;
    }
    void helper(const ir::Inst &i, const char *name, unsigned count) {
        std::vector<Move> moves;
        for (unsigned k = 0; k < count; k++) {
            Move m; m.value = i.op(k); m.to = kArgRegs[k];
            if (inRegister(m.value)) m.from = regName(m.value);
            moves.push_back(m);
        }
        moveAll(moves);
        callTo(name);
        if (wide(i.type())) finishWide(i, "A4");
        else if (!i.type().isVoid()) finish(i, "A4");
    }

    bool copyInPlace(const ir::Inst &i) {
        if (!copiedInPlace(i)) return false;
        const long size = static_cast<long>(static_cast<const ir::ConstInt *>(i.op(2))->value());
        std::vector<Move> moves;
        Move from, to;
        from.value = i.op(1); from.to = "B5"; if (inRegister(from.value)) from.from = regName(from.value);
        to.value = i.op(0); to.to = "B4"; if (inRegister(to.value)) to.from = regName(to.value);
        moves.push_back(from);
        moves.push_back(to);
        moveAll(moves);
        if (i.imm >= 8 && size % 8 == 0) {
            auto pair = [](long w, long at) { const long r = 16 + (w - at) / 4; return "B" + std::to_string(r + 1) + ":B" + std::to_string(r); };
            for (long at = 0; at < size; at += 32) {
                const long end = std::min(size, at + 32);
                for (long w = at; w < end; w += 8) line("LDDW\t*+B5(" + std::to_string(w) + "), " + pair(w, at) + "\n\tNOP\t4");
                for (long w = at; w < end; w += 8) line("STDW\t" + pair(w, at) + ", *+B4(" + std::to_string(w) + ")");
            }
            return true;
        }
        for (long at = 0; at < size; at += 32) {
            const long end = std::min(size, at + 32);
            for (long w = at; w < end; w += 4) line("LDW\t*+B5(" + std::to_string(w) + "), B" + std::to_string(16 + (w - at) / 4) + "\n\tNOP\t4");
            for (long w = at; w < end; w += 4) line("STW\tB" + std::to_string(16 + (w - at) / 4) + ", *+B4(" + std::to_string(w) + ")");
        }
        return true;
    }

    // ---- one instruction ----
    void emit(const ir::Inst &i, const ir::Block *next) {
        const At here(*this, i.parent());
        std::int64_t k = 0;
        if (folded_.count(&i)) return;
        if (floatOp(i)) return;
        switch (i.op()) {
        case ir::Op::Phi:
            return;
        case ir::Op::Copy: case ir::Op::PtrToInt: case ir::Op::IntToPtr: {
            const std::map<const ir::Inst *, Indexed>::const_iterator made = remat_.find(&i);
            if (made != remat_.end()) {
                const std::string b = use(made->second.base, "A0"), x = regName(made->second.index), d = regName(&i);
                if (made->second.size == 1) op3("ADD", b, x, d);
                else if (made->second.size == 4) op3("ADDAW", b, x, d);
                else { op3("SHL", x, made->second.size == 2 ? "1" : "3", "A2"); op3("ADD", b, "A2", d); }
                return;
            }
            if (inRegister(&i)) into(i.op(0), regName(&i));
            else finish(i, use(i.op(0), "A31"));
            return;
        }
        case ir::Op::Trunc: {
            if (bit(i.type())) { const std::string d = target(i); op3("AND", "1", use(i.op(0), "A0"), d); finish(i, d); return; }
            if (inRegister(&i)) into(i.op(0), regName(&i));
            else finish(i, use(i.op(0), "A31"));
            return;
        }
        case ir::Op::ZExt: case ir::Op::SExt: {
            const ir::Value *s = i.op(0);
            const std::string d = target(i);
            const ir::Inst *ld = s->isInst() ? static_cast<const ir::Inst *>(s) : nullptr;
            if (bit(s->type())) {
                if (i.op() == ir::Op::ZExt) into(s, d);
                else line("NEG\t" + use(s, "A0") + ", " + d);
            } else if (ld != nullptr && loadAs_.count(ld)) into(s, d);       // the load extended it
            else if (wholeNumber(s, i.op() == ir::Op::SExt)) into(s, d);
            else {
                const char *by = s->type().kind == ir::Ty::I8 ? "24, 24, " : "16, 16, ";
                line(std::string(i.op() == ir::Op::ZExt ? "EXTU\t" : "EXT\t") + use(s, "A0") + ", " + by + d);
            }
            finish(i, d);
            return;
        }
        case ir::Op::Add: case ir::Op::PtrAdd: {
            const std::string d = target(i);
            if (i.op(1)->isConstInt() && !keptIn(i.op(1))) addConst(use(i.op(0), "A0"), static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(i.op(1))->value()), d);
            else if (i.op(0)->isConstInt() && !keptIn(i.op(0))) addConst(use(i.op(1), "A0"), static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(i.op(0))->value()), d);
            else { const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2"); op3("ADD", x, y, d); }
            finish(i, d);
            return;
        }
        case ir::Op::Sub: {
            const std::string d = target(i);
            if (i.op(1)->isConstInt() && static_cast<const ir::ConstInt *>(i.op(1))->value() != INT32_MIN)
                addConst(use(i.op(0), "A0"), -static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(i.op(1))->value())), d);
            else if (smallConst(i.op(0), -16, 15, k)) op3("SUB", std::to_string(k), use(i.op(1), "A0"), d);
            else { const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2"); op3("SUB", x, y, d); }
            finish(i, d);
            return;
        }
        case ir::Op::And: case ir::Op::Or: case ir::Op::Xor: {
            const char *m = i.op() == ir::Op::And ? "AND" : i.op() == ir::Op::Or ? "OR" : "XOR";
            const std::string d = target(i);
            if (smallConst(i.op(1), -16, 15, k)) op3(m, std::to_string(k), use(i.op(0), "A0"), d);
            else if (smallConst(i.op(0), -16, 15, k)) op3(m, std::to_string(k), use(i.op(1), "A0"), d);
            else { const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2"); op3(m, x, y, d); }
            finish(i, d);
            return;
        }
        case ir::Op::Shl: case ir::Op::LShr: case ir::Op::AShr: {
            const char *m = i.op() == ir::Op::Shl ? "SHL" : i.op() == ir::Op::LShr ? "SHRU" : "SHR";
            const std::string d = target(i);
            if (smallConst(i.op(1), 0, 31, k)) op3(m, use(i.op(0), "A0"), std::to_string(k), d);
            else { const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2"); op3(m, x, y, d); }
            finish(i, d);
            return;
        }
        case ir::Op::Mul: {
            const std::string d = target(i);
            const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2");
            // two numbers of sixteen bits: the 16 by 16 multiply, a cycle's wait
            if (sixteen(i.op(0)) && sixteen(i.op(1))) { op3("MPY", x, y, d); line("NOP\t1"); }
            else { op3("MPY32", x, y, d); line("NOP\t3"); }
            finish(i, d);
            return;
        }
        case ir::Op::MulHiS: case ir::Op::MulHiU: {
            const std::string d = target(i);
            const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A2");
            line(std::string(i.op() == ir::Op::MulHiS ? "MPY32SU\t" : "MPY32U\t") + x + ", " + y + ", A1:A0");
            line("NOP\t3");
            move("A1", d);
            finish(i, d);
            return;
        }
        case ir::Op::SDiv: helper(i, "__c6xabi_divi", 2); return;
        case ir::Op::UDiv: helper(i, "__c6xabi_divu", 2); return;
        case ir::Op::SRem: helper(i, "__c6xabi_remi", 2); return;
        case ir::Op::URem: helper(i, "__c6xabi_remu", 2); return;
        case ir::Op::MemCpy: if (!copyInPlace(i)) helper(i, "memcpy", 3); return;
        case ir::Op::MemSet: helper(i, "memset", 3); return;
        case ir::Op::Abs: {
            const std::string d = target(i);
            line("ABS\t" + use(i.op(0), "A0") + ", " + d);
            finish(i, d);
            return;
        }
        case ir::Op::SMin: case ir::Op::SMax: case ir::Op::UMin: case ir::Op::UMax: {
            // the first where it is the lesser (the greater), else the second: a compare and two moves under it
            const bool least = i.op() == ir::Op::SMin || i.op() == ir::Op::UMin, sign = i.op() == ir::Op::SMin || i.op() == ir::Op::SMax;
            const std::string x = use(i.op(0), "A0"), y = use(i.op(1), "A31");
            op3(sign ? (least ? "CMPLT" : "CMPGT") : (least ? "CMPLTU" : "CMPGTU"), x, y, "A2");
            const std::string d = target(i, "A0");
            if (d == y) move(x, d, "A2");
            else { move(x, d); move(y, d, "!A2"); }
            finish(i, d);
            return;
        }
        case ir::Op::ICmp: case ir::Op::FCmp: {
            if (fusable(i)) {
                fused_.insert(&i);
                const std::map<const ir::Block *, Chain>::const_iterator ch = chain_.find(i.parent());
                fusedNeg_[&i] = compare(i.pred(), i.op(0), i.op(1), ch != chain_.end() && ch->second.plain ? "A2" : "A1");
                return;
            }
            const std::string d = target(i);
            if (compare(i.pred(), i.op(0), i.op(1), d)) op3("XOR", "1", d, d);
            finish(i, d);
            return;
        }
        case ir::Op::Select: {
            const std::string c = use(i.op(0), "A2");
            move(c, "A2");
            const std::string t = use(i.op(1), "A0"), e = use(i.op(2), "A31");
            const std::string d = target(i, "A0");
            if (d == e) move(t, d, "A2");
            else { move(t, d); move(e, d, "!A2"); }
            finish(i, d);
            return;
        }
        case ir::Op::Load: {
            const int size = i.type().bytes(32);
            const std::map<const ir::Inst *, const char *>::const_iterator as = loadAs_.find(&i);
            const char *m = as != loadAs_.end() ? as->second : size == 1 ? "LDB" : size == 2 ? "LDH" : "LDW";
            const std::string operand = access(i, size);
            const std::string d = target(i);
            line(std::string(m) + "\t" + operand + ", " + d);
            line("NOP\t4");
            finish(i, d);
            return;
        }
        case ir::Op::Store: {
            const int size = i.memType.bytes(32);
            const std::string v = use(i.op(1), "A31");
            const std::string operand = access(i, size);
            line(std::string(size == 1 ? "STB" : size == 2 ? "STH" : "STW") + "\t" + v + ", " + operand);
            return;
        }
        case ir::Op::Call: {
            range(i.region);
            std::vector<Move> moves;
            const bool indirect = i.isIndirectCall();
            if (indirect) { Move m; m.value = i.op(0); m.to = "B1"; if (inRegister(m.value)) m.from = regName(m.value); moves.push_back(m); }
            unsigned inRegs = i.numOps() - i.firstArg();
            if (i.astCall != nullptr && i.astCall->isVariadic()) {
                const unsigned named = static_cast<unsigned>(i.astCall->namedArgs()), last = named > 0 ? named - 1 : 0;   // va_start's anchor
                if (last < inRegs) inRegs = last;
                if (inRegs > kMaxArgs) inRegs = static_cast<unsigned>(kMaxArgs);
            }
            // the area under the call: the callee's word, then each stack argument at its own alignment, as the walker
            // (and cl6x) lays them
            int end = 4;
            std::vector<int> at;
            for (unsigned a = i.firstArg() + inRegs; a < i.numOps(); a++) {
                const int size = wide(i.op(a)->type()) ? 8 : 4;
                end = (end + size - 1) / size * size;
                at.push_back(end);
                end += size;
            }
            const int area = at.empty() ? 0 : (end + 7) / 8 * 8;
            if (area > 0) {
                if (area <= 31) op3("SUB", "B15", std::to_string(area), "B15");
                else { constant(area, "B0"); op3("SUB", "B15", "B0", "B15"); }
                for (unsigned a = i.firstArg() + inRegs, k = 0; a < i.numOps(); a++, k++) {
                    const bool two = wide(i.op(a)->type());
                    const std::string v = two ? both(useWide(i.op(a), "A30")) : use(i.op(a), "A31");
                    line(std::string(two ? "STDW\t" : "STW\t") + v + ", *+B15(" + std::to_string(at[k]) + ")");
                }
            }
            for (unsigned a = i.firstArg(); a < i.firstArg() + inRegs; a++) {
                Move m; m.value = i.op(a); m.to = kArgRegs[a - i.firstArg()];
                if (inRegister(m.value)) m.from = regName(m.value);
                moves.push_back(m);
            }
            moveAll(moves);
            // (1.34) the library's sqrt: the unit's own root, as the walker calls it (Tms6747.cpp, sqrtRoutine)
            const bool root = !indirect && rootInPlace_ && i.sym == "sqrt" && i.numOps() - i.firstArg() == 1 && area == 0 &&
                              wide(i.type()) && wide(i.op(i.firstArg())->type());
            if (root) usedSqrt = true;
            callTo(indirect ? std::string("B1") : root ? std::string("cxx1$sqrt") : Tms6747::symName(i.sym));
            if (area > 0) {
                if (area <= 31) op3("ADD", "B15", std::to_string(area), "B15");
                else { constant(area, "B0"); op3("ADD", "B15", "B0", "B15"); }
            }
            if (wide(i.type())) finishWide(i, "A4");
            else if (!i.type().isVoid()) finish(i, "A4");
            return;
        }
        case ir::Op::Ret:
            if (i.numOps() == 1 && wide(i.op(0)->type())) intoWide(i.op(0), "A4");
            else if (i.numOps() == 1) into(i.op(0), "A4");
            line("B\t" + returnLabel_);
            line("NOP\t5");
            return;
        case ir::Op::Enter:
            if (to(&i, 0) != next) { line("B\t" + blockLabel(to(&i, 0))); line("NOP\t5"); }
            return;
        case ir::Op::Landing: {
            // the exception in A4, the handler's number in B4 (the trampoline's), and B15 the throwing call's
            const std::string p = frameOperand(slotAt_[i.op(0)], 4, "A0");
            line("STW\tA4, " + p);
            const std::string q = frameOperand(slotAt_[i.op(1)], 4, "A0");
            line("STW\tB4, " + q);
            line("MV\tA15, B15");
            const int below = save_ + frame_ + extraFrame + 8;
            if (below <= 32767) line("ADDK\t-" + std::to_string(below) + ", B15");
            else { constant(below, "B0"); op3("SUB", "B15", "B0", "B15"); }
            return;
        }
        case ir::Op::Br: {
            const ir::Block *t = to(&i, 0);
            if (t == next) return;
            if (onward(t)) {
                for (const ir::Inst *x = t->first(); !x->isTerminator(); x = x->next()) emit(*x, nullptr);
                t = to(t->terminator(), 0);
            }
            line("B\t" + blockLabel(t));
            line("NOP\t5");
            return;
        }
        case ir::Op::CondBr: {
            bool neg = false;
            const ir::Inst *c = i.op(0)->isInst() ? static_cast<const ir::Inst *>(i.op(0)) : nullptr;
            if (c != nullptr && fused_.count(c)) neg = fusedNeg_[c];
            else into(i.op(0), "A1");
            const ir::Block *yes = to(&i, 0), *no = to(&i, 1);
            if (yes == no) { if (yes != next) { line("B\t" + blockLabel(yes)); line("NOP\t5"); } return; }
            const std::map<const ir::Block *, Chain>::const_iterator ch = chain_.find(i.parent());
            if (ch != chain_.end()) {
                // A1 is this test going there (or, `turned`, not going): each test after it joins it
                const Chain &c = ch->second;
                const bool turned = neg != (c.side != 0);
                for (std::size_t k = 0; k < c.tests.size(); k++) {
                    const std::pair<const ir::Block *, unsigned> &x = c.tests[k];
                    const ir::Inst *tx = x.first->terminator(), *cx = fusedTest(tx);
                    const char *sum = c.plain ? "A2" : "A1", *one = c.plain ? "A0" : "A2";
                    for (const ir::Inst *y = x.first->first(); y != tx; y = y->next()) {
                        if (y != cx) { emit(*y, nullptr); continue; }
                        const At here(*this, x.first);
                        const bool n = compare(y->pred(), y->op(0), y->op(1), one) != (x.second != 0);
                        if (n != turned) op3("XOR", "1", one, one);
                        op3(turned ? "AND" : "OR", sum, one, k + 1 == c.tests.size() ? "A1" : sum);
                    }
                }
                if (arms_.count(i.parent())) { arms(arms_[i.parent()], turned ? "!A1" : "A1", next); return; }
                if (c.target == next) { line(std::string(turned ? "[A1]" : "[!A1]") + "\tB\t" + blockLabel(c.other)); line("NOP\t5"); return; }
                line(std::string(turned ? "[!A1]" : "[A1]") + "\tB\t" + blockLabel(c.target));
                line("NOP\t5");
                if (c.other != next) { line("B\t" + blockLabel(c.other)); line("NOP\t5"); }
                return;
            }
            if (arms_.count(i.parent())) { arms(arms_[i.parent()], neg ? "!A1" : "A1", next); return; }
            const std::map<const ir::Block *, int>::const_iterator way = tail_.find(i.parent());
            if (way != tail_.end()) {
                // that side's few instructions and its return, each under the condition
                under((way->second == 0) != neg ? "A1" : "!A1", to(&i, static_cast<unsigned>(way->second)), true);
                const ir::Block *other = way->second == 0 ? no : yes;
                if (other != next) { line("B\t" + blockLabel(other)); line("NOP\t5"); }
                return;
            }
            const std::map<const ir::Block *, int>::const_iterator turn = latch_.find(i.parent());
            if (turn != latch_.end()) {
                const ir::Block *l = i.target(static_cast<unsigned>(turn->second));
                const std::string q = (turn->second == 0) != neg ? "A1" : "!A1";
                under(q, l, false);
                line("[" + q + "]\tB\t" + blockLabel(to(l->terminator(), 0)));
                line("NOP\t5");
                const ir::Block *other = turn->second == 0 ? no : yes;
                if (other != next) { line("B\t" + blockLabel(other)); line("NOP\t5"); }
                return;
            }
            if (yes == next) { line(std::string(neg ? "[A1]" : "[!A1]") + "\tB\t" + blockLabel(no)); line("NOP\t5"); return; }
            line(std::string(neg ? "[!A1]" : "[A1]") + "\tB\t" + blockLabel(yes));
            line("NOP\t5");
            if (no != next) { line("B\t" + blockLabel(no)); line("NOP\t5"); }
            return;
        }
        case ir::Op::Switch: {
            // the cases that go to one place are one branch: each compare joins the ones before it
            const std::string x = use(i.op(0), "A0");
            std::vector<const ir::Block *> places;
            for (unsigned k = 1; k < i.numTargets(); k++) if (std::find(places.begin(), places.end(), to(&i, k)) == places.end()) places.push_back(to(&i, k));
            for (const ir::Block *place : places) {
                bool first = true;
                for (unsigned k = 1; k < i.numTargets(); k++) {
                    if (to(&i, k) != place) continue;
                    const std::int64_t v = static_cast<std::int32_t>(i.caseValues[k - 1]);
                    const char *d = first ? "A1" : "A2";
                    if (v >= -16 && v <= 15) op3("CMPEQ", std::to_string(v), x, d);
                    else { constant(v, "A31"); op3("CMPEQ", x, "A31", d); }
                    if (!first) op3("OR", "A1", "A2", "A1");
                    first = false;
                }
                line("[A1]\tB\t" + blockLabel(place));
                line("NOP\t5");
            }
            if (to(&i, 0) != next) { line("B\t" + blockLabel(to(&i, 0))); line("NOP\t5"); }
            return;
        }
        case ir::Op::Unreachable:
            return;
        default:
            ok_ = false;
            return;
        }
    }
    // Whether v is a number a signed sixteen bits hold: what MPY reads of a register.
    static bool sixteen(const ir::Value *v) {
        if (v->isConstInt()) {
            const std::int64_t k = static_cast<std::int32_t>(static_cast<const ir::ConstInt *>(v)->value());
            return k >= -32768 && k <= 32767;
        }
        if (!v->isInst()) return false;
        const ir::Inst *x = static_cast<const ir::Inst *>(v);
        if (x->op() == ir::Op::SExt) return narrow(x->op(0)->type());
        if (x->op() == ir::Op::ZExt) return x->op(0)->type().kind == ir::Ty::I8 || bit(x->op(0)->type());
        return false;
    }
    // A compare read by its block's branch alone is written into A1 - which nothing between them may touch: no call,
    // and no double (A1:A0 is a scratch pair).
    bool fusable(const ir::Inst &i) const {
        if (i.useCount() != 1) return false;
        const ir::Inst *u = i.uses()[0].user;
        if (u->op() != ir::Op::CondBr || u->parent() != i.parent()) return false;
        for (const ir::Inst *k = i.next(); k != u; k = k->next()) {
            if (k == nullptr) return false;
            if (callLike(*k) || k->op() == ir::Op::Call || k->op() == ir::Op::MulHiS || k->op() == ir::Op::MulHiU || wide(k->type())) return false;
            for (unsigned o = 0; o < k->numOps(); o++) if (wide(k->op(o)->type())) return false;
        }
        return true;
    }
    // Nothing in b but its test writes text (after the test, in the first block of a chain): A2 and A0 are then free
    // to gather the chain's compares.
    bool bare(const ir::Block *b, bool whole) const {
        const At here(*this, b);
        const ir::Inst *t = b->terminator(), *c = fusedTest(t);
        for (const ir::Inst *k = whole ? b->first() : c->next(); k != t; k = k->next()) if (k != c && !silent(*k)) return false;
        return true;
    }
};

void Tms6747::setIr(const ir::LoweredUnit *unit) { unit_ = unit; }

// fn written whole from the unit's IR, where the unit holds it and this file takes it; false, and nothing written,
// where it is the walker's.
bool Tms6747::emitLowered(const Function &fn) {
    if (unit_ == nullptr || optimize_ <= 0 || lineSource() != nullptr || std::getenv("CPP11_C6XLOWER") != nullptr) return false;
    const ir::LoweredFunction *lf = unit_->find(fn.symbol());
    if (lf == nullptr || lf->function == nullptr || unit_->target == nullptr || std::string(unit_->target->name()) != "tms6747") return false;
    for (const ir::PhysReg &r : unit_->target->registers()) if (r.name.empty() || r.name[0] != 'A') return false;   // not this file's description

    resetLabels();
    clearCallSites();
    functionName_ = fn.symbol();
    labelPrefix_ = "L." + fn.symbol() + ".";
    returnLabel_ = "L.return." + fn.symbol();
    const int kSave = 40;      // under A15 whatever is saved: the body is written before the registers are known
    C6747Lower lower(*lf, *unit_->target, labelPrefix_, returnLabel_, (fn.frameSize() + 7) / 8 * 8, kSave,
                     bodies_.count("sqrt") == 0, target_);
    if (!lower.run()) return false;
    if (lower.usedSqrt) usesSqrt_ = true;

    hasCall_ = lower.hasCall;
    for (const C6747Lower::Row &row : lower.rows) {
        const ir::Function::Region &r = lf->function->regions[static_cast<std::size_t>(row.region - 1)];
        CallSite c;
        c.begin = row.begin;
        c.end = row.end;
        c.pad = row.pad;
        c.types = r.types;
        c.indices = r.indices;
        c.cleanup = r.cleanup;
        c.terminate = r.terminate;
        c.exact = true;
        addCallSite(c);
    }
    usesSavedArgRegs_ = usesSavedPairRegs_ = false;
    spillUsed_.clear();
    promoted_.assign(lower.saved.begin(), lower.saved.end());
    // (not where a landing pad may return: B3 is read back from the frame there)
    const bool kept = hasCall_ && lf->function->regions.empty();
    if (kept) promoted_.push_back("B13");       // the return address kept where the epilogue's branch finds it at once
    beginFunction(fn);

    const std::string &body = lower.text;
    const std::vector<std::string> saved = savedRegs();
    const int frame = (fn.frameSize() + 7) / 8 * 8 + lower.extraFrame;
    // A leaf that saves nothing and names no A15 has nothing to keep in a frame.
    const bool needFrame = hasCall_ || saved.size() > 1 || body.find("A15") != std::string::npos || body.find("B3") != std::string::npos;
    std::ostringstream pro, epi;
    if (needFrame) {
        pro << "\tSTW\tA15, *B15\n\tMV\tB15, A15\n";
        pro.swap(out_);
        spAdjust(-(kSave + frame + (hasCall_ ? 8 : 0)));
        pro.swap(out_);
        for (std::size_t k = 1; k < saved.size(); k++) pro << "\tSTW\t" << saved[k] << ", *-A15(" << 4 * k << ")\n";
        if (kept) pro << "\tMV\tB3, B13\n";
    }
    epi << returnLabel_ << ":\n";
    if (needFrame) {
        if (kept) epi << "\tMV\tB13, B3\n";
        for (std::size_t k = 1; k < saved.size(); k++)
            if (saved[k] != "B3" || !kept) epi << "\tLDW\t*-A15(" << 4 * k << "), " << saved[k] << "\n";
        epi << "\tMV\tA15, B15\n\tLDW\t*A15, A15\n\tNOP\t4\n";
    }
    epi << "\tB\tB3\n\tNOP\t5\n";
    out_ << c6xFillSlots(c6xSchedule(pro.str() + body + epi.str(), optimize_, nullptr, resultWords(fn)));
    endFunction(fn, needFrame);
    return true;
}
