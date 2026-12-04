# A timer-driven interrupt on the TMS320C6747, its routine's entry in assembly

The program of `examples\projects\c6747-timer`, with the interrupt service routine's entry written by hand in
`vectors.asm` - it saves every register a C function may change, calls `on_tick()` in `main.c` and returns through
`IRP` - where that project leaves it to the compiler by TI's word `interrupt`. The README there tells both.
