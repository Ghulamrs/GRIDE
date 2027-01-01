/* Rotations by constants and by variables, and more values alive at once than there are registers, across calls. */
#include <stdio.h>
typedef unsigned int u32; typedef unsigned long long u64;
static volatile int one = 1;
static u32 rl(u32 x, int n) { return x << n | x >> (32 - n); }
static u32 rv(u32 x, int n) { return x << (n & 31) | x >> (-n & 31); }
static u64 rq(u64 x, int n) { return x << n | x >> (64 - n); }
static u32 near(u32 x) { return (x << 7 | x >> 24) + (x << 8 | (u32)((int)x >> 24)); }
static int call(int a, int b) { return one ? a * 7 - b : a; }
static int many(int a, int b, int c, int d, int e, int f) {
    int g = a * b, h = b * c, i = c * d, j = d * e, k = e * f, l = f * a, m = a - d, n = b - e, o = c - f, s = 0, t;
    for (t = 0; t < 9; t++) { s += call(g, h) + i; g ^= call(j, k); h += l - m; i -= call(n, o); j += g; k ^= h; l += i; m += j & 7; n -= k & 3; o += s; }
    return a + b * 2 + c * 3 + d * 5 + e * 7 + f * 11 + g + h + i + j + k + l + m + n + o + s;
}
static double doubles(double a, double b, int n) { double c = a + b, d = a - b, e = a * b, f = a / b, g = c * d, h = e - f, i = g + h, s = 0; int k; for (k = 0; k < n; k++) { s += c * d - e; c += f; d -= g / 8; e += call(k, 1); f += h / 16; g -= i / 32; h += 1; i += s / 1024; } return a + b + c + d + e + f + g + h + i + s; }
int main(void) {
    u32 x = 0x80000001u, s = 0; u64 q = 0x8000000000000003ull; int n;
    s = s * 31 + rl(x, 1); s = s * 31 + rl(x, 13); s = s * 31 + rl(x, 31); s = s * 31 + near(x); printf("%u\n", s);
    for (n = 0; n < 70; n++) { x = rv(x, n) + (u32)n; s = s * 31 + x; } printf("%u %u\n", x, s);
    q = rq(q, 1) ^ rq(q, 63) ^ rq(q, 32); printf("%u %u\n", (u32)(q >> 32), (u32)q);
    printf("%d %d\n", many(1, 2, 3, 4, 5, 6), many(-9, 8, 77, -6, 5, 1000)); printf("%.6f\n", doubles(3.5, 1.25, 11));
    return 0;
}
