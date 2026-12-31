// What a branch, a call, a throw or a store through a pointer may change is read again; what it cannot is not.
#include <cstdio>
#include <stdexcept>
static int calls; static int *seen;
static int pokes(int v) { calls++; if (seen) *seen += v; if (v == 13) throw std::runtime_error("13"); return v * 2; }
int (*poke)(int) = pokes;
struct Small { int n, cap; int *at; Small() : n(0), cap(0), at(0) {} void add(int v) { if (n == cap) grow(v); else at[n] = v; n++; } void grow(int v); int store[64]; };
void Small::grow(int v) { cap = cap ? cap * 2 : 4; at = store; at[n] = v; }
static int join(int a, bool c) { int x = a, y = 5; if (c) { x = poke(a); y = 6; } else y = 5 + (x == a); return x * 10 + y; }
static int escaped(int a) { int x = a; seen = &x; int r = poke(1); r += x; int q = poke(2); r += q + x; seen = 0; return r + x; }
static int caught(int n) { int last = -1, sum = 0; for (int i = 0; i < n; i++) { try { last = i; sum += poke(i); last = i + 100; } catch (const std::exception &) { sum += last * 1000; last = 7; } } return sum + last; }
static int around(int n) { int k = 3, s = 0; for (int i = 0; i < n; i++) { s += k; if (i % 3 == 1) k = i; s ^= poke(k & 7); } return s; }
static int jumps(int n) { int a = 1, b = 2; again: if (n-- > 0) { int t = a; a = b; b = t + n; if (n & 1) goto again; a++; goto again; } return a * 100 + b; }
static int sums(int a, int b, int c, int d) { int r = 0; for (int i = 0; i < 6; i++) r += (a * b + c * d) * i + (poke(i) ? (a * b + c * d) : 0) + (a * b + c * d) % 7; return r; }
int main() {
    Small s; for (int i = 0; i < 40; i++) s.add(i * i); unsigned h = 0; for (int i = 0; i < s.n; i++) h = h * 3 + (unsigned)s.at[i];
    std::printf("%u %d %d %d\n", h, s.cap, join(4, true), join(4, false));
    int e = escaped(5), c = caught(20), a = around(15), j = jumps(9), m = sums(3, 4, 5, 6); std::printf("%d %d %d %d %d %d\n", e, c, a, j, m, calls); return 0;
}
