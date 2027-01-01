#include "Interp.h"

#include "../Ast.h"
#include "../Type.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

namespace ir {

namespace {

struct Val {
    std::int64_t i = 0;     // integers sign-extended from their width; pointers as the host's addresses
    double d = 0;           // floating values (an f32's as the double it rounds to)
};

struct Stop { std::string why; };
struct Exit { int code; };

typedef std::uint64_t U64;

class Machine {
public:
    Machine(Module &m, const ::Program &p, const ::Target &t) : m_(m), p_(p), t_(t) {}
    int run();
    std::string out;

private:
    Module &m_;
    const ::Program &p_;
    const ::Target &t_;
    std::map<std::string, std::unique_ptr<std::vector<U64> > > data_;     // globals and strings
    std::map<std::string, std::unique_ptr<U64> > tokens_;                // functions: an address each
    std::unordered_map<U64, std::string> named_;                          // a function's address to its name
    std::vector<std::unique_ptr<std::vector<U64> > > argv_;
    unsigned long rand_ = 1;
    std::uint64_t steps_ = 0;
    int depth_ = 0;

    U64 symbol(const std::string &name, bool function);
    void loadData();
    Val call(const Function &f, const std::vector<Val> &args);
    Val callAddress(U64 address, const Inst &site, const std::vector<Val> &args);
    Val external(const std::string &name, const Inst &site, const std::vector<Val> &args);
    std::string format(const char *f, std::size_t k, const std::vector<Val> &a);
    void emit(U64 stream, const std::string &s);
};

int bitsOf(Type t) { return t.bits(64); }

U64 uval(std::int64_t v, int bits) {
    if (bits >= 64) return static_cast<U64>(v);
    return static_cast<U64>(v) & ((U64(1) << bits) - 1);
}

U64 Machine::symbol(const std::string &name, bool function) {
    std::map<std::string, std::unique_ptr<std::vector<U64> > >::iterator d = data_.find(name);
    if (d != data_.end()) return reinterpret_cast<U64>(d->second->data());
    std::map<std::string, std::unique_ptr<U64> >::iterator t = tokens_.find(name);
    if (t != tokens_.end()) return reinterpret_cast<U64>(t->second.get());
    if (!function && m_.find(name) == nullptr) {
        // an object this unit does not define
        bool known = false;
        for (const ::Function &f : p_.functions) if (f.name() == name) known = true;
        if (!known) throw Stop{ "the unit does not define '" + name + "'" };
    }
    std::unique_ptr<U64> tok(new U64(0));
    const U64 a = reinterpret_cast<U64>(tok.get());
    named_[a] = name;
    tokens_[name] = std::move(tok);
    return a;
}

void Machine::loadData() {
    for (const ::Global &g : p_.globals) {
        const int size = g.type != nullptr && g.type->isComplete() ? g.type->size(t_) : 8;
        data_[g.name].reset(new std::vector<U64>((size + 15) / 8 + 1, 0));
    }
    for (const ::StringLit &s : p_.strings) {
        std::vector<U64> *v = new std::vector<U64>(s.bytes.size() / 8 + 2, 0);
        std::memcpy(v->data(), s.bytes.data(), s.bytes.size());
        data_[s.label].reset(v);
    }
    for (const ::Global &g : p_.globals) {
        unsigned char *base = reinterpret_cast<unsigned char *>(data_[g.name]->data());
        for (const ::GlobalPiece &piece : g.init) {
            if (!piece.symbol.empty()) {
                bool fn = false;
                for (const ::Function &f : p_.functions) if (f.name() == piece.symbol) fn = true;
                const U64 a = symbol(piece.symbol, fn || data_.count(piece.symbol) == 0) + static_cast<U64>(piece.value);
                std::memcpy(base + piece.offset, &a, 8);
                continue;
            }
            if (piece.size == 4 && g.type != nullptr) {
                // a float's bits are in value as the parser keeps them
            }
            std::memcpy(base + piece.offset, &piece.value, static_cast<std::size_t>(piece.size));
        }
    }
}

Val loadAt(U64 a, Type t) {
    Val v;
    const void *p = reinterpret_cast<const void *>(a);
    switch (t.kind) {
    case Ty::I1: case Ty::I8: { std::int8_t x; std::memcpy(&x, p, 1); v.i = x; break; }
    case Ty::I16: { std::int16_t x; std::memcpy(&x, p, 2); v.i = x; break; }
    case Ty::I32: { std::int32_t x; std::memcpy(&x, p, 4); v.i = x; break; }
    case Ty::I64: case Ty::Ptr: { std::int64_t x; std::memcpy(&x, p, 8); v.i = x; break; }
    case Ty::F32: { float x; std::memcpy(&x, p, 4); v.d = x; break; }
    case Ty::F64: { double x; std::memcpy(&x, p, 8); v.d = x; break; }
    default: throw Stop{ "a load of " + typeName(t) };
    }
    if (t.kind == Ty::I1) v.i &= 1;
    return v;
}

void storeAt(U64 a, Type t, const Val &v) {
    void *p = reinterpret_cast<void *>(a);
    switch (t.kind) {
    case Ty::I1: case Ty::I8: { std::int8_t x = static_cast<std::int8_t>(v.i); std::memcpy(p, &x, 1); break; }
    case Ty::I16: { std::int16_t x = static_cast<std::int16_t>(v.i); std::memcpy(p, &x, 2); break; }
    case Ty::I32: { std::int32_t x = static_cast<std::int32_t>(v.i); std::memcpy(p, &x, 4); break; }
    case Ty::I64: case Ty::Ptr: std::memcpy(p, &v.i, 8); break;
    case Ty::F32: { float x = static_cast<float>(v.d); std::memcpy(p, &x, 4); break; }
    case Ty::F64: std::memcpy(p, &v.d, 8); break;
    default: throw Stop{ "a store of " + typeName(t) };
    }
}

Val Machine::call(const Function &f, const std::vector<Val> &args) {
    if (++depth_ > 100000) throw Stop{ "calls nested too deep" };
    std::vector<Val> r(static_cast<std::size_t>(f.maxId()) + 1);
    std::vector<std::unique_ptr<std::vector<U64> > > frame;
    for (std::size_t k = 0; k < f.args().size() && k < args.size(); k++) r[f.args()[k]->id()] = args[k];
    for (Slot *s : f.slots()) {
        frame.emplace_back(new std::vector<U64>((s->size() + 15) / 8 + 1, 0xCCCCCCCCCCCCCCCCull));
        r[s->id()].i = static_cast<std::int64_t>(reinterpret_cast<U64>(frame.back()->data()));
    }
    std::unordered_map<const Value *, U64> globals;
    auto get = [&](const Value *v) -> Val {
        switch (v->kind()) {
        case Value::Kind::Inst: case Value::Kind::Arg: case Value::Kind::Slot: return r[v->id()];
        case Value::Kind::ConstInt: { Val x; x.i = static_cast<const ConstInt *>(v)->value(); return x; }
        case Value::Kind::ConstFP: { Val x; x.d = static_cast<const ConstFP *>(v)->value(); return x; }
        case Value::Kind::Undef: return Val();
        case Value::Kind::Global: {
            std::unordered_map<const Value *, U64>::iterator it = globals.find(v);
            if (it != globals.end()) { Val x; x.i = static_cast<std::int64_t>(it->second); return x; }
            const Global *g = static_cast<const Global *>(v);
            const U64 a = symbol(g->name(), g->isFunction());
            globals[v] = a;
            Val x; x.i = static_cast<std::int64_t>(a);
            return x;
        }
        }
        return Val();
    };
    Block *b = f.entry();
    Block *from = nullptr;
    std::vector<Val> phiVals;
    for (;;) {
        if (from != nullptr) {
            const int k = b->predIndex(from);
            phiVals.clear();
            for (Inst *p = b->first(); p != nullptr && p->isPhi(); p = p->next()) phiVals.push_back(get(p->op(static_cast<unsigned>(k))));
            std::size_t n = 0;
            for (Inst *p = b->first(); p != nullptr && p->isPhi(); p = p->next()) r[p->id()] = phiVals[n++];
        }
        for (Inst *i = b->firstNonPhi(); i != nullptr; i = i->next()) {
            if (++steps_ > 2000000000ull) throw Stop{ "too many steps" };
            const Type t = i->type();
            const int bits = bitsOf(t);
            Val &o = r[i->id()];
            const Op op = i->op();
            if ((op >= Op::Add && op <= Op::Xor) || (op >= Op::SMin && op <= Op::MulHiU)) {
                const std::int64_t a = get(i->op(0)).i, c = get(i->op(1)).i;
                const U64 ua = uval(a, bits), uc = uval(c, bits);
                const int sh = static_cast<int>(uc & (bits > 32 ? 63u : 31u));    // the count as x86 masks it
                std::int64_t x = 0;
                switch (op) {
                case Op::Add: x = static_cast<std::int64_t>(ua + uc); break;
                case Op::Sub: x = static_cast<std::int64_t>(ua - uc); break;
                case Op::Mul: x = static_cast<std::int64_t>(ua * uc); break;
                case Op::SDiv: if (c == 0) throw Stop{ "division by zero" }; x = (a == INT64_MIN && c == -1) ? a : a / c; break;
                case Op::SRem: if (c == 0) throw Stop{ "division by zero" }; x = (c == -1) ? 0 : a % c; break;
                case Op::UDiv: if (uc == 0) throw Stop{ "division by zero" }; x = static_cast<std::int64_t>(ua / uc); break;
                case Op::URem: if (uc == 0) throw Stop{ "division by zero" }; x = static_cast<std::int64_t>(ua % uc); break;
                case Op::Shl: x = static_cast<std::int64_t>(ua << sh); break;
                case Op::LShr: x = static_cast<std::int64_t>(ua >> sh); break;
                case Op::AShr: x = a >> sh; break;
                case Op::And: x = a & c; break;
                case Op::Or: x = a | c; break;
                case Op::Xor: x = a ^ c; break;
                case Op::SMin: x = a < c ? a : c; break;
                case Op::SMax: x = a > c ? a : c; break;
                case Op::UMin: x = ua < uc ? a : c; break;
                case Op::UMax: x = ua > uc ? a : c; break;
                case Op::MulHiS: x = (a * static_cast<std::int64_t>(uc)) >> 32; break;
                case Op::MulHiU: x = static_cast<std::int64_t>((ua * uc) >> 32); break;
                default: break;
                }
                o.i = normalize(x, bits);
                continue;
            }
            switch (op) {
            case Op::FAdd: case Op::FSub: case Op::FMul: case Op::FDiv: {
                const double a = get(i->op(0)).d, c = get(i->op(1)).d;
                double x = op == Op::FAdd ? a + c : op == Op::FSub ? a - c : op == Op::FMul ? a * c : a / c;
                if (t.kind == Ty::F32) {
                    const float fa = static_cast<float>(a), fc = static_cast<float>(c);
                    x = op == Op::FAdd ? fa + fc : op == Op::FSub ? fa - fc : op == Op::FMul ? fa * fc : fa / fc;
                    x = static_cast<float>(x);
                }
                o.d = x;
                break;
            }
            case Op::FNeg: o.d = -get(i->op(0)).d; break;
            case Op::FAbs: o.d = std::fabs(get(i->op(0)).d); break;
            case Op::Sqrt: o.d = t.kind == Ty::F32 ? std::sqrt(static_cast<float>(get(i->op(0)).d)) : std::sqrt(get(i->op(0)).d); break;
            case Op::Abs: { const std::int64_t a = get(i->op(0)).i; o.i = normalize(a < 0 ? static_cast<std::int64_t>(0 - static_cast<U64>(a)) : a, bits); break; }
            case Op::ICmp: {
                const Type ot = i->op(0)->type();
                const int ob = bitsOf(ot);
                const std::int64_t a = get(i->op(0)).i, c = get(i->op(1)).i;
                const U64 ua = uval(a, ob), uc = uval(c, ob);
                bool x = false;
                switch (i->pred()) {
                case Pred::Eq: x = ua == uc; break;
                case Pred::Ne: x = ua != uc; break;
                case Pred::Slt: x = a < c; break;
                case Pred::Sle: x = a <= c; break;
                case Pred::Sgt: x = a > c; break;
                case Pred::Sge: x = a >= c; break;
                case Pred::Ult: x = ua < uc; break;
                case Pred::Ule: x = ua <= uc; break;
                case Pred::Ugt: x = ua > uc; break;
                case Pred::Uge: x = ua >= uc; break;
                default: throw Stop{ "a bad predicate" };
                }
                o.i = x ? 1 : 0;
                break;
            }
            case Op::FCmp: {
                const double a = get(i->op(0)).d, c = get(i->op(1)).d;
                bool x = false;
                switch (i->pred()) {
                case Pred::FEq: x = a == c; break;
                case Pred::FNe: x = a != c; break;
                case Pred::FLt: x = a < c; break;
                case Pred::FLe: x = a <= c; break;
                case Pred::FGt: x = a > c; break;
                case Pred::FGe: x = a >= c; break;
                default: throw Stop{ "a bad predicate" };
                }
                o.i = x ? 1 : 0;
                break;
            }
            case Op::Select: o = get(i->op(0)).i != 0 ? get(i->op(1)) : get(i->op(2)); break;
            case Op::Trunc: o.i = normalize(get(i->op(0)).i, bits); break;
            case Op::ZExt: o.i = normalize(static_cast<std::int64_t>(uval(get(i->op(0)).i, bitsOf(i->op(0)->type()))), bits); break;
            case Op::SExt: o.i = get(i->op(0)).i; break;
            case Op::FPTrunc: o.d = static_cast<float>(get(i->op(0)).d); break;
            case Op::FPExt: o.d = get(i->op(0)).d; break;
            case Op::SIToFP: { const std::int64_t a = get(i->op(0)).i; o.d = t.kind == Ty::F32 ? static_cast<double>(static_cast<float>(a)) : static_cast<double>(a); break; }
            case Op::UIToFP: { const U64 a = uval(get(i->op(0)).i, bitsOf(i->op(0)->type())); o.d = t.kind == Ty::F32 ? static_cast<double>(static_cast<float>(a)) : static_cast<double>(a); break; }
            case Op::FPToSI: o.i = normalize(static_cast<std::int64_t>(get(i->op(0)).d), bits); break;
            case Op::FPToUI: {
                const double d = get(i->op(0)).d;
                o.i = normalize(static_cast<std::int64_t>(d < 9223372036854775808.0 ? static_cast<U64>(static_cast<std::int64_t>(d)) : static_cast<U64>(d)), bits);
                break;
            }
            case Op::PtrToInt: o.i = normalize(get(i->op(0)).i, bits); break;
            case Op::IntToPtr: o.i = get(i->op(0)).i; break;
            case Op::Load: o = loadAt(static_cast<U64>(get(i->op(0)).i + i->imm), i->memType); break;
            case Op::Store: storeAt(static_cast<U64>(get(i->op(0)).i + i->imm), i->memType, get(i->op(1))); break;
            case Op::PtrAdd: o.i = static_cast<std::int64_t>(static_cast<U64>(get(i->op(0)).i) + static_cast<U64>(get(i->op(1)).i)); break;
            case Op::Copy: o = get(i->op(0)); break;
            case Op::MemCpy:
                std::memmove(reinterpret_cast<void *>(get(i->op(0)).i), reinterpret_cast<const void *>(get(i->op(1)).i),
                             static_cast<std::size_t>(get(i->op(2)).i));
                break;
            case Op::MemSet:
                std::memset(reinterpret_cast<void *>(get(i->op(0)).i), static_cast<int>(get(i->op(1)).i),
                            static_cast<std::size_t>(get(i->op(2)).i));
                break;
            case Op::Call: {
                std::vector<Val> a;
                for (unsigned k = i->firstArg(); k < i->numOps(); k++) a.push_back(get(i->op(k)));
                Val x;
                if (!i->sym.empty()) {
                    const Function *callee = m_.find(i->sym);
                    x = callee != nullptr ? call(*callee, a) : external(i->sym, *i, a);
                } else {
                    x = callAddress(static_cast<U64>(get(i->op(0)).i), *i, a);
                }
                if (t.isInt()) x.i = normalize(x.i, bits);
                if (t.kind == Ty::F32) x.d = static_cast<float>(x.d);
                o = x;
                break;
            }
            case Op::Ret:
                depth_--;
                return i->numOps() > 0 ? get(i->op(0)) : Val();
            case Op::Br:
                from = b;
                b = i->target(0);
                goto next;
            case Op::CondBr:
                from = b;
                b = i->target(get(i->op(0)).i != 0 ? 0 : 1);
                goto next;
            case Op::Switch: {
                const std::int64_t v = normalize(get(i->op(0)).i, bitsOf(i->op(0)->type()));
                unsigned k = 0;
                for (std::size_t c = 0; c < i->caseValues.size(); c++)
                    if (i->caseValues[c] == v) { k = static_cast<unsigned>(c + 1); break; }
                from = b;
                b = i->target(k);
                goto next;
            }
            case Op::Unreachable:
                throw Stop{ "unreachable reached in " + f.name() };
            default:
                throw Stop{ std::string("an instruction the run does not do: ") + opName(op) };
            }
        }
        throw Stop{ "a block with no end" };
    next:;
    }
}

Val Machine::callAddress(U64 address, const Inst &site, const std::vector<Val> &args) {
    std::unordered_map<U64, std::string>::iterator it = named_.find(address);
    if (it == named_.end()) throw Stop{ "a call through a pointer to no function" };
    if (const Function *f = m_.find(it->second)) return call(*f, args);
    return external(it->second, site, args);
}

void Machine::emit(U64 stream, const std::string &s) {
    const std::string *name = nullptr;
    std::unordered_map<U64, std::string>::iterator it = named_.find(stream);
    if (it != named_.end()) name = &it->second;
    if (name != nullptr && *name == "$stderr") { std::fwrite(s.data(), 1, s.size(), stderr); return; }
    if (name != nullptr && *name == "$stdout") { out += s; return; }
    throw Stop{ "output to a stream the run does not know" };
}

std::string Machine::format(const char *f, std::size_t k, const std::vector<Val> &a) {
    std::string r;
    auto next = [&]() -> Val { if (k >= a.size()) throw Stop{ "printf: too few arguments" }; return a[k++]; };
    while (*f != '\0') {
        if (*f != '%') { r += *f++; continue; }
        const char *start = f++;
        if (*f == '%') { r += '%'; f++; continue; }
        std::string spec = "%";
        while (*f != '\0' && std::strchr("-+ #0", *f) != nullptr) spec += *f++;
        if (*f == '*') { spec += std::to_string(static_cast<int>(next().i)); f++; }
        else while (std::isdigit(static_cast<unsigned char>(*f))) spec += *f++;
        if (*f == '.') {
            spec += *f++;
            if (*f == '*') { spec += std::to_string(static_cast<int>(next().i)); f++; }
            else while (std::isdigit(static_cast<unsigned char>(*f))) spec += *f++;
        }
        int len = 0;    // 1 h, 2 hh, 3 l, 4 ll, 5 L
        if (*f == 'h') { f++; len = 1; if (*f == 'h') { f++; len = 2; } }
        else if (*f == 'l') { f++; len = 3; if (*f == 'l') { f++; len = 4; } }
        else if (*f == 'L') { f++; len = 5; }
        else if (f[0] == 'I' && f[1] == '6' && f[2] == '4') { f += 3; len = 4; }
        else if (*f == 'z' || *f == 'j' || *f == 't') { f++; len = 4; }
        const char c = *f != '\0' ? *f++ : '\0';
        const bool longIs64 = t_.sizeOf(Kind::Long) == 8;
        std::vector<char> buf;
        auto put = [&](const std::string &s, auto value) {
            const int n = std::snprintf(nullptr, 0, s.c_str(), value);
            buf.assign(static_cast<std::size_t>(n > 0 ? n : 0) + 1, '\0');
            std::snprintf(buf.data(), buf.size(), s.c_str(), value);
            r += buf.data();
        };
        switch (c) {
        case 'd': case 'i': {
            std::int64_t v = next().i;
            if (len == 1) v = static_cast<short>(v);
            else if (len == 2) v = static_cast<signed char>(v);
            else if (len == 0 || (len == 3 && !longIs64)) v = static_cast<std::int32_t>(v);
            put(spec + "lld", static_cast<long long>(v));
            break;
        }
        case 'u': case 'x': case 'X': case 'o': {
            U64 v = static_cast<U64>(next().i);
            if (len == 1) v = static_cast<unsigned short>(v);
            else if (len == 2) v = static_cast<unsigned char>(v);
            else if (len == 0 || (len == 3 && !longIs64)) v = static_cast<std::uint32_t>(v);
            put(spec + "ll" + c, static_cast<unsigned long long>(v));
            break;
        }
        case 'c': put(spec + "c", static_cast<int>(static_cast<unsigned char>(next().i))); break;
        case 's': {
            const char *s = reinterpret_cast<const char *>(next().i);
            put(spec + "s", s != nullptr ? s : "(null)");
            break;
        }
        case 'p': put(spec + "p", reinterpret_cast<void *>(next().i)); break;
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A':
            put(spec + c, next().d);
            break;
        case 'n': next(); break;
        default: r.append(start, f); break;
        }
    }
    return r;
}

Val Machine::external(const std::string &name, const Inst &site, const std::vector<Val> &a) {
    (void)site;
    Val v;
    auto P = [&](std::size_t k) -> void * { return reinterpret_cast<void *>(a.at(k).i); };
    auto S = [&](std::size_t k) -> const char * { return reinterpret_cast<const char *>(a.at(k).i); };
    auto I = [&](std::size_t k) -> std::int64_t { return a.at(k).i; };
    auto D = [&](std::size_t k) -> double { return a.at(k).d; };
    auto ret = [&](std::int64_t x) { v.i = x; return v; };
    auto retp = [&](const void *p) { v.i = static_cast<std::int64_t>(reinterpret_cast<U64>(p)); return v; };
    auto retd = [&](double x) { v.d = x; return v; };
    if (name == "printf") { std::string s = format(S(0), 1, a); out += s; return ret(static_cast<std::int64_t>(s.size())); }
    if (name == "fprintf") { std::string s = format(S(1), 2, a); emit(static_cast<U64>(I(0)), s); return ret(static_cast<std::int64_t>(s.size())); }
    if (name == "sprintf") { std::string s = format(S(1), 2, a); std::memcpy(P(0), s.c_str(), s.size() + 1); return ret(static_cast<std::int64_t>(s.size())); }
    if (name == "snprintf" || name == "_snprintf") {
        std::string s = format(S(2), 3, a);
        const std::size_t n = static_cast<std::size_t>(I(1));
        if (n > 0) { const std::size_t m = s.size() < n - 1 ? s.size() : n - 1; std::memcpy(P(0), s.data(), m); static_cast<char *>(P(0))[m] = '\0'; }
        return ret(static_cast<std::int64_t>(s.size()));
    }
    if (name == "puts") { out += S(0); out += '\n'; return ret(0); }
    if (name == "putchar") { out += static_cast<char>(I(0)); return ret(I(0) & 0xff); }
    if (name == "fputs") { emit(static_cast<U64>(I(1)), S(0)); return ret(0); }
    if (name == "fputc" || name == "putc") { emit(static_cast<U64>(I(1)), std::string(1, static_cast<char>(I(0)))); return ret(I(0) & 0xff); }
    if (name == "fflush") return ret(0);
    if (name == "__acrt_iob_func") {
        const char *const kNames[] = { "$stdin", "$stdout", "$stderr" };
        return ret(static_cast<std::int64_t>(symbol(kNames[I(0) & 3], true)));
    }
    if (name == "getchar") return ret(-1);
    if (name == "strlen") return ret(static_cast<std::int64_t>(std::strlen(S(0))));
    if (name == "strcpy") return retp(std::strcpy(static_cast<char *>(P(0)), S(1)));
    if (name == "strncpy") return retp(std::strncpy(static_cast<char *>(P(0)), S(1), static_cast<std::size_t>(I(2))));
    if (name == "strcat") return retp(std::strcat(static_cast<char *>(P(0)), S(1)));
    if (name == "strcmp") return ret(std::strcmp(S(0), S(1)));
    if (name == "strncmp") return ret(std::strncmp(S(0), S(1), static_cast<std::size_t>(I(2))));
    if (name == "strchr") return retp(std::strchr(S(0), static_cast<int>(I(1))));
    if (name == "strrchr") return retp(std::strrchr(S(0), static_cast<int>(I(1))));
    if (name == "strstr") return retp(std::strstr(S(0), S(1)));
    if (name == "memcpy") return retp(std::memcpy(P(0), P(1), static_cast<std::size_t>(I(2))));
    if (name == "memmove") return retp(std::memmove(P(0), P(1), static_cast<std::size_t>(I(2))));
    if (name == "memset") return retp(std::memset(P(0), static_cast<int>(I(1)), static_cast<std::size_t>(I(2))));
    if (name == "memcmp") return ret(std::memcmp(P(0), P(1), static_cast<std::size_t>(I(2))));
    if (name == "malloc") return retp(std::malloc(static_cast<std::size_t>(I(0))));
    if (name == "calloc") return retp(std::calloc(static_cast<std::size_t>(I(0)), static_cast<std::size_t>(I(1))));
    if (name == "realloc") return retp(std::realloc(P(0), static_cast<std::size_t>(I(1))));
    if (name == "free") { std::free(P(0)); return v; }
    if (name == "abs" || name == "labs") return ret(I(0) < 0 ? -I(0) : I(0));
    if (name == "atoi" || name == "atol") return ret(std::atol(S(0)));
    if (name == "strtol") return ret(std::strtol(S(0), reinterpret_cast<char **>(P(1)), static_cast<int>(I(2))));
    if (name == "exit") throw Exit{ static_cast<int>(I(0)) };
    if (name == "abort") throw Exit{ 3 };
    if (name == "rand") { rand_ = rand_ * 214013UL + 2531011UL; return ret(static_cast<std::int64_t>((rand_ >> 16) & 0x7fff)); }
    if (name == "srand") { rand_ = static_cast<unsigned long>(I(0)); return v; }
    if (name == "toupper") return ret(std::toupper(static_cast<int>(I(0))));
    if (name == "tolower") return ret(std::tolower(static_cast<int>(I(0))));
    if (name == "isdigit") return ret(std::isdigit(static_cast<int>(I(0))) != 0);
    if (name == "isalpha") return ret(std::isalpha(static_cast<int>(I(0))) != 0);
    if (name == "isspace") return ret(std::isspace(static_cast<int>(I(0))) != 0);
    if (name == "isupper") return ret(std::isupper(static_cast<int>(I(0))) != 0);
    if (name == "islower") return ret(std::islower(static_cast<int>(I(0))) != 0);
    if (name == "isalnum") return ret(std::isalnum(static_cast<int>(I(0))) != 0);
    if (name == "sqrt") return retd(std::sqrt(D(0)));
    if (name == "fabs") return retd(std::fabs(D(0)));
    if (name == "sin") return retd(std::sin(D(0)));
    if (name == "cos") return retd(std::cos(D(0)));
    if (name == "tan") return retd(std::tan(D(0)));
    if (name == "atan") return retd(std::atan(D(0)));
    if (name == "atan2") return retd(std::atan2(D(0), D(1)));
    if (name == "asin") return retd(std::asin(D(0)));
    if (name == "acos") return retd(std::acos(D(0)));
    if (name == "exp") return retd(std::exp(D(0)));
    if (name == "log") return retd(std::log(D(0)));
    if (name == "log10") return retd(std::log10(D(0)));
    if (name == "pow") return retd(std::pow(D(0), D(1)));
    if (name == "floor") return retd(std::floor(D(0)));
    if (name == "ceil") return retd(std::ceil(D(0)));
    if (name == "fmod") return retd(std::fmod(D(0), D(1)));
    if (name == "sqrtf") return retd(std::sqrt(static_cast<float>(D(0))));
    if (name == "fabsf") return retd(std::fabs(static_cast<float>(D(0))));
    throw Stop{ "a function the run does not know: " + name +
                (m_.declined.count(name) ? " (declined: " + m_.declined.find(name)->second + ")" : std::string()) };
}

int Machine::run() {
    for (std::unique_ptr<Function> &f : m_.functions) f->renumber();
    loadData();
    const Function *main = m_.find("main");
    if (main == nullptr)
        throw Stop{ m_.declined.count("main") ? "main was declined: " + m_.declined.find("main")->second : "no main" };
    std::vector<Val> args(main->args().size());
    if (args.size() >= 2) {
        static char name[] = "program";
        argv_.emplace_back(new std::vector<U64>(2, 0));
        (*argv_.back())[0] = reinterpret_cast<U64>(name);
        args[0].i = 1;
        args[1].i = static_cast<std::int64_t>(reinterpret_cast<U64>(argv_.back()->data()));
    }
    return static_cast<int>(call(*main, args).i);
}

} // namespace

int interpret(Module &m, const ::Program &program, const ::Target &target, std::string *why) {
    if (m.ptrBits() != 64) { *why = "--ir-exec runs a target of 64-bit pointers only"; return -1; }
    Machine machine(m, program, target);
    int code;
    try {
        code = machine.run();
    } catch (const Exit &e) {
        code = e.code;
    } catch (const Stop &s) {
        std::fwrite(machine.out.data(), 1, machine.out.size(), stdout);
        std::fflush(stdout);
        *why = s.why;
        return -1;
    }
    std::fwrite(machine.out.data(), 1, machine.out.size(), stdout);
    std::fflush(stdout);
    return code;
}

} // namespace ir
