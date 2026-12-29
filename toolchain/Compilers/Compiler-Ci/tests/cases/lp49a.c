/* lp49a.c - the optimizer group's loop passes (Setup 1.10.49): loops of every shape the loop form, rotation and
   LICM meet - while, do-while, for with every kind of step, break, continue, goto, nests, a test that loads, values
   used after the loop, loops that never turn, early returns - each printing what it computed. lp49a.expected is the
   output of c90's own walker at -O0: cl's build of this file is blocked by the antivirus on this machine. */
#include <stdio.h>
#include <string.h>

int ga[64], gb[64], gc[64];
short gs[64];
unsigned char gu[64];
double gd[32];
int gcount;

static void fill(void) {
    int i;
    for (i = 0; i < 64; i++) { ga[i] = (i * 37) % 23 - 7; gb[i] = 64 - i; gc[i] = 0; gs[i] = (short)(i * 1000 - 20000); gu[i] = (unsigned char)(i * 9); }
    for (i = 0; i < 32; i++) gd[i] = i * 0.25 - 3.0;
}

static int sum_while(int n) { int i = 0, s = 0; while (i < n) { s += ga[i]; i++; } return s; }
static int sum_do(int n) { int i = 0, s = 0; do { s += ga[i]; i++; } while (i < n); return s; }
static unsigned sum_down(int n) { int i; unsigned s = 0; for (i = n - 1; i >= 0; i--) s = s * 3u + (unsigned)ga[i]; return s; }
static int sum_by3(int n) { int i, s = 0; for (i = 1; i < n; i += 3) s += ga[i] ^ gb[i]; return s; }
static int sum_le(int n) { int i, s = 0; for (i = 2; i <= n; i += 2) s += i * ga[i]; return s; }
static unsigned sum_uns(unsigned n) { unsigned i, s = 0; for (i = 0; i < n; i++) s += (unsigned)gs[i] * i; return s; }
static int sum_ne(int n) { int i, s = 0; for (i = 0; i != n; i += 4) s += gb[i]; return s; }
static int sum_neg(int lo, int hi) { int i, s = 0; for (i = hi; i > lo; i -= 5) s += i; return s; }
static unsigned wrap_char(void) { unsigned char c; unsigned s = 0; for (c = 250; c != 4; c++) s = s * 7 + c; return s; }
static int count_brk(int x) { int i; for (i = 0; i < 64; i++) if (ga[i] == x) break; return i; }
static int skip_odd(int n) { int i, s = 0; for (i = 0; i < n; i++) { if (i & 1) continue; s += gb[i]; } return s; }
static int with_goto(int n) { int i = 0, s = 0; top: if (i >= n) goto done; s += ga[i] * 2; i++; goto top; done: return s + i; }
static int find_lt(int p) { int i = 0; while (ga[i] < p) i++; return i; }
static int find_ret(int x) { int i; for (i = 0; i < 64; i++) { if (gb[i] == x) return i * 100; } return -1; }
static int nest(int n, int m) { int i, j, s = 0; for (i = 0; i < n; i++) for (j = i; j < m; j++) s += ga[j] - i; return s; }
static int tri(int n) { int i, j, k, s = 0; for (i = 0; i < n; i++) for (j = 0; j < i; j++) for (k = j; k < i; k++) s += (i ^ j) + k; return s; }
static int never(int n) { int i, s = 5; for (i = 10; i < n; i++) s += i; return s + i; }
static int exitval(int n) { int i, last = -1, t = 0; for (i = 0; i < n; i++) { t = ga[i] * 3; last = i; } return t + last * 1000 + i; }
static int ptrloop(const int *p, const int *e) { int s = 0; while (p != e) s += *p++; return s; }
static int strlen2(const char *s) { const char *p = s; while (*p) p++; return (int)(p - s); }
static int invariant(int n, int a, int b) { int i, s = 0; for (i = 0; i < n; i++) s += (a * b + 3) * ga[i] + gb[a & 15]; return s; }
static int stores(int n) { int i; for (i = 0; i < n; i++) gc[i] = ga[i] + gc[i > 0 ? i - 1 : 0]; return gc[n - 1]; }
static int globalsum(int n) { int i; gcount = 0; for (i = 0; i < n; i++) gcount += ga[i]; return gcount; }
static int callin(int n) { int i, s = 0; for (i = 0; i < n; i++) s += sum_while(i & 7); return s; }
static double fsum(int n) { int i; double s = 0; for (i = 0; i < n; i++) s += gd[i] * gd[i] - 0.5; return s; }
static int swap_phis(int n) { int a = 1, b = 2, i, t; for (i = 0; i < n; i++) { t = a; a = b; b = t + b; } return a * 10 + b; }
static int whilecall(void) { int n = 0; while (strlen2("abc") + n < 10) n += 2; return n; }
static int sw(int n) { int i, s = 0; for (i = 0; i < n; i++) switch (i % 4) { case 0: s += 1; break; case 1: s *= 2; break; case 2: continue; default: s -= 3; } return s; }
static int dowhile_brk(int n) { int s = 0; do { s += n; if (s > 100) break; n--; } while (n > 0); return s; }
static int bytes(void) { int i, s = 0; for (i = 0; i < 64; i++) s += gu[i] & 0xf0; return s; }
static int infinite_until(int n) { int i = 0; for (;;) { i += 3; if (i > n) return i; } }
static int twoexits(int n) { int i = 0, s = 0; while (i < n) { s += ga[i]; if (s < -20) break; i++; } return s * 100 + i; }
static int mod_iv(int n) { int i, s = 0; for (i = -10; i < n; i++) s += i / 3 + i % 4; return s; }
static long long widen(int n) { int i; long long s = 0; for (i = 0; i < n; i++) s += (long long)ga[i] * (1LL << i % 20); return s; }

