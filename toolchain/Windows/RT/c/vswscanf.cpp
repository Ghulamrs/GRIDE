// Spec: ISO C 7.24.2 (wide formatted input) - vswscanf, by RTS6x's scanner over the wide string (widein.cpp).
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "StreamWin.h"

extern "C" int vswscanf(const wchar_t *s, const wchar_t *format, va_list args)
{
    return grt::wideScan(s, format, &args);
}
