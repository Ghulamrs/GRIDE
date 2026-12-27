// shm_c_strcoll.cpp - strcoll for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <string.h>

extern "C" int32_t shm_c_strcoll(const ShmArray *p0, const ShmArray *p1) {
    const shm::CText a0(p0);
    const shm::CText a1(p1);
    const int r = strcoll(a0, a1);
    return r;
}
