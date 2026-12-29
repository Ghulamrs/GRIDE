/* lp49b.c - the optimizer group's loop passes (Setup 1.10.49): what induction variables, strength reduction, trip
   counts and unrolling change - counted loops of 0 to 17 turns, every step and compare, signed and unsigned
   counters, indexes through short and char arrays, matrix indexing, a step that is an outer loop's counter, values
   used after the loop, floating sums whose order must stay - each printing what it computed. lp49b.expected is the
   output of c90's own walker at -O0: cl's build of this file is blocked by the antivirus on this machine. */
#include <stdio.h>
#include <string.h>

int ia[300], ib[300], ic[300];
short sa[300], sb[300];
unsigned char ub[300];
signed char sc[300];
double ma[256], mb[256], mc[256];
float fa[300], fb[300];
char flags[2000];

static void fill(void) {
    int i;
    for (i = 0; i < 300; i++) {
        ia[i] = (i * 53) % 101 - 50; ib[i] = i * 3 - 400; ic[i] = 0;
        sa[i] = (short)(i * 211 - 30000); sb[i] = (short)(7 - i * 13); ub[i] = (unsigned char)(i * 7 + 3); sc[i] = (signed char)(i * 5);
        fa[i] = (float)(i % 17) * 0.125f - 1.0f; fb[i] = (float)(i % 5) + 0.5f;
    }
    for (i = 0; i < 256; i++) { ma[i] = i / 7.0 - 3.0; mb[i] = 2.0 - i / 13.0; mc[i] = 0; }
}

/* constant turns, 0 to 17 */
static int c0(void) { int i, s = 1; for (i = 0; i < 0; i++) s += ia[i]; return s; }
static int c1(void) { int i, s = 1; for (i = 0; i < 1; i++) s += ia[i] * 3; return s; }
static int c2(void) { int i, s = 1; for (i = 5; i < 7; i++) s = s * 2 + ia[i]; return s; }
static int c7(void) { int i, s = 0; for (i = 0; i < 7; i++) s += ia[i] ^ i; return s; }
static int c16(void) { int i, s = 0; for (i = 0; i < 16; i++) s += sa[i] * sb[i]; return s; }
static int c17(void) { int i, s = 0; for (i = 0; i < 17; i++) s += sa[i] - sb[i]; return s; }
static int cdown(void) { int i, s = 0; for (i = 15; i >= 0; i--) s = s * 3 + (ia[i] & 7); return s; }
static int cby3(void) { int i, s = 0; for (i = 1; i <= 40; i += 3) s += ia[i]; return s + i; }
static unsigned cuns(void) { unsigned i, s = 0; for (i = 3; i < 12u; i++) s += ub[i] * i; return s; }
static int cne(void) { int i, s = 0; for (i = 0; i != 12; i += 2) s += ia[i] * ib[i]; return s; }
static int cwrap(void) { unsigned char c; int s = 0; for (c = 250; c != 2; c++) s = s * 3 + c; return s; }
static int cle(void) { int i, s = 0; for (i = -3; i <= 3; i++) s += i * ia[i + 3]; return s; }
static double cfsum(void) { int k; double s = 0; for (k = 0; k < 16; k++) s += ma[k] * mb[k * 16 + 3]; return s; }
static int cstore(void) { int i; for (i = 0; i < 9; i++) ic[i + 1] = ic[i] + ia[i]; return ic[9]; }
static int cexit(void) { int i, t = 0; for (i = 0; i < 5; i++) t = ia[i] + i * 100; return t * 10 + i; }
static int cnested(void) { int i, j, s = 0; for (i = 0; i < 4; i++) for (j = 0; j < 3; j++) s += ia[i * 3 + j] * (i + 1); return s; }

