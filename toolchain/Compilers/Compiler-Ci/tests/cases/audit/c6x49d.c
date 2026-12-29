/* The C6747 at -O1 and -O2, a function written from the optimizer group's IR (--ir) and by the walker alike. A
   switch's tests one after another to one place are one branch, and short arms are written under their conditions;
   a way out that is a few instructions returns before the frame, in a recursion that a tail call made a loop too;
   an array read and written through `*+base[index]` in the block that formed the address and in later ones, with
   the index stepped between; an address and a constant a loop reads kept in a register across its calls; bytes and
   halves compared as the numbers they are; two shorts multiplied. As cl prints them. */
#include <stdio.h>

static char text[] = "the quick brown fox jumps over the lazy dog, zigzagging; a quiz of ooze and eau";
int wa[48]; short ha[48]; unsigned short hu[48]; signed char sb[48]; unsigned char ub[48];
static unsigned seed = 12345u;
static unsigned rnd(void) { seed = seed * 1103515245u + 12345u; return seed >> 8; }
static void fill(void) { int i; for (i = 0; i < 48; i++) { wa[i] = (int)(rnd() % 2001u) - 1000; ha[i] = (short)((int)(rnd() % 601u) - 300);
    hu[i] = (unsigned short)(rnd() % 65536u); sb[i] = (signed char)((int)(rnd() % 256u) - 128); ub[i] = (unsigned char)(rnd() % 256u); } }

int vowels(const char *p) { int n = 0; for (; *p; p++) switch (*p) { case 'a': case 'e': case 'i': case 'o': case 'u': n++; break; case 'z': n += 2; } return n; }
int classes(const char *p) { int n = 0; for (; *p; p++) { char c = *p; if (c == ' ' || c == ',' || c == ';') n += 100; else if (c >= 'a' && c <= 'm') n += 1; else if (c > 'm') n -= 3; } return n; }
int ladder(int x) { int r; if (x < -500) r = x + 7; else if (x < 0) r = x - 1; else if (x == 0) r = 99; else if (x < 500) r = x * 3; else r = 5; return r; }
int both(int a, int b, int c) { int r = 0; if (a > 3 && b < 9) r = c + 1; if (a < 0 || b == 4 || c > 100) r += 10; if (!(a & 1) && !(b & 1) && !(c & 1)) r -= 2; return r; }

static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static int gcd(int a, int b) { if (b == 0) return a; return gcd(b, a % b); }
static int depth(const int *a, int lo, int hi) { int mid; if (lo >= hi) return 0; mid = (lo + hi) / 2; if (a[mid] & 1) return 1 + depth(a, lo, mid); return 2 + depth(a, mid + 1, hi); }

static void quick(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } }
    if (lo < j) quick(a, lo, j); if (i < hi) quick(a, i, hi); }
void reverse(unsigned char *p, int n) { int i = 0, j = n - 1; while (i < j) { unsigned char t = p[i]; p[i] = p[j]; p[j] = t; i++; j--; } }
int gather(const short *p, const unsigned char *x, int n) { int s = 0, i; for (i = 0; i < n; i++) { int k = x[i] % 48; s += p[k]; if (p[k] < 0) s ^= p[i]; } return s; }
void bump(int *a, int n, int by) { int i; for (i = 0; i < n; i += 2) { a[i] += by; a[i + 1] -= a[i]; } }

static int calls;
static int note(int v) { calls++; return v ^ (calls << 3); }
int across(int n) { int i, s = 0; for (i = 0; i < n; i++) { s += note(wa[i]) + 70000; hu[i] = (unsigned short)(hu[i] + 40000u); if (s > 300000) s -= 250000; } return s; }

int narrow(int n) { int i, k = 0; for (i = 0; i < n; i++) { if (sb[i] < -100) k += 1; if (ub[i] > 200) k += 10; if (sb[i] == -1 || ub[i] == 255) k += 100; if (ha[i] < hu[i]) k += 1000;
    if (hu[i] >= 60000u) k += 3; if (ha[i] == -300) k += 7; if ((signed char)ub[i] < sb[i]) k += 10000; } return k; }
int dot(const short *a, const short *b, int n) { int s = 0, i; for (i = 0; i < n; i++) s += (a[i] * b[i]) >> 3; return s; }
int mixed(int n) { int s = 0, i; for (i = 0; i < n; i++) s += sb[i] * ha[i] + ub[i] * 3 + hu[i] * ha[i]; return s; }

/* a write under a condition is the turn's first sight of the sum, which goes on from the turn before */
int ordered(const int *w, int n) { int i, s = 0; for (i = 1; i < n; i++) { if (w[i - 1] > w[i]) s = -1000000; s += w[i] * (i & 7); } return s; }

int main(void) {
    int i; unsigned h = 0;
    fill();
    printf("vowels %d classes %d\n", vowels(text), classes(text));
    for (i = -1000; i <= 1000; i += 125) h = h * 31u + (unsigned)ladder(i);
    printf("ladder %u %d %d\n", h, ladder(0), ladder(-501));
    h = 0; for (i = 0; i < 48; i++) h = h * 31u + (unsigned)both(wa[i] % 9, ub[i] % 12, ha[i]);
    printf("both %u\n", h);
    printf("fib %d %d %d gcd %d %d %d\n", fib(0), fib(1), fib(17), gcd(1071, 462), gcd(17, 0), gcd(0, 5));
    printf("depth %d %d %d\n", depth(wa, 0, 47), depth(wa, 5, 5), depth(wa, 9, 30));
    printf("gather %d %d\n", gather(ha, ub, 48), gather(ha, ub, 0));
    quick(wa, 0, 47); h = 0; for (i = 0; i < 48; i++) h = h * 31u + (unsigned)wa[i];
    printf("quick %u %d %d %d\n", h, wa[0], wa[24], wa[47]);
    reverse(ub, 48); reverse(ub + 3, 1); reverse(ub + 7, 0); h = 0; for (i = 0; i < 48; i++) h = h * 31u + ub[i];
    printf("reverse %u\n", h);
    bump(wa, 48, 5); h = 0; for (i = 0; i < 48; i++) h = h * 31u + (unsigned)wa[i];
    printf("bump %u\n", h);
    { int a48 = across(48), a0 = across(0); printf("across %d %d calls %d hu %u\n", a48, a0, calls, (unsigned)hu[47]); }
    printf("ordered %d %d %d\n", ordered(wa, 48), ordered(wa, 2), ordered(wa + 11, 9));
    hu[5] = 1; wa[20] = -7;
    printf("ordered %d\n", ordered(wa, 48));
    printf("narrow %d %d\n", narrow(48), narrow(1));
    printf("dot %d mixed %d\n", dot(ha, ha + 7, 40), mixed(48));
    return 0;
}
