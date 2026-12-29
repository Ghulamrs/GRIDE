/* A loop of a few turns written out in full hands on its last turn's values, the counter's and a copied one's too. */
#include <stdio.h>

int fib(void) { int a = 0, b = 1, i = 0; while (i < 10) { int t = a + b; a = b; b = t; i = i + 1; } return a; }
int before(int x) { int i, p = 0, q = x; for (i = 0; i < 5; i++) { p = q; q = q * 3 + i; } return p; }
int counter(int x) { int i, s = x; for (i = 0; i < 6; i++) s = s * 2 + i; return s * 100 + i; }
int swapped(int a, int b) { int i; for (i = 0; i < 3; i++) { int t = a; a = b; b = t; } return a * 100 + b; }

int main(void) {
    printf("%d %d %d %d\n", fib(), before(2), counter(1), swapped(4, 9));
    return 0;
}
