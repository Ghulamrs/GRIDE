/* int3mb.h - Timer64P0's registers (SPRUFM5) and the counts both files share. */
#define REG(address)  (*(volatile unsigned *)(address))
#define TIMER0        0x01C20000u
#define TIM12         REG(TIMER0 + 0x10)
#define PRD12         REG(TIMER0 + 0x18)
#define TCR           REG(TIMER0 + 0x20)
#define TGCR          REG(TIMER0 + 0x24)
#define INTCTLSTAT    REG(TIMER0 + 0x44)

#define PERIOD  200000                      /* CPU clocks between two interrupts */
#define TICKS   40                          /* interrupts before the routine stops the timer */

extern volatile int ticks;
extern volatile unsigned isr_sum;
extern volatile unsigned t_first, t_last;
extern unsigned hot[256];
#ifndef HOST
interrupt void timer_isr(void);
#endif
