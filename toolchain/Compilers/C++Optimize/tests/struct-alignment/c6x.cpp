// cpp11 2.18: no #pragma pack. For the C6747, -Zp8 and -Zp16 are taken and change nothing - the assembly is the same as
// with no -Zp - and -Zp1, -Zp2 and -Zp4 are refused; on Windows the same file with each -Zp, as c6x.expected has it.
#include <cstdio>
#include <cstddef>

struct S { char c; double d; short s; int i; };

int main() {
    S x;
    x.c = 'A';
    x.d = 1.5;
    x.s = -2;
    x.i = 40;
    std::printf("S %d: %d %d %d - %c %g %d %d\n", (int)sizeof(S), (int)offsetof(S, d), (int)offsetof(S, s),
                (int)offsetof(S, i), x.c, x.d, x.s, x.i);
    return 0;
}
