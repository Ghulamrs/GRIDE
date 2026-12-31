// complex.h - [depr.c.headers]: in C++ it includes <complex> (C99's _Complex is not C++).
#ifndef _CXX1_COMPLEX_H
#define _CXX1_COMPLEX_H

// The library's layouts are fixed against the program's own struct member alignment (-Zp<n>, a #pragma pack before
// the #include), as Microsoft's headers fix theirs: a std::string is the same object in projects built with any value.
#pragma pack(push, 8)

#include <complex>

#pragma pack(pop)

#endif
