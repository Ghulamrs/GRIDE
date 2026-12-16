# TI's installed packages and GRIDE: how CCS 7.4 uses them, and how GRIDE, c90 and cpp11 should - Fable 5.2, 2026-12-16

The user's question: "There are also installed ti/packages, may check how those are used by CCS74 and ask Fable 5.2 to
give verdict how those should be used in GRIDE/c90/cpp11 compiler toolchains plz, that could modify the design as well
as the existing implementation!!!"

Read-only review. Nothing under `C:\ti` or `D:\gra\My Documents\GRIDE3` was changed, apart from this file. Every probe
was built in `C:\Users\gra\AppData\Local\Temp\claude\890398d87dd2c622\efc6ab99-87f9-45e5-bcbd-55ad5df7bc06\scratchpad`
(folders `hdr`, `src`, `pk`, `timer`, `tigpio`, `coff`, `pp`, `lay2`, `vol`, `own`, `jars`); TI's examples were copied
there before GRIDE built them, so no output went into `C:\ti`.

Tools run: `GRIDEd\x64\Release` - c90 1.18, cpp11 2.3 (built today, 10:08 and 10:10), asm6x 1.8, lnk6x 1.8, sim6747
1.10, `gride-plan.exe` (compile 1.14); TI's cl6x 8.2.2 (`C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2`), and 8.3.13 and
8.5.0 LTS for one check.

"Ran" = I ran the tool on the input named and saw the result quoted. "Read" = from the file only.

---

## The verdict in short

1. **GRIDE's present design is the right one, and it already works**: TI's package stays where the user installed it,
   a project names its root as an include folder (`C:\ti\packages`), and sources write
   `#include <ti/pspiom/cslr/cslr_tmr.h>`. Nothing of TI's should be copied into GRIDE, and GRIDE should not "discover"
   the package. CCS 7.4 does not discover it either.
2. **Only the register layer (`ti\pspiom\cslr\*.h`) is usable by GRIDE** - 56 headers, macros and structs, no code.
   Everything else in the package (the 236 `.a674` libraries, the 88 driver sources, the BIOS examples) needs DSP/BIOS
   5, EDMA3 LLD and TI COFF, none of which is on this machine, and none of which TI's own installed compilers can use.
