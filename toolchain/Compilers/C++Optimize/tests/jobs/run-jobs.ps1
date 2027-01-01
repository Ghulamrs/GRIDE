<#
  run-jobs.ps1 - cpp11 and c90 write the same text however many jobs run at once: twelve copies of jobs.c are
  compiled with -j 12 and each copy must equal the text of jobs.c compiled alone, for x86_64-windows and tms6747
  at -O2, forty times over.

    .\run-jobs.ps1 [-Tools <folder of cpp11.exe and c90.exe>] [-Rounds 40]

  Exit 1 when a copy differs or a compile fails.
#>
param([string]$Tools = (Join-Path $PSScriptRoot "..\..\..\..\..\GRIDEd\x64\Release"), [int]$Rounds = 40)
$Tools = (Resolve-Path $Tools).Path
$work = Join-Path $env:TEMP 'gride-jobs'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
$copies = 1..12 | ForEach-Object { "j$_.c" }
Copy-Item (Join-Path $PSScriptRoot 'jobs.c') (Join-Path $work 'one.c')
foreach ($c in $copies) { Copy-Item (Join-Path $work 'one.c') (Join-Path $work $c) }
function Text([string]$file) { ((Get-Content $file) -join "`n") -replace '\bj\d+\.', 'one.' }
$bad = 0
Push-Location $work
foreach ($cc in 'cpp11', 'c90') {
    foreach ($target in 'x86_64-windows', 'tms6747') {
        $flags = @('-nologo', '-arch', $target, '-O2', '-S'); if ($cc -eq 'cpp11') { $flags += '-xc++' }
        $exe = Join-Path $Tools "$cc.exe"
        $said = @(& $exe @flags one.c -o one.txt 2>&1)
        if ($LASTEXITCODE -ne 0) { "FAIL  $cc $target alone: $($said | Select-Object -First 1)"; $bad++; continue }
        $want = Text 'one.txt'; $off = 0
        for ($r = 0; $r -lt $Rounds; $r++) {
            Remove-Item j*.s, j*.asm -ErrorAction SilentlyContinue
            $said = @(& $exe @flags -j 12 @copies 2>&1)
            $made = @(Get-ChildItem j*.s, j*.asm -ErrorAction SilentlyContinue)
            if ($LASTEXITCODE -ne 0 -or $made.Count -ne $copies.Count) { $off++; continue }
            foreach ($m in $made) { if ((Text $m.FullName) -cne $want) { $off++; break } }
        }
        if ($off) { "FAIL  $cc ${target}: $off of $Rounds rounds not as compiled alone"; $bad++ } else { "ok    $cc $target" }
    }
}
Pop-Location
Remove-Item $work -Recurse -Force
if ($bad) { exit 1 }
