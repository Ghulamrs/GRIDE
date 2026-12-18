#include <stdio.h>
int f(c, s, x) char c; short s; float x; { printf("%d %d %d %d %d\n", (int)c, (int)s, (int)sizeof c, (int)sizeof s, (int)sizeof x); return 0; }
int main(void) { f(257, 65537, 1.5); return 0; }
