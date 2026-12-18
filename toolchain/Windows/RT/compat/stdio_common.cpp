// Spec: the UCRT's __stdio_common_* functions (corecrt_stdio.h, corecrt_wstdio.h), in grtcompat (grt 1.3, the
// full-scale audit of 2026-12-16, C20). An object cl compiled calls printf, sprintf, sscanf and the rest through
// the UCRT's inline wrappers, which call these with the options, a locale and a va_list; so that such an object
// links with GRIDE's runtime and prints what it printed on Microsoft's, each is the runtime's own work underneath.
// GRIDE's compilers never call them.
//
// The object defines the wrappers themselves (printf, vsnprintf, vsscanf, swprintf ...) as COMDATs of its own, so
// these reach the runtime's engines - the format engine (c\fmt\Printer.h), RTS6x's scanner, the stream locks - and
// never the public names: such a name would be the object's wrapper, which calls back here, and the library member
// that defines it cannot join the link beside the object's ("already defined", as Microsoft's link says it too).
// For the same reason the wide scanner's pieces live in a member of their own, c\widein.cpp, and each name of the
// wide printf and scanf families in one of its own (c\wprintf.cpp ...), apart from c\wstdio.cpp's fputws and the rest;
// tests\clobjects\clobjects.ps1 holds the libraries to it.
//
// The options (the UCRT's _CRT_INTERNAL_PRINTF_ and _SCANF_ bits) as Microsoft's runtime takes them, measured
// against the UCRT of Windows SDK 10.0.26100 (tests\clobjects\stdio.c):
//   printf into memory, a buffer of n with a text of length L:
//     LEGACY_VSPRINTF_NULL_TERMINATION (1), _vsnprintf's: L < n the text and its NUL, L; L == n the text, no NUL,
//       n; L > n n characters, no NUL, -1. With bit 1 bit 2 means nothing.
//     STANDARD_SNPRINTF_BEHAVIOR (2), vsnprintf's: as much as n - 1 holds and the NUL, L.
//     neither: as much as n - 1 holds and the NUL; L when it fit, -2 when it did not.
//     A null buffer of 0 counts: L, whatever the options. A buffer of 0 that is not null: -1 (2: L).
//   The _s forms: a text that does not fit leaves "" and ends the program, as the UCRT's invalid parameter does;
//   vsnprintf_s with a count below n (or _TRUNCATE, (size_t)-1) cuts the text there and answers -1; with no buffer,
//   a size of 0 and a count of 0 it answers 0 and writes nothing.
//   The rest of the printf bits (three-digit exponents, the msvcrt and rounding compatibilities) change nothing
//   here: the runtime prints as the UCRT does by default.
//   scanf: SECURECRT (1), the _s forms, where %s, %c and %[ (and their wide forms) take a size after their pointer,
//   in characters, a string's with its NUL. A field that does not fit fails its conversion as the UCRT's does
//   (tests\clobjects\stdio.c): the buffer's first character is made 0 - what was stored after it stays - the
//   character that had no place is read, the scan ends and the field is not counted; the answer is the count so
//   far, or EOF when that is 0 and the input is at its end. So a string of size 1 only empties its buffer. A size
//   of 0 ends the scan before the conversion.
// Not given: the wide specifiers' ISO meanings (_CRT_STDIO_ISO_WIDE_SPECIFIERS; the runtime keeps the legacy ones,
// %s wide in a wide format, as the UCRT does by default); the locale argument (the runtime's own locale is used);
// and the positional forms, __stdio_common_vfprintf_p and the other _p's (%1$d), which the runtime does not read.
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "../c/fmt/Printer.h"
#include "../c/StreamWin.h"
#include "ctype/CharacterClass.h"
#include "stdio/InputSource.h"
#include "stdio/Scanner.h"

