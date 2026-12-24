<#
  speed.ps1 - how fast the programs of GRIDE's compilers run, beside Microsoft's and TI's, at -O1 and -O2.

  kernels.c (thirteen C programs) is built by c90, cpp11, cl and cl6x from the same source, library.cpp (seven C++ programs
  that live in the library) by cpp11, cl and cl6x, each with its own library. On Windows a program's time is the least of
  25 runs in microseconds, and the least again over -Rounds runs of the whole set, the builds taking turns; on the C6747 it
  is the cycles sim6747 counts, which holds no memory stalls. Every build must print the same checksums, or its column is
  refused.

    .\speed.ps1 [-Bin <toolchain>] [-Old <an earlier toolchain>] [-Rounds 5] [-Out <folder>]
  Writes speed.tsv (target, source, build, program, checksum, time, median) and prints the two tables, a ratio to the
  reference in each cell: cl /O1 or /O2 on Windows, cl6x 8.2.2 -O1 or -O2 on the C6747. Under 1 is faster than the
  reference. median is the middle one of the -Rounds runs' times where time is the least of them (on the C6747 the two
  are the same cycles): the least can be one lucky run in forty, so loss.ps1 holds a compiler to the median.
#>
param([string]$Bin = "", [string]$Old = "", [int]$Rounds = 5, [string]$Out = (Join-Path $env:TEMP 'gride-speed'))
$ErrorActionPreference = 'Stop'
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\GRIDEd\x64\Release')).Path }
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory $Out | Out-Null
$c = Join-Path $PSScriptRoot 'kernels.c'; $cpp = Join-Path $PSScriptRoot 'library.cpp'

