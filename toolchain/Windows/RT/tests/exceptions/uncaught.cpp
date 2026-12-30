// uncaught.cpp - a program with its own std::uncaught_exception, as cppparse's <exception> has it (inline), beside the
// rest of the C++ runtime: it must link, use its own, and throw, catch and rethrow as before.
#include <stdio.h>

extern "C" bool __uncaught_exception();
static int asked;

namespace std {
inline bool uncaught_exception() { ++asked; return __uncaught_exception(); }
}

struct Guard {
    ~Guard() { printf("unwinding %d\n", std::uncaught_exception() ? 1 : 0); }
};

int main()
{
    { Guard g; }
    try {
        try { Guard g; throw 7; }
        catch (int n) { printf("caught %d, %d\n", n, std::uncaught_exception() ? 1 : 0); throw; }
    } catch (int n) { printf("again %d\n", n); }
    printf("asked %d\n", asked);
    return 0;
}
