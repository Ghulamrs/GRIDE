# A 3 MB program with a timer interrupt, and a fixed memory map

`int3mb` is about 3.1 MB when linked: 8000 generated functions (about 1 MB of code), 12 const tables (1.5 MB)
and 256 KB of initialised data. While `main()` works through all of it, Timer0 interrupts every 200000 CPU clocks;
the routine `timer_isr` (`isr.c`, declared `interrupt`) counts 40 ticks, sums a table as it goes, and stops the
timer. `main()` then prints:

    int3mb: 8000 functions, 12 tables of 32768 words, 65536 words of data; Timer0 every 200000 clocks, 40 times
    acc 60843f97  tables 66ef962f  data 9860939e
    40 interrupts, routine's sum b7e6f9d4, timer stopped
    interrupts while main worked: ...; CPU clocks per timer period: ...

The first three lines are the same on every machine (`host.expected`); the last depends on how fast the machine ran.

## The memory map: `int3mb.cmd`

A program this size does not fit the 128 KB of shared RAM that CCS's own `C6747.cmd` puts everything in, so the
project links with its own command file, which places each section by what it is for:

| memory | where | what goes there |
|---|---|---|
| L2 RAM, 256 KB | 0x11800000 | the vector table, the interrupt routine (`.text:isr`), the stack, the near data, the CIO buffer, the tick log |
| shared RAM, 128 KB | 0x80000000 | the heap, the switch tables, the program's arguments, `hot[]` (the table the routine reads) |
| SDRAM, 256 MB | 0xC0000000 | all other code, the const tables, the far data, `.cinit` |

Every configuration names it in Linker Command File. To link the same program for a board with a different map,
add that board's `.cmd` and choose it in a configuration of its own: the configuration decides which map is used.

## The data viewer: configuration `Release-View`

`Release-View` is `Release` with `DEBUG_VIEW` defined (GRIDE treats a configuration whose name holds "Release" as a release build). `view.h` gives `SHOW_INT`, `SHOW_HEX` and `SHOW_FLOAT`, which print a
variable's name, address, memory (L2, SHRAM or DDR, by `int3mb.cmd`) and value, and `SHOW_WORDS`, which dumps a
buffer eight words a line. The routine itself prints nothing: it stores each tick's number, its running sum and
the table value in `tick_log[]`, in L2, and after the timer stops `main()` prints the view and writes
`int3mb_ticks.csv` (`tick,sample,hot`, 40 rows) to the host through the runtime's file I/O. Without `DEBUG_VIEW`,
`view.c` compiles to nothing and the program prints only the four lines above.

## The files

| file | what it is |
|---|---|
| `main.c`, `isr.c`, `int3mb.h` | the program: Timer0 set up, the work, the interrupt routine |
| `view.c`, `view.h` | the data viewer |
| `vectors.asm` | the interrupt vector table, aligned to 1024 for ISTP |
| `int3mb.cmd` | the fixed memory map |
| `fns_*.c`, `tab_*.c`, `fdata.c`, `fnptr.c`, `gen.h` | the generated half, written by `python3 gen.py 8000 12 32768 65536` |
| `build-ti.cmd` | the same program built by TI's cl6x and linked with `int3mb.cmd`, for comparison |
| `host.expected` | the first three lines every build prints |

Measured on 2026-12-21, every build printing the three expected lines: cl6x 7.4.4 -O2 on TI's CCS 5.5
cycle-accurate simulator 48.3M cycles, cl6x 8.2.2 48.3M, GRIDE's c90 + asm6x + lnk6x + RTS6x 156.4M; the same
image on sim6747, and its assembly on vm6747, give the same output and the same 40-row CSV.

Two things differ from TI's build. GRIDE's compilers do not take `#pragma DATA_SECTION`, so `hot[]` and the tick
log are where the compiler puts them (`.bss`, in L2) rather than in the sections the pragma names. And vm6747 does
not read a command file: it lays the sections out itself, so on it only the output, not the addresses, matches.
