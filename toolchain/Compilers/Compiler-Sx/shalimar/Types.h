// Types.h - 2026-12-23 - G. R. Akhtar
// Shalimar's types: int, real, char, arrays of them, and the matrix types of reals. Each type exists
// once, so two types are the same type exactly when their addresses are.
// ISO C++14.
#pragma once

#include <string>

namespace shalimar {

const int kLargestMatrix = 16;   // rows, and columns: what the runtime works on in place

struct Type {
    enum Kind { Int, Real, Char, Array, Matrix, Rotrix, Quat };

    Kind        kind;
    const Type* element;
    int         rows = 0;      // of a Matrix, Rotrix or Quat; a Quat is four rows of one
    int         columns = 0;

    static const Type* intType();
    static const Type* realType();
    static const Type* charType();
    static const Type* arrayOf(const Type* element);
    static const Type* text() { return arrayOf(charType()); }
    static const Type* matrixOf(int rows, int columns);
    static const Type* vectorOf(int rows) { return matrixOf(rows, 1); }
    static const Type* rotrix();
    static const Type* quat();

    bool        isArray() const { return kind == Array; }
    bool        isMatrix() const { return kind == Matrix || kind == Rotrix || kind == Quat; }
    bool        isNumber() const { return kind == Int || kind == Real; }
    bool        isSquare() const { return isMatrix() && kind != Quat && rows == columns; }
    bool        isVector() const { return kind == Matrix && (rows == 1 || columns == 1); }
    bool        isColumn() const { return kind == Matrix && columns == 1; }
    int         cells() const { return rows * columns; }
    int         rank() const { return isArray() ? 1 + element->rank() : 0; }
    const Type* scalar() const { return isArray() ? element->scalar() : this; }
    bool        takesArray(const Type* array) const;
    std::string spelling() const;

private:
    Type(Kind typeKind, const Type* elementType) : kind(typeKind), element(elementType) {}
    Type(Kind typeKind, int rowCount, int columnCount)
        : kind(typeKind), element(nullptr), rows(rowCount), columns(columnCount) {}
};

}
