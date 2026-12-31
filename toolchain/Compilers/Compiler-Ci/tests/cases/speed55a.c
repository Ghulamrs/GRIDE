/* c90 on x86_64-linux at -O1 and -O2: loops with several counters, rotates, conversions, and functions where one loop is
   taken four elements a turn and the others are not. */
#include <stdio.h>
#include <string.h>
#define ROR(x, n) ((x) >> (n) | (x) << (32 - (n)))
static int row[101]; static char one[101], two[101]; static unsigned char field[2][20][20]; static float fa[64], fb[64];
static unsigned mix(unsigned x, unsigned y) { return (ROR(x, 7) ^ ROR(x, 18) ^ x >> 3) + (ROR(y, 17) ^ ROR(y, 19) ^ y >> 10) + (x >> 7 | y << 25) + (x << 9 | x >> 24); }
static int distance(int n) { int i, j; for (i = 0; i < n; i++) { one[i] = (char)('a' + i * i % 5); two[i] = (char)('a' + i * 3 % 7); } for (j = 0; j <= n; j++) row[j] = j;
    for (i = 1; i <= n; i++) { int diag = row[0]; row[0] = i; for (j = 1; j <= n; j++) { int up = row[j], c = diag + (one[i - 1] != two[j - 1]); if (up + 1 < c) c = up + 1; if (row[j - 1] + 1 < c) c = row[j - 1] + 1; diag = up; row[j] = c; } } return row[n]; }
static unsigned life(int turns) { int g, x, y; unsigned s = 0; for (y = 1; y < 19; y++) for (x = 1; x < 19; x++) field[0][y][x] = (unsigned char)((x * y + x) % 3 == 0);
    for (g = 0; g < turns; g++) for (y = 1; y < 19; y++) for (x = 1; x < 19; x++) { unsigned char (*b)[20] = field[g & 1]; int n = b[y - 1][x - 1] + b[y - 1][x] + b[y - 1][x + 1] + b[y][x - 1] + b[y][x + 1] + b[y + 1][x - 1] + b[y + 1][x] + b[y + 1][x + 1];
        field[(g & 1) ^ 1][y][x] = (unsigned char)(n == 3 || (n == 2 && b[y][x])); }
    for (y = 1; y < 19; y++) for (x = 1; x < 19; x++) s = s * 3 + field[turns & 1][y][x]; return s; }
static unsigned both(int n) { unsigned s[8], h[8]; int i, k; for (i = 0; i < 8; i++) h[i] = i * 77u; for (k = 0; k < n; k++) { for (i = 0; i < 8; i++) s[i] = h[i]; for (i = 0; i < 64; i++) { unsigned t = s[7] + ROR(s[4], 6) + (s[4] & s[5]) + i; s[7] = s[6]; s[6] = s[5]; s[5] = s[4]; s[4] = s[3] + t; s[3] = s[2]; s[2] = s[1]; s[1] = s[0]; s[0] = t; } for (i = 0; i < 8; i++) h[i] += s[i]; } return h[0] ^ h[3] ^ h[7]; }
static double floats(int n) { int i; double s = 0; for (i = 0; i < 64; i++) { fa[i] = (float)i; fb[i] = 1.0f / (i + 1); } for (i = 0; i < 64; i++) fb[i] = fb[i] * 0.5f + fa[i]; for (i = 1; i <= n; i++) s += 1.0 / i + fb[i & 63] + (double)(unsigned)i; return s; }
static int select3(int n) { int i, lo = 1000, hi = -1000, k = 0, both_ = 0; for (i = 0; i < n; i++) { int v = i * 37 % 101 - 50; if (v < lo) lo = v; if (v > hi) hi = v; k += v > 0 ? 2 : v < -20 ? 5 : 1; both_ += (v > 3) + (v > 3 ? i : -i); } return lo * 1000 + hi + k * 7 + both_; }
int main(void) { unsigned h = 0, i; for (i = 0; i < 200; i++) h = h * 31 + mix(i * 2654435761u, h); printf("%u %d %d\n", h, distance(100), distance(1)); printf("%u %u %u %u\n", life(7), life(8), both(1), both(9)); printf("%.6f %d %d\n", floats(500), select3(500), select3(1)); return 0; }
