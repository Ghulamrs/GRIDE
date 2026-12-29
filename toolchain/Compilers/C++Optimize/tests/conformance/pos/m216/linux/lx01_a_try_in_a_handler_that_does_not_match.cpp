// cpp11 2.16: a try inside a handler or another try that catches nothing of what is thrown: the locals around it go,
// [except.ctor]/1. On Linux the exception was handed to the handler's pad in a place it did not read, and the program died.
#include <cstdio>
struct A { int n; A(int k) : n(k) {} ~A() { std::printf("~%d ", n); } };
void handler() { try { throw 1; } catch (int) { A a(1); try { A b(2); throw 2.5; } catch (char) { std::printf("no "); } } }
void bare() { try { throw 1; } catch (int) { A a(3); try { throw 3.5; } catch (char) { std::printf("no "); } } }
void body() { try { A a(4); try { throw 4.5; } catch (char) { std::printf("no "); } } catch (int) { std::printf("no "); } }
void deep() { A z(5); try { throw 1; } catch (int) { A a(6); try { throw 'c'; } catch (char) { A b(7);
    try { throw 5.5; } catch (long) { std::printf("no "); } } } }
int main() {
    try { handler(); } catch (double d) { std::printf("%.1f\n", d); }
    try { bare(); } catch (double d) { std::printf("%.1f\n", d); }
    try { body(); } catch (double d) { std::printf("%.1f\n", d); }
    try { deep(); } catch (double d) { std::printf("%.1f\n", d); }
    return 0;
}
