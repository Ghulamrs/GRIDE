<#
  clobjects.ps1 - objects Microsoft's cl compiled, linked with GRIDE's runtime (grt 1.3; the full-scale audit of
  2026-12-16, C20). A library of cl's should link into a GRIDE program and do there what it did on Microsoft's CRT.

  The objects are kept here as cl built them, so the test runs where there is no Visual Studio:
    lib-cl.obj, main-cl.obj    lib.cpp and main.cpp (the audit's w3\cxxabi): cl /c /O2 /EHsc /GS- /Zl /d2FH4-
    ehlib-cl.obj               ehlib.cpp: throws to, and catches from, ehmain.cpp (eh.h)
    delete-cl.obj              delete.cpp: the sized operator delete and delete[], called by name
    stdio-cl.obj               stdio.c: printf, sprintf, snprintf, _snprintf, the _s forms, sscanf, fscanf, the wide
                               ones - each through the UCRT's inline wrapper, which calls a __stdio_common_* function
                               (all fourteen between them) - beside fputws and putwchar, which are not inline; and
                               the _s scanf where a field fits its size and where it does not
    options-cl.obj             options.c: those functions called directly with each option the wrappers pass
    widelib-cl.obj             widelib.c: wprintf, fwprintf, swprintf and swscanf, its own as every cl object's are,
                               for a main of cpp11's (widemain.cpp) that calls the runtime's wide functions
  (the C three: cl /c /O2 /W0 /GS- /Zl). /Zl leaves the default libraries out of the objects, /GS- the security cookie
  (grtcompat has it, gs.asm, but a library is better built without); /d2FH4- makes cl's C++ objects use
  __CxxFrameHandler3, which grt has, and not __CxxFrameHandler4, which it has not (decision Q13 of the audit's mending
  plan: the Help says to build so).

  The runs, each linked by GRIDE's link with GRIDE's runtime alone (LIB empty, the six libraries by path), and each
  output and exit code compared with what the same program printed on Microsoft's CRT (<name>.expected):
    cxxabi-main-O0, -O2    cpp11's main.cpp with cl's lib-cl.obj
    cxxabi-lib-O0, -O2     cl's main-cl.obj with cpp11's lib.cpp
    cxxabi-cl              both of cl's
    eh-O0, -O2             cpp11's ehmain.cpp with cl's ehlib-cl.obj: exceptions each way, by class and by catch (...)
    wide-O0, -O2           cpp11's widemain.cpp with cl's widelib-cl.obj: no name defined twice
    delete, stdio, options cl's objects alone
  and one check of the libraries themselves, members: a name the UCRT defines inline (printf, vsscanf, swprintf ...) has
  a member of grtc.lib and grtcd.lib to itself, so that a program's call of one such name never brings a second
  definition of another that a cl object has brought (C++ names beside it, inline constructors, are every object's).

    .\clobjects.ps1 [-Bin <toolchain folder>] [-Libs <the runtime's folder>] [-Rebuild]
  -Rebuild, where Visual Studio is installed, builds the objects again with cl and records each .expected from cl's
  own build linked with Microsoft's static CRT (/MT). cl writes the object's path and the time into each object, so a
  rebuild changes all of them, whatever the sources.
#>
param([string]$Bin = "", [string]$Libs = "", [switch]$Rebuild)
$ErrorActionPreference = 'Stop'
$here = $PSScriptRoot
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $here '..\..\..\..\..\GRIDEd\x64\Release')).Path }
if (-not $Libs) { $Libs = Join-Path $Bin 'lib\x86_64-windows' }
$work = Join-Path $env:TEMP 'grt-clobjects'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