namespace {

enum : unsigned long long { LegacyNull = 1, Standard = 2, Secure = 1 };
const size_t Truncate = (size_t)-1;

template <class Ch> size_t length(const Ch *s) { size_t n = 0; while (s[n]) n++; return n; }
template <class Ch> void copy(Ch *to, const Ch *from, size_t n) { for (size_t i = 0; i < n; i++) to[i] = from[i]; }

// The text of a narrow format, its length: printToMemory counts what does not fit
int narrowLength(const char *format, va_list args)
{
    va_list mine;
    va_copy(mine, args);
    int n = grt::printToMemory(0, 0, true, format, &mine);
    va_end(mine);
    return n;
}

// A wide text formatted whole on the heap: its length, -1 when the format fails. wprintToMemory answers -1 both when
// the text does not fit and when the format fails; a text that did not fit fills the buffer to its last unit.
int wideText(const wchar_t *format, va_list args, wchar_t **text)
{
    size_t capacity = 256;
    for (;;) {
        wchar_t *buf = (wchar_t *)malloc(capacity * sizeof(wchar_t));
        if (!buf) { *text = 0; return -1; }
        va_list mine;
        va_copy(mine, args);
        int r = grt::wprintToMemory(buf, capacity, format, &mine);
        va_end(mine);
        if (r >= 0) { *text = buf; return r; }
        bool full = length(buf) == capacity - 1;
        free(buf);
        if (!full || capacity > 0x10000000) { *text = 0; return -1; }
        capacity *= 2;
    }
}

// The memory forms of the wide printf from a text already made: as the narrow ones, by the same options.
int wideToMemory(unsigned long long options, wchar_t *buf, size_t n, const wchar_t *text, int textLength)
{
    size_t L = (size_t)textLength;
    if (options & LegacyNull) {
        if (n == 0) return -1;
        copy(buf, text, L < n ? L : n);
        if (L < n) { buf[L] = 0; return textLength; }
        return L == n ? textLength : -1;
    }
    if (n == 0) return (options & Standard) ? textLength : -1;
    size_t k = L < n - 1 ? L : n - 1;
    copy(buf, text, k);
    buf[k] = 0;
    if (options & Standard) return textLength;
    return L < n ? textLength : -2;
}

unsigned element(const void *p, size_t i, bool wide)
{
    return wide ? (unsigned)((const wchar_t *)p)[i] : (unsigned)(unsigned char)((const char *)p)[i];
}

void setElement(void *p, size_t i, unsigned value, bool wide)
{
    if (wide) ((wchar_t *)p)[i] = (wchar_t)value;
    else ((char *)p)[i] = (char)value;
}

// One run of RTS6x's scanner over in: the pointers in slots, laid out as a va_list is on x86_64-windows, one 8-byte
// slot each.
int scanRun(rts6x::InputSource &in, const char *format, unsigned long long *slots)
{
    va_list args = (va_list)slots;
    return rts6x::Scanner(in, &args).run(format);
}

// The _s scanf (see the top). The scanner takes no sizes, so the format is read here and given to it in pieces:
// what cannot overrun its size - every other conversion, and a %s, %c or %[ whose own width fits - gathers in chunk
// and is scanned as it stands, with a %n at its end to say whether the scan came through it; a conversion that could
// overrun is scanned alone, straight into its buffer and to no more than fits, and the input's next character then
// says whether the field went on. The source counts its characters itself, so a %n of the program's stays right.
struct SecureScan {
    rts6x::InputSource &in;
    char *chunk;                    // the format gathered so far, and the pointers its conversions take
    size_t length;
    unsigned long long *slots;
    size_t taken;
    bool chunkConverts;             // whether chunk holds a conversion
    int total;                      // the fields assigned so far
    bool converted;                 // whether a conversion has been completed: an input failure after one is no EOF

    SecureScan(rts6x::InputSource &source, char *text, unsigned long long *pointers)
        : in(source), chunk(text), length(0), slots(pointers), taken(0), chunkConverts(false), total(0),
          converted(false) {}

    int failed(int r) const { return r == EOF && !converted ? EOF : total; }

    // The chunk scanned; false when the scan ends in it, result then the scan's answer
    bool flush(int &result)
    {
        if (length == 0) return true;
        int reached = -1;
        chunk[length] = '%'; chunk[length + 1] = 'n'; chunk[length + 2] = 0;
        slots[taken] = (unsigned long long)&reached;
        int r = scanRun(in, chunk, slots);
        bool converts = chunkConverts;
        length = 0; taken = 0; chunkConverts = false;
        if (r == EOF) { result = failed(r); return false; }
        total += r;
        if (reached < 0) { result = total; return false; }
        converted = converted || converts;
        return true;
    }

