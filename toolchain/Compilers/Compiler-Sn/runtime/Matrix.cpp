// Matrix.cpp - 2027-01-01 - G. R. Akhtar
// Vectors and matrices of reals, for the matrix type. A matrix is its rows one after another and a vector
// is one row; every function is told where its operands are and how large, and keeps no memory of its own.
// ISO C++14.
#include "Matrix.h"

#include <cmath>

namespace shm {

double dotOf(const double *left, const double *right, int32_t count) {
    double sum = 0.0;
    for (int32_t i = 0; i < count; ++i) sum += left[i] * right[i];
    return sum;
}

void crossOf(double *result, const double *left, const double *right) {
    const double x = left[1] * right[2] - left[2] * right[1];
    const double y = left[2] * right[0] - left[0] * right[2];
    const double z = left[0] * right[1] - left[1] * right[0];
    result[0] = x;
    result[1] = y;
    result[2] = z;
}

double lengthOf(const double *vector, int32_t count) {
    const double squares = dotOf(vector, vector, count);
    if (isTrusted(squares)) return std::sqrt(squares);

    double largest = 0.0;
    for (int32_t i = 0; i < count; ++i) {
        const double size = std::fabs(vector[i]);
        if (size != size) return size;
        if (size > largest) largest = size;
    }
    if (largest == 0.0 || std::isinf(largest)) return largest;

    double scaled = 0.0;
    for (int32_t i = 0; i < count; ++i) {
        const double part = vector[i] / largest;
        scaled += part * part;
    }
    return largest * std::sqrt(scaled);
}

}

namespace {

using shm::kLargestCells;

struct Cells {
    double at[kLargestCells];
};

void copy(double *to, const double *from, int32_t count) {
    for (int32_t i = 0; i < count; ++i) to[i] = from[i];
}

void roomFor(int32_t cells) {
    if (cells > kLargestCells) shm::fail("A matrix of more than 256 reals cannot be its own operand");
}

}

using shm::crossOf;
using shm::dotOf;
using shm::fail;
using shm::isTrusted;
using shm::lengthOf;

