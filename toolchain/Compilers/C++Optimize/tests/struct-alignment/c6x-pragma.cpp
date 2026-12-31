// cpp11 2.18: #pragma pack on the C6747 is refused as before - its loads are aligned only.
#pragma pack(1)
struct S { char c; int i; };
int main() { return sizeof(S); }
