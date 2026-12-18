/* The UCRT's __stdio_common_* called directly, with each of the options its inline wrappers pass: what each answers
   and leaves in the buffer, as compat\stdio_common.cpp's notes say it (grt 1.3). */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
static void show(unsigned long long o, size_t n, const char *s, int r, const char *b) { size_t i; printf("opt %llu n %2zu %-11s -> %3d [", o, n, s, r); for (i = 0; i < 12; i++) { unsigned char c = b[i]; if (c >= 32 && c < 127) putchar(c); else printf("\\%02x", c); } printf("]\n"); }
static int call(unsigned long long o, char *b, size_t n, const char *f, ...) { va_list a; int r; va_start(a, f); r = __stdio_common_vsprintf(o, b, n, f, NULL, a); va_end(a); return r; }
static int calls(unsigned long long o, char *b, size_t n, const char *f, ...) { va_list a; int r; va_start(a, f); r = __stdio_common_vsprintf_s(o, b, n, f, NULL, a); va_end(a); return r; }
static int calln(unsigned long long o, char *b, size_t n, size_t m, const char *f, ...) { va_list a; int r; va_start(a, f); r = __stdio_common_vsnprintf_s(o, b, n, m, f, NULL, a); va_end(a); return r; }
static int callw(unsigned long long o, wchar_t *b, size_t n, const wchar_t *f, ...) { va_list a; int r; va_start(a, f); r = __stdio_common_vswprintf(o, b, n, f, NULL, a); va_end(a); return r; }
int main(void) {
  const char *t[] = { "abc", "abcdefg", "abcdefgh", "abcdefghij" }; unsigned long long o; int i; char b[12]; wchar_t w[12];
  for (o = 0; o < 4; o++) for (i = 0; i < 4; i++) { memset(b, '#', 12); show(o, 8, t[i], call(o, b, 8, "%s", t[i]), b); }
  for (o = 0; o < 4; o++) { printf("null0 opt %llu -> %d\n", o, call(o, NULL, 0, "%s", "abcde")); memset(b, '#', 12); show(o, 0, "n=0", call(o, b, 0, "%s", "abcde"), b); }
  for (o = 0; o < 4; o++) for (i = 0; i < 4; i++) { const wchar_t *wt[] = { L"abc", L"abcdefg", L"abcdefgh", L"abcdefghij" }; int r, k; { int q; for (q = 0; q < 12; q++) w[q] = L'#'; } r = callw(o, w, 8, L"%ls", wt[i]); printf("w opt %llu %d -> %d [", o, i, r); for (k = 0; k < 12; k++) putchar(w[k] ? (int)w[k] : '0'); printf("]\n"); }
  memset(b, '#', 12); show(0, 8, "_s fit", calls(0, b, 8, "%s", "abc"), b);
  memset(b, '#', 12); show(0, 8, "n_s 3", calln(0, b, 8, 3, "%s", "abcdefg"), b);
  memset(b, '#', 12); show(0, 8, "n_s 9", calln(0, b, 8, 9, "%s", "abcdefg"), b);
  memset(b, '#', 12); show(0, 8, "n_s 7", calln(0, b, 8, 7, "%s", "abcdefg"), b);
  memset(b, '#', 12); show(0, 8, "n_s tr", calln(0, b, 8, (size_t)-1, "%s", "abcdefghij"), b);
  memset(b, '#', 12); show(0, 8, "n_s tr fit", calln(0, b, 8, (size_t)-1, "%s", "abcdefg"), b);
  return 0; }
