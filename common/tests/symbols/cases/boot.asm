; boot.asm - a C name that really begins with `_` (boot.c's _reset_entry), and unindented mnemonics: no labels
        .global _reset_entry
        .text
NOP
ret
tilabel MVK     1, A4
        B       _reset_entry
