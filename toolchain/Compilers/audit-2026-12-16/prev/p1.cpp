#include <cstdio>
struct A { int a; }; struct B { int b; }; struct D : A, B { int d; };
int main() { D d; d.a = 1; d.b = 2; d.d = 3; B *b = &d; D *c1 = (D *)b; D &r1 = (D &)*b; typedef D *DP; const B *cb = &d;
  std::printf("%d %d %d %d %d\n", (int)((char *)c1 - (char *)&d), (int)((char *)&r1 - (char *)&d), c1->d, (int)((char *)DP(b) - (char *)&d), (int)((char *)(D *)cb - (char *)&d)); }
