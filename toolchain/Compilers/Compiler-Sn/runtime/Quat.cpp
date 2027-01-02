// Quat.cpp - 2027-01-01 - G. R. Akhtar
// Quaternions, for the quat type, and the builders of qrotrix. A quaternion is four reals: the scalar,
// then the three of its vector. One that turns a vector need not be of unit length; a zero one turns nothing.
// ISO C++14.
#include "Matrix.h"

#include <cfloat>
#include <cmath>

namespace {

using shm::dotOf;
using shm::fail;
using shm::lengthOf;

const double kPi = 3.14159265358979323846;
const double kAligned = 1e-12;

// Towards opposite vectors 1 + cosine loses its digits; past this cosine the scalar comes from the sines.
const double kNearlyOpposite = -0.8;
const double kNearlyEqual = 0.9995;

// A quaternion whose squares come this near to 1 is of unit length, and is taken as it stands.
const double kUnitSlack = 16 * DBL_EPSILON;

// The squares of a quaternion between half and twice unit length.
const double kLeastDrift = 0.25;
const double kMostDrift = 4.0;

void set(double *quat, double scalar, double x, double y, double z) {
    quat[0] = scalar;
    quat[1] = x;
    quat[2] = y;
    quat[3] = z;
}

double squaresOf(const double *quat) { return quat[0] * quat[0] + dotOf(quat + 1, quat + 1, 3); }

double normOf(const double *quat) {
    const double squares = squaresOf(quat);
    if (shm::isTrusted(squares)) return std::sqrt(squares);
    return lengthOf(quat, 4);
}

void unitOf(double *unit, const double *quat) {
    if (std::fabs(squaresOf(quat) - 1.0) <= kUnitSlack) {
        set(unit, quat[0], quat[1], quat[2], quat[3]);
        return;
    }
    const double norm = normOf(quat);
    if (norm == 0.0) fail("A zero quaternion is not a rotation");
    set(unit, quat[0] / norm, quat[1] / norm, quat[2] / norm, quat[3] / norm);
}

void aboutAxis(double *result, const double *axis, double radians) {
    const double length = lengthOf(axis, 3);
    if (length == 0.0) fail("A rotation needs an axis that is not zero");
    const double half = radians * 0.5;
    const double share = std::sin(half) / length;
    set(result, std::cos(half), axis[0] * share, axis[1] * share, axis[2] * share);
}

}

using shm::crossOf;

