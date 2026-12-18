// gride-dbg 1.6 (WP2.7), the full-scale audit of 2026-12-16's D13 and D14 beyond t2 and loop: a step over a call that
// catches its own throw (own) does not stop in its handler; a recursive function whose deepest call catches (rec);
// a throw out of a one-line loop caught in the same function; a one-line loop with a call to step into (sq).
// Outside the debugger: "own -1", "rec 0 caught", "rec 0", "loop caught at 6", "g 2000005", exit code 0.
#include <cstdio>
#include <stdexcept>

static int risky(int n)
{
    if (n > 5)
        throw std::runtime_error("too big");
    return n + 1;
}

static int own(int n)
{
    try {
        return risky(n);
    } catch (const std::exception &) {
        return -1;
    }
}

static int rec(int n)
{
    try {
        if (n == 0) risky(9);
        return rec(n - 1);
    } catch (const std::exception &) {
        std::printf("rec %d caught\n", n);
        return n;
    }
}

static int sq(int v) { return v * v; }

long g;

int main()
{
    int a = own(9);
    std::printf("own %d\n", a);
    int r = rec(2);
    std::printf("rec %d\n", r);
    int i;
    for (i = 0; i < 3; i++) g += sq(i);
    for (i = 0; i < 2000000; i++) g++;
    try {
        for (i = 0; i < 10; i++) risky(i);
    } catch (const std::exception &e) {
        std::printf("loop caught at %d\n", i);
    }
    std::printf("g %ld\n", g);
    return 0;
}
