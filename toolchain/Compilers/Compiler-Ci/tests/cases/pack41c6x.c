/* c90 1.41: on the C6747 #pragma pack(8), pack(16), pack() and a push or pop that leaves one of them are taken - they
   pack nothing there, as -Zp8 and -Zp16 do not - so a header that fixes its own packing with pack(push, 8) is read.
   Below 8 the pragma is refused as before (pack41c6xbad.c). The same output on Windows. */
#include <stdio.h>
#include <stddef.h>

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

int main(void)
{
    printf("%d %d %d %d %d\n", (int)sizeof(struct A), (int)offsetof(struct A, d), (int)sizeof(struct B), (int)offsetof(struct B, d),
           (int)sizeof(struct C));
    printf("%d %d %d\n", (int)sizeof(struct D), (int)sizeof(struct E), (int)offsetof(struct E, d));
    return 0;
}
