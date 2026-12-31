// cpp11 2.19: on the C6747 #pragma pack(8), pack(16), pack() and a push or pop that leaves one of them are taken -
// they pack nothing there, as -Zp8 and -Zp16 do not - so a header that fixes its own packing with pack(push, 8) is
// read, the library's own among them. Below 8 the pragma is refused as before (-DBELOW).
#include <cstddef>
#include <cstdio>
#include <exception>
#include <new>
#include <typeinfo>

#pragma pack(push, 8)
struct A { char c; double d; short s; };
#pragma pack(16)
struct B { char c; double d; short s; };
#pragma pack()
struct C { char c; int i; };
#pragma pack(push, here, 16)
struct D { char c; long l; };
#pragma pack(pop, here)
#pragma pack(pop)
struct E { char c; double d; };
#ifdef BELOW
#pragma pack(push, 2)
struct F { char c; double d; };
#pragma pack(pop)
#endif

static_assert(sizeof(A) == 24 && offsetof(A, d) == 8, "A");
static_assert(sizeof(B) == 24 && offsetof(B, d) == 8, "B");
static_assert(sizeof(C) == 8 && sizeof(D) == 8, "C, D");
static_assert(sizeof(E) == 16 && offsetof(E, d) == 8, "E");

int main() { return 0; }
