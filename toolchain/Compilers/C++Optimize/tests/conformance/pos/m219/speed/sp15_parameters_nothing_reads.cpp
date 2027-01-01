// Parameters nothing reads beside ones that are read, in registers and on the stack; an address one past an object; and
// objects of functions taken into functions taken into others, exchanged member by member.
#include <algorithm>
#include <cstdio>
#include <vector>
struct Nothing {}; struct Less { bool operator()(int a, int b) const { return a < b; } };
static int first(int a, int, int, int, int e, int, int g, double) { int s = 0; for (int k = 0; k < a; k++) s = s * 3 + e - (g ^ k); return s; }
static double second(double, double b, int, float d, long long e, Nothing, double g, char, short i) { double s = b; for (int k = 0; k < i; k++) s = s * d + g - (double)e; return s; }
static int *third(const int *a, const int *ae, const int *b, const int *be, int *out, Less less) { while (a != ae && b != be) { if (less(*a, *b)) *out++ = *a++; else { if (!less(*b, *a)) ++a; ++b; } } while (a != ae) *out++ = *a++; return out; }
static int sum(const int *p, const int *end) { int s = 0; for (; p != end; ++p) s += *p; return s; }
static int ends(int k) { int only[4] = { k, k + 1, k + 2, k + 3 }; return sum(only, only + 4); }
template <class T> struct Holder { T a, b; int n; void swap(Holder &o) { T x = a; a = o.a; o.a = x; T y = b; b = o.b; o.b = y; int m = n; n = o.n; o.n = m; } };
template <class T> void swap(Holder<T> &p, Holder<T> &q) { p.swap(q); }
struct Outer { Holder<long long> h; int tag; void swap(Outer &o) { using ::swap; swap(h, o.h); int t = tag; tag = o.tag; o.tag = t; } };
static int (*volatile f1)(int, int, int, int, int, int, int, double) = first; static double (*volatile f2)(double, double, int, float, long long, Nothing, double, char, short) = second;
static int *(*volatile f3)(const int *, const int *, const int *, const int *, int *, Less) = third; static int (*volatile f4)(int) = ends;
int main() {
    std::printf("%d %.4f\n", f1(9, 1, 2, 3, 40, 5, 6, 7.5), f2(1, 2.5, 3, 0.5f, 6, Nothing(), 8.25, 'c', 7));
    const int a[6] = { 1, 2, 4, 6, 7, 9 }, b[4] = { 2, 3, 7, 8 }; int out[6]; int *e = f3(a, a + 6, b, b + 4, out, Less()); for (int *p = out; p != e; ++p) std::printf("%d ", *p);
    std::printf("| %d\n", f4(10)); e = std::set_difference(a, a + 6, b, b + 4, out); std::printf("%d %d\n", (int)(e - out), out[3]);
    Outer x = { { 1, 2, 3 }, 4 }, y = { { 5, 6, 7 }, 8 }; x.swap(y); std::printf("%lld %lld %d %d %lld %lld %d %d\n", x.h.a, x.h.b, x.h.n, x.tag, y.h.a, y.h.b, y.h.n, y.tag);
    std::vector<int> v(3, 5), w(1, 9); std::vector<std::vector<int> > z(2); z[0].swap(v); std::swap(z[0], w); z[1].swap(z[0]); std::printf("%d %d %d %d\n", (int)v.size(), w[2], z[1][0], (int)z[0].size());
    return 0;
}
