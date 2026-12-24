#include "fir.h"
/* a three-tap FIR, 1 2 1, summed over the signal */
int fir_apply(const int *x, int n)
{
    int i, s = 0;
    for (i = 2; i < n; ++i) s += x[i - 2] + 2 * x[i - 1] + x[i];
    return s;
}