3. **The work worth doing is small and is in GRIDE's own tools**: one assembler option for COFF-named assembly
   (3 of TI's 10 C6747 register-layer examples fail to link for that alone), a handful of compiler and planner faults
   found while building TI's files, and the simulator saying when a program touches a peripheral it does not model.
4. **Recommended against**: a COFF reader in lnk6x, EABI rebuilds of the PSP drivers, XDC/RTSC or DSP/BIOS support,
   product discovery, CSL headers in GRIDE's include tree, a stand-in `std.h`.

The ranked list is in section 6.

---

## 1. What is on the machine (ran / read)

- `C:\ti\packages\ti\pspiom`: 1,953 files. By kind: 225 `.c`, 152 `.h`, 11 `.asm`, 307 `.cmd`, 160 `.pjt`, 236 `.a674`,
  294 `.out`, 290 `.map`, 65 `.cfg`, 52 `.tcf`, 50 `.tci`, 12 `.xdc`, 9 `.bld`, 4 `.xs`, documents. (ran: `find`)
- Parts: `cslr` (register layer, 383 files, examples for four boards), fourteen drivers (`uart`, `spi`, `i2c`, `gpio`,
  `psc`, `mcasp`, `mcbsp`, `mmcsd`, `nand`, `blkmedia`, `sata`, `lcdcLidd`, `lcdcRaster`) each with `src`, `build\<chip>\x.pjt`
  and `lib\<chip>\{Debug,Release,iDebug,iRelease}\ti.pspiom.x.a674`; `platforms` (board init, audio codec); `examples`
  (1,005 files, DSP/BIOS programs over the drivers).
- **Not installed anywhere under `C:\ti`**: DSP/BIOS 5 (no `bios_5_*`, no `std.h`, `tsk.h`, `iom.h`), EDMA3 LLD (no
  `ti\sdo\edma3`), `tconf.exe`, the `ti.platforms.*` packages, `ti.targets.C674`. The two XDCtools are the "core"
  edition: `xdctools_3_50_04_43_core\packages\ti\targets` holds only `omf`. `C:\ti\ccsv5` holds only `install_logs`.
  (ran: `find` over `C:\ti`; no environment variable for BIOS, EDMA3 or XDC is set)
- TI compilers: 8.2.2, 8.3.13, 8.5.0 LTS. **All three refuse COFF**: `cl6x --abi=coffabi` answers "As of version 8.0.0
  of the C6000 Code Generation Tools COFF ABI support is discontinued ... use the latest version 7.4.x". No 7.4.x is
  installed. (ran, all three)

## 2. How CCS 7.4 uses the package

### 2.1 It does not know the package exists

CCS 7.4 finds "products" by walking its discovery path (the install folder `c:/ti`, per
`C:\ti\ccsv7\eclipse\ccs.properties` `installdir=c:/ti`) for folders that carry a product descriptor: an Eclipse
extension site (`eclipse\.eclipseextension`, `features`, `plugins`, as `C:\ti\xdctools_3_50_04_43_core\eclipse` has) or
a `.metadata\.tirex\` descriptor. The classes are `com.ti.common.project.core.products.ProductDiscoveryManager`,
`...products.reader.ProductManifestReader` (string `.metadata/.tirex/`) and
`org.eclipse.rtsc.project.core.extdiscovery.ExtensionSiteDiscoveryManager`, in
`C:\ti\ccsv7\eclipse\plugins\com.ti.common.project.core_7.4.0.201711260800.jar` and
`org.eclipse.rtsc.xdctools.managedbuild.core_7.4.0.201711260800.jar`. (read: the jars' `plugin.xml` and the classes'
string constants)

`C:\ti\packages`, `C:\ti\packages\ti` and `C:\ti\packages\ti\pspiom` hold no descriptor of either kind (ran: `ls -a`).
So CCS 7.4 defines no `${COM_TI_..._INSTALL_DIR}` for it and offers it in no product list. The PSP is of CCS 3.3's
time: a folder of sources that a project reaches by a relative path.

### 2.2 What CCS 7.4 does define (read: `plugin.xml` of the two project-core jars)

- Path variables: `CCS_INSTALL_ROOT`, `CCS_BASE_ROOT`, `CG_TOOL_ROOT`, `TI_PRODUCTS_DIR`, `EXTERNAL_BUILD_ARTIFACT`, and
  the prefix `COM_TI_` for discovered products (`ProductPathVariableResolver`).
- Dynamic variables: `${ccs_install_root}`, `${ccs_base_root}`, `${build_var:NAME}`, `${ccs_product_root:ID}`,
  `${ccs_find_file:name}` (a file "located along the current package path").
- A CCS 7.4 project of the user's own (`C:\Users\gra\workspace_v7\ABC`): `.ccsproject` says device
  `TMS320C67XX.TMS320C6747`, compiler 8.2.2, `isElfFormat true`, `rts libc.a`, linker command file `C6747.cmd`;
  `.cproject` has include path `${CG_TOOL_ROOT}/include`, library path `${CG_TOOL_ROOT}/lib`, library `libc.a`. The
  `C6747.cmd` is CCS's own device file, `C:\ti\ccsv7\ccs_base\c6000\include\C6747.cmd`, copied into the project by the
  new-project wizard. No PSP, no XDC, no BIOS in it.

### 2.3 How a PSP project names the package (read: the `.pjt` files)

Three shapes, all CCS 3.3 `.pjt`:

| project | include paths | defines | libraries | needs |
|---|---|---|---|---|
| register-layer example, `cslr\evm6747\examples\timer\build\Timer_example.pjt` | `-i"..\..\..\..\..\..\..\"` - seven levels up, which is `C:\ti\packages` | none (`-d"_DEBUG"`); the source includes `soc_C6747.h` itself | none, or `-l"rts6740.lib"` | the headers; `c6747.cmd`; `intvecs.asm` |
| driver library, `uart\build\C6747\uart.pjt` | `-i"$(Proj_dir)\..\..\..\..\..\"` and `-i"%EDMA3LLD_BIOS5_INSTALLDIR%\packages"` | `-d"CHIP_C6747"`, `-d"Uart_EDMA_ENABLE"`, in Release `-d"PSP_DISABLE_INPUT_PARAMETER_CHECK" -d"NDEBUG"` | writes `..\..\lib\C6747\Debug\ti.pspiom.uart.a674` | BIOS 5 headers, EDMA3 LLD headers |
| BIOS example, `examples\evm6747\uart\interrupt\build\uartSample.pjt` | the same two | none | `-l"uartSample_Debug.cmd"`, a command file of `-l` lines naming three PSP `.a674` and three EDMA3 `.lib` | `Tool="DspBiosBuilder"`, `uartSample.tcf` (tconf), `uartSamplecfg.cmd` generated from it |

So: the include root is always the `packages` folder, sources write `<ti/pspiom/...>`; the chip is chosen by
`CHIP_C6747` in the drivers and by which `soc_*.h` is included in the register layer; the one outside name is the
environment variable `%EDMA3LLD_BIOS5_INSTALLDIR%` (and `%BIOS_INSTALL_DIR%` in `Cache_example.pjt`).

A fourth shape, `uartSample_xdc.pjt`, has `Tool="XDC"`, a `.cfg` of `xdc.loadPackage('ti.pspiom.uart')` lines, and takes
its compiler options from a generated `xdcConfig\compiler.opt`. The package's RTSC side is thin: `cslr\package.xdc` is
`package ti.pspiom.cslr [1, 20, 00, 05] { }`, and the examples' `package.xdc` say `requires ti.bios;`.

### 2.4 What CCS 7.4 would do with these projects (read: class strings and `plugin.xml`)

- It imports a `.pjt` (`com.ti.ccstudio.project.core.internal.legacy.PJTFileParser`, `LegacyProjectImporter`): it knows
  `$(Proj_dir)`, `$(Install_dir)`, `$(Proj_cfg)`, `$(File_*)`, turns `%NAME%` into `${env_var:NAME}`, and reports an
  undefined macro (`legacyProjectImporter_msg_undefinedMacroReferenced`).
- A `.tcf` is run through `"${BIOS_CG_ROOT}/xdctools/tconf" -b -Dconfig.importPath="${BIOS_CG_ROOT}/packages"`
  (`org.eclipse.rtsc.xdctools.buildDefinitions.DSPBIOS_5.42_2.5.0.201711260800.jar`), and an XDC `.cfg` through
  `"${XDC_CG_ROOT}/xs"`. `BIOS_CG_ROOT` is a discovered DSP/BIOS product. There is none here.
- Its compiler is 8.2.2, which is EABI only. The package's libraries are COFF.

**So CCS 7.4 on this machine cannot build the PSP's drivers or its BIOS examples either.** What it could build is the
same subset GRIDE builds: the register-layer examples. The package was made for CCS 3.3 with CGT 6.1/7.x, BIOS 5.33+
and EDMA3 LLD.

### 2.5 What TI's own compiler makes of the register-layer files (ran)

- The 56 `cslr\*.h`, each included alone, cl6x 8.2.2 `--abi=eabi`, as C and as C++: 54 compile. Two do not, in either
  language: `cslr_edma3cc.h:118` ("RSVD13" declared twice in `CSL_Edma3ccShadowRegs`, lines 109 and 118) and
  `cslr_usb_otg.h:3043-3044` (a `#define` whose value is on the next line). These are TI's faults, of the same kind
  as the two the user had corrected on 2026-12-15.
- The 10 C6747 examples' C files: 8 compile. `Timer_example.c:78` and `Cache_example.c:85` stop at
  `#include <std.h>` - DSP/BIOS's header, in a "register layer" example. (`Intc_example.c` needs the `.pjt`'s
  `-d"TIMER0_EVENT=4"`.)
