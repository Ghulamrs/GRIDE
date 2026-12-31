/* c90 1.40: no #pragma pack, for the C6747's -Zp8 and -Zp16, which are taken there and change nothing (-Zp1, -Zp2 and
   -Zp4 are refused); on Windows the same with each -Zp, the line run-c90.ps1 expects for it. */
#include <stdio.h>
#include <stddef.h>

struct S { char c; double d; short s; int i; };

int main(void)
{
    struct S x;
    x.c = 'A';
    x.d = 1.5;
    x.s = -2;
    x.i = 40;
    printf("S %d: %d %d %d - %c %g %d %d\n", (int)sizeof(struct S), (int)offsetof(struct S, d), (int)offsetof(struct S, s),
           (int)offsetof(struct S, i), x.c, x.d, x.s, x.i);
    return 0;
}
