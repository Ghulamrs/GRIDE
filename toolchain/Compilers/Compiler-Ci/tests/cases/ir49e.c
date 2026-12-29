/* What stands after a goto, a break or a continue never runs, and its assignments reach nothing. */
#include <stdio.h>

int over(int n) { int r = n; goto done; r = 99; done: r = r + 2; return r; }
int counted(int n) { int r = n; goto done; r++; done: return r; }

int leaves(int n) {
    int i, r = 0;
    for (i = 0; i < 40; i++) { if (i == n) { r = i; break; r = 1000; } r = r + 2; }
    return r;
}

int skips(int n) {
    int i, r = 0, t = 0;
    for (i = 0; i < 40; i++) { t = i; if (i % 3 == n) { continue; t = 500; } r += t; }
    return r + t;
}

int main(void) {
    printf("%d %d %d %d\n", over(1), counted(5), leaves(7), skips(1));
    return 0;
}
