// Spec: ISO C99 7.19.6.9 - vfscanf: fscanf with the arguments in a va_list. RTS6x's Scanner, the stream locked for
// the call as fscanf locks it (StreamWin.h). The compilers' <stdarg.h> declares vfscanf's stream as a void *, which
// needs no FILE there.
// A member of its own (grt 1.3): the UCRT defines this name inline, so an object cl compiled brings its own, and a
// member holding another name beside it would meet that one in the link (c\wstdio.cpp says it of the wide ones).
#include <stdarg.h>
#include "stdio/Scanner.h"
#include "StreamWin.h"

extern "C" int vfscanf(void *file, const char *format, va_list args)
{
    FILE *stream = static_cast<FILE *>(file);
    grt::valid(stream);
    va_list mine;
    va_copy(mine, args);
    bool held = grt::lock(stream);
    rts6x::InputSource in(stream);
    int n = rts6x::Scanner(in, &mine).run(format);
    grt::unlock(stream, held);
    va_end(mine);
    return n;
}
