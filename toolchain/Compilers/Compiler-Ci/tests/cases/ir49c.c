/* ir49c.c - Setup 1.10.49, the optimizer group's core (T1b): what the second round of the passes changes, each
   printed so that a wrong transformation shows in the output.
   - GVN's loads across blocks: a value read again after branches and loops that write nothing it holds, after a
     store to another object, after a call (which must read again), through a pointer that may be another's
   - division and remainder by constants as multiplies: signed and unsigned, positive and negative divisors, the
     extremes of int
   - switches as bit tests: one, two and three places, values below, inside and above the range
   - calls of many arguments (the allocator's hints toward the ABI's registers), ints and doubles mixed
   - a loop whose join copies back what its arms computed (the out-of-SSA sinking)
   - a second test of a condition already branched on (its select made the value each way in picks), in a loop
     and out of one */
#include <stdio.h>

static int g[8], h[8];
static int calls;

static void touch(void) { calls++; g[1] += 100; }

static int reload(int *a, int n) {
    int x = a[0], s = 0, i;
    for (i = 1; i < n; i++)
        if (a[i] > x) s += a[i]; else s -= a[i];
    return s + a[0] * 3;              /* a[0] again: nothing in the loop wrote it */
}

static int reloadStore(int *a, int *b) {
    int x = a[2];
    b[3] = 77;                         /* b may be a: a[2] must not be taken from x when they meet */
    return x + a[2];
}

static int reloadGlobal(int k) {
    int x = g[1];
    h[1] = k;                          /* another object: g[1] still x */
    if (k > 3) x += g[1]; else x -= g[1];
    touch();                           /* a call: g[1] read again after it */
    return x + g[1];
}

static int reloadLocal(int k) {
    int t[4], r, i;
    for (i = 0; i < 4; i++) t[i] = k * (i + 1);
    r = t[2];
    touch();                           /* a call cannot reach t */
    r += t[2];
    t[2] = 5;
    return r + t[2] + t[1];
}

static int swapLoop(int *a, int n) {
    int i = 0, j = n - 1, p = a[n / 2], t;
    while (i <= j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; }
    }
    return i * 10 + j;
}

static unsigned sdiv(int x) {
    return (unsigned)(x / 7) + (unsigned)(x / -3) * 3u + (unsigned)(x / 10) * 5u + (unsigned)(x / 1000) * 7u + (unsigned)(x / 641) * 11u +
           (unsigned)(x / 6) * 13u + (unsigned)(x / 2147483647) * 17u + (unsigned)(x / -1000) * 19u;
}
static unsigned srem(int x) {
    return (unsigned)(x % 7) + (unsigned)(x % -3) * 3u + (unsigned)(x % 10) * 5u + (unsigned)(x % 1000) * 7u + (unsigned)(x % 641) * 11u +
           (unsigned)(x % 6) * 13u + (unsigned)(x % 2147483647) * 17u + (unsigned)(x % -1000) * 19u;
}
static unsigned udiv(unsigned x) { return x / 7u + x / 10u + x / 3u + x / 1000003u + x / 0xfffffffbu + x / 0x80000001u + x / 25u; }
static unsigned urem(unsigned x) { return x % 7u + x % 10u + x % 3u + x % 1000003u + x % 0xfffffffbu + x % 0x80000001u + x % 25u; }

static int vowel(int c) {
    switch (c) { case 'a': case 'e': case 'i': case 'o': case 'u': return 1; case 'z': case 'y': return 2; case 'q': return 3; }
    return 0;
}
static int small(int c) {
    switch (c) { case 2: case 3: case 5: case 7: case 11: case 13: case 17: case 19: case 23: case 29: case 31: return 1; }
    return 0;
}
static int wide(unsigned c) {
    switch (c) { case 40: case 50: case 60: case 70: case 80: return 10; case 45: case 55: case 65: case 75: case 95: return 20; }
    return -1;
}

static int many(int a, int b, int c, int d, int e, int f, int g2) { return a - b + c * d - e + f * g2; }
static double mixed(int a, double b, int c, double d, double e) { return a * b + c * d - e; }
static double callMany(int k) {
    return many(k, k + 1, k + 2, k + 3, k + 4, k + 5, k + 6) + mixed(k, 0.5, k + 1, 1.25, 2.0) + mixed(1, 2.0, 3, 4.0, 5.0);
}

