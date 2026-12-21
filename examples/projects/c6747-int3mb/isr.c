/* isr.c - the timer's interrupt service routine, alone in its file so that the linker command file can place it
   by name: TI's cl6x puts it in .text:isr (CODE_SECTION), which int3mb.cmd sends to L2 RAM beside the stack. */
#include <c6x.h>
#include "int3mb.h"
#include "view.h"

volatile int ticks;                         /* the interrupts taken so far */
volatile unsigned isr_sum;                  /* what the routine computed: depends only on the order of ticks */
volatile unsigned t_first, t_last;          /* TSCL, the CPU's clock, at the first and the last interrupt */

#pragma DATA_SECTION(hot, ".hotdata")       /* read on every interrupt: kept in shared RAM, not SDRAM */
unsigned hot[256];

#pragma CODE_SECTION(timer_isr, ".text:isr")
interrupt void timer_isr(void)
{
    INTCTLSTAT = 3;                         /* the period's status cleared, its enable kept */
    isr_sum = isr_sum * 31u + hot[ticks & 255];
#ifdef DEBUG_VIEW
    if (tick_logged < TICK_LOG) {           /* a store, no printf: the log is read after the timer stops */
        tick_log[tick_logged].tick = ticks + 1;
        tick_log[tick_logged].sample = isr_sum;
        tick_log[tick_logged].hot_value = hot[ticks & 255];
        tick_logged++;
    }
#endif
    if (ticks == 0) t_first = TSCL;
    if (++ticks == TICKS) { TCR = 0; t_last = TSCL; }   /* the last one stops the timer */
}
