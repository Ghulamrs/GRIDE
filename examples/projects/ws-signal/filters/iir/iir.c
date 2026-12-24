#include "iir.h"
/* y = x + y/2, the last y */
int iir_apply(const int *x, int n)
{
    int i, y = 0;
    for (i = 0; i < n; ++i) y = x[i] + y / 2;
    return y;
}
