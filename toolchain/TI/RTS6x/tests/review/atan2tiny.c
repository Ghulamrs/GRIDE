/* RTS6x 1.15 (Setup 1.10.50): atan2 of a y so small beside x that the angle is the quotient y/x - a subnormal y, or a
   quotient below the least normal number. Until 1.15 these answered 0 on the C6747, whose division reads a subnormal
   as a zero and writes one as a zero: atan2(1e-310, 1) was 0 where it is 1e-310. Each line is the result's bits, so
   that no printf of a subnormal is part of what is compared; atan2tiny.expected is what Microsoft's library prints. */
#include <stdio.h>
#include <math.h>
#include <string.h>

static void show(const char *what, double y, double x)
{
    volatile double vy = y, vx = x;
    double r = atan2(vy, vx);
    unsigned w[2];
    memcpy(w, &r, 8);
    printf("%-22s %08x%08x\n", what, w[1], w[0]);
}

static double bits(unsigned hi, unsigned lo)
{
    double d;
    unsigned w[2];
    w[0] = lo;
    w[1] = hi;
    memcpy(&d, w, 8);
    return d;
}

int main(void)
{
    double tiny = bits(0x00001268u, 0x8b70e62bu);   /* 1e-310 */
    double least = bits(0, 1);                      /* 4.9e-324, the least subnormal */
    show("atan2(1e-310, 1)", tiny, 1.0);
    show("atan2(-1e-310, 1)", -tiny, 1.0);
    show("atan2(1e-310, 2)", tiny, 2.0);
    show("atan2(1e-310, 0.5)", tiny, 0.5);
    show("atan2(1e-310, -1)", tiny, -1.0);
    show("atan2(1, 1e-310)", 1.0, tiny);
    show("atan2(1e-310, 1e-310)", tiny, tiny);
    show("atan2(least, 1)", least, 1.0);
    show("atan2(least, 0.5)", least, 0.5);
    show("atan2(1e-300, 1e10)", 1e-300, 1e10);
    show("atan2(-1e-300, 1e10)", -1e-300, 1e10);
    show("atan2(1e-300, 1e30)", 1e-300, 1e30);
    show("atan2(2.5e-308, 1)", 2.5e-308, 1.0);
    show("atan2(1e-310, 1e-250)", tiny, 1e-250);
    show("atan2(1e-20, 1e300)", 1e-20, 1e300);
    return 0;
}
