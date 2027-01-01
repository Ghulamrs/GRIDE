// sort, stable order of equal keys in a map's walk, and a map's insertions and erasures, against a plain array.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>
static unsigned seed = 7; static int next(int n) { seed = seed * 1103515245u + 12345u; return (int)((seed >> 16) % (unsigned)n); }
struct Rec { int key; std::string name; }; static bool byKey(const Rec &a, const Rec &b) { return a.key != b.key ? a.key < b.key : a.name < b.name; }
int main() {
    int bad = 0;
    for (int n = 0; n < 130; n++) for (int kind = 0; kind < 4; kind++) {
        std::vector<int> v; std::vector<int> count(200); for (int i = 0; i < n; i++) { int x = kind == 0 ? next(200) : kind == 1 ? i : kind == 2 ? n - i : next(3); v.push_back(x); count[x]++; }
        if (n % 2) std::sort(v.begin(), v.end()); else { std::sort(v.begin(), v.end(), std::greater<int>()); std::reverse(v.begin(), v.end()); }
        for (int i = 0; i < n; i++) { if (i && v[i - 1] > v[i]) bad++; count[v[i]]--; } for (int i = 0; i < 200; i++) if (count[i]) bad++;
    }
    std::vector<Rec> r; for (int i = 0; i < 60; i++) { Rec x; x.key = next(9); x.name = std::string(1 + next(24), (char)('a' + next(26))); r.push_back(x); } std::sort(r.begin(), r.end(), byKey);
    for (std::size_t i = 1; i < r.size(); i++) if (byKey(r[i], r[i - 1])) bad++;
    std::map<int, int> m; std::vector<int> plain(300, -1); int have = 0;
    for (int k = 0; k < 4000; k++) { int x = next(300); if (next(5) < 3) { m[x] = k; if (plain[x] < 0) have++; plain[x] = k; } else { if (plain[x] >= 0) have--; plain[x] = -1; m.erase(x); } if ((int)m.size() != have) bad++; if (k % 97 == 0) { int at = -1; for (std::map<int, int>::iterator i = m.begin(); i != m.end(); ++i) { if (i->first <= at || plain[i->first] != i->second) bad++; at = i->first; } } }
    for (int x = 0; x < 300; x++) if ((m.find(x) != m.end()) != (plain[x] >= 0)) bad++;
    std::set<std::string> s; for (int k = 0; k < 300; k++) s.insert(std::string(next(4), 'z') + (char)('a' + next(6))); std::printf("%d %d %d %s\n", bad, (int)m.size(), (int)s.size(), s.begin()->c_str());
    return 0;
}
