/* c90 1.41: on the C6747 a packing below 8 is refused where it is asked for - here by the push, after a pack(8) that
   was taken. */
#pragma pack(8)
struct A { char c; double d; };
#pragma pack(push, 2)
struct B { char c; double d; };
#pragma pack(pop)
int main(void) { return (int)sizeof(struct B); }
