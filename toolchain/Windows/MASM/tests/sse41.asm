; sse41.asm - SSSE3's PABSD and SSE4.1's PMINSD, PMAXSD, PMINUD, PMAXUD and PMULLD (66 0F 38 op, masm 1.3),
; which c90 1.35 writes for its loops where the processor has them: xmm0-15 both ways, and memory operands
; with every base and index kind, a displacement of 8 and 32 bits, and RIP-relative on local and extern data.
; Checked against ml64 by check.py.

EXTERN outside:XMMWORD

_DATA SEGMENT
inside DQ 0, 0
_DATA ENDS

_TEXT SEGMENT
sse41 PROC
    pabsd xmm0, xmm1
    pabsd xmm7, xmm8
    pabsd xmm8, xmm7
    pabsd xmm15, xmm15
    pabsd xmm3, xmm12
    PABSD xmm0, XMMWORD PTR [rax]
    PABSD xmm1, XMMWORD PTR [rsp]
    PABSD xmm2, XMMWORD PTR [rbp]
    PABSD xmm3, XMMWORD PTR [r12]
    PABSD xmm4, XMMWORD PTR [r13]
    PABSD xmm5, XMMWORD PTR [rsi+rbx*4]
    PABSD xmm6, XMMWORD PTR [r9+r10*4-4]
    PABSD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PABSD xmm8, XMMWORD PTR [r15+16]
    PABSD xmm9, XMMWORD PTR inside
    PABSD xmm10, XMMWORD PTR outside
    PABSD xmm9, XMMWORD PTR [rsi+rbx*4]
    pminsd xmm0, xmm1
    pminsd xmm7, xmm8
    pminsd xmm8, xmm7
    pminsd xmm15, xmm15
    pminsd xmm3, xmm12
    PMINSD xmm0, XMMWORD PTR [rax]
    PMINSD xmm1, XMMWORD PTR [rsp]
    PMINSD xmm2, XMMWORD PTR [rbp]
    PMINSD xmm3, XMMWORD PTR [r12]
    PMINSD xmm4, XMMWORD PTR [r13]
    PMINSD xmm5, XMMWORD PTR [rsi+rbx*4]
    PMINSD xmm6, XMMWORD PTR [r9+r10*4-4]
    PMINSD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PMINSD xmm8, XMMWORD PTR [r15+16]
    PMINSD xmm9, XMMWORD PTR inside
    PMINSD xmm10, XMMWORD PTR outside
    PMINSD xmm9, XMMWORD PTR [rsi+rbx*4]
    pmaxsd xmm0, xmm1
    pmaxsd xmm7, xmm8
    pmaxsd xmm8, xmm7
    pmaxsd xmm15, xmm15
    pmaxsd xmm3, xmm12
    PMAXSD xmm0, XMMWORD PTR [rax]
    PMAXSD xmm1, XMMWORD PTR [rsp]
    PMAXSD xmm2, XMMWORD PTR [rbp]
    PMAXSD xmm3, XMMWORD PTR [r12]
    PMAXSD xmm4, XMMWORD PTR [r13]
    PMAXSD xmm5, XMMWORD PTR [rsi+rbx*4]
    PMAXSD xmm6, XMMWORD PTR [r9+r10*4-4]
    PMAXSD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PMAXSD xmm8, XMMWORD PTR [r15+16]
    PMAXSD xmm9, XMMWORD PTR inside
    PMAXSD xmm10, XMMWORD PTR outside
    PMAXSD xmm9, XMMWORD PTR [rsi+rbx*4]
    pminud xmm0, xmm1
    pminud xmm7, xmm8
    pminud xmm8, xmm7
    pminud xmm15, xmm15
    pminud xmm3, xmm12
    PMINUD xmm0, XMMWORD PTR [rax]
    PMINUD xmm1, XMMWORD PTR [rsp]
    PMINUD xmm2, XMMWORD PTR [rbp]
    PMINUD xmm3, XMMWORD PTR [r12]
    PMINUD xmm4, XMMWORD PTR [r13]
    PMINUD xmm5, XMMWORD PTR [rsi+rbx*4]
    PMINUD xmm6, XMMWORD PTR [r9+r10*4-4]
    PMINUD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PMINUD xmm8, XMMWORD PTR [r15+16]
    PMINUD xmm9, XMMWORD PTR inside
    PMINUD xmm10, XMMWORD PTR outside
    PMINUD xmm9, XMMWORD PTR [rsi+rbx*4]
    pmaxud xmm0, xmm1
    pmaxud xmm7, xmm8
    pmaxud xmm8, xmm7
    pmaxud xmm15, xmm15
    pmaxud xmm3, xmm12
    PMAXUD xmm0, XMMWORD PTR [rax]
    PMAXUD xmm1, XMMWORD PTR [rsp]
    PMAXUD xmm2, XMMWORD PTR [rbp]
    PMAXUD xmm3, XMMWORD PTR [r12]
    PMAXUD xmm4, XMMWORD PTR [r13]
    PMAXUD xmm5, XMMWORD PTR [rsi+rbx*4]
    PMAXUD xmm6, XMMWORD PTR [r9+r10*4-4]
    PMAXUD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PMAXUD xmm8, XMMWORD PTR [r15+16]
    PMAXUD xmm9, XMMWORD PTR inside
    PMAXUD xmm10, XMMWORD PTR outside
    PMAXUD xmm9, XMMWORD PTR [rsi+rbx*4]
    pmulld xmm0, xmm1
    pmulld xmm7, xmm8
    pmulld xmm8, xmm7
    pmulld xmm15, xmm15
    pmulld xmm3, xmm12
    PMULLD xmm0, XMMWORD PTR [rax]
    PMULLD xmm1, XMMWORD PTR [rsp]
    PMULLD xmm2, XMMWORD PTR [rbp]
    PMULLD xmm3, XMMWORD PTR [r12]
    PMULLD xmm4, XMMWORD PTR [r13]
    PMULLD xmm5, XMMWORD PTR [rsi+rbx*4]
    PMULLD xmm6, XMMWORD PTR [r9+r10*4-4]
    PMULLD xmm7, XMMWORD PTR [rdi+rcx*8+1000h]
    PMULLD xmm8, XMMWORD PTR [r15+16]
    PMULLD xmm9, XMMWORD PTR inside
    PMULLD xmm10, XMMWORD PTR outside
    PMULLD xmm9, XMMWORD PTR [rsi+rbx*4]
    ret
sse41 ENDP
_TEXT ENDS
END
