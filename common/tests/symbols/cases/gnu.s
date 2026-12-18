# gnu.s - GNU comments: `//` and a lone ` # ` anywhere, `/* */` over lines; a column-0 mnemonic is a label only by its form
        .globl _visible
        .text
_visible:                   // a trailing comment naming _not_a_use
        movl    $1, %eax    # a trailing comment naming _not_hash
        addl    #1, _kept_use
   # an indented comment naming _not_lead
/* a block comment
_hidden_in_block:
   naming _not_block */
        ret     /* inline _not_inline */ #note_kept
add
sub:    nop
mov     MVK     1, A4
jmp     .word   4
push    rbp
NOP     5
ret
B       .S2     B3
        .data
store:  .long   0
