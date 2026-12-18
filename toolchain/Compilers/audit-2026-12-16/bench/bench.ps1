<#
  bench.ps1 - the C6747 kernels of the full-scale audit of 2026-12-16 (finding C18), measured again.

  bench.c holds sixteen kernels. Each build below is compiled for the C6747, linked by lnk6x against GRIDE's rts6x
  with one flat memory, and run by `sim6747 --run -p`; the cycles of each kernel's own function are read from the
  PROFILE lines. A GRIDE build is checked two ways:
    - its output must equal cl's on Windows (bench.expected);
    - no kernel may take more than 5% (-Tolerance) more cycles than in the audit's table (embedded below).
  The mending plan asks for this at each Setup, the figures going into the Setup's design-log row (C18, WP5.4).

  With -Ti, TI's cl6x builds are measured too, from each cl6x installed under C:\ti (8.2.2, 8.3.13, 8.5.0 LTS), at -O2
  and -O0: their cycles are shown beside the audit's, not judged; their output is checked. Until
  WP1.2 (sim6747 1.12, C5) the -O2 builds' fir and dot16 sums are wrong - reported as "known (C5, WP1.2)".

    .\bench.ps1 [-Bin <toolchain folder>] [-Ti] [-Tolerance 5]
  Exit code 1 if an output differs (other than C5's) or a kernel is slower than the tolerance allows.
#>
param([string]$Bin = "", [switch]$Ti, [double]$Tolerance = 5)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$src = Join-Path $PSScriptRoot 'bench.c'
$want = ([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'bench.expected')).Replace("`r`n", "`n")).TrimEnd()
$work = Join-Path $env:TEMP 'gride-bench'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

# The audit's table (3-compilers.md, finding 18): cycles from main, cl6x 8.2.2 = 8.3.13 = 8.5.0 at -O2 except fir (8.5.0: 71,511);
# the -O0 column is 8.2.2's (8.3.13 and 8.5.0 are quicker on crc, byte copy, lcg and the 64-bit multiply).
$audit = @'
function	kernel	ti-O2	ti-O0	cpp11-O2	cpp11-O1	cpp11-O0	c90-O2	c90-O0
fir	fir (32 taps, 1024)	67539	622630	133085	621641	4508304	1448826	7255985
dot16	dot16 (1023)	1056	17408	1079	15368	125895	44024	208802
dotf	dotf (1024 floats)	4116	22545	4146	18455	129094	47139	212082
saxpy	saxpy	2087	22545	14361	22550	159799	46118	250967
matmul	matmul 8x8 double	4213	21208	7381	20821	114103	35556	167687
crc	crc32 table, 4096	32787	81938	36374	94226	454720	155675	733287
isort	insertion sort 256	142432	431105	344886	344886	2704384	1036983	4256895
isum	isum 1024	1043	14353	1107	8211	86080	38944	148585
bcopy_	byte copy 2048	2074	26638	16403	32787	118825	55322	227396
slen	strlen 2047	12308	22537	7947	24587	69691	49181	112705
vowels	switch over 2047 chars	30647	85515	108729	108729	188591	150790	244850
lcg	lcg 5000	25015	60016	65019	75017	285049	115026	450076
fibr	fib(18) recursive	125409	204838	254994	254994	731561	359508	836072
mul64	64-bit multiply loop	3516	7516	7021	8521	40553	14027	60092
divs	divide/modulo 500	7018	11018	12523	12523	64567	33037	91108
sat_add	saturating add 1017	4097	31652	32550	38652	194992	78012	314221
'@ | ConvertFrom-Csv -Delimiter "`t"

$cmd = Join-Path $work 'link.cmd'
@('--rom_model', '--stack_size=0x100000', '--heap_size=0x1000000', '--args=0x1000', 'MEMORY', '{', '    RAM : origin = 0xC0000000, length = 0x04000000', '}',
  'SECTIONS', '{', '    .text        > RAM', '    .const       > RAM', '    .data        > RAM', '    .bss         > RAM',
  '    .far         > RAM', '    .fardata     > RAM', '    .neardata    > RAM', '    .rodata      > RAM', '    .cinit       > RAM',
  '    .init_array  > RAM', '    .switch      > RAM', '    .cio         > RAM', '    .stack       > RAM', '    .sysmem      > RAM',
  '    .args        > RAM', '    .vm6747.eh   > RAM', '    .c6xabi.exidx > RAM', '    .c6xabi.extab > RAM', '    vectors      > RAM', '}') |
    Set-Content -Encoding ASCII $cmd

