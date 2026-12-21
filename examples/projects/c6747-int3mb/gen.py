#!/usr/bin/env python3
"""gen.py NFUNC NTAB TABWORDS FDWORDS - writes the generated half of int3mb:
   fns_<k>.c   NFUNC functions f<i>(unsigned) in files of 500, each reading one const table
   tab_<k>.c   NTAB const tables tab<k>[TABWORDS] (.const, the far read-only data)
   fdata.c     unsigned fdata[FDWORDS], initialised (.fardata, copied from .cinit at boot)
   gen.h       the declarations and sizes main.c needs
   fnptr.c     the table of function pointers main calls through"""
import sys
nf, nt, tw, fd = (int(a) for a in sys.argv[1:5])
seed = 0x1234567
def rnd():
    global seed
    seed = (seed * 1103515245 + 12345) & 0xffffffff
    return seed
with open("gen.h", "w") as h:
    h.write("#define NFUNC %d\n#define NTAB %d\n#define TABWORDS %d\n#define FDWORDS %d\n" % (nf, nt, tw, fd))
    h.write("extern unsigned (*const fns[NFUNC])(unsigned);\n")
    h.write("extern const unsigned *const tabs[NTAB];\nextern unsigned fdata[FDWORDS];\n")
for k in range(nt):
    with open("tab_%02d.c" % k, "w") as f:
        f.write("const unsigned tab%d[%d] = {\n" % (k, tw))
        for i in range(0, tw, 8):
            f.write(",".join("0x%08xu" % rnd() for _ in range(8)) + ",\n")
        f.write("};\n")
per = 500
for b in range(0, nf, per):
    with open("fns_%02d.c" % (b // per), "w") as f:
        for k in range(nt): f.write("extern const unsigned tab%d[%d];\n" % (k, tw))
        for i in range(b, min(nf, b + per)):
            c1, c2, c3, c4, c5 = (rnd() | 1 for _ in range(5))
            s1, s2, s3, s4 = 3 + rnd() % 13, rnd() % 9, 1 + rnd() % 30, 1 + rnd() % 7
            bit = 1 << (rnd() % 32)
            f.write("unsigned f%d(unsigned x)\n{\n"
                    "    unsigned y = x * 0x%08xu + 0x%08xu;\n"
                    "    y ^= y >> %d;\n"
                    "    y += tab%d[(y >> %d) & %du];\n"
                    "    y = (y << %d) | (y >> %d);\n"
                    "    if (y & 0x%08xu) y += 0x%08xu; else y ^= 0x%08xu;\n"
                    "    y -= x >> %d;\n"
                    "    y *= 0x%08xu;\n"
                    "    return y ^ (y >> 16);\n}\n"
                    % (i, c1, c2, s1, i % nt, s2, tw - 1, s3, 32 - s3, bit, c3, c4, s4, c5))
with open("fnptr.c", "w") as f:
    f.write('#include "gen.h"\n')
    for i in range(nf): f.write("unsigned f%d(unsigned);\n" % i)
    for k in range(nt): f.write("extern const unsigned tab%d[TABWORDS];\n" % k)
    f.write("unsigned (*const fns[NFUNC])(unsigned) = {\n")
    for i in range(nf): f.write("    f%d,\n" % i)
    f.write("};\nconst unsigned *const tabs[NTAB] = {\n")
    for k in range(nt): f.write("    tab%d,\n" % k)
    f.write("};\n")
with open("fdata.c", "w") as f:
    f.write('#include "gen.h"\nunsigned fdata[FDWORDS] = {\n')
    for i in range(0, fd, 8):
        f.write(",".join("0x%08xu" % rnd() for _ in range(8)) + ",\n")
    f.write("};\n")
