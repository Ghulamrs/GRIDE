// cpp11 2.19: the headers whose layouts the run-time library and the system were built with fix their own packing
// (#pragma pack(push, 8) ... pack(pop)), as Microsoft's do - so a program built with -Zp1, or one that includes them
// under its own #pragma pack(1), has those types as the library has them. Before, struct stat under -Zp1 was 46 bytes
// with st_size at 18 (48 and 20 in the library that fills it); c90.s cases\packhdr41.c calls stat() too.
// The same output with no -Zp and with -Zp1, -Zp2, -Zp4: headers.expected.
#pragma pack(push, 1)
#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <cwchar>
#include <cfenv>
#include <cinttypes>
#include <exception>
#include <new>
#include <typeinfo>
#include <sys/stat.h>
#include <io.h>
#include <windows.h>
#pragma pack(pop)

struct Mine { char c; double d; };   // the program's own: 16 with no -Zp, 9 with -Zp1

int main() {
    std::printf("stat %d %d %d\n", (int)sizeof(struct stat), (int)offsetof(struct stat, st_size), (int)offsetof(struct stat, st_mtime));
    std::printf("SECURITY_ATTRIBUTES %d %d %d\n", (int)sizeof(SECURITY_ATTRIBUTES),
                (int)offsetof(SECURITY_ATTRIBUTES, lpSecurityDescriptor), (int)offsetof(SECURITY_ATTRIBUTES, bInheritHandle));
    std::printf("SYSTEM_INFO %d CRITICAL_SECTION %d\n", (int)sizeof(SYSTEM_INFO), (int)sizeof(CRITICAL_SECTION));
    std::printf("tm %d lconv %d div_t %d lldiv_t %d imaxdiv_t %d fenv_t %d mbstate_t %d fpos_t %d\n", (int)sizeof(std::tm),
                (int)sizeof(std::lconv), (int)sizeof(std::div_t), (int)sizeof(std::lldiv_t), (int)sizeof(imaxdiv_t),
                (int)sizeof(std::fenv_t), (int)sizeof(std::mbstate_t), (int)sizeof(std::fpos_t));
    std::printf("exception %d bad_alloc %d type_info %d bad_cast %d\n", (int)sizeof(std::exception), (int)sizeof(std::bad_alloc),
                (int)sizeof(std::type_info), (int)sizeof(std::bad_cast));
    std::printf("max_align_t %d\n", (int)alignof(std::max_align_t));
    std::printf("Mine %s\n", sizeof(Mine) == 16 || sizeof(Mine) == 9 || sizeof(Mine) == 10 || sizeof(Mine) == 12 ? "packed as asked" : "?");
    return 0;
}
