// Two shifts of one unsigned value that make up its width are a rotate; nothing else is.
#include <cstdio>
typedef unsigned U; typedef unsigned long long UL;
#define R(x, n) ((x) >> (n) | (x) << (32 - (n)))
#define RL(x, n) ((x) << (n) | (x) >> (64 - (n)))
static U f(U x) { return R(x, 7) ^ R(x, 18) ^ x >> 3; }
static UL g(UL x) { return RL(x, 13) + RL(x, 51) + (x << 1 | x >> 63); }
static int s(int x) { return (int)((unsigned)x << 5) | x >> 27; }
static U no(U x) { return (x >> 7 | x << 24) + (x >> 9 | x << 23) * 3; }
static U two(U x, U y) { return (x >> 8 | y << 24) ^ (y >> 8 | x << 24); }
static U ch(unsigned char c) { return (unsigned char)(c >> 3 | c << 5); }
static U plus(U x) { return (x >> 11) + (x << 21) ^ ((x >> 4) ^ (x << 28)); }
int main() {
    U v[] = { 0, 1, 0x80000000u, 0xffffffffu, 0x12345678u, 0xdeadbeefu }; U h = 0; UL k = 0;
    for (int i = 0; i < 6; i++) { h = h * 31 + f(v[i]); k = k * 31 + g(v[i] * 0x100000001ULL + i); h = h * 7 + (U)s((int)v[i]) + no(v[i]) + two(v[i], v[5 - i]) + ch((unsigned char)v[i]) + plus(v[i]); }
    std::printf("%08x %016llx\n", h, k); return 0;
}