static int twice(int a, int b) {
    int r, s;
    if (a > b) r = g[a & 7]; else r = h[b & 7] + 1;
    s = 0;
    if (a > b) s = a - b;              /* decided above: a - b on the first way in, 0 on the second */
    return r * 100 + s;
}
static int loopTwice(int n) {
    int i, t = 0, u, c;
    for (i = 0; i < n; i++) {
        c = i % 3 == 0;
        if (c) t += g[i & 7]; else t -= h[i & 7];
        u = c ? 5 : 7;
        if (i > 4 && c) u += i;        /* known only on one way in: stays a test */
        t += u;
    }
    return t;
}

static unsigned machine(void) {
    static unsigned char code[] = { 1, 3, 1, 5, 3, 2, 1, 7, 3, 2, 4, 0, 5 };
    int stack[16], pc = 0, sp = 1, left = 50, op;
    stack[0] = 1;
    for (;;) {
        op = code[pc++];
        switch (op) {
        case 1: stack[sp++] = code[pc++]; break;
        case 2: sp--; stack[sp - 1] += stack[sp]; break;
        case 3: stack[0] = (int)((unsigned)stack[0] * 31u + (unsigned)stack[sp - 1]); break;
        case 4: pc = --left > 0 ? code[pc] : pc + 1; if (left > 0) sp = 1; break;
        default: return (unsigned)stack[0];
        }
    }
}

int main(void) {
    static const int xs[] = { 0, 1, -1, 6, -6, 7, -7, 13, -13, 99, -99, 1000, -1000, 641, 12345678, -12345678,
                              2147483647, -2147483647 - 1, 2147483646, -2147483646 };
    static const unsigned us[] = { 0u, 1u, 6u, 7u, 999u, 1000003u, 2147483647u, 2147483648u, 2147483649u,
                                   4294967290u, 4294967291u, 4294967295u, 123456789u };
    int a[10] = { 5, 9, 2, 8, 1, 7, 3, 6, 4, 0 }, i;
    const char *text = "the quick brown fox jumps over the lazy dog; zany quays";
    int counts[4] = { 0, 0, 0, 0 };
    unsigned long sum;

    printf("reload %d %d\n", reload(a, 10), reload(a + 3, 5));
    printf("store %d %d\n", reloadStore(a, a + 5), reloadStore(a, a - 1));
    printf("global %d %d calls %d\n", reloadGlobal(2), reloadGlobal(9), calls);
    printf("local %d %d calls %d\n", reloadLocal(3), reloadLocal(-4), calls);
    printf("swap %d:", swapLoop(a, 10));
    for (i = 0; i < 10; i++) printf(" %d", a[i]);
    printf("\n");

    for (i = 0; i < (int)(sizeof xs / sizeof xs[0]); i++) printf("s %d: %u %u\n", xs[i], sdiv(xs[i]), srem(xs[i]));
    for (i = 0; i < (int)(sizeof us / sizeof us[0]); i++) printf("u %u: %u %u\n", us[i], udiv(us[i]), urem(us[i]));

    for (i = 0; text[i] != 0; i++) counts[vowel(text[i])]++;
    printf("vowels %d %d %d %d\n", counts[0], counts[1], counts[2], counts[3]);
    sum = 0;
    for (i = -5; i < 70; i++) sum = sum * 3 + (unsigned long)small(i) + (unsigned long)(wide((unsigned)i + 30u) + 1);
    printf("switch %lu %d %d %d\n", sum, wide(0u), wide(4000000000u), small(-2147483647 - 1));

    printf("calls %.3f %.3f\n", callMany(3), callMany(-11));
    printf("machine %u\n", machine());
    printf("twice %d %d %d %d\n", twice(5, 2), twice(2, 5), twice(3, 3), twice(-1, -9));
    printf("loop twice %d %d %d\n", loopTwice(0), loopTwice(7), loopTwice(40));
    return 0;
}
