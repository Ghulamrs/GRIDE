// Spec: ISO C 7.24.2 (wide formatted input) - fwscanf, as vfwscanf.cpp says.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "StreamWin.h"

extern "C" int fwscanf(FILE *stream, const wchar_t *format, ...)
{
    va_list args;
    va_start(args, format);
    int n = grt::wideScan(stream, format, &args);
    va_end(args);
    return n;
}
