/*
 * mathlib.h - a small integer library for the TMS320C6747, built by CCS as a static library (MathLib.lib)
 */
#ifndef MATHLIB_H
#define MATHLIB_H

/* C names whichever compiler builds the library or its caller: c90 and cpp11 link each other's either way */
#ifdef __cplusplus
extern "C" {
#endif

int ml_gcd(int a, int b);           /* the greatest common divisor, never negative */
unsigned ml_isqrt(unsigned n);      /* the integer square root: the largest r with r * r <= n */
int ml_mean(const int *v, int n);   /* the mean of n values, rounded toward zero; 0 for none */
int ml_max(const int *v, int n);    /* the largest of n values; 0 for none */

#ifdef __cplusplus
}
#endif

#endif
