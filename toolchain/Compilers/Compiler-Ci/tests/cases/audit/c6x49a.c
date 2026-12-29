/* The C6747 at -O1: a product of two operands that are shorts or chars (or such a constant) is made by the sixteen-bit
   multiply. The products at the ends of the range, operands that only look narrow (an unsigned short, a word cut by a
   mask, a long constant) and must keep the whole multiply, and the sums of a loop of them. As cl prints them. */
#include <stdio.h>

short sa[16], sb[16]; signed char ca[16]; unsigned char ua[16]; unsigned short wa[16]; int ia[16];
volatile int seed = 7;

static int ss(short a, short b) { return a * b; }
static unsigned su(short a, unsigned char b) { return (unsigned)a * b; }
static int cc(signed char a, signed char b) { return a * b; }
static int ww(unsigned short a, unsigned short b) { return a * b; }           /* not sixteen bits with a sign */
static int sw(short a, unsigned short b) { return a * b; }
static int is(int a, short b) { return (int)((unsigned)a * (unsigned)b); }
static int cut(int a, short b) { return (short)a * b; }
static int mask(int a, short b) { return (a & 0xffff) * b; }
static long k1(short a) { return a * 32767L; }
static long k2(short a) { return a * -32768L; }
static long k3(short a) { return a * 32768L; }                                /* a constant one past the range */
static unsigned k4(short a) { return a * 40000u; }

int main(void) {
    int i, sum = 0; unsigned usum = 0; long lsum = 0;
    for (i = 0; i < 16; i++) {
        sa[i] = (short)((i * 4099 + seed) * 13 - 30000);
        sb[i] = (short)(32767 - i * 4369);
        ca[i] = (signed char)(i * 17 - 128);
        ua[i] = (unsigned char)(255 - i * 16);
        wa[i] = (unsigned short)(65535u - (unsigned)i * 4000u);
        ia[i] = i * 70001 - 500000;
    }
    sa[3] = -32767 - 1; sb[3] = -32767 - 1; sa[5] = 32767; sb[5] = 32767; sa[7] = -32767 - 1; sb[7] = 32767;
    printf("%d %d %d %d\n", ss(sa[3], sb[3]), ss(sa[5], sb[5]), ss(sa[7], sb[7]), ss(sa[1], sb[2]));
    printf("%u %u %d %d\n", su(sa[3], ua[0]), su(sa[5], ua[0]), cc(ca[0], ca[0]), cc(ca[0], ca[15]));
    printf("%d %d %d %d\n", ww(wa[1], wa[2]) != 0, sw(sa[3], wa[0]), sw(sa[5], wa[15]), is(ia[15], sb[5]));
    printf("%d %d %ld %ld %ld %u\n", cut(ia[9], sb[1]), mask(ia[2], sb[1]), k1(sa[3]), k2(sa[3]), k3(sa[5]), k4(sa[9]));
    for (i = 0; i < 16; i++) {
        sum += sa[i] * sb[i] >> 4;
        usum += (unsigned)(ca[i] * ua[i]) + (unsigned)(sa[i] * ca[i]);
        lsum += (long)sa[i] * ua[i] - sb[i] * 3 + ca[i] * -128 + (short)ia[i] * sa[i] + (wa[i] * sa[i] >> 8);
    }
    printf("%d %u %ld\n", sum, usum, lsum);
    return 0;
}
