// Spec: ISO C 7.24.2 (wide formatted input) - vfwscanf, by RTS6x's scanner over the stream read a wide character at
// a time (widein.cpp), the stream locked for the call.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "StreamWin.h"

extern "C" int vfwscanf(FILE *stream, const wchar_t *format, va_list args)
{
    return grt::wideScan(stream, format, &args);
}
