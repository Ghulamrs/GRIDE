// cpp11 2.18: pack(push, 3) is a packing refused, not a push named "3".
#pragma pack(push, 3)
struct S { char c; int i; };
int main() { return sizeof(S); }
