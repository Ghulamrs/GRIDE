/*
 * stats.c - the mean and the largest of an array
 */
#include "mathlib.h"

int ml_mean(const int *v, int n)
{
    long sum = 0;
    int i;
    if (n <= 0) return 0;
    for (i = 0; i < n; i++) sum += v[i];
    return (int)(sum / n);
}

int ml_max(const int *v, int n)
{
    int i, m;
    if (n <= 0) return 0;
    m = v[0];
    for (i = 1; i < n; i++) if (v[i] > m) m = v[i];
    return m;
}
