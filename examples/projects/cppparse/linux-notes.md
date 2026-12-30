# cppparse on Linux: how to compile it, and what stops it hosting itself

Notes of 2026-12-29, for cppparse 6.1.68, tried on x86-64 Linux with g++ and with GRIDE's cpp11 2.16.

## In short

- cppparse **builds and runs** on Linux, by g++ and by cpp11, from a copy adapted as below.
- There it compiles its own 63 sources **into Windows object files**. The cpp11 build's objects are, byte for byte, those
  of the g++ build, once item 3 below is corrected.
- It **cannot host itself** on Linux: it has no back end for Linux. `--compile6 --target x86_64-linux` answers "no back
  end for target x86_64-linux yet". Its front end is nearly ready: see part 2.

## 1. Compiling it on Linux

Work on a copy; the sources here are the Windows ones and stay as they are.

**What has to change in the copy**

| # | Where | Why | Change |
|---|---|---|---|
| 1 | all sources but `Int64.hpp` | They take `long` as 32 bits, as Windows has it. With Linux's 64 bits, `parseLong` in `backend/Coff.cpp` refuses good immediates: "immediate does not fit in 32 bits" | `long` becomes `int`; `long long` and `long double` stay (script below) |
| 2 | `middle/Ssa.cpp` | `std::find` without its header | `#include <algorithm>`, already in this folder's copy |
| 3 | `middle/IrGen.cpp`, lines 5030 and 5057 | `toBool(conditionDecl(s->decl, t, ...), t, line)`: `conditionDecl` sets `t`, which is also the next argument, and C++ leaves their order open. g++ reads `t` first, so `if (const char* p = ...)` tests only half of the pointer. cl and cpp11 read it after | `int cd = conditionDecl(s->decl, t, line, s->expr); int c = toBool(cd, t, line);` It is worth making in cppparse itself |

**The script for item 1**, run in the folder that holds `cppparse`; it writes the adapted copy to `port`:

```python
import re,os,shutil
shutil.rmtree('port',ignore_errors=True); shutil.copytree('cppparse','port')
tok=re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|\blong\s+long\b|\blong\s+double\b|\blong\b|\b(0[xX][0-9a-fA-F]+|\d+)(UL|ul|L|l)\b',re.S)
def r(m):
    t=m.group(0)
    if m.group(1): return m.group(1)+('U' if 'u' in m.group(2).lower() else '')
    return 'int' if t=='long' else t
for d,_,fs in os.walk('port'):
    for f in fs:
        if f.endswith(('.cpp','.hpp')) and f!='Int64.hpp':
            p=d+'/'+f; s=open(p,encoding='latin1',newline='').read(); open(p,'w',encoding='latin1',newline='').write(tok.sub(r,s))
```

**Three small headers for cpp11**, in a folder `shim`. cpp11 has its own C and C++ headers but not these POSIX ones; g++
uses the system's and needs no `shim`.

`shim/sys/stat.h`

```cpp
#ifndef SHIM_STAT_H
#define SHIM_STAT_H
#include <stddef.h>
extern "C" {
struct stat { unsigned long st_dev, st_ino, st_nlink; unsigned int st_mode, st_uid, st_gid, pad0; unsigned long st_rdev; long st_size, st_blksize, st_blocks, st_atime, st_an, st_mtime, st_mn, st_ctime, st_cn, spare[3]; };
int stat(const char *, struct stat *);
int mkdir(const char *, unsigned int);
}
#define S_IFMT 0170000
#define S_IFDIR 0040000
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#endif
```

`shim/dirent.h`

```cpp
#ifndef SHIM_DIRENT_H
#define SHIM_DIRENT_H
extern "C" {
struct dirent { unsigned long d_ino; long d_off; unsigned short d_reclen; unsigned char d_type; char d_name[256]; };
struct DIR;
DIR *opendir(const char *); struct dirent *readdir(DIR *); int closedir(DIR *);
}
#endif
```

`shim/unistd.h`

```cpp
#ifndef SHIM_UNISTD_H
#define SHIM_UNISTD_H
#include <stddef.h>
extern "C" { char *getcwd(char *, size_t); int unlink(const char *); long sysconf(int); }
#define _SC_NPROCESSORS_ONLN 84
#endif
```

**The commands**

```sh
python3 port.py
INC="-Iport/driver -Iport/common -Iport/frontend -Iport/middle -Iport/backend -Iport/eh -Iport/cv -Iport/target -Iport/analyzer -Iport/analyzer/report"
SRC=$(find port -name '*.cpp')
mkdir -p o

g++ -std=c++14 -O2 -w $INC $SRC -o cppparse-g++ -pthread

for f in $SRC; do cpp11 -nologo -O2 -Ishim $INC -c $f -o o/$(echo $f | tr / _).o; done
g++ o/*.o -o cppparse-cpp11 -pthread
```

