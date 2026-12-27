// shm_c_lround.cpp - lround for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <math.h>

extern "C" int32_t shm_c_lround(double p0) {
    const long long r = llround(p0);
    return shm::toInt("lround", r);
}
