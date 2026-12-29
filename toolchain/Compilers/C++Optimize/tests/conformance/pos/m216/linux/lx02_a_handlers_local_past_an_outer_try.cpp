// cpp11 2.16: an exception that leaves a handler past an outer try of the same function that does not catch it destroys
// the handler's locals, [except.ctor]/1; on Linux the unwinder's table did not say so and they stood.
#include <cstdio>
struct A { int n; A(int k) : n(k) {} ~A() { std::printf("~%d ", n); } };
void one() { try { try { throw 1; } catch (int) { A a(5); throw 2.5; } } catch (char) { std::printf("no "); } }
void two() { try { try { throw 1; } catch (int) { A a(6); { A b(7); throw 'c'; } } } catch (int) { std::printf("no "); } }
void three() { A z(1); try { A y(2); try { throw 1; } catch (int) { A x(3); throw 3.5; } } catch (char) { } catch (long) { } }
void four() { try { try { throw 1; } catch (int) { A a(8); throw 4.5; } } catch (double d) { std::printf("in %.1f ", d); } }
int main() {
    try { one(); } catch (double d) { std::printf("%.1f\n", d); }
    try { two(); } catch (char c) { std::printf("%c\n", c); }
    try { three(); } catch (double d) { std::printf("%.1f\n", d); }
    four(); std::printf("\n");
    return 0;
}
