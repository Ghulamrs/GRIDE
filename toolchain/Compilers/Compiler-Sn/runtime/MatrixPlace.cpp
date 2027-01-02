// MatrixPlace.cpp - 2027-01-01 - G. R. Akhtar
// Where a matrix's entries and rows are, for a program that reads and writes them, and the whole matrix
// copied, cleared, resized and made from an array. An index outside the matrix stops the program as an array's does.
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

void fills(int32_t given, int32_t wanted, const char *what, int32_t rows, int32_t columns) {
    if (given == wanted) return;
    char message[96];
    std::snprintf(message, sizeof message, "An array of %d %s does not fill a matrix<%d,%d>", static_cast<int>(given), what,
                  static_cast<int>(rows), static_cast<int>(columns));
    shm::fail(message);
}

void numbers(double *result, const shm::Array *array) {
    for (int32_t i = 0; i < array->count; ++i)
        result[i] = array->element == shm::KindInt ? static_cast<double>(array->ints()[i]) : array->reals()[i];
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

void shm_array_to_matrix(double *result, const ShmArray *of, int32_t rows, int32_t columns) {
    const shm::Array *array = reinterpret_cast<const shm::Array *>(of);
    fills(array->count, rows, "rows", rows, columns);
    for (int32_t i = 0; i < rows; ++i) {
        const shm::Array *row = array->refs()[i];
        fills(row->count, columns, "columns", rows, columns);
        numbers(result + i * columns, row);
    }
}

void shm_array_to_vector(double *result, const ShmArray *of, int32_t rows, int32_t columns) {
    const shm::Array *array = reinterpret_cast<const shm::Array *>(of);
    fills(array->count, rows * columns, "numbers", rows, columns);
    numbers(result, array);
}

// four numbers as they are, or three as a rotation
void shm_array_to_quat(double *result, const ShmArray *of) {
    const shm::Array *array = reinterpret_cast<const shm::Array *>(of);
    if (array->count == 4) {
        numbers(result, array);
    } else if (array->count == 3) {
        double turn[3];
        numbers(turn, array);
        shm_quat_of_vector(result, turn);
    } else {
        char message[96];
        std::snprintf(message, sizeof message, "An array of %d numbers does not make a quat: four are its own, three a rotation",
                      static_cast<int>(array->count));
        shm::fail(message);
    }
}

// a vector cut short, or lengthened with zeros
void shm_vector_resize(double *result, const double *of, int32_t from, int32_t to) {
    for (int32_t i = 0; i < to; ++i) result[i] = i < from ? of[i] : 0.0;
}

}
