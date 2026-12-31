/* c90 1.40: #pragma pack read on Windows, as cl and cpp11 read it - before, it was dropped and every packing gave the
   natural layout. Each struct's size, alignment and members' offsets under pack(1), (2), (4), (8), (16) and pack();
   push and pop, by name too; a struct inside a packed one; bit-fields and a union; an array of a packed struct. */
#include <stdio.h>
#include <stddef.h>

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
struct Out { char c; struct In in; double d; };
struct B { char c; int b : 4; int e : 8; char t; };
#pragma pack(2)
union U2 { char c[5]; int i; };
#pragma pack()
union UN { char c[5]; int i; };

/* the alignment of each: where it lands after a char */
struct A1 { char c; struct S1 x; };
struct A2 { char c; struct S2 x; };
struct A4 { char c; struct S4 x; };
struct A8 { char c; struct S8 x; };
struct A16 { char c; struct S16 x; };
struct AN { char c; struct SN x; };
struct AOut { char c; struct Out x; };
struct AU2 { char c; union U2 x; };

#define LAYOUT(T, A) printf(#T " %d %d: %d %d %d %d\n", (int)sizeof(struct T), (int)offsetof(struct A, x), \
    (int)offsetof(struct T, c), (int)offsetof(struct T, d), (int)offsetof(struct T, s), (int)offsetof(struct T, i))

int main(void)
{
    struct S1 arr[3];
    LAYOUT(S1, A1);
    LAYOUT(S2, A2);
    LAYOUT(S4, A4);
    LAYOUT(S8, A8);
    LAYOUT(S16, A16);
    LAYOUT(SN, AN);
    printf("P1 %d %d, P2 %d %d, P0 %d %d\n", (int)sizeof(struct P1), (int)offsetof(struct P1, i),
           (int)sizeof(struct P2), (int)offsetof(struct P2, i), (int)sizeof(struct P0), (int)offsetof(struct P0, i));
    printf("Out %d %d: %d %d %d\n", (int)sizeof(struct Out), (int)offsetof(struct AOut, x),
           (int)offsetof(struct Out, c), (int)offsetof(struct Out, in), (int)offsetof(struct Out, d));
    printf("B %d %d\n", (int)sizeof(struct B), (int)offsetof(struct B, t));
    printf("U2 %d %d, UN %d\n", (int)sizeof(union U2), (int)offsetof(struct AU2, x), (int)sizeof(union UN));
    printf("arr %d %d\n", (int)sizeof arr, (int)((char *)&arr[2].i - (char *)arr));
    return 0;
}
