// The cl side of the exceptions test: built with cl /c /O2 /EHsc /GS- /Zl /d2FH4-
#include <stdio.h>
#include "eh.h"

Noisy::~Noisy() { printf("  ~Noisy %s\n", name); }

void throwFromCl(int how)
{
    Noisy n("in cl's thrower");
    if (how == 1) throw Failure{ 10 };
    if (how == 2) { Derived d; d.code = 20; d.more = 21; throw d; }
    throw 30;
}

int catchInCl(void (*f)(int), int how)
{
    Noisy n("in cl's catcher");
    try {
        f(how);
    } catch (Derived &d) {
        return d.code + d.more;
    } catch (const Failure &e) {
        return e.code;
    } catch (...) {
        try { throw; } catch (int i) { return 1000 + i; }
    }
    return -1;
}