- `gpio` linked with cl6x in EABI: `intcVectorTable` and `_GPIO_input_isr` unresolved - `intvecs.asm` spells C's names
  with COFF's underscore. With TI's own aid `--strip_coff_underscore`: only `c_int00` unresolved (its EABI name keeps
  the underscore). TI's EABI tools need the file edited as well.
- A PSP library given to cl6x's EABI link: "library ... ti.pspiom.psc.a674 contains TI-COFF object files which are
  incompatible with the ELF output file", then unresolved symbols.

## 3. How GRIDE handles the package today

- **A `.pjt` is read as a project, in memory, nothing written** - `common\compile\src\ccs3.cpp:90-258`. Include paths
  `-i` (line 173), defines `-d` (175), `-l` and linker `-i` (197-198), `-heap`/`-stack`/`-c` (192-195), the archiver's
  `-o` (210), `$(Proj_dir)` (46-54), files a configuration excludes (218, 236-242). A `.tcf`/`.cdb` is left out with a
  note (138-139), `iDebug`/`iRelease` are not built, with a note (159-162), every option not honoured is named (224).
- **Names for folders exist already**: `"paths"` in a `.pro` and in `settings.json`, used as `$(NAME)`, with `%NAME%`
  expanded - `common\compile\src\project.cpp:121, 382`, `plan.cpp:192-232`. For CCS 7 projects the readers know CCS's
  standard names and take a product's `${COM_TI_..._INSTALL_DIR}` from `"paths"` -
  `GRIDEd\GRIDE\src\Model\CcsReading.h:512-514, 577-596, 639-692`.
