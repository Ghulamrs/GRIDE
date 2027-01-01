// Objects of 1 to 24 bytes given and returned by value, through calls that throw, with something to undo on the way:
// each made once and unmade once, and what a handler reads is what was thrown.
#include <cmath>
#include <cstdio>
static int alive, made;
struct Mark { int n; explicit Mark(int k) : n(k) { alive++; made++; } Mark(const Mark &o) : n(o.n) { alive++; } ~Mark() { alive--; } };
struct B1 { char a; }; struct B2 { char a, b; }; struct B4 { short a; char b; }; struct B8 { int a, b; }; struct D8 { double v; }; struct B16 { double a; int b; }; struct B24 { long long a, b; short c; };
static B1 f1(B1 x) { x.a = (char)(x.a + 1); return x; }
static B2 f2(B2 x, bool swap) { B2 r = { swap ? x.b : x.a, swap ? x.a : x.b }; return r; }
static B4 f4(B4 x, int k) { if (k > 3) throw k; x.a = (short)(x.a * 2); return x; }
static B8 f8(B8 x, int k) { Mark m(k); if (k == 2) throw x; B8 r = { x.b, x.a + m.n }; return r; }
static D8 fd(D8 x) { if (x.v < 0) throw D8(x); D8 r = { std::sqrt(x.v) }; return r; }
static B16 f16(B16 x, const B8 &y) { x.a += y.a; x.b -= y.b; return x; }
static B24 f24(B24 x) { x.a ^= x.b; x.c = (short)-x.c; return x; }
static int deep(int n) { Mark m(n); if (n == 0) throw 3.5; try { return deep(n - 1) + 1; } catch (int e) { return e; } }
static int guarded(int k) { Mark a(k); int r = 0; try { Mark b(k + 1); B4 x = { (short)k, 'q' }; r = f4(x, k).a + b.n; } catch (int e) { r = -e; } r += a.n; return r; }
int main() {
    B1 a = { 'x' }; B2 b = { 'p', 'q' }; B8 c = { 5, 6 }; D8 d = { 2.25 }; B16 e = { 1.5, 40 }; B24 f = { 12345678901LL, 77, 9 };
    std::printf("%c %c%c %c%c\n", f1(a).a, f2(b, true).a, f2(b, true).b, f2(b, false).a, f2(b, false).b);
    for (int k = 0; k < 6; k++) std::printf("%d ", guarded(k)); std::printf("\n");
    for (int k = 0; k < 4; k++) try { B8 r = f8(c, k); std::printf("%d,%d ", r.a, r.b); } catch (const B8 &t) { std::printf("[%d,%d] ", t.a, t.b); } std::printf("\n");
    try { std::printf("%.3f ", fd(d).v); d.v = -4; std::printf("%.3f ", fd(d).v); } catch (D8 t) { std::printf("[%.3f]\n", t.v); }
    e = f16(e, c); f = f24(f); std::printf("%.2f %d %lld %d\n", e.a, e.b, f.a, f.c);
    try { std::printf("%d\n", deep(6)); } catch (double v) { std::printf("%.1f\n", v); }
    double s = 0; for (int k = 0; k < 50; k++) s += std::sqrt(k * 0.37) - std::sqrt((double)k); std::printf("%.6f %.1f %d\n", s, std::sqrt(1e300) / 1e150, std::sqrt(-1.0) != std::sqrt(-1.0));
    std::printf("%d %d\n", alive, made > 0); return 0;
}
