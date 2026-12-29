/* The caller of spl-k.c's kernels, built by cl6x 8.2.2 -O2 as well (spl-main-cl6x-8.2.2.obj), so that nothing GRIDE's
   compilers do moves the counts: the data as speed.ps1's kernels.c makes it, each kernel's checksum, and
   the C6747's cycles each call takes, by TSCL - for the counted ones at 1024, 512 and 256, whose differences are the
   loop's ii times the iterations between them. "none" is an empty function's cycles by the same path: the cost of the
   call and the reads of TSCL, which the rest include. */
#include <stdio.h>
#define N 1024
typedef unsigned int u32;
extern cregister volatile unsigned int TSCL;
int ia[N], ib[N]; float fa[N], fb[N]; short sa[N], sb[N];
u32 dot16(void); u32 saxpy(void); u32 absdiff(void); u32 none0(void); u32 none(int n); u32 dot16n(int n); u32 saxpyn(int n); u32 absdiffn(int n);
static void reset(void) {
    u32 r = 1; int i;
    for (i = 0; i < N; i++) { r = r * 1103515245u + 12345u; ia[i] = (int)(r >> 12) & 0xffff; ib[i] = (int)(r >> 14) & 0xffff;
        sa[i] = (short)(r >> 16); sb[i] = (short)(r >> 9); fa[i] = (float)((r >> 8) & 1023) / 64.0f; fb[i] = (float)((r >> 4) & 511) / 32.0f - 4; }
}
typedef u32 (*Fixed)(void);
typedef u32 (*Counted)(int);
static void fixed(const char *name, Fixed f) { volatile Fixed run = f; u32 t, s; reset(); t = TSCL; s = run(); t = TSCL - t; printf("%s %u %u\n", name, s, t); }
static void counted(const char *name, Counted f) {
    volatile Counted run = f; u32 t[3], s[3]; int k, n;
    for (k = 0, n = 1024; k < 3; k++, n /= 2) { reset(); t[k] = TSCL; s[k] = run(n); t[k] = TSCL - t[k]; }
    printf("%s %u %u %u: %u %u %u, %u and %u apart\n", name, s[0], s[1], s[2], t[0], t[1], t[2], t[0] - t[1], t[1] - t[2]);
}
int main(void) {
    TSCL = 0;
    fixed("none", none0); fixed("dot16", dot16); fixed("saxpy", saxpy); fixed("absdiff", absdiff);
    counted("none", none); counted("dot16n", dot16n); counted("saxpyn", saxpyn); counted("absdiffn", absdiffn);
    return 0;
}
