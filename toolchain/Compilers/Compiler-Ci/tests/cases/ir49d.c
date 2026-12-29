/* ir49d.c - Setup 1.10.49, the optimizer group's core (T1b): stack objects of an inlined callee beside the caller's.
   An inlined callee's locals become slots of the caller; each must have a frame place of its own - the callee's
   offsets in its own frame are other objects' places in the caller's. Each function below has an addressed local
   struct or array as its first local, so the callee's and the caller's share the same frame offset in their own
   frames; both are live together and written through pointers, so any overlap shows in the output.
   - a small static callee (inlined at -O1 and -O2) with an addressed struct, called from a caller with one
   - the callee called twice in one caller (two copies of its slot), and from a loop
   - an array local in the callee, written through a pointer while the caller's array is read
   - a callee that returns a struct member it filled through a pointer
   - loops whose counter and sum live across a call in the body (one callee-saved register for the phi, its copy
     and the increment) */
#include <math.h>
#include <stdio.h>

struct pt { int x, y, z; };

static void fill(struct pt *p, int k) { p->x = k; p->y = k * 2; p->z = k * 3; }
static int sum(const struct pt *p) { return p->x * 100 + p->y * 10 + p->z; }

static int callee(int k) {
    struct pt q;
    fill(&q, k);
    return sum(&q) + q.y;
}

static int arrays(int k) {
    int a[6], i, s = 0;
    for (i = 0; i < 6; i++) a[i] = k + i;
    {
        int *p = a;
        for (i = 0; i < 6; i++) s = s * 3 + p[i];
    }
    return s;
}

static int member(int k) {
    struct pt r;
    fill(&r, k + 1);
    return r.z - r.x;
}

static int caller(int k) {
    struct pt mine;
    int a;
    fill(&mine, 7);
    a = callee(k);                     /* q must not land on mine */
    return a * 1000 + sum(&mine);
}

static int callerTwice(int k) {
    struct pt mine;
    int a, b;
    fill(&mine, 5);
    a = callee(k);
    mine.y += a;
    b = callee(k + 1);
    return a + b + sum(&mine);
}

static int callerArrays(int k) {
    int mine[6], i, s = 0;
    for (i = 0; i < 6; i++) mine[i] = 50 - i;
    for (i = 0; i < 3; i++) s += arrays(k + i) + mine[i * 2];
    return s + mine[5] + member(k) + mine[0];
}

static int depth(int n) { return n <= 0 ? 0 : 1 + depth(n - 2); }

static double acrossSqrt(int n) {
    int i;
    double s = 0;
    for (i = 1; i < n; i++) s += sqrt((double)(i * i + i)) - (double)i;
    return s;
}

static long acrossCalls(int n) {
    int i, k = 3;
    long s = 0;
    for (i = 0; i < n; i++) {
        s += depth(i) * k;
        k = k * 5 % 11;
    }
    return s + k;
}

int main(void) {
    int i;
    printf("across %.6f %.6f %ld %ld\n", acrossSqrt(10), acrossSqrt(300), acrossCalls(5), acrossCalls(40));
    for (i = -1; i < 3; i++) printf("caller %d: %d %d %d\n", i, caller(i), callerTwice(i), callerArrays(i));
    return 0;
}
