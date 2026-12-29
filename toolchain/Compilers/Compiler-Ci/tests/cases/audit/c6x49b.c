/* The C6747 at -O1 and -O2. A branch whose target is a step, a test and a second branch takes them into its own slots,
   the second branch among them (a scan that skips: `if (!a[i]) continue`); a loop of one block tests in its last slot;
   a stepped loop's entry is one test where the bound and the step are small, and the loop as written where they are
   not; and a function that touches volatile storage is scheduled, each access of its memory kept, once and in its
   order. What is live after each loop is printed. As cl prints them. */
#include <stdio.h>
#include <string.h>

char flags[600]; int ia[64]; unsigned char ub[64]; short sa[64];
volatile int ticks; volatile unsigned status; volatile unsigned char port[8];
struct Device { volatile unsigned ctl; volatile unsigned data; unsigned plain; } dev;
volatile int *volatile where = &ticks;

static int sieve(int n) {
    int i, j, count = 0;
    memset(flags, 1, sizeof flags);
    for (i = 2; i < n; i++) if (flags[i]) { count++; for (j = i + i; j < n; j += i) flags[j] = 0; }
    return count;
}
static int skips(const int *a, int n, int *last) {
    int i, hits = 0, at = -1;
    for (i = 0; i < n; i++) { if (a[i] == 0) continue; hits++; at = i; }
    *last = at;
    return hits;
}
static int runs(const unsigned char *a, int n) {         /* two scans that hand over to each other */
    int i = 0, r = 0;
    while (i < n) { while (i < n && a[i] == 0) i++; if (i < n) r++; while (i < n && a[i] != 0) i++; }
    return r * 100 + i;
}
static unsigned stepped(int from, int n, int step, int *end) {
    int j; unsigned s = 7;
    for (j = from; j < n; j += step) s = s * 3 + (unsigned)j;
    *end = j;
    return s;
}
static unsigned steppedTo(int from, int n, int step, int *end) {     /* while j <= n */
    int j; unsigned s = 1;
    for (j = from; j <= n; j += step) s += (unsigned)j ^ (s << 1);
    *end = j;
    return s;
}
static int strike(char *a, int from, int n, int step) {
    int j, k = 0;
    for (j = from; j < n; j += step) { a[j] = (char)(a[j] + 1); k++; }
    return k;
}
static int poll(int limit) {                /* a flag something else sets: read every turn */
    int n = 0;
    while (!(status & 4u) && n < limit) { n++; ticks += 2; if (ticks >= 10) status |= 4u; }
    return n;
}
static unsigned device(int n) {
    int i; unsigned got = 0;
    dev.ctl = 1u;
    for (i = 0; i < n; i++) { dev.data = (unsigned)i * 3u; got += dev.data + dev.ctl; dev.ctl <<= 1; if (dev.ctl & 0x10u) dev.ctl = 1u; }
    dev.plain = got ^ dev.data;
    return got + dev.plain;
}
static int ports(void) {
    int i, s = 0;
    for (i = 0; i < 8; i++) port[i] = (unsigned char)(i * 37 + 5);
    for (i = 0; i < 8; i++) { if (port[i] & 1) s += port[i]; else s -= port[i] >> 1; port[7 - i] ^= (unsigned char)s; }
    return s + port[0] + port[7];
}
static int through(int n) {
    int i;
    for (i = 0; i < n; i++) { *where += i; if (*where > 20) where = &ticks; }
    return *where + ticks;
}

int main(void) {
    int i, last, end, e2;
    unsigned u;
    printf("%d %d %d %d\n", sieve(2), sieve(3), sieve(100), sieve(600));
    for (i = 0; i < 64; i++) { ia[i] = (i * 7) % 5 == 0 ? 0 : i + 1; ub[i] = (unsigned char)((i / 3) % 3 == 0 ? 0 : i); sa[i] = (short)(i * 100 - 3000); }
    i = skips(ia, 64, &last); printf("%d %d", i, last);
    i = skips(ia, 1, &last); printf(" %d %d", i, last);
    i = skips(ia, 0, &last); printf(" %d %d", i, last);
    printf(" %d %d %d %d\n", runs(ub, 64), runs(ub, 3), runs(ub, 4), runs(ub, 0));
    u = stepped(0, 100, 1, &end); printf("%u %d", u, end);
    u = stepped(5, 1000, 7, &end); printf(" %u %d", u, end);
    u = stepped(3, 3, 1, &end); printf(" %u %d", u, end);
    u = stepped(-50, 50, 3, &end); printf(" %u %d", u, end);
    u = stepped(0, 16777215, 1048576, &end); printf(" %u %d", u, end);
    u = stepped(0, 16777216, 1048576, &end); printf(" %u %d", u, end);
    u = stepped(1, 0x7e000000, 0x01000000, &end); printf(" %u %d", u, end);
    u = stepped(0x7ff00000, 0x7ffe0001, 0x00010000, &end); printf(" %u %d", u, end);
    u = stepped(-2000000000, -1999999000, 37, &end); printf(" %u %d\n", u, end);
    u = steppedTo(0, 99, 1, &end); printf("%u %d", u, end);
    u = steppedTo(10, 10, 4, &end); printf(" %u %d", u, end);
    u = steppedTo(10, 9, 4, &end); printf(" %u %d", u, end);
    u = steppedTo(0, 16777215, 65536, &end); printf(" %u %d", u, end);
    u = steppedTo(100, 0x6ffffe00, 0x10000000, &end); printf(" %u %d\n", u, end);
    memset(flags, 0, sizeof flags);
    e2 = 0;
    for (i = 1; i < 40; i++) e2 += strike(flags, i, 600 - i, i) * i;
    for (i = 0, last = 0; i < 600; i++) last = last * 31 + flags[i];
    printf("%d %d %d %d\n", e2, last, strike(flags, 590, 600, 1), strike(flags, 0, 600, 599));
    i = poll(100); printf("%d %d %u", i, (int)ticks, (unsigned)status);
    status = 0; i = poll(2); printf(" %d %d %u\n", i, (int)ticks, (unsigned)status);
    u = device(0); printf("%u", u); u = device(1); printf(" %u", u); u = device(9); printf(" %u %u\n", u, (unsigned)(dev.ctl + dev.data + dev.plain));
    i = ports(); printf("%d %d %d\n", i, (int)port[3], (int)port[4]);
    ticks = 0; i = through(5); printf("%d", i); i = through(9); printf(" %d %d\n", i, (int)ticks);
    return 0;
}
