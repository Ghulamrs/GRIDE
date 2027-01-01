# rotates.s assembled by asm6x: its words must be those cl6x 8.2.2 writes, recorded in rotates.expected.
#   rotates.ps1 [-Bin <folder with asm6x.exe and sim6747.exe>] [-Ti: against the cl6x of CCS 7.4 itself]    Exits 1 on any difference.
param([string]$Bin = (Join-Path $PSScriptRoot '..\..\..\..\GRIDEd\x64\Release'), [switch]$Ti)
$ErrorActionPreference = 'Stop'
$src = Join-Path $PSScriptRoot 'rotates.s'; $w = Join-Path $env:TEMP 'asm6x-tests'
New-Item -ItemType Directory -Force $w | Out-Null
$words = { param($o) @(& (Join-Path $Bin 'sim6747.exe') --dis $o | Where-Object { $_ -match '^[0-9a-f]{8} +[0-9a-f]{8} ' } | ForEach-Object { ($_ -split ' +')[1] }) }
if ($Ti) { & 'C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\bin\cl6x.exe' -mv6740 --abi=eabi -q --no_compress -c $src "--output_file=$w\rotates-ti.obj"; $want = @(& $words "$w\rotates-ti.obj") }
else { $want = @(Get-Content (Join-Path $PSScriptRoot 'rotates.expected') | Where-Object { $_ }) }
& (Join-Path $Bin 'asm6x.exe') --no_compress $src -o "$w\rotates.obj"
if ($LASTEXITCODE -ne 0) { 'asm6x failed'; exit 1 }
$got = @(& $words "$w\rotates.obj"); $bad = 0
for ($i = 0; $i -lt [Math]::Max($want.Count, $got.Count); $i++) { if ("$($want[$i])" -cne "$($got[$i])") { $bad++; "word $($i + 1): $($got[$i]), cl6x $($want[$i])" } }
"asm6x rotates: $($want.Count) words, $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
