/* speed.ps1's C programs: the same source for c90, cpp11, Microsoft's cl and TI's cl6x, for Windows and the C6747.
   Each kernel works on global data, answers a checksum and is called through a volatile pointer, REP times on Windows,
   so no compiler can drop a call or fold two into one. A line for each: "name checksum time", the time the least of RUNS, in microseconds on Windows
   and in the C6747's cycles there. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#ifdef _WIN32
#ifdef __cplusplus
extern "C" {
#endif
int QueryPerformanceCounter(void *);
int QueryPerformanceFrequency(void *);
#ifdef __cplusplus
}
#endif
#define RUNS 25
#define REP 100
static double now(void) { unsigned int c[2], f[2]; QueryPerformanceCounter(c); QueryPerformanceFrequency(f);
    return (c[1] * 4294967296.0 + c[0]) * 1e6 / (f[1] * 4294967296.0 + f[0]); }
#else
extern cregister volatile unsigned int TSCL;       /* the C6747 counts its own cycles here, once it is written to */
#define RUNS 1
#define REP 1
static double now(void) { return (double)TSCL; }
#endif
#define N 1024
typedef unsigned int u32;
int ia[N], ib[N], stack_[64]; float fa[N], fb[N]; double ma[256], mb[256], mc[256]; unsigned char bytes[4096]; char text[2048];
u32 table[256]; char sieve_[8192]; short sa[N], sb[N];
unsigned char code[64];

static void reset(void) {
    u32 r = 1; int i, j;
    for (i = 0; i < 256; i++) { u32 c = (u32)i; for (j = 0; j < 8; j++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1; table[i] = c; }
    for (i = 0; i < N; i++) { r = r * 1103515245u + 12345u; ia[i] = (int)(r >> 12) & 0xffff; ib[i] = (int)(r >> 14) & 0xffff;
        sa[i] = (short)(r >> 16); sb[i] = (short)(r >> 9); fa[i] = (float)((r >> 8) & 1023) / 64.0f; fb[i] = (float)((r >> 4) & 511) / 32.0f - 4; }
    for (i = 0; i < 256; i++) { ma[i] = i / 7.0; mb[i] = 3.0 - i / 11.0; }
    for (i = 0; i < 4096; i++) bytes[i] = (unsigned char)(i * 31 + (i >> 5));
    for (i = 0; i < 2047; i++) text[i] = (char)('a' + (i * 7) % 26);
    text[2047] = 0;
}

u32 crc32_(void) { u32 c = 0xffffffffu; int i; for (i = 0; i < 4096; i++) c = table[(c ^ bytes[i]) & 0xff] ^ (c >> 8); return ~c; }
u32 dot16(void) { int i, s = 0; for (i = 0; i < N; i++) s += sa[i] * sb[i] >> 4; return (u32)s; }
u32 saxpy(void) { int i; for (i = 0; i < N; i++) fb[i] = fb[i] * 0.5f + fa[i]; return (u32)(fb[77] * 1000.0f); }
u32 matmul(void) { int i, j, k; double s;
    for (i = 0; i < 16; i++) for (j = 0; j < 16; j++) { s = 0; for (k = 0; k < 16; k++) s += ma[i * 16 + k] * mb[k * 16 + j]; mc[i * 16 + j] = s; }
    return (u32)(int)(mc[37] * 100.0); }
u32 absdiff(void) { int i; u32 s = 0; for (i = 0; i < N; i++) s += (u32)abs(ia[i] - ib[i]); return s; }
static int least(int a, int b) { return a < b ? a : b; }
static int most(int a, int b) { return a > b ? a : b; }
static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
u32 small_calls(void) { int i; u32 s = 0; for (i = 1; i < N; i++) s += (u32)(clamp(ia[i], 1000, 60000) + least(ia[i], ib[i]) - most(ia[i - 1], ib[i])); return s; }
u32 sieve(void) { int i, j, n = 0; memset(sieve_, 1, sizeof sieve_);
    for (i = 2; i < 8192; i++) if (sieve_[i]) { n++; for (j = i + i; j < 8192; j += i) sieve_[j] = 0; } return (u32)n; }
static void quick(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } }
    if (lo < j) quick(a, lo, j); if (i < hi) quick(a, i, hi); }
