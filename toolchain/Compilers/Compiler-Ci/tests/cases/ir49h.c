/* An argument nobody reads takes no register from one that is read. */
#include <stdio.h>
static unsigned h = 17;
static void mix(int v) { h = (h ^ (unsigned)v) * 16777619u; h ^= h >> 13; }

int second(int a, int b) {
    int c = 2, d = 16, e = 7, i = 0, j = 0;
    b = a;
    do { for (j = 0; j < 10; j++) { } } while (--i > 0);
    mix(a); mix(b); mix(c); mix(d); mix(e); mix(i); mix(j);
    return c;
}

int main(void) {
    mix(second(65535, 1000)); printf("%08x\n", h);
    mix(second(255, -1)); printf("%08x\n", h);
    return 0;
}
