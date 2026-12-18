# WP2.11 - Fable 5.2's approval review

**Overall verdict: CHANGES REQUIRED** (four numbered changes below; the first is a link failure in the package's own
use case).

## What was reviewed

- Worktree `D:\gra\Claude Test\GRIDE3-wp211`, branch `fix/grt-cl-objects`, commit `741f979` on base `06b4b11`
  (`git diff 06b4b11..fix/grt-cl-objects`, 32 files, +986 -78).
- Against: the plan's rows `WP2.11`, `C20` and `Q13` (`docs\reviews\full-audit-2026-12-16\mending-plan.md`), the
  audit's finding (`3-compilers.md:217`), and the audit's fixture `audit-2026-12-16-material\w3\cxxabi\`.
- Reference: Microsoft's cl and static CRT through vcvars64 (Visual Studio 2022 Community, Windows SDK 10.0.26100).
- Method: every probe is a C or C++ file built once with `cl /c /O2 /W0 /GS- /Zl` (C++: `/EHsc /d2FH4-` too), linked
  by GRIDE's link with grt's six libraries (`LIB` empty), and the same source built `cl /MT`; stdout, stderr and exit
  code compared. The probes lived in a scratch folder under `%TEMP%`, since removed; the reproducers below are complete.
- grt was also rebuilt from the worktree (`grt.vcxproj`, Release x64, `-t:Rebuild`): no error, no warning,
  `catalogue: 373 entries, 373 done for x86_64-windows, each defined and declared`; the tests were run again on the
  rebuilt libraries. Nothing in the worktree was edited, staged or committed (`git status --short` empty before this
  file was written).

## Per-item verdicts

| Item | Verdict |
|---|---|
| Sized `operator delete` and its array form | APPROVED WITH NOTES |
| The `__stdio_common_*` set: completeness | APPROVED WITH NOTES |
| The `__stdio_common_*` set: printf side (options, memory forms, `_s` forms, wide forms, invalid parameters) | CHANGES REQUIRED (change 3, small) |
| The `__stdio_common_*` set: scanf side (secure sizes) | CHANGES REQUIRED (change 2) |
| Linking cl objects that use the wide wrappers (`c\wstdio.cpp`, `c\widein.cpp`) | CHANGES REQUIRED (change 1) |
| `catalogue.json` and CatalogueCheck's kind `abi` | APPROVED |
| `__CxxFrameHandler3` / Q13 | APPROVED |
| The test `tests\clobjects\` | CHANGES REQUIRED (change 4) |
| Version, MANIFEST, design log | APPROVED WITH NOTES (one sentence of the log to follow change 2) |
| Line endings | APPROVED |

### Sized deletes - APPROVED WITH NOTES

- `rts6x-cxx.sources:19-20` adds RTS6x's `cxx/operator_delete_sized.cpp` and `cxx/operator_delete_array_sized.cpp`.
  `grtcxx.lib` and `grtcxxd.lib` now define `??3@YAXPEAX_K@Z` and `??_V@YAXPEAX_K@Z` (dumpbin `/linkermember:1`).
- The scalar form is proved by the test: `lib-cl.obj` and `main-cl.obj` both have `??3@YAXPEAX_K@Z` undefined and the
  five cxxabi runs print cl's output.
- The array form is called by none of the committed objects. I called both explicitly from a cl object
  (`::operator delete[](p, (size_t)24)`, `::operator delete(q, (size_t)8)`, and a null pointer): links and runs on the
  Release and the Debug libraries.
- Note N1 below: in code cl generates, the sized `delete[]` only ever comes with the vector destructor iterator, which
  grt does not have.

### The `__stdio_common_*` set, completeness - APPROVED WITH NOTES

- The SDK's headers (`ucrt\corecrt_stdio.h`, `corecrt_wstdio.h`, 10.0.26100) name eighteen `__stdio_common_*`:
  the fourteen given here and the four positional ones (`vfprintf_p`, `vsprintf_p`, `vfwprintf_p`, `vswprintf_p`).
  The fourteen are all in `grtcompat.lib` and `grtcompatd.lib`, one member (`stdio_common.obj`).
- The four `_p` are said to be left out (`compat\stdio_common.cpp:28-30`, the commit message, the design log). The
  runtime has no positional engine, a cl object that calls `_printf_p` gets an honest unresolved external, and the
  omission is written down in three places. Accepted; it stays a known gap against the plan row's words "the other
  `__stdio_common_*` that the UCRT's inline wrappers call" (note N3).
- `<conio.h>`'s `__conio_common_*` are a different family and outside C20.

### printf side - correct, but for one case (change 3)

Measured against the UCRT, the same on both (69 lines, one program): `vsnprintf` with n 0, n 1 and a null buffer;
`_vsnprintf` with n 0, a null buffer, and a text of exactly n; `_vsnprintf_c` (neither option: -1 and a NUL);
`_vsnprintf_s` with count below, equal to and above the text, count 0, `_TRUNCATE` fitting and cutting; `sprintf_s`
exact; `%e %g`, `%S %ls %C` in a narrow format, `%I64d %Id %zu`, flags; a NUL inside the text, cut and uncut; an
unconvertible wide character (-1, as the UCRT); `printf`, `fprintf` to stderr, `printf_s`, `fprintf_s`, `_printf_l`
and their return values; `_scprintf`; `wprintf` with `%s %S %hs %ls %c %C %hc %lc` (the legacy meanings, the UCRT's
default), `fwprintf`, `wprintf_s`, `fwprintf_s`; `swprintf` with n 0, n 1, exact, one short, a null buffer;
`_snwprintf` null, n 0, exact; `vswprintf` over (-1); `_snwprintf_s` count 3, fitting, count 0, `_TRUNCATE`;
`swprintf_s` exact; a wide text of 305 and one of 302 with a NUL inside it (past `wideText`'s first 256);
`_scwprintf` of 600; `%hs` and `%hc` with a byte above 0x7F.

Invalid parameters, each a process of its own, the same on both (all end with exit code 0xC0000409 after the same
output, or survive alike): `sprintf_s` over (and exactly full), `_snprintf_s(b, 8, 8, ...)` over, `swprintf_s` over,
`_snwprintf_s(w, 8, 9, ...)` over, `sscanf(NULL, ...)`, `sscanf(s, NULL)`, `printf(NULL)`, `sprintf(NULL, ...)`,
`snprintf(NULL, 5, ...)`, `swprintf(NULL, 5, ...)`, `fprintf(NULL, ...)`, `fscanf(NULL, ...)`, `sprintf_s(b, 0, ...)`,
`printf("%n")`, `printf("%Z")`.

The one difference: `_vsnprintf_s(NULL, 0, 0, ...)` and `_vsnwprintf_s(NULL, 0, 0, ...)`. The UCRT allows exactly
this call and answers 0; grt ends the program (`stdio_common.cpp:277` and `:340`, `if (!format || !buf || n == 0)
__grt_fail_fast()`). Reproducer under change 3.

### scanf side - CHANGES REQUIRED (change 2)

The same on both: `sscanf_s` with `%s` fitting and exactly fitting, `%3s`, `%c` with size 1 and 4, `%3c` with size 3
and 8, `%[a-z]` fitting, a set with `]` first, two strings, `%*s`, `%n`, `%%`, empty and blank input, `%ls` and `%lc`
into wide, `%lld %hhd %hhu %hd`, `%lf %x %o`; `swscanf_s` `%s` and `%ls` fitting, `%hs` and `%S` into narrow, `%c`,
a set; `swscanf` `%s` and `%hs`; `_snscanf` with a count of 3, 100 and 0; `_snscanf_s`, `_snwscanf`, `_snwscanf_s`;
`sscanf` empty (EOF) and no match; `fscanf_s`, `fscanf`, `fwscanf`, `fwscanf_s` on a file, and end of file.

Different, every case where the field does not fit the size given (`sem2` output, UCRT line first):

```
ucrt: s over             0 [\x00ell########]      sscanf_s("hello 5", "%s %d", a, 5u, &i)
grt : s over             1 [hell\x00#######]
ucrt: 9s size4           0 [\x00el#########]      sscanf_s("hello 5", "%9s %d", a, 4u, &i)
grt : 9s size4           1 [hel\x00########]
ucrt: d s over d         1 [\x00e##########]      sscanf_s("7 hello 5", "%d %s %d", &j, a, 3u, &i)
grt : d s over d         2 [he\x00#########]
ucrt: 3c 2              -1 [\x00y##########]      sscanf_s("xyz", "%3c", a, 2u)
grt : 3c 2               1 [xy##########]
ucrt: set over           0 [\x00b##########]      sscanf_s("abc123", "%[a-z]%d", a, 3u, &i)
grt : set over           1 [ab\x00#########]
ucrt: ws over            0 [\x00el#########]      swscanf_s(L"hello 5", L"%s %d", w, 4u, &i)
grt : ws over            1 [hel\x00########]
ucrt: fscanf_s over      0 [\x00a##########]      fscanf_s(f, "%s", a, 3u) at " tail"
grt : fscanf_s over      1 [ta\x00#########]      (and the next fscanf then reads "il", not "l")
ucrt: s size1            0 [\x00###########]      sscanf_s("hello 5", "%s %d", a, 1u, &i)
grt : s size1            0 [############]
ucrt: S over             0 [\x00i##########]      sscanf_s("wide 3", "%S %d", w, 3u, &i)
grt : S over             0 [############]
```

The UCRT fails the conversion: the buffer is made empty, the scan ends, and the field is not counted. grt stores a cut
field, counts it, and goes on. A program that checks `sscanf_s(...) != 2` to catch an over-long field takes the error
branch on Microsoft's runtime and the success branch on grt, with cut data and the rest of the input out of step.
`stdio_common.cpp:25-27` does say that the field "is cut where the UCRT's would fail", so this was chosen and not
overlooked; but the package's aim is that a cl object "does there what it did on Microsoft's CRT", the commit message
and the design log list "the secure scanf's sizes" under "the options are the UCRT's as measured", and no test goes
near the case (`stdio.c:91` is `%3s` into sixteen bytes; `fscanf_s` there has no sized conversion at all).

### Linking cl objects that use the wide wrappers - CHANGES REQUIRED (change 1)

`stdio_common.cpp:7-11` and `widein.cpp:1-6` state the rule rightly: a cl object defines the wrappers itself as
COMDATs, so no library member that defines one of those names may be pulled into its link. `widein.cpp` applies the
rule to what `stdio_common.obj` reaches. It was not applied to what the *program* reaches: `grtc.lib`'s `wstdio.obj`
still defines, in one member, twelve of the wrapper names (`wprintf fwprintf swprintf vwprintf vfwprintf vswprintf
wscanf fwscanf swscanf vwscanf vfwscanf vswscanf`) together with nine names that are not inline in the UCRT (`fgetwc
fgetws fputwc fputws getwc getwchar putwc putwchar ungetwc`). So a link fails whenever a cl object uses any wide
wrapper and anything in the link needs another name of that member:

```
/* mixw.c - cl /nologo /c /O2 /W0 /GS- /Zl mixw.c */
#include <stdio.h>
#include <wchar.h>
int main(void) { wprintf(L"x %d\n", 1); fputws(L"hello\n", stdout); putwchar(L'!'); putwchar(L'\n'); return 0; }
```

```
link: wprintf already defined in ...\mixw-cl.obj; also in ...\lib\x86_64-windows\grtc.lib(wstdio.obj)
```

On Microsoft's CRT it links and prints three lines. The package's own scenario, a cpp11 main with a cl library, fails
the same way:

```
/* wlib.c - cl /c /O2 /W0 /GS- /Zl */               // wmain2.cpp - cpp11 -c -arch x86_64-windows -O2
#include <stdio.h>                                   #include <stdio.h>
#include <wchar.h>                                   #include <wchar.h>
void clSays(int n) { wprintf(L"cl says %d\n", n); }  extern "C" void clSays(int n);
                                                     int main() { fwprintf(stdout, L"main says %d\n", 1); clSays(3); return 0; }
```

```
link: wprintf already defined in wlib.obj; also in ...\grtc.lib(wstdio.obj)
```

(the same with `fputws(L"...", stdout)` in main). Here cpp11's `fwprintf` pulls `wstdio.obj`, whose `wprintf` meets
cl's. It links only when main happens to call nothing of `wstdio.obj` but names the cl object also defines (a main
calling `wprintf` itself links, and runs through cl's wrapper).

The narrow family does not have the fault: `printf`, `fprintf`, `sprintf`, `snprintf`, `_snprintf`, `vsnprintf`,
`sscanf`, `fscanf` and the rest are one name to a member (checked over `grtc.lib`'s whole first linker member: the
only member that holds a wrapper name beside another public non-COMDAT name is `wstdio.obj`). A cl object with
`printf`, `puts`, `fputs`, `sprintf`, `sscanf`, `putchar`, `perror`, `tmpfile`, `fscanf`, `getc` links and prints
Microsoft's output; so do two cl objects that both define `printf`, and a cpp11 main using `printf`, `fprintf` and
`wprintf` beside a cl object using `printf` and `wprintf`.

The move itself (`narrowFormat` to `grt::narrowScanFormat`, `__grt_get_wide` and `__grt_unget_wide` to
`c\widein.cpp`) is a faithful one: the bodies are byte for byte those removed from `wstdio.cpp`, `textMode` is
duplicated as a file-local function in both, `StreamWin.h:49-51` declares the format function, and `wide\wide.cpp`'s
probe (-O2, -O0, Debug) still prints the UCRT's transcript.

### catalogue.json and CatalogueCheck's kind `abi` - APPROVED

- Fourteen entries, kind `abi`, library `grtcompat`, `"headers": []`, `"shalimar": null`, tms6747 `none` with its
  reason; parameters match the SDK's declarations.
- `Toolchain.targets:821`: `if (kind == "entry" || kind == "abi") continue;` comes after the test that the library
  defines the link name, so an `abi` entry is still held to its library and only excused its header. The rebuild's
  check passes with the fourteen in it.
- `completeness.ps1` references every done name that is not an `entry`, so the fourteen are linked by it: 362 names
  linked (348 before), 4 entries started.
- Shalimar's reader of the catalogue is unharmed: `tests\shalimar\access.ps1`, 76 passed, 0 failed.
- `Runtime_Design.md` 9.4 and 14.2, which CatalogueCheck's comment cites, do not yet know the kind (note N5).

### `__CxxFrameHandler3` / Q13 - APPROVED

- `grtcxx.lib` defines `__CxxFrameHandler3`, `_CxxThrowException` and `__std_terminate`; not `__CxxFrameHandler4`.
- `ehlib-cl.obj` (cl `/d2FH4-`) has `__CxxFrameHandler3` and `_CxxThrowException` undefined; `eh-O0` and `eh-O2`
  throw a class, a derived class and an int each way, catch by class, by base and by `catch (...)` with a rethrow,
  and run the destructors on the way, as cl's own build prints it.
- The same `ehlib.cpp` built without `/d2FH4-` gives `link: unresolved external symbol: __CxxFrameHandler4`, which is
  what the Help's line (WP5.4) has to explain. No `__CxxFrameHandler4` was added, as Q13 decided. The Help was rightly
  left alone.

### The test `tests\clobjects\` - CHANGES REQUIRED (change 4)

What it proves, it proves soundly: nine runs, each output and exit code compared byte for byte with cl's build on
Microsoft's CRT; 9 of 9 here, before and after rebuilding grt. `lib.cpp`, `main.cpp` and `x.h` are the audit's
fixture but for the comment lines at the top (diffed). `stdio.c` built with `/GS` on also links and prints the same;
`stdio-cl.obj`, `options-cl.obj` and the two cxxabi objects also link and print the same on the Debug libraries.

`-Rebuild`, run in a copy of the folder: the four `.expected` came out identical to the committed ones, and 9 of 9
passed on the rebuilt objects. The rebuilt `.obj` files are not byte-identical to the committed ones (each 8 bytes
shorter here): cl writes the object's full path and a time stamp into it. The committed objects carry
`D:\gra\Claude Test\GRIDE3-wp211\toolchain\Windows\RT\tests\clobjects\<name>.obj`. So a `-Rebuild` always shows five
modified binaries in git; that is cl's nature and worth one line in the script's header (note N6).

What it claims and does not prove:

- "every stdio wrapper" (commit message, design log): `stdio-cl.obj` and `options-cl.obj` between them call eleven of
  the fourteen. `__stdio_common_vfprintf_s`, `__stdio_common_vfwprintf_s` and `__stdio_common_vfwscanf` are called by
  no committed object (dumpbin `/symbols`). My probes called them (`printf_s`, `fprintf_s`, `wprintf_s`, `fwprintf_s`,
  `fwscanf`, `fwscanf_s`) and they answer as the UCRT.
- The sized `delete[]`: no committed object references `??_V@YAXPEAX_K@Z`.
- No run mixes a wide wrapper with another wide function, which is how change 1 went unseen.
- The secure scanf is tried only where everything fits.
- The `_s` forms' fast fail is described (`stdio_common.cpp:21`) and not run.

### Version, MANIFEST, design log - APPROVED WITH NOTES

- `c\version.cpp:16` and `MANIFEST.md:66` say grt 1.3; the built `grtc.lib` carries the string. No other file that a
  package may edit still says 1.2 (the Diagrams and the Help's table move at Setup time, plan line 20).
- The design log has its row in chapter 8's table (`GRIDE_Design_and_Development.html:912`), accurate but for
  "the options are the UCRT's as measured ... the secure scanf's sizes" (change 2) and "every wrapper of stdio.c"
  (change 4).
- `version.cpp`'s history goes 1.0, 1.1, 1.3; 1.2 never had its line. Not this package's doing.

### Line endings - APPROVED

`git ls-files --eol` over the 32 files: every text file `i/lf w/crlf`, the five objects `-text`; none mixed.
`git diff --check` reports only trailing whitespace at `tests\clobjects\main.cpp:10`, which is the audit's fixture
as it was.

## Required changes

1. **Split `c\wstdio.cpp` so that no library member defines a UCRT inline-wrapper name beside any other public
   name.** The twelve wide wrapper names (`wprintf fwprintf swprintf vwprintf vfwprintf vswprintf wscanf fwscanf
   swscanf vwscanf vfwscanf vswscanf`) go one to a member, as the narrow family already is; `fgetwc fgetws fputwc
   fputws getwc getwchar putwc putwchar ungetwc` stay out of those members. Then `mixw.c` above, and `wmain2.cpp` with
   `wlib.c`, must link and print Microsoft's output; both belong in `clobjects.ps1`. A check that keeps the rule
   (no member of `grtc.lib` holds one of the wrapper names with another public name) would stop it coming back.
2. **The secure scanf's sizes as the UCRT has them.** When a `%s`, `%[`, `%c` or their wide forms does not fit the
   size given (and when the size is 1 or 0 for a string), the conversion fails: the buffer's first element is made 0,
   the scan ends there, and the field is not counted (the nine cases listed above are the measure; `%3c` with size 2
   answers -1 when nothing was converted before it). If cutting is to stay instead, that is a departure from
   Microsoft's behaviour for the owner to decide, and the design log and the commit's words "as measured" must then
   say so. Either way `stdio.c` gets the cases.
3. **`__stdio_common_vsnprintf_s` and `__stdio_common_vsnwprintf_s` with a null buffer, a size of 0 and a count of 0
   answer 0**, as the UCRT's do, and do not end the program (`stdio_common.cpp:277`, `:340`):
   ```
   #include <stdio.h>
   #include <stdarg.h>
   static int n(char *b, size_t s, size_t c, const char *f, ...) { va_list a; int r; va_start(a, f); r = _vsnprintf_s(b, s, c, f, a); va_end(a); return r; }
   int main(void) { printf("%d\n", n(NULL, 0, 0, "%s", "abc")); return 0; }
   ```
   UCRT: `0`, exit 0. grt: no output, exit 0xC0000409. The wide form the same.
4. **The test covers what the commit says it covers:** calls that reach `__stdio_common_vfprintf_s`,
   `__stdio_common_vfwprintf_s` and `__stdio_common_vfwscanf` (`printf_s`, `fwprintf_s`, `fwscanf` will do); a cl
   object that references `??_V@YAXPEAX_K@Z`; the runs of change 1; the cases of change 2. A run of the `_s` forms'
   fast fail (a child process, exit code compared) would be welcome and is not required.

## Notes (nothing to do in this package unless said)

- **N1. cl's `delete[]` of objects with destructors does not link.** `A *a = new A[3]; delete[] a;` with a class that
  has a constructor and a destructor, built `cl /c /O2 /EHsc /GS- /Zl /d2FH4-`, leaves `??_L@YAXPEAX_K1P6AX0@Z2@Z`
  and `??_M@YAXPEAX_K1P6AX0@Z@Z` (the vector constructor and destructor iterators) unresolved against grt. cl calls
  the sized `delete[]` only from a vector deleting destructor, which calls `??_M` first; for a type without a
  destructor it calls the unsized form. So the array form C20 asked for is there and right, but code cl generates
  cannot reach it until grt has the two iterators. C20 did not list them; this is a new item for the plan, small.
- **N2. scanf does not read `%I64d`, `%I32d`, `%Id`** (answers 0 fields; the UCRT 1), narrow and wide, secure or not.
  It is the runtime's scanner, the same from a cpp11 program (`sscanf("99", "%I64d", &a)` answers 0 there too), so
  not this package's fault; but old Microsoft code is where `%I64d` lives, and cl objects are now its way in.
  `secureFormat` already steps over `I64` and `I32` (`stdio_common.cpp:113`), which reads as if they worked. printf's
  `%I64d` and `%Id` are right.
- **N3. Not given, and said so:** the four `_p` forms, the ISO wide specifiers, the locale argument. Also not given
  and not said: `_set_invalid_parameter_handler` is not in grt, so a cl object that installs a handler to survive a
  `_s` overflow does not link; the fast fail is the only behaviour there is.
- **N4.** `stdio_common.cpp:204`: when `limited`'s malloc fails the scan reads the string past `count`. Failing the
  scan (EOF) would be the safer answer.
- **N5. `docs\Runtime_Design.md` is behind** and is WP5.1's file: 13.4 ("Libraries built by cl", line 874) says
  grtcompat supplies `__CxxFrameHandler4`, which it does not and by Q13 will not; 13.4 is also where `/d2FH4-`,
  `/GS- /Zl` and the `__stdio_common_*` belong; 9.4 and 14.2 do not know the catalogue's kind `abi`; 8.1 has said
  since before this package that grt has the sized `delete`.
- **N6.** The committed objects hold the worktree's path, and `-Rebuild` changes all five every time (path, time
  stamp). A line in `clobjects.ps1`'s header saying so saves the next reader a diff.
- **N7.** `clobjects.ps1` links the Release libraries only; the Debug ones pass by hand (above).

## Tests run, and what passed

| Test | Result |
|---|---|
| `tests\completeness.ps1` | 362 names linked of 362; 4 entries started of 4 |
| `tests\clobjects\clobjects.ps1` | 9 of 9 (also after rebuilding grt; also with `-Rebuild` in a copy) |
| `tests\review\review.ps1` | 30 of 30 |
| `tests\probe.ps1`, -O2 and -O0, grt and Microsoft's CRT: `printf\printf.cpp`, `wide\wide.cpp`, `strings\strings.c`, `msnames\` (msstrings, msfiles, msheap, msprocess, msalloca .c and .cpp), `names\` (names, divide, exitnow, quickexit), `exceptions\rethrow.cpp`, `sort\sort.c`, `perthread\perthread.cpp`, `signals\` (signals, default, badsignal, divide, fault) | all the same as their transcripts |
| `tests\probe.ps1 -DebugRuntime`: printf, wide, strings | the same |
| `tests\start\start.ps1` | 36 of 36 as Microsoft's link.exe |
| `tests\filing\filing.ps1`, `tests\threads\threads.ps1`, `tests\debug\debug.ps1` | pass |
| `tests\math99\math99.ps1` | grt: every line passes |
| `tests\shalimar\access.ps1` | 76 passed, 0 failed |
| grt rebuilt (`grt.vcxproj`, Release x64) | no error or warning; CatalogueCheck: 373 entries, each defined and declared |
| Not run | `tests\utf8\`, `signals\ctrlc` (need a console of their own); `tests\conformance.ps1` |

**Overall verdict: CHANGES REQUIRED.** The sized deletes, the catalogue, Q13 and the printf side are sound and need
nothing but change 3. The package cannot be approved while a cl object that prints wide text beside any other wide
I/O fails to link (change 1), and while the secure scanf answers differently from the UCRT in the one case it exists
for (change 2).

## Corrections

Made by the reviewer, at the coordinator's word, as one further commit on `fix/grt-cl-objects` after `741f979`.
grt stays 1.3. The verdict above is on `741f979` as it stood; this section says what the second commit changes.

**A correction to this review first.** "The narrow family does not have the fault" (under change 1) was wrong in one
member: `c\vscanf.cpp` defined `vscanf`, `vfscanf` and `vsscanf` together. My check listed only members that held a
wrapper name beside a name that is not one, and so passed a member holding three wrapper names. A cpp11 main calling
`vfscanf` beside a cl object that uses `vsscanf` got `link: vsscanf already defined in widelib-cl.obj; also in
grtc.lib(vscanf.obj)`. It is mended with change 1.

1. **Change 1 - a member to a name.** `c\wstdio.cpp` keeps the nine character functions. The twelve names of the wide
   printf and scanf families are twelve files: `c\wprintf.cpp`, `fwprintf.cpp`, `swprintf.cpp`, `vwprintf.cpp`,
   `vfwprintf.cpp`, `vswprintf.cpp`, `wscanf.cpp`, `fwscanf.cpp`, `swscanf.cpp`, `vwscanf.cpp`, `vfwscanf.cpp`,
   `vswscanf.cpp`; none calls another by its public name. The scanf six go through `grt::wideScan` (two overloads,
   `c\widein.cpp`, declared in `c\StreamWin.h`). `c\vscanf.cpp` is split the same way into `vscanf.cpp`, `vfscanf.cpp`
   and `vsscanf.cpp` (`rts6x-c.sources`' comment follows). `clobjects.ps1` gained a check, `members`, that reads the
   first linker member of `grtc.lib` and `grtcd.lib` and fails if a member holding one of the 28 names holds another C
   name; it was seen to fail when `fputws` was put in its list.
2. **Change 2 - the secure scanf as the UCRT's.** `compat\stdio_common.cpp`: `secureFormat`, which cut the field, is
   replaced by `SecureScan`. Conversions that cannot overrun are scanned together as before; a `%s`, `%c` or `%[`
   that could is scanned alone, in place, to what fits, and the next character says whether the field went on. If it
   did: the buffer's first character is 0 (what was stored after it stays, and the place of the NUL is put back as it
   was), that character is read, the scan ends, the field is not counted, and the answer is the count so far, or EOF
   when that is 0 and the input is at its end. A string of size 1 only empties its buffer. `%S` and `%C` in a narrow
   format are now read as wide (the scanner has no `S`). The comment at the top says this instead of "is cut".
   All nine cases listed above are in `stdio.c` (its `secure()`), with others beside them, and print the UCRT's lines.
3. **Change 3.** `__stdio_common_vsnprintf_s` and `__stdio_common_vsnwprintf_s` with no buffer, a size of 0 and a
   count of 0 answer 0. In `stdio.c`.
4. **Change 4 - the test.** `stdio.c` now also calls `printf_s`, `fprintf_s`, `wprintf_s`, `fwprintf_s`, `fwscanf` and
   `fwscanf_s`, so `stdio-cl.obj` reaches all fourteen functions, and `fputws`, `putwchar` and `fputwc` beside the
   wide wrappers. New: `delete.cpp` (cl's, references `??3@YAXPEAX_K@Z` and `??_V@YAXPEAX_K@Z`), and `widelib.c`
   (cl's) with `widemain.cpp` (cpp11's, -O0 and -O2). The objects and every `.expected` come from
   `clobjects.ps1 -Rebuild`; all seven objects were rebuilt, so the five that were there changed too (N6, now said in
   the script's header). `-Rebuild` writes the `.expected` files with CRLF.
- **N4.** `limited` answers null when there is no memory for its copy, and the scan then answers EOF.
- The design log's row says the above. `catalogue.json` needed nothing: its fourteen entries still hold.
- N1, N2, N3, N5 and N7 are left as notes.

Results on the libraries built from the second commit:

| Test | Result |
|---|---|
| grt built (`grt.vcxproj`, Release x64) | no error or warning; CatalogueCheck: 373 entries, each defined and declared |
| `tests\clobjects\clobjects.ps1` | 13 of 13: twelve runs as cl's on Microsoft's CRT, and the members |
| `tests\completeness.ps1` | 362 names linked of 362; 4 entries started of 4 |
| `tests\review\review.ps1` | 30 of 30 |
| `tests\probe.ps1` -O2 and -O0: printf, wide, strings, msstrings, msfiles, msheap, msprocess, msalloca (.c, .cpp) | each the same as its transcript, on grt and on Microsoft's CRT |
| `tests\probe.ps1 -DebugRuntime`: printf, wide, strings | the same |
| `tests\shalimar\access.ps1` | 76 passed, 0 failed |