function Exe([string]$exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'   # a tool's stderr is its message, not an error of this script
    $o = & $exe @a 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { throw "$([IO.Path]::GetFileName($exe)) failed:`n$($o -join "`n")" }
}

# name, column of the audit's table, judged?, how to make the object
$builds = @(
    @{ name = 'c90 -O0'; col = 'c90-O0'; judged = $true; make = { param($o) Exe (Join-Path $Bin 'c90.exe') @('-nologo', '-c', $src, '-arch', 'tms6747', '-O0', '-o', $o) } },
    @{ name = 'c90 -O2'; col = 'c90-O2'; judged = $true; make = { param($o) Exe (Join-Path $Bin 'c90.exe') @('-nologo', '-c', $src, '-arch', 'tms6747', '-O2', '-o', $o) } },
    @{ name = 'cpp11 -O0'; col = 'cpp11-O0'; judged = $true; make = { param($o) Exe (Join-Path $Bin 'cpp11.exe') @('-nologo', '-xc++', '-c', $src, '-arch', 'tms6747', '-O0', '-o', $o) } },
    @{ name = 'cpp11 -O1'; col = 'cpp11-O1'; judged = $true; make = { param($o) Exe (Join-Path $Bin 'cpp11.exe') @('-nologo', '-xc++', '-c', $src, '-arch', 'tms6747', '-O1', '-o', $o) } },
    @{ name = 'cpp11 -O2'; col = 'cpp11-O2'; judged = $true; make = { param($o) Exe (Join-Path $Bin 'cpp11.exe') @('-nologo', '-xc++', '-c', $src, '-arch', 'tms6747', '-O2', '-o', $o) } })
if ($Ti) {
    foreach ($cl in @('C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\bin\cl6x.exe', 'C:\ti\ccs2002\ccs\tools\compiler\ti-cgt-c6000_8.3.13\bin\cl6x.exe',
                      'C:\ti\ccs2100\ccs\tools\compiler\ti-cgt-c6000_8.5.0.LTS\bin\cl6x.exe')) {
        if (-not (Test-Path $cl)) { "($cl is not installed)"; continue }
        $v = [regex]::Match($cl, 'c6000_(\d+\.\d+\.\d+)').Groups[1].Value
        foreach ($lvl in @('-O2', '-O0')) {
            $builds += @{ name = "cl6x $v $lvl"; col = $(if ($lvl -eq '-O2') { 'ti-O2' } else { 'ti-O0' }); judged = $false; ti = $true
                          make = [scriptblock]::Create("param(`$o) Exe '$cl' @('-mv6740', '--abi=eabi', '$lvl', '-q', '--include_path=$(Split-Path (Split-Path $cl))\include', '-c', '$src', ('--output_file=' + `$o), '-fr=$work')") }
        }
    }
}

$failed = 0; $known = 0
$table = [ordered]@{}; foreach ($r in $audit) { $table[$r.function] = [ordered]@{ kernel = $r.kernel } }
foreach ($b in $builds) {
    $tag = ($b.name -replace '[^A-Za-z0-9.]+', '_')
    $obj = Join-Path $work "$tag.obj"; $out = Join-Path $work "$tag.out"
    try {
        & $b.make $obj
        Exe (Join-Path $Bin 'lnk6x.exe') @('-mv6740', '--abi=eabi', '-i', (Join-Path $Bin 'lib\tms6747'), $cmd, $obj, '-l', 'rts6x.lib', '-o', $out)
    } catch { $failed++; "$($b.name): $($_.Exception.Message.Split("`n")[0..3] -join ' | ')"; continue }
    $lines = @(& { $ErrorActionPreference = 'Continue'; & (Join-Path $Bin 'sim6747.exe') --run -p $out 2>&1 } | ForEach-Object { "$_" })
    $said = (($lines | Where-Object { $_ -notmatch '^PROFILE' }) -join "`n").TrimEnd()
    $cycles = @{}
    foreach ($l in $lines) {
        $m = [regex]::Match($l, '^PROFILE\s+(\d+)\s+\S+\s+\d+\s+\d+\s+(\S+)$')
        if (-not $m.Success) { continue }
        $f = $m.Groups[2].Value
        $z = [regex]::Match($f, '^_Z(\d+)'); if ($z.Success) { $f = $f.Substring($z.Length, [int]$z.Groups[1].Value) }
        $cycles[$f] = [long]$m.Groups[1].Value
    }
    if ($said -cne $want) {
        $a = $said -split "`n"; $w = $want -split "`n"
        $bad = @(for ($k = 0; $k -lt [Math]::Max($a.Count, $w.Count); $k++) { if ($a[$k] -cne $w[$k]) { ($w[$k] -split ' ')[0] } })
        if ($b.ti -and $b.col -eq 'ti-O2' -and -not @($bad | Where-Object { $_ -notin @('fir', 'dot16') }).Count) {
            $known++; "$($b.name): known (C5, WP1.2) - $($bad -join ', ') wrong: sim6747 aligns the compact LDNW down"
        } else { $failed++; "$($b.name): OUTPUT DIFFERS from cl's in $($bad -join ', ')" }
    }
    foreach ($r in $audit) {
        $c = $cycles[$r.function]
        $table[$r.function][$b.name] = $c
        if ($b.judged) {
            $was = [long]$r.($b.col)
            if ($null -eq $c) { $failed++; "$($b.name): no PROFILE line for $($r.function)" }
            elseif ($c -gt $was * (1 + $Tolerance / 100)) { $failed++; "$($b.name): $($r.kernel) SLOWER - $c cycles, the audit's $was (+$([Math]::Round(100.0 * ($c - $was) / $was, 1))%)" }
        }
    }
}

""
"cycles of each kernel's own function (the audit's figure in brackets where it differs)"
$names = @($builds | ForEach-Object { $_.name })
"{0,-24}" -f 'kernel' + (($names | ForEach-Object { "{0,22}" -f $_ }) -join '')
foreach ($r in $audit) {
    $row = "{0,-24}" -f $r.kernel
    foreach ($b in $builds) {
        $c = $table[$r.function][$b.name]; $was = $r.($b.col)
        $cell = if ($null -eq $c) { '-' } elseif ("$c" -eq "$was") { "$c" } else { "$c [$was]" }
        $row += "{0,22}" -f $cell
    }
    $row
}
""
if ($failed) { "bench: $failed problem(s)$(if ($known) { ", $known known (C5)" })" } else { "bench: outputs equal cl's, no kernel more than $Tolerance% slower than the audit's table$(if ($known) { "; $known known (C5)" })" }
exit $(if ($failed -gt 0) { 1 } else { 0 })
