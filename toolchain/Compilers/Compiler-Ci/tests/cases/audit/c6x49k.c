/* c6x49k: the wide loops again, as the loop buffer runs them, and a floating value made unsigned in line.
   Halves multiplied and shifted (by 2, by 4, by 15; signed and unsigned shifts), words subtracted and made
   absolute, floats stored back to the array they came from, every count from 0 to 70 at four starts; and
   (unsigned) of floats and doubles from 0 up to the last below 2^32. One checksum. */
#include <stdio.h>
#define N 96
short sa[N + 8], sb[N + 8];
int ia[N + 8], ib[N + 8];
float fa[N + 8], fb[N + 8];
static unsigned mix(unsigned h, unsigned v) { return (h ^ v) * 16777619u + (h >> 13); }
int dot2(const short *a, const short *b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * b[i] >> 2; return s; }
int dot4(const short *a, const short *b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * b[i] >> 4; return s; }
int dot15(const short *a, const short *b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * b[i] >> 15; return s; }
unsigned dotu(const short *a, const short *b, int n) { int i; unsigned s = 0; for (i = 0; i < n; i++) s += (unsigned)(a[i] * b[i]) >> 3; return s; }
unsigned gap(const int *a, const int *b, int n) { int i; unsigned s = 0; for (i = 0; i < n; i++) { int d = a[i] - b[i]; s += (unsigned)(d < 0 ? -d : d); } return s; }
void axpy(float *y, const float *x, int n) { int i; for (i = 0; i < n; i++) y[i] = y[i] * 0.5f + x[i]; }
int own4(void) { int i, s = 0; for (i = 0; i < N; i++) s += sa[i] * sb[i] >> 4; return s; }
unsigned ownGap(void) { int i; unsigned s = 0; for (i = 0; i < N; i++) { int d = ia[i] - ib[i]; s += (unsigned)(d < 0 ? -d : d); } return s; }
void ownAxpy(void) { int i; for (i = 0; i < N; i++) fb[i] = fb[i] * 0.5f + fa[i]; }
volatile float fv[] = { 0.0f, 0.5f, 0.99f, 1.0f, 77.9f, 65535.5f, 16777216.0f, 2147483520.0f, 2147483648.0f, 2147483904.0f, 3e9f, 4294967040.0f };
volatile double dv[] = { 0.0, 0.5, 0.999999, 1.0, 77.9, 65535.99, 2147483647.0, 2147483647.9, 2147483648.0, 2147483648.5, 3e9, 4294967294.5, 4294967295.0, 4294967295.9 };
int main(void) {
    unsigned h = 2166136261u;
    int i, n, at;
    for (i = 0; i < N + 8; i++) {
        sa[i] = (short)(i * 517 - 20000); sb[i] = (short)(30000 - i * 733);
        ia[i] = i * 100003 - 4000000; ib[i] = 3000000 - i * 77777;
        fa[i] = (float)i * 0.25f; fb[i] = (float)(N + 8 - i) * 1.5f;
    }
    for (at = 0; at < 4; at++)
        for (n = 0; n <= 70; n++) {
            h = mix(h, (unsigned)dot2(sa + at, sb + at, n));
            h = mix(h, (unsigned)dot4(sa + at, sb + 2 * at, n));
            h = mix(h, (unsigned)dot15(sa + 2 * at, sb + at, n));
            h = mix(h, dotu(sa + at, sb + at, n));
            h = mix(h, gap(ia + at, ib + at, n));
        }
    for (at = 0; at < 4; at++)
        for (n = 0; n <= 70; n += 7) {
            axpy(fb + at, fa + at, n);
            for (i = 0; i < N + 8; i++) h = mix(h, (unsigned)(fb[i] * 16.0f));
        }
    h = mix(h, (unsigned)own4());
    h = mix(h, ownGap());
    ownAxpy();
    for (i = 0; i < N + 8; i++) h = mix(h, (unsigned)(fb[i] * 16.0f));
    for (i = 0; i < (int)(sizeof fv / sizeof fv[0]); i++) h = mix(h, (unsigned)fv[i]);
    for (i = 0; i < (int)(sizeof dv / sizeof dv[0]); i++) h = mix(h, (unsigned)dv[i]);
    printf("%u\n", h);
    return 0;
}