int main(void) {
    int i;
    fill();
    printf("while %d %d %d\n", sum_while(64), sum_while(0), sum_while(1));
    printf("do %d %d\n", sum_do(64), sum_do(1));
    printf("down %u %u\n", sum_down(20), sum_down(0));
    printf("by3 %d %d %d\n", sum_by3(64), sum_by3(2), sum_by3(4));
    printf("le %d %d\n", sum_le(63), sum_le(1));
    printf("uns %u %u\n", sum_uns(64), sum_uns(0));
    printf("ne %d %d\n", sum_ne(64), sum_ne(0));
    printf("neg %d %d %d\n", sum_neg(0, 100), sum_neg(-7, -3), sum_neg(50, 10));
    printf("wrap %u\n", wrap_char());
    printf("brk %d %d %d\n", count_brk(5), count_brk(-7), count_brk(1000));
    printf("skip %d\n", skip_odd(63));
    printf("goto %d %d\n", with_goto(10), with_goto(-1));
    printf("find %d %d\n", find_lt(10), find_lt(-6));
    printf("ret %d %d\n", find_ret(30), find_ret(99));
    printf("nest %d %d\n", nest(10, 20), nest(5, 3));
    printf("tri %d\n", tri(12));
    printf("never %d %d\n", never(5), never(13));
    printf("exitval %d %d\n", exitval(10), exitval(0));
    printf("ptr %d %d\n", ptrloop(ga, ga + 64), ptrloop(gb + 3, gb + 3));
    printf("strlen %d %d\n", strlen2("hello, world"), strlen2(""));
    printf("inv %d %d\n", invariant(64, 3, 5), invariant(0, 1, 1));
    printf("stores %d\n", stores(64));
    printf("global %d %d\n", globalsum(64), gcount);
    printf("callin %d\n", callin(30));
    printf("fsum %.4f\n", fsum(32));
    printf("swap %d %d\n", swap_phis(10), swap_phis(0));
    printf("whilecall %d\n", whilecall());
    printf("sw %d\n", sw(41));
    printf("dobrk %d %d\n", dowhile_brk(30), dowhile_brk(5));
    printf("bytes %d\n", bytes());
    printf("inf %d %d\n", infinite_until(100), infinite_until(-5));
    printf("twoexits %d %d\n", twoexits(64), twoexits(3));
    printf("mod %d\n", mod_iv(20));
    printf("widen %lld\n", widen(64));
    for (i = 0; i < 64; i += 9) printf("%d ", gc[i]);
    printf("\n");
    return 0;
}
