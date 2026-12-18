// The other side of the wide test: cpp11's, or cl's for the transcript. It calls the wide printf and scanf families
// and the wide character functions by name, so the runtime's members that define them are asked for in a link where
// cl's widelib-cl.obj has already brought wprintf, fwprintf, swprintf and swscanf of its own.
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
extern "C" void clWide(int n);

// vfscanf, the runtime's, in a link where cl's object has brought its own vsscanf
static int scanFile(FILE *f, const char *format, ...)
{
    va_list a;
    va_start(a, format);
    int r = vfscanf(f, format, a);
    va_end(a);
    return r;
}

int main()
{
    wchar_t w[24];
    int i = 0, j = 0;
    fwprintf(stdout, L"main fwprintf %d\n", 1);
    fputws(L"main fputws\n", stdout);
    putwchar(L'm'); putwc(L'\n', stdout);
    clWide(3);
    swprintf(w, 24, L"main swprintf %d", 2);
    fputws(w, stdout); fputwc(L'\n', stdout);
    swscanf(L"68 79", L"%d %d", &i, &j);
    wprintf(L"main swscanf %d %d\n", i, j);
    clWide(5);
    FILE *f = tmpfile();
    if (f) {
        fputs("35 file\n", f); rewind(f);
        char word[16];
        int r = scanFile(f, "%d %15s", &i, word);
        printf("main vfscanf %d %d %s\n", r, i, word);
        fclose(f);
    }
    return 0;
}
