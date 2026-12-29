// cpp11 2.16: the type_info of a class that a `throw(T...)` list alone names is written on Linux, where the list is a
// filter of the body's own table; the program did not link.
#include <cstdio>
struct Only { int k; };
struct Other { int k; };
void f(int k) throw(Only, Other, int) { if (k) throw k; std::printf("f "); }
void g() throw(Other) { std::printf("g "); }
int main() { f(0); g(); try { f(7); } catch (int k) { std::printf("%d\n", k); } return 0; }
