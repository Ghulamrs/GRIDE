// The full-scale audit of 2026-12-16's t2, debug findings 4 and 13: risky(7) throws and main catches it; risky(99)
// throws and nothing catches it. Outside the debugger: "caught too big", then "terminate called after throwing ...
// what(): too big" and exit code 3.
#include <cstdio>
#include <stdexcept>

static int risky(int n)
{
    if (n > 5)
        throw std::runtime_error("too big");
    return n + 1;
}

int main()
{
    int y = 5;
    try {
        risky(7);
        std::printf("not here\n");
    } catch (const std::exception &e) {
        std::printf("caught %s\n", e.what());
    }
    if (y == 5) risky(99);
    std::printf("after\n");
    return 0;
}
