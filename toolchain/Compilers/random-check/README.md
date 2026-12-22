# The random check

Random C programs, each built by Microsoft's cl and by GRIDE's two compilers at every level for both targets; every
build must print what cl's prints. It found the wrong-code faults of the full-scale audit of 2026-12-16
(`docs\reviews\full-audit-2026-12-16\3-compilers.md`, findings 1, 2, 8 and 9) and is kept here by its regression
package (WP1.0 of the mending plan). It needs Git Bash, node and Visual Studio's C++ tools.

| file | what it is |
|---|---|
| `gen.js` | `node gen.js <seed>` writes one program to stdout; a seed always gives the same program. Defined behaviour only: unsigned or guarded arithmetic, guarded division, masked shifts and indexes, so a difference between two builds is a fault of one of the compilers. |
| `fuzz.sh` | `fuzz.sh FROM TO [TOOLS]` runs the seeds FROM..TO. TOOLS is the folder with `c90.exe`, `cpp11.exe` and `sim6747.exe`, by default this tree's `GRIDEd\x64\Release`. |
| `clc.bat` | cl with its environment: finds the newest Visual Studio with the C++ tools by `vswhere` and runs `cl /nologo /EHsc /O2 /W3`. |
| `known.txt` | the builds that differ today, "seed build" per line (below): reported as known, and as a failure once they agree. A build the antivirus blocks is never one of them. |
| `blocked.txt` | the builds the antivirus of this machine takes away every time, "seed build" per line: not built again, and counted as blocked. |
| `i2.c` | finding 28's program: cl /O2 folds `(long long)(double)l` away, which is why `gen.js` leaves that shape out (below). |

## Running it

From a scratch folder (each seed gets a folder `w<seed>` there, removed again when all builds agree):

```
bash <tree>/toolchain/Compilers/random-check/fuzz.sh 1 160
```

The builds are c90 -O0 and -O2, and cpp11 `-xc++` -O0, -O1 and -O2, each for Windows (`w`) and the C6747 (`6`):
ten per seed, run side by side. A seed that differs keeps its folder - `s.c`, cl's `ref.txt`, and for each build its
`.log` and its `.res` - and prints `seed N MISMATCH:` with the builds that differ, for example `cpp116O2` (cpp11,
C6747, -O2). A build `known.txt` names prints `seed N known:` instead; one that agrees again prints
`seed N NOW AGREES:` and fails the run, so the package that mends it takes the line out. The last line counts the
seeds that agreed, were known to differ and differed; the exit code is 1 if any differed (known.txt aside).

- A Windows program that cannot be started, or has gone, is built and run once more; if that fails the same way the
  build is `blocked (antivirus?)`: `seed N blocked (antivirus?):` with the builds, which were not checked. It is
  not a difference, does not fail the run and does not belong in `known.txt`; the last line counts such seeds apart.
- `FUZZ_BUILDS` limits the builds, for example `FUZZ_BUILDS="cpp11:6:O2" fuzz.sh 1 160` for the C6747 at -O2 only.
- `CPP11_C6XSKIP` is passed on to cpp11: a comma-separated list of its C6x passes to leave out (`prepipe`, `rename0`,
  and the others `C6xSched.cpp` names), for bisecting a wrong answer to the pass that makes it.

The audit's first 160 seeds are the measure the mending plan uses (C1, WP1.1): "the 160 random programs are clean on
the C6747 at -O2". Seeds 59, 95 and 102 gave wrong values the audit did not reduce.

## Since the audit: C28

`gen.js` is the audit's generator with one change. cl /O2 folds `(long long)(double)x` away (finding 28, `i2.c`): for a
64-bit integer above 2^53 cl prints the integer unchanged, where c90 and cpp11 round it to 53 bits as they should, so
such a program would "differ" for cl's reason alone. A 64-bit integer converted to double now goes through `L2D`,
which keeps its low 53 bits. `L2D` takes no random number, so every seed still gives the audit's program but for
those conversions.

## Seeds 1-160 on 2026-12-16 (known.txt)

Run by WP1.0 with the tools of main at 06b4b11 (cpp11 2.4, c90 1.19, asm6x 1.9, sim6747 1.11: C1, C2 and C3 mended):
four seeds differ. None was reduced; each is a fault to find, and `known.txt` names its builds. A fifth, 91, is no
difference: its c90 Windows -O2 program is held by the machine's antivirus (below).

| seed | builds that differ | note |
|---|---|---|
| 57, 141, 143 | every C6747 build: c90 -O0 -O2, cpp11 -O0 -O1 -O2 | the fourth line of output (a hash); every Windows build agrees. Each program has `L2D` (C28), so these are not quite the programs the audit ran (it had 143 wrong on c90 C6747 only, C2). A plain `(double)` of the values near 2^53 and the four arithmetic operations on them are right on the C6747 (checked), so the fault is elsewhere. |
| 90 | cpp11 C6747 -O2 | wrong lines without end, until the 300 s limit. The audit had c90 C6747 -O0 and -O2 wrong here (C2, mended) and cpp11 2.3 right at -O2 (its log, `seed 90 MISMATCH: c906O0 c906O2`): this came with cpp11 2.4. |

Seed 91 (the audit had c90 C6747 -O0 and -O2 wrong, C2, mended): every build that runs agrees, and the c90 Windows -O2
program cannot be started on this machine - "Permission denied", built again under another name too, and the file
removed half a minute later - while the -O0 build of the same file prints cl's lines. The package's first commit had
it in `known.txt` as a compiler's difference; the approval review found it was the antivirus, and `fuzz.sh` now
says `seed 91 blocked (antivirus?): c90wO2`.

The audit's seeds 59, 95 and 102 now agree.
