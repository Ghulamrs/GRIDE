/* A file's own scalars: one no pointer can reach may stay in a register across a store through a pointer; one whose
   address is taken - by a function, by an object's initialiser, in a cast, by a call - may not. */
#include <stdio.h>
static int quiet = 5, taken = 7, listed = 9, cast = 11, handed = 13;
static const char *cur;
static int *const table[2] = { &listed, 0 };
static int cells[4];
static void set(int *p, int v) { *p = v; }
static int reads(char *out) { int n = 0; while (*cur >= '0' && *cur <= '9') { out[n++] = *cur++; quiet += 1; } out[n] = 0; return n; }
static int through(int *p, int v) { int a = taken + listed + cast + handed + quiet; *p = v; return a * 1000 + taken + listed + cast + handed + quiet; }
static int bump(void) { quiet++; return quiet; }
static int across(void) { int a = quiet; int b = bump(); return a * 100 + b * 10 + (quiet - a); }
int main(void) {
    char b[16]; int k; char *raw = (char *)&cast;
    cur = "12345x"; k = reads(b); printf("%d %s %d %c\n", k, b, quiet, *cur);
    printf("%d\n", through(&taken, 70)); printf("%d\n", through(table[0], 90)); printf("%d\n", through(&cells[1], 3));
    set(&handed, 130); printf("%d\n", through(&handed, 131));
    raw[0] = 1; printf("%d\n", through(&cells[2], 4)); printf("%d\n", through((int *)raw, 110));
    k = across(); printf("%d %d %d\n", k, quiet, cells[1] + cells[2]);
    return 0;
}
