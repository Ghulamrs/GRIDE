// Spec: TI SPRUI04 (TMS320C6000 Optimizing Compiler), the intrinsics _disable_interrupts, _enable_interrupts and
// _restore_interrupts - here as functions of the library, for a program that calls them without <c6x.h> (whose own
// copies are static inline and win where it is included). Each returns CSR as it was; GIE is CSR's bit 0, and
// _restore_interrupts puts back only the GIE its value holds. TI's cl6x makes them DINT and RINT; here CSR is read
// and then written, so an interrupt can be taken between the two.

extern __cregister volatile unsigned int CSR;

extern "C" unsigned int _disable_interrupts(void)
{
    unsigned int old = CSR;
    CSR = old & ~1u;
    return old;
}

extern "C" unsigned int _enable_interrupts(void)
{
    unsigned int old = CSR;
    CSR = old | 1u;
    return old;
}

extern "C" void _restore_interrupts(unsigned int old)
{
    CSR = (CSR & ~1u) | (old & 1u);
}
