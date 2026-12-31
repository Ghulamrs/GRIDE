// cpp11 2.18, Struct Member Alignment: each struct's size, alignment and members' offsets under #pragma pack(1), (2),
// (4), (8), (16) and pack(); push and pop, by name too; a struct inside a packed one; bit-fields, a union, an array,
// a derived class, and alignas(8) raising a member of a packed struct. Built with no -Zp: layout.expected.
#include <cstdio>
#include <cstddef>

#pragma pack(1)
struct S1 { char c; double d; short s; int i; };
#pragma pack(2)
struct S2 { char c; double d; short s; int i; };
#pragma pack(4)
struct S4 { char c; double d; short s; int i; };
#pragma pack(8)
struct S8 { char c; double d; short s; int i; };
#pragma pack(16)
struct S16 { char c; double d; short s; int i; };
#pragma pack()
struct SN { char c; double d; short s; int i; };

#pragma pack(push, outer, 1)
struct P1 { char c; int i; };
#pragma pack(push, 2)
struct P2 { char c; int i; };
#pragma pack(pop, outer)
struct P0 { char c; int i; };
#pragma pack(show)

struct In { char c; int i; };
#pragma pack(1)
struct Out { char c; In in; double d; };
struct B { char c; int b : 4; int e : 8; char t; };
struct Base { char c; };
struct Derived : Base { double d; };
struct AL { char c; alignas(8) int i; };
#pragma pack(2)
union U2 { char c[5]; int i; };
#pragma pack()
union UN { char c[5]; int i; };

#define LAYOUT(T) std::printf(#T " %d %d: %d %d %d %d\n", (int)sizeof(T), (int)alignof(T), \
    (int)offsetof(T, c), (int)offsetof(T, d), (int)offsetof(T, s), (int)offsetof(T, i))

int main() {
    S1 arr[3];
    LAYOUT(S1);
    LAYOUT(S2);
    LAYOUT(S4);
    LAYOUT(S8);
    LAYOUT(S16);
    LAYOUT(SN);
    std::printf("P1 %d %d, P2 %d %d, P0 %d %d\n", (int)sizeof(P1), (int)offsetof(P1, i),
                (int)sizeof(P2), (int)offsetof(P2, i), (int)sizeof(P0), (int)offsetof(P0, i));
    std::printf("Out %d %d: %d %d %d\n", (int)sizeof(Out), (int)alignof(Out),
                (int)offsetof(Out, c), (int)offsetof(Out, in), (int)offsetof(Out, d));
    std::printf("B %d %d\n", (int)sizeof(B), (int)offsetof(B, t));
    std::printf("Derived %d %d\n", (int)sizeof(Derived), (int)alignof(Derived));
    std::printf("AL %d %d %d\n", (int)sizeof(AL), (int)alignof(AL), (int)offsetof(AL, i));
    std::printf("U2 %d %d, UN %d\n", (int)sizeof(U2), (int)alignof(U2), (int)sizeof(UN));
    std::printf("arr %d %d\n", (int)sizeof arr, (int)((char *)&arr[2].i - (char *)arr));
    return 0;
}
