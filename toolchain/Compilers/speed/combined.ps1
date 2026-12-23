<#
  combined.ps1 - a project of C and C++ files together, built by the block, beside the same C built as a C project.

  One compiler to a project: a project with any C++ source has every file compiled by cpp11, its .c files read as C++
  (compile 1.12); a project of .c files alone is c90's. This script makes both projects of kernels.c - "conly"
  (kernels.c) and "combined" (kernels.c and tally.cpp) - plans each with gride-plan for Windows and the C6747 at -O1
  and -O2, and checks that
    - conly's compile step is c90's, and both of combined's are cpp11's, kernels.c with -xc++, for the reason the
      plan gives ("a C++ project ... so its .c files are C++ too");
    - both build and run, the thirteen checksums are the same in the two, and combined says its C++ file's line first;
  and prints the thirteen programs' times in the two - microseconds on Windows (the least of -Rounds runs of 25),
  cycles on the C6747 (sim6747) - with combined's time beside conly's: under 1, cpp11 made the faster program.

    .\combined.ps1 [-Bin <toolchain with gride-plan>] [-Rounds 3] [-Out <folder>]
  Exit code 1 when a check fails.
#>
param([string]$Bin = "", [int]$Rounds = 3, [string]$Out = (Join-Path $env:TEMP 'gride-combined'))
$ErrorActionPreference = 'Stop'
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\GRIDEd\x64\Release')).Path }
$plan = Join-Path $Bin 'gride-plan.exe'; $sim = Join-Path $Bin 'sim6747.exe'
if (-not (Test-Path $plan)) { throw "no gride-plan.exe in $Bin" }
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory $Out | Out-Null
$failed = 0
function Say([bool]$ok, [string]$what, [string]$detail = '') { if ($ok) { "ok     $what" } else { "FAILED $what"; if ($detail) { "       $detail" }; $script:failed++ } }
function Run([string]$exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'
    $o = @(& $exe @a 2>&1 | ForEach-Object { "$_" })
    [pscustomobject]@{ Code = $LASTEXITCODE; Lines = $o }
}

