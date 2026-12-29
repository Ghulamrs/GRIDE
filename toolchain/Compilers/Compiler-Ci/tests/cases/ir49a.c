/* ir49a: what the IR's build takes (c90's optimizer group, Setup 1.10.49) - every statement and expression form a
   function may hold, run from the IR (--ir-exec) and by the walker, each as cl prints it. */
#include <stdio.h>
#include <string.h>

struct point { int x, y; double w; };
struct pair { struct point a, b; char tag[8]; };

static int counter;
int table[16] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3 };
static const char *names[] = { "zero", "one", "two", "three" };

static int next_id(void) {
    static int id = 100;
    return id++;
}

static int add3(int a, int b, int c) { return a + b + c; }
static int mul2(int a) { return a * 2; }
static int apply(int (*f)(int), int v) { return f(v); }

static int loops(int n) {
    int i, j, s = 0, t;
    for (i = 0; i < n; i++) {
        if (i == 3) continue;
        if (i == 9) break;
        s += i;
    }
    i = 0;
    while (i < n) {
        i += 2;
        if (i % 3 == 0) continue;
        s ^= i;
    }
    j = n;
    do {
        s += j--;
    } while (j > 0);
    for (;;) {
        if (++counter > 5) break;
    }
    t = 0;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            if (j > i) break;
            t += table[i * 4 + j];
        }
    return s * 100 + t;
}

static int gotos(int n) {
    int k = 0, r = 1;
again:
    if (k >= n) goto done;
    r = r * 3 % 1000;
    k++;
    goto again;
done:
    if (r > 500) {
        r -= 500;
        goto inner;
    }
    return r;
inner:
    while (r > 7) {
        r /= 2;
    }
    return r + 1000;
}

static const char *classify(int v) {
    switch (v) {
    case 0: return "zero";
    case 1:
    case 2: return "small";
    case 10: v++;
    /* falls through */
    case 11: return v == 11 ? "ten-ish" : "eleven";
    default: break;
    }
    if (v < 0) return "negative";
    return "large";
}

static int sw2(int v) {
    int r = 0;
    switch (v & 7) {
    case 1: r += 1;
    case 2: r += 2; break;
    case 5: { int q = v * 2; r = q; } break;
    case 7: r = -1;
    }
    return r;
}

static int logic(int a, int b) {
    int x = a && b, y = a || b, z = !a, w = (a > 2) && (b < 5 || a == b);
    return x * 1000 + y * 100 + z * 10 + w;
}

static double conds(int a, double d) {
    double m = a > 0 ? d * 2.0 : -d;
    int *p = a > 1 ? &table[a] : 0;
    m += p != 0 ? *p : -1;
    return m + (a ? 0.5 : 0.25);
}

static unsigned arith(unsigned u, int s) {
    unsigned char c = (unsigned char)(u + 250);
    short h = (short)(s * 3000);
    long long ll = (long long)s * 100000LL;
    unsigned r = u / 7 + u % 7 + (u >> 3) + (u << 2);
    r += (unsigned)(s / 4) + (unsigned)(s % 4) + (unsigned)(s >> 1);
    r += c + (unsigned)h + (unsigned)(ll >> 10);
    r ^= u > 1000u ? 1u : 2u;
    r += (unsigned)(s < -3);
    return r;
}

static double floats(int n) {
    float f = 1.5f;
    double d = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        f *= 1.25f;
        d += f / (i + 1);
        d -= (double)(i % 3) * 0.125;
    }
    return d + (int)(f * 10.0f);
}

static int pointers(void) {
    int a[10], *p = a, *q = &a[9], i;
    char buf[16], *s;
    for (i = 0; i < 10; i++) a[i] = i * i;
    s = buf;
    *s++ = 'h'; *s++ = 'i'; *s = 0;
    p += 3;
    p[1] += 5;
    (*p)++;
    --q;
    return (int)(q - p) * 1000 + *p + p[1] + *q + (int)strlen(buf);
}

static int structs(void) {
    struct point a = { 1, 2, 0.5 }, b;
    struct pair pr;
    struct point *pp = &pr.b;
    b = a;
    b.x += 10;
    pr.a = b;
    pr.b = pr.a;
    pp->y *= 7;
    strcpy(pr.tag, "pt");
    return pr.a.x * 100 + pr.b.y + (int)(pr.b.w * 4) + pr.tag[1];
}

static int addressed(int n) {
    int v = n, *pv = &v, w;
    *pv += 3;
    w = v;
    v = w * 2;
    return v + *pv;
}

static int rec(int n) { return n <= 1 ? 1 : n * rec(n - 1) % 10007; }

int main(void) {
    int i, id1, id2;
    printf("loops %d %d\n", loops(12), loops(1));
    printf("gotos %d %d %d\n", gotos(0), gotos(5), gotos(9));
    for (i = -1; i <= 12; i++) printf("%s ", classify(i));
    printf("\n");
    for (i = 0; i < 9; i++) printf("%d ", sw2(i));
    printf("\n");
    printf("logic %d %d %d\n", logic(0, 0), logic(3, 3), logic(4, 9));
    printf("conds %.3f %.3f %.3f\n", conds(0, 1.5), conds(1, 2.5), conds(5, -1.0));
    printf("arith %u %u %u\n", arith(0u, 0), arith(12345u, -17), arith(4000000000u, 99));
    printf("floats %.6f %.6f\n", floats(0), floats(7));
    printf("pointers %d\n", pointers());
    printf("structs %d\n", structs());
    printf("addressed %d\n", addressed(5));
    id1 = next_id();
    id2 = next_id();
    printf("calls %d %d %d %d\n", add3(1, 2, 3), apply(mul2, 21), id1, id2);
    printf("rec %d %s %d\n", rec(12), names[2], counter);
    return 0;
}
