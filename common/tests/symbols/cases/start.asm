; start.asm - a C name that is `_c_int00` itself, an `_main` that is no EABI main, and lines that define nothing
        .global _c_int00
        .global _main
        .sect   ".text:boot"
_c_int00:
        MVKL    _main, B3
||      MVKH    _main, B3
  [A1]  B       _main
FLAG    .set    0x400
SIZE    .equ    16
        .section .text.startup,"ax"
_main:
        add     A1, A2, A1
# a GNU comment naming _ignored_gnu
// a line comment naming _ignored_slash
        .data
counter: .word  0