u32 quicksort(void) { static int w[N]; memcpy(w, ia, sizeof w); quick(w, 0, N - 1); return (u32)(w[0] * 3 + w[N / 2] * 5 + w[N - 1]); }
u32 text_scan(void) { int n = 0; const char *p; for (p = text; *p; p++) switch (*p) { case 'a': case 'e': case 'i': case 'o': case 'u': n++; break; case 'z': n += 2; } return (u32)n; }
/* a loop of bytecode: push, add, multiply, decrement-and-jump, halt */
u32 bytecode(void) { int pc, sp, left, op;
    static const unsigned char prog[] = { 1, 3, 1, 5, 3, 2, 1, 7, 3, 2, 4, 0, 5 };
    memcpy(code, prog, sizeof prog);
    pc = 0; sp = 1; left = 1000; stack_[0] = 1;
        for (;;) { op = code[pc++]; switch (op) {
            case 1: stack_[sp++] = code[pc++]; break;
            case 2: sp--; stack_[sp - 1] += stack_[sp]; break;
            case 3: stack_[0] = (int)((u32)stack_[0] * 31u + (u32)stack_[sp - 1]); break;
            case 4: pc = --left > 0 ? code[pc] : pc + 1; if (left > 0) sp = 1; break;
            default: return (u32)stack_[0]; } } }
u32 recursion(void);
static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
u32 recursion(void) { return (u32)fib(15); }
/* Vincenty's inverse formula on the WGS-84 ellipsoid: sin, cos, atan2, sqrt and fabs in a loop that converges */
static double distance(double lat1, double lon1, double lat2, double lon2) {
    const double a = 6378137.0, f = 1 / 298.257223563, b = (1 - f) * a, rad = 3.14159265358979323846 / 180;
    double L = (lon2 - lon1) * rad, U1 = atan((1 - f) * tan(lat1 * rad)), U2 = atan((1 - f) * tan(lat2 * rad));
    double sU1 = sin(U1), cU1 = cos(U1), sU2 = sin(U2), cU2 = cos(U2), lam = L, was, sl, cl, ss, cs, sigma, sa, c2a, c2m, C, u2, A, B;
    int turn = 0;
    do { sl = sin(lam); cl = cos(lam);
        ss = sqrt((cU2 * sl) * (cU2 * sl) + (cU1 * sU2 - sU1 * cU2 * cl) * (cU1 * sU2 - sU1 * cU2 * cl));
        if (ss == 0) return 0;
        cs = sU1 * sU2 + cU1 * cU2 * cl; sigma = atan2(ss, cs); sa = cU1 * cU2 * sl / ss; c2a = 1 - sa * sa;
        c2m = c2a != 0 ? cs - 2 * sU1 * sU2 / c2a : 0; C = f / 16 * c2a * (4 + f * (4 - 3 * c2a)); was = lam;
        lam = L + (1 - C) * f * sa * (sigma + C * ss * (c2m + C * cs * (-1 + 2 * c2m * c2m)));
    } while (fabs(lam - was) > 1e-12 && ++turn < 100);
    u2 = c2a * (a * a - b * b) / (b * b); A = 1 + u2 / 16384 * (4096 + u2 * (-768 + u2 * (320 - 175 * u2)));
    B = u2 / 1024 * (256 + u2 * (-128 + u2 * (74 - 47 * u2)));
    return b * A * (sigma - B * ss * (c2m + B / 4 * (cs * (-1 + 2 * c2m * c2m) - B / 6 * c2m * (-3 + 4 * ss * ss) * (-3 + 4 * c2m * c2m)))); }
u32 vincenty(void) { int i; double s = 0; for (i = 0; i < 8; i++) s += distance(10 + i * 5, 20 + i * 9, 60 - i * 7, 100 + i * 3); return (u32)(s / 8); }
/* the arithmetic of doubles alone: roots and absolute values, no library's sine */
u32 roots(void) { int i; double s = 0; for (i = 1; i < 256; i++) s += sqrt(fabs(ma[i] * mb[i])) - fabs(ma[i] - mb[i]); return (u32)(int)s; }

typedef u32 (*Kernel)(void);
static const struct { const char *name; Kernel run; } kernels[] = { { "crc32", crc32_ }, { "dot16", dot16 }, { "saxpy", saxpy }, { "matmul", matmul },
    { "roots", roots }, { "vincenty", vincenty }, { "absdiff", absdiff }, { "small_calls", small_calls }, { "sieve", sieve }, { "quicksort", quicksort },
    { "text_scan", text_scan }, { "bytecode", bytecode }, { "recursion", recursion } };
int main(void) {
    int i, r;
#ifndef _WIN32
    TSCL = 0;
#endif
    for (i = 0; i < (int)(sizeof kernels / sizeof kernels[0]); i++) {
        volatile Kernel run = kernels[i].run; double best = 0; u32 sum = 0;
        for (r = 0; r < RUNS; r++) { double t; int k; reset(); t = now(); for (k = 0; k < REP; k++) sum += run(); t = now() - t; if (r == 0 || t < best) best = t; }
        printf("%s %u %.1f\n", kernels[i].name, sum, best);
    }
    return 0;
}
