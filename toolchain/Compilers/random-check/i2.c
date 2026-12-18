#include <stdio.h>
#include <string.h>
static int vi[] = { 0, 1, -1, 2, -2, 7, -7, 127, -128, 255, 256, 32767, -32768, 65535, 65536, 0x7fffffff, (-0x7fffffff - 1), 0x12345678, -0x12345678, 31, 32, 33, 63, 64 };
#define NV (sizeof vi / sizeof vi[0])
int main(void) {
    unsigned i;
    for (i = 0; i < NV; i++) {
        int a = vi[i]; long long l = ((long long)a << 31) + a;
        unsigned x[12]; int k = 0;
        x[k++] = (unsigned)(int)(float)(a / 256); x[k++] = (unsigned)(long long)(double)l;
        x[k++] = (unsigned)(double)(unsigned)a; x[k++] = (unsigned)(unsigned long long)(double)(unsigned long long)(l & 0x7fffffffffffLL);
        { double d = (double)(unsigned)a; float f = (float)(unsigned)a; x[k++] = ((unsigned)(d / 3.0)); x[k++] = ((unsigned)(f / 3.0f)); }
        { double d = (double)l; x[k++] = (unsigned)((long long)(d * 0.5)); }
        { double d = (double)(unsigned long long)l; unsigned long long u; memcpy(&u, &d, 8); x[k++] = (unsigned)u; x[k++] = (unsigned)(u >> 32); }
        { float f = (float)l; unsigned u; memcpy(&u, &f, 4); x[k++] = (u); }
        { float f = (float)(unsigned long long)l; unsigned u; memcpy(&u, &f, 4); x[k++] = (u); }
        printf("%d:", a); for (k = 0; k < 11; k++) printf(" %08x", x[k]); printf("\n");
    }
    return 0;
}
