// Spec: ISO C 7.24.2 (wide formatted output) - swprintf, as vswprintf.cpp says.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "fmt/Printer.h"

extern "C" int swprintf(wchar_t *s, size_t n, const wchar_t *format, ...)
{
    if (!s && n != 0) __grt_fail_fast();
    va_list args;
    va_start(args, format);
    int r = grt::wprintToMemory(s, n, format, &args);
    va_end(args);
    return r;
}
