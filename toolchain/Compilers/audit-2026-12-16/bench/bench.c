#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned int u32;
#define N 1024
short xs[N], hs[32]; float fa[N], fb[N]; double da[64], db[64], dc[64]; int ia[N]; u8 bytes[4096]; u32 crc_tab[256]; char text[2048];
int fir(const short *x, const short *h, int n, int taps) { int i, j, acc = 0; for (i = 0; i + taps <= n; i++) { int s = 0; for (j = 0; j < taps; j++) s += x[i + j] * h[j]; acc += s >> 8; } return acc; }
int dot16(const short *a, const short *b, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i] * b[i]; return s; }
float dotf(const float *a, const float *b, int n) { float s = 0; int i; for (i = 0; i < n; i++) s += a[i] * b[i]; return s; }
void saxpy(float *y, const float *x, float a, int n) { int i; for (i = 0; i < n; i++) y[i] += a * x[i]; }
void matmul(double *c, const double *a, const double *b, int n) { int i, j, k; for (i = 0; i < n; i++) for (j = 0; j < n; j++) { double s = 0; for (k = 0; k < n; k++) s += a[i * n + k] * b[k * n + j]; c[i * n + j] = s; } }
u32 crc(const u8 *p, int n) { u32 c = 0xffffffffu; while (n--) c = crc_tab[(c ^ *p++) & 0xff] ^ (c >> 8); return ~c; }
void isort(int *a, int n) { int i, j, t; for (i = 1; i < n; i++) { t = a[i]; for (j = i - 1; j >= 0 && a[j] > t; j--) a[j + 1] = a[j]; a[j + 1] = t; } }
int isum(const int *a, int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i]; return s; }
void bcopy_(u8 *d, const u8 *s, int n) { while (n--) *d++ = *s++; }
int slen(const char *s) { const char *p = s; while (*p) p++; return (int)(p - s); }
int vowels(const char *s) { int n = 0; for (; *s; s++) switch (*s) { case 'a': case 'e': case 'i': case 'o': case 'u': n++; } return n; }
u32 lcg(u32 x, int n) { while (n--) x = x * 1103515245u + 12345u; return x; }
int fibr(int n) { return n < 2 ? n : fibr(n - 1) + fibr(n - 2); }
long long mul64(long long a, int n) { long long s = 1; while (n--) s = s * a + n; return s; }
u32 divs(u32 x, int n) { u32 s = 0; int i; for (i = 1; i <= n; i++) s += x / i + x % i; return s; }
int sat_add(const short *a, const short *b, short *c, int n) { int i, k = 0; for (i = 0; i < n; i++) { int s = a[i] + b[i]; if (s > 32767) { s = 32767; k++; } else if (s < -32768) { s = -32768; k++; } c[i] = (short)s; } return k; }
int main(void) {
    int i; u32 r = 1; static short cs[N];
    for (i = 0; i < 256; i++) { u32 c = i; int j; for (j = 0; j < 8; j++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1; crc_tab[i] = c; }
    for (i = 0; i < N; i++) { r = r * 1103515245u + 12345u; xs[i] = (short)(r >> 16); fa[i] = (float)((r >> 8) & 1023) / 64.0f; fb[i] = (float)((r >> 4) & 511) / 32.0f - 4; ia[i] = (int)(r >> 12) & 0xffff; }
    for (i = 0; i < 32; i++) hs[i] = (short)(i * 37 - 500);
    for (i = 0; i < 64; i++) { da[i] = i / 7.0; db[i] = 3.0 - i / 11.0; }
    for (i = 0; i < 4096; i++) bytes[i] = (u8)(i * 31 + (i >> 5));
    for (i = 0; i < 2047; i++) text[i] = (char)('a' + (i * 7) % 26); text[2047] = 0;
    printf("fir %d\n", fir(xs, hs, N, 32)); printf("dot16 %d\n", dot16(xs, xs + 1, N - 1)); printf("dotf %.3f\n", dotf(fa, fb, N));
    saxpy(fa, fb, 0.5f, N); printf("saxpy %.3f\n", fa[N / 2]); matmul(dc, da, db, 8); printf("mat %.4f\n", dc[37]);
    printf("crc %08x\n", crc(bytes, 4096)); isort(ia, 256); printf("isort %d %d\n", ia[0], ia[255]); printf("isum %d\n", isum(ia, N));
    bcopy_(bytes + 2048, bytes, 2048); printf("bcopy %d\n", bytes[4000]); printf("slen %d vowels %d\n", slen(text), vowels(text));
    printf("lcg %u\n", lcg(7, 5000)); printf("fib %d\n", fibr(18)); { long long m = mul64(3, 500); printf("mul64 %08x%08x\n", (u32)(m >> 32), (u32)m); }
    printf("divs %u\n", divs(1000000007u, 500)); printf("sat %d %d\n", sat_add(xs, xs + 7, cs, N - 7), cs[100]);
    memcpy(bytes, bytes + 100, 3000); memset(bytes + 3000, 7, 1000); printf("mem %d\n", bytes[2999] + bytes[3500]);
    return 0;
}
