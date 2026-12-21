; vectors.asm - a COFF-era vector table under EABI: `_name` is C's `name` (cases\calc.c's add)
        .asg    vector_table, _vector_table
        .global _vector_table
        .global _isr_entry
        .ref    _add
        .sect   ".vecs"
_vector_table:
        .word   _isr_entry
        .text
_isr_entry:
        CALLP   _add, B3     ; calc.c's add
        B       B3
local_loop: NOP
*       a TI comment line naming _ignored
