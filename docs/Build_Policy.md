# Build policy: Release linking of the toolchain's own programs

For every lane working on this repository. It covers the Release configuration of each Visual Studio project that
produces one of our programs: compilers, assemblers, linkers, simulators, the debugger and the IDE. The Debug
configuration does not change. Programs that users compile with the toolchain are not affected, and neither is what
GRIDE's own `link.exe` does with its `/OPT:REF` and `/OPT:ICF` options.

## The rule

A project's Release configuration sets these three properties and keeps its debug information:

| Property | Value | Linker option | What it does |
|---|---|---|---|
| `LinkIncremental` | `false` | `/INCREMENTAL:NO` | Leaves out the padding kept for later relinks |
| `OptimizeReferences` | `true` | `/OPT:REF` | Removes functions and data nothing refers to |
| `EnableCOMDATFolding` | `true` | `/OPT:ICF` | Keeps one copy of byte-identical code |

```xml
<PropertyGroup Condition="'$(Configuration)'=='Release'">
  <LinkIncremental>false</LinkIncremental>
</PropertyGroup>
<ItemDefinitionGroup Condition="'$(Configuration)'=='Release'">
  <Link>
    <GenerateDebugInformation>true</GenerateDebugInformation>
    <OptimizeReferences>true</OptimizeReferences>
    <EnableCOMDATFolding>true</EnableCOMDATFolding>
  </Link>
</ItemDefinitionGroup>
```

The `PropertyGroup` goes after the import of `Microsoft.Cpp.props`.

## Why

With `GenerateDebugInformation` on and these properties unset, the linker works incrementally and keeps unreferenced
code. Measured on `cpp11.exe`, the same objects relinked with the PDB kept:

| Settings | Size |
|---|---:|
| As it was | 7.45 MB |
| `/INCREMENTAL:NO` | 5.92 MB |
| plus `/OPT:REF` | 5.20 MB |
| plus `/OPT:ICF` | 4.72 MB |

Size is the reason to use these settings. It is not a reason to split a program into DLLs: `cpp11.exe` was studied for
that, and the three settings save about four times what a TMS6747 plug-in would move, without adding a runtime
dependency.

## What it costs

- A Release relink is a full link rather than an incremental one.
- `/OPT:ICF` gives identical functions one address. A crash trace or a breakpoint can name a different function from
  the one that ran, and code that compares function addresses would see them as equal.

To read a crash trace exactly, relink that build with `EnableCOMDATFolding` set to `false`.

## How to apply it

1. One project at a time, by the lane that owns it, as part of that lane's own work. No sweep across projects another
   lane has open.
2. Search the project for comparisons of function addresses before turning on `/OPT:ICF`.
3. Rebuild and run that program's full gate. Passing its tests is what shows the settings are safe for it.
4. Record the sizes in the table below in the same commit.
5. Where a project cannot take a setting, leave it off and record the reason in the table.

## A compiler builds other components

`cpp11` builds `grt`, `rts6x` and `shmrt`, and `shalimar`'s runtime depends on it, so its own suite is not its whole
gate. A release of a compiler also runs the harnesses of what it builds, on the libraries the new compiler built:

- `toolchain/Windows/RT/tests`: `completeness.ps1`, `conformance.ps1`, `shalimar/access.ps1` with and without
  `-DebugRuntime`, `threads`, `math99` at `-O2` and `-O0`, `filing`, `debug`, and `probe.ps1` over `exceptions`,
  `names`, `perthread`, `printf`, `signals`, `sort`, `strings` and `wide`.
- The assembly of those libraries compared with the last release's, file by file, with each difference explained.

A change that should not touch generated code, such as these link settings, must leave that assembly byte-identical.

`c90` builds none of the runtimes, but since c90 1.36 (Setup 1.10.49) it has two ways to its code - the optimizer's
IR, the rule on the C6747 at `-O1` and `-O2`, and the former generator, the rule elsewhere - and a release of it
holds each to the other: `toolchain/Compilers/Compiler-Ci/tests/run-c90.ps1`'s `ir49` round compiles every case
with `--ir --ir-ra --ir-verify` and with `--no-ir`, and a case with an `.expected` must print the same both ways, on
Windows and on the C6747. Its C6000 scheduler and pipeliner are its own copies since 1.34
(`Compiler-Ci/src/optimizer/c6x`), so a change to them is c90's gate alone, and a mend made in one compiler's copy
is looked for in the other's (cpp11 2.15's four mends were found that way). A default that changes - the IR on a
new target, the loop buffer (`C90_C6XSPLOOP`) - passes the whole gate with the new default before it ships; the
loop buffer did so for c90 1.37 (Setup 1.10.50), with the three loop-buffer suites of the next paragraph, and
`--no-sploop` is the way back.

A release of `asm6x`, `sim6747` or `vm6747` that touches the loop buffer runs `toolchain/TI/ASM6x/tests/sploop.ps1`
and `toolchain/TI/VM6747/tests/sploop.ps1`, and sim6747's `tests/programs.ps1` (cl6x's own SPLOOP programs, run and
timed); a release of `masm` its `tests` (`sse41.asm` for 1.3's instructions). A release of `shalimar` runs
`toolchain/Windows/RT/tests/shalimar/access.ps1` with and without `-DebugRuntime` - Shalimar 2.0 has no test folder
of its own in this tree - and the examples' Shalimar programs on both targets.

RTS6x's hand-scheduled mathematics (`toolchain/TI/RTS6x/src/math/*.s`, RTS6x 1.14) is written by
`toolchain/TI/RTS6x/tools/mathfast.py` and committed: a build does not run the script, and the development machine has
no Python. A change to one of those functions is made in its `-reference.cpp` and the script run elsewhere, and the
`.s` committed with it; grt's `math99`, RTS6x's `c6747.ps1` and `oracle-ti.ps1` are its checks.

**A number moves with the change.** A part whose code changes gets its next number and a line of history where the
number is written, in the same commit (`toolchain/MANIFEST.md`'s table says where each is). Setup 1.10.49 took in
work that had changed RTS6x, printf6x, grt, vm6747, c2s and compile under their old numbers; the merge moved them
(commit 8cb5820).

A release of `cpp11` that touches the C6000 back end or its optimizer also runs
`toolchain/Compilers/C++Optimize/tests/volatile/run-volatile-c6747.ps1`: thirty shapes of access to volatile
objects, whose loads and stores - counted and listed by `sim6747 --watch` - must be the same at `-O1` and `-O2` as at
`-O0` (since cpp11 1.72, which optimises the functions that hold them).

**Where TI's Code Composer Studio is installed** (the development machine, since 2026-11-18), a change to the
C6747 side of `cpp11`, to `asm6x`, `lnk6x` or `rts6x` is also measured against TI's own toolchain; neither script
is part of the gate, and each says so and stops where CCS is not found:

- `toolchain/TI/RTS6x/tests/oracle-ti.ps1`: RTS6x's probes asked of TI's compiler and library; a new difference is
  read and recorded in `docs/Runtime_Design.md` 11.
- `toolchain/TI/RTS6x/bench/bench6x.ps1 -Record <title>`: cycles, code size and build time beside TI's, kept in
  `bench/results.md`. Efficiency is judged with correctness: a release that makes a row slower says why.

## Status

| Project | Program | Status | Before | After |
|---|---|---|---:|---:|
| `toolchain/Compilers/C++Optimize/ide/cxx1.vcxproj` | `cpp11.exe` | Applied in cpp11 1.61 | 7.45 MB | 4.73 MB |
| All other projects | | Not applied, savings not measured | | |