- **TI's compiler is found under `%SystemDrive%\ti`** - `common\toolchain.json:36-41` (`ccs.tiCompiler.roots`),
  `common\compile\src\context.cpp:203-261`. That is discovery of a tool GRIDE runs, not of packages.
- **COFF is refused by name**, with advice - `toolchain\TI\LNK6x\src\archive.cpp:68-112`, `link.cpp:175-179`. Ran:
  "ti.pspiom.psc.a674 - TI COFF, which CCS 3.x and TI's compilers before EABI write, and lnk6x links TI ELF alone:
  build it from its sources ... (its first member, Psc.obj, is COFF)". Clearer than TI's own linker's warning.
- The documents say all this: `docs\RTS6747_Reference.html` sections 5 and 6 (COFF libraries, COFF-named assembly,
  TI's short MEMORY form, `.stack`).

### What GRIDE builds of it today (ran, `gride-plan <x>.pjt -config Debug -target tms6747 -no-settings -build`)

The ten `cslr\evm6747\examples`, each from TI's own `.pjt`, `c6747.cmd` and sources, unchanged:

| example | result | why |
|---|---|---|
| i2c, idma, pllc, sdram, spi, uart | **built** | - |
| gpio, intc | link fails: `unresolved symbol: intcVectorTable` | `intvecs.asm` in COFF's spelling; TI's EABI link fails the same way |
| timer | compile fails: `cannot find <std.h>` | DSP/BIOS's header; cl6x fails the same way. With an empty `std.h` it compiles, and then fails at link as gpio does |
| cache | compile fails: `cannot find <std.h>` (then `<bcache.h>`) | DSP/BIOS |

Six of ten build from TI's files as shipped. Of the four that do not, three are one assembler matter and one
is BIOS.

Run on sim6747 (`--run`): pllc prints its three lines and ends; spi prints "SPI Loopback test Failed" (the SPI
registers are plain memory there); uart never ends (stopped after 15 s); the timer example, built with an empty
`std.h` and the vector names changed by hand in a copy, prints its two opening lines and never ends (stopped after
60 s) - it waits for Timer1, and sim6747 models Timer0 alone (`toolchain\TI\SIM6747\src\Devices.h:3-25`).

A project of GRIDE's own with `"paths": { "TI_PACKAGES": "C:\\ti\\packages" }` and `"include": ["$(TI_PACKAGES)"]`,
whose `main.c` includes `soc_C6747.h`, `cslr_tmr.h` and `cslr.h`: built, and on sim6747 printed
`PRD12 = 1000, sizeof(CSL_TmrRegs) = 128`. (ran; scratch folder `own`)

## 4. What c90 and cpp11 make of the package's files (ran)

### 4.1 The 56 register-layer headers, each included alone

| compiler | compile | do not |
|---|---|---|
| cl6x 8.2.2, C | 54 | `cslr_edma3cc.h`, `cslr_usb_otg.h` (TI's faults, 2.5) |
| cl6x 8.2.2, C++ | 54 | the same two |
| c90 1.18 | 55 | `cslr_usb_otg.h` - and it **accepts `cslr_edma3cc.h`**, which it should not (fault C below) |
| cpp11 2.3 | 53 | those two, and `cslr_ecap.h` (fault A below) |

The redefined macros in `cslr_ecap.h`, `cslr_ehrpwm.h` and `cslr_usb_ohci.h` are warnings in all three, as intended
by c90 1.18 / cpp11 2.3.

**Layout**: `sizeof` of all 59 register structs in the 54 good headers is the same from c90 and from cl6x 8.2.2
(compared in the two compilers' assembly output; scratch `lay2`, `gride.txt` against `ti.txt`). Member offsets were
not compared one by one.

**volatile**: a function over `CSL_UartRegsOvly` with two reads of `RBR`, a loop on `LSR`, a `CSL_FINS` on `THR` and
two writes of `IER`, cpp11 `-O2`: two loads of RBR, LSR loaded inside the loop, THR read then written, two stores to
IER - all kept (read in the assembly, scratch `vol\vpp.s`). c90 `-O2` keeps every access (it does not optimize them).

### 4.2 The 225 C sources

cl6x 8.2.2 (EABI) and c90 compile the same 26 files - the register-layer examples of the four boards that include no
BIOS header. Of the other 199: 194 stop at a missing header (190 at `std.h`, 4 at `log.h`), 4 are `Intc_example.c`
without its project's define, 1 is `McbspLocal.h`'s own `#error` (McBSP is not the C6747's).

**The driver sources could not be tried at all**: every one includes `<std.h>` first. What they are made of (88
files, `grep`): 619 calls of DSP/BIOS (`QUE_get` 52, `QUE_empty` 51, `TSK_sleep` 43, `SEM_pend` 38, `SEM_post` 37,
`HWI_restore`/`HWI_disable` 60, `ECM_*` 59, `GIO_*` 62 ...), 214 of EDMA3 LLD, 6 `#pragma DATA_ALIGN` (GRIDE ignores
it with a warning - on a DMA or cache-aligned buffer that is a wrong program, not a style point), 46 `inline`, no
intrinsics, no `asm()`, no `long long`. They are DSP/BIOS IOM mini-drivers: without the kernel there is nothing to
link them to.

### 4.3 The register-layer examples' C files as C++ (cpp11 `-xc++`, the route a mixed project takes since 2026-12-10)

| file | cpp11 2.3 | cl6x 8.2.2 as C++ (`-fg`) |
|---|---|---|
| i2c, intc, pllc, sdram, uart | compile | compile |
| gpio, spi, timer | `'main' must return 'int'` (`void main(void)`) | accepted |
| spi | a string literal to `char *`: error | accepted |
| idma | `_disable_interrupts`, `_restore_interrupts` not declared | accepted (built in) |
| timer | `exit` not declared | error too |

### 4.4 Faults found in GRIDE's tools on the way

- **A. cpp11: `#define NAME=value` is an error** - `toolchain\Compilers\C++Optimize\src\Preprocessor.cpp:777` ("needs
  white space between its name and what replaces it"). `cslr_ecap.h:264-268` writes `#define CSL_ECAP_ECEINT_CTR=CMP_MASK
  (0x0080u)`. cl6x warns, in C and C++ ("white space is required between the macro name ... and its replacement
  text"); c90 takes it. Any C++ project that includes `cslr_ecap.h` fails. Fix: a warning, the macro defined as cl6x
  defines it (name `CSL_ECAP_ECEINT_CTR`, replacement starting at `=`).
- **B. c90: a file with no function is refused** - `toolchain\Compilers\Compiler-Ci\src\Parser.cpp:3528` ("the file
  defines no functions"). `const int table[3] = {1,2,3};` alone: error, for tms6747 and for Windows. It is valid C90
  (one external declaration is enough), cl6x and cpp11 compile it, and a file of tables is ordinary in driver code.
  Fix: take it; the line should go.
- **C. c90: two members of one name in a struct are accepted without a word** -
  `struct S { int a; char r[4]; int b; char r[8]; };` compiles (scratch `hdr\dup.c`). cl6x: `"r" has already been
  declared in the current scope`; cpp11: an error too. Which `r` a later `s.r` means was not looked into. Fix: the
  error. `cslr_edma3cc.h` then fails in c90 as it does everywhere else, which is the truth about that header.
- **D. The planner gives a compiler an include folder that names an unset environment variable** -
  `common\compile\src\plan.cpp:366` adds every `includeDirs` entry; the library folders are checked and left out with
  a note (`plan.cpp:1017-1020`), the include folders are not. Ran: `c90.exe ... -I%EDMA3LLD_BIOS5_INSTALLDIR%\packages`,
  and the compiler's "looked in" list shows the literal text. `ccs3.cpp:46-54` notes `$(...)` it does not know but not
  `%...%`. Fix: the same check and note for include folders, naming the variable and `"paths"`.
- **E. A library project whose archive is not `.lib` or `.a`** - `plan.cpp:553-554` and `ccs3.cpp:137`. TI's name is
  `ti.pspiom.uart.a674`; ran: "its objects are packed into out\lib\C6747\Debug\ti.pspiom.uart.a674.lib". And for a
  name it does know, the same line writes the library where the `.pjt` says - into the vendor's tree, over the
  vendor's prebuilt COFF library (`docs\RTS6747_Reference.html` section 5 says so of the BSL). For a project GRIDE
  opens "read-only" that is a surprise: the PSP's 236 libraries would be replaced one by one. Fix: know TI's archive
  suffixes (`.a674`, `.a64P`, `.ae674`, `.lib`, `.a`), and never write over a file GRIDE did not write - where the
  named file exists and is COFF, write under the project's `out\` and say so. TI's own convention is `.a674` for COFF
  and `.ae674` for ELF.
- **F. `-l"x.cmd"` in a `.pjt`'s linker options is given to lnk6x as a library** - `ccs3.cpp:197`. Ran: `lnk6x:
  libs_Debug.cmd: not an ELF file`. TI's linker reads a command file wherever it is named, and any number of them. All
  of the PSP's BIOS examples do this; they cannot build for other reasons, so this is low in value today.
- **G. lnk6x names only the first unresolved symbol** (already listed as left, development log 2026-12-15). On gpio it
  says `intcVectorTable` and not `_GPIO_input_isr`, so the user fixes one and meets the next.
- **H. sim6747 treats the whole peripheral space as plain memory, silently** -
  `toolchain\TI\SIM6747\src\C6xMem.cpp:13-14` ("megamodule configuration", "peripheral configuration"). A program
  over the register layer runs, and reads back what it wrote: SPI's loopback "fails", UART's and Timer1's waits never
  end, and nothing says the device is not there.

## 5. The six questions

**1. How does CCS 7.4 make a project use the PSP/CSL; what is header-only?**
By a relative include path to the `packages` folder and nothing else (2.3). `CHIP_C6747` is a driver-source define;
the register layer needs no define. Header-only and usable by any EABI toolchain: `cslr\*.h` (54 of 56 compile with
TI's own compiler). Needing COFF, DSP/BIOS 5, EDMA3 or XDC: everything else. CCS 7.4 itself, with its EABI-only 8.2.2
and no BIOS, is in the same position as GRIDE.

**2. Should GRIDE know where TI packages live?**
No discovery. The mechanism GRIDE has is the right size: a `.pjt` carries its own relative path, and a project of
the user's own names the folder once under `"paths"` (ran, section 3). CCS 7.4 does not discover this package, so
there is no CCS behaviour to copy. One sentence in the Help - the include folder is `C:\ti\packages`, the one above
`ti` - is all that is missing. Do not add `C:\ti\packages` to any default include list: a build that silently
depends on a folder outside the project is worse than one line in the `.pro`.

**3. Should GRIDE ship or generate anything?**
No.
- Headers: all 56 `cslr\*.h` carry TI's BSD-style notice ("Redistribution and use in source and binary forms ...
  permitted", notice to be retained), so copying them would be allowed. It is still wrong: four boards' variants,
  faults that are TI's (two corrected in place by the user, two left), and a second copy under the same
  `ti/pspiom/cslr/` name that would shadow or be shadowed by the user's.
- Linker command files and `intvecs.asm`: the 39 `.cmd` and 11 `intvecs.asm` carry the other notice - "Use of this
  software is controlled by the terms and conditions found in the license agreement under which this software has
  been supplied" - with no grant. Not to be copied.
- **GRIDE already ships a TI file**: `examples\projects\ccs\Hello\C6747.cmd` and `Timer\C6747.cmd` are byte for byte
  CCS's `C:\ti\ccsv7\ccs_base\c6000\include\C6747.cmd` (apart from line ends), and `Sample`'s and `SampleExt`'s are
  that file changed (ran: `cmp`, `diff`). Its header is "Copyright (c) 2010 Texas Instruments Incorporated" with no
  licence text. Whether CCS's licence lets it be redistributed I did not establish; the user should decide. The
  memory map itself is the chip's and can be written in a file of GRIDE's own.
- EABI rebuilds of PSP sources: no (question 5).
- I am not a lawyer; the above is what the files say.

**4. What can c90/cpp11 not compile, and the fix?**
Section 4. In short: of TI's register layer, cpp11 fails one good header (`=` in a macro name, fault A); as C++ it
refuses `void main`, a string literal to `char *` and the three interrupt intrinsics undeclared, all of which cl6x
takes; c90 is too lenient once (fault C) and too strict once (fault B). Nothing else in the 54 good headers or the
eight good example sources is refused. The drivers cannot be tried without DSP/BIOS's headers.

**5. Can the COFF libraries be made usable?**
Neither way is worth doing.
- *A COFF reader in lnk6x*: against. COFF and EABI differ as ABIs, not only as file formats: C names carry an
  underscore, `long` is 40 bits in TI's COFF ABI and 32 in EABI, initialised data is set up differently (`.cinit`
  records against EABI's tables), near data is `.bss` against `.neardata`. TI's own linker refuses the mix (2.5). And
  the libraries call DSP/BIOS and EDMA3, whose libraries are not here and would be COFF too.
- *Rebuilding from source as EABI with GRIDE's compilers*: against, as a GRIDE feature. The sources need 619 kernel
  calls answered. It is a port to another kernel, not a rebuild. If the user installs DSP/BIOS 5.41 or later (which
  has ELF libraries for the C674x) and CGT 7.4, CCS can build PSP programs; GRIDE still could not link TI's BIOS
  without tconf's generated assembly and command file and TI's own runtime.
- What the user can do today with GRIDE: write to the peripherals through the register layer, as the six examples
  that build do.

**6. Ranked recommendations**: next section.

## 6. Recommendations, ranked by value

| # | change | where | value | cost | risk |
|---|---|---|---|---|---|
| 1 | **Keep the design**: TI's package in place, named by the project (`.pjt`'s own path, or `"paths"` + `$(NAME)`); nothing copied, nothing discovered. Add the one Help sentence on the include root | `docs\GRIDE_Help.html` | settles the question; works today (ran) | minutes | none |
| 2 | **asm6x `--strip_coff_underscore`** (TI's option name): a leading `_` taken off every symbol, `_c_int00` kept. The planner gives it for every assembly file of a `.pjt` (a CCS 3.3 project is COFF's by definition) and says so in a note; a `.pro` may ask for it | `toolchain\TI\ASM6x\src`, `common\toolchain.json`, `ccs3.cpp` | 3 of TI's 10 C6747 examples link with no edit of TI's files; every COFF-era vector table the user meets | small: one pass over symbol names, one flag | a file that has both `_x` and `x`; an assembly name with a real `_` that C never sees is renamed too, consistently, so it still links. TI's option has the same risk; keeping `_c_int00` is one better than TI |
| 3 | **Faults A, B, C** in the compilers | `Preprocessor.cpp:777`, `Parser.cpp:3528`, c90's struct members | A unblocks `cslr_ecap.h` in C++; B is plain C90; C is an accepted error | small each | C turns `cslr_edma3cc.h` from accepted to refused in c90 - correct, and to be said in the version note |
| 4 | **sim6747 says, once per device, when a program reads or writes a peripheral it does not model** (address, and the device's name from a table of the C6747's base addresses) | `toolchain\TI\SIM6747\src\C6xMem.cpp`, `Devices.h` | a register-layer program that "fails" or never ends on the simulator is explained in its first line; today nothing is said | small | a table of some 46 addresses to keep; write it from the data sheet, not from TI's files |
| 5 | **Fault D**: an include folder naming an unset `%NAME%` or not on the machine - left out with a note, as library folders are | `plan.cpp:366`, `ccs3.cpp:46-54` | the user is told `%EDMA3LLD_BIOS5_INSTALLDIR%` is not set, instead of reading it in a compiler's search list | small | none |
| 6 | **Fault E**: TI's archive suffixes known; never write a library over a file GRIDE did not write | `plan.cpp:553-554`, `ccs3.cpp:137` | protects the vendor's tree; ends `x.a674.lib` | small | changes where a BSL rebuild lands; section 5 of the RTS reference must follow |
| 7 | **cpp11 on a `.c` file compiled as C++**: `void main` and a string literal to `char *` as warnings, as cl6x takes them | `ParserTopLevel.cpp:457, 1182`, `ParserOverload.cpp:2090` | the 2026-12-10 rule sends TI's C through cpp11 in any mixed project; 3 of 9 example files stop here | small to medium | keep it to `.c`-as-C++, so the conformance baseline for `.cpp` does not move |
| 8 | **`_disable_interrupts`, `_enable_interrupts`, `_restore_interrupts` known without `<c6x.h>`** for tms6747, in both compilers | c90, cpp11 | TI's code calls them with no header, since cl6x has them built in | small | a user's own function of the name: declare only when the name is otherwise undeclared |
| 9 | **A missing header that is DSP/BIOS's or EDMA3's is named as that** (`std.h`, `tsk.h`, `sem.h`, `hwi.h`, `iom.h`, `gio.h`, `ecm.h`, `bcache.h`, `ti/sdo/edma3/...`): "DSP/BIOS 5's, which GRIDE does not have" | the compilers' "cannot find" message, or the planner | 194 of the package's 225 C files stop at such a header; today the message is a search list | small | a short fixed list to keep |
| 10 | Faults F and G (`-l x.cmd`; every unresolved symbol named) | `ccs3.cpp:197`, lnk6x | G saves a build per symbol; F matters only once BIOS projects could build | small | none |

**Recommended against**

- **A COFF reader in lnk6x.** An ABI difference, not a format one; TI's own tools refuse it. GRIDE's present refusal
  by name is right and its message is better than TI's.
- **EABI rebuilds of the PSP drivers shipped or generated by GRIDE.** They need DSP/BIOS.
- **DSP/BIOS, tconf, XDC/RTSC, XDCPATH, `package.xdc` support.** None of the needed TI products is on the machine; the
  package's RTSC side is nominal; this would be a large, open-ended piece of work against the standing decision not
  to propose such work.
- **Discovery of `C:\ti\packages` or of TI products in general**, and CCS-style `${COM_TI_..._INSTALL_DIR}` names made
  up by GRIDE. CCS 7.4 itself has no name for this package. `"paths"` covers a real one when a CCS 7 project uses it.
- **CSL headers in GRIDE's include tree; linker command files or `intvecs.asm` copied from TI.** Section 5, question 3.
- **A stand-in `std.h`.** It would hide a missing product, and collide with the real one the day BIOS is installed.
- **Patching TI's headers from GRIDE.** `cslr_edma3cc.h` and `cslr_usb_otg.h` are TI's faults and fail in TI's
  compiler; whether to correct them in place, as the other two were, is the user's call. Neither is needed for the
  C6747 register layer the examples use.

## 7. Where GRIDE's current approach is right

- Opening TI's `.pjt` as it is, reading its paths, defines and libraries, and naming each option not honoured: six of
  ten examples build untouched, and `Intc_example` gets its `TIMER0_EVENT=4` from the project.
- `rts6740.lib` answered by RTS6x; the project's own `c6747.cmd` linked, TI's short MEMORY form and the unplaced
  `.stack` handled (lnk6x 1.8); the EABI sections a COFF-era file does not name placed with a note.
- Refusing COFF by name. ELF/EABI only.
- `"paths"` and `$(NAME)`/`%NAME%` rather than a product registry.
- Register layouts and volatile accesses agree with cl6x where compared.

## 8. Not checked

- Member offsets inside the register structs (sizes only); bit-field layout (the register layer uses masks, not
  bit-fields).
- The drivers' sources in any compiler: DSP/BIOS's headers are absent.
- The 8.3.13 and 8.5.0 compilers on the headers (8.2.2 only; the two were run for the COFF refusal alone).
- The evm6748, OMAP-L137 and OMAP-L138 examples through GRIDE's planner (their C files were compiled with c90 and
  cl6x, section 4.2).
- Grey and White: the `.pjt` builds were run through `gride-plan.exe` from Black's folder; the three outlooks share
  `compile.dll`, and their own windows were not driven.
- Any real board. Whether a `.out` from lnk6x loads on the EVM was not in scope.
- CCS 7.4 itself was not started; what it does is read from its plug-ins' manifests and class strings and from the
  user's project `ABC`.
- The licence under which CCS's `C6747.cmd` may be redistributed.
