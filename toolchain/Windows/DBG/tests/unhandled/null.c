/* null.c - a store through a null pointer (unhandled.ps1; the full-scale audit of 2026-12-16, D4 and debug finding 5).
   The lines the session's breakpoints name carry a "line:" mark; unhandled.ps1 finds them by it. */
#include <stdio.h>

static int cell;

static int *nowhere(int n)
{
    return n > 50 ? (int *)0 : &cell;
}

int main(void)
{
    int *p = nowhere(99);
    printf("before the store\n");
    *p = 5;                                             /* line: store */
    printf("after the store\n");                        /* line: after-store */
    return 0;
}
