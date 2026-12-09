# A timer-driven interrupt on the TMS320C6747

Timer0 counts the CPU's clock. Each time it reaches its period it raises interrupt 4; the CPU leaves `main()`
where it is, runs the timer's interrupt service routine and comes back. The routine counts; `main()` prints each
tick it sees, and after ten the routine stops the timer.

    Timer0 interrupts every 100000 clocks, 10 times
    tick 1
    ...
    tick 10
    10 ticks counted, and the timer has stopped

Two projects hold the same program, with the routine written in the two ways there are:

| project           | the routine                                                                                   |
|-------------------|-----------------------------------------------------------------------------------------------|
| `c6747-timer`     | C, declared `interrupt` - TI's word. The compiler writes its entry: every register a C function may change is saved, the body runs, and the return is through `IRP` |
| `c6747-timer-asm` | its entry in assembly (`vectors.asm`, `timer_isr`), which saves the registers, calls the C function `on_tick()` and returns through `IRP` |

In both, `vectors.asm` holds what is assembly in a CCS project too: the interrupt vector table, sixteen slots of
eight words written with a macro. The control registers that let the interrupt in - the table's address into
`ISTP`, interrupt 4 into `IER`, `GIE` into `CSR` - are written in C in `c6747-timer`, by name: `<c6x.h>` declares
them with TI's `__cregister`. In `c6747-timer-asm` they are written in assembly, by `interrupts_init()`.
`examples\projects\ccs\Timer` is `c6747-timer` as a CCS 7.4 project, and CCS 7.4's own compiler and linker make of
these files a program that prints the same twelve lines.

## Trying it

Open the `.pro` in Black (File > Open > Project / Workspace) or Grey (File > Open Project), build, and start it
under the debugger: the lines appear in the Output pane. A breakpoint on a line of `timer_isr` stops inside the
routine, with the interrupted `main()` waiting behind it.

- **Build > Preprocess File** shows `main.c` as the compiler read it, after its `#include` and its macros, as
  `main.pp` - each `TCR = 0x80;` as the store through a pointer it is.
- The timer's period is counted in CPU cycles here: the emulator and the simulator clock the timer with the CPU.
  On a board it is the PLL's auxiliary clock.
- A routine written in assembly takes its frame before it stores (`STW reg, *--B15[2]`): GRIDE's compilers keep
  a live word at `*B15`, where TI's convention has a free one.
