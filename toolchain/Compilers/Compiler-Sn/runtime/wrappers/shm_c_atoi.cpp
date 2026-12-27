// shm_c_atoi.cpp - atoi for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <stdlib.h>

extern "C" int32_t shm_c_atoi(const ShmArray *p0) {
    const shm::CText a0(p0);
    const long long r = atoll(a0);
    return shm::toInt("atoi", r);
}
