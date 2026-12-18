// The full-scale audit of 2026-12-16's w3\cxxabi (C20), unchanged but for these two lines: names, references, classes by
// value, virtual calls through the other compiler's table, two bases and a thunk, new and delete across objects.
#include <stdio.h>
#include "x.h"
using namespace geo;
int callbackMain(Vec v, int k) { return (int)(v.x * 100 + v.y * 10) + k; }
double MainShape::area() const { return 2.5; } const char *MainShape::name() const { return "main"; }
static int inc(int x) { return x + 1; }
int main() {
  Vec a(1, 2), b = make(3, 4); Vec c = a + b; unsigned char uc = 0; Pod p = makePod(21); 
  printf("%g %g %g\n", c.x, c.y, a.dot(b));
  printf("%d %d %d %d %d %d %d %d\n", over(1), over(1.0), over("s"), over(250, 10LL, uc), uc, over(c), over(p), over(&p, inc));
  { Shape *s = create(2, 3); MainShape m; printf("%d %d %s %s %d\n", use(*s), use(m), s->name(), m.name(), Shape::count); delete s; printf("%d\n", Shape::count); }
  { Multi m; Base1 *b1 = &m; Base2 *b2 = &m; printf("%d %d %d %d\n", b1->f1(), b2->f2(), useMulti(&m), m.f3()); }
  { long long r = big(1LL << 40, 0xf000000000000000ULL); printf("%x%08x %d\n", (unsigned)(r >> 32), (unsigned)r, (int)flag(true, 'c', -1, 65535, L'w', 1.5f, 2.5L, -7, 9)); }
  printf("%d %d %d %d %g\n", gcount, gconst, (int)next(Red), cbcall(callbackMain, a), twice(1.25));
  return 0; }
