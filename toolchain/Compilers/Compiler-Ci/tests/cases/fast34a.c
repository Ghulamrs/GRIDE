/* c90 1.34: small functions walked in place at -O1 as at -O2, their locals in the registers the caller leaves over
   and the constants their calls give them, and `c ? a : b` between two leaves as a cmov - each as cl prints it. */
#include <stdio.h>

static int least(int a, int b) { return a < b ? a : b; }
static int most(int a, int b) { return a > b ? a : b; }
static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static unsigned uleast(unsigned a, unsigned b) { return a < b ? a : b; }
static unsigned umost(unsigned a, unsigned b) { return a >= b ? a : b; }
static long long lmost(long long a, long long b) { return a > b ? a : b; }
static unsigned long long ulmost(unsigned long long a, unsigned long long b) { return a > b ? a : b; }
static char cpick(char a, char b) { return a <= b ? b : a; }
static short spick(short a, short b, short c) { return a == b ? c : a != c ? b : a; }
static int *plow(int *p, int *q) { return p < q ? p : q; }
static int bump(int x, int k) { k = k + 1; return x + k; }
static int steps(int x, int k) { k++; return x * k; }
static int local3(int a, int b) { int t = a - b; int u = t < 0 ? -t : t; return u + (t > 0 ? 1 : -1); }
static unsigned umask(unsigned x, unsigned m) { return (x & m) == m ? x : m; }
static int nested(int a, int b, int c) { return a < b ? (b < c ? c : b) : (a < c ? a : c); }
static int five(int a, int b, int c, int d, int e) { return a + least(b, c) * 0 + (d < e ? d : e) + b - c; }
static int deref(const int *p) { return p != 0 ? *p : -7; }
static int neg(int a) { return a < -5 ? -5 : a > -1000 ? a : -1000; }
static long long lneg(long long a) { return a < -3000000000LL ? -3000000000LL : a; }

int data[16] = { 5, -3, 70000, 0, -1000000000, 1000000000, 12, 12, -1, 1, 999, 1001, 59999, 60001, -60001, 3 };
unsigned udata[8] = { 0u, 1u, 0x7fffffffu, 0x80000000u, 0xffffffffu, 12345u, 0xfffffffeu, 2u };

/* few locals of its own: the leaves's locals are in registers here */
static long long light(void) {
    int i;
    long long t = 0;
    for (i = 1; i < 16; i++)
        t += (long long)clamp(data[i], -100, 100) + nested(data[i], data[i - 1], i) + local3(data[i] & 255, i) +
             spick((short)data[i], (short)i, (short)3) + bump(data[i] & 15, i) + umask((unsigned)data[i], 3u) +
             uleast((unsigned)data[i], 7u) + lneg((long long)data[i] * -5) + *plow(&data[i], &data[i - 1]);
    return t;
}

int main(void) {
    int i, k;
    long long s = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0;
    unsigned us = 0;
    long long ls = 0;
    unsigned long long uls = 0;
    int x = 4;
    for (i = 1; i < 16; i++) {
        s += (long long)clamp(data[i], 1000, 60000) + least(data[i], data[i - 1]) - most(data[i - 1], data[i]);
        s2 += (long long)clamp(data[i], -10, 10) + nested(data[i], data[i - 1], i * 1000);
        s3 += (long long)bump(data[i] & 255, 7) + steps(i, 3) + local3(data[i] & 4095, data[i - 1] & 4095);
        s4 += (long long)least(data[i], most(data[i - 1], i)) + most(least(data[i - 1], i), data[i]);
        s5 += (long long)five(i, data[i] & 7, i & 3, data[i] & 63, data[i - 1] & 63) + neg(data[i]);
        s6 += (long long)cpick((char)data[i], (char)data[i - 1]) + spick((short)data[i], (short)(i & 3), (short)(data[i - 1] & 3));
        ls += lmost((long long)data[i] * 1000, (long long)data[i - 1] * -1000) + lneg((long long)data[i] * 4);
        uls += ulmost((unsigned long long)(unsigned)data[i] << 20, (unsigned long long)(unsigned)data[i - 1]);
    }
    for (i = 1; i < 8; i++) us += uleast(udata[i], udata[i - 1]) + umost(udata[i], udata[i - 1]) + umask(udata[i], 0x80000001u) + uleast(udata[i], 0x80000000u);
    for (k = 0; k < 4; k++) s += (long long)least(k, data[k]) + clamp(k * 3, 2, 7);
    printf("%lld %lld %lld %lld %lld %lld\n", s, s2, s3, s4, s5, s6);
    printf("%u %lld %llu\n", us, ls, uls);
    printf("%d %d %d\n", *plow(&data[3], &data[2]) , *plow(&data[1], &data[9]), deref(&x) + deref(0));
    printf("%lld\n", light());
    printf("%d %d %d %d\n", least(-1, 1), most(-1, 1), clamp(-5, -4, 4), clamp(5, -4, 4));
    return 0;
}
