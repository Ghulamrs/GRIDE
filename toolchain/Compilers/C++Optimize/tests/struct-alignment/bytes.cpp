// cpp11 2.18: a packed struct filled member by member, its bytes printed, and its members read back - on x86-64 a
// member that lies off its alignment is loaded and stored where it lies. Through the object, a pointer, a pointer and a
// reference to the member, a member function, an array element, a copy, an argument and a return value; compound
// assignment on each member. Built with no -Zp (the #pragma packs it) and, without the pragma's effect changing, with
// -Zp1, whose packing the pragma's push and pop leave in force around it.
#include <cstdio>
#include <cstring>

#pragma pack(push, 1)
struct S {
    char c; double d; short s; int i;
    int sum() const { return c + (int)d + s + i; }
};
struct Frame { unsigned char tag; unsigned short len; unsigned int crc; long long stamp; float f; };
#pragma pack(pop)

static void bytes(const char *what, const void *p, int n) {
    const unsigned char *b = static_cast<const unsigned char *>(p);
    std::printf("%s", what);
    for (int k = 0; k < n; k++) std::printf(" %02X", b[k]);
    std::printf("\n");
}

static void fields(const char *what, S x) {
    std::printf("%s c=%c d=%g s=%d i=0x%X\n", what, x.c, x.d, x.s, (unsigned)x.i);
}

static S made(double d, int i) {
    S r;
    std::memset(&r, 0, sizeof r);
    r.c = 'Z';
    r.d = d;
    r.s = 7;
    r.i = i;
    return r;
}

int main() {
    S x, y, arr[3];
    std::memset(&x, 0xEE, sizeof x);
    x.c = 'A';
    x.d = 1.5;
    x.s = -2;
    x.i = 0x12345678;
    bytes("x", &x, (int)sizeof x);
    fields("x", x);

    double *pd = &x.d;
    int &ri = x.i;
    short *ps = &x.s;
    *pd = 2.25;
    ri = 0x0A0B0C0D;
    *ps = 300;
    bytes("ptr", &x, (int)sizeof x);
    std::printf("ptr d=%g i=0x%X s=%d\n", *pd, (unsigned)ri, *ps);

    S *p = &x;
    p->d += 0.5;
    p->i += 3;
    p->s *= 3;
    x.c++;
    std::printf("ops c=%c d=%g s=%d i=0x%X sum=%d\n", x.c, x.d, x.s, (unsigned)x.i, p->sum());

    y = x;
    fields("copy", y);
    std::memset(arr, 0, sizeof arr);
    arr[1] = made(-0.125, -5);
    arr[2].d = 1e10;
    arr[2].i = 99;
    bytes("arr1", &arr[1], (int)sizeof arr[1]);
    fields("arr1", arr[1]);
    std::printf("arr2 d=%g i=%d\n", arr[2].d, arr[2].i);

    static const unsigned char raw[15] = { 0x42, 0, 0, 0, 0, 0, 0, 0x04, 0x40, 0x03, 0, 0x44, 0x33, 0x22, 0x11 };
    std::memcpy(&y, raw, sizeof y);
    fields("raw", y);

    Frame fr;
    fr.tag = 0x7E;
    fr.len = 0xBEEF;
    fr.crc = 0xCAFEF00D;
    fr.stamp = -2;
    fr.f = 0.5f;
    bytes("frame", &fr, (int)sizeof fr);
    std::printf("frame %d: tag=%X len=%X crc=%X stamp=%d f=%g\n", (int)sizeof fr, fr.tag, fr.len, fr.crc, (int)fr.stamp, fr.f);
    return 0;
}
