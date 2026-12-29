/* sim6747's SPLOOP programs: three of speed.ps1's kernels (toolchain\Compilers\speed\kernels.c) as they are there, and the
   same with the count a parameter, built by TI's cl6x 8.2.2 at -O2 and -O3 (-mv6740 --abi=eabi), which writes each loop
   as a software pipelined loop in the C674x's loop buffer: SPLOOP(D), SPMASK and SPKERNEL. */
#include <stdlib.h>
#define N 1024
typedef unsigned int u32;
extern int ia[N], ib[N]; extern float fa[N], fb[N]; extern short sa[N], sb[N];
u32 dot16(void) { int i, s = 0; for (i = 0; i < N; i++) s += sa[i] * sb[i] >> 4; return (u32)s; }
u32 saxpy(void) { int i; for (i = 0; i < N; i++) fb[i] = fb[i] * 0.5f + fa[i]; return (u32)(fb[77] * 1000.0f); }
u32 absdiff(void) { int i; u32 s = 0; for (i = 0; i < N; i++) s += (u32)abs(ia[i] - ib[i]); return s; }
u32 dot16n(int n) { int i, s = 0; for (i = 0; i < n; i++) s += sa[i] * sb[i] >> 4; return (u32)s; }
u32 saxpyn(int n) { int i; for (i = 0; i < n; i++) fb[i] = fb[i] * 0.5f + fa[i]; return (u32)(fb[77] * 1000.0f); }
u32 absdiffn(int n) { int i; u32 s = 0; for (i = 0; i < n; i++) s += (u32)abs(ia[i] - ib[i]); return s; }
u32 none(int n) { return (u32)n; }
u32 none0(void) { return 0; }
