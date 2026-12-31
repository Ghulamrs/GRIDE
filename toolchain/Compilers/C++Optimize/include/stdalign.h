// stdalign.h - [depr.c.headers] by way of C11: alignas and alignof are keywords in C++, so only
// the macros that say so.
#ifndef _CXX1_STDALIGN_H
#define _CXX1_STDALIGN_H

// The library's layouts are fixed against the program's own struct member alignment (-Zp<n>, a #pragma pack before
// the #include), as Microsoft's headers fix theirs: a std::string is the same object in projects built with any value.
#pragma pack(push, 8)

#define __alignas_is_defined 1
#define __alignof_is_defined 1

#pragma pack(pop)

#endif
