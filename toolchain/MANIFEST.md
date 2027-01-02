# toolchain\ - what is here and why (minimal copies)

The toolchain GRIDE runs, built by GRIDE.sln beside GRIDE.exe in `x64\<Configuration>\`. Taken from
D:\GRA\My Documents\GRIDEdworking (read only) by `copy-toolchain.py <IDE root>`. Compilers\, TI\ and Windows\
are siblings because their projects name each other by relative path. Each tool tree keeps its own layout, and
the project files stay inside the tool trees.

| tool | tree | what is here | why |
|---|---|---|---|
| c90 | Compilers\Compiler-Ci | ide\cc1.vcxproj (+filters), src\, msvc\, lib\ | msvc\compat is an include directory; lib\ is c90's headers, compiled in as CC1_INCLUDE_DIR ($(ProjectDir)..\lib) |
| cpp11 | Compilers\C++Optimize | ide\cxx1.vcxproj (+filters), src\, msvc\, include\, lib\ | msvc\compat; lib\ and include\ are its headers (CXX1_INCLUDE_DIR, CXX1_CXX_INCLUDE_DIR) |
| shalimar | Compilers\Compiler-Sn | ide\shalimar.vcxproj (+filters), shalimar\, runtime\, docs\ | the compiler of github.com/Ghulamrs/NewShalimar and its runtime, in place of Compiler-Si since 2026-12-26; docs\ is its design document: the language, the C and C++ interface, the compiler |
| sx | Compilers\Compiler-Sx | ide\sx.vcxproj (+filters), shalimar\, docs\, tests\ | the Shalimar compiler with the matrix, rotrix and quat types (ShalimarMath, 71cc2d5), beside shalimar; its programs link the runtime in Compiler-Sn\runtime, which shalimar.vcxproj and grt.vcxproj build; a project names it, and no project is given it by default |
| c2s | Compilers\Converter-C2S | c2s.vcxproj, src\ | |
| asm6x | TI\ASM6x | asm6x.vcxproj, src\ | |
| lnk6x | TI\LNK6x | lnk6x.vcxproj, src\ | |
| rts6x | TI\RTS6x | rts6x.vcxproj, src\, printf6x.members | the C6747 runtime's sources and printf6x.lib's member list |
| ar6x | TI\RTS6x\tools\ar6x | ar6x.vcxproj, ar6x.cpp | the archiver rts6x packs its libraries with, built into its own build\ folder; since compile 1.10 also copied beside GRIDE.exe, where it packs a C6747 library project |
| sim6747 | TI\SIM6747 | sim6747.vcxproj, src\ | |
| vm6747 | TI\VM6747 | vm6747.vcxproj, src\ | |
| masm | Windows\MASM | masm.vcxproj, src\ | |
| link | Windows\LINK | link.vcxproj, src\, tests\ | src\librarian.cpp is link /LIB (archives, import libraries from a .def); tests\ is this tree's own, not a copy |
| grt | Windows\RT | grt.vcxproj, rts6x-c.sources, rts6x-cxx.sources, kernel32.def, catalogue.json, start\, compat\, cxx\, c\, win\, internal\, tests\, bench\ | GRIDE's own runtime for Windows, GRIDE's (not copied; docs\Runtime_Design.md): RTS6x's C library (the files rts6x-c.sources names) and the runtime's own layers, built by c90, cpp11, masm and link into five layered libraries - lib\grtstart.lib, grtcompat.lib, grtcxx.lib, grtc.lib, grtwin.lib - with lib\kernel32.lib and the Shalimar runtime over them; catalogue.json is its public C ABI |

`msbuild\Toolchain.targets` holds the build steps the tool trees did with batch files, as MSBuild tasks:
shalimar's runtimes (shalimar.vcxproj, target ShalimarRuntimes), the rts6x libraries (rts6x.vcxproj, target
Rts6xLibraries) and grt's (grt.vcxproj, target GrtLibraries: WindowsLibrary, LibraryClosed). No step runs through
cmd.exe, so Build Solution in Visual Studio runs the same steps as a command-line build. The three projects set
DisableFastUpToDateCheck, so Visual Studio always lets their targets decide what is out of date.

Every program of the toolchain is built with the static VC++ runtime (/MT, /MTd): only GRIDE.exe, which is C++/CLI,
needs the VC++ runtime DLLs Setup puts beside it. RTS6x's sources carry `#if defined(_WIN32)` branches for grt (the
FILE, abort's status, the Microsoft runtime's spellings of NaN, %p and %a, and two fixes - log's order of evaluation,
pow(-1, y) for a huge y); the C6747 build compiles the other branch, as before.

