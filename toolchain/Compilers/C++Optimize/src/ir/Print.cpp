// **The IR as text** (--dump-ir): one line an instruction, values by their numbers (Function::renumber gives them in
// block order), each block with its predecessors. The form is what Parse.cpp reads back.

#include "Ir.h"

#include <cmath>
#include <cstdio>
#include <ostream>

namespace ir {

static std::string fpText(double v) {
    char buf[64];
    if (std::isnan(v)) return "nan";
    if (std::isinf(v)) return v < 0 ? "-inf" : "inf";
    std::snprintf(buf, sizeof buf, "%.17g", v);
    std::string s = buf;
    if (s.find_first_of(".en") == std::string::npos) s += ".0";
    return s;
}

std::string valueName(const Value *v) {
    if (v == nullptr) return "<null>";
    switch (v->kind()) {
    case Value::Kind::Inst:
    case Value::Kind::Arg:     return "%" + std::to_string(v->id());
    case Value::Kind::ConstInt: return std::to_string(static_cast<const ConstInt *>(v)->value());
    case Value::Kind::ConstFP: return fpText(static_cast<const ConstFP *>(v)->value());
    case Value::Kind::Global:  return "@" + static_cast<const Global *>(v)->name();
    case Value::Kind::Slot:    return "$" + std::to_string(static_cast<const Slot *>(v)->index());
    case Value::Kind::Undef:   return "undef";
    }
    return "?";
}

static std::string typed(const Value *v) { return typeName(v->type()) + " " + valueName(v); }

static void printInst(std::ostream &os, const Inst *i) {
    os << "  ";
    if (!i->type().isVoid()) os << valueName(i) << " = ";
    os << opName(i->op());
    const Op op = i->op();
    switch (op) {
    case Op::ICmp: case Op::FCmp:
        os << " " << predName(i->pred()) << " " << typed(i->op(0)) << ", " << valueName(i->op(1));
        break;
    case Op::Load:
        os << " " << typeName(i->type()) << " [" << valueName(i->op(0));
        if (i->imm != 0) os << (i->imm > 0 ? " + " : " - ") << (i->imm > 0 ? i->imm : -i->imm);
        os << "]";
        break;
    case Op::Store:
        os << " " << typed(i->op(1)) << ", [" << valueName(i->op(0));
        if (i->imm != 0) os << (i->imm > 0 ? " + " : " - ") << (i->imm > 0 ? i->imm : -i->imm);
        os << "]";
        break;
    case Op::Call: {
        os << (i->tail ? " tail " : " ") << typeName(i->type()) << " ";
        const unsigned a = i->firstArg();
        if (a == 0) os << "@" << i->sym; else os << valueName(i->op(0));
        os << "(";
        for (unsigned k = a; k < i->numOps(); k++) os << (k > a ? ", " : "") << typed(i->op(k));
        os << ")";
        break;
    }
    case Op::Phi:
        os << " " << typeName(i->type());
        for (unsigned k = 0; k < i->numOps(); k++) {
            os << (k > 0 ? "," : "") << " [" << valueName(i->op(k)) << ", ";
            if (k < i->parent()->numPreds()) os << "b" << i->parent()->preds()[k]->id(); else os << "?";
            os << "]";
        }
        break;
    case Op::Br:
        os << " b" << i->target(0)->id();
        break;
    case Op::CondBr:
        os << " " << valueName(i->op(0)) << ", b" << i->target(0)->id() << ", b" << i->target(1)->id();
        break;
    case Op::Switch:
        os << " " << typed(i->op(0)) << ", b" << i->target(0)->id();
        for (std::size_t k = 0; k < i->caseValues.size(); k++) os << " [" << i->caseValues[k] << " b" << i->target(k + 1)->id() << "]";
        break;
    case Op::Enter:
        for (unsigned k = 0; k < i->numTargets(); k++) os << (k > 0 ? ", b" : " b") << i->target(k)->id();
        break;
    case Op::Ret:
        if (i->numOps() > 0) os << " " << typed(i->op(0));
        break;
    case Op::MemCpy: case Op::MemSet:
        os << " " << typed(i->op(0)) << ", " << typed(i->op(1)) << ", " << typed(i->op(2)) << " align " << i->imm;
        break;
    default:
        if (isCast(op)) {
            os << " " << typed(i->op(0)) << " to " << typeName(i->type());
            break;
        }
        os << " " << typeName(i->type());
        for (unsigned k = 0; k < i->numOps(); k++) os << (k > 0 ? ", " : " ") << valueName(i->op(k));
        break;
    }
    os << "\n";
}

void print(std::ostream &os, const Function &f) {
    os << "function " << typeName(f.returnType()) << " @" << f.name() << "(";
    for (std::size_t k = 0; k < f.args().size(); k++) os << (k > 0 ? ", " : "") << typed(f.args()[k]);
    os << ")" << (f.isStatic ? " static" : "") << " {\n";
    for (const Slot *s : f.slots()) {
        os << "  $" << s->index() << " = slot " << s->size() << " align " << s->align();
        if (!s->name.empty()) os << " ; " << s->name;
        os << "\n";
    }
    for (std::size_t k = 0; k < f.numBlocks(); k++) {
        const Block *b = f.block(k);
        os << "b" << b->id() << ":";
        if (b->numPreds() > 0) {
            os << "  ; preds";
            for (const Block *p : b->preds()) os << " b" << p->id();
        }
        os << "\n";
        for (const Inst *i = b->first(); i != nullptr; i = i->next()) printInst(os, i);
    }
    os << "}\n";
}

void print(std::ostream &os, const Module &m) {
    for (const std::unique_ptr<Function> &f : m.functions) print(os, *f);
    for (std::map<std::string, std::string>::const_iterator it = m.declined.begin(); it != m.declined.end(); ++it)
        os << "; " << it->first << ": declined, " << it->second << "\n";
}

} // namespace ir
