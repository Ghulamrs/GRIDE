; masm.asm - MASM's procs are public with no PUBLIC; `tv64 = 32` and COMM define no label of their own
        COMM    shared:DWORD
tv64 = 32
_TEXT   SEGMENT
twice   PROC
        mov     eax, ecx
        add     eax, eax
        ret
twice   ENDP
_TEXT   ENDS
        END
