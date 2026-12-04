; vectors.asm - the interrupt vector table of the TMS320C6747, the timer's service routine, and the
; start of interrupts.
; TI's assembly, as a CCS project writes it: GRIDE's asm6x and CCS 7.4's assemble this file alike.

        .ref    on_tick                 ; main.c: the C function the routine calls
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

; ---- the timer's interrupt service routine --------------------------------------------------------
; The interrupted code's registers are live in all of them. Every one a C function may change - the
; C6000 EABI's save-on-call set: A0-A9, A16-A31, B0-B9, B16-B31 - is pushed, on_tick() is called, they
; are popped, and B IRP resumes the interrupted code and gives GIE back.
;
; A push moves the stack pointer first and stores after (*--B15): the word at B15 itself may be in use
; by the interrupted code, which GRIDE's compilers keep a value in.
PUSH    .macro reg
        STW     reg, *--B15[2]
        .endm
POP     .macro reg
        LDW     *B15++[2], reg
        .endm
PUSH4   .macro r1, r2, r3, r4
        PUSH    r1
        PUSH    r2
        PUSH    r3
        PUSH    r4
        .endm
POP4    .macro r1, r2, r3, r4
        POP     r4
        POP     r3
        POP     r2
        POP     r1
        .endm

timer_isr:
        PUSH    B3                      ; the call below changes it
        PUSH4   A0, A1, A2, A3
        PUSH4   A4, A5, A6, A7
        PUSH4   A8, A9, A16, A17
        PUSH4   A18, A19, A20, A21
        PUSH4   A22, A23, A24, A25
        PUSH4   A26, A27, A28, A29
        PUSH4   A30, A31, B0, B1
        PUSH4   B2, B4, B5, B6
        PUSH4   B7, B8, B9, B16
        PUSH4   B17, B18, B19, B20
        PUSH4   B21, B22, B23, B24
        PUSH4   B25, B26, B27, B28
        PUSH    B29
        PUSH    B30
        PUSH    B31
        CALLP   on_tick, B3
        POP     B31
        POP     B30
        POP     B29
        POP4    B25, B26, B27, B28
        POP4    B21, B22, B23, B24
        POP4    B17, B18, B19, B20
        POP4    B7, B8, B9, B16
        POP4    B2, B4, B5, B6
        POP4    A30, A31, B0, B1
        POP4    A26, A27, A28, A29
        POP4    A22, A23, A24, A25
        POP4    A18, A19, A20, A21
        POP4    A8, A9, A16, A17
        POP4    A4, A5, A6, A7
        POP4    A0, A1, A2, A3
        POP     B3
        B       IRP                     ; the last pop lands in the delay slots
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
