// MatrixSolve.cpp - 2027-01-01 - G. R. Akhtar
// Determinant, inverse and solution of a square matrix by elimination with the largest pivot of each column.
// A matrix is singular when rounding alone could have made its inverse, however large or small its entries.
// ISO C++14.
#include "Matrix.h"

#include <cfloat>
#include <cmath>

namespace {

using shm::fail;
using shm::kLargestCells;
using shm::kLargestOrder;

struct Square {
    double at[kLargestCells];
    int32_t order;

    explicit Square(int32_t size) : order(size) {
        if (size > kLargestOrder) fail("A matrix larger than 16 by 16 is not eliminated");
    }

    Square(const double *from, int32_t size) : Square(size) {
        for (int32_t i = 0; i < size * size; ++i) at[i] = from[i];
    }

    double *row(int32_t index) { return at + index * order; }

    int32_t pivotRow(int32_t column) {
        int32_t best = column;
        for (int32_t r = column + 1; r < order; ++r)
            if (std::fabs(row(r)[column]) > std::fabs(row(best)[column])) best = r;
        return best;
    }

    void swap(int32_t first, int32_t second) {
        for (int32_t j = 0; j < order; ++j) {
            const double kept = row(first)[j];
            row(first)[j] = row(second)[j];
            row(second)[j] = kept;
        }
    }
};

// Each entry of the inverse's row against the entry it answers: where their sizes together pass what
// rounding can hold, the row is rounding and nothing else. An entry that is not a number fails the test too.
bool isTrusted(const Square& inverse, const double *of) {
    const int32_t order = inverse.order;
    for (int32_t i = 0; i < order; ++i) {
        double weight = 0.0;
        for (int32_t j = 0; j < order; ++j) weight += std::fabs(inverse.at[i * order + j] * of[j * order + i]);
        if (!(weight * order * DBL_EPSILON < 1.0)) return false;
    }
    return true;
}

bool invert(double *result, const double *of, int32_t order) {
    Square a(of, order);
    Square inverse(order);
    shm_matrix_identity(inverse.at, order);

    for (int32_t i = 0; i < order; ++i) {
        const int32_t pivot = a.pivotRow(i);
        if (!(std::fabs(a.row(pivot)[i]) > 0.0)) return false;
        if (pivot != i) {
            a.swap(i, pivot);
            inverse.swap(i, pivot);
        }
        const double p = a.row(i)[i];
        for (int32_t j = 0; j < order; ++j) a.row(i)[j] /= p;
        for (int32_t j = 0; j < order; ++j) inverse.row(i)[j] /= p;
        for (int32_t r = 0; r < order; ++r) {
            if (r == i) continue;
            const double factor = a.row(r)[i];
            for (int32_t j = 0; j < order; ++j) a.row(r)[j] -= a.row(i)[j] * factor;
            for (int32_t j = 0; j < order; ++j) inverse.row(r)[j] -= inverse.row(i)[j] * factor;
        }
    }
    if (!isTrusted(inverse, of)) return false;
    for (int32_t i = 0; i < order * order; ++i) result[i] = inverse.at[i];
    return true;
}

}

extern "C" {

double shm_matrix_det(const double *of, int32_t order) {
    Square a(of, order);
    double det = 1.0;
    for (int32_t i = 0; i < order; ++i) {
        const int32_t pivot = a.pivotRow(i);
        if (a.row(pivot)[i] == 0.0) return 0.0;
        if (pivot != i) {
            a.swap(i, pivot);
            det = -det;
        }
        det *= a.row(i)[i];
        for (int32_t r = i + 1; r < order; ++r) {
            const double factor = a.row(r)[i] / a.row(i)[i];
            for (int32_t j = 0; j < order; ++j) a.row(r)[j] -= a.row(i)[j] * factor;
        }
    }
    return det;
}

int32_t shm_matrix_try_invert(double *result, const double *of, int32_t order) {
    return invert(result, of, order) ? 1 : 0;
}

void shm_matrix_inverse(double *result, const double *of, int32_t order) {
    if (!invert(result, of, order)) fail("A singular matrix has no inverse");
}

int32_t shm_matrix_is_invertible(const double *of, int32_t order) {
    Square ignored(order);
    return invert(ignored.at, of, order) ? 1 : 0;
}

int32_t shm_matrix_try_solve(double *result, const double *of, const double *right, int32_t order) {
    Square inverse(order);
    if (!invert(inverse.at, of, order)) return 0;
    shm_matrix_apply(result, inverse.at, right, order, order);
    return 1;
}

void shm_matrix_solve(double *result, const double *of, const double *right, int32_t order) {
    if (!shm_matrix_try_solve(result, of, right, order)) fail("A singular matrix has no solution");
}

int32_t shm_matrix_is_rotation(const double *of, int32_t order, double tolerance) {
    for (int32_t i = 0; i < order; ++i) {
        const double *row = of + i * order;
        if (std::fabs(shm::dotOf(row, row, order) - 1.0) > tolerance) return 0;
        for (int32_t j = i + 1; j < order; ++j)
            if (std::fabs(shm::dotOf(row, of + j * order, order)) > tolerance) return 0;
    }
    return std::fabs(shm_matrix_det(of, order) - 1.0) <= tolerance ? 1 : 0;
}

}
