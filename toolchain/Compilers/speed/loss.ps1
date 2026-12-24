<#
  loss.ps1 - has a compiler lost speed? The programs of speed.ps1, measured again and held against baseline.tsv.

  speed.ps1 builds kernels.c and library.cpp with GRIDE's compilers, cl and cl6x, and measures each program. From its
  speed.tsv this script takes one figure a program for each of GRIDE's builds:
    on the C6747   the cycles sim6747 counts - exact: the same on every machine and in every run;
    on Windows     the time beside cl's at the same level (cl /O1 or /O2 = 1.00) - a ratio, so that the machine's own
                   speed falls out of it. The time is the median of -Rounds (25) runs of the program, not the least
                   that speed.ps1's tables show: where a program lies in memory moves some of them by a tenth and
                   more from one run to the next, and the least is then one lucky run in forty - no mark to hold a
                   compiler to. The ratio of the medians still wavers by a few hundredths.
  and holds it against the same row of baseline.tsv, the figures of the last version that was accepted. A program is
  SLOWER when its figure is above the baseline's by more than the tolerance: -Cycles (0.1 %) on the C6747, -Windows
  (10 %) on Windows - where the programs found slower are measured a second time, and one counts only if it is slower
  both times. FASTER is said in the same way and is no failure. A program the baseline does not have is said as new.

    .\loss.ps1 [-Bin <toolchain>] [-Compiler c90|cpp11] [-Rounds 25] [-Out <folder>] [-Accept]
  -Compiler   only that compiler's rows are judged (the gate's use); without it, both compilers'
  -Accept     this run's figures go into baseline.tsv - after a version meant to be the new mark. The mark moves one
              way only: a row is written where the program is new or its figure is better than the one there, and
              the others stay, so that small losses cannot add up from version to version. The rows of a compiler
              that was not judged stay as they are. A run that found a program slower accepts nothing. -Force
              with it writes every figure of this run, slower ones too.
  Exit 0: nothing is slower. 1: a program is slower, or checksums differ. 2: it could not measure.
#>
param([string]$Bin = '', [ValidateSet('', 'c90', 'cpp11')][string]$Compiler = '', [int]$Rounds = 25,
      [string]$Out = (Join-Path $env:TEMP 'gride-speed-loss'), [double]$Cycles = 0.001, [double]$Windows = 0.10,
      [string]$Baseline = '', [switch]$Accept, [switch]$Force)
$ErrorActionPreference = 'Stop'
# not among the param's defaults: Windows PowerShell has no $PSScriptRoot there under -File
if (-not $Baseline) { $Baseline = Join-Path $PSScriptRoot 'baseline.tsv' }
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\GRIDEd\x64\Release')).Path }
$Bin = (Resolve-Path $Bin).Path
New-Item -ItemType Directory -Force $Out | Out-Null
$plain = [Globalization.CultureInfo]::InvariantCulture
function Number([string]$s) { [double]::Parse($s.Replace(',', '.'), $plain) }

# one run of speed.ps1: its rows, or nothing where it could not measure. Its own words go to <name>.log
function Measured([string]$name) {
    # line by line into a list: what it said before an error stays said. Its "exit 1" (checksums differ) ends
    # speed.ps1 alone; the verdict here is by its words and its speed.tsv, not by its exit code
    $said = New-Object System.Collections.ArrayList
    try { & (Join-Path $PSScriptRoot 'speed.ps1') -Bin $Bin -Rounds $Rounds -Out (Join-Path $Out $name) | ForEach-Object { [void]$said.Add("$_") } }
    catch { [void]$said.Add("speed.ps1: $_") }
    Set-Content (Join-Path $Out "$name.log") $said -Encoding UTF8
    $differ = @($said | Where-Object { $_ -like 'CHECKSUMS DIFFER:*' })
    if ($differ) { $differ | ForEach-Object { Write-Host $_ }; $script:could = 1; return $null }
    $tsv = Join-Path (Join-Path $Out $name) 'speed.tsv'
    if (-not (Test-Path $tsv)) { Write-Host "loss: speed.ps1 did not measure - $($said | Select-Object -Last 1)"; $script:could = 2; return $null }
    $rows = @(Import-Csv $tsv -Delimiter "`t")
    if ($rows.Count -and -not $rows[0].median) { Write-Host 'loss: speed.tsv has no median - this speed.ps1 is an older one'; $script:could = 2; return $null }
    , $rows
}

# a figure a program of each of GRIDE's builds: cycles, or the time beside cl's
function Figures($rows) {
    $cl = @{}
    foreach ($r in $rows) { if ($r.target -eq 'windows' -and $r.build -like 'cl /O*') { $cl["$($r.source)`t$($r.program)`t$($r.build)"] = Number $r.median } }
    $f = [ordered]@{}
    foreach ($r in $rows) {
        if ($r.build -notmatch '^(c90|cpp11) -O(\d)$') { continue }
        $who = $Matches[1]; $level = $Matches[2]
        if ($Compiler -and $who -ne $Compiler) { continue }
        $key = "$($r.target)`t$($r.source)`t$($r.build)`t$($r.program)"
        if ($r.target -eq 'c6747') { $f[$key] = Number $r.time }      # the cycles: time and median are the same
        else {
            $ref = $cl["$($r.source)`t$($r.program)`tcl /O$level"]
            if ($ref) { $f[$key] = (Number $r.median) / $ref }
        }
    }
    $f
}
function Tolerance([string]$key) { if ($key.StartsWith('c6747')) { $Cycles } else { $Windows } }
function Shown([string]$key, [double]$x) { if ($key.StartsWith('c6747')) { '{0:N0} cycles' -f $x } else { ('{0:N2}' -f $x) + ' beside cl' } }

