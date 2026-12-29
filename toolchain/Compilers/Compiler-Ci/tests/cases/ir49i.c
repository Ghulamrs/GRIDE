/* Values passed round a counted loop, whose last instruction is then a copy. */
#include <stdio.h>

int table[8] = { 5, -3, 12, 7, 0, 9, -8, 2 };

int swapInto(int a, int b) {
    int i = 0, d = 100;
    while (i < 17) {
        i = i + 1;
        { int t = d; b = a; a = t; }
    }
    a = table[table[b & 7] & 7];
    return a * 10 + b;
}

int rotate(int n, int a, int b, int c) {
    int i;
    for (i = 0; i < n; i++) { int t = a; a = b; b = c; c = t; }
    return a * 10000 + b * 100 + c;
}

int swapTwo(int n, int a, int b) {
    int i;
    for (i = 0; i < n; i++) { int t = a; a = b; b = t; }
    return a * 100 + b;
}

int lastCopied(int n, int a) {
    int i, last = 0;
    for (i = 0; i < n; i++) last = a;
    return last + i;
}

int fibonacci(int n) {
    int i, a = 0, b = 1;
    for (i = 0; i < n; i++) { int t = a + b; a = b; b = t; }
    return a;
}

int main(void) {
    int n;
    for (n = 0; n < 40; n += 13) {
        printf("%d: %d %d %d", n, swapInto(n, 3), rotate(n, 11, 22, 33), swapTwo(n, 4, 9));
        printf(" %d %d\n", lastCopied(n, 6), fibonacci(n));
    }
    return 0;
}