extern "C" {

void shm_matrix_add(double *result, const double *left, const double *right, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = left[i] + right[i];
}

void shm_matrix_sub(double *result, const double *left, const double *right, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = left[i] - right[i];
}

void shm_matrix_neg(double *result, const double *of, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = -of[i];
}

void shm_matrix_scale(double *result, const double *of, double by, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = of[i] * by;
}

void shm_matrix_divide(double *result, const double *of, double by, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = of[i] / by;
}

int32_t shm_matrix_equal(const double *left, const double *right, int32_t count) {
    for (int32_t i = 0; i < count; ++i)
        if (left[i] != right[i]) return 0;
    return 1;
}

// rows x columns times a vector of columns, into a vector of rows
void shm_matrix_apply(double *result, const double *matrix, const double *vector, int32_t rows, int32_t columns) {
    Cells held;
    double *out = (result == vector || result == matrix) ? held.at : result;
    if (out != result) roomFor(rows);
    for (int32_t i = 0; i < rows; ++i) out[i] = dotOf(matrix + i * columns, vector, columns);
    if (out != result) copy(result, out, rows);
}

// a vector of rows times rows x columns, into a vector of columns
void shm_matrix_apply_left(double *result, const double *vector, const double *matrix, int32_t rows, int32_t columns) {
    Cells held;
    double *out = (result == vector || result == matrix) ? held.at : result;
    if (out != result) roomFor(columns);
    for (int32_t j = 0; j < columns; ++j) out[j] = 0.0;
    for (int32_t i = 0; i < rows; ++i)
        for (int32_t j = 0; j < columns; ++j) out[j] += matrix[i * columns + j] * vector[i];
    if (out != result) copy(result, out, columns);
}

// rows x inner times inner x columns, into rows x columns
void shm_matrix_multiply(double *result, const double *left, const double *right,
                         int32_t rows, int32_t inner, int32_t columns) {
    Cells held;
    double *out = (result == left || result == right) ? held.at : result;
    if (out != result) roomFor(rows * columns);
    for (int32_t i = 0; i < rows; ++i) {
        double *row = out + i * columns;
        for (int32_t j = 0; j < columns; ++j) row[j] = 0.0;
        for (int32_t k = 0; k < inner; ++k)
            for (int32_t j = 0; j < columns; ++j) row[j] += right[k * columns + j] * left[i * inner + k];
    }
    if (out != result) copy(result, out, rows * columns);
}

// rows x columns into columns x rows
void shm_matrix_transpose(double *result, const double *of, int32_t rows, int32_t columns) {
    Cells held;
    double *out = result == of ? held.at : result;
    if (out != result) roomFor(rows * columns);
    for (int32_t i = 0; i < rows; ++i)
        for (int32_t j = 0; j < columns; ++j) out[j * rows + i] = of[i * columns + j];
    if (out != result) copy(result, out, rows * columns);
}

void shm_matrix_identity(double *result, int32_t order) {
    for (int32_t i = 0; i < order * order; ++i) result[i] = 0.0;
    for (int32_t i = 0; i < order; ++i) result[i * order + i] = 1.0;
}

void shm_matrix_diagonal(double *result, const double *entries, int32_t order) {
    for (int32_t i = 0; i < order; ++i)
        for (int32_t j = 0; j < order; ++j) result[i * order + j] = i == j ? entries[i] : 0.0;
}

double shm_matrix_trace(const double *of, int32_t order) {
    double sum = 0.0;
    for (int32_t i = 0; i < order; ++i) sum += of[i * order + i];
    return sum;
}

void shm_matrix_column(double *result, const double *of, int32_t column, int32_t rows, int32_t columns) {
    for (int32_t i = 0; i < rows; ++i) result[i] = of[i * columns + column];
}

// two matrices of the same rows side by side; the result is rows x (leftColumns + rightColumns)
void shm_matrix_join(double *result, const double *left, const double *right,
                     int32_t rows, int32_t leftColumns, int32_t rightColumns) {
    for (int32_t i = 0; i < rows; ++i) {
        double *row = result + i * (leftColumns + rightColumns);
        copy(row, left + i * leftColumns, leftColumns);
        copy(row + leftColumns, right + i * rightColumns, rightColumns);
    }
}

// one matrix above another of the same columns
void shm_matrix_stack(double *result, const double *upper, const double *lower,
                      int32_t upperRows, int32_t lowerRows, int32_t columns) {
    copy(result, upper, upperRows * columns);
    copy(result + upperRows * columns, lower, lowerRows * columns);
}

void shm_matrix_set_column(double *matrix, const double *entries, int32_t column, int32_t rows, int32_t columns) {
    for (int32_t i = 0; i < rows; ++i) matrix[i * columns + column] = entries[i];
}

void shm_matrix_turn(double *result, double radians) {
    const double c = std::cos(radians), s = std::sin(radians);
    result[0] = c;   result[1] = -s;
    result[2] = s;   result[3] = c;
}

int32_t shm_matrix_is_symmetric(const double *of, int32_t order, double tolerance) {
    for (int32_t i = 0; i < order; ++i)
        for (int32_t j = i + 1; j < order; ++j)
            if (std::fabs(of[i * order + j] - of[j * order + i]) > tolerance) return 0;
    return 1;
}

// the matrix that a cross product with this vector is
void shm_vector_skew(double *result, const double *of) {
    const double x = of[0], y = of[1], z = of[2];
    for (int32_t i = 0; i < 9; ++i) result[i] = 0.0;
    result[1] = -z;   result[2] = y;
    result[3] = z;    result[5] = -x;
    result[6] = -y;   result[7] = x;
}

double shm_vector_dot(const double *left, const double *right, int32_t count) { return dotOf(left, right, count); }

void shm_vector_cross(double *result, const double *left, const double *right) { crossOf(result, left, right); }

double shm_vector_cross2(const double *left, const double *right) { return left[0] * right[1] - left[1] * right[0]; }

double shm_vector_length(const double *of, int32_t count) { return lengthOf(of, count); }

void shm_vector_normalize(double *result, const double *of, int32_t count) {
    const double length = lengthOf(of, count);
    if (length == 0.0) fail("A zero vector has no direction");
    for (int32_t i = 0; i < count; ++i) result[i] = of[i] / length;
}

double shm_vector_distance(const double *left, const double *right, int32_t count) {
    double squares = 0.0, largest = 0.0;
    for (int32_t i = 0; i < count; ++i) {
        const double apart = left[i] - right[i];
        squares += apart * apart;
        if (std::fabs(apart) > largest) largest = std::fabs(apart);
    }
    if (isTrusted(squares)) return std::sqrt(squares);
    if (squares != squares) return squares;
    if (largest == 0.0 || std::isinf(largest)) return largest;

    double scaled = 0.0;
    for (int32_t i = 0; i < count; ++i) {
        const double part = (left[i] - right[i]) / largest;
        scaled += part * part;
    }
    return largest * std::sqrt(scaled);
}

double shm_vector_length_squared(const double *of, int32_t count) { return dotOf(of, of, count); }

double shm_vector_distance_squared(const double *left, const double *right, int32_t count) {
    double squares = 0.0;
    for (int32_t i = 0; i < count; ++i) {
        const double apart = left[i] - right[i];
        squares += apart * apart;
    }
    return squares;
}

double shm_vector_angle(const double *left, const double *right, int32_t count) {
    const double leftLength = lengthOf(left, count), rightLength = lengthOf(right, count);
    if (leftLength == 0.0 || rightLength == 0.0) fail("A zero vector makes no angle");
    double cosine = 0.0;
    if (isTrusted(leftLength * leftLength) && isTrusted(rightLength * rightLength)) {
        cosine = dotOf(left, right, count) / (leftLength * rightLength);
    } else {
        for (int32_t i = 0; i < count; ++i) cosine += (left[i] / leftLength) * (right[i] / rightLength);
    }
    if (cosine > 1.0) cosine = 1.0;
    if (cosine < -1.0) cosine = -1.0;
    return std::acos(cosine);
}

void shm_vector_lerp(double *result, const double *from, const double *to, double part, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = from[i] + (to[i] - from[i]) * part;
}

void shm_vector_project(double *result, const double *of, const double *onto, int32_t count) {
    const double squares = dotOf(onto, onto, count);
    if (isTrusted(squares)) {
        const double share = dotOf(of, onto, count) / squares;
        for (int32_t i = 0; i < count; ++i) result[i] = onto[i] * share;
        return;
    }
    const double length = lengthOf(onto, count);
    if (length == 0.0) fail("Nothing is projected onto a zero vector");
    double share = 0.0;
    for (int32_t i = 0; i < count; ++i) share += of[i] * (onto[i] / length);
    for (int32_t i = 0; i < count; ++i) result[i] = onto[i] / length * share;
}

void shm_vector_reject(double *result, const double *of, const double *from, int32_t count) {
    const double squares = dotOf(from, from, count);
    if (isTrusted(squares)) {
        const double share = dotOf(of, from, count) / squares;
        for (int32_t i = 0; i < count; ++i) result[i] = of[i] - from[i] * share;
        return;
    }
    const double length = lengthOf(from, count);
    if (length == 0.0) fail("Nothing is projected onto a zero vector");
    double share = 0.0;
    for (int32_t i = 0; i < count; ++i) share += of[i] * (from[i] / length);
    for (int32_t i = 0; i < count; ++i) result[i] = of[i] - from[i] / length * share;
}

void shm_vector_reflect(double *result, const double *of, const double *normal, int32_t count) {
    const double twice = 2.0 * dotOf(of, normal, count);
    for (int32_t i = 0; i < count; ++i) result[i] = of[i] - normal[i] * twice;
}

}
