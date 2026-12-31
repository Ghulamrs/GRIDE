#pragma pack(push, 1)
#pragma pack(pop, 2)
struct S { char c; int i; };
int main(void) { return sizeof(struct S); }
