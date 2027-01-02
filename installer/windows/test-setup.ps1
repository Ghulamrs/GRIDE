# test-setup.ps1 - the Setup's health, per user (MSIINSTALLPERUSER=1, no elevation), once for each
# choice: msiexec /i with IDE=Black, IDE=Grey or IDE=White, then the chosen folder holds GRIDE.exe and
# the ten programs and the other two folders are absent, the Start menu shortcut and the registry values are there,
# GRIDE.exe starts and answers and cpp11 runs; the tree of headers and libraries (docs\Runtime_Design.md 5.3) is
# there folder by folder; GRIDE's runtime for Windows is in lib\x86_64-windows and a C program
# built and linked with it alone runs, and the programs need no VC++ runtime DLL; a deleted program comes back
# with msiexec /fa; msiexec /x takes the folder, the shortcut and the registry values away again - and, since
# 2026-11-11, everything else of GRIDE's: what was written in the install folder after it, %APPDATA%\GRIDE,
# %USERPROFILE%\GRIDE 1.0, %USERPROFILE%\.gride\state.json (1.6.2) and GRIDE's files in %TEMP%. So it removes this user's GRIDE settings: on a machine
# whose own GRIDE builds use %APPDATA%\GRIDE, keep a copy of it first.
# Run it from a shell of the user's own, not from inside a packaged (MSIX) app such as the Claude desktop app:
# Windows sends such an app's - and its children's - writes to %APPDATA% to the package's own store, which an
# uninstall (rightly) never sees, and the %APPDATA% checks would then fail.
#
#   test-setup.ps1 [-Msi <GRIDE-Setup-ver.msi>] [-Choices Black,Grey,White] [-Cpp11Version 1.46]
# Without -Cpp11Version the version expected is the one the sources say (C++Optimize\src\Version.h's CXX1_VERSION).
param([string]$Msi = "", [string[]]$Choices = @("Black", "Grey", "White"), [string]$Cpp11Version = "")
$ErrorActionPreference = "Stop"
. (Join-Path $PSScriptRoot "Msi-Com.ps1")
$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
if (-not $Cpp11Version) {
  $m = Select-String -Path (Join-Path $root "toolchain\Compilers\C++Optimize\src\Version.h") -Pattern '#define\s+CXX1_VERSION\s+"([^"]+)"' | Select-Object -First 1
  if (-not $m) { throw "no CXX1_VERSION in C++Optimize\src\Version.h - pass -Cpp11Version" }
  $Cpp11Version = $m.Matches[0].Groups[1].Value
}
if (-not $Msi) { $Msi = Get-ChildItem (Join-Path $root "installer\dist") -Filter "GRIDE-Setup-*.msi" | Sort-Object LastWriteTime | Select-Object -Last 1 -ExpandProperty FullName }
$logs = Join-Path (Split-Path $Msi) "logs"; New-Item -ItemType Directory -Force $logs | Out-Null
# the package's own name, version, publisher and ProductCode, as Programs and Features shows them
$inst = New-MsiInstaller
$mdb = Open-MsiDatabase $inst $Msi 0
$prop = @{}; foreach ($r in @(Read-MsiRows $mdb "SELECT ``Property``, ``Value`` FROM ``Property``")) { $prop[$r[0]] = $r[1] }
$mdb = $null; [GC]::Collect(); [GC]::WaitForPendingFinalizers()
$regKey = "HKCU:\Software\$($prop.Manufacturer)\$($prop.ProductName)"
Add-Type @'
using System; using System.Runtime.InteropServices;
public static class SetupWin {
  [DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr SendMessageTimeout(IntPtr h, uint m, IntPtr w, IntPtr l, uint f, uint t, out IntPtr r);
  [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
}
'@
$script:fail = 0
function Check([bool]$ok, [string]$what) { if ($ok) { "  ok    $what" } else { "  FAIL  $what"; $script:fail++ } }
# the DLLs a program imports, read from its PE import directory
function Get-Imports([string]$exe) {
  $b = [IO.File]::ReadAllBytes($exe)
  $pe = [BitConverter]::ToInt32($b, 0x3c); $nsec = [BitConverter]::ToUInt16($b, $pe + 6)
  $optSize = [BitConverter]::ToUInt16($b, $pe + 20); $opt = $pe + 24
  $imp = [BitConverter]::ToUInt32($b, $opt + 120)
  $secs = @(for ($i = 0; $i -lt $nsec; $i++) { $s = $opt + $optSize + 40 * $i
    , @([BitConverter]::ToUInt32($b, $s + 12), [Math]::Max([BitConverter]::ToUInt32($b, $s + 8), [BitConverter]::ToUInt32($b, $s + 16)), [BitConverter]::ToUInt32($b, $s + 20)) })
  $off = { param($rva) foreach ($s in $secs) { if ($rva -ge $s[0] -and $rva -lt $s[0] + $s[1]) { return [int]($rva - $s[0] + $s[2]) } } }
  $p = & $off $imp
  while (($n = [BitConverter]::ToUInt32($b, $p + 12)) -ne 0) {
    $o = & $off $n; $e = $o; while ($b[$e] -ne 0) { $e++ }
    [Text.Encoding]::ASCII.GetString($b, $o, $e - $o)
    $p += 20
  }
}
function Msiexec([string[]]$a, [string]$log) {
  $p = Start-Process msiexec.exe -ArgumentList ($a + @("/l*v", "`"$logs\$log`"")) -Wait -PassThru
  $p.ExitCode
}
$base = Join-Path $env:LOCALAPPDATA "Programs\GRIDE"
$menu = Join-Path $env:APPDATA "Microsoft\Windows\Start Menu\Programs\GRIDE"
$folders = @{ Black = "Black"; Grey = "Grey"; White = "White" }
# the examples: the user's Documents\GRIDE\Examples since Setup 1.10.0, whichever outlook is installed
$ex = Join-Path ([Environment]::GetFolderPath('MyDocuments')) "GRIDE\Examples"
$links = @{ Black = "GRIDE.lnk"; Grey = "GRIDE.lnk"; White = "GRIDE.lnk" }
"Setup: $Msi ($($prop.ProductName), $($prop.Manufacturer), $($prop.ProductCode))"
foreach ($c in $Choices) {
  $others = @("Black", "Grey", "White" | Where-Object { $_ -ne $c })
  "== $c ($($folders[$c]))"
  $rc = Msiexec @("/i", "`"$Msi`"", "/qn", "MSIINSTALLPERUSER=1", "IDE=$c") "install-$c.log"
  Check ($rc -eq 0) "msiexec /i IDE=$c -> $rc"
  $dir = Join-Path $base $folders[$c]
  Check (Test-Path "$dir\GRIDE.exe") "$dir\GRIDE.exe"
  $missing = @("c90", "cpp11", "shalimar", "sx", "c2s", "masm", "link", "asm6x", "lnk6x", "ar6x", "sim6747", "vm6747", "gride-dbg" | Where-Object { -not (Test-Path "$dir\$_.exe") })
  Check ($missing.Count -eq 0) "the eleven programs and gride-dbg beside it$(if ($missing) { ' - missing: ' + ($missing -join ', ') })"
  Check ((Test-Path "$ex\projects") -and -not (Test-Path "$dir\examples")) "the examples in $ex, and none beside GRIDE.exe"
  # Black and Grey read toolchain.json, White the settings.json it ships beside it; all three install the one
  # examples folder - cppparse's .pro (the one GRIDE format), the projects, the programs
  if ($c -eq "White") { Check (Test-Path "$dir\settings.json") "settings.json" }
  Check (Test-Path "$dir\toolchain.json") "toolchain.json"
  # the compatibility rules the block reads from beside it (compile 1.20)
  Check (Test-Path "$dir\compatibility.json") "compatibility.json"
  # the block, compile.dll, plans Black's builds since Setup 1.7.0 (common\Common_Compilation_Design.md, step 3),
  # Grey's since 1.8.0 and White's since 1.9.0: the DLL and its front end beside GRIDE.exe, the two of one release,
  # and a dry run that names every command
  if ($c -in "Black", "Grey", "White") {
    Check ((Test-Path "$dir\compile.dll") -and (Test-Path "$dir\gride-plan.exe")) "compile.dll and gride-plan.exe beside it"
    $said = @(& "$dir\gride-plan.exe" --version 2>&1)
    Check ($said.Count -ge 3 -and $said[0] -match '^gride-plan \d+\.\d+ - ' -and $said[2] -match '^compile \d+\.\d+ - ') "gride-plan --version names itself and the block -> $($said[0]) / $($said[2])"
    $dry = @(& "$dir\gride-plan.exe" "$ex\projects\c-bank\c-bank.pro" -no-settings -dry 2>&1)
    $commands = @($dry | Where-Object { $_ -match '^\s+"?[^"]*\\(c90|masm|link)\.exe"? ' })
    Check ($LASTEXITCODE -eq 0 -and "$($dry[0])" -match '^DRY RUN ONLY' -and $commands.Count -eq 5) "a dry run of c-bank: DRY RUN ONLY, two compiles, two assembles and a link -> $($commands.Count) commands"
    Check (-not (Test-Path "$ex\projects\c-bank\obj")) "and the dry run wrote nothing"
    # the installed parts go together, by the two files as they were installed: a file that does not read, or a
    # folder whose tools say no version, is NOT CHECKED: and exit code 1 (compile 1.20)
    $compat = @(& "$dir\gride-plan.exe" -compat 2>&1 | ForEach-Object { "$_" })
    $wrong = @($compat | Where-Object { $_ -like 'NOT COMPATIBLE:*' -or $_ -like 'NOT CHECKED:*' })
    Check ($LASTEXITCODE -eq 0 -and $wrong.Count -eq 0 -and "$($compat[-1])" -like 'compatible:*') "gride-plan -compat: the installed tools and libraries go together$(if ($wrong) { ' - ' + ($wrong -join '; ') })"
  }
  $cp = "$ex\projects\cppparse"
  # cppparse 6.1.69 in Asghar's layout (2026-12-30): its .pro, the inputs the .pro names (sample.cpp, selfhost.txt,
  # selfhost.ps1), the program's sources - the ten folders the .pro builds, a source of each named here - with its
  # Visual Studio solution and project, the one example of a .sln the outlooks open; what it needs to compile itself -
  # its own C++ library (include\, platform\, libcpp\, runtime\); and linux-notes.md - and nothing beside them: no test
  # scripts beyond selfhost.ps1 (sandbox\, gone since Setup 1.10.41), no other folder - and nothing a build left (out\)
  $whole = @("cppparse.pro", "cppparse.sln", "cppparse\cppparse.vcxproj", "cppparse\cppparse.vcxproj.filters", "sample.cpp", "selfhost.txt", "selfhost.ps1", "linux-notes.md",
             "cppparse\driver\main.cpp", "cppparse\common\PathUtil.cpp", "cppparse\frontend\Sema.cpp", "cppparse\middle\IrGen.cpp",
             "cppparse\backend\X86.cpp", "cppparse\eh\EhTable.cpp", "cppparse\cv\CvModule.cpp", "cppparse\target\TargetTls.cpp", "cppparse\analyzer\CodeBase.cpp",
             "cppparse\analyzer\CodeBase.hpp", "cppparse\analyzer\report\Report.cpp",
             "include\vector", "include\exception", "include\stdio.h", "platform\windows.h", "platform\sys\stat.h", "libcpp\iostream.cpp", "runtime\cppparse_rt.cpp")
  $gone = @($whole | Where-Object { -not (Test-Path "$cp\$_") })
  Check ($gone.Count -eq 0) "examples\projects\cppparse: its .pro, its solution, its inputs, the sources of its ten groups and its own library$(if ($gone) { ' - missing: ' + ($gone -join ', ') })"
  $cpDirs = @("cppparse", "cppparse\analyzer", "cppparse\analyzer\report", "cppparse\backend", "cppparse\common", "cppparse\cv", "cppparse\driver", "cppparse\eh",
              "cppparse\frontend", "cppparse\middle", "cppparse\target", "include", "platform", "platform\sys", "libcpp", "runtime")
  $more = @(Get-ChildItem -LiteralPath $cp -Recurse -Force -ErrorAction SilentlyContinue | ForEach-Object { $_.FullName.Substring($cp.Length + 1) } |
            Where-Object { $_ -notin $cpDirs -and $_ -notin "cppparse.pro", "cppparse.sln", "cppparse\cppparse.vcxproj", "cppparse\cppparse.vcxproj.filters", "sample.cpp", "selfhost.txt", "selfhost.ps1", "linux-notes.md" -and
                           $_ -notmatch '^cppparse\\([a-z]+\\)+\w+\.(cpp|hpp)$' -and $_ -notmatch '^include\\[\w.]+$' -and $_ -notmatch '^platform\\(sys\\)?\w+\.h$' -and $_ -notmatch '^(libcpp|runtime)\\\w+\.cpp$' })
  Check ($more.Count -eq 0) "examples\projects\cppparse: nothing but the program, its library, its inputs and its solution - no other folder, no sandbox, no build's out$(if ($more) { ' - there: ' + (($more | Select-Object -First 5) -join ', ') })"
  # 30 .pro projects - the first set, cppparse, the two C6747 timers and c6747-int3mb (in the tree since 2026-12-22; 22
  # before it, since Setup 1.10.41), the showcase's 3, the classic
  # Shalimar 6, the workspace ws-signal's 7 (Setup 1.10.47: six and the prebuilt scale's) - and the 5 CCS projects
  # (MathLib, a C6747 library, since 2026-12-17); the 11 single-file programs; the one toolchain demo
  Check ((Get-ChildItem "$ex\projects" -Recurse -Filter *.pro -ErrorAction SilentlyContinue).Count -eq 30) "examples\projects: 30 .pro projects"
  Check ((Test-Path "$ex\projects\ws-signal\Signal.grws") -and (Test-Path "$ex\projects\ws-signal\prebuilt\scale\lib\Win\scale.lib") -and (Test-Path "$ex\projects\ws-signal\prebuilt\scale\lib\C6747\scale.lib")) "the workspace ws-signal, with its two prebuilt scale.lib"
  Check ((Get-ChildItem "$ex\projects\ccs" -Recurse -Filter .project -Force -ErrorAction SilentlyContinue).Count -eq 5) "examples\projects\ccs: the 5 CCS projects"
  Check ((Test-Path "$ex\projects\showcase\solve3-cpp11\solve3-cpp11.pro") -and (Test-Path "$ex\projects\shalimar-classic\factorial\factorial.pro")) "the showcase and the classic Shalimar set"
  Check ((Get-ChildItem "$ex\programs" -File -ErrorAction SilentlyContinue).Count -eq 11) "examples\programs: 11 programs"
  Check ((Test-Path "$ex\toolchain-demo\demo.ps1") -and -not (Test-Path "$ex\toolchain-demo\out")) "examples\toolchain-demo, without a run's output"
  # GRIDE adds its runtime for Windows to the 8: five layered libraries, their kernel32.lib and the Shalimar
  # runtime over them - in the three outlooks since 2026-10-26 (Black's alone before) - and since 2026-10-30
  # the five layers' Debug variants a Debug link takes (grtstartd ... grtwind)
  $libs = 21
  Check ((Get-ChildItem "$dir\lib" -Recurse -Filter *.lib -ErrorAction SilentlyContinue).Count -eq $libs) "the $libs runtime libraries under lib\"
  $win = "$dir\lib\x86_64-windows"
  $grt = @("grtstart.lib", "grtcompat.lib", "grtcxx.lib", "grtc.lib", "grtwin.lib", "grtstartd.lib", "grtcompatd.lib", "grtcxxd.lib", "grtcd.lib", "grtwind.lib",
           "kernel32.lib", "shmrt.lib", "shmrtd.lib", "msvc\shmrt.lib", "msvc\shmrtd.lib" | Where-Object { -not (Test-Path "$win\$_") })
  Check ($grt.Count -eq 0) "lib\x86_64-windows: GRIDE's runtime (grtstart, grtcompat, grtcxx, grtc, grtwin and their Debug variants, kernel32.lib) and the Shalimar runtime over it and over Microsoft's (msvc\)$(if ($grt) { ' - missing: ' + ($grt -join ', ') })"
  $c6x = @("rts6x.lib", "rts6xd.lib", "printf6x.lib", "printf6xd.lib", "shmrt6x.lib", "shmrt6xd.lib", "shmrt\Runtime.s", "shmrt-debug\Debug.s" | Where-Object { -not (Test-Path "$dir\lib\tms6747\$_") })
  Check ($c6x.Count -eq 0) "lib\tms6747: RTS6x, printf6x and the Shalimar runtime, with its assembly in shmrt and shmrt-debug$(if ($c6x) { ' - missing: ' + ($c6x -join ', ') })"
  # the headers: one C set for c90 and cpp11 (include\c, with sys\), cpp11's C++ headers (include\c++), Windows' and
  # POSIX's (include\win) - and, for one release, the earlier lib\*.h and include\* an earlier installation's tools read
  $hc = @(Get-ChildItem "$dir\include\c" -Filter *.h -ErrorAction SilentlyContinue).Count
  $hs = @(Get-ChildItem "$dir\include\c\sys" -Filter *.h -ErrorAction SilentlyContinue).Count
  $hx = @(Get-ChildItem "$dir\include\c++" -File -ErrorAction SilentlyContinue).Count
  $hw = @(Get-ChildItem "$dir\include\win" -Filter *.h -ErrorAction SilentlyContinue).Count
  # include\win: windows.h, and since the runtimes review's names (2026-11-10) direct.h, fcntl.h, io.h, malloc.h, process.h
  Check ($hc -eq 23 -and $hs -eq 2 -and $hx -ge 80 -and $hw -eq 6 -and (Test-Path "$dir\include\c++\cstddef")) "include\c: $hc C headers and sys\: $hs; include\c++: $hx; include\win: $hw"
  Check ((Test-Path "$dir\lib\stddef.h") -and (Test-Path "$dir\include\cstddef") -and (Test-Path "$dir\include\stddef.h")) "the earlier header folders, for one release: lib\*.h and include\*"
  Check (@(Get-ChildItem "$dir\share\ccs" -Filter *.tsv -ErrorAction SilentlyContinue).Count -eq 2) "share\ccs: TI's two CCS option tables"
  $list = (& "$dir\link.exe" /LIB /LIST "$win\grtstart.lib" 2>&1) + (& "$dir\link.exe" /LIB /LIST "$win\kernel32.lib" 2>&1)
  Check (($list -match '^\s+mainCRTStartup$').Count -eq 1 -and ($list -match '^\s+__imp_ExitProcess$').Count -eq 1) "link /LIB /LIST: grtstart.lib defines mainCRTStartup, kernel32.lib imports ExitProcess"
  # a C program built by the installed toolchain and linked with GRIDE's runtime alone: no LIB, no INCLUDE
  $t = Join-Path $logs "grt-$c"; if (Test-Path $t) { Remove-Item $t -Recurse -Force }; New-Item -ItemType Directory $t | Out-Null
  [IO.File]::WriteAllText("$t\hello.c", "#include <stdio.h>`nint main(void) { printf(""hello from %s\n"", ""GRIDE's runtime""); return 7; }`n")
  $savedLib = $env:LIB; $savedInc = $env:INCLUDE; $env:LIB = ""; $env:INCLUDE = ""
  & "$dir\c90.exe" -S "$t\hello.c" -o "$t\hello.s" -arch x86_64-windows -O2 -masm=masm -nologo 2>&1 | Out-Null
  & "$dir\masm.exe" -t x64 "$t\hello.s" -o "$t\hello.obj" 2>&1 | Out-Null
  & "$dir\link.exe" /nologo /subsystem:console "/out:$t\hello.exe" "$t\hello.obj" "$win\grtstart.lib" "$win\grtcompat.lib" "$win\grtcxx.lib" "$win\grtc.lib" "$win\grtwin.lib" "$win\kernel32.lib" 2>&1 | Out-Null
  $env:LIB = $savedLib; $env:INCLUDE = $savedInc
  $said = if (Test-Path "$t\hello.exe") { & "$t\hello.exe" } else { "" }
  $imports = if (Test-Path "$t\hello.exe") { @(Get-Imports "$t\hello.exe") } else { @() }
  Check ("$said" -eq "hello from GRIDE's runtime" -and $LASTEXITCODE -eq 7 -and ($imports -join ',') -eq "KERNEL32.dll") "a C program linked with GRIDE's runtime alone runs: '$said', exit $LASTEXITCODE, imports $($imports -join ', ')"
  # the programs carry the static VC++ runtime: only GRIDE.exe (C++/CLI) needs the DLLs beside it
  $dynamic = @("c90", "cpp11", "shalimar", "sx", "c2s", "masm", "link", "asm6x", "lnk6x", "ar6x", "sim6747", "vm6747", "gride-dbg" | Where-Object { (Test-Path "$dir\$_.exe") -and (@(Get-Imports "$dir\$_.exe") -match '^(?i)(vcruntime|msvcp|api-ms-win-crt)').Count -gt 0 })
  Check ($dynamic.Count -eq 0) "the programs need no VC++ runtime DLL$(if ($dynamic) { ' - these do: ' + ($dynamic -join ', ') })"
  # the runtime's sources gride-dbg shows on a step into it (docs\Runtime_Design.md 9.3)
  Check ((Test-Path "$dir\src\runtime\RT\c\fmt\Print.cpp") -and (Test-Path "$dir\src\runtime\RT\win\heap.c") -and (Test-Path "$dir\src\runtime\RTS6x\stdio\Formatter.cpp") -and -not (Test-Path "$dir\src\runtime\RT\tests")) "GRIDE's runtime's sources under src\runtime (RT and RTS6x), without its tests"
  # docs\ holds the four installed files and nothing else (2026-12-23): the Help, the one reference page, the toolchain
  # file's format and the README - no developers' record, no page of an earlier Setup
  $docsFour = @("GRIDE_Help.html", "GRIDE_Reference.html", "TOOLCHAIN-FORMAT.md", "README.md")
  $docsHas = @(Get-ChildItem -LiteralPath "$dir\docs" -Recurse -Force -ErrorAction SilentlyContinue | ForEach-Object { $_.FullName.Substring("$dir\docs".Length + 1) })
  $docsOff = @($docsFour | Where-Object { $_ -notin $docsHas } | ForEach-Object { "missing $_" }) + @($docsHas | Where-Object { $_ -notin $docsFour } | ForEach-Object { "there $_" })
  Check ($docsOff.Count -eq 0) "docs\: exactly GRIDE_Help.html, GRIDE_Reference.html, TOOLCHAIN-FORMAT.md and README.md$(if ($docsOff) { ' - ' + (($docsOff | Select-Object -First 6) -join ', ') })"
  Check (Test-Path "$dir\vcruntime140.dll") "the VC++ runtime beside GRIDE.exe"
  foreach ($o in $others) { Check (-not (Test-Path (Join-Path $base $folders[$o]))) "$($folders[$o]) not installed" }
  Check (Test-Path (Join-Path $menu $links[$c])) "Start menu: $($links[$c])"
  Check (Test-Path "$regKey\$c") "HKCU registry key"
  $name = try { [string](Get-MsiProp $inst "ProductInfo" @($prop.ProductCode, "InstalledProductName")) } catch { "" }
  $publisher = try { [string](Get-MsiProp $inst "ProductInfo" @($prop.ProductCode, "Publisher")) } catch { "" }
  Check ($name -eq $prop.ProductName -and $publisher -eq $prop.Manufacturer) "Programs and Features: '$name', publisher '$publisher'"
  # all of its output first: a Select-Object -First on the pipe stops it early, and the exit code is then -1
  # Every program answers --version in one shape (2026-11-12): `name x.y - what it is`, then the copyright.
  $said = @(& "$dir\cpp11.exe" --version 2>&1)
  $rc = $LASTEXITCODE
  $v = "$($said | Select-Object -First 1)"
  Check ($rc -eq 0 -and $v -match "^cpp11 $([regex]::Escape($Cpp11Version)) - ") "cpp11 --version: $v (exit $rc)"
  $odd = @(foreach ($t in "c90", "shalimar", "sx", "c2s", "masm", "link", "gride-dbg", "asm6x", "lnk6x", "ar6x", "sim6747", "vm6747") {
    $a = @(& "$dir\$t.exe" --version 2>&1)
    $code = $LASTEXITCODE
    if ($code -ne 0 -or $a.Count -lt 2 -or "$($a[0])" -notmatch "^$([regex]::Escape($t)) \d+(\.\d+)+ - \S" -or "$($a[1])" -notmatch 'G\. R\. Akhtar$') { "$t (exit $code): $($a | Select-Object -First 1)" }
  })
  Check ($odd.Count -eq 0) "the other twelve programs answer --version as 'name x.y - what it is' and the copyright$(if ($odd) { ' - not these: ' + ($odd -join '; ') })"
  # the runtime libraries carry a string of the same shape, which Help > About reads out of them
  $latin = [System.Text.Encoding]::GetEncoding(28591)
  $unnamed = @(foreach ($l in @(@("grt", "lib\x86_64-windows\grtc.lib"), @("grt", "lib\x86_64-windows\grtcd.lib"), @("shmrt", "lib\x86_64-windows\shmrt.lib"), @("shmrt", "lib\x86_64-windows\shmrtd.lib"),
                              @("RTS6x", "lib\tms6747\rts6x.lib"), @("RTS6x", "lib\tms6747\rts6xd.lib"), @("printf6x", "lib\tms6747\printf6x.lib"), @("printf6x", "lib\tms6747\printf6xd.lib"),
                              @("shmrt", "lib\tms6747\shmrt6x.lib"), @("shmrt", "lib\tms6747\shmrt6xd.lib"))) {
    $f = Join-Path $dir $l[1]
    if (-not (Test-Path $f) -or $latin.GetString([System.IO.File]::ReadAllBytes($f)) -cnotmatch "(?<![A-Za-z0-9_])$([regex]::Escape($l[0])) \d+(\.\d+)+ - \S") { $l[1] }
  })
  Check ($unnamed.Count -eq 0) "the runtime libraries name themselves: grt, shmrt, RTS6x and printf6x, Release and Debug$(if ($unnamed) { ' - not these: ' + ($unnamed -join ', ') })"
  # setup.txt beside GRIDE.exe says which Setup installed it; About shows that line
  $setupLine = if (Test-Path "$dir\setup.txt") { "$(Get-Content "$dir\setup.txt" -TotalCount 1)" } else { "" }
  Check ($setupLine -eq "GRIDE Setup $($prop.ProductVersion)") "setup.txt: '$setupLine'"
  $p = Start-Process "$dir\GRIDE.exe" -PassThru
  $h = [IntPtr]::Zero
  for ($i = 0; $i -lt 60 -and $h -eq [IntPtr]::Zero; $i++) { Start-Sleep -Milliseconds 500; $p.Refresh(); if ($p.HasExited) { break }; $h = $p.MainWindowHandle }
  $r = [IntPtr]::Zero
  $answers = ($h -ne [IntPtr]::Zero) -and ([SetupWin]::SendMessageTimeout($h, 0, [IntPtr]::Zero, [IntPtr]::Zero, 2, 5000, [ref]$r) -ne [IntPtr]::Zero)
  Check $answers "GRIDE.exe starts, shows '$($p.MainWindowTitle)' and answers"
  if (-not $p.HasExited) { [void][SetupWin]::PostMessage($h, 0x0010, [IntPtr]::Zero, [IntPtr]::Zero); if (-not $p.WaitForExit(15000)) { Stop-Process -Id $p.Id -Force } }
  # **One settings file for the three**, %APPDATA%\GRIDE\settings.json. Black and Grey write their part there when
  # they close; White writes it only when a setting changes, and never at its former place again.
  $shared = Join-Path $env:APPDATA "GRIDE\settings.json"
  if ($c -eq "White") { Check (-not (Test-Path (Join-Path $env:USERPROFILE "GRIDE 1.0\settings.json"))) "no settings.json at White's former place" }
  else { Check ((Test-Path $shared) -and (Get-Item $shared).LastWriteTime -ge $p.StartTime) "$shared written by $c" }
  # no former settings file is left beside the shared one
  Check (-not (Test-Path (Join-Path $env:APPDATA "GRIDE\gride.settings.json"))) "no former gride.settings.json beside $shared"
  Check (Test-Path "$base\cleanup.ps1") "cleanup.ps1 at the install folder's top"
  Remove-Item "$dir\c2s.exe" -Force
  $rc = Msiexec @("/fa", "`"$Msi`"", "/qn") "repair-$c.log"
  Check ($rc -eq 0 -and (Test-Path "$dir\c2s.exe")) "repair (/fa) puts a deleted c2s.exe back -> $rc"
  # **an uninstall leaves nothing behind** (2026-11-11): what an IDE and a user's build leave in the outlook's folder,
  # the settings folder, White's former one and GRIDE's files in %TEMP% all go; another program's file in %TEMP% stays
  New-Item -ItemType Directory -Force "$ex\projects\cpp-shapes\obj\Debug\Win", "$ex\projects\cpp-shapes\out\Debug\Win", "$ex\projects\my-own", (Join-Path $env:USERPROFILE "GRIDE 1.0"), (Join-Path $env:USERPROFILE ".gride"), (Join-Path $env:TEMP "gride-parts-4242"), (Join-Path $env:APPDATA "GRIDE") | Out-Null
  foreach ($left in "$dir\settings.json", "$ex\projects\cpp-shapes\obj\Debug\Win\circle.obj", "$ex\projects\cpp-shapes\out\Debug\Win\cpp-shapes.exe", "$ex\projects\my-own\mine.c",
                    (Join-Path $env:APPDATA "GRIDE\toolchain.json"), (Join-Path $env:USERPROFILE "GRIDE 1.0\settings.json"), (Join-Path $env:USERPROFILE ".gride\state.json"), (Join-Path $env:TEMP "GRIDE.log"),
                    (Join-Path $env:TEMP "gride-parts-4242\Math.o"), (Join-Path $env:TEMP "gride-not-the-ide-test-setup.log")) { Set-Content -LiteralPath $left "left by test-setup" }
  $rc = Msiexec @("/x", "`"$Msi`"", "/qn") "uninstall-$c.log"
  Check ($rc -eq 0) "msiexec /x -> $rc"
  Check (-not (Test-Path $dir)) "$dir removed, with what was written in it after the install"
  Check (-not (Test-Path $base)) "$base removed"
  # the examples go, with what building them left (obj\, out\); what the user put beside them stays, and is the test's to take away
  Check (-not (Test-Path "$ex\projects\cpp-shapes") -and -not (Test-Path "$ex\programs")) "the examples removed from $ex, with a build's obj\ and out\"
  Check (Test-Path "$ex\projects\my-own\mine.c") "a file of the user's own among the examples kept"
  Remove-Item -LiteralPath "$ex\projects\my-own" -Recurse -Force -ErrorAction SilentlyContinue
  foreach ($d in "$ex\projects", $ex, (Split-Path $ex)) { if ((Test-Path -LiteralPath $d) -and -not (Get-ChildItem -LiteralPath $d -Force)) { Remove-Item -LiteralPath $d -Force } }
  Check (-not (Test-Path (Join-Path $env:APPDATA "GRIDE"))) "%APPDATA%\GRIDE removed"
  Check (-not (Test-Path (Join-Path $env:USERPROFILE "GRIDE 1.0"))) "%USERPROFILE%\GRIDE 1.0 removed"
  Check (-not (Test-Path (Join-Path $env:USERPROFILE ".gride"))) "%USERPROFILE%\.gride (White's state.json) removed"
  Check (-not (Test-Path (Join-Path $env:TEMP "GRIDE.log")) -and -not (Test-Path (Join-Path $env:TEMP "gride-parts-4242"))) "GRIDE's files in %TEMP% removed"
  Check (Test-Path (Join-Path $env:TEMP "gride-not-the-ide-test-setup.log")) "another log in %TEMP%, even one named gride-*.log, kept"
  Remove-Item -LiteralPath (Join-Path $env:TEMP "gride-not-the-ide-test-setup.log") -Force -ErrorAction SilentlyContinue
  Check (-not (Test-Path (Join-Path $menu $links[$c]))) "the shortcut removed"
  Check (-not (Test-Path "$regKey\$c")) "the registry key removed"
}
if ($script:fail -eq 0) { "all checks passed" } else { "$($script:fail) check(s) failed"; exit 1 }
