#include "filters.h"
#include "fir.h"
#include "iir.h"
#include "window.h"
int filters_run(const int *x, int n)
{
    int w[16], i;
    for (i = 0; i < n && i < 16; ++i) w[i] = x[i] * window_weight(i, n);
    return fir_apply(w, i) * 3 + iir_apply(w, i);
}
