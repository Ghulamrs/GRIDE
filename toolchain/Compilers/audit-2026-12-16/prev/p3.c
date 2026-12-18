#include <stdio.h>
#include <stdlib.h>
int add(int a, int b) { return a + b; } int (*p)() = add; typedef int handler(); struct tab { int (*fn)(); };
int cmp(); int inc(); int (*g)(int) = inc;
int apply(int (*f)(), int x) { return f(x, x); }
int main(void) { int a[3] = { 3, 1, 2 }; struct tab t; handler *h = add; t.fn = add; qsort(a, 3, sizeof a[0], cmp); printf("%d %d %d %d %d %d\n", p(1, 2), apply(add, 4), a[0], g(5), t.fn(2, 2), h(3, 3)); return 0; }
int cmp(a, b) const void *a, *b; { return *(const int *)a - *(const int *)b; } int inc(x) int x; { return x + 1; }
