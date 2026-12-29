/* ir49b: what the optimizer group's scalar passes change (c90, Setup 1.10.49) - constants to fold and propagate,
   branches on them, min/max/abs/clamp as phis, leaves and functions called once to put in place, repeated
   expressions, dead stores and values, dense and sparse switches, tail recursion with and without an accumulator,
   conditions known on a path. Each as cl prints it, before and after the passes.
   ir49b.expected: cl /Od's program printed it once (2026-12-24); the antivirus on this machine then removed and
   blocked further cl builds of it, so the file was written from c90 -O0's output, which matched cl's line for line. */
#include <stdio.h>

#define N 64

int data[N];
static int hist[8];

static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { if (a > b) return a; return b; }
static int iabs(int a) { return a < 0 ? -a : a; }
static int clamp(int v, int lo, int hi) { return imin(imax(v, lo), hi); }
static unsigned umax(unsigned a, unsigned b) { return a >= b ? a : b; }
static double dmin(double a, double b) { return a < b ? a : b; }

static int once(int x) {            /* called from one place: put in place whatever its size */
    int r = 0, k;
    for (k = 0; k < 4; k++) r += (x >> k) & 3;
    if (r > 5) r -= 5; else r += 2;
    return r * x;
}

static int folding(int x) {
    int a = 6 * 7, b = a - 2, c;
    int dead = x * 99;               /* never used */
    c = (b << 1) / 4 + (x & 0xff) + (x | 0) + (x ^ 0) + x * 1 + x * 0 + (x - x);
    if (a == 42) c += 1000; else c -= 1000;
    if (b > 100) c = -c;             /* never */
    (void)dead;
    return c + (unsigned char)x + (x & 255) + ((x << 8) >> 8);
}

static int cse(int a, int b, int *p) {
    int u = a * b + 7, v = a * b + 7, w;
    int s = p[a & 3] + p[a & 3];
    w = (a + b) * (a + b) - (b + a);
    return u + v + w + s;
}

static int sw(int v) {
    switch (v) {
    case 0: return 11;
    case 1: return 13;
    case 2: return 17;
    case 3: return 19;
    case 4: return 23;
    case 5: return 29;
    case 6: return 31;
    case 7: return 37;
    }
    return -1;
}

static int sparse(int v) {
    switch (v) {
    case -1000: return 1;
    case 7: return 2;
    case 300: return 3;
    case 65536: return 4;
    case 1 << 20: return 5;
    default: return 0;
    }
}

static int bits(int v) {
    switch (v) {
    case 1: case 3: case 5: case 7: case 11: case 13: return 1;
    case 2: case 4: case 8: case 16: return 2;
    default: return 3;
    }
}

static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static long fact(int n) { if (n <= 1) return 1; return n * fact(n - 1); }
static int gcd(int a, int b) { if (b == 0) return a; return gcd(b, a % b); }
static int sumto(int n, int acc) { if (n == 0) return acc; return sumto(n - 1, acc + n); }
static int count(const int *p, int n) { return n == 0 ? 0 : (*p > 0) + count(p + 1, n - 1); }

static int thread(int a) {
    int flag = a > 10, r = 0;
    if (flag) r += 1;
    if (a > 20) r += 2;
    if (flag) r += 4; else r += 8;
    if (!flag && a < 0) r += 16;
    return r;
}

static int loopy(const int *p, int n) {
    int i, s = 0, m = p[0], k = 3;
    for (i = 0; i < n; i++) {
        int t = p[i] * k + (n - 1);
        s += t;
        m = imax(m, p[i]);
        hist[p[i] & 7]++;
    }
    return s + m;
}

static double fsel(double x) {
    double y = x < 0 ? -x : x;
    return dmin(y, 2.5) + (x > 1.0 ? 1.0 : x);
}

int main(void) {
    int i, s = 0;
    for (i = 0; i < N; i++) data[i] = (i * 37 + 11) % 101 - 50;
    for (i = 0; i < N; i++) s += clamp(data[i], -20, 20) + iabs(data[i]) + imin(data[i], i);
    printf("select %d %u %.2f\n", s, umax(3u, 4000000000u), dmin(1.5, -2.0));
    printf("once %d %d\n", once(13), folding(-77) + folding(300));
    printf("cse %d\n", cse(5, 9, data) + cse(-3, 4, data + 10));
    for (i = -2; i < 10; i++) printf("%d/%d/%d ", sw(i), sparse(i * 150 - 1000 + (i == 9 ? 600 : 0)), bits(i + 4));
    printf("\n");
    printf("%d %d %d %d\n", sparse(65536), sparse(1 << 20), sparse(7), sparse(-1000));
    printf("rec %d %ld %d %d %d\n", fib(20), fact(12), gcd(1071, 462), sumto(1000, 0), count(data, N));
    for (i = -5; i < 30; i += 7) printf("%d ", thread(i));
    printf("\n");
    printf("loopy %d", loopy(data, N));
    for (i = 0; i < 8; i++) printf(" %d", hist[i]);
    printf("\n");
    printf("fsel %.3f %.3f %.3f\n", fsel(-3.0), fsel(0.5), fsel(1.75));
    return 0;
}
