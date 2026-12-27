// shm_c_perror.cpp - perror for Shalimar (docs\Runtime_Design.md 14.3).
#include "../Borrow.h"

#include <stdio.h>

extern "C" void shm_c_perror(const ShmArray *p0) {
    const shm::CText a0(p0);
    perror(a0);
}
