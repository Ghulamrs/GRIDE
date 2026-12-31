// The constants of an array element's subscripts, members and pointer sums are one displacement.
#include <cstdio>
struct P { short a; int b[3]; struct { char c; double d[2]; } in[2]; };
static P ps[4][5]; static unsigned char g[2][10][12]; static int big[64];
static int around(int z, int y, int x) { unsigned char (*b)[12] = g[z & 1]; return b[y - 1][x - 1] + 2 * b[y - 1][x] + 3 * b[y - 1][x + 1] + 5 * b[y][x - 1] + 7 * b[y][x + 1] + 11 * b[y + 1][x - 1] + 13 * b[y + 1][x] + 17 * b[y + 1][x + 1]; }
static double member(int i, int j, int k) { P *p = &ps[i][j]; return p[-1].b[k + 1] + (p + 2 - 1)->in[k].d[1 - k] + ps[i - 1][j + 1].in[1].c + ps[i][j].a; }
static int wraps(unsigned u) { return *(big + (unsigned char)(u + 250)) ; }
static int unsignedIndex(unsigned u) { return big[(u - 3) & 63] + big[u + 4294967290u + 8]; }
static int down(const int *p, long n, int i) { return *(p - i + 2) + p[-n] + *(p - 1 - i) + (int)((p + 3) - (p - i)); }
int main() {
    for (int z = 0; z < 2; z++) for (int y = 0; y < 10; y++) for (int x = 0; x < 12; x++) g[z][y][x] = (unsigned char)(z * 7 + y * 13 + x * 29);
    for (int i = 0; i < 64; i++) big[i] = i * i - 40;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 5; j++) { P &p = ps[i][j]; p.a = (short)(i * 10 + j); for (int k = 0; k < 3; k++) p.b[k] = i + j * k; for (int k = 0; k < 2; k++) { p.in[k].c = (char)(i - j); p.in[k].d[0] = i * 0.5 + k; p.in[k].d[1] = j * 0.25 - k; } }
    long s = 0; double d = 0;
    for (int z = 0; z < 3; z++) for (int y = 1; y < 9; y++) for (int x = 1; x < 11; x++) s = (s * 31 + around(z, y, x)) % 1000003;
    for (int i = 1; i < 4; i++) for (int j = 1; j < 4; j++) for (int k = 0; k < 2; k++) d = d * 1.5 + member(i, j, k);
    for (unsigned u = 6; u < 30; u++) s = (s * 7 + wraps(u) + unsignedIndex(u)) % 1000003;
    for (int i = 0; i < 9; i++) s = (s * 7 + down(big + 20, i, i)) % 1000003;
    std::printf("%ld %.6f\n", s, d); return 0;
}
