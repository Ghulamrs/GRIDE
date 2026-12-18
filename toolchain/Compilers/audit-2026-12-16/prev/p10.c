#include <stdio.h>
int apply(int f(int), int v) { return f(v); } static int dbl(int x) { return x * 2; } static void say(void) { printf("say "); } void cb(void fn(void)) { fn(); }
int main(void) { cb(say); printf("%d\n", apply(dbl, 4)); return 0; }
