// shm_c_lrint.cpp - lrint for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <math.h>

extern "C" int32_t shm_c_lrint(double p0) {
    const long long r = llrint(p0);
    return shm::toInt("lrint", r);
}
