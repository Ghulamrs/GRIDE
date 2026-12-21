/* view.c - the data viewer (view.h), compiled only with -DDEBUG_VIEW. */
#ifdef DEBUG_VIEW
#include <stdio.h>
#include "view.h"
#include "gen.h"
#include "int3mb.h"

/* In L2 RAM by int3mb.cmd (.tickdata): the routine writes it, and only main reads it, after the timer stops.
   cl6x would put an array in .far, in SDRAM; c90 and cpp11 ignore the pragma and put it in .bss, also L2. */
#pragma DATA_SECTION(tick_log, ".tickdata")
struct tick_entry tick_log[TICK_LOG];
volatile int tick_logged;

const char *view_region(const void *p)
{
    unsigned a = (unsigned)p;
    if (a - 0x11800000u < 0x40000u)    return "[L2]";
    if (a - 0x80000000u < 0x20000u)    return "[SHRAM]";
    if (a - 0xC0000000u < 0x10000000u) return "[DDR]";
    return "[other]";
}

void view_words(const char *name, const void *p, unsigned words)
{
    const unsigned *w = (const unsigned *)p;
    unsigned i;
    printf("  %s @ %08x %s, %u words:\n", name, (unsigned)p, view_region(p), words);
    for (i = 0; i < words; i++) {
        if (i % 8 == 0) printf("    %08x:", (unsigned)(w + i));
        printf(" %08x", w[i]);
        if (i % 8 == 7 || i + 1 == words) printf("\n");
    }
}

/* The CSV: the routine's own log, written to the host once the timer has stopped - no CIO in the routine. */
void view_report(void)
{
    FILE *f = fopen("int3mb_ticks.csv", "w");
    int i;
    if (!f) { printf("view: cannot open int3mb_ticks.csv on the host\n"); return; }
    fprintf(f, "tick,sample,hot\n");
    for (i = 0; i < tick_logged && i < TICK_LOG; i++)
        fprintf(f, "%d,%08x,%08x\n", tick_log[i].tick, tick_log[i].sample, tick_log[i].hot_value);
    fclose(f);
    printf("view: %d ticks written to int3mb_ticks.csv\n", tick_logged);
}
#endif
