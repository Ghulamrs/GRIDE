// IrGenMatrix.cpp - 2027-01-01 - G. R. Akhtar
// The matrix types into instructions. A matrix is its reals side by side in the frame or among the globals,
// and its value is where they are; every operator, cast and method is one call of the runtime into new room.
// ISO C++14.
#include "IrGen.h"

namespace shalimar {

namespace {

bool callsFunction(const Expr* node) {
    if (!node) return false;
    if (node->kind == Expr::Call && node->builtin < 0) return true;
    for (const Expr* each : node->items)
        if (callsFunction(each)) return true;
    return callsFunction(node->left) || callsFunction(node->right);
}

// Whether a value is the very reals of a variable, which a later call may change.
bool isVariableItself(const Expr& node) {
    if (node.kind == Expr::Var || node.kind == Expr::Index) return true;
    const bool isRenamed = node.kind == Expr::Convert && (node.matrixOp == MatrixOp::SameCells || node.matrixOp == MatrixOp::None);
    return isRenamed && isVariableItself(*node.left);
}

}

bool handsBack(const Prototype& proto) {
    return proto.outputs.size() > 1 || (proto.outputs.size() == 1 && proto.outputs[0]->isMatrix());
}

int slotsOf(const Type* type) { return type->isMatrix() ? type->cells() : 1; }

// Room for a matrix that a statement works out on its way: what an earlier statement has done with, or new.
// A function's frame holds as much as its largest statement needs, not the sum of them all.
int IrGen::matrixRoom(const Type* type) {
    std::vector<int>& done = spare_[type->cells()];
    const int room = done.empty() ? slot(IrF64, type->cells()) : done.back();
    if (!done.empty()) done.pop_back();
    lent_.push_back(room);
    return room;
}

// A statement has ended: nothing reads what it worked out any more.
void IrGen::giveBackRoom(std::vector<int>::size_type from) {
    for (std::vector<int>::size_type i = from; i < lent_.size(); ++i) spare_[fn_->spans[lent_[i]]].push_back(lent_[i]);
    lent_.resize(from);
}

void IrGen::matrixCopy(int into, int from, const Type* type) {
    call("shm_matrix_copy", IrNone, into, from, constant(type->cells()));
}

// Where a variable's reals are. One that a function was given holds their address, whether they are the
// caller's own or the copy made for the call. A global being made is not yet asked whether it is ready.
int IrGen::matrixAddress(const Symbol& symbol, bool isBeingMade) {
    if (symbol.isGlobal) return isBeingMade ? define(IrInst::AddrGlobal, IrPtr, symbol.slot) : reference(symbol);
    const int place = slotOf(symbol);
    return symbol.isReference || handed_.count(&symbol) ? loadLocal(IrPtr, place) : addressOf(place);
}

// Where a variable, a row or an entry is, for what reads it in place or writes it.
int IrGen::matrixPlace(Expr& node) {
    if (node.kind == Expr::Var) return matrixAddress(*node.symbol);
    if (node.kind != Expr::Index) return matrixValue(node);

    const Type* base = node.left->type;
    const int matrix = matrixValue(*node.left);
    const int index = value(*node.right);
    if (node.matrixOp == MatrixOp::Row) {
        std::vector<int> args = {matrix, constant(base->rows), constant(base->columns), index};
        return call("shm_matrix_row_at", IrPtr, args);
    }
    return call("shm_matrix_entry_at", IrPtr, matrix, constant(base->cells()), index);
}

// An operand, before what follows it is worked out: copied where that may change the variable it is.
int IrGen::matrixOperand(Expr& node, const Expr* later) {
    const int found = matrixValue(node);
    return callsFunction(later) ? matrixKept(node, found) : found;
}

// A copy of a value that is a variable's own reals; any other value is new room already.
int IrGen::matrixKept(Expr& node, int found) {
    if (!isVariableItself(node)) return found;
    const int kept = addressOf(matrixRoom(node.type));
    matrixCopy(kept, found, node.type);
    return kept;
}

// { a, b; c, d }: the entries row after row, an omitted one zero.
int IrGen::matrixList(Expr& list) {
    const int made = matrixRoom(list.type);
    std::vector<Expr*> entries;
    for (Expr* item : list.items) {
        if (item->kind == Expr::ArrayLit) entries.insert(entries.end(), item->items.begin(), item->items.end());
        else entries.push_back(item);
    }
    for (std::vector<Expr*>::size_type i = 0; i < entries.size(); ++i) {
        const int entry = entries[i]->kind == Expr::Blank ? real(0.0) : value(*entries[i]);
        storeLocal(IrF64, made + static_cast<int>(i), entry);
    }
    return addressOf(made);
}

int IrGen::matrixValue(Expr& node) {
    switch (node.kind) {
    case Expr::Var:      return matrixAddress(*node.symbol);
    case Expr::ArrayLit: return matrixList(node);
    case Expr::Index:    return matrixPlace(node);
    case Expr::Call: {
        int outputs = -1;
        userCall(node, outputs);
        return addressOf(outputs);
    }
    case Expr::Convert:  return matrixCast(node);
    case Expr::Binary:   return matrixBinary(node);
    case Expr::Unary:    return matrixUnary(node);
    case Expr::Method:   return matrixMethod(node);
    default:             return -1;
    }
}

int IrGen::matrixBinary(Expr& node) {
    const Type* left = node.left->type;
    const Type* right = node.right->type;
    const int cells = constant(node.type->cells());
    const int made = addressOf(matrixRoom(node.type));

    if (node.matrixOp == MatrixOp::Negate) {
        call("shm_matrix_neg", IrNone, made, matrixValue(*node.right), cells);
        return made;
    }
    if (node.matrixOp == MatrixOp::Scale || node.matrixOp == MatrixOp::Divide) {
        const bool numberFirst = !left->isMatrix();
        const int first = numberFirst ? value(*node.left) : matrixOperand(*node.left, node.right);
        const int second = numberFirst ? matrixValue(*node.right) : value(*node.right);
        std::vector<int> args = {made, numberFirst ? second : first, numberFirst ? first : second, cells};
        call(node.matrixOp == MatrixOp::Scale ? "shm_matrix_scale" : "shm_matrix_divide", IrNone, args);
        return made;
    }

    const int a = matrixOperand(*node.left, node.right);
    const int b = matrixValue(*node.right);
    std::vector<int> args = {made, a, b};
    const char* name = nullptr;
    switch (node.matrixOp) {
    case MatrixOp::Add:         name = "shm_matrix_add";    args.push_back(cells); break;
    case MatrixOp::Subtract:    name = "shm_matrix_sub";    args.push_back(cells); break;
    case MatrixOp::Cross:       name = "shm_vector_cross";  break;
    case MatrixOp::QuatProduct: name = "shm_quat_multiply"; break;
    case MatrixOp::QuatTurn:    name = "shm_quat_rotate";   break;
    case MatrixOp::Reject:      name = "shm_vector_reject"; args.push_back(cells); break;
    case MatrixOp::Solve:
        name = "shm_matrix_solve";
        args = {made, b, a, constant(right->rows)};
        break;
    case MatrixOp::Product:
        name = "shm_matrix_multiply";
        args.push_back(constant(left->rows));
        args.push_back(constant(left->columns));
        args.push_back(constant(right->columns));
        break;
    case MatrixOp::Join:
        name = "shm_matrix_join";
        args.push_back(constant(left->rows));
        args.push_back(constant(left->columns));
        args.push_back(constant(right->columns));
        break;
    case MatrixOp::Stack:
        name = "shm_matrix_stack";
        args.push_back(constant(left->rows));
        args.push_back(constant(right->rows));
        args.push_back(constant(left->columns));
        break;
    default: return -1;
    }
    call(name, IrNone, args);
    return made;
}

int IrGen::matrixUnary(Expr& node) {
    const Type* of = node.left->type;
    const int made = addressOf(matrixRoom(node.type));
    const int operand = matrixValue(*node.left);
    std::vector<int> args = {made, operand};
    const char* name = nullptr;
    switch (node.matrixOp) {
    case MatrixOp::Transpose:
        name = "shm_matrix_transpose";
        args.push_back(constant(of->rows));
        args.push_back(constant(of->columns));
        break;
    case MatrixOp::Inverse:       name = "shm_matrix_inverse"; args.push_back(constant(of->rows)); break;
    case MatrixOp::RotrixInverse: name = "shm_rotrix_inverse"; break;
    case MatrixOp::QuatConjugate: name = "shm_quat_conjugate"; break;
    case MatrixOp::QuatInverse:   name = "shm_quat_inverse";   break;
    default: return -1;
    }
    call(name, IrNone, args);
    return made;
}

// (quat)v, (matrix<3,3>)v, (matrix<3,3>)2.5, (matrix<3,3>)y
int IrGen::matrixCast(Expr& node) {
    const Type* from = node.left->type;
    if (node.matrixOp == MatrixOp::SameCells || node.matrixOp == MatrixOp::None) return matrixValue(*node.left);

    const int made = addressOf(matrixRoom(node.type));
    if (node.matrixOp == MatrixOp::ScaledIdentity) {
        const int by = value(*node.left);
        call("shm_matrix_identity", IrNone, made, constant(node.type->rows));
        std::vector<int> args = {made, made, by, constant(node.type->cells())};
        call("shm_matrix_scale", IrNone, args);
        return made;
    }
    if (node.matrixOp == MatrixOp::OfArray) {
        const int array = value(*node.left);
        if (node.type == Type::quat()) {
            call("shm_array_to_quat", IrNone, made, array);
        } else {
            std::vector<int> args = {made, array, constant(node.type->rows), constant(node.type->columns)};
            call(from->rank() == 1 ? "shm_array_to_vector" : "shm_array_to_matrix", IrNone, args);
        }
        spent(*node.left, array);
        return made;
    }

    const int operand = matrixValue(*node.left);
    std::vector<int> args = {made, operand};
    const char* name = nullptr;
    switch (node.matrixOp) {
    case MatrixOp::Skew:           name = "shm_vector_skew";        break;
    case MatrixOp::VectorOfQuat:   name = "shm_quat_vector";        break;
    case MatrixOp::VectorOfRotrix: name = "shm_rotrix_vector";      break;
    case MatrixOp::QuatOfVector:   name = "shm_quat_of_vector";     break;
    case MatrixOp::QuatOfRotrix:   name = "shm_quat_of_matrix";     break;
    case MatrixOp::RotrixOfVector: name = "shm_rotrix_of_vector";   break;
    case MatrixOp::RotrixOfQuat:   name = "shm_rotrix_of_quat";     break;
    case MatrixOp::RotrixOfMatrix: name = "shm_rotrix_orthonormal"; break;
    case MatrixOp::Resize:
        name = "shm_vector_resize";
        args.push_back(constant(from->cells()));
        args.push_back(constant(node.type->cells()));
        break;
    default: return -1;
    }
    call(name, IrNone, args);
    return made;
}

// q.slerp(p, t), A.col(j), v.diagonal(), quat.between(a, b), qrotrix.aboutX(angle)
int IrGen::matrixMethod(Expr& node) {
    const int made = addressOf(matrixRoom(node.type));
    std::vector<int> args = {made};
    // Each is read before what follows it is worked out, so a call in any later argument has it copied.
    std::vector<Expr*> operands;
    if (node.left) operands.push_back(node.left);
    operands.insert(operands.end(), node.items.begin(), node.items.end());
    for (std::vector<Expr*>::size_type i = 0; i < operands.size(); ++i) {
        Expr& operand = *operands[i];
        if (!operand.type->isMatrix()) {
            args.push_back(value(operand));
            continue;
        }
        const int found = matrixValue(operand);
        bool isChangedLater = false;
        for (std::vector<Expr*>::size_type later = i + 1; later < operands.size(); ++later)
            isChangedLater = isChangedLater || callsFunction(operands[later]);
        args.push_back(isChangedLater ? matrixKept(operand, found) : found);
    }

    const char* name = nullptr;
    switch (node.matrixOp) {
    case MatrixOp::Slerp:         name = "shm_quat_slerp";        break;
    case MatrixOp::RotrixSlerp:   name = "shm_rotrix_slerp";      break;
    case MatrixOp::QuatBetween:   name = "shm_quat_between";      break;
    case MatrixOp::RotrixBetween: name = "shm_rotrix_between";    break;
    case MatrixOp::RotrixAboutX:  name = "shm_rotrix_about_x";    break;
    case MatrixOp::RotrixAboutY:  name = "shm_rotrix_about_y";    break;
    case MatrixOp::RotrixAboutZ:  name = "shm_rotrix_about_z";    break;
    case MatrixOp::AboutX:        name = "shm_qrotrix_about_x";   break;
    case MatrixOp::AboutY:        name = "shm_qrotrix_about_y";   break;
    case MatrixOp::AboutZ:        name = "shm_qrotrix_about_z";   break;
    case MatrixOp::AboutZYX:      name = "shm_qrotrix_about_zyx"; break;
    case MatrixOp::AboutZXY:      name = "shm_qrotrix_about_zxy"; break;
    case MatrixOp::Diagonal:      name = "shm_matrix_diagonal"; args.push_back(constant(node.type->rows)); break;
    case MatrixOp::Column: {
        const Type* of = node.left->type;
        name = "shm_matrix_column";
        args[2] = call("shm_matrix_index", IrI32, args[2], constant(of->columns));
        args.push_back(constant(of->rows));
        args.push_back(constant(of->columns));
        break;
    }
    default: return -1;
    }
    call(name, IrNone, args);
    return made;
}

// What a matrix gives that is a number: a ^ b, a = b, v[i], (real)A, A.trace()
int IrGen::matrixScalar(Expr& node) {
    const Type* of = node.left->type;
    switch (node.matrixOp) {
    case MatrixOp::Entry:       return unary(IrInst::LoadMem, IrF64, matrixPlace(node));
    case MatrixOp::OnlyEntry:   return unary(IrInst::LoadMem, IrF64, matrixValue(*node.left));
    case MatrixOp::Length:      return call("shm_vector_length", IrF64, matrixValue(*node.left), constant(of->cells()));
    case MatrixOp::Determinant: return call("shm_matrix_det", IrF64, matrixValue(*node.left), constant(of->rows));
    case MatrixOp::QuatNorm:    return call("shm_quat_norm", IrF64, matrixValue(*node.left));
    case MatrixOp::Trace:       return call("shm_matrix_trace", IrF64, matrixValue(*node.left), constant(of->rows));
    case MatrixOp::Invertible:  return call("shm_matrix_is_invertible", IrI32, matrixValue(*node.left), constant(of->rows));
    default: break;
    }

    const int a = matrixOperand(*node.left, node.right);
    const int b = matrixValue(*node.right);
    switch (node.matrixOp) {
    case MatrixOp::Dot:        return call("shm_vector_dot", IrF64, a, b, constant(of->cells()));
    case MatrixOp::QuatDot:    return call("shm_quat_dot", IrF64, a, b);
    case MatrixOp::CrossOfTwo: return call("shm_vector_cross2", IrF64, a, b);
    case MatrixOp::Equal:      return call("shm_matrix_equal", IrI32, a, b, constant(of->cells()));
    case MatrixOp::NotEqual: {
        const int equal = call("shm_matrix_equal", IrI32, a, b, constant(of->cells()));
        return call("shm_int_eq", IrI32, equal, constant(0));
    }
    default: return -1;
    }
}

// A.row, A.col, A.dim(n)
int IrGen::matrixDim(Expr& node) {
    const Type* of = node.left->type;
    matrixValue(*node.left);   // worked out as an array's is: an index outside it stops, a call is made
    const int axis = value(*node.right);
    return call("shm_matrix_dim", IrI32, constant(of->rows), constant(of->columns), axis);
}

// A matrix starts as zeros; a quat and a rotrix as no turn.
void IrGen::matrixDeclare(Stmt& node) {
    const Symbol& symbol = *node.symbol;
    const Type* type = node.type;
    if (node.value) {
        const int given = matrixValue(*node.value);
        matrixCopy(matrixAddress(symbol, true), given, type);
    } else if (type->kind == Type::Quat) {
        call("shm_quat_identity", IrNone, matrixAddress(symbol, true));
    } else if (type->kind == Type::Rotrix) {
        call("shm_matrix_identity", IrNone, matrixAddress(symbol, true), constant(3));
    } else {
        call("shm_matrix_clear", IrNone, matrixAddress(symbol, true), constant(type->cells()));
    }
    if (symbol.isGlobal) call("shm_globals_made", IrNone, constant(symbol.slot + type->cells()));
}

// A matrix and a row take a copy; an entry takes a real.
void IrGen::matrixAssign(Stmt& node) {
    Expr& target = *node.target;
    if (target.type->isMatrix()) {
        const int into = node.creates ? matrixAddress(*node.symbol, true) : matrixPlace(target);
        matrixCopy(into, matrixValue(*node.value), target.type);
        return;
    }
    const int place = matrixPlace(target);
    const int given = value(*node.value);
    IrInst& store = emit(IrInst::StoreMem, IrF64);
    store.args.push_back(place);
    store.args.push_back(given);
}

void IrGen::matrixCompound(Stmt& node) {
    Expr& target = *node.target;
    const int place = matrixPlace(target);
    if (target.type->isMatrix()) {
        // As A : A + x would: A is read before a call in x changes it.
        const int before = callsFunction(node.value) ? matrixKept(target, place) : place;
        const int change = matrixValue(*node.value);
        std::vector<int> args = {place, before, change, constant(target.type->cells())};
        call(node.isAdd ? "shm_matrix_add" : "shm_matrix_sub", IrNone, args);
        return;
    }
    const int before = unary(IrInst::LoadMem, IrF64, place);
    const int change = convert(value(*node.value), node.value->type, Type::realType());
    const int after = call(node.isAdd ? "shm_real_add" : "shm_real_sub", IrF64, before, change);
    IrInst& store = emit(IrInst::StoreMem, IrF64);
    store.args.push_back(place);
    store.args.push_back(after);
}

void IrGen::matrixPrint(Expr& item) {
    const Type* type = item.type;
    const bool isLine = type->kind == Type::Quat;
    const int printed = matrixValue(item);
    call("shm_print_matrix", IrNone, printed, constant(isLine ? 1 : type->rows), constant(isLine ? 4 : type->columns));
}

}
