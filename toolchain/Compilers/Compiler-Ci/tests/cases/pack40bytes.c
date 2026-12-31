/* c90 1.40: a packed struct filled member by member, its bytes printed, and its members read back - on x86-64 a member
   that lies off its alignment is loaded and stored where it lies. Through the struct, a pointer to it, a pointer to the
   member, an array element, a copy, an argument and a return value; compound assignment on each member. */
#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
struct S { char c; double d; short s; int i; };
struct Frame { unsigned char tag; unsigned short len; unsigned int crc; long long stamp; float f; };
#pragma pack(pop)

static void bytes(const char *what, const void *p, int n)
{
    const unsigned char *b = (const unsigned char *)p;
    int k;
    printf("%s", what);
    for (k = 0; k < n; k++) printf(" %02X", b[k]);
    printf("\n");
}

static void fields(const char *what, struct S x)
{
    printf("%s c=%c d=%g s=%d i=0x%X\n", what, x.c, x.d, x.s, (unsigned)x.i);
}

static struct S made(double d, int i)
{
    struct S r;
    memset(&r, 0, sizeof r);
    r.c = 'Z';
    r.d = d;
    r.s = 7;
    r.i = i;
    return r;
}

static int sum(const struct S *p) { return p->c + (int)p->d + p->s + p->i; }

int main(void)
{
    struct S x, y, arr[3];
    struct Frame fr;
    struct S *p = &x;
    double *pd;
    int *pi;
    short *ps;
    static const unsigned char raw[15] = { 0x42, 0, 0, 0, 0, 0, 0, 0x04, 0x40, 0x03, 0, 0x44, 0x33, 0x22, 0x11 };

    memset(&x, 0xEE, sizeof x);
    x.c = 'A';
    x.d = 1.5;
    x.s = -2;
    x.i = 0x12345678;
    bytes("x", &x, (int)sizeof x);
    fields("x", x);

    pd = &x.d;
    pi = &x.i;
    ps = &x.s;
    *pd = 2.25;
    *pi = 0x0A0B0C0D;
    *ps = 300;
    bytes("ptr", &x, (int)sizeof x);
    printf("ptr d=%g i=0x%X s=%d\n", *pd, (unsigned)*pi, *ps);

    p->d += 0.5;
    p->i += 3;
    p->s *= 3;
    x.c++;
    printf("ops c=%c d=%g s=%d i=0x%X sum=%d\n", x.c, x.d, x.s, (unsigned)x.i, sum(p));

    y = x;
    fields("copy", y);
    memset(arr, 0, sizeof arr);
    arr[1] = made(-0.125, -5);
    arr[2].d = 1e10;
    arr[2].i = 99;
    bytes("arr1", &arr[1], (int)sizeof arr[1]);
    fields("arr1", arr[1]);
    printf("arr2 d=%g i=%d\n", arr[2].d, arr[2].i);

    memcpy(&y, raw, sizeof y);
    fields("raw", y);

    fr.tag = 0x7E;
    fr.len = 0xBEEF;
    fr.crc = 0xCAFEF00D;
    fr.stamp = -2;
    fr.f = 0.5f;
    bytes("frame", &fr, (int)sizeof fr);
    printf("frame %d: tag=%X len=%X crc=%X stamp=%d f=%g\n", (int)sizeof fr, fr.tag, fr.len, fr.crc, (int)fr.stamp, fr.f);
    return 0;
}
