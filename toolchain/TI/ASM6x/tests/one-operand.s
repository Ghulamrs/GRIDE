; The one-operand instructions share one form with each other and with MVK .L, a field saying which. asm6x left the
; field at 0 for eight of them, and wrote each as a 16-bit MVK under --compress (asm6x 1.10). Packed closely, so
; that --compress has 16-bit neighbours for them.
	.text
	.global	f
f:
	MVK	.L1	4, A4
	ABS	.L1	A4, A4
	MV	.D1	A4, A5
	ABS	.L2	B4, B5
	MVK	.L1	-3, A6
	SWAP4	.L1	A5, A6
	UNPKHU4	.L1	A4, A6
	UNPKLU4	.L1	A4, A7
	UNPKHU4	.S1	A4, A6
	MV	.D1	A4, A5
	MV	.D1	A5, A6
	MV	.D1	A6, A7
	MV	.D1	A7, A4
	UNPKLU4	.S2	B4, B7
	MV	.D1	A4, A6
	MV	.D1	A4, A5
	MV	.D1	A5, A6
	MV	.D1	A6, A7
	MV	.D1	A7, A4
	DEAL	.M1	A4, A5
	SHFL	.M1	A5, A6
	MVD	.M1	A6, A7
	XPND2	.M2	B4, B5
	XPND4	.M1	A4, A5
	ABS	.L1X	B4, A5
	ABS	.L1	A5:A4, A7:A6
	MV	.D1	A4, A5
	MV	.D1	A5, A6
	MV	.D1	A6, A7
	MV	.D1	A7, A4
	NOP	5
