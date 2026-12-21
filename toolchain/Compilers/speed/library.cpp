// speed.ps1's C++ programs: what the library costs - strings, vectors, maps, sort, virtual calls - for cpp11, Microsoft's
// cl and TI's cl6x, each with its own library, on Windows and the C6747. The lines are as kernels.c's.
#include <algorithm>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
#ifdef _WIN32
extern "C" int QueryPerformanceCounter(void *);
extern "C" int QueryPerformanceFrequency(void *);
enum { RUNS = 25, REP = 100 };
static double now() { unsigned int c[2], f[2]; QueryPerformanceCounter(c); QueryPerformanceFrequency(f);
    return (c[1] * 4294967296.0 + c[0]) * 1e6 / (f[1] * 4294967296.0 + f[0]); }
#else
extern cregister volatile unsigned int TSCL;
enum { RUNS = 1, REP = 1 };
static double now() { return (double)TSCL; }
#endif
typedef unsigned int u32;
static const char *const words[] = { "int", "return", "while", "counter", "for", "struct", "value", "if", "else", "table", "switch", "case", "x", "total", "break", "const" };
static u32 next(u32 &r) { r = r * 1103515245u + 12345u; return r >> 8; }

static int keyword(const std::string &w) {
    if (w == "int") return 1; if (w == "return") return 2; if (w == "while") return 3; if (w == "for") return 4; if (w == "struct") return 5;
    if (w == "if") return 6; if (w == "else") return 7; if (w == "switch") return 8; if (w == "case") return 9; if (w == "break") return 10; if (w == "const") return 11;
    return 0;
}
u32 keywords() { std::vector<std::string> v; for (int i = 0; i < 16; i++) v.push_back(words[i]);
    u32 s = 0; for (int k = 0; k < REP * 10; k++) for (std::size_t i = 0; i < v.size(); i++) s = s * 3 + (u32)keyword(v[i]); return s; }
u32 building() { u32 n = 0; for (int k = 0; k < REP; k++) { std::string s; for (int i = 0; i < 200; i++) { s += words[i % 16]; s += ' '; s.push_back((char)('a' + i % 26)); }
    std::string t = s.substr(10, 300) + s; n += (u32)t.size() + (u32)t[t.size() / 2]; } return n; }
u32 vectors() { u32 n = 0; for (int k = 0; k < REP; k++) { std::vector<int> v; for (int i = 0; i < 2000; i++) v.push_back(i ^ k); std::vector<int> w(v); w.insert(w.end(), v.begin(), v.end());
    for (std::size_t i = 0; i < w.size(); i += 7) n += (u32)w[i]; } return n; }
u32 int_map() { u32 n = 0, r = 7; for (int k = 0; k < REP; k++) { std::map<int, int> m; for (int i = 0; i < 400; i++) m[(int)(next(r) % 1000)] += i;
    for (int i = 0; i < 1000; i += 3) { std::map<int, int>::iterator it = m.find(i); if (it != m.end()) { n += (u32)it->second; if (i % 2) m.erase(it); } } n += (u32)m.size(); } return n; }
u32 word_count() { u32 n = 0, r = 3; for (int k = 0; k < REP; k++) { std::map<std::string, int> m; for (int i = 0; i < 300; i++) { std::string w = words[next(r) % 16]; if (i % 3 == 0) w += words[next(r) % 16]; m[w]++; }
    for (std::map<std::string, int>::const_iterator it = m.begin(); it != m.end(); ++it) n = n * 5 + (u32)it->second + (u32)it->first.size(); } return n; }
struct Item { int key; double weight; };
static bool lighter(const Item &a, const Item &b) { return a.weight < b.weight || (a.weight == b.weight && a.key < b.key); }
u32 sorting() { u32 n = 0, r = 11; for (int k = 0; k < REP; k++) { std::vector<Item> v; for (int i = 0; i < 500; i++) { Item t; t.key = i; t.weight = next(r) % 4096 / 8.0; v.push_back(t); }
    std::sort(v.begin(), v.end(), lighter); n = n * 7 + (u32)v[0].key + (u32)v[250].key + (u32)v[499].key; } return n; }
struct Shape { virtual ~Shape() {} virtual int area() const = 0; };
struct Box : Shape { int w, h; Box(int a, int b) : w(a), h(b) {} int area() const { return w * h; } };
struct Tri : Shape { int b, h; Tri(int a, int c) : b(a), h(c) {} int area() const { return b * h / 2; } };
u32 shapes() { std::vector<Shape *> v; for (int i = 0; i < 100; i++) if (i % 3) v.push_back(new Box(i, 3)); else v.push_back(new Tri(i, 5));
    u32 n = 0; for (int k = 0; k < REP * 10; k++) for (std::size_t i = 0; i < v.size(); i++) n += (u32)v[i]->area(); for (std::size_t i = 0; i < v.size(); i++) delete v[i]; return n; }

typedef u32 (*Kernel)();
static const struct { const char *name; Kernel run; } kernels[] = { { "keywords", keywords }, { "building", building }, { "vectors", vectors },
    { "int_map", int_map }, { "word_count", word_count }, { "sorting", sorting }, { "shapes", shapes } };
int main() {
#ifndef _WIN32
    TSCL = 0;
#endif
    for (int i = 0; i < (int)(sizeof kernels / sizeof kernels[0]); i++) {
        volatile Kernel run = kernels[i].run; double best = 0; u32 sum = 0;
        for (int r = 0; r < RUNS; r++) { double t = now(); sum = run(); t = now() - t; if (r == 0 || t < best) best = t; }
        std::printf("%s %u %.1f\n", kernels[i].name, sum, best);
    }
    return 0;
}
