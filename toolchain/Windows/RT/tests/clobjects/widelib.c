/* The cl side of the wide test (grt 1.3): built with cl /c /O2 /W0 /GS- /Zl. Each wide printf here is the UCRT's inline
   wrapper, so this object defines wprintf, fwprintf and swprintf itself; widemain.cpp, cpp11's, calls the runtime's.
   The same of vsscanf, where main calls vfscanf. */
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>

/* vsscanf, the UCRT's inline wrapper: this object's own */
static int scanText(const char *s, const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = vsscanf(s, f, a); va_end(a);
    return r;
}

void clWide(int n)
{
    wchar_t w[24];
    int i = 0;
    wprintf(L"cl wprintf %d\n", n);
    fwprintf(stdout, L"cl fwprintf %ls\n", L"wide");
    swprintf(w, 24, L"cl swprintf %d", n + 1);
    fputws(w, stdout); putwchar(L'\n');
    swscanf(L"57", L"%d", &i);
    wprintf(L"cl swscanf %d\n", i);
    scanText("46", "%d", &i);
    printf("cl vsscanf %d\n", i);
}
