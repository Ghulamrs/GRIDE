; sploop-plain.s - what cl6x writes around its loops, held to cl6x 8.2.2's words in 32 bits (sploop.ps1): SUB of a
; constant on a named .L or .S (asm6x's ADD of its negative), ZERO .D (MVK .D 0), CALLRET (a B), BDEC and BPOS out of
; the section (R_C6000_PCR_S10).
	.text
	.ref g
f:
	SUB .L2 B7,2,B7
	SUB .L1 A7,2,A7
	SUB .L2 B5,1,B5
	SUB .L2X A6,1,B5
	SUB .L1X B6,15,A5
	SUB .L1 A6,16,A5
	SUB .L1 A6,0,A5
	SUB .S1 A6,2,A5
	SUB .S2X A6,2,B5
	SUB .D1 A6,2,A5
	SUB A6,2,A5
	SUB B6,3,B5
	SUB A6,1,B5
	ZERO .D1 A8
	ZERO .D2 B9
	ZERO .S1 A8
	ZERO .L2 B8
	CALLRET .S1 g
	CALLRET .S2 g
	CALLRET g
	BDEC .S1 g,A1
	BPOS .S2 g,B4
	BDEC f,B0
	NOP 5
