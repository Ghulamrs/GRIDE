/* c90 1.41, the struct layout against the oracles (docs\reviews\struct-alignment-study-2026-12-31.md): the study's
   probe set in C90, read by every compiler it was run through - natural layout (whatever -Zp or /Zp the command line
   gave), bit-fields, then the pragma forms: pack(1) to pack(16) and pack(), push and pop, a pragma inside a body,
   bit-fields in unions. Read by abi41.c and by cpp11's tests\struct-alignment\abi.cpp.
   PROBE_LL: long long is read. PROBE_NO_PACK: nothing packed below 8 (the C6747). */

typedef struct { char c; double d; short s; int i; } N1;
typedef struct { char c; short s; char d; int i; char e; } N2;
typedef struct { char a; long l; char b; } N3;
typedef struct { char c; long double ld; char e; } N4;
typedef struct { char c; void *p; char d; } N5;
typedef struct { char c; float f; char d; } N6;
typedef struct { char c; N1 n; char d; } N7;
typedef struct { char c; N2 a[3]; char d; } N8;
typedef union { char c[9]; double d; int i; } NU;
typedef struct { char c; NU u; char d; } N9;
typedef struct { char c[3]; short s; char e[5]; int i; } N10;
typedef struct { int i; char c; } N12;
typedef struct { double d; char c; } N13;
typedef struct { short s; char c; } N14;
typedef struct { char x; char y; char z; } NC;
typedef struct { char a; NC t; short s; } N15;
typedef enum { NE_A, NE_B } NE;
typedef struct { char c; NE e; char d; } N16;
typedef struct { char c; int (*f)(void); } N17;
typedef struct { char c; short m[2][3]; double d[2]; } N18;
typedef union { char c; short s; } NU2;
typedef struct { NU2 u; char t; } N19;
#ifdef PROBE_LL
typedef struct { char c; long long ll; char d; } N11;
typedef union { char c[5]; long long ll; } NUL;
#endif

/* bit-fields */
typedef struct { unsigned a : 3; unsigned b : 5; unsigned c : 26; char z; } B1;
typedef struct { char c; unsigned a : 6; unsigned b : 6; int i; } B2;
typedef struct { char a : 4; int b : 4; char c : 4; char z; } B3;
typedef struct { char a; int : 0; char b; } B4;
typedef struct { unsigned a : 4; unsigned : 0; unsigned b : 4; char z; } B5;
typedef struct { short a : 4; int b : 4; char z; } B6;
typedef struct { unsigned char a : 4; unsigned char b : 5; char z; } B7;
typedef struct { int a : 31; int b : 2; char z; } B8;
typedef struct { char c; int b : 4; char z; } B9;
typedef struct { int b : 4; char c; } B10;
typedef struct { unsigned a : 17; unsigned b : 17; char z; } B12;
typedef struct { unsigned short a : 9; unsigned short b : 9; unsigned char c : 3; char z; } B13;
typedef union { int a : 3; char c; } B15;
typedef union { char a : 3; } B16;
typedef struct { char a; short : 0; char b; } B17;
typedef struct { char a : 1; int : 0; char b; } B18;
typedef struct { int a : 1; char : 0; int b : 1; char z; } B19;
typedef struct { int : 0; char b; } B20;
typedef struct { char c; unsigned : 3; char d; } B21;
typedef struct { short s; unsigned a : 4; short t; unsigned b : 4; char z; } B22;
typedef struct { unsigned a : 1; unsigned short b : 1; unsigned c : 1; char z; } B23;
typedef struct { unsigned a : 4; signed b : 4; int c : 4; char z; } B24;
typedef struct { unsigned char a : 3; char c; unsigned char b : 3; char z; } B25;
#ifdef PROBE_LL
typedef struct { long long a : 4; int b : 4; char z; } B11;
typedef struct { char c; long long b : 60; char z; } B14;
typedef struct { int a : 4; long long b : 40; char z; } B26;
typedef struct { char a; long long : 0; char b; } B27;
#endif

#ifndef PROBE_NO_PACK
#define PKCAT2(a, b) a##_##b
#define PKCAT(a, b) PKCAT2(a, b)
#define PK(x) PKCAT(x, PKN)

#pragma pack(1)
#define PKN 1
#include "abi41pack.h"
#undef PKN
#pragma pack(2)
#define PKN 2
#include "abi41pack.h"
#undef PKN
#pragma pack(4)
#define PKN 4
#include "abi41pack.h"
#undef PKN
#pragma pack(8)
#define PKN 8
#include "abi41pack.h"
#undef PKN
#pragma pack(16)
#define PKN 16
#include "abi41pack.h"
#undef PKN
#pragma pack()
#define PKN 0
#include "abi41pack.h"
#undef PKN

/* a natural struct holding packed ones */
typedef struct { char c; A_1 a; int i; A_2 b; char e; } Q1;

/* push and pop, with and without identifiers */
#pragma pack(push, 1)
typedef struct { char c; int i; } R1;
#pragma pack(push, outer, 2)
typedef struct { char c; int i; } R2;
#pragma pack(push)
#pragma pack(4)
typedef struct { char c; double d; } R3;
#pragma pack(push, inner)
#pragma pack(1)
#pragma pack(pop, outer)
typedef struct { char c; int i; double d; } R4;   /* outer's pop: back to what was before it, 1 */
#pragma pack(pop)
typedef struct { char c; int i; double d; } R5;   /* back to the command line's */
#pragma pack(push, 2)
#pragma pack()
typedef struct { char c; int i; double d; } R6;   /* pack() inside a push: the command line's */
#pragma pack(pop)
typedef struct { char c; int i; double d; } R7;

/* a pragma inside a struct's body */
typedef struct { char c;
#pragma pack(1)
                 int i; double d; } R8;
#pragma pack()
#pragma pack(1)
typedef struct { char c;
#pragma pack()
                 int i; double d; } R9;
#pragma pack()
/* a struct inside a struct, the pragma between their heads */
#pragma pack(1)
typedef struct { char c;
#pragma pack()
                 struct R10in { char e; int j; } in; int i; } R10;
/* a pragma in the middle of a body, a member before it that the packing would move */
typedef struct { char c; int i;
#pragma pack(1)
                 char e; double d; } R11;
#pragma pack()
#pragma pack(1)
typedef struct { char c; int i;
#pragma pack()
                 char e; double d; } R12;
/* bit-fields in unions, packed */
#pragma pack(1)
typedef union { int a : 3; char c; } BV2;
typedef union { short a : 3; char c; } BV4;
typedef struct { char c; BV2 u; char e; } BV5;
typedef union { int a : 3; int b : 9; short c : 2; } BV6;
typedef union { char c[7]; int a : 3; } BV7;
typedef struct { int a : 3; } BW1;
typedef struct { char c; int a : 3; } BW2;
#pragma pack(2)
typedef union { int a : 3; char c; } BX2;
typedef union { char c[7]; int a : 3; } BX7;
#pragma pack()
#endif
/* bit-fields in unions */
typedef union { int a : 3; } BU1;
typedef union { int a : 3; char c; } BU2;
typedef union { int a : 3; int b; } BU3;
typedef union { short a : 3; char c[3]; } BU4;
typedef struct { char c; BU2 u; char e; } BU5;
typedef union { int a : 3; int b : 9; short c : 2; } BU6;
typedef union { char c[7]; int a : 3; } BU7;
typedef union { char a : 3; int : 0; } BU8;
typedef union { char c; int : 5; } BU9;
