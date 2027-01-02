// Types.cpp - 2026-12-23 - G. R. Akhtar
// Shalimar's types: int, real, char, arrays of them, and the matrix types of reals. Each type exists
// once, so two types are the same type exactly when their addresses are.
// ISO C++14.
#include "Types.h"
#include "Text.h"

#include <map>
#include <utility>

namespace shalimar {

const Type* Type::intType()  { static const Type t(Int, nullptr);  return &t; }
const Type* Type::realType() { static const Type t(Real, nullptr); return &t; }
const Type* Type::charType() { static const Type t(Char, nullptr); return &t; }

// A map keeps each of its entries where it first put it, so the address of an
// array type stays good for as long as the program runs.
const Type* Type::arrayOf(const Type* element) {
    static std::map<const Type*, Type> made;
    auto found = made.find(element);
    if (found == made.end()) found = made.insert(std::make_pair(element, Type(Array, element))).first;
    return &found->second;
}

const Type* Type::matrixOf(int rows, int columns) {
    static std::map<std::pair<int, int>, Type> made;
    const std::pair<int, int> shape(rows, columns);
    auto found = made.find(shape);
    if (found == made.end()) found = made.insert(std::make_pair(shape, Type(Matrix, rows, columns))).first;
    return &found->second;
}

const Type* Type::rotrix() { static const Type t(Rotrix, 3, 3); return &t; }
const Type* Type::quat()   { static const Type t(Quat, 4, 1);   return &t; }

// Whether an array's numbers make a value of this type: rows a matrix or a rotrix, one row a vector or a quat.
bool Type::takesArray(const Type* array) const {
    if (!array->isArray() || !array->scalar()->isNumber()) return false;
    if (array->rank() == 2) return kind == Matrix || kind == Rotrix;
    return array->rank() == 1 && (kind == Quat || isVector());
}

std::string Type::spelling() const {
    switch (kind) {
    case Int:   return "int";
    case Real:  return "real";
    case Char:  return "char";
    case Array: return element->spelling() + "[]";
    case Matrix:
        return "matrix<" + decimal(rows) + (columns == 1 ? "" : "," + decimal(columns)) + ">";
    case Rotrix: return "rotrix";
    case Quat:   return "quat";
    }
    return "int";
}

}
