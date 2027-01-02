// Matrix.h - 2027-01-01 - G. R. Akhtar
// What the matrix, rotrix and quat parts of the runtime share: the largest square that is worked on in
// place, and a length that neither overflows nor vanishes.
// ISO C++14.
#pragma once

#include "Internal.h"

namespace shm {

const int32_t kLargestOrder = 16;
const int32_t kLargestCells = kLargestOrder * kLargestOrder;

// Between these a sum of squares is trusted as it stands.
const double kSmallestSquare = 1e-280;
const double kLargestSquare = 1e280;

inline bool isTrusted(double squares) { return squares > kSmallestSquare && squares < kLargestSquare; }

double lengthOf(const double *vector, int32_t count);
double dotOf(const double *left, const double *right, int32_t count);
void   crossOf(double *result, const double *left, const double *right);

}
