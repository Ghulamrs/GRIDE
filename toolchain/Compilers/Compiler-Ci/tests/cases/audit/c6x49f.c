/* c90 1.34, the C6747 at -O2: a loop whose turns the text before it says. The pipeliner then counts its rounds
   as a number - no guard - picks the round that leaves the loop as written no turns where one does, falls into
   that loop untested where turns are left, and takes it out where none are. Every count from 0 to 40 and a few
   long ones, counters that start elsewhere, a bound in a variable set just before, and loops whose count is not
   known at all beside them. */
#include <stdio.h>

#define M 2100
int a[M]; short h[M]; float f[M]; unsigned char u[M];

static void fill(void) { int i; unsigned s = 2463534242u;
    for (i = 0; i < M; i++) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; a[i] = (int)(s % 2001u) - 1000; h[i] = (short)((s >> 8) % 601u - 300);
        f[i] = (float)((int)((s >> 4) % 4001u) - 2000) * 0.125f; u[i] = (unsigned char)(s >> 16); } }

#define SUM(name, n) static int name(void) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * 3 + h[i]; return s; }
SUM(s0, 0) SUM(s1, 1) SUM(s2, 2) SUM(s3, 3) SUM(s4, 4) SUM(s5, 5) SUM(s6, 6) SUM(s7, 7) SUM(s8, 8) SUM(s9, 9)
SUM(s10, 10) SUM(s11, 11) SUM(s12, 12) SUM(s13, 13) SUM(s14, 14) SUM(s15, 15) SUM(s16, 16) SUM(s17, 17) SUM(s18, 18) SUM(s19, 19)
SUM(s20, 20) SUM(s21, 21) SUM(s22, 22) SUM(s23, 23) SUM(s24, 24) SUM(s25, 25) SUM(s26, 26) SUM(s27, 27) SUM(s28, 28) SUM(s29, 29)
SUM(s30, 30) SUM(s31, 31) SUM(s32, 32) SUM(s33, 33) SUM(s34, 34) SUM(s35, 35) SUM(s36, 36) SUM(s37, 37) SUM(s38, 38) SUM(s39, 39)
SUM(s40, 40) SUM(s1023, 1023) SUM(s1024, 1024) SUM(s1025, 1025) SUM(s2047, 2047) SUM(s2100, 2100)

#define DOT(name, from, to) static int name(void) { int i, s = 0; for (i = from; i < to; i++) s += h[i] * h[i + 1] >> 3; return s; }
DOT(d0, 0, 1024) DOT(d1, 1, 1024) DOT(d2, 7, 1000) DOT(d3, 100, 117) DOT(d4, 5, 5) DOT(d5, 9, 3) DOT(d6, -0, 61) DOT(d7, 1000, 2099)

#define AXPY(name, n) static int name(void) { int i; for (i = 0; i < n; i++) f[i] = f[i] * 0.5f + f[i + n]; return (int)(f[0] * 8.0f) + (int)(f[n - 1] * 8.0f) + (int)(f[n / 2] * 8.0f); }
AXPY(x1, 64) AXPY(x2, 63) AXPY(x3, 65) AXPY(x4, 100) AXPY(x5, 12)

#define UPTO(name, n) static int name(void) { int i, s = 0; for (i = 0; i <= n; i++) s += u[i] ^ i; return s; }
UPTO(t1, 0) UPTO(t2, 1) UPTO(t3, 30) UPTO(t4, 31) UPTO(t5, 255) UPTO(t6, 1000)

#define DOWN(name, n) static int name(void) { int i, s = 0; for (i = n; i > 0; i--) s += a[i] - u[i]; return s; }
DOWN(w1, 1) DOWN(w2, 24) DOWN(w3, 25) DOWN(w4, 1024)

static int bound(int which) { int i, n, s = 0; n = 96; if (which) n = 97; for (i = 0; i < n; i++) s += a[i] + h[i]; return s; }   /* two numbers come to the loop */
static int open(int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * 3 + h[i]; return s; }                                    /* the count is not known */
static int two(void) { int i, s = 0; for (i = 0; i < 48; i++) s += a[i]; for (i = 0; i < 50; i++) s -= h[i]; for (i = 3; i < 51; i++) s += u[i]; return s; }

int main(void) {
    static int (*const sums[])(void) = { s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15, s16, s17, s18, s19, s20, s21, s22, s23, s24,
        s25, s26, s27, s28, s29, s30, s31, s32, s33, s34, s35, s36, s37, s38, s39, s40, s1023, s1024, s1025, s2047, s2100 };
    unsigned k, x = 0;
    fill();
    for (k = 0; k < sizeof sums / sizeof sums[0]; k++) { int v = sums[k](); x = x * 31u + (unsigned)v; if (k < 8 || k > 40) printf("%d ", v); }
    printf("\nsums %u\n", x);
    printf("dot %d %d %d %d %d %d %d %d\n", d0(), d1(), d2(), d3(), d4(), d5(), d6(), d7());
    { int p = x1(), q = x2(), r = x3(), s = x4(), t = x5(); printf("axpy %d %d %d %d %d\n", p, q, r, s, t); }
    printf("upto %d %d %d %d %d %d\n", t1(), t2(), t3(), t4(), t5(), t6());
    printf("down %d %d %d %d\n", w1(), w2(), w3(), w4());
    printf("bound %d %d open %d %d %d %d two %d\n", bound(0), bound(1), open(0), open(1), open(96), open(1024), two());
    return 0;
}
