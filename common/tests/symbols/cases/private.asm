; private.asm - under OPTION PROC:PRIVATE a proc is its file's own unless PUBLIC names it
        OPTION  PROC:PRIVATE
        PUBLIC  exported_proc
_TEXT   SEGMENT
helper  PROC
        ret
helper  ENDP
exported_proc PROC
        call    helper
        ret
exported_proc ENDP
_TEXT   ENDS
        END
