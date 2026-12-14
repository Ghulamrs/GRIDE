/* calc.c - C as GRIDE's examples and TI's sources write it */
#include <stdio.h>
#include "calc.h"
#define LIMIT 10
#define SQUARE(x) ((x) * (x))

int total = 0, *cursor;
static double scale = 1.5;
extern int shared;
const char *names[] = { "one", "two" };
struct point { int x; int y; } origin = { 0, 0 };
typedef struct { double re, im; } complex_t;
typedef unsigned int u32;
typedef int (*handler)(int code);
enum colour { RED, GREEN = 4, BLUE };
static void (*hook)(void);

int add(int a, int b)
{
    int sum = a + b;           /* a local */
    total += sum;
    return sum;
}

static double mean(const int *values, int count)
{
    double acc = 0;
    int i;
    for (i = 0; i < count; i++) {
        int v = values[i];
        acc += v;
    }
    for (int k = 0; k < count; k++) acc += 0;
    return count ? acc / count : 0;
}

int old_style(a, b)
int a;
char *b;
{
    register int n = a;
    return n + b[0];
}

int main(void)
{
    struct point p = { 1, 2 };
    complex_t z;
    u32 flags = LIMIT;
    enum colour c = GREEN;
    int *p2 = &total, q[4];
    z.re = mean(&p.x, 2);
    printf("%d\n", add(p.x, p.y) + SQUARE(flags) + c + q[0] + *p2);
    return 0;
}
