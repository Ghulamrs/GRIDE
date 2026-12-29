// cpp11 2.16: an exception that leaves a noexcept function calls std::terminate, [except.spec]/9, in a function that has
// a try of its own too: out of a handler with a local. On Linux it went on to the caller.
#include <cstdio>
#include <cstdlib>
#include <exception>
struct Local { int k; Local() : k(1) {} ~Local() {} };
void ended() { std::printf("terminate\n"); std::fflush(stdout); std::exit(4); }
void f() noexcept { try { throw 1; } catch (int) { Local l; throw 2.5; } }
void fine() noexcept { try { throw 3; } catch (int k) { std::printf("fine %d\n", k); } }
int main() {
    std::set_terminate(ended);
    fine();
    try { f(); } catch (...) { std::printf("caught\n"); }
    return 0;
}
