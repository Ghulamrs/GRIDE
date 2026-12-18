// The wide scanf's pieces that RTS6x's scanner reaches, in a member of their own (grt 1.3): the scanner's wide
// source reads a stream through __grt_get_wide and __grt_unget_wide (InputSource.cpp), and the wscanf family gives
// it its format through narrowScanFormat. They were wstdio.cpp's, which then also defined swprintf, vswscanf and the
// rest of the wide family; an object of cl's defines those itself, inline from the UCRT's <wchar.h> and <stdio.h>,
// so a member of the library defining them too cannot be pulled into its link ("already defined", as Microsoft's
// link says it). compat\stdio_common.cpp scans through these alone; the wscanf family, a member to a name
// (vfwscanf.cpp ...), through wideScan.
#include <stdlib.h>
#include <wchar.h>
#include <stdarg.h>
#include "stdio/InputSource.h"
#include "stdio/Scanner.h"
#include "stdio/Stream.h"
#include "StreamWin.h"

namespace {

bool textMode(FILE *f)
{
    int info = __grt_descriptor(f->fd);
    return info >= 0 && (info & GRT_TEXT) != 0;
}

}  // namespace

namespace grt {

// The format of a wide scanf call as RTS6x's scanner reads it: each code unit a byte (past 0xFF, 0xFF), and each
// conversion's length made plain - %s %c %[ wide (l), %S %C narrow, w as l. In buf when it fits, else from malloc.
char *narrowScanFormat(const wchar_t *format, char *buf, size_t size, char **heap)
{
    size_t n = wcslen(format);
    char *to = buf;
    *heap = 0;
    if (2 * n + 1 > size) {
        *heap = (char *)malloc(2 * n + 1);
        if (!*heap) __grt_fail_fast();
        to = *heap;
    }
    size_t k = 0;
    const wchar_t *p = format;
    while (*p) {
        wchar_t c = *p++;
        to[k++] = (char)(c > 0xFF ? 0xFF : c);
        if (c != L'%') continue;
        if (*p == L'%') { to[k++] = '%'; p++; continue; }
        if (*p == L'*') to[k++] = (char)*p++;
        while (*p >= L'0' && *p <= L'9') to[k++] = (char)*p++;
        bool sized = false, narrow = false;
        if (*p == L'w') { to[k++] = 'l'; p++; sized = true; }
        else if (*p == L'l' || *p == L'h' || *p == L'L' || *p == L'j' || *p == L'z' || *p == L't' || *p == L'q') {
            narrow = *p == L'h';
            while (*p == L'l' || *p == L'h' || *p == L'L' || *p == L'j' || *p == L'z' || *p == L't' || *p == L'q')
                to[k++] = (char)*p++;
            sized = true;
        }
        wchar_t conversion = *p;
        if (!conversion) break;
        p++;
        if (conversion == L'S' || conversion == L'C') {
            to[k++] = (char)(conversion == L'S' ? 's' : 'c');
            continue;
        }
        if (!sized && !narrow && (conversion == L's' || conversion == L'c' || conversion == L'[')) to[k++] = 'l';
        to[k++] = (char)conversion;
        if (conversion == L'[') {
            if (*p == L'^') to[k++] = (char)*p++;
            if (*p == L']') to[k++] = (char)*p++;
            while (*p && *p != L']') { wchar_t s = *p++; to[k++] = (char)(s > 0xFF ? 0xFF : s); }
            if (*p == L']') to[k++] = (char)*p++;
        }
    }
    to[k] = 0;
    return to;
}

int wideScan(FILE *stream, const wchar_t *format, va_list *args)
{
    valid(stream);
    if (!format) __grt_fail_fast();
    char buf[256], *heap;
    const char *f = narrowScanFormat(format, buf, sizeof buf, &heap);
    bool held = lock(stream);
    rts6x::InputSource in(stream, true);
    int n = rts6x::Scanner(in, args).run(f);
    unlock(stream, held);
    free(heap);
    return n;
}

int wideScan(const wchar_t *s, const wchar_t *format, va_list *args)
{
    if (!s || !format) __grt_fail_fast();
    char buf[256], *heap;
    const char *f = narrowScanFormat(format, buf, sizeof buf, &heap);
    rts6x::InputSource in(s);
    int n = rts6x::Scanner(in, args).run(f);
    free(heap);
    return n;
}

}  // namespace grt

// The wide character the scanner reads next from a stream, locked by the caller (InputSource.cpp), or EOF
extern "C" int __grt_get_wide(FILE *f)
{
    rts6x::Stream in(f);
    int lo = in.get();
    if (lo == EOF || textMode(f)) return lo;
    int hi = in.get();
    return hi == EOF ? EOF : lo | (hi << 8);
}

extern "C" void __grt_unget_wide(int c, FILE *f)
{
    rts6x::Stream in(f);
    if (textMode(f)) {
        in.unget(c);
        return;
    }
    in.unget((c >> 8) & 0xFF);
    in.unget(c & 0xFF);
}
