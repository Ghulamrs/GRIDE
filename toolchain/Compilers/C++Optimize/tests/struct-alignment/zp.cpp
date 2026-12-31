// cpp11 2.18: -Zp<n> is the packing the file starts with, and what #pragma pack() and a pop to the bottom return to.
// Built with each -Zp (and none) by run-struct-alignment.ps1; zp.expected has one line for each.
#include <cstdio>
#include <cstddef>

struct S { char c; double d; short s; int i; };
#pragma pack(1)
struct P { char c; double d; };
#pragma pack()
struct T { char c; double d; short s; int i; };
#pragma pack(push, 2)
struct Q { char c; double d; };
#pragma pack(pop)
struct R { char c; int i; };

int main() {
    std::printf("S %d: %d %d %d, P %d, T %d: %d, Q %d, R %d: %d\n", (int)sizeof(S), (int)offsetof(S, d),
                (int)offsetof(S, s), (int)offsetof(S, i), (int)sizeof(P), (int)sizeof(T), (int)offsetof(T, i),
                (int)sizeof(Q), (int)sizeof(R), (int)offsetof(R, i));
    return 0;
}
