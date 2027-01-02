// IrGenExpr.cpp - 2026-12-23 - G. R. Akhtar
// Expressions into instructions. Operands are evaluated left to right, and
// every arithmetic, comparison, conversion and array access is a runtime call.
// ISO C++14.
#include "IrGen.h"
#include "Bridge.h"
#include "Library.h"

namespace shalimar {

namespace {

// The runtime's codes for what an array holds.
enum { ShmInt = 0, ShmReal = 1, ShmChar = 2, ShmRef = 3 };

int elementCode(const Type* arrayType) {
    if (arrayType->element->isArray()) return ShmRef;
    const Type* scalar = arrayType->scalar();
    return scalar == Type::realType() ? ShmReal : scalar == Type::charType() ? ShmChar : ShmInt;
}

std::string accessor(const char* verb, const Type* element) {
    const char* what = element->isArray() ? "ref" : element == Type::realType() ? "real"
                     : element == Type::charType() ? "char" : "int";
    return std::string("shm_") + verb + "_" + what;
}

std::string operation(Expr::Op op, const Type* operands) {
    static const char* const names[] = {"add", "sub", "mul", "div", "mod", "pow",
                                        "eq", "ne", "lt", "gt", "le", "ge", "and", "or"};
    return std::string(operands == Type::realType() ? "shm_real_" : "shm_int_") + names[op];
}

}

int IrGen::value(Expr& node) {
    if (node.type && node.type->isMatrix()) return matrixValue(node);
    if (node.matrixOp != MatrixOp::None) return matrixScalar(node);
    switch (node.kind) {
    case Expr::IntLit:   return constant(node.intValue);
    case Expr::RealLit:  return real(node.realValue);
    case Expr::StrLit: {
        const int text = bytes(node.text);
        return call("shm_array_from_text", IrPtr, text, constant(static_cast<std::int64_t>(node.text.size())));
    }
    case Expr::Blank:    return -1;
    case Expr::Unary:
    case Expr::Method:   return -1;   // of the matrix types alone, which went their own way above
    case Expr::ArrayLit: return literal(node);
    case Expr::Var:      return variable(node);
    case Expr::Index: {
        const int base = reading(*node.left);
        const int index = value(*node.right);
        const int found = element(node.type, base, index);
        if (!node.type->isArray()) spent(*node.left, base);
        return found;
    }
    case Expr::Dim: {
        if (node.left->type->isMatrix()) return matrixDim(node);
        const int base = reading(*node.left);
        const int axis = value(*node.right);
        const int extent = call("shm_array_dim", IrI32, base, axis);
        spent(*node.left, base);
        return extent;
    }
    case Expr::Precision:
        return call("shm_print_places", IrNone, value(*node.left));
    case Expr::Convert:
        return convert(value(*node.left), node.left->type, node.type);
    case Expr::Binary:   return binary(node);
    case Expr::Call: {
        if (node.builtin >= 0) return libraryCall(node);
        int outputs = -1;
        const int result = userCall(node, outputs);
        return outputs >= 0 ? loadLocal(kindOf(node.type), outputs) : result;
    }
    }
    return -1;
}

// A text literal for a reader that only reads it: the runtime makes it once and keeps it, where value()
// makes a new one each time. Whatever may keep the text as its own, or change it - a name made by
// assigning, a row of a literal, a function's argument - must have value()'s.
int IrGen::reading(Expr& node) {
    if (node.kind != Expr::StrLit) return value(node);
    const int which = constant(kept_++);
    const int text = bytes(node.text);
    return call("shm_text_kept", IrPtr, which, text, constant(static_cast<std::int64_t>(node.text.size())));
}

// A reader has done with a text. What + joined, or a char turned into text, was made for that reader
// alone and is given back; so is a literal made anew, where 'made' says it was, and a list in braces.
void IrGen::spent(const Expr& node, int text, bool made) {
    if (isNew(node)) call("shm_array_release", IrNone, text);
    const bool joined = node.type == Type::text() && (node.kind == Expr::Binary || node.kind == Expr::Convert);
    if (joined || (made && node.kind == Expr::StrLit)) call("shm_text_release", IrNone, text);
}

// A condition is an int: zero or not. A real is asked for its truth.
int IrGen::condition(Expr& node) {
    const int result = value(node);
    return node.type == Type::realType() ? call("shm_real_truth", IrI32, result) : result;
}

int IrGen::variable(Expr& node) {
    if (node.isNamedConstant) return real(node.realValue);
    const Symbol& symbol = *node.symbol;
    if (symbol.isGlobal && checksGlobals_) {
        const int which = constant(symbol.slot);
        call("shm_globals_ready", IrNone, which, bytes(symbol.name));
    }
    return read(symbol);
}

// { a, , c }: an array of as many elements as are written, the blank ones left zero.
int IrGen::literal(Expr& node) {
    const Type* element = node.type->element;
    const int count = slot(IrI64);
    storeLocal(IrI64, count, widen(constant(static_cast<std::int64_t>(node.items.size()))));
    const int array = makeArray(elementCode(node.type), 1, count);

    int written = -1;
    for (std::vector<Expr*>::size_type i = 0; i < node.items.size(); ++i) {
        if (node.items[i]->kind == Expr::Blank) continue;
        const int item = value(*node.items[i]);
        if (written < 0) written = item;
        else if (node.isUnproven) call("shm_array_match", IrNone, written, item);
        setElement(element, array, constant(static_cast<std::int64_t>(i)), item);
    }
    if (!element->isArray()) return array;
    for (std::vector<Expr*>::size_type i = 0; i < node.items.size(); ++i) {
        if (node.items[i]->kind != Expr::Blank) continue;
        const int row = constant(static_cast<std::int64_t>(i));
        setElement(element, array, row, blankRow(element, written));
    }
    return array;
}

// The zeros an omitted row stands for, in the shape of a row that is written;
// with none written, one zero in each dimension.
int IrGen::blankRow(const Type* type, int written) {
    const int rank = type->rank();
    const int extents = slot(IrI64, rank);
    for (int axis = 0; axis < rank; ++axis) {
        const int extent = written < 0 ? constant(1) : call("shm_array_dim", IrI32, written, constant(axis));
        storeLocal(IrI64, extents + axis, widen(extent));
    }
    return makeArray(elementCode(Type::arrayOf(type->scalar())), rank, extents);
}

int IrGen::binary(Expr& node) {
    const Type* operands = node.left->type;
    const int left = reading(*node.left);
    const int right = reading(*node.right);
    if (!operands->isArray()) return call(operation(node.op, operands), kindOf(node.type), left, right);

    const bool joins = node.op == Expr::Add;
    const int made = joins ? call("shm_text_concat", IrPtr, left, right) : call("shm_text_compare", IrI32, left, right);
    spent(*node.left, left);
    spent(*node.right, right);
    return joins ? made : call(operation(node.op, Type::intType()), IrI32, made, constant(0));
}

// What each of the texts joined is: a character by itself, or a text.
std::vector<int> IrGen::makeParts(const std::vector<Expr*>& parts) {
    std::vector<int> made;
    for (Expr* each : parts) made.push_back(each->kind == Expr::Convert ? value(*each->left) : reading(*each));
    return made;
}

// The parts, after the text 'first' where there is one, are written one behind another into the text 'into'.
void IrGen::join(int into, int first, const std::vector<Expr*>& parts, const std::vector<int>& made) {
    const int before = first < 0 ? 0 : 1;
    const int count = static_cast<int>(parts.size()) + before;
    if (!joined_.count(count)) joined_[count] = slot(IrI64, count);
    const int places = joined_[count];

    std::int64_t characters = 0;
    if (before) storeLocal(IrPtr, places, first);
    for (std::vector<Expr*>::size_type i = 0; i < parts.size(); ++i) {
        const int place = static_cast<int>(i) + before;
        const bool isCharacter = parts[i]->kind == Expr::Convert;
        if (isCharacter) characters |= std::int64_t(1) << place;
        storeLocal(isCharacter ? IrI32 : IrPtr, places + place, made[i]);
    }
    std::vector<int> args = {into, constant(count)};
    args.push_back(constant(characters));
    args.push_back(addressOf(places));
    call("shm_text_join", IrNone, args);
    for (std::vector<Expr*>::size_type i = 0; i < parts.size(); ++i)
        if (parts[i]->kind != Expr::Convert) spent(*parts[i], made[i]);
}

int IrGen::convert(int value, const Type* from, const Type* to) {
    if (!from || !to || from == to) return value;
    if (to == Type::realType()) return call("shm_int_to_real", IrF64, value);
    if (to == Type::intType())
        return from == Type::charType() ? value : call("shm_real_to_int", IrI32, value);
    if (to == Type::charType())
        return call(from == Type::realType() ? "shm_real_to_char" : "shm_int_to_char", IrI32, value);
    return call("shm_text_from_char", IrPtr, value);
}

// sin(x), abs(n), max(a, b), len(v)
int IrGen::libraryCall(Expr& node) {
    const Builtin& row = builtin(node.builtin);
    if (row.shape == Builtin::Length) {
        const int array = reading(*node.items[0]);
        const int length = call("shm_array_dim", IrI32, array, constant(0));
        spent(*node.items[0], array);
        return length;
    }

    // The text a function answers into is its last argument, and must be the caller's own.
    std::vector<int> args;
    for (Expr* argument : node.items)
        args.push_back(answersInText(row) && argument == node.items.back() ? value(*argument) : reading(*argument));
    const bool intAnswer = node.type == Type::intType();
    const int answer = call(intAnswer ? row.intSymbol : library(row.realSymbol), intAnswer ? IrI32 : IrF64, args);
    for (std::vector<Expr*>::size_type i = 0; i < node.items.size(); ++i) spent(*node.items[i], args[i]);
    return answer;
}

std::string IrGen::library(const std::string& cName) const {
    return isHosted_ ? cName : c6747Symbol(cName);
}

std::string IrGen::foreignOrOwn(const Prototype& proto) const {
    if (proto.isBridged()) return bridgeSymbol(proto.name);
    return proto.isForeign ? library(proto.name) : symbolOf(proto.name);
}

// A by-reference argument travels as the address of the variable or element itself, so that the function
// changes the caller's as it goes; an element's array and index are worked out once, before the call. A
// char in an array is the exception: it is a byte, where a Shalimar function's char by reference is as wide as an int, so
// it travels in a scratch slot and is written back after the call. Several outputs come back through
// slots whose addresses follow the arguments; 'outputs' is the first of those, or -1.
int IrGen::userCall(Expr& node, int& outputs) {
    if (node.isOmitted) return constant(-1);
    const Prototype& proto = *node.callee;
    const std::vector<Expr*>::size_type count = node.items.size();

    std::vector<int> args;
    std::vector<int> scratch(count, -1);
    std::vector<int> bases(count, -1);
    std::vector<int> indexes(count, -1);
    for (std::vector<Expr*>::size_type i = 0; i < count; ++i) {
        Expr& item = *node.items[i];
        const Type* wanted = proto.inputs[i].type;
        if (wanted->isMatrix() && !proto.inputs[i].byReference) {
            const int given = matrixValue(item);
            const int copy = addressOf(matrixRoom(wanted));
            matrixCopy(copy, given, wanted);
            args.push_back(copy);
            continue;
        }
        if (proto.inputs[i].byReference && (wanted->isMatrix() || item.matrixOp != MatrixOp::None)) {
            args.push_back(matrixPlace(item));
            continue;
        }
        if (!proto.inputs[i].byReference) {
            args.push_back(value(item));
            continue;
        }
        if (item.kind != Expr::Index) {
            args.push_back(reference(*item.symbol));
            continue;
        }
        bases[i] = value(*item.left);
        indexes[i] = value(*item.right);
        if (item.type != Type::charType() || proto.isBridged()) {
            args.push_back(call(accessor("ref", item.type), IrPtr, bases[i], indexes[i]));
            continue;
        }
        scratch[i] = slot(IrI32);
        storeLocal(IrI32, scratch[i], element(item.type, bases[i], indexes[i]));
        args.push_back(addressOf(scratch[i]));
    }

    outputs = -1;
    if (handsBack(proto)) {
        // Several outputs stand one behind another, so they have slots of their own; a matrix alone is worked-out room.
        const bool isAlone = proto.outputs.size() == 1;
        for (std::vector<const Type*>::size_type i = 0; i < proto.outputs.size(); ++i) {
            const Type* given = proto.outputs[i];
            const int output = isAlone ? matrixRoom(given) : given->isMatrix() ? slot(IrF64, given->cells()) : slot(kindOf(given));
            if (i == 0) outputs = output;
            args.push_back(addressOf(output));
        }
    }

    const IrKind kind = proto.outputs.size() == 1 && !handsBack(proto) ? kindOf(proto.outputs[0]) : IrNone;
    const int result = call(foreignOrOwn(proto), kind, args);
    if (!proto.isForeign) at(line_, "shm_line_back");

    // What was made for this call is given back, unless the function may have kept it.
    for (std::vector<Expr*>::size_type i = 0; i < count; ++i) {
        if (proto.inputs[i].type->isArray() && !keeping_.keepsInput(node, i)) spent(*node.items[i], args[i], true);
    }

    for (std::vector<Expr*>::size_type i = 0; i < count; ++i) {
        if (scratch[i] < 0) continue;
        setElement(node.items[i]->type, bases[i], indexes[i], loadLocal(IrI32, scratch[i]));
    }
    return result;
}

int IrGen::element(const Type* type, int base, int index) {
    return call(accessor("get", type), kindOf(type), base, index);
}

void IrGen::setElement(const Type* type, int base, int index, int value) {
    call(accessor("set", type), IrNone, base, index, value);
}

}
