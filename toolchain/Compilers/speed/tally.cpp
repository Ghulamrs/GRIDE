// The one C++ file of the project: with it, the block gives kernels.c to cpp11 as C++ (one compiler to a project).
#include <stdio.h>
class Tally {
public:
    Tally() { printf("combined: kernels.c compiled as C++ beside tally.cpp\n"); }
};
static Tally tally;
