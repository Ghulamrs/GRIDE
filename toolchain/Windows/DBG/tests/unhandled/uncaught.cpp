// uncaught.cpp - an exception the program catches, then one nothing catches (unhandled.ps1; the full-scale audit of
// 2026-12-16, D4). The first word of the command line chooses what is thrown: runtime (the default), range, mine,
// text, int. The lines the session's breakpoints name carry a "// line:" mark; unhandled.ps1 finds them by it.
#include <cstdio>
#include <stdexcept>

struct MyError : std::runtime_error {
    explicit MyError(const char* m) : std::runtime_error(m) {}
};

static int risky(int n, const char* what)
{
    if (n > 50) {
        if (what[0] == 'r' && what[1] == 'a') throw std::out_of_range("index 7");
        if (what[0] == 'm') throw MyError("mine");
        if (what[0] == 't') throw "no memory";
        if (what[0] == 'i') throw 42;
        throw std::runtime_error("too big");
    }
    return n + 1;                                       // line: after-throw
}

int main(int argc, char** argv)
{
    const char* what = argc > 1 ? argv[1] : "runtime";
    try {
        throw std::runtime_error("first");
    } catch (const std::exception& e) {
        printf("caught: %s\n", e.what());
    }
    int total = risky(99, what);
    printf("after the throw: %d\n", total);             // line: after-main
    return 0;
}
