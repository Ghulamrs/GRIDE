#include <stdio.h>
static int *p = (int *)0x1000 + 4; static char *s = (char *)0x1000 - 1; static unsigned long u = (unsigned long)(char *)0x3000;
int main(void) { printf("%lx %lx %lx\n", (unsigned long)p, (unsigned long)s, u); return 0; }
