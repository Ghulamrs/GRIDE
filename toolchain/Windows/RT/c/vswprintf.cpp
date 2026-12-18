// Spec: ISO C 7.24.2 (wide formatted output) - vswprintf: at most n code units with the NUL, and -1 for a text that
// does not fit, written as far as it goes (wstdio.cpp).
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "fmt/Printer.h"

extern "C" int vswprintf(wchar_t *s, size_t n, const wchar_t *format, va_list args)
{
    if (!s && n != 0) __grt_fail_fast();
    return grt::wprintToMemory(s, n, format, &args);
}
