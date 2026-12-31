// A function with more live values than registers keeps the busy ones in registers and the rest in the frame.
#include <cstdio>
typedef unsigned long long U; typedef long long L;
static U mix(const U *a, int n) {
    U s0 = 1, s1 = 2, s2 = 3, s3 = 4, s4 = 5, s5 = 6, s6 = 7, s7 = 8, s8 = 9, s9 = 10, sa = 11, sb = 12; L left = n; U hits = 0;
    while (left > 0) {
        const U x = a[n - left], y = x ^ s0;
        if (y == 77) hits += 3;
        if (left != 5) hits += s1 & 1;
        U t = s0; s0 = s1 + x; s1 = s2 ^ y; s2 = s3 + (x << 3); s3 = s4 - y; s4 = s5 * 3; s5 = s6 + s0; s6 = s7 ^ (s1 >> 5);
        s7 = s8 + s2; s8 = s9 - s3; s9 = sa ^ s4; sa = sb + s5; sb = t + s6;
        hits += s7 < 1000; left--;
    }
    return s0 + 3 * s1 + 5 * s2 + 7 * s3 + 11 * s4 + 13 * s5 + 17 * s6 + 19 * s7 + 23 * s8 + 29 * s9 + 31 * sa + 37 * sb + hits;
}
static int counts(L a, L b) { L n = 0; for (L i = a; i != b; i++) { if (i == 3) n += 100; if (i > 4000000000LL) n++; if (i >= -2) n += 2; } return (int)n; }
static double turns(int n) { double s = 0; for (int i = 1; i <= n; i++) s += 1.0 / i + (float)(i * 3) / 7 + (double)(unsigned)i; return s; }
int main() {
    U a[40]; for (int i = 0; i < 40; i++) a[i] = i * 0x9e3779b97f4a7c15ULL;
    std::printf("%llx %llx\n", mix(a, 40), mix(a + 3, 7));
    std::printf("%d %d\n", counts(-10, 20), counts(3999999990LL, 4000000010LL));
    std::printf("%.9f\n", turns(1000));
    return 0;
}
