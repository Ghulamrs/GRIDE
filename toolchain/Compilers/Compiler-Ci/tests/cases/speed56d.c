/* Functions that call themselves, taken into themselves some levels deep, and values both ways out of a test copy. */
#include <stdio.h>
static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static int ack(int m, int n) { if (m == 0) return n + 1; if (n == 0) return ack(m - 1, 1); return ack(m - 1, ack(m, n - 1)); }
static unsigned mix(int n, unsigned a, unsigned b, double w) { if (n <= 0) return a ^ b ^ (unsigned)(int)w; return mix(n - 1, a * 3 + b, b ^ a >> 2, w * 1.25) + mix(n - 3, b, a, w + 1); }
static int odd(int n); static int even(int n) { return n == 0 ? 1 : odd(n - 1); } static int odd(int n) { return n == 0 ? 0 : even(n - 1); }
static int moves; static void hanoi(int n, int a, int b, int c, char *log) { if (n == 0) return; hanoi(n - 1, a, c, b, log); log[moves++ % 64] = (char)('a' + a * 3 + b); hanoi(n - 1, c, b, a, log); }
static int depth(const int *l, const int *r, int k) { int a, b; if (k < 0) return 0; a = depth(l, r, l[k]); b = depth(l, r, r[k]); return 1 + (a > b ? a : b); }
static int walk(int n, int s) { int t = 0; while (n > 1) { t += walk(n - 1, s + 1); n -= 2; if (t > 1000) return t - s; } return t + n + s; }
int main(void) {
    static const int l[7] = { 1, 3, 5, -1, -1, 6, -1 }, r[7] = { 2, 4, -1, -1, -1, -1, -1 }; char log[65] = { 0 }; int i, s = 0;
    for (i = -2; i < 26; i++) s = s * 31 + fib(i); printf("%d %d\n", s, fib(24)); printf("%d %d %d\n", ack(0, 4), ack(2, 6), ack(3, 4));
    printf("%u %u\n", mix(12, 1, 2, 0.5), mix(17, 7, 9, 3)); printf("%d %d %d\n", even(41), odd(41), even(1000));
    hanoi(7, 0, 1, 2, log); printf("%d %s\n", moves, log); printf("%d\n", depth(l, r, 0)); for (i = 0; i < 16; i++) printf("%d ", walk(i, i & 3)); printf("\n");
    return 0;
}
