#include <stdio.h>
static helper(a) { return a + 1; } const k = 5;
main() { register i = 2; printf("%d\n", helper(i) + k + 3); return 0; }
