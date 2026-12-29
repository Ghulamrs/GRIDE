// The C6747 at -O2: a pipelined loop whose turn first sees a carried value through a write under a predicate - `if (v
// > t) s = v; s += b[i];` made `[A1] MV A12, A11` then `ADD A11, A4, A11`. The pipeliner's renaming gave the move a
// register of its own, and the sum read one nothing had set where the test failed. Wrong up to cpp11 2.13 (c90's
// copy of the pipeliner had the same fault); the expected output is the source's own arithmetic, which cpp11 prints
// at -O0 and -O1 on the C6747.
#include <stdio.h>
int a[48], b[48];
float x[48], y[48];
int carried(int n, int t) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        int v = a[i];
        if (v > t) s = v;
        s += b[i];
    }
    return s;
}
int ordered(const int *w, int n) {
    int s = 0;
    for (int i = 1; i < n; i++) {
        if (w[i - 1] > w[i]) s = -1000000;
        s += w[i] * (i & 7);
    }
    return s;
}
float fcarried(int n, float t) {
    float s = 0;
    for (int i = 0; i < n; i++) {
        float v = x[i];
        if (v < t) s = v;
        s = s + y[i];
    }
    return s;
}
volatile int vn = 37, vt = 50;
volatile float vf = -5.0f;
int main() {
    for (int i = 0; i < 48; i++) {
        a[i] = (i * 37) % 101; b[i] = i % 7 - 3;
        x[i] = (float)((i * 53) % 89) - 40.0f; y[i] = (float)(i % 5) - 1.5f;
    }
    printf("carried %d %d %d\n", carried(vn, vt), carried(vn, 1000), carried(1, -1));
    printf("ordered %d %d %d\n", ordered(a, vn), ordered(a, 2), ordered(a + 11, 9));
    printf("fcarried %g %g\n", fcarried(vn, vf), fcarried(vn, -100.0f));
    return 0;
}
