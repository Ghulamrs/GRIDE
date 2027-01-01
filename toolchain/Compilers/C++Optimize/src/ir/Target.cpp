#include "Target.h"

namespace ir {

// ---- the calling convention --------------------------------------------------------------------------------------
int TargetInfo::regNamed(const std::string &name) const {
    const std::vector<PhysReg> &r = registers();
    for (std::size_t k = 0; k < r.size(); k++)
        if (r[k].name == name) return static_cast<int>(k);
    return -1;
}

void TargetInfo::setCallingConvention(const std::vector<std::string> &ints, const std::vector<std::string> &floats,
                                      bool positional, const std::string &intResult, const std::string &floatResult) {
    argInts_.clear();
    argFloats_.clear();
    for (const std::string &n : ints) argInts_.push_back(regNamed(n));
    for (const std::string &n : floats) argFloats_.push_back(regNamed(n));
    positional_ = positional;
    intResult_ = regNamed(intResult);
    floatResult_ = regNamed(floatResult);
}

template <class TypeAt>
int TargetInfo::argumentIn(unsigned k, unsigned count, TypeAt typeAt) const {
    if (k >= count) return -1;
    auto isFloat = [&](unsigned j) { const Type t = typeAt(j); return t.isFloat() && !argFloats_.empty(); };
    if (positional_) {
        const std::vector<int> &list = isFloat(k) ? argFloats_ : argInts_;
        return k < list.size() ? list[k] : -1;
    }
    unsigned before = 0;
    for (unsigned j = 0; j < k; j++)
        if (isFloat(j) == isFloat(k)) before++;
    const std::vector<int> &list = isFloat(k) ? argFloats_ : argInts_;
    return before < list.size() ? list[before] : -1;
}

int TargetInfo::argumentRegister(const Function &f, unsigned k) const {
    if (f.isVariadic) return -1;
    return argumentIn(k, static_cast<unsigned>(f.args().size()), [&](unsigned j) { return f.args()[j]->type(); });
}

int TargetInfo::callArgumentRegister(const Inst &call, unsigned k) const {
    const unsigned first = call.firstArg();
    return argumentIn(k, call.numOps() - first, [&](unsigned j) { return call.op(first + j)->type(); });
}

int TargetInfo::returnRegister(Type t) const {
    if (t.isVoid() || t.isVector()) return -1;
    return t.isFloat() && floatResult_ >= 0 ? floatResult_ : intResult_;
}

void TargetInfo::clobbers(const Inst &i, std::vector<int> &regs) const {
    if (i.op() != Op::Call) return;
    const std::vector<PhysReg> &r = registers();
    for (std::size_t k = 0; k < r.size(); k++)
        if (!r[k].calleeSaved && r[k].allocatable) regs.push_back(static_cast<int>(k));
}

int TargetInfo::cost(const Inst &i) const {
    switch (i.op()) {
    case Op::Mul:                                    return 3;
    case Op::SDiv: case Op::UDiv: case Op::SRem: case Op::URem: return 20;
    case Op::FAdd: case Op::FSub: case Op::FMul:     return 4;
    case Op::FDiv: case Op::Sqrt:                    return 20;
    case Op::Load:                                   return 3;
    case Op::Call:                                   return 10;
    case Op::MemCpy: case Op::MemSet:                return 10;
    case Op::Phi: case Op::Copy:                     return 0;
    default:                                         return 1;
    }
}

bool TargetInfo::hasInstruction(Op op, Type t) const {
    switch (op) {
    case Op::Abs: case Op::SMin: case Op::SMax: case Op::UMin: case Op::UMax:
        return t.isInt() && !t.isVector();
    case Op::FAbs:
        return t.isFloat() && !t.isVector();
    default:
        return false;
    }
}

Op TargetInfo::callAsInstruction(const std::string &name, Type t) const {
    if ((name == "sqrt" || name == "sqrtf") && t.isFloat() && hasInstruction(Op::Sqrt, t)) return Op::Sqrt;
    if ((name == "fabs" || name == "fabsf") && t.isFloat() && hasInstruction(Op::FAbs, t)) return Op::FAbs;
    if ((name == "abs" || name == "labs") && t.isInt() && hasInstruction(Op::Abs, t)) return Op::Abs;
    return Op::Count_;
}

namespace {

// x86-64: the sixteen general registers and the sixteen XMM registers. Which are saved by the callee is the ABI's.
class X86Info final : public TargetInfo {
public:
    X86Info(const DataLayout &dl, bool windows) : TargetInfo(dl), windows_(windows) {
        static const char *const kInt[] = { "rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
                                            "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15" };
        for (const char *n : kInt) {
            PhysReg r;
            r.name = n;
            r.cls = RegClass::Int;
            const std::string s = n;
            r.calleeSaved = s == "rbx" || s == "rbp" || s == "rsp" || s == "r12" || s == "r13" || s == "r14" || s == "r15" ||
                            (windows && (s == "rsi" || s == "rdi"));
            r.allocatable = s != "rsp" && s != "rbp";
            regs_.push_back(r);
        }
        for (int k = 0; k < 16; k++) {
            PhysReg r;
            r.name = "xmm" + std::to_string(k);
            r.cls = RegClass::Float;
            r.calleeSaved = windows && k >= 6;
            regs_.push_back(r);
        }
        if (windows)
            setCallingConvention({ "rcx", "rdx", "r8", "r9" }, { "xmm0", "xmm1", "xmm2", "xmm3" }, true, "rax", "xmm0");
        else
            setCallingConvention({ "rdi", "rsi", "rdx", "rcx", "r8", "r9" },
                                 { "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7" }, false, "rax", "xmm0");
    }
    const char *name() const override { return windows_ ? "x86_64-windows" : "x86_64-linux"; }
    void clobbers(const Inst &i, std::vector<int> &regs) const override {
        TargetInfo::clobbers(i, regs);
        switch (i.op()) {
        case Op::SDiv: case Op::UDiv: case Op::SRem: case Op::URem:
            regs.push_back(0);      // rax
            regs.push_back(2);      // rdx
            break;
        case Op::Shl: case Op::LShr: case Op::AShr:
            if (!i.op(1)->isConstInt()) regs.push_back(1);     // the count in cl
            break;
        default:
            break;
        }
    }
    bool hasInstruction(Op op, Type t) const override {
        if (op == Op::Sqrt) return t.isFloat() && !t.isVector();
        return TargetInfo::hasInstruction(op, t);
    }
    bool hasScaledIndex() const override { return true; }
    int switchChainLimit() const override { return 8; }
    int vectorBits() const override { return 128; }
    bool vectorizeAt(int level) const override { return level >= 1; }

private:
    bool windows_;
};

// The C6747: A0-A15 and B0-B15, every scalar in them; an i64 or an f64 in an even/odd pair. EABI: A10-A15 and
// B10-B13 saved by the callee; B14 the data page, B15 the stack, B3 the return address are not handed out.
class C6xInfo final : public TargetInfo {
public:
    explicit C6xInfo(const DataLayout &dl) : TargetInfo(dl) {
        for (int side = 0; side < 2; side++)
            for (int k = 0; k < 16; k++) {
                PhysReg r;
                r.name = std::string(1, side == 0 ? 'A' : 'B') + std::to_string(k);
                r.cls = RegClass::Int;
                r.side = side;
                r.calleeSaved = k >= 10 && !(side == 1 && k >= 14);
                r.allocatable = !(side == 1 && (k == 3 || k == 14 || k == 15));
                r.pairHigh = k % 2 == 0 ? static_cast<int>(regs_.size()) + 1 : -1;
                regs_.push_back(r);
            }
        // EABI: arguments in A4, B4, A6, B6, ... whatever their type (a pair's low half there), the result in A4
        setCallingConvention({ "A4", "B4", "A6", "B6", "A8", "B8", "A10", "B10", "A12", "B12" }, {}, false, "A4", "A4");
    }
    const char *name() const override { return "tms6747"; }
    RegClass regClass(Type t) const override { (void)t; return RegClass::Int; }
    bool needsPair(Type t) const override { return t.kind == Ty::I64 || t.kind == Ty::F64; }
    int cost(const Inst &i) const override {
        switch (i.op()) {
        case Op::Load:                return 5;
        case Op::Mul:                 return 2;
        case Op::FAdd: case Op::FSub: return i.type().kind == Ty::F64 ? 7 : 4;
        case Op::FMul:                return i.type().kind == Ty::F64 ? 10 : 4;
        default:                      return TargetInfo::cost(i);
        }
    }
    bool hasInstruction(Op op, Type t) const override {
        if (op == Op::Abs) return t == i32();
        return TargetInfo::hasInstruction(op, t);
    }
    bool hasPostIncrement() const override { return true; }
    std::int64_t maxDisplacement(Type t) const override { return 31LL * t.bytes(32); }
    int vectorBits() const override { return 64; }
    bool unrollForPipeliner() const override { return true; }
    int unrollFactor() const override { return 2; }
};

} // namespace

std::unique_ptr<TargetInfo> defaultTargetInfo(const std::string &backend, const DataLayout &dl) {
    if (backend == "x86_64-windows") return std::unique_ptr<TargetInfo>(new X86Info(dl, true));
    if (backend == "x86_64-linux") return std::unique_ptr<TargetInfo>(new X86Info(dl, false));
    if (backend == "tms6747") return std::unique_ptr<TargetInfo>(new C6xInfo(dl));
    return std::unique_ptr<TargetInfo>(new TargetInfo(dl));
}

} // namespace ir
