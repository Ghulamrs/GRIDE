/* A variable's joins inside loops inside loops, most of them of one value: what is dropped is dropped everywhere. */
#include <stdio.h>
int ga[8];

int turns(int a, int b) {
    int i = 0, e = 2;
    do { if (e < a) { } } while (--i > 0);
    for (i = 0; i < 2; i++) { switch (a & 3) { } }
    switch (b & 3) { }
    return a;
}

int nested(int a, int b) {
    int i = 0, j = 0, k = 0;
    while (i < 3) { i = i + 1; do { for (k = 0; k < 5; k++) { if (a != b) { } } } while (--j > 0); }
    return a * 10 + i;
}

int picks(int a, int b) {
    int c = 100, d = 31, e = 15, i = 0, j = 0, k = 0;
    if (a) { for (j = 0; j < 1; j++) { } if (a) { for (k = 3; k > 0; k -= 2) { } } }
    do { d = (a >= b ? ga[c & 7] : e); } while (--i > 0);
    return d + i + j + 7;
}

int main(void) {
    printf("%d %d %d\n", turns(5, 255), nested(5, 1), picks(1000, 5));
    return 0;
}
