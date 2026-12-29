/* c90 1.34, the C6747 at -O2: a loop that takes one element a turn through stepped pointers is run several
   elements a turn - two words or four halves a load (LDDW), two words a store (STDW), a sum kept in several
   registers - where every address is a multiple of eight, and the loop as written runs the turns left and all
   of them from any other address. Every result is hashed, so an element missed, taken twice, read after a
   store it should have come before, or a turn too many shows: halves multiplied, words subtracted, floats
   stored back; counts from none to past two wide turns, odd ones; arrays begun at every element of a load;
   a store into the array read, at the element read, before it and after it; arrays reached through
   parameters, which may be one; a value of the last turn read after the loop. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 96
static short sa[N + 8], sb[N + 8];
static int ia[N + 8], ib[N + 8], ic[N + 8];
static float fa[N + 8], fb[N + 8];
static unsigned seed = 88172645u;
static unsigned rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static unsigned hashi(const int *p, int n) { unsigned h = 17u; int i; for (i = 0; i < n; i++) h = h * 31u + (unsigned)p[i]; return h; }
static unsigned hashf(const float *p, int n) { unsigned h = 17u, w; int i; for (i = 0; i < n; i++) { memcpy(&w, &p[i], 4); h = h * 31u + w; } return h; }

static void fill(void) { int i;
    for (i = 0; i < N + 8; i++) {
        sa[i] = (short)((int)(rnd() % 60001u) - 30000); sb[i] = (short)((int)(rnd() % 60001u) - 30000);
        ia[i] = (int)(rnd() % 2000001u) - 1000000; ib[i] = (int)(rnd() % 2000001u) - 1000000; ic[i] = (int)(rnd() % 2001u) - 1000;
        fa[i] = (float)((int)(rnd() % 2001u) - 1000) / 3.0f; fb[i] = (float)((int)(rnd() % 2001u) - 1000) / 7.0f;
    }
}

/* halves multiplied, the sum of the products shifted */
static int dots(int from, int n) { int i, s = 0; for (i = from; i < n; i++) s += sa[i] * sb[i] >> 4; return s; }
/* ... the two arrays begun apart */
static int dots2(int a, int b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += sa[a + i] * sb[b + i] >> 3; return s; }
/* words subtracted */
static unsigned diffs(int from, int n) { int i; unsigned s = 0; for (i = from; i < n; i++) s += (unsigned)abs(ia[i] - ib[i]); return s; }
static int sums(int from, int n) { int i, s = 7; for (i = from; i < n; i++) s += ia[i] ^ ib[i]; return s; }
/* floats stored back into the array read */
static void scale(int from, int n) { int i; for (i = from; i < n; i++) fb[i] = fb[i] * 0.5f + fa[i]; }
/* words stored into another array, and into the one read: at the element, behind it, ahead of it */
static void addto(int from, int n) { int i; for (i = from; i < n; i++) ic[i] = ia[i] + ib[i]; }
static void inplace(int from, int n) { int i; for (i = from; i < n; i++) ia[i] = ia[i] * 3 - ib[i]; }
static void behind(int from, int n) { int i; for (i = from; i < n; i++) ia[i] = ia[i + 1] + ib[i]; }
static void behind3(int from, int n) { int i; for (i = from; i < n; i++) ia[i] = ia[i + 3] - ib[i]; }
static void ahead(int from, int n) { int i; for (i = from; i < n; i++) ia[i + 1] = ia[i] + ib[i]; }
static void ahead5(int from, int n) { int i; for (i = from; i < n; i++) ia[i + 5] = ia[i] ^ ib[i]; }
/* through parameters: the arrays may be one, or one may begin inside the other */
static void through(int *d, const int *x, const int *y, int n) { int i; for (i = 0; i < n; i++) d[i] = x[i] - y[i]; }
static int dotp(const short *x, const short *y, int n) { int i, s = 0; for (i = 0; i < n; i++) s += x[i] * y[i] >> 2; return s; }
/* a value of the last turn read after the loop */
static int last(int from, int n) { int i, t = -1, s = 0; for (i = from; i < n; i++) { t = ia[i] - ib[i]; s += t; } return s * 3 + t; }

int main(void) {
    static const int counts[] = { 0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 31, 32, 33, 47, 48, 63, 64, 65, 96 };
    unsigned h = 1u;
    int c, o;
    for (c = 0; c < (int)(sizeof counts / sizeof counts[0]); c++)
        for (o = 0; o < 5; o++) {
            const int n = counts[c], from = o < n ? o : 0;
            fill();
            h = h * 31u + (unsigned)dots(from, n);
            h = h * 31u + (unsigned)dots2(o, 4 - o, n);
            h = h * 31u + diffs(from, n);
            h = h * 31u + (unsigned)sums(from, n);
            h = h * 31u + (unsigned)last(from, n);
            h = h * 31u + (unsigned)dotp(sa + o, sb + (o ^ 1), n);
            h = h * 31u + (unsigned)dotp(sa + o, sa + o, n);
            scale(from, n); h = h * 31u + hashf(fb, N + 8);
            addto(from, n); h = h * 31u + hashi(ic, N + 8);
            inplace(from, n); h = h * 31u + hashi(ia, N + 8);
            behind(from, n); h = h * 31u + hashi(ia, N + 8);
            behind3(from, n); h = h * 31u + hashi(ia, N + 8);
            ahead(from, n); h = h * 31u + hashi(ia, N + 8);
            ahead5(from, n); h = h * 31u + hashi(ia, N + 8);
            through(ic + o, ia, ib, n); h = h * 31u + hashi(ic, N + 8);
            through(ia + o, ia, ib, n); h = h * 31u + hashi(ia, N + 8);
            through(ia, ia + o, ib, n); h = h * 31u + hashi(ia, N + 8);
            through(ib + 2, ia, ib, n); h = h * 31u + hashi(ib, N + 8);
        }
    printf("%u\n", h);
    return 0;
}
