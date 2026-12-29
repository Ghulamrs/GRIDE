/* c90 1.34, the C6747 at -O1 and -O2: a branch's empty delay slots take the packets at its target, or - a forward
   branch - the ones that follow it; a load the next packet moves on is loaded where it goes; a comparison's constant
   has a register of its own. Each shape here is one of those, with what is live after the loop printed: the counter,
   the last element read, a value the slots' copies must not have changed on the way out. As cl prints them. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int ia[64], ib[64]; short sa[64], sb[64]; unsigned char ub[64]; signed char cb[64]; float fa[64], fb[64]; double da[16];
char text[80];
struct Node { int key; struct Node *next; } nodes[12];

static void fill(void) {
    unsigned r = 7; int i;
    for (i = 0; i < 64; i++) {
        r = r * 1103515245u + 12345u;
        ia[i] = (int)(r >> 10) % 1000 - 300; ib[i] = (int)(r >> 13) % 777; sa[i] = (short)(r >> 16); sb[i] = (short)(r >> 7);
        ub[i] = (unsigned char)(r >> 9); cb[i] = (signed char)(r >> 21); fa[i] = (float)((r >> 8) & 255) / 8.0f; fb[i] = (float)i - 20.5f;
    }
    for (i = 0; i < 16; i++) da[i] = i * 1.25 - 3.0;
    for (i = 0; i < 12; i++) { nodes[i].key = (i * 37) % 23; nodes[i].next = i < 11 ? &nodes[i + 1] : 0; }
    strcpy(text, "the quick brown fox jumps over the lazy dog, twice over; and again.");
}

/* the head of a loop is a load and a test: the foot's branch takes the load */
static int scan_up(const int *a, int p, int i) { while (a[i] < p) i++; return i; }
static int scan_down(const int *a, int p, int j) { while (a[j] > p) j--; return j; }
/* counted, the limit a constant no instruction carries; the counter read after the loop */
static int count_to(int n) { int i, s = 0; for (i = 0; i < 1000; i++) { s += i ^ n; if (s > 100000) break; } return s + i; }
static unsigned count_unsigned(unsigned n) { unsigned i, s = 0; for (i = 3; i < 500u; i += 7) s += i * n; return s ^ i; }
static int count_ne(void) { int i, s = 0; for (i = 40; i != 1; i = (i & 1) ? 3 * i + 1 : i / 2) s++; return s * 100 + i; }
static int count_eq(int k) { int i = 0; do { i += 17; } while ((i == 4096) == 0 && i < k); return i; }
/* two loads and an operation, at every width */
static int diff_int(void) { int i, s = 0; for (i = 0; i < 64; i++) s += abs(ia[i] - ib[i]); return s; }
static int dot_short(void) { int i, s = 0; for (i = 0; i < 64; i++) s += sa[i] * sb[i] >> 4; return s; }
static int mix_bytes(void) { int i, s = 0; for (i = 0; i < 64; i++) s += ub[i] * cb[i] - (ub[i] & cb[63 - i]); return s; }
static int sum_float(void) { int i; float s = 0; for (i = 0; i < 64; i++) s += fa[i] * 0.5f + fb[i]; return (int)(s * 16.0f); }
static int sum_double(void) { int i, j; double s = 0; for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) s += da[i * 4 + j] * da[j * 4 + i]; return (int)(s * 8.0); }
static int same_array(void) { int i, s = 0; for (i = 1; i < 63; i++) s += ia[i - 1] * 3 - ia[i + 1] + ia[i]; return s; }
/* a store in the loop, read back by the next turn's load */
static int carry(void) { int i; for (i = 1; i < 64; i++) ib[i] = ib[i - 1] + (ib[i] & 15); return ib[63] + ib[31]; }
/* an inner loop that may run no turn, an outer one whose foot tests a load */
static int sieve(void) { static char s[400]; int i, j, n = 0; memset(s, 1, sizeof s);
    for (i = 2; i < 400; i++) if (s[i]) { n++; for (j = i + i; j < 400; j += i) s[j] = 0; } return n * 1000 + i + j; }
/* an if with no else, an if with one, a continue and a break: branches forward */
static int forward(void) { int i, s = 0, t = 0;
    for (i = 0; i < 64; i++) {
        if (ia[i] < 0) continue;
        if (ia[i] > 600) { t += i; if (t > 500) break; }
        if (ib[i] & 1) s += ia[i]; else s -= ib[i];
        if (s > 5000) s -= 4096;
    }
    return s * 7 + t + i; }
/* a return under a test, before the frame; and one in a loop */
static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static int find(int key) { int i; for (i = 0; i < 64; i++) if (ib[i] == key) return i; return -1; }
/* calls in a loop: its foot follows a return */
static int least(int a, int b) { return a < b ? a : b; }
static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static int calls(void) { int i, s = 0; for (i = 1; i < 64; i++) s += clamp(ia[i], -100, 300) + least(ia[i], ib[i - 1]); return s; }
/* a list, a string, a switch in a loop */
static int walk(void) { const struct Node *p; int s = 0, n = 0; for (p = nodes; p; p = p->next) { s = s * 3 + p->key; n++; } return s + n; }
static int vowels(void) { const char *p; int n = 0; for (p = text; *p; p++) switch (*p) { case 'a': case 'e': case 'i': case 'o': case 'u': n++; break; case ' ': n += 100; } return n + (int)(p - text) * 10000; }
static void sort(int *a, int lo, int hi) { int i = lo, j = hi, p = a[(lo + hi) / 2], t;
    while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) { t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } }
    if (lo < j) sort(a, lo, j); if (i < hi) sort(a, i, hi); }
/* a loop of no turns, of one, and one whose limit is the largest int */
static int turns(int from, int to) { int i, s = 0; for (i = from; i < to; i++) s += ia[i & 63]; return s + i; }
static int near_top(void) { int i, n = 0; for (i = 2147483600; i < 2147483647; i++) n += i & 3; return n; }
/* the test's own register written in the loop's first packets */
static int flags(void) { int i, s = 0, f = 0; for (i = 0; i < 64; i++) { f = ia[i] > ib[i]; if (f) s += i; f = f && (ia[i] & 1); s += f; } return s * 2 + f; }

int main(void) {
    static int w[64]; int i, s;
    fill();
    printf("scan %d %d %d\n", scan_up(ib, 700, 0), scan_down(ib, 60, 63), scan_up(ia, -1000, 5));
    printf("count %d %u %d %d %d\n", count_to(3), count_unsigned(5u), count_ne(), count_eq(5000), count_eq(100));
    printf("loads %d %d %d %d %d %d\n", diff_int(), dot_short(), mix_bytes(), sum_float(), sum_double(), same_array());
    s = forward(); i = carry();         /* in this order: carry stores what forward reads */
    printf("carry %d sieve %d forward %d\n", i, sieve(), s);
    printf("fib %d find %d %d calls %d\n", fib(12), find(ib[40]), find(-5), calls());
    printf("walk %d vowels %d\n", walk(), vowels());
    memcpy(w, ia, sizeof w); sort(w, 0, 63);
    for (i = 1, s = 0; i < 64; i++) { if (w[i - 1] > w[i]) s = -1000000; s += w[i] * (i & 7); }
    printf("sort %d %d %d %d\n", w[0], w[31], w[63], s);
    printf("turns %d %d %d %d near %d flags %d\n", turns(5, 5), turns(9, 3), turns(7, 8), turns(0, 200), near_top(), flags());
    return 0;
}
