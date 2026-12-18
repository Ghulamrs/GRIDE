// Spec: ISO C 7.24.2 and 7.24.3 (wchar.h: wide formatted and character I/O), as the Microsoft runtime has them on
// a stream opened as every grt stream is, without a Unicode mode (tests\wide\wide.expected):
// - In text mode a wide character is the byte of its value, in the "C" locale: fputwc of one past 0xFF answers WEOF
//   with errno EILSEQ, and the wide printf family writes '?' for it. Once setlocale asks for UTF-8 it is written as
//   UTF-8, and only a surrogate has no bytes, which writes nothing. In binary mode it is two bytes, low first.
// - fgetwc reads one byte in text mode, CR LF and CTRL+Z as narrow reading takes them, and two in binary mode;
//   ungetwc gives back the same, in UTF-8 too. fputws answers 0, or EOF.
// - The wprintf family reads a wide format with the runtime's legacy meanings (Printer.h): %s and %c wide, %S and
//   %C narrow. swprintf and vswprintf write at most n code units with the NUL and answer -1 for a text that does not
//   fit, written as far as it goes.
// - The wscanf family reads with the same meanings, by RTS6x's scanner over a wide source: the format's
//   conversions are given their lengths (%s as %ls, %S as %s ...). As there, white space and digits are ASCII's;
//   the runtime's also take other scripts', and a format's own characters past 0xFF match nothing here.
// Here are the character functions. The two formatted families are a member to a name (wprintf.cpp, fwprintf.cpp,
// swprintf.cpp, vswscanf.cpp ... - grt 1.3): the UCRT defines those twelve names inline, so an object cl compiled
// brings its own, and this member, which a program's fputws or getwchar pulls into the link, would then define
// them a second time ("wprintf already defined").
#include <errno.h>
#include <stdlib.h>
#include <wchar.h>
#include "fmt/Printer.h"
#include "StreamWin.h"

// a stream's next wide character and its return, the stream locked (widein.cpp)
extern "C" int __grt_get_wide(FILE *f);
extern "C" void __grt_unget_wide(int c, FILE *f);

namespace {

bool textMode(FILE *f)
{
    int info = __grt_descriptor(f->fd);
    return info >= 0 && (info & GRT_TEXT) != 0;
}

// fputwc's work, the stream locked
wint_t putWide(wchar_t c, FILE *f)
{
    if (textMode(f)) {
        char b[3];
        int n = grt::narrowUnit(c, b);
        if (n < 0) {
            errno = EILSEQ;
            return __grt_utf8 ? c : WEOF;       // the Microsoft runtime's: in UTF-8 nothing written, and no failure said
        }
        return grt::put(f, b, (unsigned)n) < 0 ? WEOF : c;
    }
    char two[2] = { (char)(c & 0xFF), (char)(c >> 8) };
    return grt::put(f, two, 2) < 0 ? WEOF : c;
}

}  // namespace

extern "C" wint_t fputwc(wchar_t c, FILE *stream)
{
    grt::valid(stream);
    bool held = grt::lock(stream);
    wint_t r = putWide(c, stream);
    grt::unlock(stream, held);
    return r;
}

extern "C" wint_t putwc(wchar_t c, FILE *stream)
{
    return fputwc(c, stream);
}

extern "C" wint_t putwchar(wchar_t c)
{
    return fputwc(c, &_ftable[1]);
}

extern "C" int fputws(const wchar_t *s, FILE *stream)
{
    if (!s) __grt_fail_fast();
    grt::valid(stream);
    bool held = grt::lock(stream);
    int r = 0;
    for (; *s; s++)
        if (putWide(*s, stream) == WEOF) { r = EOF; break; }
    grt::unlock(stream, held);
    return r;
}

extern "C" wint_t fgetwc(FILE *stream)
{
    grt::valid(stream);
    bool held = grt::lock(stream);
    int c = __grt_get_wide(stream);
    grt::unlock(stream, held);
    return c == EOF ? WEOF : (wint_t)c;
}

extern "C" wint_t getwc(FILE *stream)
{
    return fgetwc(stream);
}

extern "C" wint_t getwchar(void)
{
    return fgetwc(&_ftable[0]);
}

extern "C" wint_t ungetwc(wint_t c, FILE *stream)
{
    grt::valid(stream);
    if (c == WEOF) return WEOF;
    bool held = grt::lock(stream);
    wint_t r = c;
    if (textMode(stream)) {
        if (c > 0xFF || rts6x::Stream(stream).unget((int)c) == EOF) r = WEOF;
    } else {
        rts6x::Stream in(stream);
        if (in.unget((int)(c >> 8)) == EOF || in.unget((int)(c & 0xFF)) == EOF) r = WEOF;
    }
    grt::unlock(stream, held);
    return r;
}

extern "C" wchar_t *fgetws(wchar_t *s, int n, FILE *stream)
{
    grt::valid(stream);
    if (!s || n <= 0) __grt_fail_fast();
    bool held = grt::lock(stream);
    int i = 0;
    while (i < n - 1) {
        int c = __grt_get_wide(stream);
        if (c == EOF) break;
        s[i++] = (wchar_t)c;
        if (c == L'\n') break;
    }
    grt::unlock(stream, held);
    if (i == 0 && n > 1) return 0;
    s[i] = 0;
    return s;
}
