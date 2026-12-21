/* WP3.3's reproducer for the full-scale audit's debug finding 22: bp main.c:11, the file's name alone, binds this
   main.c - line 11 below - and not GRIDE's runtime's start\main.c too, whose line 11 calls main. It prints "6". */
#include <stdio.h>

static int twice(int v)
{
    return v * 2;
}
int main(void)
{
    int n = twice(3);
    printf("%d\n", n);
    return 0;
}
