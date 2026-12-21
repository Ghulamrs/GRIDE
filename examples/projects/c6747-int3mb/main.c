/* main.c - int3mb: a program of about 3 MB with a timer interrupt.
   main sets Timer0 to interrupt every PERIOD clocks and then works through the image: it calls each of the
   NFUNC generated functions once (about 1 MB of code in SDRAM), sums the NTAB const tables (about 1.5 MB in SDRAM)
   and rewrites the initialised array fdata (256 KB). Then it waits for the TICKS-th interrupt and prints what it
   computed. Every number printed but the last line is the same on any machine; the last says how many interrupts
   came while main worked, which depends on how fast the machine ran it. */
#include <stdio.h>
#include "gen.h"
#include "int3mb.h"
#include "view.h"
#ifdef HOST                                 /* a reference build on a host: no timer, the routine called by hand */
static unsigned TCR_, TGCR_, TIM12_, PRD12_, INTCTLSTAT_;
#undef TCR
#undef TGCR
#undef TIM12
#undef PRD12
#undef INTCTLSTAT
#define TCR TCR_
#define TGCR TGCR_
#define TIM12 TIM12_
#define PRD12 PRD12_
#define INTCTLSTAT INTCTLSTAT_
volatile int ticks;
volatile unsigned isr_sum;
volatile unsigned t_first, t_last;
unsigned hot[256];
static unsigned TSCL;
static void timer_isr(void)
{
    INTCTLSTAT = 3;
    isr_sum = isr_sum * 31u + hot[ticks & 255];
#ifdef DEBUG_VIEW
    if (tick_logged < TICK_LOG) {
        tick_log[tick_logged].tick = ticks + 1;
        tick_log[tick_logged].sample = isr_sum;
        tick_log[tick_logged].hot_value = hot[ticks & 255];
        tick_logged++;
    }
#endif
    if (++ticks == TICKS) TCR = 0;
}
#else
#include <c6x.h>
extern void vectors(void);                  /* vectors.asm: the vector table */
#endif

#ifdef DEBUG_VIEW
static double view_scale = 1.0 / 3.0;
#endif

int main(void)
{
    unsigned acc = 0x12345678u, tsum = 0, fsum = 0;
    int i, k, work_ticks;

    for (i = 0; i < 256; i++) hot[i] = (unsigned)i * 2654435761u;
    printf("int3mb: %d functions, %d tables of %d words, %d words of data; Timer0 every %d clocks, %d times\n",
           NFUNC, NTAB, TABWORDS, FDWORDS, PERIOD, TICKS);
    TCR = 0;
    TGCR = 0;
    TIM12 = 0;
    TGCR = 0x05;                            /* TIM12 out of reset, dual 32-bit unchained */
    PRD12 = PERIOD - 1;
    INTCTLSTAT = 1;                         /* the period raises event 4 */
#ifndef HOST
    ISTP = (unsigned)vectors;
    ICR = 0xFFF0;
    IER |= 0x12;                            /* NMIE and interrupt 4 */
    CSR |= 1;                               /* GIE */
#endif
    TSCL = 0;                               /* the CPU's time stamp counter started */
    TCR = 0x80;                             /* TIM12 continuous */

    for (i = 0; i < NFUNC; i++) acc = fns[i](acc ^ (unsigned)i);
    for (k = 0; k < NTAB; k++)
        for (i = 0; i < TABWORDS; i++) tsum = ((tsum << 5) | (tsum >> 27)) ^ tabs[k][i];
    for (i = 0; i < FDWORDS; i++) { fdata[i] += acc * (unsigned)i; fsum = ((fsum << 7) | (fsum >> 25)) ^ fdata[i]; }
    work_ticks = ticks;

#ifdef HOST
    while (ticks < TICKS) timer_isr();
#else
    while (ticks < TICKS) ;
#endif
    printf("acc %08x  tables %08x  data %08x\n", acc, tsum, fsum);
    printf("%d interrupts, routine's sum %08x, timer %s\n", ticks, isr_sum, TCR == 0 ? "stopped" : "running");
    printf("interrupts while main worked: %d; CPU clocks per timer period: %u\n", work_ticks,
           (t_last - t_first) / (TICKS - 1));
#ifdef DEBUG_VIEW
    printf("view: where the data landed (int3mb.cmd)\n");
    SHOW_HEX(fdata[0]);                     /* .fardata */
    SHOW_HEX(hot[1]);                       /* .hotdata */
    SHOW_INT(ticks);                        /* .bss */
    SHOW_HEX(isr_sum);
    SHOW_INT(tick_logged);
    SHOW_HEX(tabs[1][3]);                   /* a word of the second table, .const */
    SHOW_FLOAT(view_scale);
    SHOW_WORDS(tabs[0], 16);                /* the first table, .const */
    SHOW_WORDS(fdata, 12);
    SHOW_WORDS(tick_log, 9);                /* three entries of the routine's log */
    view_report();
#endif
    return 0;
}
