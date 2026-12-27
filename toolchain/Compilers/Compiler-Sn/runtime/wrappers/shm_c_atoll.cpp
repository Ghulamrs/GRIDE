// shm_c_atoll.cpp - atoll for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <stdlib.h>

extern "C" int32_t shm_c_atoll(const ShmArray *p0) {
    const shm::CText a0(p0);
    const long long r = static_cast<long long>(atoll(a0));
    return shm::toInt("atoll", r);
}
