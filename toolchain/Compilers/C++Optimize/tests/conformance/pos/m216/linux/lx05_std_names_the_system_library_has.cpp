// cpp11 2.16: std::locale, the facets and random engines are this library's own, and on Linux the system's
// library must not reach them by name: it did, and a program that used one died before main.
#include <cstdio>
#include <locale>
#include <random>
#include <sstream>
#include <string>
int main() {
    std::ostringstream out; out << 42 << ' ' << 1.5 << ' ' << std::string("text");
    std::locale l; std::locale c = std::locale::classic();
    std::mt19937 r(1);
    const unsigned long first = r();
    std::printf("%s|%d|%d|%lu\n", out.str().c_str(), int(l == c), int(std::isdigit('7', l)), first);
    return 0;
}
