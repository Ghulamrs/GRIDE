/* A global a loop reads and writes, with ways out before and after the write, a nested loop, and a loop never entered. */
#include <stdio.h>
static int total, count, last = -1; unsigned bits; static const char *at;
static void skip(void) { while (*at == ' ') at++; }
static int number(void) { int v = 0; while (*at >= '0' && *at <= '9') v = v * 10 + (*at++ - '0'); return v; }
static int find(const int *a, int n, int x) { int i; for (i = 0; i < n; i++) { if (a[i] == x) return i; last = a[i]; count++; } return -1; }
static void grid(int n, int m) { int i, j; for (i = 0; i < n; i++) for (j = 0; j < m; j++) { total += i * j; bits = bits << 1 ^ (unsigned)total; } }
static void overlaps(int *p, int n) { int i; for (i = 0; i < n; i++) { total += p[i]; p[i] = total; } }
int main(void) {
    static int a[6] = { 4, 8, 15, 16, 23, 42 }; int s = 0, k;
    at = "  12 7   905 "; for (;;) { skip(); if (!*at) break; s = s * 100 + number(); } printf("%d %d\n", s, *at);
    k = find(a, 6, 4); printf("%d %d %d\n", k, last, count); k = find(a, 6, 16); printf("%d %d %d\n", k, last, count); k = find(a, 0, 1); printf("%d %d %d\n", k, last, count); k = find(a, 6, 99); printf("%d %d %d\n", k, last, count);
    grid(0, 5); printf("%d %u\n", total, bits); grid(5, 0); grid(7, 9); printf("%d %u\n", total, bits);
    overlaps(a, 6); printf("%d %d %d\n", total, a[0], a[5]); overlaps(&total, 1); printf("%d\n", total);
    return 0;
}
