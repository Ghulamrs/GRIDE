; ROTL with its unit named and unnamed, its source on its own side and crossed, by a constant and by a register.
	.text
	.global	f
f:
	ROTL	.M1	A4, 7, A5
	ROTL	.M2	B4, 31, B5
	ROTL	.M1X	B4, 1, A6
	ROTL	.M2X	A4, 13, B6
	ROTL	A4, 9, A7
	ROTL	B4, 9, B7
	ROTL	B4, 9, A8
	ROTL	A4, 9, B8
	ROTL	.M1	A4, A6, A9
	ROTL	.M1X	B4, A6, A9
	ROTL	A4, A6, A9
	ROTL	B4, B6, B9
	ROTL	A4, B6, B9
	ADD	A4, A5, A6
||	ROTL	A4, 3, A7
||	ROTL	B4, 3, B7
	RET	.S2	B3
	NOP	5
