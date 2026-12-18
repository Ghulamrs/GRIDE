/* The full-scale audit of 2026-12-16, debug finding 14: Step Over a loop written on one line, line 13. gride-dbg 1.3
   single-steps it - 5,000,000 trap steps, 4 min 35 s, then a stop in the middle of the loop with nothing said. The
   step is to end on line 14, at once, with i = 3000000. */
#include <stdio.h>

long g;

int main(void)
{
    long i;
    g = 0;
    printf("start\n");
    for (i = 0; i < 3000000L; i++) g++;
    printf("%ld\n", g);
    return 0;
}
