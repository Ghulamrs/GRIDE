// The other side of the exceptions test: cpp11's, or cl's for the transcript
#include <stdio.h>
#include "eh.h"

void throwFromMain(int how)
{
    Noisy n("in main's thrower");
    if (how == 1) throw Failure{ 11 };
    if (how == 2) { Derived d; d.code = 22; d.more = 23; throw d; }
    throw 33;
}

int main()
{
    for (int how = 1; how <= 3; how++) {
        try {
            Noisy n("in main's try");
            throwFromCl(how);
        } catch (Derived &d) {
            printf("main caught cl's Derived %d %d\n", d.code, d.more);
        } catch (Failure e) {
            printf("main caught cl's Failure %d\n", e.code);
        } catch (...) {
            printf("main caught cl's something else\n");
        }
        printf("cl caught main's: %d\n", catchInCl(throwFromMain, how));
    }
    return 0;
}
