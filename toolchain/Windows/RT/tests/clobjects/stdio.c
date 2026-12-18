/* The UCRT's <stdio.h> inline wrappers, compiled by cl: each calls one of the __stdio_common_* functions. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <wchar.h>

static void show(const char *what, int r, const char *buf, size_t n)
{
    size_t i;
    printf("%-14s %3d [", what, r);
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)buf[i];
        if (c >= 32 && c < 127) putchar(c); else printf("\\x%02x", c);
    }
    printf("]\n");
}

static void wshow(const char *what, int r, const wchar_t *buf, size_t n)
{
    size_t i;
    printf("%-14s %3d [", what, r);
    for (i = 0; i < n; i++) {
        unsigned c = buf[i];
        if (c >= 32 && c < 127) putchar((int)c); else printf("\\x%02x", c);
    }
    printf("]\n");
}

static int my_vsnprintf(char *b, size_t n, const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = vsnprintf(b, n, f, a); va_end(a);
    return r;
}

static int my_vsprintf(char *b, const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = vsprintf(b, f, a); va_end(a);
    return r;
}

static int my_vscprintf(const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = _vscprintf(f, a); va_end(a);
    return r;
}

static int my_vsscanf(const char *s, const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = vsscanf(s, f, a); va_end(a);
    return r;
}

static int my_vsnprintf_s(char *b, size_t n, size_t c, const char *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = _vsnprintf_s(b, n, c, f, a); va_end(a);
    return r;
}

static int my_vsnwprintf_s(wchar_t *b, size_t n, size_t c, const wchar_t *f, ...)
{
    va_list a; int r;
    va_start(a, f); r = _vsnwprintf_s(b, n, c, f, a); va_end(a);
    return r;
}

/* The _s scanf where a field does not fit its size: the UCRT fails the conversion - the buffer's first character 0,
   the scan ended, the field not counted. */
