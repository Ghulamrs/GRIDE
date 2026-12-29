/* fast35a.c - c90 1.35: loops taken four lanes a turn whose lanes take an abs, a minimum or a maximum, written with
 * SSSE3 and SSE4.1 where the processor has them (PABSD, PMINSD, PMAXSD) and with SSE2 elsewhere. Every form of the
 * choice: < <= > >=, the arms either way round, a clamp each way, a clamp whose bounds are the wrong way round (not a
 * clamp: the blend), unsigned lanes (no PMINSD), a short tail, and values at the ends of int (no sum that overflows).
 * Printed as cl /Od prints them. */
#include <stdio.h>
#include <stdlib.h>

#define N 37
static int a[N], b[N], r[N];
static unsigned ua[N], ub[N];

static int lo(int x, int y) { return x < y ? x : y; }
static int hi(int x, int y) { return x > y ? x : y; }
static int clampUp(int v, int l, int h) { return v < l ? l : v > h ? h : v; }
static int clampDown(int v, int l, int h) { return v > h ? h : v < l ? l : v; }
static int odd(int v, int l, int h) { return v < l ? l : v > h ? h : v; }

static unsigned long long sum(const int *p) {
    unsigned long long s = 0; int i;
    for (i = 0; i < N; i++) s = s * 31u + (unsigned)p[i];
    return s;
}

int main(void) {
    int i, n = N;
    unsigned s = 0, us = 0;
    for (i = 0; i < N; i++) {
        a[i] = (i * 7919 % 2001) - 1000;
        b[i] = ((i * 104729) % 1999) - 999;
        ua[i] = (unsigned)a[i];
        ub[i] = (unsigned)b[i];
    }
    a[3] = 2147483647; b[3] = -2147483647 - 1; a[5] = -2147483647 - 1; b[5] = 2147483647; a[7] = -2147483647;
    for (i = 0; i < n; i++) r[i] = a[i] < b[i] ? a[i] : b[i];
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = a[i] <= b[i] ? b[i] : a[i];
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = a[i] > b[i] ? b[i] : a[i];
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = a[i] >= b[i] ? a[i] : b[i];
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = lo(a[i], b[i]) + hi(a[i], 5);
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = clampUp(a[i], -300, 400);
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = clampDown(b[i], -300, 400);
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = odd(a[i], 400, -300);
    printf("%llu\n", sum(r));
    for (i = 0; i < n; i++) r[i] = abs(a[i] / 2 - b[i] / 2);
    printf("%llu\n", sum(r));
    for (i = 9; i < n; i++) s += (unsigned)(clampUp(a[i], 1000, 60000) + lo(a[i], b[i]) - hi(a[i - 1], b[i]));
    printf("%u\n", s);
    for (i = 0; i < n; i++) us += ua[i] < ub[i] ? ua[i] : ub[i];
    printf("%u\n", us);
    for (i = 0; i < n; i++) s += (unsigned)abs(a[i] / 3 - b[i] / 3);
    printf("%u\n", s);
    return 0;
}
