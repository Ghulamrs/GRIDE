// grt's own name and number, so that the library says which run-time it is, as RTS6x's __rts6x_version does.
// The string has the shape the toolchain's programs answer --version in - `name x.y - what it is` - and an IDE's
// About reads it out of grtc.lib and grtcd.lib. Nothing names the symbol, so no program carries it.
//
// 1.0 is the first number grt has had (2026-11-12): written for GRIDE from 2026-10-23 and never numbered. Its C
// library is RTS6x's sources, but its start-up, its Windows layer and its C++ support are its own, so it is
// numbered on its own and not with RTS6x.
//
// 1.1 (2026-11-25): an uncaught exception's type and what() on stderr, the buffered output written first.
//
// 1.3 (2026-12-16): what objects cl compiled call that grt did not have - the sized operator delete and delete[], and
// the UCRT's __stdio_common_* behind <stdio.h>'s inline wrappers (compat\stdio_common.cpp; the full-scale audit of
// 2026-12-16, C20).
//
// 1.4 (2026-12-28, Setup 1.10.49; the code is GRIDE1's, which left the number at 1.3): tan, atan, atan2, asin and acos,
// which grt takes from RTS6x's sources, are RTS6x 1.14's new kernels - for cpp11's programs tan 463 ns a call to 76,
// asin 690 to 20, acos 730 to 18, atan 384 to 29, atan2 92 to 31, within 1 ulp as before; c90's programs, which link
// Microsoft's library, are unchanged.
//
// 1.5 (2026-12-30, Asghar's copy): std::uncaught_exception is an object of its own (cxx/uncaught.cpp), so a program
// whose own <exception> defines it - cppparse 6.1.69's, inline - links with the rest of grtcxx; and kernel32.lib names
// RtlCaptureContext, RtlVirtualUnwind and RtlRestoreContext. tests/exceptions/uncaught.
//
// C++ and not C: c90 refuses a file that defines no function, and this one defines none.
extern "C" const char __grt_version[] = "grt 1.5 - GRIDE's Windows x64 run-time";