$rows = New-Object System.Collections.ArrayList
foreach ($level in 1, 2) {
    foreach ($name in 'conly', 'combined') {
        $dir = Join-Path $Out "O$level\$name"; New-Item -ItemType Directory $dir -Force | Out-Null
        Copy-Item (Join-Path $PSScriptRoot 'kernels.c') $dir
        $sources = '"*.c"'
        if ($name -eq 'combined') { Copy-Item (Join-Path $PSScriptRoot 'tally.cpp') $dir; $sources = '"*.c", "*.cpp"' }
        $pro = Join-Path $dir "$name.pro"
        @("{", "  `"name`": `"$name`",", "  `"groups`": { `"Sources`": [$sources] },", "  `"build`": { `"target`": `"$name`", `"groups`": [`"Sources`"] },",
          "  `"options`": { `"release`": { `"c.opt`": `"-O$level`", `"cxx.opt`": `"-O$level`" } },", "  `"toolchain`": `"auto`"", "}") | Set-Content -Encoding ASCII $pro
        foreach ($target in 'windows', 'tms6747') {
            $common = @($pro, '-config', 'Release', '-target', $target, '-no-settings', '-tools', $Bin)
            $steps = (Run $plan ($common + '-steps')).Lines
            $compiles = @(for ($i = 0; $i -lt $steps.Count; $i++) { if ($steps[$i] -match "^step`tcompile`t(\S+)") { [pscustomobject]@{ tool = $Matches[1]; cmd = $steps[$i + 1]; why = $steps[$i + 2] } } })
            $program = ($steps | Where-Object { $_ -match "^program`t" }) -replace "^program`t", ''
            $tag = "$target -O$level $name"
            if ($name -eq 'conly') {
                Say ($compiles.Count -eq 1 -and $compiles[0].tool -eq 'c90' -and $compiles[0].cmd -match " -O$level( |$)") "$($tag): kernels.c is c90's, at -O$level" ($compiles | Out-String)
            } else {
                $k = $compiles | Where-Object { $_.cmd -match 'kernels\.c ' }; $t = $compiles | Where-Object { $_.cmd -match 'tally\.cpp ' }
                Say ($compiles.Count -eq 2 -and $k.tool -eq 'cpp11' -and $t.tool -eq 'cpp11' -and $k.cmd -match ' -xc\+\+' -and $t.cmd -notmatch ' -xc\+\+' -and $k.cmd -match " -O$level( |$)") "$($tag): both files are cpp11's, kernels.c as C++ (-xc++), at -O$level" ($compiles | Out-String)
                Say ($k.why -match 'a C\+\+ project \(tally\.cpp is C\+\+\), so its \.c files are C\+\+ too') "$($tag): the plan says why" $k.why
            }
            $b = Run $plan ($common + '-build')
            Say ($b.Code -eq 0 -and $program -and (Test-Path $program)) "$($tag): built" (($b.Lines | Select-Object -Last 6) -join "`n       ")
            if ($b.Code -ne 0 -or -not $program -or -not (Test-Path $program)) { continue }
            $best = [ordered]@{}; $sum = @{}; $first = ''
            $n = if ($target -eq 'windows') { $Rounds } else { 1 }
            for ($r = 0; $r -lt $n; $r++) {
                $o = if ($target -eq 'windows') { (Run $program @()).Lines } else { (Run $sim @('--run', $program)).Lines }
                if ($r -eq 0) { $first = $o[0] }
                foreach ($line in ($o | Where-Object { $_ -match '^\w+ \d+ [\d.]+$' })) {
                    $p, $s, $t = $line -split ' '
                    $sum[$p] = $s; if (-not $best.Contains($p) -or [double]$t -lt $best[$p]) { $best[$p] = [double]$t }
                }
            }
            Say ($best.Count -eq 13) "$($tag): ran, thirteen programs" "$($best.Count) lines"
            if ($name -eq 'combined') { Say ($first -eq 'combined: kernels.c compiled as C++ beside tally.cpp') "$($tag): the C++ file's object was made before main" $first }
            foreach ($p in $best.Keys) { [void]$rows.Add([pscustomobject]@{ target = $target; level = $level; project = $name; program = $p; checksum = $sum[$p]; time = $best[$p] }) }
        }
    }
}
$rows | Export-Csv (Join-Path $Out 'combined.tsv') -Delimiter "`t" -NoTypeInformation -Encoding UTF8
foreach ($g in ($rows | Group-Object target, level, program)) {
    $same = @($g.Group.checksum | Sort-Object -Unique).Count -eq 1 -and $g.Count -eq 2
    if (-not $same) { Say $false "$($g.Name): the two projects' checksums" (($g.Group | ForEach-Object { "$($_.project)=$($_.checksum)" }) -join ' ') }
}
Say (-not ($rows | Group-Object target, level, program | Where-Object { @($_.Group.checksum | Sort-Object -Unique).Count -ne 1 })) "the same checksums in the C project and the combined one, everywhere"

foreach ($v in 'c90', 'cpp11', 'gride-plan') { (Run (Join-Path $Bin "$v.exe") @('--version')).Lines[0] }
foreach ($target in 'windows', 'tms6747') {
    ""; "$target ($(if ($target -eq 'windows') { 'microseconds' } else { 'cycles' })): the C project by c90, the combined project by cpp11, and combined beside C"
    '{0,-12}{1,14}{2,14}{3,8}{4,14}{5,14}{6,8}' -f '', 'c90 -O1', 'cpp11 -O1', '', 'c90 -O2', 'cpp11 -O2', ''
    $logs = @{ 1 = @(); 2 = @() }
    foreach ($p in @($rows.program | Select-Object -Unique)) {
        $line = '{0,-12}' -f $p
        foreach ($level in 1, 2) {
            $c = ($rows | Where-Object { $_.target -eq $target -and $_.level -eq $level -and $_.program -eq $p -and $_.project -eq 'conly' }).time
            $x = ($rows | Where-Object { $_.target -eq $target -and $_.level -eq $level -and $_.program -eq $p -and $_.project -eq 'combined' }).time
            if ($c -and $x) { $logs[$level] += [Math]::Log($x / $c); $line += '{0,14:N1}{1,14:N1}{2,8:N2}' -f $c, $x, ($x / $c) } else { $line += '{0,14}{1,14}{2,8}' -f '-', '-', '-' }
        }
        $line
    }
    '{0,-12}{1,14}{2,14}{3,8:N2}{4,14}{5,14}{6,8:N2}' -f 'together', '', '', [Math]::Exp(($logs[1] | Measure-Object -Average).Average), '', '', [Math]::Exp(($logs[2] | Measure-Object -Average).Average)
}
""; if ($failed) { "combined: $failed FAILED"; exit 1 } else { "combined: every check passed" }
