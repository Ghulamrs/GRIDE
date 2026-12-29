/* lp49c.c - the optimizer group's loop shaping for a pipeliner (Setup 1.10.49): loop nests that unroll-and-jam
   takes and ones it must leave (an odd outer count, a store the inner loop reads, a sum carried across the outer
   loop, a call), inner loops of more than 16 turns, and one-block loops unrolled at run time by 2 and 4 with every
   remainder - each printing what it computed. lp49c.expected is the output of c90's own walker at -O0: cl's build
   of this file is blocked by the antivirus on this machine. */
#include <stdio.h>

double ma[1024], mb[1024], mc[1024];
int ia[1024], ib[1024], ic[1024];
float fa[512], fb[512];

static void fill(void) {
    int i;
    for (i = 0; i < 1024; i++) {
        ma[i] = (i % 37) * 0.5 - 4.0; mb[i] = 1.5 - (i % 23) * 0.25; mc[i] = 0;
        ia[i] = (i * 29) % 61 - 30; ib[i] = (i * 17) % 43 - 21; ic[i] = 0;
    }
    for (i = 0; i < 512; i++) { fa[i] = (float)(i % 11) * 0.5f - 2.0f; fb[i] = (float)(i % 7) * 0.25f; }
}

static unsigned sum_d(const double *p, int n) { int i; double s = 0; for (i = 0; i < n; i++) s += p[i] * (i % 5 + 1); return (unsigned)(int)(s * 16.0); }
static unsigned sum_i(const int *p, int n) { int i; unsigned s = 0; for (i = 0; i < n; i++) s = s * 31u + (unsigned)p[i]; return s; }

/* jammed: 32 x 32 doubles, the j loop by U */
static void mm32(void) { int i, j, k; double s;
    for (i = 0; i < 32; i++) for (j = 0; j < 32; j++) { s = 0; for (k = 0; k < 32; k++) s += ma[i * 32 + k] * mb[k * 32 + j]; mc[i * 32 + j] = s; } }
/* jammed: integers, 20 turns inside, 12 outside */
static void mmi(void) { int i, j, k, t;
    for (i = 0; i < 6; i++) for (j = 0; j < 12; j++) { t = j; for (k = 0; k < 20; k++) t += ia[i * 20 + k] * ib[k * 12 + j]; ic[i * 12 + j] = t - i; } }
/* not jammed: an odd outer count (15) */
static void odd(void) { int j, k; double s;
    for (j = 0; j < 15; j++) { s = 1; for (k = 0; k < 24; k++) s += ma[k * 15 + j] * 0.5; mc[700 + j] = s; } }
/* not jammed: the inner loop reads what the outer loop stores */
static void reads_own(void) { int j, k; int t;
    for (j = 1; j < 33; j++) { t = 0; for (k = 0; k < 18; k++) t += (ic[j - 1 + k * 0] & 255) + ia[k]; ic[j] = t; } }
/* not jammed: a sum carried across the outer loop */
static unsigned carried(void) { int j, k; unsigned c = 0;
    for (j = 0; j < 16; j++) { int t = 0; for (k = 0; k < 20; k++) t += ia[j * 20 + k]; c = c * 3u + (unsigned)t; } return c; }
/* not jammed: a call in the outer loop */
static int called(void) { int j, k, c = 0;
    for (j = 0; j < 8; j++) { int t = 0; for (k = 0; k < 20; k++) t += ib[j + k]; ic[900 + j] = t; c += (int)sum_i(ic + 900, j + 1) & 7; } return c; }
/* a float update, unrolled at run time */
static void saxpy(int n, float a) { int i; for (i = 0; i < n; i++) fb[i] = fb[i] * a + fa[i]; }
/* the count from a variable step */
static int stepped(int n, int k) { int i, s = 0; for (i = k; i < n; i += k) s += ia[i] - i; return s; }
/* a count a power of two and one that is not */
static int pow2(void) { int i, s = 0; for (i = 0; i < 64; i++) s += ia[i] * ib[i]; return s; }
static int odd37(void) { int i, s = 0; for (i = 0; i < 37; i++) s += ia[i] ^ ib[i + 1]; return s; }
static int down(int n) { int i, s = 0; for (i = n; i >= 0; i -= 3) s += ia[i] * 2 - i; return s; }

int main(void) {
    int n;
    fill();
    mm32();
    printf("mm32 %u %.4f %.4f\n", sum_d(mc, 1024), mc[37], mc[1000]);
    mmi();
    printf("mmi %u %d %d\n", sum_i(ic, 72), ic[5], ic[71]);
    odd();
    printf("odd %u\n", sum_d(mc + 700, 15));
    reads_own();
    printf("own %u %d\n", sum_i(ic, 33), ic[32]);
    printf("carried %u called %d\n", carried(), called());
    for (n = 0; n <= 11; n++) {
        saxpy(n * 3 + 1, 0.5f);
        printf("n=%d %d %d %d\n", n, stepped(200, n + 1), stepped(n * 9, 2), down(n * 5));
    }
    printf("fb %u\n", sum_d(mb, 0) + (unsigned)(int)(fb[0] * 100) + (unsigned)(int)(fb[33] * 100));
    printf("pow2 %d odd37 %d\n", pow2(), odd37());
    return 0;
}