The tree's own files: rts6x.vcxproj, ar6x.vcxproj and shalimar.vcxproj were changed or written for this solution, and
Windows\LINK\src\image.cpp starts two locals at 0, so a Debug build passes /WX (C4701). Five of cpp11's sources -
Compilers\C++Optimize\src\Type.h, Type.cpp, Mangle.cpp, parser\ParserType.cpp, parser\ParserTemplate.cpp - carry the
fix for reference-to-array parameters on the C6747 (`T (&)[N]`, 2026-10-16, as GRIDEd's copy). copy-toolchain.py keeps
these files rather than copying the tool trees' versions again.

cpp11's `tests\conformance\` is this tree's own, not a copy: the conformance suite and its frozen baseline
(2026-10-28, its README.md), the measure of the road to strict C++11. copy-toolchain.py only copies, so it
leaves the folder alone.

So are the other tests the full-scale audit of 2026-12-16 left (kept by WP1.0 of its mending plan): c90's
`Compilers\Compiler-Ci\tests\` (run-c90.ps1 and its cases, `cases\audit.tsv` among them), sim6747's
`TI\SIM6747\tests\` (debug.ps1's sessions and sources, programs.ps1 with TI's cl6x-built objects), gride-dbg's
`Windows\DBG\tests\` (its debug sessions), `Compilers\random-check\` (the random check: gen.js, fuzz.sh) and
`Compilers\audit-2026-12-16\` (the audit's compiler reproducers, bench\ and kw\). None of them is a copy of a tool
tree's, and copy-toolchain.py leaves them alone.

Not copied: the tool trees' tests\, docs\, examples\, demo\, review probes, oracle\, tools\ other than RTS6x's ar6x.cpp, *.dat
(release seals), Makefiles, CMakeLists, .xcodeproj / .xcworkspace, the tools' own .sln and build-vs.cmd /
check-vs.cmd / generate.py, RTS6x's build.cmd (its steps are Toolchain.targets now), README / CLAUDE.md of the
tool repositories, .git*, and every build output (build\, x64\, obj\).

## Versions (2026-12-28)

Every program answers `--version` in one shape: its name, its number and what it is in four words on the first line,
the copyright on the second (cpp11 adds its seal date and build time). Every runtime library holds a line of the same
shape, which nothing in a program names. Help > About of the three editors (`common\AboutBox.h`) shows these lines as
they are answered, so the words are written once, in the tool.

| component | number | where the number is written | the line |
|---|---|---|---|
| cpp11 | 2.19 | Compilers\C++Optimize\src\Version.h | `cpp11 2.19 - C++03 with C++11 extensions` |
| c90 | 1.41 | Compilers\Compiler-Ci\src\Driver.cpp, `cc1Version` | `c90 1.41 - ISO C 90 compiler` |
| shalimar | 2.0 | Compilers\Compiler-Sn\runtime\ShalimarVersion.h, `SHALIMAR_VERSION` | `shalimar 2.0 - the Shalimar language compiler` |
| sx | 2.1 | Compilers\Compiler-Sx\shalimar\Name.h, `SX_VERSION` | `sx 2.1 - the Shalimar language compiler` |
| shmrt | 2.1 | Compilers\Compiler-Sn\runtime\ShalimarVersion.h, `SHMRT_VERSION` | `shmrt 2.1 - the Shalimar run-time library` (Runtime.cpp, `shm_runtime_version`) |
| c2s | 1.4 | Compilers\Converter-C2S\src\main.cpp | `c2s 1.4 - C and Shalimar converter` |
| masm | 1.3 | Windows\MASM\src\main.cpp, `MASM_VERSION` | `masm 1.3 - x64 assembler, MASM syntax` |
| link | 1.2 | Windows\LINK\src\main.cpp, `LINK_VERSION` | `link 1.2 - x64 linker and librarian` |
| gride-dbg | 1.8 | Windows\DBG\src\main.cpp, `GRIDE_DBG_VERSION` | `gride-dbg 1.8 - GRIDE's Windows x64 debugger` |
| grt | 1.5 | Windows\RT\c\version.cpp, `__grt_version` (in grtc.lib, grtcd.lib) | `grt 1.5 - GRIDE's Windows x64 run-time` |
| asm6x | 1.11 | TI\ASM6x\src\main.cpp | `asm6x 1.11 - TMS320C6000 assembler, TI ELF` |
| lnk6x | 1.17 | TI\LNK6x\src\main.cpp, and the map's banner in src\map.cpp | `lnk6x 1.17 - TMS320C6000 linker, TI ELF` |
| sim6747 | 1.19 | TI\SIM6747\src\main.cpp | `sim6747 1.19 - TMS320C6747 simulator, runs .out` |
| vm6747 | 1.16 | TI\VM6747\src\main.cpp | `vm6747 1.16 - TMS320C6000 emulator, runs assembly` |
| RTS6x, printf6x | 1.15 | TI\RTS6x\src\boot\version.s, `__rts6x_version` and `__printf6x_version` (a member of both libraries) | `RTS6x 1.15 - TMS320C6747 run-time support library`, `printf6x 1.15 - RTS6x's formatted output library` |
| ar6x (installed since compile 1.10) | 1.0 | TI\RTS6x\tools\ar6x\ar6x.cpp | `ar6x 1.0 - TMS320C6000 archiver, TI libraries` |
| compile (the build block, compile.dll and gride-plan) | 1.28 | ..\common\compile\gride_compile.h, `GRIDE_COMPILE_NUMBER` | `compile 1.28 - plans GRIDE's build commands` |

How a number is given: a part built from another's sources is numbered with it and moves with it - shmrt with
shalimar, printf6x with RTS6x - and a part with a source tree of its own has a number of its own. masm, link and grt
came without one (masm, link and the Shalimar runtime were copied in on 2026-10-16 with no `--version`; grt was
written here from 2026-10-23) and start at 1.0. The banner a compiler prints before a compile is unchanged.

## A compiler's release

Before a new version of c90 or cpp11 goes into a Setup it passes its own suite, the examples, RTS6x's and grt's checks,
the volatile check and the random check with the runtimes built anew by it, and `version.tested` of its entry in
`common\toolchain.json` is then set to that version. When any other tool's version moves, its `tested` moves with it, or every build log says the tool is newer than
the one this GRIDE was tested with.
