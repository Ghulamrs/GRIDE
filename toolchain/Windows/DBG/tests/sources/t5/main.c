/* The full-scale audit of 2026-12-16's t5, debug finding 5: a store through a null pointer on line 17. gride-dbg
   says "Access violation - code c0000005 (!!! second chance !!!)"; the outlooks are to show that reason
   (WP1.6), not an ordinary stop. */
#include <stdio.h>

static int *slot(int n)
{
    return n > 2 ? NULL : &n;
}

int main(void)
{
    int *p;
    printf("storing\n");
    p = slot(5);
    if (p == NULL)
        *p = 42;
    printf("stored\n");
    return 0;
}