extern "C" {

void shm_quat_multiply(double *result, const double *left, const double *right) {
    const double *p = left + 1, *q = right + 1;
    double crossed[3];
    crossOf(crossed, p, q);
    const double scalar = left[0] * right[0] - dotOf(p, q, 3);
    const double x = q[0] * left[0] + p[0] * right[0] + crossed[0];
    const double y = q[1] * left[0] + p[1] * right[0] + crossed[1];
    const double z = q[2] * left[0] + p[2] * right[0] + crossed[2];
    set(result, scalar, x, y, z);
}

void shm_quat_conjugate(double *result, const double *of) { set(result, of[0], -of[1], -of[2], -of[3]); }

double shm_quat_dot(const double *left, const double *right) {
    return left[0] * right[0] + dotOf(left + 1, right + 1, 3);
}

double shm_quat_norm(const double *of) { return normOf(of); }

void shm_quat_normalize(double *result, const double *of) {
    const double norm = normOf(of);
    if (norm == 0.0) fail("A zero quaternion has no direction");
    set(result, of[0] / norm, of[1] / norm, of[2] / norm, of[3] / norm);
}

void shm_quat_inverse(double *result, const double *of) {
    const double squares = squaresOf(of);
    if (shm::isTrusted(squares)) {
        set(result, of[0] / squares, of[1] / -squares, of[2] / -squares, of[3] / -squares);
        return;
    }
    const double norm = normOf(of);
    if (norm == 0.0) fail("A zero quaternion has no inverse");
    set(result, of[0] / norm / norm, -of[1] / norm / norm, -of[2] / norm / norm, -of[3] / norm / norm);
}

// A quat of unit length turns as it stands. One that has drifted no further than to half or twice that is
// not brought to unit length first: its turn is divided by its squares, which costs one division and no root.
void shm_quat_rotate(double *result, const double *quat, const double *vector) {
    const double squares = squaresOf(quat);
    const bool isUnit = std::fabs(squares - 1.0) <= kUnitSlack;
    const bool hasDrifted = !isUnit && squares > kLeastDrift && squares < kMostDrift;
    double by[4] = {quat[0], quat[1], quat[2], quat[3]};
    if (!isUnit && !hasDrifted) unitOf(by, quat);
    const double twice = hasDrifted ? 2.0 / squares : 2.0;
    const double scalar = by[0];
    const double v[3] = {by[1], by[2], by[3]};
    const double point[3] = {vector[0], vector[1], vector[2]};
    double first[3], second[3];
    crossOf(first, v, point);
    for (int32_t i = 0; i < 3; ++i) first[i] *= twice;
    crossOf(second, v, first);
    for (int32_t i = 0; i < 3; ++i) result[i] = point[i] + first[i] * scalar + second[i];
}

double shm_quat_angle(const double *of) { return 2.0 * std::atan2(lengthOf(of + 1, 3), of[0]); }

void shm_quat_axis(double *result, const double *of) {
    const double length = lengthOf(of + 1, 3);
    const double x = of[1], y = of[2], z = of[3];
    if (length == 0.0) {
        result[0] = 1.0;
        result[1] = 0.0;
        result[2] = 0.0;
        return;
    }
    result[0] = x / length;
    result[1] = y / length;
    result[2] = z / length;
}

void shm_quat_about(double *result, const double *axis, double radians) { aboutAxis(result, axis, radians); }

// a vector read as a rotation: its direction the axis, its length the angle; a zero vector turns nothing
void shm_quat_of_vector(double *result, const double *vector) {
    const double angle = lengthOf(vector, 3);
    if (angle == 0.0) {
        set(result, 1.0, 0.0, 0.0, 0.0);
        return;
    }
    aboutAxis(result, vector, angle);
}

void shm_quat_between(double *result, const double *from, const double *to) {
    const double fromLength = lengthOf(from, 3), toLength = lengthOf(to, 3);
    if (fromLength == 0.0 || toLength == 0.0) fail("A zero vector has no direction");
    const double a[3] = {from[0] / fromLength, from[1] / fromLength, from[2] / fromLength};
    const double b[3] = {to[0] / toLength, to[1] / toLength, to[2] / toLength};
    const double cosine = dotOf(a, b, 3);
    double crossed[3];
    crossOf(crossed, a, b);
    const double sines = dotOf(crossed, crossed, 3);

    if (cosine > kNearlyOpposite) {
        if (sines == 0.0) {
            set(result, 1.0, 0.0, 0.0, 0.0);
            return;
        }
        const double scale = std::sqrt(2.0 * (1.0 + cosine));
        set(result, scale * 0.5, crossed[0] / scale, crossed[1] / scale, crossed[2] / scale);
        unitOf(result, result);
        return;
    }
    if (lengthOf(crossed, 3) == 0.0) {
        const double alongX[3] = {1.0, 0.0, 0.0}, alongY[3] = {0.0, 1.0, 0.0};
        double axis[3];
        crossOf(axis, a, alongX);
        if (dotOf(axis, axis, 3) < kAligned) crossOf(axis, a, alongY);
        aboutAxis(result, axis, kPi);
        return;
    }
    const double whole[4] = {sines / (1.0 - cosine), crossed[0], crossed[1], crossed[2]};
    shm_quat_normalize(result, whole);
}

void shm_quat_slerp(double *result, const double *from, const double *to, double part) {
    double start[4], end[4];
    unitOf(start, from);
    unitOf(end, to);
    double cosine = shm_quat_dot(start, end);
    if (cosine < 0.0) {
        for (int32_t i = 0; i < 4; ++i) end[i] = -end[i];
        cosine = -cosine;
    }
    if (cosine > kNearlyEqual) {
        double straight[4];
        for (int32_t i = 0; i < 4; ++i) straight[i] = start[i] + (end[i] - start[i]) * part;
        shm_quat_normalize(result, straight);
        return;
    }
    const double theta = std::acos(cosine);
    const double sine = std::sin(theta);
    const double fromShare = std::sin((1.0 - part) * theta) / sine;
    const double toShare = std::sin(part * theta) / sine;
    for (int32_t i = 0; i < 4; ++i) result[i] = start[i] * fromShare + end[i] * toShare;
}

// the 3 x 3 matrix that turns as this quaternion does, when it is of unit length
void shm_quat_matrix(double *result, const double *of) {
    const double w = of[0], x = of[1], y = of[2], z = of[3];
    const double xx = x * x, yy = y * y, zz = z * z;
    const double xy = x * y, xz = x * z, yz = y * z;
    const double wx = w * x, wy = w * y, wz = w * z;
    result[0] = 1.0 - 2.0 * (yy + zz);
    result[1] = 2.0 * (xy - wz);
    result[2] = 2.0 * (xz + wy);
    result[3] = 2.0 * (xy + wz);
    result[4] = 1.0 - 2.0 * (xx + zz);
    result[5] = 2.0 * (yz - wx);
    result[6] = 2.0 * (xz - wy);
    result[7] = 2.0 * (yz + wx);
    result[8] = 1.0 - 2.0 * (xx + yy);
}

void shm_quat_of_matrix(double *result, const double *m) {
    const double trace = m[0] + m[4] + m[8];
    if (trace > 0.0) {
        const double s = std::sqrt(trace + 1.0) * 2.0;
        set(result, 0.25 * s, (m[7] - m[5]) / s, (m[2] - m[6]) / s, (m[3] - m[1]) / s);
    } else if (m[0] > m[4] && m[0] > m[8]) {
        const double s = std::sqrt(1.0 + m[0] - m[4] - m[8]) * 2.0;
        set(result, (m[7] - m[5]) / s, 0.25 * s, (m[1] + m[3]) / s, (m[2] + m[6]) / s);
    } else if (m[4] > m[8]) {
        const double s = std::sqrt(1.0 + m[4] - m[0] - m[8]) * 2.0;
        set(result, (m[2] - m[6]) / s, (m[1] + m[3]) / s, 0.25 * s, (m[5] + m[7]) / s);
    } else {
        const double s = std::sqrt(1.0 + m[8] - m[0] - m[4]) * 2.0;
        set(result, (m[3] - m[1]) / s, (m[2] + m[6]) / s, (m[5] + m[7]) / s, 0.25 * s);
    }
}

// the quaternion that turns nothing
void shm_quat_identity(double *result) { set(result, 1.0, 0.0, 0.0, 0.0); }

// a rotation as a vector: its axis, as long as its angle, which is the shorter way round
void shm_quat_vector(double *result, const double *of) {
    if (squaresOf(of) == 0.0 && lengthOf(of, 4) == 0.0) fail("A zero quaternion is not a rotation");
    const double sign = of[0] < 0.0 ? -1.0 : 1.0;
    const double x = sign * of[1], y = sign * of[2], z = sign * of[3];
    const double vector[3] = {x, y, z};
    const double length = lengthOf(vector, 3);
    if (length == 0.0) {
        result[0] = result[1] = result[2] = of[0] - of[0];   // zero, unless the scalar is no number
        return;
    }
    const double angle = 2.0 * std::atan2(length, sign * of[0]);
    result[0] = x / length * angle;
    result[1] = y / length * angle;
    result[2] = z / length * angle;
}

void shm_qrotrix_about_x(double *result, double radians) {
    set(result, std::cos(radians / 2), std::sin(radians / 2), 0.0, 0.0);
}

void shm_qrotrix_about_y(double *result, double radians) {
    set(result, std::cos(radians / 2), 0.0, std::sin(radians / 2), 0.0);
}

void shm_qrotrix_about_z(double *result, double radians) {
    set(result, std::cos(radians / 2), 0.0, 0.0, std::sin(radians / 2));
}

// angles[0] about Z, then angles[1] about Y, then angles[2] about X
void shm_qrotrix_about_zyx(double *result, const double *angles) {
    double z[4], y[4], x[4], zy[4];
    shm_qrotrix_about_z(z, angles[0]);
    shm_qrotrix_about_y(y, angles[1]);
    shm_qrotrix_about_x(x, angles[2]);
    shm_quat_multiply(zy, z, y);
    shm_quat_multiply(result, zy, x);
}

// angles[0] about Z, then angles[1] about X, then angles[2] about Y
void shm_qrotrix_about_zxy(double *result, const double *angles) {
    double z[4], x[4], y[4], zx[4];
    shm_qrotrix_about_z(z, angles[0]);
    shm_qrotrix_about_x(x, angles[1]);
    shm_qrotrix_about_y(y, angles[2]);
    shm_quat_multiply(zx, z, x);
    shm_quat_multiply(result, zx, y);
}

}