    // a conversion as the scanner reads it, onto to: the width when there is one, l for a wide buffer, a set's text
    static char *conversion(char *to, size_t width, bool wide, char c, const char *set, const char *setEnd)
    {
        *to++ = '%';
        char digits[24];
        int d = 0;
        for (; width; width /= 10) digits[d++] = (char)('0' + width % 10);
        while (d) *to++ = digits[--d];
        if (wide) *to++ = 'l';
        *to++ = c;
        while (set < setEnd) *to++ = *set++;
        *to = 0;
        return to;
    }

    // whether the input's next character belongs to the set: it is read if so
    bool nextInSet(const char *set, const char *setEnd, char *piece, int &r)
    {
        char one[4];
        conversion(piece, 1, false, '[', set, setEnd);
        unsigned long long slot = (unsigned long long)one;
        r = scanRun(in, piece, &slot);
        return r == 1;
    }

    int run(const char *f, va_list args, char *piece)
    {
        int result = 0;
        while (*f) {
            if (*f != '%') { chunk[length++] = *f++; continue; }
            const char *start = f++;
            if (*f == '%') { chunk[length++] = '%'; chunk[length++] = '%'; f++; continue; }
            bool suppressed = *f == '*';
            if (suppressed) f++;
            size_t width = 0;
            while (*f >= '0' && *f <= '9') { if (width < 100000000) width = width * 10 + (size_t)(*f - '0'); f++; }
            int longs = 0;
            bool w = false, h = false;
            for (;;) {
                if (*f == 'I' && ((f[1] == '3' && f[2] == '2') || (f[1] == '6' && f[2] == '4'))) f += 3;
                else if (*f == 'l') { longs++; f++; }
                else if (*f == 'w') { w = true; f++; }
                else if (*f == 'h') { h = true; f++; }
                else if (*f == 'L' || *f == 'z' || *f == 'j' || *f == 't' || *f == 'q' || *f == 'I') f++;
                else break;
            }
            char c = *f;
            if (!c) { while (start < f) chunk[length++] = *start++; break; }
            f++;
            const char *set = f;
            if (c == '[') {                               // the set, a ']' first (or after '^') being one of it
                if (*f == '^') f++;
                if (*f == ']') f++;
                while (*f && *f != ']') f++;
                if (*f) f++;
            }
            if (suppressed || !(c == 's' || c == 'S' || c == 'c' || c == 'C' || c == '[')) {
                while (start < f) chunk[length++] = *start++;
                if (!suppressed) slots[taken++] = (unsigned long long)va_arg(args, void *);
                chunkConverts = true;
                continue;
            }
            void *buffer = va_arg(args, void *);
            size_t size = va_arg(args, unsigned);
            bool wide = w || longs == 1 || ((c == 'S' || c == 'C') && !h);
            char kind = c == 'S' ? 's' : c == 'C' ? 'c' : c;
            bool characters = kind == 'c';
            if (size == 0) {                              // no buffer at all: the scan ends before it
                if (flush(result)) result = total;
                return result;
            }
            size_t fits = characters ? size : size - 1;   // a string keeps a place for its NUL
            size_t asks = width ? width : characters ? 1 : (size_t)-1;
            if (asks <= fits) {
                length = (size_t)(conversion(chunk + length, width, wide, kind, set, f) - chunk);
                slots[taken++] = (unsigned long long)buffer;
                chunkConverts = true;
                continue;
            }
            if (!flush(result)) return result;
            bool over = false;
            unsigned kept = 0;
            int r;
            if (fits == 0) {                              // a string of size 1: the first character is one too many
                if (kind == 's') {
                    int next;
                    do next = in.get(); while (next != EOF && rts6x::CharacterClass::space(next));
                    if (next == EOF) return failed(EOF);
                } else if (!nextInSet(set, f, piece, r)) return failed(r);
                over = true;
            } else {
                if (!characters) kept = element(buffer, fits, wide);
                int before = in.count();
                conversion(piece, fits, wide, kind, set, f);
                unsigned long long slot = (unsigned long long)buffer;
                r = scanRun(in, piece, &slot);
                if (r != 1) return failed(r);
                if (characters) {
                    if ((size_t)(in.count() - before) == fits) over = in.get() != EOF;
                } else {
                    size_t stored = 0;
                    while (stored < fits && element(buffer, stored, wide)) stored++;
                    if (stored == fits) {
                        if (kind == 's') {
                            int next = in.get();
                            if (next != EOF && !rts6x::CharacterClass::space(next)) over = true;
                            else in.unget(next);
                        } else over = nextInSet(set, f, piece, r);
                    }
                }
            }
            if (over) {                                   // as the UCRT leaves it: the buffer empty, the scan ended
                if (fits && !characters) setElement(buffer, fits, kept, wide);
                setElement(buffer, 0, 0, wide);
                return total > 0 ? total : in.endReached() ? EOF : 0;
            }
            total++;
            converted = true;
        }
        if (flush(result)) result = total;
        return result;
    }
};

// RTS6x's scanner over in, by a narrow format
int scanNarrow(rts6x::InputSource &in, const char *format, va_list args)
{
    va_list mine;
    va_copy(mine, args);
    int n = rts6x::Scanner(in, &mine).run(format);
    va_end(mine);
    return n;
}

// a scan, the _s forms' sizes honoured when the options ask for them
int scanWith(unsigned long long options, rts6x::InputSource &in, const char *format, va_list args)
{
    if (!format) __grt_fail_fast();
    if (!(options & Secure)) return scanNarrow(in, format, args);
    size_t n = length(format);
    char *chunk = (char *)malloc(n * 2 + 32);              // a conversion gains an l at most, the chunk its %n
    char *piece = (char *)malloc(n + 40);
    unsigned long long *slots = (unsigned long long *)malloc((n + 2) * sizeof(unsigned long long));
    int r = EOF;
    if (chunk && piece && slots) {
        va_list mine;
        va_copy(mine, args);
        r = SecureScan(in, chunk, slots).run(format, mine, piece);
        va_end(mine);
    }
    free(chunk);
    free(piece);
    free(slots);
    return r;
}

// by a wide format: given its lengths, as the wscanf family's (widein.cpp)
int scanWith(unsigned long long options, rts6x::InputSource &in, const wchar_t *format, va_list args)
{
    if (!format) __grt_fail_fast();
    char buf[256], *heap;
    const char *f = grt::narrowScanFormat(format, buf, sizeof buf, &heap);
    int n = scanWith(options, in, f, args);
    free(heap);
    return n;
}

// a string of at most count characters as a scanf reads it: the string itself, or a copy cut at count; null when
// there is no memory for the copy
template <class Ch>
const Ch *limited(const Ch *s, size_t count, Ch **cut)
{
    *cut = 0;
    if (!s) __grt_fail_fast();
    if (count == Truncate) return s;
    size_t n = 0;
    while (n < count && s[n]) n++;
    if (n < count) return s;
    *cut = (Ch *)malloc((count + 1) * sizeof(Ch));
    if (!*cut) return 0;
    copy(*cut, s, count);
    (*cut)[count] = 0;
    return *cut;
}

int printStream(FILE *stream, const char *format, va_list args)
{
    grt::valid(stream);
    bool held = grt::lock(stream);
    int n = grt::printToStream(stream, format, &args);
    grt::unlock(stream, held);
    return n;
}

int printStream(FILE *stream, const wchar_t *format, va_list args)
{
    grt::valid(stream);
    bool held = grt::lock(stream);
    int n = grt::wprintToStream(stream, format, &args);
    grt::unlock(stream, held);
    return n;
}

template <class Ch>
int scanStream(unsigned long long options, FILE *stream, const Ch *format, va_list args)
{
    grt::valid(stream);
    bool held = grt::lock(stream);
    rts6x::InputSource in(stream, sizeof(Ch) != 1);
    int n = scanWith(options, in, format, args);
    grt::unlock(stream, held);
    return n;
}

}  // namespace