static void secure(void)
{
    char a[12], c[12]; wchar_t w[12]; int r, i, j, n; FILE *f;
#define FRESH memset(a, '#', 12), memset(c, '#', 12), wmemset(w, L'#', 12), i = j = n = -9
    FRESH; r = sscanf_s("hello 5", "%s %d", a, 12u, &i); show("s fits", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("hello 5", "%s %d", a, 6u, &i); show("s exact", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("hello 5", "%s %d", a, 5u, &i); show("s over", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("hello 5", "%s %d", a, 1u, &i); show("s size 1", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("hello", "%s", a, 0u); show("s size 0", r, a, 12);
    FRESH; r = sscanf_s("hel", "%s", a, 3u); show("s over at end", r, a, 12);
    FRESH; r = sscanf_s("hello 5", "%3s %d", a, 12u, &i); show("3s", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("hello 5", "%9s %d", a, 4u, &i); show("9s size 4", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("7 hello 5", "%d %s %d", &j, a, 3u, &i); show("d s over d", r, a, 12); printf("  j %d i %d\n", j, i);
    FRESH; r = sscanf_s("xyz", "%c", a, 1u); show("c 1", r, a, 12);
    FRESH; r = sscanf_s("xyz", "%3c", a, 3u); show("3c 3", r, a, 12);
    FRESH; r = sscanf_s("xyz", "%3c", a, 2u); show("3c 2", r, a, 12);
    FRESH; r = sscanf_s("xyzw 4", "%3c %d", a, 2u, &i); show("3c 2 more", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("abc123", "%[a-z]%d", a, 12u, &i); show("set fits", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("abc123", "%[a-z]%d", a, 3u, &i); show("set over", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("abc123", "%[a-z]%d", a, 1u, &i); show("set size 1", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("ab cd", "%s %s%n", a, 12u, c, 12u, &n); show("two a", r, a, 12); show("two c", r, c, 12); printf("  n %d\n", n);
    FRESH; r = sscanf_s("ab cdef gh", "%s %s %s", a, 12u, c, 3u, a, 12u); show("second over a", r, a, 12); show("second over c", r, c, 12);
    FRESH; r = sscanf_s("12 abcdef 7", "%d %s%n %d", &i, a, 12u, &n, &j); show("n after", r, a, 12); printf("  i %d n %d j %d\n", i, n, j);
    FRESH; r = sscanf_s("5", "%d %s", &i, a, 12u); show("input ends", r, a, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("", "%s", a, 12u); show("empty", r, a, 12);
    FRESH; r = sscanf_s("wide 3", "%ls %d", w, 12u, &i); wshow("ls fits", r, w, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("wide 3", "%ls %d", w, 3u, &i); wshow("ls over", r, w, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("wide 3", "%S %d", w, 3u, &i); wshow("S over", r, w, 12); printf("  i %d\n", i);
    FRESH; r = sscanf_s("wide 3", "%S %d", w, 12u, &i); wshow("S fits", r, w, 12); printf("  i %d\n", i);
    FRESH; r = swscanf_s(L"hello 5", L"%s %d", w, 12u, &i); wshow("w s fits", r, w, 12); printf("  i %d\n", i);
    FRESH; r = swscanf_s(L"hello 5", L"%s %d", w, 4u, &i); wshow("w s over", r, w, 12); printf("  i %d\n", i);
    FRESH; r = swscanf_s(L"hello 5", L"%hs %d", a, 3u, &i); show("w hs over", r, a, 12); printf("  i %d\n", i);
    FRESH; r = swscanf_s(L"hello 5", L"%hs %d", a, 12u, &i); show("w hs fits", r, a, 12); printf("  i %d\n", i);
    FRESH; r = swscanf_s(L"xyz", L"%2c", w, 1u); wshow("w 2c 1", r, w, 12);
    FRESH; r = swscanf_s(L"abc12", L"%[a-c]%d", w, 2u, &i); wshow("w set over", r, w, 12); printf("  i %d\n", i);
    f = tmpfile();
    if (f) {
        fprintf(f, "word 42 tail\n31 wide\n"); rewind(f);
        FRESH; r = fscanf_s(f, "%s %d", a, 12u, &i); show("fscanf_s fits", r, a, 12); printf("  i %d\n", i);
        FRESH; r = fscanf_s(f, "%s", a, 3u); show("fscanf_s over", r, a, 12);
        FRESH; r = fscanf(f, "%11s", a); show("fscanf after", r, a, 12);
        FRESH; r = fwscanf(f, L"%d %s", &i, w); wshow("fwscanf", r, w, 12); printf("  i %d\n", i);
        rewind(f);
        FRESH; r = fwscanf_s(f, L"%s", w, 3u); wshow("fwscanf_s over", r, w, 12);
        FRESH; r = fwscanf_s(f, L"%s", w, 12u); wshow("fwscanf_s after", r, w, 12);
        fclose(f);
    }
}

int main(void)
{
    char b[16];
    wchar_t w[16];
    int r, i1 = 0, i2 = 0;
    char word[16];
    double d = 0;
    FILE *f;

    printf("printf %d %s %5.2f %x %c|\n", -42, "abc", 3.14159, 255u, 'z');
    fprintf(stdout, "fprintf %lld %p\n", 1LL << 40, (void *)0);
    r = printf_s("printf_s %d %s\n", 3, "three"); printf("printf_s answered %d\n", r);
    r = fprintf_s(stdout, "fprintf_s %c\n", 0x34); printf("fprintf_s answered %d\n", r);

    memset(b, '#', sizeof b); r = sprintf(b, "%d-%s", 7, "seven"); show("sprintf", r, b, sizeof b);
    memset(b, '#', sizeof b); r = snprintf(b, 8, "%s", "abcdefghij"); show("snprintf over", r, b, sizeof b);
    memset(b, '#', sizeof b); r = snprintf(b, 8, "%s", "abcdefg"); show("snprintf fill", r, b, sizeof b);
    memset(b, '#', sizeof b); r = snprintf(b, 8, "%s", "abc"); show("snprintf fit", r, b, sizeof b);
    r = snprintf(NULL, 0, "%d", 123456); printf("snprintf count %d\n", r);
    memset(b, '#', sizeof b); r = _snprintf(b, 8, "%s", "abcdefghij"); show("_snprintf over", r, b, sizeof b);
    memset(b, '#', sizeof b); r = _snprintf(b, 8, "%s", "abcdefgh"); show("_snprintf full", r, b, sizeof b);
    memset(b, '#', sizeof b); r = _snprintf(b, 8, "%s", "abc"); show("_snprintf fit", r, b, sizeof b);
    memset(b, '#', sizeof b); r = my_vsnprintf(b, 6, "%d", 1234567); show("vsnprintf", r, b, sizeof b);
    memset(b, '#', sizeof b); r = my_vsprintf(b, "%05d", 42); show("vsprintf", r, b, sizeof b);
    printf("_scprintf %d _vscprintf %d\n", _scprintf("%s=%d", "x", 1000), my_vscprintf("%.3e", 1.0));
    memset(b, '#', sizeof b); r = sprintf_s(b, sizeof b, "%s|%d", "safe", 9); show("sprintf_s", r, b, sizeof b);
    memset(b, '#', sizeof b); r = _snprintf_s(b, 8, _TRUNCATE, "%s", "abcdefghij"); show("_snprintf_s tr", r, b, sizeof b);
    memset(b, '#', sizeof b); r = _snprintf_s(b, 8, 3, "%s", "abcdefghij"); show("_snprintf_s 3", r, b, sizeof b);
    memset(b, '#', sizeof b); r = _snprintf_s(b, 8, 7, "%s", "abc"); show("_snprintf_s fit", r, b, sizeof b);

    r = sscanf("12 34 word 2.5", "%d %d %15s %lf", &i1, &i2, word, &d); printf("sscanf %d %d %d %s %g\n", r, i1, i2, word, d);
    i1 = 0; r = my_vsscanf("77", "%d", &i1); printf("vsscanf %d %d\n", r, i1);
    i1 = 0; r = sscanf_s("88 abc", "%d %3s", &i1, word, (unsigned)sizeof word); printf("sscanf_s %d %d %s\n", r, i1, word);
    f = tmpfile();
    if (f) {
        fprintf(f, "5 six 7.25\n"); rewind(f);
        r = fscanf(f, "%d %15s %lf", &i1, word, &d); printf("fscanf %d %d %s %g\n", r, i1, word, d);
        rewind(f); r = fscanf_s(f, "%d", &i2); printf("fscanf_s %d %d\n", r, i2);
        fclose(f);
    }

    wprintf(L"wprintf %d %ls\n", 5, L"wide");
    fwprintf(stdout, L"fwprintf %d\n", 6);
    r = wprintf_s(L"wprintf_s %d\n", 7); printf("wprintf_s answered %d\n", r);
    r = fwprintf_s(stdout, L"fwprintf_s %ls\n", L"eight"); printf("fwprintf_s answered %d\n", r);
    /* the wide functions the UCRT does not define inline, beside those it does: one member of the library must not
       hold both (c\wstdio.cpp) */
    fputws(L"fputws beside wprintf\n", stdout); putwchar(L'!'); fputwc(L'\n', stdout);
    wmemset(w, L'#', 16); r = swprintf(w, 16, L"%d-%ls", 8, L"eight"); wshow("swprintf", r, w, 16);
    wmemset(w, L'#', 16); r = swprintf(w, 6, L"%ls", L"abcdefghij"); wshow("swprintf over", r, w, 16);
    wmemset(w, L'#', 16); r = _snwprintf(w, 6, L"%ls", L"abcdefghij"); wshow("_snwprintf over", r, w, 16);
    wmemset(w, L'#', 16); r = _snwprintf(w, 6, L"%ls", L"abc"); wshow("_snwprintf fit", r, w, 16);
    wmemset(w, L'#', 16); r = swprintf_s(w, 16, L"%d", 99); wshow("swprintf_s", r, w, 16);
    wmemset(w, L'#', 16); r = _snwprintf_s(w, 6, _TRUNCATE, L"%ls", L"abcdefghij"); wshow("_snwprintf_s tr", r, w, 16);
    printf("_scwprintf %d\n", _scwprintf(L"%d", 12345));
    r = swscanf(L"31 41", L"%d %d", &i1, &i2); printf("swscanf %d %d %d\n", r, i1, i2);
    printf("_vsnprintf_s without a buffer %d, _vsnwprintf_s %d\n", my_vsnprintf_s(NULL, 0, 0, "%s", "abc"), my_vsnwprintf_s(NULL, 0, 0, L"%ls", L"abc"));
    secure();
    return 0;
}
