// Exceptions across the two compilers (grt 1.3, C20): cl's objects built with /d2FH4- use __CxxFrameHandler3,
// which grt has. Each side throws, the other catches, by class and by catch (...), and the objects on the way are
// destroyed as the stack unwinds.
#ifndef CLOBJECTS_EH_H
#define CLOBJECTS_EH_H
struct Failure { int code; };
struct Derived : Failure { int more; };
struct Noisy { const char *name; Noisy(const char *n) : name(n) {} ~Noisy(); };
void throwFromCl(int how);                          // ehlib.cpp: 1 a Failure, 2 a Derived, 3 an int
int catchInCl(void (*f)(int), int how);             // ehlib.cpp: calls f(how), answers what it caught
void throwFromMain(int how);                        // ehmain.cpp
#endif
