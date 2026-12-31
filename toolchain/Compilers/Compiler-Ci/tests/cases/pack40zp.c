/* c90 1.40: -Zp<n> is the packing the file starts with, and what #pragma pack() and a pop to the bottom return to.
   Built with each -Zp (and none) by run-c90.ps1; pack40zp.expected has one line for each. */
#include <stdio.h>
#include <stddef.h>

struct S { char c; double d; short s; int i; };
#pragma pack(1)
struct P { char c; double d; };
#pragma pack()
struct T { char c; double d; short s; int i; };
#pragma pack(push, 2)
struct Q { char c; double d; };
#pragma pack(pop)
struct R { char c; int i; };

int main(void)
{
    printf("S %d: %d %d %d, P %d, T %d: %d, Q %d, R %d: %d\n", (int)sizeof(struct S), (int)offsetof(struct S, d),
           (int)offsetof(struct S, s), (int)offsetof(struct S, i), (int)sizeof(struct P), (int)sizeof(struct T),
           (int)offsetof(struct T, i), (int)sizeof(struct Q), (int)sizeof(struct R), (int)offsetof(struct R, i));
    return 0;
}
