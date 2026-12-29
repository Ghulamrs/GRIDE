/* c90 1.34, the C6747: the test after a scan - `while (a[j] > p) j--; if (i <= j) ...` - is made in the scan's
   last turn, in a predicate register of its own, and its branch leaves from there. Scans up and down over ints,
   shorts and bytes, the test after them of either sense, what follows it a swap, a count, a return or another
   loop; scans of no turns, of one, and to the array's ends. */
#include <stdio.h>

#define N 257
static int w[N]; static short h[N]; static unsigned char u[N]; static signed char c[N];
static unsigned seed = 88172645u;
static unsigned rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }

static void quick(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } }
    if (lo < j) quick(a, lo, j); if (i < hi) quick(a, i, hi); }
static void quickh(short *a, int lo, int hi) { int i = lo, j = hi; short p = a[(lo + hi) / 2], t;
    do { while (a[i] < p) i++; while (p < a[j]) j--; if (i > j) break; t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } while (i <= j);
    if (lo < j) quickh(a, lo, j); if (i < hi) quickh(a, i, hi); }
static void quicku(unsigned char *a, int lo, int hi) { int i = lo, j = hi; unsigned char p = a[lo + (hi - lo) / 2], t;
    for (;;) { while (a[i] < p) i++; while (a[j] > p) j--; if (i >= j) { if (i == j) { i++; j--; } break; } t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; }
    if (lo < j) quicku(a, lo, j); if (i < hi) quicku(a, i, hi); }
/* the test after the scan: either sense, and what it guards */
static int upto(const int *a, int i, int p, int lim) { while (a[i] < p) i++; if (i > lim) return -i; return i; }
static int downto(const int *a, int j, int p, int lim) { while (a[j] > p) j--; if (j < lim) return lim - j; return j * 2; }
static int counted(const signed char *a, int i, int p, int n) { int k = 0; while (a[i] != p) i++; if (i < n) k = i + 1; else k = 1000 + i; return k; }
static int twice(const short *a, int i, int j, int p) { int s = 0; while (a[i] < p) i++; while (a[j] > p) j--; if (i != j) s = a[i] - a[j]; return s + i * 1000 + j; }
static int then(const int *a, int j, int p, int n) { int s = 0, k; while (a[j] >= p) j--; if (j <= n) for (k = 0; k <= j; k++) s += a[k]; return s + j; }
static int apart(const unsigned char *a, int i, int j) { int d; while (a[i] == 0) i++; while (a[j] == 0) j--; d = j - i; if (d < 0) d = -1; return d; }
static int hold(const int *a, int j, int p, int x, int y) { while (a[j] > p) j--; if (x <= y) return j + 7; return j - 7; }      /* a test of what the scan does not write */
static int same(const int *a, int j, int p) { int r; while (a[j] > p) j--; r = a[j] > 0; if (j > p) r += 10; if (a[j] > p) r += 100; return r + j; }

/* the same test of other senses, with a line beside its branch, and before a return */
static void q1(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    do { while (a[i] < p) i++; while (a[j] > p) j--; if (i > j) break; t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } while (i <= j);
    if (lo < j) q1(a, lo, j); if (i < hi) q1(a, i, hi); }
static void q2(int *a, int lo, int hi) { int i = lo, j = hi, p = a[lo + (hi - lo) / 2], t;
    for (;;) { while (a[i] < p) i++; while (a[j] > p) j--; if (i >= j) { if (i == j) { i++; j--; } break; } t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; }
    if (lo < j) q2(a, lo, j); if (i < hi) q2(a, i, hi); }
static void q3(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) >> 1], t, n = 0;
    while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i < j) { t = a[i]; a[i] = a[j]; a[j] = t; n++; } if (i <= j) { i++; j--; } }
    if (lo < j) q3(a, lo, j); if (i < hi) q3(a, i, hi); w[0] += n & 0; }
