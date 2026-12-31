// tgmath.h - [depr.c.headers]: in C++ it includes <complex> and <cmath>, whose overloads are the
// type-generic math.
#ifndef _CXX1_TGMATH_H
#define _CXX1_TGMATH_H

// The library's layouts are fixed against the program's own struct member alignment (-Zp<n>, a #pragma pack before
// the #include), as Microsoft's headers fix theirs: a std::string is the same object in projects built with any value.
#pragma pack(push, 8)

#include <cmath>
#include <complex>

#pragma pack(pop)

#endif
