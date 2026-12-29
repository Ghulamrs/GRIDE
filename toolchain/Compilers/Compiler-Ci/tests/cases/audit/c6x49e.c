/* c90 1.34, the C6747 at -O1 and -O2: an index written under a condition in a loop. The scheduler's stepped
   pointers took `if (c) k = 0;` for a new value of k, dropped the loop's shift of it and stepped a pointer in its
   place - the pointer went on where k had gone back. A write under a predicate ends nothing: the value before it
   is still read where the predicate fails. */
#include <stdio.h>

int w[64]; int c[64]; short h[64]; unsigned char u[64];

void fill(void) { int i; unsigned s = 12345u;
    for (i = 0; i < 64; i++) { s = s * 1103515245u + 12345u; w[i] = (int)((s >> 16) % 2001u) - 1000; c[i] = (int)((s >> 9) % 5u) == 0;
        h[i] = (short)((s >> 12) % 601u - 300); u[i] = (unsigned char)(s >> 20); } }

int restart(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; s += w[k]; k++; } return s; }
int restart2(int n) { int i, k = 3, s = 0; for (i = 0; i < n; i++) { s += w[k] * 3; if (c[i]) k = 1; k += 2; if (k > 60) k = 0; } return s; }
int halves(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (h[i] < 0) k = 0; s += h[k] + u[k]; k++; } return s; }
int stores(int n) { int i, k = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; w[k] = w[k] + i; k++; } return w[0] + w[1] * 3 + w[5] * 7; }
int down(int n) { int i, k = 63, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 63; s += w[k]; k--; } return s; }
int both(int n) { int i, k = 0, j = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; else j = 0; s += w[k] - h[j]; k++; j++; } return s; }

struct two { int a, b; }; struct two tw[64];
struct four { int a, b, c, d; }; struct four fr[64];
int pairs(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; s += tw[k].b; k++; } return s; }
int pairs2(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; s += tw[k].a - tw[k].b; k++; } return s; }
int fours(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (w[i] < -900) k = 0; s += fr[k].c; fr[k].d = s; k++; } return s + fr[3].d; }
int pairs3(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { s += tw[k].b; k++; if (c[i]) k = 0; } return s; }
int pairs4(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { s += tw[k].b; if (c[i]) k = 0; k++; } return s; }
int pairs5(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { int j = k; if (c[i]) k = 0; s += tw[j].b + tw[k].a; k++; } return s; }
int pairs6(int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = i; s += tw[k].b; } return s; }
int pairs7(int n) { int k, s = 0; for (k = 0; k < n; k++) { s += tw[k].b; if (c[k]) k++; } return s; }
int pairs8(int n) { int k, s = 0; for (k = 0; k < n; k++) { if (tw[k].b < 0) k++; s += tw[k].a; } return s; }
int wide(const int *p, int n) { int i, k = 0, s = 0; for (i = 0; i < n; i++) { if (c[i]) k = 0; s += p[k * 2]; k++; } return s; }

int main(void) {
    fill();
    { int i; for (i = 0; i < 64; i++) { tw[i].a = w[i] * 3; tw[i].b = h[i] + i; fr[i].a = i; fr[i].b = -i; fr[i].c = w[63 - i]; fr[i].d = 0; } }
    printf("restart %d %d %d\n", restart(64), restart(1), restart(0));
    printf("restart2 %d %d\n", restart2(64), restart2(7));
    printf("halves %d %d\n", halves(64), halves(9));
    printf("down %d %d\n", down(64), down(5));
    printf("both %d %d\n", both(64), both(11));
    printf("pairs %d %d %d %d\n", pairs(64), pairs(2), pairs2(64), pairs2(5));
    { int f64 = fours(64), f4 = fours(4); printf("fours %d %d wide %d %d\n", f64, f4, wide(w, 31), wide(w + 1, 6)); }
    printf("more %d %d %d %d %d %d\n", pairs3(64), pairs4(64), pairs5(64), pairs6(64), pairs7(60), pairs8(60));
    printf("more %d %d %d %d %d %d\n", pairs3(5), pairs4(6), pairs5(7), pairs6(8), pairs7(9), pairs8(10));
    printf("stores %d %d\n", stores(64), stores(3));
    return 0;
}