extern "C" {

int __stdio_common_vfprintf(unsigned long long, FILE *stream, const char *format, void *, va_list args)
{
    return printStream(stream, format, args);
}

int __stdio_common_vfprintf_s(unsigned long long, FILE *stream, const char *format, void *, va_list args)
{
    return printStream(stream, format, args);
}

int __stdio_common_vsprintf(unsigned long long options, char *buf, size_t n, const char *format, void *, va_list args)
{
    if (!format || (!buf && n != 0)) __grt_fail_fast();
    if (!buf) return narrowLength(format, args);
    if (options & LegacyNull) return n == 0 ? -1 : grt::printToMemoryWhole(buf, n, format, &args);
    int L = grt::printToMemory(buf, n, true, format, &args);
    if (L < 0) return -1;
    if (options & Standard) return L;
    if (n == 0) return -1;
    return (size_t)L < n ? L : -2;
}

int __stdio_common_vsprintf_s(unsigned long long, char *buf, size_t n, const char *format, void *, va_list args)
{
    if (!format || !buf || n == 0) __grt_fail_fast();
    int L = grt::printToMemory(buf, n, true, format, &args);
    if (L < 0) { buf[0] = 0; return -1; }
    if ((size_t)L >= n) { buf[0] = 0; __grt_fail_fast(); }
    return L;
}

int __stdio_common_vsnprintf_s(unsigned long long, char *buf, size_t n, size_t count, const char *format, void *,
                               va_list args)
{
    if (!format) __grt_fail_fast();
    if (!buf && n == 0 && count == 0) return 0;          // the one call without a buffer the UCRT allows
    if (!buf || n == 0) __grt_fail_fast();
    size_t room = count == Truncate ? n : count < n ? count + 1 : n;
    int L = grt::printToMemory(buf, room, true, format, &args);
    if (L < 0) { buf[0] = 0; return -1; }
    if ((size_t)L < room) return L;
    if (count == Truncate || count < n) return -1;
    buf[0] = 0;
    __grt_fail_fast();
    return -1;
}

int __stdio_common_vfscanf(unsigned long long options, FILE *stream, const char *format, void *, va_list args)
{
    return scanStream(options, stream, format, args);
}

int __stdio_common_vsscanf(unsigned long long options, const char *s, size_t count, const char *format, void *,
                           va_list args)
{
    char *cut;
    const char *text = limited(s, count, &cut);
    if (!text) return EOF;
    rts6x::InputSource in(text);
    int r = scanWith(options, in, format, args);
    free(cut);
    return r;
}

int __stdio_common_vfwprintf(unsigned long long, FILE *stream, const wchar_t *format, void *, va_list args)
{
    return printStream(stream, format, args);
}

int __stdio_common_vfwprintf_s(unsigned long long, FILE *stream, const wchar_t *format, void *, va_list args)
{
    return printStream(stream, format, args);
}

int __stdio_common_vswprintf(unsigned long long options, wchar_t *buf, size_t n, const wchar_t *format, void *,
                             va_list args)
{
    if (!format || (!buf && n != 0)) __grt_fail_fast();
    wchar_t *text;
    int L = wideText(format, args, &text);
    if (L < 0) { if (buf && n) buf[0] = 0; return -1; }
    int r = buf ? wideToMemory(options, buf, n, text, L) : L;
    free(text);
    return r;
}

int __stdio_common_vswprintf_s(unsigned long long, wchar_t *buf, size_t n, const wchar_t *format, void *, va_list args)
{
    if (!format || !buf || n == 0) __grt_fail_fast();
    wchar_t *text;
    int L = wideText(format, args, &text);
    if (L < 0) { buf[0] = 0; return -1; }
    if ((size_t)L >= n) { buf[0] = 0; free(text); __grt_fail_fast(); }
    copy(buf, text, (size_t)L + 1);
    free(text);
    return L;
}

int __stdio_common_vsnwprintf_s(unsigned long long, wchar_t *buf, size_t n, size_t count, const wchar_t *format,
                                void *, va_list args)
{
    if (!format) __grt_fail_fast();
    if (!buf && n == 0 && count == 0) return 0;          // as the narrow one
    if (!buf || n == 0) __grt_fail_fast();
    wchar_t *text;
    int L = wideText(format, args, &text);
    if (L < 0) { buf[0] = 0; return -1; }
    size_t room = count == Truncate ? n : count < n ? count + 1 : n;
    size_t k = (size_t)L < room ? (size_t)L : room - 1;
    copy(buf, text, k);
    buf[k] = 0;
    free(text);
    if ((size_t)L < room) return L;
    if (count == Truncate || count < n) return -1;
    buf[0] = 0;
    __grt_fail_fast();
    return -1;
}

int __stdio_common_vfwscanf(unsigned long long options, FILE *stream, const wchar_t *format, void *, va_list args)
{
    return scanStream(options, stream, format, args);
}

int __stdio_common_vswscanf(unsigned long long options, const wchar_t *s, size_t count, const wchar_t *format, void *,
                            va_list args)
{
    wchar_t *cut;
    const wchar_t *text = limited(s, count, &cut);
    if (!text) return EOF;
    rts6x::InputSource in(text);
    int r = scanWith(options, in, format, args);
    free(cut);
    return r;
}

}  // extern "C"