/* counts known only at run time */
static int rsum(int n) { int i, s = 0; for (i = 0; i < n; i++) s += ia[i]; return s; }
static int rdot(int n) { int i, s = 0; for (i = 0; i < n; i++) s += sa[i] * sb[i] >> 4; return s; }
static void rsaxpy(int n, float a) { int i; for (i = 0; i < n; i++) fb[i] = fb[i] * a + fa[i]; }
static unsigned rfrom(int lo, int hi) { int i; unsigned s = 0; for (i = lo; i < hi; i++) s = s * 5u + (unsigned)ia[i]; return s; }
static int rle(int lo, int hi) { int i, s = 0; for (i = lo; i <= hi; i++) s += ib[i] - i; return s; }
static unsigned rdown(int n) { int i; unsigned s = 0; for (i = n; i > 0; i--) s = s * 7u + (unsigned)ia[i]; return s; }
static int rdownge(int n) { int i, s = 0; for (i = n; i >= 3; i -= 2) s += ia[i] * i; return s; }
static int rby(int n, int k) { int i, s = 0; for (i = 0; i < n; i += 5) s += ia[i] + k; return s; }
static unsigned runs(unsigned n) { unsigned i, s = 0; for (i = 0; i < n; i++) s = s * 3u + ub[i]; return s; }
static unsigned runsdown(unsigned n) { unsigned i, s = 0; for (i = n; i > 0; i--) s += ub[i] * 2u + i; return s; }
static int rne(int n) { int i, s = 0; for (i = 0; i != n; i++) s += sc[i]; return s; }
static int rchar(int n) { int i, s = 0; for (i = 0; i < n; i++) s += sc[i] * ub[i]; return s; }
static int rexit(int n) { int i, last = 0, x = 0; for (i = 0; i < n; i++) { x = ia[i] * 2; last = x + i; } return last * 1000 + x + i; }
static int rcopy(int n) { int i; for (i = 0; i < n; i++) ic[i] = ia[i] + ib[i]; return ic[n > 0 ? n - 1 : 0]; }
static int roverlap(int n) { int i; for (i = 1; i < n; i++) ic[i] = ic[i - 1] * 3 + ia[i]; return ic[n - 1]; }
static int rptr(int *p, int n) { int i, s = 0; for (i = 0; i < n; i++) s += p[i] * (i + 1); return s; }
static int rsieve(int lim) { int i, j, n = 0; memset(flags, 1, sizeof flags);
    for (i = 2; i < lim; i++) if (flags[i]) { n++; for (j = i + i; j < lim; j += i) flags[j] = 0; } return n; }
static unsigned rmat(void) { int i, j, k; double s;
    for (i = 0; i < 16; i++) for (j = 0; j < 16; j++) { s = 0; for (k = 0; k < 16; k++) s += ma[i * 16 + k] * mb[k * 16 + j]; mc[i * 16 + j] = s; }
    return (unsigned)(int)(mc[37] * 100.0) + (unsigned)(int)(mc[200] * 10.0); }
static int rmat2(int n) { int i, j, k, s = 0;
    for (i = 0; i < n; i++) for (j = 0; j < n; j++) { int t = 0; for (k = 0; k < n; k++) t += ia[i * n + k] * ib[k * n + j]; s ^= t + j; } return s; }
static int rstride2d(int rows, int cols) { int r, c, s = 0; for (r = 0; r < rows; r++) for (c = 0; c < cols; c++) s += ia[r * 17 + c] - c; return s; }
static double rfsum(int n) { int i; double s = 0; for (i = 0; i < n; i++) s += fa[i] * 1e-3 + s * 1e-7; return s; }

int main(void) {
    int n;
    unsigned u = 0;
    fill();
    printf("const %d %d %d %d %d %d %d %d\n", c0(), c1(), c2(), c7(), c16(), c17(), cdown(), cby3());
    printf("const %u %d %d %d %.6f %d %d %d\n", cuns(), cne(), cwrap(), cle(), cfsum(), cstore(), cexit(), cnested());
    for (n = 0; n <= 9; n++) {
        rsaxpy(n * 3, 0.75f);
        printf("n=%d %d %d %u %d %u %d %d %u %u %d %d %d %d\n", n, rsum(n), rdot(n * 7), rfrom(n, 2 * n + 3), rle(n, n + 5),
               rdown(n), rdownge(n * 3), rby(n * 4, n), runs((unsigned)n * 5), runsdown((unsigned)n), rne(n * 2), rchar(n * 11),
               rexit(n), rcopy(n * 6));
        printf("   %d %d %d %d %.6f\n", roverlap(n + 2), rptr(ib + n, n * 2), rmat2(n), rstride2d(n, n + 1), rfsum(n * 9));
    }
    for (n = 0; n < 300; n += 13) u = u * 31u + (unsigned)(int)(fb[n] * 1000.0f) + (unsigned)ic[n];
    printf("fb/ic %u\n", u);
    printf("sieve %d %d %d %d\n", rsieve(2), rsieve(3), rsieve(100), rsieve(2000));
    printf("mat %u\n", rmat());
    return 0;
}
