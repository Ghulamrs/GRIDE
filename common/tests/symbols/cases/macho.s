# macho.s - Mach-O's section after its segment: __TEXT,__text is code, __TEXT,__cstring data
        .section __TEXT,__text
        .globl _do_work
_do_work:
        ret
        .section __TEXT,__cstring
_greeting:
        .asciz "hi"
