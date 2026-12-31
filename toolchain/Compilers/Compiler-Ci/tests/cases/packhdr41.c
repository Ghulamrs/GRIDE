/* c90 1.41: the headers whose layouts the run-time library and the system were built with fix their own packing
   (#pragma pack(push, 8) ... pack(pop)), as Microsoft's do - so a program built with -Zp1, or one that includes them
   under its own #pragma pack(1), has those types as the library has them. Before, struct stat under -Zp1 was 46 bytes
   with st_size at 18 (48 and 20 in the library that fills it), and stat() gave a 10-byte file thousands of bytes.
   The same output with no -Zp and with -Zp1, -Zp2, -Zp4: packhdr41.expected. */
#pragma pack(push, 1)
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <sys/stat.h>
#include <windows.h>
#pragma pack(pop)

struct mine { char c; double d; };   /* the program's own: 16 with no -Zp, 9 with -Zp1 */

int main(void)
{
    struct stat st;
    FILE *f = fopen("packhdr41.tmp", "w");
    if (f == NULL) { printf("no file\n"); return 1; }
    fputs("0123456789", f);
    fclose(f);
    printf("stat %d %d %d\n", (int)sizeof(struct stat), (int)offsetof(struct stat, st_size), (int)offsetof(struct stat, st_mtime));
    if (stat("packhdr41.tmp", &st) == 0) printf("packhdr41.tmp: %ld bytes\n", (long)st.st_size);
    remove("packhdr41.tmp");
    printf("SECURITY_ATTRIBUTES %d %d %d\n", (int)sizeof(SECURITY_ATTRIBUTES),
           (int)offsetof(SECURITY_ATTRIBUTES, lpSecurityDescriptor), (int)offsetof(SECURITY_ATTRIBUTES, bInheritHandle));
    printf("tm %d lconv %d div_t %d ldiv_t %d\n", (int)sizeof(struct tm), (int)sizeof(struct lconv), (int)sizeof(div_t), (int)sizeof(ldiv_t));
    printf("mine %s\n", sizeof(struct mine) == 16 || sizeof(struct mine) == 9 || sizeof(struct mine) == 10 || sizeof(struct mine) == 12 ? "packed as asked" : "?");
    return 0;
}
