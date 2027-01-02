// MatrixPlace.cpp - 2027-01-01 - G. R. Akhtar
// Where a matrix's entries and rows are, for a program that reads and writes them, and the whole matrix
// copied, cleared and resized. An index outside the matrix stops the program as an array's does.
// ISO C++14.
#include "Matrix.h"

#include <cstdio>
#include <cstring>

namespace {

void bounds(int32_t index, int32_t count) {
    if (index >= 0 && index < count) return;
    char message[80];
    std::snprintf(message, sizeof message, "Index %d out of range 0...%d", static_cast<int>(index), static_cast<int>(count - 1));
    shm::fail(message);
}

}

extern "C" {

int32_t shm_matrix_index(int32_t index, int32_t count) {
    bounds(index, count);
    return index;
}

double *shm_matrix_entry_at(double *matrix, int32_t count, int32_t index) {
    bounds(index, count);
    return matrix + index;
}

double *shm_matrix_row_at(double *matrix, int32_t rows, int32_t columns, int32_t row) {
    bounds(row, rows);
    return matrix + row * columns;
}

// the two may be one matrix, or rows of one
void shm_matrix_copy(double *result, const double *of, int32_t count) {
    std::memmove(result, of, static_cast<size_t>(count) * sizeof(double));
}

void shm_matrix_clear(double *result, int32_t count) {
    for (int32_t i = 0; i < count; ++i) result[i] = 0.0;
}

// 0 asks for the rows and 1 for the columns; a matrix has no other dimension
int32_t shm_matrix_dim(int32_t rows, int32_t columns, int32_t axis) {
    return axis == 0 ? rows : axis == 1 ? columns : -1;
}

// a vector cut short, or lengthened with zeros
void shm_vector_resize(double *result, const double *of, int32_t from, int32_t to) {
    for (int32_t i = 0; i < to; ++i) result[i] = i < from ? of[i] : 0.0;
}

}
