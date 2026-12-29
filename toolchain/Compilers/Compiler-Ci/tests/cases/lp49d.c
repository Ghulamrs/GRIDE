/* lp49d.c - the optimizer group's widening of int counters to 64 bits on x86-64 (Setup 1.10.49): counters that
   index arrays directly, through sums, differences, products and shifts, counting up and down, from negative
   starts, with steps known only at run time, read as int inside and after the loop, compared against bounds near
   INT_MAX, and loops that must keep their 32-bit counter (short and unsigned ones, a wrapping unsigned index) - each
   printing what it computed. lp49d.expected is the output of c90's own walker at -O0: cl's build of this file is
   blocked by the antivirus on this machine. */
#include <stdio.h>
#include <limits.h>

static char flags[8200];
static int ia[600], ib[600];
static double da[600];
static long long big[64];

static unsigned hash(const int *p, int n) { int i; unsigned h = 2166136261u; for (i = 0; i < n; i++) h = (h ^ (unsigned)p[i]) * 16777619u; return h; }

static int sieve(int n) {
    int i, j, c = 0;
    for (i = 0; i < n; i++) flags[i] = 1;
    for (i = 2; i < n; i++)
        if (flags[i]) { c++; for (j = i + i; j < n; j += i) flags[j] = 0; }
    return c;
}
static int shifted(void) { int i, s = 0; for (i = 1; i < 590; i++) s += ia[i - 1] * 3 + ia[i + 1] - ib[2 * i / 2] + ia[(i << 0) + 4]; return s; }
static int stride(int k) { int i, s = 0; for (i = -k; i < 500 - k; i += 3) s += ib[i + k] ^ i; return s; }
static unsigned down(int n) { int i; unsigned s = 0; for (i = n - 1; i >= 0; i--) s = s * 7u + (unsigned)ia[i]; return s; }
static int downby(int n, int k) { int i, s = 0; for (i = n; i > -k; i -= k) s += ia[i + k] + i; return s; }
static int lastread(int n) { int i; for (i = 0; i < n; i++) if (ia[i] == 999) break; return i; }
static int liveout(int n) { int i, t = 0; for (i = 3; i <= n; i++) t += ia[i] & i; return t * 1000 + i; }
static double dsum(int n) { int i; double s = 0; for (i = 0; i < n; i++) s += da[i] * i; return s; }
static long long nearmax(void) {
    int i; long long s = 0;
    for (i = INT_MAX - 40; i < INT_MAX - 5; i++) s += big[i - (INT_MAX - 40)] + i;
    return s;
}
static long long nearmin(void) {
    int i; long long s = 0;
    for (i = INT_MIN + 30; i > INT_MIN + 2; i--) s += big[i - INT_MIN] - i;
    return s;
}
static int shortctr(void) { short i; int s = 0; for (i = 0; i < 300; i++) s += ia[i] - i; return s; }
static unsigned uctr(unsigned n) { unsigned i, s = 0; for (i = 0; i < n; i++) s += (unsigned)ib[i] * i; return s; }
static int wrapidx(void) { int i, s = 0; unsigned u = 4294967290u; for (i = 0; i < 20; i++) s += ia[(int)(u + (unsigned)i) + 10]; return s; }
static void fill(int n, int v) { int i; for (i = 0; i < n; i++) { ia[i] = (i * 37 + v) % 101 - 50; ib[i] = (i * 13) % 29 - v; da[i] = i * 0.25 - v; } }

int main(void) {
    int r;
    printf("sieve %d %d %d\n", sieve(8192), sieve(100), sieve(3));
    for (r = 0; r < 3; r++) {
        fill(600, r);
        printf("r=%d %d %d %u %d %d\n", r, shifted(), stride(r + 1), down(500), downby(400, r + 2), lastread(600));
        printf("    %d %.2f %d %u %d %u\n", liveout(r * 100 + 10), dsum(r * 50 + 7), shortctr(), uctr(500u - r), wrapidx(), hash(ia, 600));
    }
    for (r = 0; r < 64; r++) big[r] = (long long)r * r - 1000;
    printf("near %lld %lld\n", nearmax(), nearmin());
    printf("empty %d %u %d\n", liveout(1), down(0), downby(-5, 1));
    return 0;
}