function Exe([string]$exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'
    $o = & $exe @a 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { throw "$exe $($a -join ' ')`n$($o -join "`n")" }
    $o
}

# Microsoft's compiler: the newest Visual Studio's, its environment taken for this script only
$vc = Get-ChildItem 'C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe' -ErrorAction SilentlyContinue | Sort-Object FullName | Select-Object -Last 1
$kit = Get-ChildItem 'C:\Program Files (x86)\Windows Kits\10\Lib\*\ucrt\x64' -ErrorAction SilentlyContinue | Sort-Object FullName | Select-Object -Last 1
if (-not $vc -or -not $kit) { throw 'Visual Studio''s C++ compiler or the Windows SDK was not found' }
$msvc = $vc.Directory.Parent.Parent.Parent.FullName; $sdk = $kit.Parent.Parent.FullName; $sdkInc = $sdk -replace '\\Lib\\', '\Include\'
$clArgs = @("/I$msvc\include", "/I$sdkInc\ucrt"); $clLink = @('/link', "/LIBPATH:$msvc\lib\x64", "/LIBPATH:$sdk\ucrt\x64", "/LIBPATH:$sdk\um\x64")

$rows = New-Object System.Collections.ArrayList
$versions = [ordered]@{}
$builds = @()
foreach ($l in 1, 2) {
    foreach ($t in @(@{ b = $Bin; n = '' }) + $(if ($Old) { @{ b = $Old; n = ' old' } })) {
        $builds += @{ name = "c90$($t.n) -O$l"; src = $c; exe = Join-Path $t.b 'c90.exe'; a = @("-O$l"); gride = $t.b }
        $builds += @{ name = "cpp11$($t.n) -O$l"; src = $c; exe = Join-Path $t.b 'cpp11.exe'; a = @('-xc++', "-O$l"); gride = $t.b }
        $builds += @{ name = "cpp11$($t.n) -O$l"; src = $cpp; exe = Join-Path $t.b 'cpp11.exe'; a = @("-O$l"); gride = $t.b }
        foreach ($x in 'c90', 'cpp11') { $versions["$x$($t.n)"] = (Exe (Join-Path $t.b "$x.exe") @('--version'))[0] }
    }
    $builds += @{ name = "cl /O$l"; src = $c; ms = $true; a = @('/TC', "/O$l") }
    $builds += @{ name = "cl /O$l"; src = $cpp; ms = $true; a = @('/TP', '/EHsc', '/std:c++14', "/O$l") }
}
$i = 0; $win = @()
foreach ($b in $builds) {
    $i++; $o = Join-Path $Out "w$i.exe"
    if ($b.ms) { [void](Exe $vc.FullName (@('/nologo', '/MT', '/w') + $b.a + $clArgs + @($b.src, "/Fo$Out\w$i.obj", "/Fe$o") + $clLink)) }
    else { [void](Exe $b.exe (@('-nologo') + $b.a + @($b.src, '-o', $o))) }
    $win += @{ b = $b; o = $o; best = [ordered]@{}; sum = @{}; all = @{} }
}
for ($r = 0; $r -lt $Rounds; $r++) {
    foreach ($w in $win) {
        foreach ($line in (Exe $w.o @())) {
            $k, $s, $t = $line -split ' '
            if ($w.sum[$k] -and $w.sum[$k] -ne $s) { throw "$($w.b.name): $k answers $s, then $($w.sum[$k])" }
            $w.sum[$k] = $s; if (-not $w.best.Contains($k) -or [double]$t -lt $w.best[$k]) { $w.best[$k] = [double]$t }
            if (-not $w.all[$k]) { $w.all[$k] = @() }; $w.all[$k] += [double]$t
        }
    }
}
function Middle($times) { $s = @($times | Sort-Object); $n = $s.Count; if ($n % 2) { $s[[int](($n - 1) / 2)] } else { ($s[[int]($n / 2) - 1] + $s[[int]($n / 2)]) / 2 } }
foreach ($w in $win) { foreach ($k in $w.best.Keys) { [void]$rows.Add([pscustomobject]@{ target = 'windows'; source = [IO.Path]::GetFileName($w.b.src); build = $w.b.name; program = $k; checksum = $w.sum[$k]; time = $w.best[$k]; median = (Middle $w.all[$k]) }) } }

# the C6747: GRIDE's programs linked by GRIDE, TI's by TI's linker with TI's own library
$cmd = Join-Path $Out 'link.cmd'
@('--rom_model', '--stack_size=0x100000', '--heap_size=0x1000000', 'MEMORY', '{', '    RAM : origin = 0xC0000000, length = 0x04000000', '}', 'SECTIONS', '{') +
  ('.text .const .data .bss .far .fardata .neardata .rodata .cinit .init_array .switch .cio .stack .sysmem .c6xabi.exidx .c6xabi.extab' -split ' ' | ForEach-Object { "    $_ > RAM" }) + '}' |
    Set-Content -Encoding ASCII $cmd
$ti = @(Get-Item 'C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2', 'C:\ti\ccs2002\ccs\tools\compiler\ti-cgt-c6000_8.3.13', 'C:\ti\ccs2100\ccs\tools\compiler\ti-cgt-c6000_8.5.0.LTS' -ErrorAction SilentlyContinue)
foreach ($l in 1, 2) { foreach ($d in $ti) { $v = [regex]::Match($d.Name, '\d+\.\d+\.\d+').Value
    $builds += @{ name = "cl6x $v -O$l"; src = $c; ti = $d.FullName; a = @("-O$l") }; $builds += @{ name = "cl6x $v -O$l"; src = $cpp; ti = $d.FullName; a = @("-O$l") } } }
foreach ($b in $builds | Where-Object { -not $_.ms }) {
    $i++; $o = Join-Path $Out "c$i.out"
    if ($b.ti) {
        [void](Exe "$($b.ti)\bin\cl6x.exe" (@('-mv6740', '--abi=eabi', '-q', "--include_path=$($b.ti)\include") + $b.a + @('-c', $b.src, "--output_file=$Out\c$i.obj", "-fr=$Out")))
        [void](Exe "$($b.ti)\bin\cl6x.exe" @('-mv6740', '--abi=eabi', '-q', '-z', "$Out\c$i.obj", $cmd, "--search_path=$($b.ti)\lib", '-l', 'libc.a', '-o', $o))
    } else { [void](Exe $b.exe (@('-nologo', '-arch', 'tms6747') + $b.a + @($b.src, '-o', $o))) }
    $lines = @(& { $ErrorActionPreference = 'Continue'; & (Join-Path $Bin 'sim6747.exe') --run $o 2>&1 } | ForEach-Object { "$_" } | Where-Object { $_ -match '^\w+ \d+ [\d.]+$' })
    if (-not $lines.Count) { throw "$($b.name): $o printed nothing" }
    foreach ($line in $lines) { $k, $s, $t = $line -split ' '
        [void]$rows.Add([pscustomobject]@{ target = 'c6747'; source = [IO.Path]::GetFileName($b.src); build = $b.name; program = $k; checksum = $s; time = [double]$t; median = [double]$t }) }
}
$rows | Export-Csv (Join-Path $Out 'speed.tsv') -Delimiter "`t" -NoTypeInformation -Encoding UTF8

$bad = @($rows | Group-Object target, source, program | Where-Object { @($_.Group.checksum | Sort-Object -Unique).Count -ne 1 })
foreach ($g in $bad) { "CHECKSUMS DIFFER: $($g.Name): $(($g.Group | ForEach-Object { "$($_.build)=$($_.checksum)" }) -join ' ')" }
foreach ($v in $versions.Keys) { "$v = $($versions[$v])" }; "cl = $([Diagnostics.FileVersionInfo]::GetVersionInfo($vc.FullName).FileVersion)"
foreach ($t in 'windows', 'c6747') { foreach ($s in 'kernels.c', 'library.cpp') {
    $here = @($rows | Where-Object { $_.target -eq $t -and $_.source -eq $s }); $names = @($here.build | Select-Object -Unique)
    ""; "$t, $s ($(if ($t -eq 'windows') { 'time beside cl /O1 or /O2' } else { 'cycles beside cl6x 8.2.2 -O1 or -O2' }))"
    '{0,-12}' -f '' + (($names | ForEach-Object { '{0,16}' -f $_ }) -join '')
    $logs = @{}
    foreach ($p in @($here.program | Select-Object -Unique)) {
        $line = '{0,-12}' -f $p
        foreach ($n in $names) {
            $l = $n.Substring($n.Length - 1); $ref = if ($t -eq 'windows') { "cl /O$l" } else { "cl6x 8.2.2 -O$l" }
            $x = ($here | Where-Object { $_.program -eq $p -and $_.build -eq $n }).time / ($here | Where-Object { $_.program -eq $p -and $_.build -eq $ref }).time
            if (-not $logs[$n]) { $logs[$n] = @() }; $logs[$n] += [Math]::Log($x); $line += '{0,16:N2}' -f $x
        }
        $line
    }
    '{0,-12}' -f 'mean' + (($names | ForEach-Object { '{0,16:N2}' -f [Math]::Exp(($logs[$_] | Measure-Object -Average).Average) }) -join '')
} }
if ($bad.Count) { exit 1 }
