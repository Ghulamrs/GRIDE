struct CT { double v; template <class T> CT(T x) : v(x) {} CT(int a, int b) : v(a + b) {} };
struct DCT : CT { using CT::CT; };
struct E : DCT { using DCT::DCT; };
#include <cstdio>
int main() { DCT d(1.5); E e(7L); std::printf("%g %g\n", d.v, e.v); }
