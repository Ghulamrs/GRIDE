// A range of a vector's own elements put into it: with room and without, at the end, in front and within the range.
#include <cstdio>
#include <string>
#include <vector>
static void show(const std::vector<int> &v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%d ", v[i]); std::printf("\n"); }
static void show(const std::vector<std::string> &v) { for (std::size_t i = 0; i < v.size(); i++) std::printf("%s ", v[i].c_str()); std::printf("\n"); }
template <class T> static void each(const T *raw, std::size_t room) {
    std::vector<T> a(raw, raw + 6), b(a), c(a), d(a), e(a);
    a.reserve(room); b.reserve(room); c.reserve(room); d.reserve(room); e.reserve(room);
    a.insert(a.end(), a.begin(), a.begin() + 2); show(a);
    b.insert(b.begin(), b.begin() + 3, b.end()); show(b);
    c.insert(c.begin() + 2, c.begin() + 1, c.begin() + 5); show(c);
    d.insert(d.end(), d.begin(), d.end()); d.insert(d.end(), d.begin(), d.end()); show(d);
    const std::vector<T> &r = e; e.insert(e.begin() + 1, r.begin(), r.end()); show(e);
}
int main() {
    const int raw[6] = { 5, 1, 4, 2, 3, 9 };
    const std::string words[6] = { "one", "two", "a word longer than the room within", "four", "five", "six" };
    each(raw, 0); each(raw, 64); each(words, 0); each(words, 64);
    std::vector<int> none; none.insert(none.end(), none.begin(), none.end()); std::printf("%d\n", (int)none.size());
    return 0;
}
