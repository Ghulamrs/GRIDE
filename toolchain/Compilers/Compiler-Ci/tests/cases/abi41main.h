/* c90 1.41, the struct layout against the oracles: core() prints "name value" for every size, alignment and offset of
   abi41.h's types, and "name.bit first count" for every bit-field. Read after abi41.h, <stddef.h>, <stdio.h> and
   <string.h>, by abi41.c and by cpp11's tests\struct-alignment\abi.cpp.
   PROBE_WRAP: the alignment is measured as offsetof(struct { char c; T t; }, t) - C90 has no alignof - the wrappers
   under pack(16), so that they measure it whatever -Zp the file is built with. */
#define STR2(x) #x
#define STR(x) STR2(x)
#define ALCAT2(a) al_##a
#define ALCAT(a) ALCAT2(a)

#ifdef PROBE_WRAP
#pragma pack(push, 16)
#define T(x) typedef struct { char c; x t; } ALCAT(x);
#define O(x, m)
#define BF(x, m)
#include "abi41.list"
#undef T
#undef O
#undef BF
#pragma pack(pop)
#define ALIGNOF(x) offsetof(ALCAT(x), t)
#else
#define ALIGNOF(x) alignof(x)
#endif

#define T(x) V(STR(x) ".size", sizeof(x)) V(STR(x) ".align", ALIGNOF(x))
#define O(x, m) V(STR(x) "." #m, offsetof(x, m))
#define V(n, v) printf("%s %d\n", n, (int)(v));
/* where a bit-field lies: the first bit set by storing all ones in it (bit 0 the lowest of byte 0), and how many */
#define BF(x, m) { x v; unsigned char *p = (unsigned char *)&v; int k, first = -1, n = 0; \
    memset(&v, 0, sizeof v); v.m = -1; \
    for (k = 0; k < (int)sizeof v * 8; k++) if ((p[k / 8] >> (k % 8)) & 1) { if (first < 0) first = k; n++; } \
    printf("%s.%s.bit %d %d\n", STR(x), #m, first, n); }

static void core(void) {
#include "abi41.list"
}