function Tool([string]$exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'
    $o = & $exe @a 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { throw "$([IO.Path]::GetFileName($exe)) failed:`n$($o -join "`n")" }
}

# what a program printed, and its exit code, as one text
function Run([string]$exe) {
    $p = Start-Process -FilePath $exe -WorkingDirectory $work -NoNewWindow -Wait -PassThru `
                       -RedirectStandardOutput "$exe.out" -RedirectStandardError "$exe.err"
    $lines = @(Get-Content "$exe.out") + @(Get-Content "$exe.err" | ForEach-Object { "stderr: $_" })
    return (($lines + "exit $($p.ExitCode)") -join "`n") + "`n"
}

if ($Rebuild) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path $vswhere)) { throw "-Rebuild needs Visual Studio, and there is no vswhere here" }
    $vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1
    if (-not $vs) { throw "-Rebuild needs Visual Studio's C++ tools" }
    $bat = Join-Path $work 'cl.cmd'
    @('@echo off', "call `"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul", "cd /d `"$here`"",
      'cl /nologo /c /O2 /EHsc /GS- /Zl /d2FH4- lib.cpp /Fo:lib-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /EHsc /GS- /Zl /d2FH4- main.cpp /Fo:main-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /EHsc /GS- /Zl /d2FH4- ehlib.cpp /Fo:ehlib-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /EHsc /GS- /Zl /d2FH4- delete.cpp /Fo:delete-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /W0 /GS- /Zl stdio.c /Fo:stdio-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /W0 /GS- /Zl options.c /Fo:options-cl.obj || exit /b 1',
      'cl /nologo /c /O2 /W0 /GS- /Zl widelib.c /Fo:widelib-cl.obj || exit /b 1',
      "cd /d `"$work`"",
      "cl /nologo /O2 /EHsc /MT `"$here\main.cpp`" `"$here\lib.cpp`" /Fe:cxxabi-msvc.exe || exit /b 1",
      "cl /nologo /O2 /EHsc /MT `"$here\ehmain.cpp`" `"$here\ehlib.cpp`" /Fe:eh-msvc.exe || exit /b 1",
      "cl /nologo /O2 /EHsc /MT `"$here\delete.cpp`" /Fe:delete-msvc.exe || exit /b 1",
      "cl /nologo /O2 /EHsc /W0 /MT `"$here\widemain.cpp`" `"$here\widelib.c`" /Fe:wide-msvc.exe || exit /b 1",
      "cl /nologo /O2 /W0 /MT `"$here\stdio.c`" /Fe:stdio-msvc.exe || exit /b 1",
      "cl /nologo /O2 /W0 /MT `"$here\options.c`" /Fe:options-msvc.exe || exit /b 1") | Set-Content -Encoding ASCII $bat
    $ErrorActionPreference = 'Continue'         # vcvars64 says things on stderr that are no failure
    $o = & cmd /c $bat 2>&1 | ForEach-Object { "$_" }
    $ErrorActionPreference = 'Stop'
    if ($LASTEXITCODE -ne 0) { throw "cl failed:`n$($o -join "`n")" }
    foreach ($n in 'cxxabi', 'eh', 'delete', 'wide', 'stdio', 'options') {
        [IO.File]::WriteAllText((Join-Path $here "$n.expected"), (Run (Join-Path $work "$n-msvc.exe")).Replace("`n", "`r`n"))
        "$n.expected recorded from cl's build on Microsoft's CRT"
    }
}

$grt = @('grtstart', 'grtcompat', 'grtcxx', 'grtc', 'grtwin', 'kernel32') | ForEach-Object { Join-Path $Libs "$_.lib" }
function Cpp11([string]$source, [string]$level) {
    $obj = Join-Path $work ("{0}{1}.obj" -f [IO.Path]::GetFileNameWithoutExtension($source), $level)
    Tool (Join-Path $Bin 'cpp11.exe') @('-nologo', '-c', (Join-Path $here $source), '-o', $obj, '-arch', 'x86_64-windows', $level)
    return $obj
}
$runs = [ordered]@{}
foreach ($l in '-O0', '-O2') {
    $runs["cxxabi-main$l"] = @{ expected = 'cxxabi'; objs = { param($l) @((Cpp11 'main.cpp' $l), (Join-Path $here 'lib-cl.obj')) }; level = $l }
    $runs["eh$l"] = @{ expected = 'eh'; objs = { param($l) @((Cpp11 'ehmain.cpp' $l), (Join-Path $here 'ehlib-cl.obj')) }; level = $l }
    $runs["cxxabi-lib$l"] = @{ expected = 'cxxabi'; objs = { param($l) @((Join-Path $here 'main-cl.obj'), (Cpp11 'lib.cpp' $l)) }; level = $l }
    $runs["wide$l"] = @{ expected = 'wide'; objs = { param($l) @((Cpp11 'widemain.cpp' $l), (Join-Path $here 'widelib-cl.obj')) }; level = $l }
}
$runs['cxxabi-cl'] = @{ expected = 'cxxabi'; objs = { param($l) @((Join-Path $here 'main-cl.obj'), (Join-Path $here 'lib-cl.obj')) } }
$runs['delete'] = @{ expected = 'delete'; objs = { param($l) @(, (Join-Path $here 'delete-cl.obj')) } }
$runs['stdio'] = @{ expected = 'stdio'; objs = { param($l) @(, (Join-Path $here 'stdio-cl.obj')) } }
$runs['options'] = @{ expected = 'options'; objs = { param($l) @(, (Join-Path $here 'options-cl.obj')) } }

