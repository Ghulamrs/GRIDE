/* c90 1.34, the C6747 at -O1 and -O2: a call of sqrt goes to the unit's own root (a seed from a table, three
   steps, the answer settled in whole numbers), which must give the library's double for every double: here the
   library is called through a pointer the compiler cannot see through, and the two are compared bit for bit -
   powers of four and their neighbours, perfect squares, the ends of the seed table's steps, the ends of the
   range, zero, the denormals, infinity, a negative and a NaN (those go on to the library), and numbers at
   random. The sum of every answer's words is printed too, so that a run on another machine holds them all. */
#include <stdio.h>
#include <math.h>
#include <string.h>

static double (*volatile library)(double) = sqrt;
static unsigned seed = 2463534242u;
static unsigned rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static double make(unsigned hi, unsigned lo) { double d; unsigned w[2]; w[0] = lo; w[1] = hi; memcpy(&d, w, 8); return d; }
static unsigned high(double d) { unsigned w[2]; memcpy(w, &d, 8); return w[1]; }
static unsigned low(double d) { unsigned w[2]; memcpy(w, &d, 8); return w[0]; }
static int count, wrong; static unsigned sum;
static void one(double v) { double a = sqrt(v), b = library(v);
    count++; sum = sum * 31u + high(a); sum = sum * 31u + low(a);
    if (high(a) != high(b) || low(a) != low(b)) { if (wrong++ < 8) printf("differ at %08x %08x: %08x %08x, the library %08x %08x\n", high(v), low(v), high(a), low(a), high(b), low(b)); } }
static double hyp(double a, double b) { return sqrt(a * a + b * b); }                  /* a call among other work */
static double twice(double a) { return sqrt(sqrt(a)) + sqrt(a + 1.0); }                /* its value kept over the next */

int main(void) {
    static const double fixed[] = { 1.0, 2.0, 3.0, 4.0, 16.0, 64.0, 0.25, 0.5, 0.0625, 9.0, 100.0, 144.0, 2.25, 1e10, 123456789.0, 1e-300, 1e300,
        2.2250738585072014e-308, 1.7976931348623157e308, 1.0000000000000002, 1.0000000000000004, 0.99999999999999989, 3.9999999999999996, 1.9999999999999998,
        2.0000000000000004, 4.0000000000000009, 0.0, 4.9406564584124654e-324, 2.2250738585072009e-308, 1e-310 };
    int i; unsigned k; double r;
    for (i = 0; i < (int)(sizeof fixed / sizeof fixed[0]); i++) one(fixed[i]);
    printf("fixed: %d values, %d differ, sum %u\n", count, wrong, sum);
    for (k = 1; k < 1200u; k++) one((double)k * (double)k);                             /* squares: the root is exact */
    for (k = 1; k < 600u; k++) one((double)(k * k) / 4096.0);
    for (k = 1; k < 400u; k++) { one((double)k * (double)k + 1.0); one((double)k * (double)k - 1.0); }
    printf("squares: %d values, %d differ, sum %u\n", count, wrong, sum);
    for (i = 0; i < 128; i++) { unsigned hi = 0x3FF00000u + ((unsigned)i << 14);         /* the ends of the table's steps, one and two places either side */
        one(make(hi, 0u)); one(make(hi, 1u)); one(make(hi, 2u)); one(make(hi - 1u, 0xFFFFFFFFu)); one(make(hi - 1u, 0xFFFFFFFEu)); }
    for (i = -30; i <= 30; i++) { double p = 1.0; int j; unsigned hi, lo;                /* powers of two and their neighbours */
        for (j = 0; j < (i < 0 ? -i : i); j++) p = i < 0 ? p * 0.5 : p * 2.0;
        hi = high(p); lo = low(p); one(p); one(make(hi, lo + 1u)); one(make(hi, lo + 3u)); one(make(hi - 1u, 0xFFFFFFFFu)); one(make(hi - 1u, 0xFFFFFFFDu)); }
    printf("edges: %d values, %d differ, sum %u\n", count, wrong, sum);
    for (i = 0; i < 4000; i++) { unsigned hi = rnd(), lo = rnd();
        if (i % 4 == 0) hi = 0x3FF00000u + (hi & 0x003FFFFFu);                          /* 1 to 8 */
        else if (i % 4 == 1) hi &= 0x7FFFFFFFu;                                         /* any exponent: a NaN or an infinity now and then */
        else if (i % 4 == 2) { hi = 0x40000000u + (hi & 0x00FFFFFFu); lo = 0u; }        /* few bits */
        else hi = (hi & 0x000FFFFFu) | (0x3FE00000u + ((hi >> 20 & 7u) << 20));
        if ((hi & 0x7FF00000u) == 0x7FF00000u && ((hi & 0x000FFFFFu) != 0u || lo != 0u)) continue;      /* a NaN's bits are the library's own */
        one(make(hi, lo)); }
    printf("random: %d values, %d differ, sum %u\n", count, wrong, sum);
    r = sqrt(make(0x7FF00000u, 0u)); printf("infinity %08x %08x\n", high(r), low(r));
    r = sqrt(-1.0); printf("a negative: %s\n", r != r ? "not a number" : "a number");
    r = sqrt(make(0x7FF80000u, 0u)); printf("a NaN: %s\n", r != r ? "not a number" : "a number");
    r = hyp(3.0, 4.0); printf("%08x %08x\n", high(r), low(r));
    r = hyp(1e200, 1e200); printf("%08x %08x\n", high(r), low(r));
    r = twice(16.0); printf("%08x %08x\n", high(r), low(r));
    r = twice(2.0); printf("%08x %08x\n", high(r), low(r));
    { float f = 2.0f; int n = 10; r = sqrt(f) + sqrt(n) + sqrt(81); printf("%08x %08x\n", high(r), low(r)); }      /* arguments made doubles */
    return 0;
}
