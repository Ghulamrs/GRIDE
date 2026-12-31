// push_back and a range insert at every length round a growth, a string's own characters among them.
#include <cstdio>
#include <string>
#include <vector>
int main() {
    std::string s; unsigned h = 0;
    for (int i = 0; i < 80; i++) { s.push_back(i ? s[(unsigned)i / 2] : 'q'); s += (char)('a' + i % 26); if (i % 5 == 0) s += s.back(); h = h * 31 + (unsigned)s.size() + (unsigned char)s[s.size() - 1]; if (s.c_str()[s.size()] != 0) std::puts("unterminated"); }
    std::wstring w; for (int i = 0; i < 20; i++) { w += L'x'; w.push_back((wchar_t)(L'a' + i)); }
    std::printf("%s %u %u\n", s.c_str(), h, (unsigned)w.size());
    for (int n = 0; n < 9; n++) for (int at = 0; at <= n; at++) for (int more = 0; more < 6; more++) {
        std::vector<int> v; std::vector<std::string> t; int b[6]; std::string c[6];
        for (int i = 0; i < n; i++) { v.push_back(i); t.push_back(std::string(1, (char)('0' + i))); }
        for (int i = 0; i < 6; i++) { b[i] = 100 + i; c[i] = std::string(20, (char)('A' + i)); }
        std::vector<int>::iterator p = v.insert(v.begin() + at, b, b + more); t.insert(t.begin() + at, c, c + more);
        h = h * 31 + (unsigned)(p - v.begin()); for (unsigned i = 0; i < v.size(); i++) h = h * 31 + (unsigned)v[i] + (unsigned)t[i].size() + (unsigned char)t[i][0];
    }
    std::printf("%u\n", h); return 0;
}
