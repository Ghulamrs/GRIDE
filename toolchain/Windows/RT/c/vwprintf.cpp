// Spec: ISO C 7.24.2 (wide formatted output) - vwprintf, vfwprintf to stdout.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (wstdio.cpp, widein.cpp).
#include <stdarg.h>
#include <wchar.h>
#include "fmt/Printer.h"
#include "StreamWin.h"

extern "C" int vwprintf(const wchar_t *format, va_list args)
{
    FILE *stream = &_ftable[1];
    bool held = grt::lock(stream);
    int n = grt::wprintToStream(stream, format, &args);
    grt::unlock(stream, held);
    return n;
}
