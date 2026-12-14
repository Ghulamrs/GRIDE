// review.cpp - the C++ forms the review of 2026-12-11 found misread
#include <vector>

template <class T>
class Stack {
public:
    void push(const T &v) { items.push_back(v); }
    bool operator==(const Stack &other) const { bool same = true; return same; }
    operator bool() const { bool any = !items.empty(); return any; }
    ~Stack() { int gone = 0; }
private:
    std::vector<T> items;
};

class W {
public:
    W(int x) : a_(x), b_{1} { int ctorlocal = 0; }
private:
    int a_;
    int b_;
};

__declspec(dllexport) int exported(int z) { int inner = z; return inner; }

int g2{2};
std::vector<int> gv{1, 2, 3};

int sum(const std::vector<int> &v)
{
    int x{5};
    for (auto &e : v) x += e;
    int big = 1'000;
    int later = x;
    return later + big;
}
