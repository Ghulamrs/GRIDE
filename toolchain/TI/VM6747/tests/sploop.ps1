<#
  sploop.ps1 - vm6747 1.14 and the C674x's software pipelined loop buffer, on the program sim6747's tests run as spl-8.2.2
  (..\..\SIM6747\tests\programs: spl-main.c and cl6x 8.2.2 -O2's -k listing of spl-k.c, every loop in it an SPLOOP or
  SPLOOPD with SPMASK and SPKERNEL). vm6747 runs the listing as it is, beside spl-main.c as c90 -S writes it.
  What it prints is checked against spl.expected, sim6747's for the same kernels built by cl6x:
    - every checksum the same;
    - the counted kernels' cycles at 1024, 512 and 256 the same distance apart - ii times the iterations between;
    - each kernel's own cycles - its count less the empty call's on the same line kind - the same as sim6747's, but for
      saxpy and saxpyn: their float-to-unsigned conversion is a call into the run-time library, which vm6747 provides
      natively and sim6747 runs as rts6x.lib's code.
  The caller is c90's here and cl6x's there, so the empty calls themselves differ; the kernels may not.
    sploop.ps1 [-Bin <folder with c90.exe and vm6747.exe>]
#>
param([string]$Bin = "")
$ErrorActionPreference = 'Stop'
$programs = (Resolve-Path (Join-Path $PSScriptRoot '..\..\SIM6747\tests\programs')).Path
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'vm6747-sploop'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

$main = Join-Path $work 'spl-main.s'
$o = & (Join-Path $Bin 'c90.exe') -nologo -S (Join-Path $programs 'spl-main.c') -arch tms6747 -o $main 2>&1
if ($LASTEXITCODE -ne 0) { throw "c90 failed:`n$($o -join "`n")" }
$said = @(& (Join-Path $Bin 'vm6747.exe') $main (Join-Path $programs 'spl-k-cl6x-8.2.2-O2.s') 2>&1 | ForEach-Object { "$_" })
if ($LASTEXITCODE -ne 0) { throw "vm6747 failed ($LASTEXITCODE):`n$($said -join "`n")" }
$want = @(Get-Content (Join-Path $programs 'spl.expected'))

# name -> @{ sums; cycles; apart }, one for the fixed calls (no colon) and one for the counted
function Parse([string[]]$lines) {
    $r = @{}
    foreach ($l in $lines) {
        if ($l -match '^(\w+) (\d+) (\d+)$') { $r["f:$($Matches[1])"] = @{ sums = $Matches[2]; cycles = @([long]$Matches[3]); apart = '' } }
        elseif ($l -match '^(\w+) (\d+ \d+ \d+): (\d+) (\d+) (\d+), (\d+ and \d+) apart$') {
            $r["n:$($Matches[1])"] = @{ sums = $Matches[2]; cycles = @([long]$Matches[3], [long]$Matches[4], [long]$Matches[5]); apart = $Matches[6] }
        }
    }
    return $r
}
$got = Parse $said; $exp = Parse $want
$checks = 0; $wrong = 0
function Check([string]$what, $a, $b) {
    $script:checks++
    if ("$a" -ne "$b") { $script:wrong++; Write-Host "wrong: $what - vm6747 $a, sim6747 $b" }
}
Check 'lines' $got.Count $exp.Count
foreach ($k in $exp.Keys) {
    if (-not $got.ContainsKey($k)) { Check "$k said" 'nothing' 'a line'; continue }
    $g = $got[$k]; $e = $exp[$k]
    Check "$k checksums" $g.sums $e.sums
    Check "$k apart" $g.apart $e.apart
    if ($k -match 'saxpy|none') { continue }
    $base = if ($k -like 'f:*') { 'f:none' } else { 'n:none' }
    for ($i = 0; $i -lt $e.cycles.Count; $i++) {
        Check "$k own cycles [$i]" ($g.cycles[$i] - $got[$base].cycles[$i]) ($e.cycles[$i] - $exp[$base].cycles[$i])
    }
}
if ($wrong) { Write-Host "vm6747 said:`n$($said -join "`n")" }
Write-Host "vm6747 sploop: $checks checks, $wrong wrong"
if ($wrong) { exit 1 }
