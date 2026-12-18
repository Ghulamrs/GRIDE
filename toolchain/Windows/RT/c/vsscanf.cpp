// Spec: ISO C99 7.19.6.12 - vsscanf: sscanf with the arguments in a va_list, by RTS6x's Scanner.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (c\wstdio.cpp says it of the wide ones).
#include <stdarg.h>
#include "stdio/Scanner.h"

extern "C" int vsscanf(const char *s, const char *format, va_list args)
{
    va_list mine;
    va_copy(mine, args);
    rts6x::InputSource in(s);
    int n = rts6x::Scanner(in, &mine).run(format);
    va_end(mine);
    return n;
}