$failed = 0
$saved = $env:LIB
try {
    $env:LIB = ''
    foreach ($name in $runs.Keys) {
        $r = $runs[$name]
        try {
            $objs = @(& $r.objs $r.level)
            $exe = Join-Path $work "$name.exe"
            Tool (Join-Path $Bin 'link.exe') (@('/nologo', '/subsystem:console', "/out:$exe") + $objs + $grt)
            $said = Run $exe
            $want = [IO.File]::ReadAllText((Join-Path $here "$($r.expected).expected")).Replace("`r`n", "`n")
            if ($said -ceq $want) { "${name}: the same as $($r.expected).expected" }
            else {
                $failed++
                "${name}: DIFFERS from $($r.expected).expected (output: $exe.out)"
                $a = $said -split "`n"; $b = $want -split "`n"
                for ($i = 0; $i -lt [Math]::Max($a.Count, $b.Count); $i++) {
                    if ($a[$i] -cne $b[$i]) { "  line $($i + 1): expected '$($b[$i])'"; "  line $($i + 1): got      '$($a[$i])'"; break }
                }
            }
        } catch { $failed++; "${name}: $($_.Exception.Message.Split("`n")[0..4] -join ' | ')" }
    }
} finally { $env:LIB = $saved }
# the names a library's first linker member lists, by the member that defines them
function Members([string]$path) {
    $b = [IO.File]::ReadAllBytes($path)
    function Big([int]$o) { return ([int]$b[$o] -shl 24) -bor ([int]$b[$o + 1] -shl 16) -bor ([int]$b[$o + 2] -shl 8) -bor [int]$b[$o + 3] }
    $n = Big 68
    $at = 72 + 4 * $n
    $by = @{}
    for ($i = 0; $i -lt $n; $i++) {
        $member = Big (72 + 4 * $i)
        $end = $at
        while ($b[$end] -ne 0) { $end++ }
        if (-not $by.ContainsKey($member)) { $by[$member] = @() }
        $by[$member] += [Text.Encoding]::ASCII.GetString($b, $at, $end - $at)
        $at = $end + 1
    }
    return $by
}
$inline = 'printf', 'fprintf', 'sprintf', 'snprintf', '_snprintf', 'vprintf', 'vfprintf', 'vsprintf', 'vsnprintf', '_vsnprintf',
          'scanf', 'fscanf', 'sscanf', 'vscanf', 'vfscanf', 'vsscanf',
          'wprintf', 'fwprintf', 'swprintf', 'vwprintf', 'vfwprintf', 'vswprintf',
          'wscanf', 'fwscanf', 'swscanf', 'vwscanf', 'vfwscanf', 'vswscanf'
$shared = @()
foreach ($lib in 'grtc', 'grtcd') {
    $path = Join-Path $Libs "$lib.lib"
    if (-not (Test-Path $path)) { continue }
    $by = Members $path
    foreach ($m in $by.Keys) {
        $c = @($by[$m] | Where-Object { -not $_.StartsWith('?') })
        if ($c.Count -gt 1 -and @($c | Where-Object { $inline -ccontains $_ }).Count -gt 0) { $shared += "$lib.lib: $($c -join ' ')" }
    }
}
if ($shared.Count -eq 0) { "members: each name the UCRT defines inline has a member to itself" }
else { $failed++; "members: names the UCRT defines inline SHARE a member with others"; $shared | ForEach-Object { "  $_" } }
"clobjects: $($runs.Count + 1 - $failed) of $($runs.Count + 1) checks: the runs as cl's on Microsoft's CRT, and the members"
exit $(if ($failed -gt 0) { 1 } else { 0 })
