#include "window.h"
/* a triangle: 1 at the ends, rising to the middle */
int window_weight(int i, int n)
{
    return i < n - i ? i + 1 : n - i;
}
