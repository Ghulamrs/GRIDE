// SemaMatrix.cpp - 2027-01-01 - G. R. Akhtar
// The matrix types: what each operator, cast, index, list and method means where a matrix, a rotrix or a
// quat stands, and which of them is refused because the shapes do not agree.
// ISO C++14.
#include "Sema.h"
#include "Text.h"

namespace shalimar {

namespace {

// A rotrix is three by three wherever a matrix is wanted. A quat is four reals and no matrix.
bool isGrid(const Type* type) { return type->kind == Type::Matrix || type->kind == Type::Rotrix; }

const Type* plain(const Type* type) { return type->kind == Type::Rotrix ? Type::matrixOf(3, 3) : type; }

bool isVectorOf(const Type* type, int rows) { return type->isColumn() && type->rows == rows; }

std::string count(std::vector<Expr*>::size_type howMany) { return decimal(static_cast<std::int64_t>(howMany)); }

}

// x * y: an array of numbers beside a matrix becomes one of its declared size. Where only the running program
// knows a size it is taken to be the one that fits: beside '*' and '/' that of a square, elsewhere the other
// operand's. One row of numbers is a column, or a row beside a row. Beside a quat four numbers are a quat and
// three a vector. Where more than one size fits, one that is not declared is refused: false, and it is said.
bool Sema::arrayBeside(Expr*& array, const Type* other, Expr::Op op, bool isLeft) {
    const Type* const from = array->type;
    if (array->kind == Expr::ArrayLit || !from->scalar()->isNumber() || from->rank() > 2 || !other->isMatrix()) return true;
    const std::vector<std::int64_t> extents = extentsOf(*array);
    for (std::int64_t extent : extents)
        if (extent > kLargestMatrix) return true;
    const int first = static_cast<int>(extents[0]);

    const bool isWide = other->columns > 1;
    const bool isLine = from->rank() == 1;
    const bool anyRows = op == Expr::And && !(isLine && isWide);
    const bool anyLength = isLine && other->rows == 1 && ((op == Expr::Multiply && isLeft) || (op == Expr::Or && isWide));
    const bool anyColumns = op == Expr::Or && !isLine;
    const bool isOpen = other == Type::quat() ? isLine : anyRows || anyLength;
    if ((isOpen && !first) || (anyColumns && other != Type::quat() && !extents[1])) {
        error(std::string("The size of this ") + from->spelling() + " is not declared, and '" + Expr::spelling(op) + "' beside " +
              other->spelling() + " takes more than one: write the cast");
        return false;
    }

    if (other == Type::quat()) {
        if (from->rank() == 1 && first == 4) coerce(array, other);
        else if (from->rank() == 1 && first == 3) coerce(array, Type::vectorOf(3));
        return true;
    }
    const bool isProduct = op == Expr::Multiply;
    int rows = first, columns = 1;
    if (from->rank() == 2) {
        const int second = static_cast<int>(extents[1]);
        const int inner = isLeft ? other->rows : isProduct ? other->columns : other->rows;
        const bool isSquare = isProduct || op == Expr::Divide;
        rows = first ? first : isSquare ? inner : other->rows;
        columns = second ? second : isSquare ? inner : other->columns;
    } else if (!isProduct && isWide && (other->rows == 1 || op == Expr::And)) {
        rows = 1;
        columns = first ? first : other->columns;
    } else if (!first) {
        rows = isProduct && !isLeft && !other->isColumn() ? other->columns : other->rows;
    }
    coerce(array, Type::matrixOf(rows, columns));
    return true;
}

void Sema::checkMatrixBinary(Expr& node, const Type* left, const Type* right) {
    const std::string op = std::string("'") + Expr::spelling(node.op) + "'";
    const std::string given = ", got " + left->spelling() + " and " + right->spelling();
    const Type* const real = Type::realType();
    const Type* const quat = Type::quat();

    if (!(left->isMatrix() || left->isNumber()) || !(right->isMatrix() || right->isNumber())) {
        error(op + " does not apply to " + left->spelling() + " and " + right->spelling());
        return;
    }
    if (node.isMinusSign) {
        node.matrixOp = MatrixOp::Negate;
        node.type = plain(right);
        return;
    }

    const bool grids = isGrid(left) && isGrid(right);
    const bool quats = left == quat && right == quat;
    const Type* const matrix = left->isMatrix() ? left : right;

    switch (node.op) {
    case Expr::Add:
    case Expr::Subtract:
        if (!quats && !(grids && plain(left) == plain(right))) { error(op + " needs two of one shape" + given); return; }
        node.matrixOp = node.op == Expr::Add ? MatrixOp::Add : MatrixOp::Subtract;
        node.type = plain(left);
        return;

    case Expr::Multiply:
        if (left->isNumber() || right->isNumber()) {
            coerce(left->isNumber() ? node.left : node.right, real);
            node.matrixOp = MatrixOp::Scale;
            node.type = plain(matrix);
        } else if (quats) {
            node.matrixOp = MatrixOp::QuatProduct;
            node.type = quat;
        } else if (left == quat && isVectorOf(right, 3)) {
            node.matrixOp = MatrixOp::QuatTurn;
            node.type = right;
        } else if (grids && left->columns == right->rows) {
            node.matrixOp = MatrixOp::Product;
            const bool rotations = left->kind == Type::Rotrix && right->kind == Type::Rotrix;
            node.type = rotations ? left : Type::matrixOf(left->rows, right->columns);
        } else if (grids && left->isColumn() && right->isColumn() && left->rows == right->rows) {
            if (left->rows == 3) {
                node.matrixOp = MatrixOp::Cross;
                node.type = left;
            } else if (left->rows == 2) {
                node.matrixOp = MatrixOp::CrossOfTwo;
                node.type = real;
            } else {
                error("'*' of two vectors is the cross product, which three reals have, or two" + given);
            }
        } else if (grids) {
            const bool isRowWanted = left->isColumn() && left->rows == right->rows;
            error("'*' needs matrix<M,N> times matrix<N,K>" + given + (isRowWanted ? " - a row times a matrix is ~x * A" : ""));
        } else {
            error("'*' does not multiply " + left->spelling() + " by " + right->spelling());
        }
        return;

    case Expr::Divide:
        if (right->isNumber()) {
            coerce(node.right, real);
            node.matrixOp = MatrixOp::Divide;
            node.type = plain(left);
        } else if (grids && left->isColumn() && right->isSquare() && right->rows == left->rows) {
            node.matrixOp = MatrixOp::Solve;
            node.type = left;
        } else {
            error("'/' divides by a number, or a vector by a square matrix of its size to solve" + given);
        }
        return;

    case Expr::Modulus:
        if (!(grids && left->isColumn() && left == right)) { error("'%' takes two vectors of one size" + given); return; }
        node.matrixOp = MatrixOp::Reject;
        node.type = left;
        return;

    case Expr::Power:
        if (!quats && !(left == right && left->isVector())) {
            error("'^' is the dot product of two vectors of one size, or of two quat" + given);
            return;
        }
        node.matrixOp = quats ? MatrixOp::QuatDot : MatrixOp::Dot;
        node.type = real;
        return;

    case Expr::Or:
        if (!(grids && left->rows == right->rows)) { error("'|' sets two matrices of equal rows side by side" + given); return; }
        if (left->columns + right->columns > kLargestMatrix) { error("'|' would make more than " + decimal(kLargestMatrix) + " columns"); return; }
        node.matrixOp = MatrixOp::Join;
        node.type = Type::matrixOf(left->rows, left->columns + right->columns);
        return;

    case Expr::And:
        if (!(grids && left->columns == right->columns)) { error("'&' sets two matrices of equal columns one above the other" + given); return; }
        if (left->rows + right->rows > kLargestMatrix) { error("'&' would make more than " + decimal(kLargestMatrix) + " rows"); return; }
        node.matrixOp = MatrixOp::Stack;
        node.type = Type::matrixOf(left->rows + right->rows, left->columns);
        return;

    case Expr::Equal:
    case Expr::NotEqual:
        node.type = Type::intType();
        if (!quats && !(grids && plain(left) == plain(right))) { error(op + " compares two of one shape" + given); return; }
        node.matrixOp = node.op == Expr::Equal ? MatrixOp::Equal : MatrixOp::NotEqual;
        return;

    default:
        node.type = Type::intType();
        error(op + " does not apply to " + matrix->spelling());
    }
}

// ~A and !A
void Sema::checkUnary(Expr& node) {
    const Type* operand = typeOf(node.left);
    if (!operand) return;

    if (node.op == Expr::Transpose) {
        if (operand->kind == Type::Matrix) {
            node.matrixOp = MatrixOp::Transpose;
            node.type = Type::matrixOf(operand->columns, operand->rows);
        } else if (operand->kind == Type::Rotrix) {
            node.matrixOp = MatrixOp::Transpose;
            node.type = operand;
        } else if (operand->kind == Type::Quat) {
            node.matrixOp = MatrixOp::QuatConjugate;
            node.type = operand;
        } else {
            error("'~' is the transpose of a matrix or the conjugate of a quat, not of " + operand->spelling());
        }
        return;
    }
    if (operand->kind == Type::Matrix && !operand->isSquare()) {
        error("'!' needs a square matrix, and " + operand->spelling() + " is not");
    } else if (operand->isMatrix()) {
        node.matrixOp = operand->kind == Type::Matrix ? MatrixOp::Inverse
                      : operand->kind == Type::Rotrix ? MatrixOp::RotrixInverse : MatrixOp::QuatInverse;
        node.type = operand;
    } else {
        error("'!' is the inverse of a matrix, a rotrix or a quat, not of " + operand->spelling() + " - for not, compare with 0");
    }
}

// v[i] and q[i] are reals, A[i] is a row
void Sema::checkMatrixIndex(Expr& node, const Type* base) {
    const Type* index = node.right->type;
    if (index && index != Type::intType()) error("An index must be int, not " + index->spelling());

    const bool isLine = base->kind == Type::Quat || base->rows == 1 || base->columns == 1;
    const int limit = isLine ? base->cells() : base->rows;
    node.matrixOp = isLine ? MatrixOp::Entry : MatrixOp::Row;
    node.type = isLine ? Type::realType() : Type::matrixOf(1, base->columns);

    double written = 0.0;
    if (constantNumber(*node.right, written) && (written < 0 || written >= limit))
        error("Index " + number(written) + " out of range 0..." + decimal(limit - 1));
}

// (quat)v, (matrix<3,3>)v, (real)A: the type asked for is node.type, what it is made from is 'from'.
void Sema::checkCast(Expr& node, const Type* from) {
    const Type* const to = node.type;
    const Type* const quat = Type::quat();
    const Type* const rotrix = Type::rotrix();
    MatrixOp how = MatrixOp::None;

    if (to == from) {
        how = MatrixOp::SameCells;
    } else if (to == Type::realType()) {
        if (from->kind == Type::Matrix && from->cells() == 1) how = MatrixOp::OnlyEntry;
        else if (from->isVector()) how = MatrixOp::Length;
        else if (from->isSquare()) how = MatrixOp::Determinant;
        else if (from == quat) how = MatrixOp::QuatNorm;
    } else if (from->isArray()) {
        if (to->takesArray(from)) how = to == rotrix ? MatrixOp::RotrixOfMatrix : MatrixOp::OfArray;
        if (to == rotrix && how != MatrixOp::None) coerce(node.left, Type::matrixOf(3, 3));
    } else if (to->kind == Type::Matrix) {
        if (from->isNumber() && to->isSquare()) how = MatrixOp::ScaledIdentity;
        else if (to == Type::matrixOf(3, 3) && isVectorOf(from, 3)) how = MatrixOp::Skew;
        else if (to == Type::matrixOf(3, 3) && from == rotrix) how = MatrixOp::SameCells;
        else if (isVectorOf(to, 4) && from == quat) how = MatrixOp::SameCells;
        else if (isVectorOf(to, 3) && from == quat) how = MatrixOp::VectorOfQuat;
        else if (isVectorOf(to, 3) && from == rotrix) how = MatrixOp::VectorOfRotrix;
        else if (to->isColumn() && from->isColumn()) how = MatrixOp::Resize;
    } else if (to == quat) {
        if (isVectorOf(from, 3)) how = MatrixOp::QuatOfVector;
        else if (from == rotrix) how = MatrixOp::QuatOfRotrix;
        else if (isVectorOf(from, 4)) how = MatrixOp::SameCells;
    } else if (to == rotrix) {
        if (isVectorOf(from, 3)) how = MatrixOp::RotrixOfVector;
        else if (from == quat) how = MatrixOp::RotrixOfQuat;
        else if (from == Type::matrixOf(3, 3)) how = MatrixOp::RotrixOfMatrix;
    }

    if (how == MatrixOp::None) {
        error("Cannot convert " + from->spelling() + " to " + to->spelling());
        return;
    }
    if (how == MatrixOp::OfArray) checkFills(*node.left, to);
    if (how == MatrixOp::ScaledIdentity) coerce(node.left, Type::realType());
    node.matrixOp = how;
}

// Whether a method's arguments are what it takes; a number becomes a real where one is wanted, an array a matrix.
bool Sema::takes(Expr& node, const Type* first, const Type* second) {
    const Type* const wanted[2] = {first, second};
    const std::vector<Expr*>::size_type arity = second ? 2 : first ? 1 : 0;
    const std::string name = "'" + node.text + "'";
    if (node.items.size() != arity) {
        error(name + " takes " + count(arity) + ", got " + count(node.items.size()));
        return false;
    }
    bool fits = true;
    for (std::vector<Expr*>::size_type i = 0; i < arity; ++i) {
        const Type* given = node.items[i]->type;
        if (!given) { fits = false; continue; }
        if ((wanted[i] == Type::realType() && given->isNumber()) || wanted[i]->takesArray(given)) {
            coerce(node.items[i], wanted[i]);
        } else if (given != wanted[i]) {
            error("Argument " + count(i + 1) + " of " + name + " must be " + wanted[i]->spelling() + ", not " + given->spelling());
            fits = false;
        }
    }
    return fits;
}

// q.slerp(p, t), A.trace(), quat.between(a, b), qrotrix.aboutX(angle)
void Sema::checkMethod(Expr& node) {
    const Type* const real = Type::realType();
    const Type* const quat = Type::quat();
    const Type* const rotrix = Type::rotrix();
    const Type* const three = Type::vectorOf(3);
    const Type* receiver = node.left ? typeOf(node.left) : nullptr;
    for (Expr* argument : node.items) typeOf(argument);
    if (node.left && !receiver) return;

    struct Row {
        const char*     name;
        const Type*     on;         // what it is called on, 0 for a type's name or where it does not apply
        MatrixOp        op;
        const Type*     gives;
        const Type*     first;      // what it takes: none, one or two
        const Type*     second;
    };
    const bool isSquare = receiver && receiver->isSquare();
    const bool isGridHere = receiver && isGrid(receiver);
    const Row rows[] = {
        {"quat.between",    nullptr, MatrixOp::QuatBetween,   quat,   three, three},
        {"rotrix.between",  nullptr, MatrixOp::RotrixBetween, rotrix, three, three},
        {"rotrix.aboutX",   nullptr, MatrixOp::RotrixAboutX,  rotrix, real, nullptr},
        {"rotrix.aboutY",   nullptr, MatrixOp::RotrixAboutY,  rotrix, real, nullptr},
        {"rotrix.aboutZ",   nullptr, MatrixOp::RotrixAboutZ,  rotrix, real, nullptr},
        {"qrotrix.aboutX",  nullptr, MatrixOp::AboutX,        quat,   real, nullptr},
        {"qrotrix.aboutY",  nullptr, MatrixOp::AboutY,        quat,   real, nullptr},
        {"qrotrix.aboutZ",  nullptr, MatrixOp::AboutZ,        quat,   real, nullptr},
        {"qrotrix.aboutZYX", nullptr, MatrixOp::AboutZYX,     quat,   three, nullptr},
        {"qrotrix.aboutZXY", nullptr, MatrixOp::AboutZXY,     quat,   three, nullptr},
        {"slerp",      quat,    MatrixOp::Slerp,       quat,   quat, real},
        {"slerp",      rotrix,  MatrixOp::RotrixSlerp, rotrix, rotrix, real},
        {"trace",      isSquare ? receiver : nullptr, MatrixOp::Trace, real, nullptr, nullptr},
        {"invertible", isSquare ? receiver : nullptr, MatrixOp::Invertible, Type::intType(), nullptr, nullptr},
        {"col",        isGridHere ? receiver : nullptr, MatrixOp::Column, isGridHere ? Type::vectorOf(receiver->rows) : nullptr, Type::intType(), nullptr},
        {"diagonal",   receiver && receiver->isColumn() ? receiver : nullptr, MatrixOp::Diagonal,
                       receiver && receiver->isColumn() ? Type::matrixOf(receiver->rows, receiver->rows) : nullptr, nullptr, nullptr},
    };

    bool isNamed = false;
    for (const Row& row : rows) {
        if (node.text != row.name) continue;
        isNamed = true;
        if (node.left && row.on != receiver) continue;
        if (!takes(node, row.first, row.second)) return;
        node.matrixOp = row.op;
        node.type = row.gives;
        double column = 0.0;
        if (row.op == MatrixOp::Column && constantNumber(*node.items[0], column) && (column < 0 || column >= receiver->columns))
            error("Column " + number(column) + " out of range 0..." + decimal(receiver->columns - 1));
        return;
    }
    if (!node.left) error("No '" + node.text + "'");
    else if (isNamed) error("'." + node.text + "' does not apply to " + receiver->spelling());
    else if (receiver->isArray()) error("No '." + node.text + "' - use .row, .col or .dim(n)");
    else error("No '." + node.text + "' for " + receiver->spelling());
}

// A list in braces for a matrix: ',' to the next column, ';' or inner braces for the next row. One row or
// one column fills a vector of either kind; anything else has the matrix's own rows and columns.
void Sema::checkMatrixList(Expr& list, const Type* type) {
    list.type = type;
    if (type == Type::rotrix()) {
        error("A rotrix is not written by its entries: rotrix.aboutX(angle), aboutY, aboutZ, a cast or a product makes one");
        return;
    }
    std::vector<Expr*>::size_type rows = 0, columns = 0, nested = 0;
    for (const Expr* item : list.items) nested += item->kind == Expr::ArrayLit ? 1 : 0;

    if (nested == 0) {
        rows = 1;
        columns = list.items.size();
    } else if (nested != list.items.size()) {
        error("A list for a " + type->spelling() + " is rows of numbers: every row in braces, or none");
        return;
    } else {
        rows = list.items.size();
        columns = list.items[0]->items.size();
        for (const Expr* row : list.items) {
            if (row->items.size() == columns) continue;
            diag_.error(row->line, "The rows of a list must be equally long: one has " + count(columns) + ", another " + count(row->items.size()));
            return;
        }
    }

    const std::vector<Expr*>::size_type wantedRows = static_cast<std::vector<Expr*>::size_type>(type->rows);
    const std::vector<Expr*>::size_type wantedColumns = static_cast<std::vector<Expr*>::size_type>(type->columns);
    const bool isLine = (wantedRows == 1 || wantedColumns == 1) && (rows == 1 || columns == 1);
    const bool fits = (rows == wantedRows && columns == wantedColumns) || (isLine && rows * columns == wantedRows * wantedColumns);
    if (!fits) error("A list of " + count(rows) + " x " + count(columns) + " does not fill a " + type->spelling());

    for (Expr*& item : list.items) {
        std::vector<Expr*>& entries = nested ? item->items : list.items;
        for (Expr*& entry : entries) {
            if (entry->kind == Expr::Blank) continue;
            if (entry->kind == Expr::ArrayLit) {
                diag_.error(entry->line, "A list for a " + type->spelling() + " is rows of numbers, no deeper");
                continue;
            }
            if (typeOf(entry)) coerce(entry, Type::realType());
        }
        if (!nested) break;
    }
}

}
