/* The C6747 at -O1 and -O2. A scan of one block - `while (a[i] < p) i++` - loads in its branch's packet, from a base
   moved by the step, and tests in the branch's last slot; the load that follows the scan takes its first slot on the
   way out. Words, halves and bytes, up and down, by one and by more, scans that run no turn and scans that follow
   each other. What is live after each is printed. As cl prints them. */
#include <stdio.h>

int wa[40]; short ha[40]; unsigned short hu[40]; signed char ba[40]; unsigned char bu[40];

static void quick(int *a, int lo, int hi) {
    int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    while (i <= j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; }
    }
    if (lo < j) quick(a, lo, j);
    if (i < hi) quick(a, i, hi);
}
static int up(const int *a, int i, int p) { while (a[i] < p) i++; return i * 1000 + a[i]; }
static int down(const int *a, int j, int p) { while (a[j] > p) j--; return j * 1000 + a[j]; }
static int by3(const int *a, int i, int p) { while (a[i] != p) i += 3; return i; }
static int halves(const short *a, int i, int p, const unsigned short *b, int j) {
    while (a[i] < p) i++;
    while (b[j] > 40000u) j -= 2;
    return i * 100 + j + a[i] + b[j];
}
static int bytes(const signed char *a, int i, const unsigned char *b, int j) {
    while (a[i] < 0) i++;
    while (b[j] >= 200) j--;
    while (a[i] >= 0) i += 4;
    return i * 100 + j + a[i] * 7 + b[j];
}
static int both(const int *a, int n, int p) {           /* the second scan's first load is the first one's way out */
    int i = 0, j = n - 1, turns = 0;
    while (i < j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        turns++;
        if (i < j) { i++; j--; }
    }
    return turns * 10000 + i * 100 + j;
}
static int same(int *a, int i) {                        /* the scan's test reads its index too */
    while (a[i] > i) i++;
    return i;
}

int main(void) {
    int i, s, t;
    unsigned r = 12345u;
    for (i = 0; i < 40; i++) {
        r = r * 1103515245u + 12345u;
        wa[i] = (int)(r >> 16) % 1000 - 300; ha[i] = (short)(i * 37 - 400); hu[i] = (unsigned short)(65000 - i * 1500);
        ba[i] = (signed char)(i < 9 ? i - 10 : (i * 11) % 23); bu[i] = (unsigned char)(i * 6 + 20);
    }
    wa[39] = 5000; wa[0] = -5000;
    s = up(wa, 0, -300); t = up(wa, 0, 5000); printf("%d %d", s, t); s = up(wa, 39, 0); t = up(wa, 5, wa[5]); printf(" %d %d\n", s, t);
    s = down(wa, 39, 700); t = down(wa, 39, -5000); printf("%d %d", s, t); s = down(wa, 0, 0); t = down(wa, 20, wa[20]); printf(" %d %d\n", s, t);
    wa[30] = 77777; s = by3(wa, 0, 77777); t = by3(wa, 30, 77777); printf("%d %d\n", s, t);
    s = halves(ha, 0, 0, hu, 39); t = halves(ha, 30, -1, hu, 38); printf("%d %d\n", s, t);
    ba[36] = -1; ba[37] = -3;
    s = bytes(ba, 0, bu, 39); t = bytes(ba, 12, bu, 20); printf("%d %d\n", s, t);
    s = both(wa, 40, 100); t = both(wa, 40, -5000); printf("%d %d", s, t); s = both(wa, 2, 0); printf(" %d\n", s);
    for (i = 0; i < 40; i++) wa[i] = 39 - i;
    s = same(wa, 0); t = same(wa, 30); printf("%d %d\n", s, t);
    for (i = 0; i < 40; i++) { r = r * 1103515245u + 12345u; wa[i] = (int)(r >> 12) & 0xff; }
    quick(wa, 0, 39);
    for (i = 0, s = 0; i < 40; i++) s = s * 3 + wa[i];
    printf("%d %d %d %d\n", wa[0], wa[20], wa[39], s);
    return 0;
}
