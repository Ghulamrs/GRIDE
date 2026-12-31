// cpp11 2.19: the C++ library's headers fix their own packing (#pragma pack(push, 8) ... pack(pop)), as Microsoft's
// do, so a std::string, a container or a stream is the same object in a program built with -Zp1 as in a library built
// with the default - the struct-alignment study's question 6. Before, std::string was 41 bytes under -Zp1 for 48.
// The same output with no -Zp and with -Zp1, -Zp2, -Zp4, and the headers included under #pragma pack(1):
// library.expected.
#pragma pack(push, 1)
#include <string>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <memory>
#include <functional>
#include <sstream>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <tuple>
#include <complex>
#include <bitset>
#pragma pack(pop)

#include <cstdio>

struct Mine { char c; double d; };   // the program's own: packed as asked

int main() {
    std::printf("string %d wstring %d\n", (int)sizeof(std::string), (int)sizeof(std::wstring));
    std::printf("vector %d list %d deque %d\n", (int)sizeof(std::vector<int>), (int)sizeof(std::list<int>), (int)sizeof(std::deque<int>));
    std::printf("map %d set %d unordered_map %d\n", (int)sizeof(std::map<int, double>), (int)sizeof(std::set<char>),
                (int)sizeof(std::unordered_map<int, int>));
    std::printf("shared_ptr %d unique_ptr %d function %d\n", (int)sizeof(std::shared_ptr<int>), (int)sizeof(std::unique_ptr<int>),
                (int)sizeof(std::function<void()>));
    std::printf("ios_base %d ostringstream %d ifstream %d\n", (int)sizeof(std::ios_base), (int)sizeof(std::ostringstream),
                (int)sizeof(std::ifstream));
    std::printf("runtime_error %d pair %d tuple %d complex %d bitset %d\n", (int)sizeof(std::runtime_error),
                (int)sizeof(std::pair<char, double>), (int)sizeof(std::tuple<char, double>), (int)sizeof(std::complex<double>),
                (int)sizeof(std::bitset<40>));
    // and they work: a string through a stream, a map
    std::ostringstream o;
    std::map<int, std::string> m;
    m[2] = "two";
    m[1] = "one";
    for (std::map<int, std::string>::const_iterator it = m.begin(); it != m.end(); ++it) o << it->first << it->second << ' ';
    std::printf("%s\n", o.str().c_str());
    std::printf("Mine %s\n", sizeof(Mine) == 16 || sizeof(Mine) == 9 || sizeof(Mine) == 10 || sizeof(Mine) == 12 ? "packed as asked" : "?");
    return 0;
}
