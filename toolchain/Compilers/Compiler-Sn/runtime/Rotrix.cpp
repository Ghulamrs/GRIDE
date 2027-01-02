// Rotrix.cpp - 2027-01-01 - G. R. Akhtar
// Rotation matrices, for the rotrix type: three rows of three reals that turn a vector and keep its length.
// A positive angle turns from X towards Y, Y towards Z and Z towards X, as the quaternion of that angle does.
// ISO C++14.
#include "Matrix.h"

#include <cfloat>
#include <cmath>

namespace {

// Below this share of a row's own length, what is left of it after another row is taken out is rounding.
const double kLostInRounding = 8 * DBL_EPSILON;

void clear(double *matrix, int32_t cells) {
    for (int32_t i = 0; i < cells; ++i) matrix[i] = 0.0;
}

}

using shm::fail;
using shm::lengthOf;

extern "C" {

void shm_rotrix_about_x(double *result, double radians) {
    const double c = std::cos(radians), s = std::sin(radians);
    clear(result, 9);
    result[0] = 1.0;
    result[4] = c;   result[5] = -s;
    result[7] = s;   result[8] = c;
}

void shm_rotrix_about_y(double *result, double radians) {
    const double c = std::cos(radians), s = std::sin(radians);
    clear(result, 9);
    result[0] = c;    result[2] = s;
    result[4] = 1.0;
    result[6] = -s;   result[8] = c;
}

void shm_rotrix_about_z(double *result, double radians) {
    const double c = std::cos(radians), s = std::sin(radians);
    clear(result, 9);
    result[0] = c;   result[1] = -s;
    result[3] = s;   result[4] = c;
    result[8] = 1.0;
}

void shm_rotrix_about(double *result, const double *axis, double radians) {
    const double length = lengthOf(axis, 3);
    if (length == 0.0) fail("A rotation needs an axis that is not zero");
    const double x = axis[0] / length, y = axis[1] / length, z = axis[2] / length;
    const double c = std::cos(radians), s = std::sin(radians), t = 1.0 - c;
    result[0] = c + x * x * t;       result[1] = x * y * t - z * s;   result[2] = x * z * t + y * s;
    result[3] = y * x * t + z * s;   result[4] = c + y * y * t;       result[5] = y * z * t - x * s;
    result[6] = z * x * t - y * s;   result[7] = z * y * t + x * s;   result[8] = c + z * z * t;
}

void shm_rotrix_of_quat(double *result, const double *quat) {
    double unit[4];
    shm_quat_normalize(unit, quat);
    shm_quat_matrix(result, unit);
}

void shm_rotrix_between(double *result, const double *from, const double *to) {
    double quat[4];
    shm_quat_between(quat, from, to);
    shm_rotrix_of_quat(result, quat);
}

void shm_rotrix_inverse(double *result, const double *of) { shm_matrix_transpose(result, of, 3, 3); }

double shm_rotrix_angle(const double *of) {
    const double cosine = (of[0] + of[4] + of[8] - 1.0) * 0.5;
    const double skew[3] = {of[7] - of[5], of[2] - of[6], of[3] - of[1]};
    return std::atan2(lengthOf(skew, 3) * 0.5, cosine);
}

void shm_rotrix_axis(double *result, const double *of) {
    double quat[4];
    shm_quat_of_matrix(quat, of);
    shm_quat_axis(result, quat);
    if (quat[0] < 0.0)
        for (int32_t i = 0; i < 3; ++i) result[i] = -result[i];
}

void shm_rotrix_orthonormal(double *result, const double *of) {
    double first[3], second[3], third[3];
    shm_vector_normalize(first, of, 3);
    const double along = shm::dotOf(of + 3, first, 3);
    for (int32_t i = 0; i < 3; ++i) second[i] = of[3 + i] - first[i] * along;
    if (!(lengthOf(second, 3) > kLostInRounding * lengthOf(of + 3, 3))) fail("Two rows along one line make no rotation");
    shm_vector_normalize(second, second, 3);
    shm::crossOf(third, first, second);
    for (int32_t i = 0; i < 3; ++i) {
        result[i] = first[i];
        result[3 + i] = second[i];
        result[6 + i] = third[i];
    }
}

// a vector read as a rotation: its direction the axis, its length the angle; a zero vector turns nothing
void shm_rotrix_of_vector(double *result, const double *vector) {
    const double angle = lengthOf(vector, 3);
    if (angle == 0.0) {
        shm_matrix_identity(result, 3);
        return;
    }
    shm_rotrix_about(result, vector, angle);
}

// a rotation as a vector: its axis, as long as its angle
void shm_rotrix_vector(double *result, const double *of) {
    double quat[4];
    shm_quat_of_matrix(quat, of);
    shm_quat_vector(result, quat);
}

void shm_rotrix_slerp(double *result, const double *from, const double *to, double part) {
    double start[4], end[4], between[4];
    shm_quat_of_matrix(start, from);
    shm_quat_of_matrix(end, to);
    shm_quat_slerp(between, start, end, part);
    shm_rotrix_of_quat(result, between);
}

}