$could = 0
$first = Measured 'run1'
if ($null -eq $first) { exit $could }
$now = Figures $first
if ($now.Count -eq 0) { 'loss: speed.ps1 measured nothing of GRIDE''s'; exit 2 }

$base = @{}
$kept = @()
if (Test-Path $Baseline) {
    foreach ($b in @(Import-Csv $Baseline -Delimiter "`t")) {
        $base["$($b.target)`t$($b.source)`t$($b.build)`t$($b.program)"] = $b
        if ($Compiler -and -not $b.build.StartsWith("$Compiler ")) { $kept += $b }
    }
}

# the Windows programs over the tolerance, a second time: the smaller figure of the two is the program's
$suspects = @($now.Keys | Where-Object { $_.StartsWith('windows') -and $base[$_] -and $now[$_] -gt (Number $base[$_].figure) * (1 + $Windows) })
if ($suspects.Count) {
    "measured again: $($suspects.Count) Windows program$(if ($suspects.Count -ne 1) { 's' }) over the baseline the first time"
    $second = Measured 'run2'
    if ($null -ne $second) { $again = Figures $second; foreach ($k in $suspects) { if ($again.Contains($k) -and $again[$k] -lt $now[$k]) { $now[$k] = $again[$k] } } }
}

$slower = @(); $faster = @(); $new = @()
foreach ($k in $now.Keys) {
    $target, $source, $build, $program = $k -split "`t"
    if (-not $base[$k]) { $new += $k; continue }
    $was = Number $base[$k].figure
    $by = $now[$k] / $was - 1
    $line = '{0,-8} {1,-12} {2,-10} {3,-12} {4}, the baseline {5} ({6:+0.0;-0.0} %)' -f $target, $source, $build, $program, (Shown $k $now[$k]), (Shown $k $was), (100 * $by)
    if ($by -gt (Tolerance $k)) { $slower += "SLOWER $line" } elseif ($by -lt -(Tolerance $k)) { $faster += "faster $line" }
}
$slower; $faster
foreach ($k in $new) { 'new    ' + ($k -replace "`t", ' ') + ': ' + (Shown $k $now[$k]) }

# the means, a line a target and build: the figures beside the baseline's
foreach ($g in @($now.Keys | Where-Object { $base[$_] } | Group-Object { ($_ -split "`t")[0, 2] -join ' ' })) {
    $logs = @($g.Group | ForEach-Object { [Math]::Log($now[$_] / (Number $base[$_].figure)) })
    '{0,-22} {1,3} programs, {2:N3} of the baseline on the mean' -f $g.Name, $logs.Count, [Math]::Exp(($logs | Measure-Object -Average).Average)
}

$versions = @{}
foreach ($x in 'c90', 'cpp11') {
    $v = "$(& { $ErrorActionPreference = 'Continue'; & (Join-Path $Bin "$x.exe") --version 2>&1 } | Select-Object -First 1)"
    $versions[$x] = $(if ($v -match "^$x (\d+\.\d+)") { $Matches[1] } else { '?' })
}
if ($Accept -and ($slower.Count -eq 0 -or $Force)) {
    $rows = @($kept)
    $moved = 0
    foreach ($k in $now.Keys) {
        $target, $source, $build, $program = $k -split "`t"
        $figure = $(if ($target -eq 'c6747') { $now[$k].ToString('0', $plain) } else { $now[$k].ToString('0.0000', $plain) })
        # better as it is written: a figure the same to the last place written is no new mark
        if ($base[$k] -and -not $Force -and (Number $base[$k].figure) -le (Number $figure)) { $rows += $base[$k]; continue }
        $moved++
        $rows += [pscustomobject]@{ target = $target; source = $source; build = $build; program = $program; figure = $figure
                                    version = $versions[($build -split ' ')[0]]; date = (Get-Date).ToString('yyyy-MM-dd') }
    }
    $text = @("target`tsource`tbuild`tprogram`tfigure`tversion`tdate")
    $text += $rows | Sort-Object target, source, build, program | ForEach-Object { "$($_.target)`t$($_.source)`t$($_.build)`t$($_.program)`t$($_.figure)`t$($_.version)`t$($_.date)" }
    [IO.File]::WriteAllText($Baseline, ($text -join "`r`n") + "`r`n")
    "accepted: $moved of $($now.Count) figures are new marks in $Baseline"
} elseif ($Accept) { 'not accepted: a program is slower (-Force accepts it all the same)' }

$of = @($base.Values | Where-Object { -not $Compiler -or $_.build.StartsWith("$Compiler ") } | ForEach-Object { "$(($_.build -split ' ')[0]) $($_.version)" } | Sort-Object -Unique) -join ', '
"speed: $($now.Count) programs of $(@($versions.Keys | Where-Object { -not $Compiler -or $_ -eq $Compiler } | Sort-Object | ForEach-Object { "$_ $($versions[$_])" }) -join ', ') against the baseline$(if ($of) { " of $of" } else { ' (none yet)' }): $($slower.Count) slower, $($faster.Count) faster, $($new.Count) new"
if ($slower.Count) { exit 1 }
exit 0
