; Spec: none - RTS6x's own name and version, so that an image says which run-time it carries, and printf6x's,
; which is made of RTS6x's own objects (printf6x.members) and so is numbered with it: the two numbers move together.
; Each string has the shape the toolchain's programs answer --version in - `name x.y - what it is` - and an IDE's
; About reads it out of the library (2026-11-12); this file is a member of both libraries.
;
; 1.14 (2026-12-28, Setup 1.10.49; the code is GRIDE1's, which left the number at 1.13): sin, cos, tan, atan, atan2,
; exp, log and pow are hand-scheduled assembly (math\*.s, written by tools\mathfast.py from the -reference.cpp beside
; each; none of TI's code), with the special cases in C++ beside them: tan 4,973 cycles a call to 2,265, atan 3,872 to
; 438, asin 6,542 to 915, exp 697 to 441, log 816 to 391, pow 1,318 to 854, every result within 1 ulp as before. And
; type_info's == does not match two types of an unnamed namespace by name (cxx\TypeInfo.cpp).
; 1.15 (2026-12-28, Setup 1.10.50): atan2 of a y so small beside x that the angle is the quotient - a subnormal y, or a
; quotient below the least normal number - answers that quotient, worked out by the bits (math\ArcTangentEdge.cpp):
; atan2(1e-310, 1) is 1e-310, as atan(1e-310) is. It was 0, since this library's division reads a subnormal as a zero
; and writes one as a zero, as the C674x's own arithmetic does (1.8). On 3,236 pairs - the special values, the edges,
; subnormals and random ones - every result is now within 1 ulp of Microsoft's library's (289 were not), and no other
; result changed.
	.global	__rts6x_version
	.global	__printf6x_version
	.sect	".const"
__rts6x_version:
	.string	"RTS6x 1.15 - TMS320C6747 run-time support library"
	.byte	0
__printf6x_version:
	.string	"printf6x 1.15 - RTS6x's formatted output library"
	.byte	0
