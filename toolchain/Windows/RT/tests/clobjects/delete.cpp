// The sized operator delete and delete[] called from an object of cl's (grt 1.3, C20): ??3@YAXPEAX_K@Z and
// ??_V@YAXPEAX_K@Z. cl calls the first where it destroys an object (lib.cpp); the second it calls from a vector
// deleting destructor, which needs more of Microsoft's runtime than grt has, so here both are called by name.
// Built with cl /c /O2 /EHsc /GS- /Zl /d2FH4-.
#include <stdio.h>
#include <stddef.h>

int main()
{
    int *p = static_cast<int *>(::operator new[](6 * sizeof(int)));
    for (int i = 0; i < 6; i++) p[i] = i * i;
    printf("array %d %d\n", p[2], p[5]);
    ::operator delete[](p, 6 * sizeof(int));
    double *q = static_cast<double *>(::operator new(sizeof(double)));
    *q = 2.5;
    printf("one %g\n", *q);
    ::operator delete(q, sizeof(double));
    ::operator delete(static_cast<void *>(0), (size_t)8);
    ::operator delete[](static_cast<void *>(0), (size_t)8);
    printf("sized deletes done\n");
    return 0;
}
