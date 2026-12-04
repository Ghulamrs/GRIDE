/* A timer-driven interrupt on the TMS320C6747.

   Timer0 counts the CPU's clock; each time it reaches its period it raises interrupt 4, the CPU leaves
   main() where it is, runs timer_isr() and comes back. main() only watches the count the routine keeps.

   The routine's entry is assembly here (vectors.asm, timer_isr): it saves every register a C function
   may change, calls on_tick() below - an ordinary C function - puts the registers back and returns
   through IRP. The same program with the entry left to the compiler, by TI's word `interrupt`, is the
   example c6747-timer. */
#include <stdio.h>

#define REG(address)  (*(volatile unsigned *)(address))

/* Timer64P0, the first of the C6747's two timers */
#define TIMER0        0x01C20000u
#define TIM12         REG(TIMER0 + 0x10)    /* the count */
#define PRD12         REG(TIMER0 + 0x18)    /* the period */
#define TCR           REG(TIMER0 + 0x20)    /* 0 stopped, 0x80 counting, period after period */
#define TGCR          REG(TIMER0 + 0x24)    /* 0x05: two 32-bit timers, this one out of reset */
#define INTCTLSTAT    REG(TIMER0 + 0x44)    /* bit 0 enables the period's interrupt, bit 1 says it came */

#define PERIOD  100000                      /* clocks between two interrupts */
#define TICKS   10                          /* interrupts to count before the timer is stopped */

volatile int ticks;                         /* written by the routine, read by main: volatile */

extern void interrupts_init(void);          /* vectors.asm: ISTP, IER and CSR */

/* called by timer_isr, in vectors.asm, at every interrupt of the timer */
void on_tick(void)
{
    INTCTLSTAT = 3;                         /* the interrupt stays enabled; its status bit is cleared */
    if (++ticks == TICKS) TCR = 0;          /* the last one stops the timer */
}

int main(void)
{
    int seen = 0;

    printf("Timer0 interrupts every %d clocks, %d times\n", PERIOD, TICKS);
    TCR = 0;
    TGCR = 0;
    TIM12 = 0;
    TGCR = 0x05;
    PRD12 = PERIOD - 1;
    INTCTLSTAT = 1;
    interrupts_init();
    TCR = 0x80;

    while (seen < TICKS)
        if (ticks != seen) {
            seen++;
            printf("tick %d\n", seen);
        }

    seen = (int)TIM12;                      /* a stopped timer holds its count */
    printf("%d ticks counted, and the timer %s\n", ticks, (int)TIM12 == seen ? "has stopped" : "is still counting");
    return 0;
}
