// The C6747 at -O2: a scaled index k = i * size, read as an address and then written under a predicate (`if (c) k = 0;`
// made `[c] MVK 0, k`) and read after it. foldScaledIndex took the predicated write for k's end and folded the scale
// into the load, dropping the SHL; inductionPointers did the same in a loop, stepping a pointer in the SHL's place.
// Where the predicate was false k was whatever its register held. Wrong up to cpp11 2.13; the expected output is the
// source's own arithmetic, which cpp11 prints at -O0 and -O1 on the C6747.
#include <stdio.h>
int words(int *a, int i, int c) {
    int k = i * 4;
    int x = *(int *)((char *)a + k);
    if (c) k = 0;
    return x + k;
}
int halves(short *h, int i, int c) {
    int k = i * 2;
    int x = *(short *)((char *)h + k);
    if (c > 1) k = -1;
    return x * 1000 + k;
}
double doubles(double *d, int i, int c) {
    int k = i * 8;
    double x = *(double *)((char *)d + k);
    if (c < 0) k = 5;
    return x + k;
}
int loop(int *a, int n) {
    int s = 0, t = 0;
    for (int i = 0; i < n; i++) {
        int k = i * 4;
        s += *(int *)((char *)a + k);
        if (a[i] & 1) k = 1;
        t += k;
    }
    return s * 1000 + t;
}
int a[8] = { 10, 21, 30, 43, 50, 60, 71, 80 };
short h[6] = { -3, 7, 11, -250, 32767, 9 };
double d[5] = { 1.5, -2.25, 1e3, 0.5, -8.0 };
volatile int v[6] = { 3, 0, 1, 2, -1, 8 };
int main() {
    printf("%d %d\n", words(a, v[0], v[1]), words(a, v[0], v[2]));
    printf("%d %d\n", halves(h, v[0], v[2]), halves(h, v[0], v[3]));
    printf("%g %g\n", doubles(d, v[3], v[2]), doubles(d, v[3], v[4]));
    printf("%d\n", loop(a, v[5]));
    return 0;
}
