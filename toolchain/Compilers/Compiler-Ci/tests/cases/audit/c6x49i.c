/* c90 1.34, the C6747 at -O2 from the IR: a loop whose turn is long - an inner loop written out, sixteen products
   and their sum - is pipelined with its registers named after the schedule: the values of a turn go round the
   interval on the names that are free at their cycles, the loads walk pointers of the kernel's own, the row's
   address is made once before it. Every result here is hashed bit for bit, so a value read from the wrong turn,
   a sum added in another order or a store that came before its load shows: products of doubles, floats and
   ints; turns known and not, none, one, fewer than the kernel's stages, odd; the result stored into the row
   being read; a sum carried from turn to turn and read after the loop; taps written out by hand. */
#include <stdio.h>
#include <string.h>

#define N 16
static double da[N * N], db[N * N], dc[N * N], dw[N * N + 8];
static float fa[N * N], fb[N * N], fc[N * N];
static int ia[N * N], ib[N * N], ic[N * N];
static short sa[N * N + 16], sh[16];
static unsigned seed = 2463534242u;
static unsigned rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static unsigned hashd(const double *p, int n) { unsigned h = 17u, w[2]; int i; for (i = 0; i < n; i++) { memcpy(w, &p[i], 8); h = h * 31u + w[0]; h = h * 31u + w[1]; } return h; }
static unsigned hashf(const float *p, int n) { unsigned h = 17u, w; int i; for (i = 0; i < n; i++) { memcpy(&w, &p[i], 4); h = h * 31u + w; } return h; }
static unsigned hashi(const int *p, int n) { unsigned h = 17u; int i; for (i = 0; i < n; i++) h = h * 31u + (unsigned)p[i]; return h; }

static void fill(void) { int i;
    for (i = 0; i < N * N; i++) {
        da[i] = (double)((int)(rnd() % 20001u) - 10000) / 3.0; db[i] = (double)((int)(rnd() % 20001u) - 10000) / 7.0;
        fa[i] = (float)((int)(rnd() % 2001u) - 1000) / 3.0f; fb[i] = (float)((int)(rnd() % 2001u) - 1000) / 7.0f;
        ia[i] = (int)(rnd() % 200001u) - 100000; ib[i] = (int)(rnd() % 200001u) - 100000;
        sa[i] = (short)((int)(rnd() % 4001u) - 2000);
    }
    for (i = 0; i < 16; i++) { sa[N * N + i] = (short)(i * 37 - 300); sh[i] = (short)((int)(rnd() % 401u) - 200); }
}

/* the sizes known: sixteen products a turn */
static void mm16(void) { int i, j, k; double s;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) { s = 0; for (k = 0; k < N; k++) s += da[i * N + k] * db[k * N + j]; dc[i * N + j] = s; } }
static void mm16f(void) { int i, j, k; float s;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) { s = 0; for (k = 0; k < N; k++) s += fa[i * N + k] * fb[k * N + j]; fc[i * N + j] = s; } }
static void mm16i(void) { int i, j, k, s;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) { s = 0; for (k = 0; k < N; k++) s += ia[i * N + k] * ib[k * N + j]; ic[i * N + j] = s; } }

/* the turns not known: eight products a turn, through pointers the compiler cannot tell apart */
static void mmv(double *c, const double *a, const double *b, int rows, int cols) { int i, j, k; double s;
    for (i = 0; i < rows; i++) for (j = 0; j < cols; j++) { s = 0; for (k = 0; k < 8; k++) s += a[i * N + k] * b[k * N + j]; c[i * N + j] = s; } }
static void mmvf(float *c, const float *a, const float *b, int rows, int cols) { int i, j, k; float s;
    for (i = 0; i < rows; i++) for (j = 0; j < cols; j++) { s = 0; for (k = 0; k < 8; k++) s += a[i * N + k] * b[k * N + j]; c[i * N + j] = s; } }
static void mmvi(int *c, const int *a, const int *b, int rows, int cols) { int i, j, k, s;
    for (i = 0; i < rows; i++) for (j = 0; j < cols; j++) { s = 0; for (k = 0; k < 8; k++) s += a[i * N + k] * b[k * N + j]; c[i * N + j] = s; } }

/* a sum carried from turn to turn, read after the loop, and the turn's own sum stored */
static double carried(double *c, const double *a, const double *b, int cols) { int j, k; double s, total = 0.5;
    for (j = 0; j < cols; j++) { s = 0; for (k = 0; k < 8; k++) s += a[k] * b[k * N + j]; c[j] = s; total = total * 0.25 + s; }
    return total; }

