// shm_c_atof.cpp - atof for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <stdlib.h>

extern "C" double shm_c_atof(const ShmArray *p0) {
    const shm::CText a0(p0);
    const double r = atof(a0);
    return r;
}