Do not give either compiler this folder's `include` or `platform`: those are cppparse's own headers, for the programs
cppparse compiles.

**Running it on its own sources**, which gives Windows objects:

```sh
OWN="-Icppparse/driver -Icppparse/common -Icppparse/frontend -Icppparse/middle -Icppparse/backend -Icppparse/eh -Icppparse/cv -Icppparse/target -Icppparse/analyzer -Icppparse/analyzer/report -Iinclude -Iplatform"
mkdir -p out
./cppparse-cpp11 --compile6 --obj --msvc-mangling --listing=none -q -j 1 -O2 $OWN -o out $(find cppparse -name '*.cpp')
```

To compare two builds' objects, run both from the same folder: the debug information holds the full path.

**What is less there than on Windows**: one thread whatever `-j` says, and the ordinary stack instead of 512 MB
(`common/Parallel.cpp` and `driver/main.cpp` have only the Windows threads), so deeply nested sources may need
`ulimit -s unlimited`.

## 2. What stops it hosting itself on Linux

`common/Target.cpp` already describes `x86_64-linux`: 64-bit `long`, 4-byte `wchar_t`, 16-byte `long double`, the System V
calling convention, Itanium names, ELF, Linux's macros. It is marked `hasBackEnd = false`, and outside that file nothing
reads the convention, the mangling or the object format yet.

**What works today.** With `--sema6 --target x86_64-linux`, 61 of the 63 sources are free of errors. The other two:

- `PathUtil.cpp` needs POSIX's `sys/stat.h`, `dirent.h` and `unistd.h`; with the three above it passes.
- `Parallel.cpp` calls `std::clock`, which cppparse's `<ctime>` does not declare.

`libcpp/iostream.cpp` passes too. The runtime refuses at its first lines: it serves 64-bit Windows only.

**What is missing**, the largest first:

| # | Missing | Now | Needed for Linux |
|---|---|---|---|
| 1 | Exceptions | `eh/` and `runtime/cppparse_rt.cpp` (700 lines) stand on Windows' unwinder: `RtlVirtualUnwind`, `RtlLookupFunctionEntry`, `RtlRestoreContext`, `.pdata` and `.xdata` | `.eh_frame`, and an unwinder of its own or libgcc's with the C++ tables. **A first step**: the `sjlj` model needs the least from the system |
| 2 | Calls | `backend/X86.cpp` (3,059 lines) has Microsoft's convention: 4 argument registers, 32 bytes of shadow space, `rsi`, `rdi` and `xmm6`-`xmm15` kept by the callee | System V: 6 integer and 8 floating argument registers, the 128-byte red zone, small classes returned in two registers, `al` and the register save area for `...` |
| 3 | Object file | `backend/Coff.cpp` (2,005 lines) writes COFF | an ELF writer: sections, symbols, relocations, COMDAT groups for templates and inline functions, `.init_array` for constructors before `main` |
| 4 | C++ object model | Microsoft's vtables, base and member layout, RTTI, constructors that return `this`, by-value objects destroyed by the callee, spread over `Sema`, `IrGen` and `CvFromSema` | the Itanium C++ ABI for each, if its objects are to link with g++'s. **Not needed for self-hosting alone**: cppparse could keep its own layout while it links only with itself |
| 5 | Names | `Mangle.cpp` and `MangleSema.cpp` write Microsoft's names | Itanium names; the same remark as for 4 |
| 6 | Headers and library | `include/` calls Microsoft's C library: `__acrt_iob_func` for `stdin` and `stdout`, `_errno`, `_setjmp` with a frame, `_fseeki64`, `_snprintf`, `_strftime_l`; `LONG_MAX` is the 32-bit one | glibc's names (`stdin`, `__errno_location`, `fseeko`, `snprintf`), 64-bit limits, `std::clock`; and `platform/` for Linux |
| 7 | `long double` | 8 bytes, the same as `double` | 16 bytes, x87's 80-bit format |
| 8 | Thread-locals | Windows' TLS directory and `_tls_index` | `fs`-relative access and `.tdata`, `.tbss` |
| 9 | Its own sources | `long` taken as 32 bits (part 1) | sources that are right with either size, instead of a rewritten copy |
| 10 | Debug information | CodeView | DWARF; not needed for self-hosting |

**The shortest way to self-hosting**: 9, 6, 2, 3, then 1 with `sjlj`, keeping cppparse's own layout and names (4 and 5) and
linking with g++ or ld against glibc's C library alone. Such a cppparse could compile itself and be checked as on Windows:
two generations, the same bytes. Items 4, 5, 7, 8 and 10 are for objects that work together with g++'s. That order is a
judgement from reading the sources; none of it has been tried.
