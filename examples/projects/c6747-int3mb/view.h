/* view.h - a data viewer for int3mb, on in a build with -DDEBUG_VIEW (cl6x: --define=DEBUG_VIEW) and absent
   otherwise. Each SHOW line prints a variable's name, its address and its value, so the address says which memory
   of int3mb.cmd its section landed in: 0x118xxxxx L2 RAM, 0x800xxxxx shared RAM, 0xCxxxxxxx the EMIFB SDRAM.
   Everything goes through printf - the CIO buffer on TI's simulator, host I/O on SIM6747 and VM6747. */
#ifndef VIEW_H
#define VIEW_H
#ifdef DEBUG_VIEW
#include <stdio.h>

const char *view_region(const void *p);
void view_words(const char *name, const void *p, unsigned words);

#define SHOW_INT(v)   printf("  %-14s @ %08x %-7s = %d\n", #v, (unsigned)&(v), view_region((const void *)&(v)), (int)(v))
#define SHOW_HEX(v)   printf("  %-14s @ %08x %-7s = 0x%08x\n", #v, (unsigned)&(v), view_region((const void *)&(v)), (unsigned)(v))
#define SHOW_FLOAT(v) printf("  %-14s @ %08x %-7s = %.6f\n", #v, (unsigned)&(v), view_region((const void *)&(v)), (double)(v))
#define SHOW_WORDS(a, n) view_words(#a, (a), (n))

/* The interrupt routine's log: one entry a tick, written by the routine, read by main after the timed part. */
#define TICK_LOG 64
struct tick_entry { int tick; unsigned sample; unsigned hot_value; };
extern struct tick_entry tick_log[TICK_LOG];
extern volatile int tick_logged;
void view_report(void);
#endif
#endif