static int q4(const int *a, int j, int p, int lim, int *out) { int n = 0; while (a[j] > p) j--; if (j >= lim) { out[0] = a[j]; out[1] = j; n = 2; } return n + j; }
static int q5(const int *a, int j, int p, int lim, int *out) { while (a[j] > p) j--; if (j != lim) { out[0] += a[j]; out[1] = j; out[2] = j * 3; out[3] = p - j; out[4]++; } return j; }
static unsigned sum(const int *a, int n) { unsigned s = 0; int i; for (i = 0; i < n; i++) s = s * 31u + (unsigned)a[i]; return s; }
static int sorted(void) { int i; for (i = 1; i < N; i++) if (w[i - 1] > w[i] || h[i - 1] > h[i] || u[i - 1] > u[i]) return 0; return 1; }

int main(void) {
    int i, r; unsigned x = 0;
    for (r = 0; r < 6; r++) {
        for (i = 0; i < N; i++) { unsigned v = rnd(); w[i] = r == 3 ? i : r == 4 ? N - i : r == 5 ? 7 : (int)(v % 2001u) - 1000; h[i] = (short)(r == 5 ? -3 : (int)((v >> 9) % 601u) - 300); u[i] = (unsigned char)(r == 4 ? 9 : v >> 20); }
        quick(w, 0, N - 1); quickh(h, 0, N - 1); quicku(u, 0, N - 1);
        { unsigned s = sum(w, N); int k; for (k = 0; k < N; k++) s = s * 17u + (unsigned)(h[k] * 3 + u[k]); x ^= s; printf("round %d: sorted %d sum %u\n", r, sorted(), s); }
    }
    for (i = 0; i < N; i++) { w[i] = i * 3 - 100; h[i] = (short)(i - 50); c[i] = (signed char)(i % 100); u[i] = (unsigned char)(i > 20 && i < 200 ? 1 : 0); }
    printf("upto %d %d %d %d %d\n", upto(w, 0, -100, 10), upto(w, 0, -99, 0), upto(w, 5, 200, 50), upto(w, 100, 200, 100), upto(w, 0, 668, 255));
    printf("downto %d %d %d %d %d\n", downto(w, 256, 668, 0), downto(w, 256, 667, 256), downto(w, 100, 50, 60), downto(w, 100, -100, 3), downto(w, 0, -100, 0));
    printf("counted %d %d %d %d\n", counted(c, 0, 0, 5), counted(c, 0, 99, 99), counted(c, 1, 0, 100), counted(c, 50, 49, 256));
    printf("twice %d %d %d %d\n", twice(h, 0, 256, 78), twice(h, 0, 256, -50), twice(h, 128, 128, 78), twice(h, 0, 256, 206));
    printf("then %d %d %d %d\n", then(w, 256, 50, 100), then(w, 256, 50, 10), then(w, 256, -97, 256), then(w, 40, 1000, 40));
    printf("apart %d %d %d %d\n", apart(u, 0, 256), apart(u, 21, 199), apart(u, 100, 256), apart(u, 0, 100));
    printf("hold %d %d %d same %d %d %d\n", hold(w, 200, 50, 1, 2), hold(w, 200, 50, 2, 1), hold(w, 0, -100, 3, 3), same(w, 200, 50), same(w, 34, 2), same(w, 256, 668));
    printf("%u\n", x);
    { int r, i, o[5] = { 0, 0, 0, 0, 0 }; unsigned s = 0;
    for (r = 0; r < 3; r++) { void (*f)(int *, int, int) = r == 0 ? q1 : r == 1 ? q2 : q3;
        for (i = 0; i < N; i++) w[i] = (int)(rnd() % 301u) - 150;
        f(w, 0, N - 1);
        for (i = 0; i < N; i++) s = s * 31u + (unsigned)w[i];
        for (i = 1; i < N; i++) if (w[i - 1] > w[i]) { printf("unsorted %d\n", r); break; }
        printf("%d %u\n", r, s); }
    for (i = 0; i < N; i++) w[i] = i * 2;
    { int a1 = q4(w, 200, 100, 10, o), a2, a3; a2 = q4(w, 200, 100, 51, o); a3 = q4(w, 50, 100, 50, o); printf("%d %d %d %d\n", a1, a2, a3, o[0] + o[1]);
      a1 = q5(w, 200, 100, 10, o); a2 = q5(w, 200, 100, 50, o); a3 = q5(w, 256, 511, 256, o); printf("%d %d %d %d %d %d %d %d\n", a1, a2, a3, o[0], o[1], o[2], o[3], o[4]); }
    }
    return 0;
}