/* taps written out: twelve products of shorts, the sum scaled and stored */
static void fir12(int *y, const short *x, const short *h, int n) { int i;
    for (i = 0; i < n; i++)
        y[i] = (x[i] * h[0] + x[i + 1] * h[1] + x[i + 2] * h[2] + x[i + 3] * h[3] + x[i + 4] * h[4] + x[i + 5] * h[5] +
                x[i + 6] * h[6] + x[i + 7] * h[7] + x[i + 8] * h[8] + x[i + 9] * h[9] + x[i + 10] * h[10] + x[i + 11] * h[11]) >> 3; }
static void fir10d(double *y, const double *x, const double *h, int n) { int i;
    for (i = 0; i < n; i++)
        y[i] = x[i] * h[0] + x[i + 1] * h[1] + x[i + 2] * h[2] + x[i + 3] * h[3] + x[i + 4] * h[4] + x[i + 5] * h[5] +
               x[i + 6] * h[6] + x[i + 7] * h[7] + x[i + 8] * h[8] + x[i + 9] * h[9]; }

/* a long turn of whole numbers with a value of the turn before */
static unsigned mixed(unsigned *out, const int *a, const int *b, int n) { int i; unsigned prev = 7u, h = 1u;
    for (i = 0; i < n; i++) {
        unsigned x = (unsigned)a[i] * 3u + (unsigned)b[i], y = (unsigned)a[i + 1] ^ ((unsigned)b[i + 1] >> 3), z = (unsigned)a[i + 2] - (unsigned)b[i + 2] * 5u;
        unsigned u = (x << 7 | x >> 25) + y, v = (y << 11 | y >> 21) ^ z, w = (z << 13 | z >> 19) + x;
        u += (unsigned)a[i + 3] * (unsigned)b[i + 3]; v ^= (unsigned)a[i + 4] + ((unsigned)b[i + 4] << 2); w -= (unsigned)a[i + 5] & (unsigned)b[i + 5];
        out[i] = (u ^ v) + w + prev; prev = u - v; h = h * 33u + out[i];
    }
    return h + prev; }

int main(void) {
    static const int counts[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 13, 15, 16 };
    static unsigned mo[N * N];
    unsigned k, h; int r; double t;
    fill();
    mm16(); mm16f(); mm16i();
    printf("known: %08x %08x %08x\n", hashd(dc, N * N), hashf(fc, N * N), hashi(ic, N * N));
    h = 0;
    for (k = 0; k < sizeof counts / sizeof counts[0]; k++) {
        memset(dc, 0, sizeof dc); memset(fc, 0, sizeof fc); memset(ic, 0, sizeof ic);
        mmv(dc, da, db, 5, counts[k]); mmvf(fc, fa, fb, 5, counts[k]); mmvi(ic, ia, ib, 5, counts[k]);
        h = h * 131u + hashd(dc, N * N); h = h * 131u + hashf(fc, N * N); h = h * 131u + hashi(ic, N * N);
        if (counts[k] == 7) printf("seven turns: %08x %08x %08x\n", hashd(dc, N * N), hashf(fc, N * N), hashi(ic, N * N));
    }
    printf("turns not known: %08x\n", h);
    /* the result into the row that is read: each turn reads what the turns before it stored */
    for (r = 0; r < N * N; r++) dw[r] = da[r] / 1024.0;
    mmv(dw, dw, db, 4, 8); mmv(dw + 8, dw, db, 3, 8); mmv(dw, dw + 1, db, 2, 5);
    memcpy(fc, fa, sizeof fc); for (r = 0; r < N * N; r++) fc[r] /= 64.0f;
    mmvf(fc, fc, fb, 4, 8);
    memcpy(ic, ia, sizeof ic); mmvi(ic, ic, ib, 6, 8); mmvi(ic + 3, ic, ib, 3, 4);
    printf("into its own row: %08x %08x %08x\n", hashd(dw, N * N), hashf(fc, N * N), hashi(ic, N * N));
    h = 0;
    for (k = 0; k < sizeof counts / sizeof counts[0]; k++) {
        memset(dc, 0, sizeof dc);
        t = carried(dc, da + 16 * (int)k, db, counts[k]);
        h = h * 131u + hashd(dc, N); h = h * 131u + hashd(&t, 1);
    }
    printf("a sum carried: %08x\n", h);
    h = 0;
    for (k = 0; k < sizeof counts / sizeof counts[0]; k++) {
        memset(ic, 0, sizeof ic); memset(dc, 0, sizeof dc);
        fir12(ic, sa + k, sh, counts[k] * 3); fir10d(dc, da + k, db + 5, counts[k] * 2);
        h = h * 131u + hashi(ic, 64); h = h * 131u + hashd(dc, 40);
        h = h * 131u + mixed(mo, ia + k, ib + 2 * k, counts[k] * 5); h = h * 131u + hashi((const int *)mo, 80);
    }
    memcpy(ic, ia, sizeof ic); fir12(ic + 2, sa, sh, 40);
    printf("taps written out: %08x %08x\n", h, hashi(ic, 64));
    return 0;
}
