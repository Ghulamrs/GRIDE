; vectors.asm - the interrupt vector table of the TMS320C6747, and the start of interrupts.
; TI's assembly, as a CCS project writes it: GRIDE's asm6x and CCS 7.4's assemble this file alike.

        .ref    timer_isr               ; main.c: the routine, declared interrupt
        .def    vectors, interrupts_init

; One slot of the table: eight words, which go to a routine with every register as it was.
; B0 carries the address and is put back in the branch's delay slots.
VEC_ENTRY .macro routine
        STW     B0, *--B15
        MVKL    routine, B0
        MVKH    routine, B0
        B       B0
        LDW     *B15++, B0
        NOP     2
        NOP
        NOP
        .endm

; The table: sixteen slots, at an address that is a multiple of 1024, in 32-bit instructions.
        .sect   "vectors"
        .nocmp
        .align  1024
vectors:
        VEC_ENTRY unused                ; 0   reset
        VEC_ENTRY unused                ; 1   NMI
        VEC_ENTRY unused                ; 2   reserved
        VEC_ENTRY unused                ; 3   reserved
        VEC_ENTRY timer_isr             ; 4   Timer0's period (TINT12): event 4, where INTMUX1 leaves it
        VEC_ENTRY unused                ; 5
        VEC_ENTRY unused                ; 6
        VEC_ENTRY unused                ; 7
        VEC_ENTRY unused                ; 8
        VEC_ENTRY unused                ; 9
        VEC_ENTRY unused                ; 10
        VEC_ENTRY unused                ; 11
        VEC_ENTRY unused                ; 12
        VEC_ENTRY unused                ; 13
        VEC_ENTRY unused                ; 14
        VEC_ENTRY unused                ; 15

        .text
; An interrupt nobody asked for stops here, where a debugger shows it.
unused: B       unused
        NOP     5

; void interrupts_init(void): the table's address into ISTP, interrupt 4 and NMIE into IER, GIE into CSR.
interrupts_init:
        MVKL    vectors, B0
        MVKH    vectors, B0
        MVC     B0, ISTP
        MVK     0x12, B0                ; IE4 | NMIE
        MVC     B0, IER
        MVC     CSR, B0
        OR      1, B0, B0               ; GIE
        MVC     B0, CSR
        B       B3
        NOP     5
