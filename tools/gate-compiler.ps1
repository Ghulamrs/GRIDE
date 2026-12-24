<#
gate-compiler.ps1 - the one gate every release of cpp11 or c90 must pass (phase S2 of the compiler study; WP6.2)

  powershell -File tools\gate-compiler.ps1 -Compiler cpp11                      the compiler of this tree's build
  powershell -File tools\gate-compiler.ps1 -Compiler cpp11 -Exe D:\try\cpp11.exe   a candidate in its place
  ... -Only contract,random      some of the checks (nothing is written to gate-results: that is for a whole gate)

It copies the tools of -Bin into a folder of its own, puts the candidate among them, and in order:
  contract   --version names the tool and a number; a refused file gives file:line:col: error: and exit 1 and writes
             nothing; -S -o writes the named file and no other, for the C6747 and for Windows. It stops here on a failure.
  compatible the candidate and the tools beside it go together by compatibility.json's "interfaces" (gride-plan -compat,
             compile 1.19): what it needs of the assembler, the runtime and the debugger they have. It stops here too,
             and where that could not be checked (compile 1.20: a file of -Bin that does not read, no tool's version).
  runtimes   grt and RTS6x built anew by the candidate, in the copy: the tree's own libraries are not touched
  the suites side by side, -Parallel at a time, each with a TEMP of its own:
             own (cpp11: conformance on Windows; c90: run-c90), own-c6747 (cpp11), examples, rts6x, grt-complete,
             grt-conformance, volatile (cpp11), random (seeds 1 to -Seeds against cl's output, this compiler's builds)
  speed      after the suites, one at a time: the programs the candidate makes (speed: toolchain\Compilers\speed\loss.ps1 -
             cycles on the C6747, time beside cl on Windows) and its own time to compile (compile-time: compile-time.ps1 -
             processor time beside cl's), each held against its baseline there. Slower than the baseline by more than
             the tolerance, in two measurements, fails the gate; a version meant to be the new mark is accepted with
             the two scripts' -Accept. Run them alone (-Only speed,compile-time) where the machine was busy.
A program the antivirus holds is said and is not a failure of the compiler; run that suite again.
The result: gate-results\<compiler>-<version>.json - version, hash, date, and each check's verdict and last words.
Exit 0 when everything passed, 1 when not, 2 when it could not run.
#>
param(
    [Parameter(Mandatory = $true)][ValidateSet('cpp11', 'c90')][string]$Compiler,
    [string]$Exe = '',
    [string]$Bin = '',            # GRIDEd\x64\Release of this tree
    [string]$Work = (Join-Path $env:TEMP "gate-$Compiler"),
    [string]$Results = '',        # gate-results of this tree
    [string[]]$Only = @(),
    [int]$Seeds = 24,
    [int]$Parallel = 4
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
# not among the param's defaults: Windows PowerShell has no $PSScriptRoot there under -File
if (-not $Bin) { $Bin = Join-Path $root 'GRIDEd\x64\Release' }
if (-not $Results) { $Results = Join-Path $root 'gate-results' }
$Bin = (Resolve-Path $Bin).Path
if ($Exe) { if (-not (Test-Path $Exe)) { "gate: no $Exe"; exit 2 }; $Exe = (Resolve-Path $Exe).Path } else { $Exe = Join-Path $Bin "$Compiler.exe" }
$Only = @($Only | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
function Wanted([string]$name) { $Only.Count -eq 0 -or @($Only | Where-Object { $name -like "$_*" }).Count -gt 0 }

# ---- the copy: a mark says the folder is the gate's, so that nothing else is ever emptied
$mark = Join-Path $Work 'gate-compiler.mark'
if ((Test-Path $Work) -and (Get-ChildItem $Work -Force | Select-Object -First 1)) {
    if (-not (Test-Path $mark)) { "gate: $Work is not empty and not the gate's - name another -Work"; exit 2 }
    Remove-Item $Work -Recurse -Force
}
$tools = Join-Path $Work 'bin'
New-Item -ItemType Directory -Force $tools | Out-Null
Set-Content $mark 'made by tools\gate-compiler.ps1; emptied by its next run'
Get-ChildItem $Bin -File | Where-Object { $_.Extension -in '.exe', '.dll', '.json' -and $_.Name -ne 'GRIDE.exe' } | Copy-Item -Destination $tools
foreach ($d in 'lib', 'include', 'share') { if (Test-Path (Join-Path $Bin $d)) { Copy-Item (Join-Path $Bin $d) $tools -Recurse } }
$cc = Join-Path $tools "$Compiler.exe"
Copy-Item $Exe $cc -Force
$checks = New-Object System.Collections.ArrayList
$begun = Get-Date
$version = ''
function Note([string]$name, [bool]$ok, [int]$seconds, [string]$said) {
    [void]$checks.Add([pscustomobject]@{ check = $name; passed = $ok; seconds = $seconds; said = $said })
    Write-Host ("{0,-6} {1,-16} {2,5}s  {3}" -f $(if ($ok) { 'ok' } else { 'FAILED' }), $name, $seconds, $said)
}
function Finish {
    $failed = @($checks | Where-Object { -not $_.passed }).Count
    $verdict = [ordered]@{ compiler = $Compiler; version = $version; passed = ($failed -eq 0); date = $begun.ToString('yyyy-MM-dd HH:mm')
        sha256 = (Get-FileHash $cc -Algorithm SHA256).Hash.ToLower(); minutes = [math]::Round(((Get-Date) - $begun).TotalMinutes, 1); checks = $checks }
    if ($Only.Count -eq 0 -and $version) {
        New-Item -ItemType Directory -Force $Results | Out-Null
        $file = Join-Path (Resolve-Path $Results).Path "$Compiler-$version.json"
        [IO.File]::WriteAllText($file, (($verdict | ConvertTo-Json -Depth 4) -replace "`r`n", "`n") + "`n")
        "written: $file"
    }
    if ($failed) { "gate: $Compiler $version FAILED - $failed of $($checks.Count) checks (logs: $Work\logs)"; exit 1 }
    "gate: $Compiler $version passed $($checks.Count) checks in $($verdict.minutes) minutes"
    # by its text: ConvertFrom-Json refuses the file, whose tables hold both -L and -l
    $said = Get-Content (Join-Path $root 'common\toolchain.json') -Raw
    $tested = $(if ($said -match "(?s)`"$Compiler`": \{\s*`"name`".*?`"tested`": `"([\d.]+)`"") { $Matches[1] } else { 'nothing' })
    if ($Only.Count -eq 0 -and $tested -ne $version) { "gate: now set `"tested`" of $Compiler in common\toolchain.json to $version (it says $tested)" }
    exit 0
}

# ---- the contract
function Compile([string]$folder, [string[]]$arguments) {
    # by cmd's redirection: Windows PowerShell makes an error of a native program's stderr
    $line = ($arguments | ForEach-Object { if ($_ -match '[\s"]') { '"' + $_ + '"' } else { $_ } }) -join ' '
    Push-Location $folder
    try { & cmd.exe /d /c "`"`"$cc`" $line >said.txt 2>&1`""; $code = $LASTEXITCODE } finally { Pop-Location }
    $said = @(Get-Content (Join-Path $folder 'said.txt') -Encoding UTF8)
    Remove-Item (Join-Path $folder 'said.txt')
    [pscustomobject]@{ code = $code; said = $said; files = @(Get-ChildItem $folder | ForEach-Object Name | Sort-Object) }
}
$ext = $(if ($Compiler -eq 'cpp11') { 'cpp' } else { 'c' })
$wrong = @()
$c = Join-Path $Work 'contract'; New-Item -ItemType Directory $c | Out-Null
$v = Compile $c @('--version')
if ($v.code -eq 0 -and "$($v.said[0])" -match "^$Compiler (\d+\.\d+)\b") { $version = $Matches[1] } else { $wrong += "--version says '$($v.said[0])' (exit $($v.code)), not '$Compiler <number>'" }
Set-Content (Join-Path $c "good.$ext") "int twice(int x) { return x + x; }" -Encoding Ascii
Set-Content (Join-Path $c "bad.$ext") "int twice(int x)`n{ return y; }" -Encoding Ascii
foreach ($arch in 'tms6747', 'x86_64-windows') {
    if ($wrong) { break }
    $b = Compile $c @('-S', "bad.$ext", '-o', 'bad.s', '-arch', $arch)
    if ($b.code -ne 1) { $wrong += "$arch`: a refused file ends with $($b.code), not 1" }
    if (-not ($b.said -match "bad\.$ext`:2:\d+: error: ")) { $wrong += "$arch`: a refused file's message is not file:line:col: error: - $($b.said[0])" }
    if ($b.files -contains 'bad.s') { $wrong += "$arch`: a refused file left bad.s" }
    $g = Compile $c @('-S', "good.$ext", '-o', "named-$arch.s", '-arch', $arch)
    $more = @($g.files | Where-Object { $_ -notin "good.$ext", "bad.$ext", 'named-tms6747.s', 'named-x86_64-windows.s' })
    if ($g.code -ne 0 -or $g.files -notcontains "named-$arch.s") { $wrong += "$arch`: -S -o wrote no named-$arch.s (exit $($g.code))" }
    if ($more) { $wrong += "$arch`: -S -o wrote $($more -join ', ') too" }
}
Note 'contract' ($wrong.Count -eq 0) ([int]((Get-Date) - $begun).TotalSeconds) $(if ($wrong) { $wrong -join '; ' } else { "$Compiler $version" })
if ($wrong) { Finish }

# ---- the parts together (compile 1.19): the candidate among the tools of -Bin, held to each other by the
# "interfaces" of their compatibility.json - what the candidate needs of the assembler, the runtime and the debugger.
# The copy above takes every .json of -Bin, compatibility.json with toolchain.json. A NOT CHECKED: line (compile 1.20)
# is a failure as a NOT COMPATIBLE: one is - one of the two files does not read, or no tool said its version
$plan = Join-Path $tools 'gride-plan.exe'
if ((Wanted 'compatible') -and (Test-Path $plan)) {
    $since = Get-Date
    $said = @(& { $ErrorActionPreference = 'Continue'; & $plan -compat -tools $tools 2>&1 } | ForEach-Object { "$_" })
    $apart = @($said | Where-Object { $_ -like 'NOT COMPATIBLE:*' -or $_ -like 'NOT CHECKED:*' })
    $asked = @($said | Where-Object { $_ -match '^\s+(needs|has) level' }).Count -gt 0
    # a block before 1.19 has no -compat and prints its usage: not a failure of the compiler
    if ($asked -or $apart) { Note 'compatible' ($LASTEXITCODE -eq 0 -and -not $apart) ([int]((Get-Date) - $since).TotalSeconds) $(if ($apart) { $apart -join '; ' } else { "$($said[-1])" }) }
    if ($apart) { Finish }
}

# ---- the jobs: a script each, run by a PowerShell of its own with a TEMP of its own
$logs = Join-Path $Work 'logs'; New-Item -ItemType Directory $logs | Out-Null
function Q([string]$s) { "'" + $s.Replace("'", "''") + "'" }
function Run-All($jobs, [int]$atOnce) {
    $waiting = New-Object System.Collections.Queue
    foreach ($j in $jobs) { if (Wanted $j.name) { $waiting.Enqueue($j) } }
    $running = @()
    while ($waiting.Count -or $running.Count) {
        while ($waiting.Count -and $running.Count -lt $atOnce) {
            $j = $waiting.Dequeue()
            $temp = Join-Path $Work "t\$($j.name)"; New-Item -ItemType Directory -Force $temp | Out-Null
            $script = Join-Path $logs "$($j.name).ps1"
            Set-Content $script -Encoding UTF8 ("`$env:TEMP = `$env:TMP = $(Q $temp)`r`nSet-Location $(Q $temp)`r`nImport-Module Microsoft.PowerShell.Utility`r`n`$global:LASTEXITCODE = 0`r`n" + $j.run + "`r`nexit `$LASTEXITCODE")
            $p = Start-Process powershell.exe -ArgumentList "-NoProfile -ExecutionPolicy Bypass -File `"$script`"" -PassThru -WindowStyle Hidden `
                -RedirectStandardOutput (Join-Path $logs "$($j.name).log") -RedirectStandardError (Join-Path $logs "$($j.name).err")
            [void]$p.Handle      # kept, or ExitCode is lost
            $running += [pscustomobject]@{ job = $j; process = $p; since = Get-Date }
        }
        Start-Sleep -Milliseconds 300
        foreach ($r in @($running | Where-Object { $_.process.HasExited })) {
            $out = @(Get-Content (Join-Path $logs "$($r.job.name).log") | Where-Object { $_.Trim() })
            $ok = $r.process.ExitCode -eq 0
            $last = "$($out | Select-Object -Last 1)".Trim()
            if ($r.job.judge) { $ok, $last = & $r.job.judge $out $ok }
            if (-not $ok -and -not $last) { $last = "$(Get-Content (Join-Path $logs "$($r.job.name).err") | Select-Object -First 1)" }
            Note $r.job.name $ok ([int]((Get-Date) - $r.since).TotalSeconds) $last
        }
        $running = @($running | Where-Object { $_ -and -not $_.process.HasExited })
    }
}

# ---- the runtimes, built by the candidate into the copy
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = $(if (Test-Path $vswhere) { & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\amd64\MSBuild.exe' | Select-Object -First 1 })
if (-not $msbuild) { 'gate: no MSBuild found - the runtimes cannot be built'; exit 2 }
function Library([string]$name, [string]$project) {
    # the slash before a closing quote is doubled: MSBuild would read \" as a quote
    $line = "& $(Q $msbuild) $(Q (Join-Path $root $project)) -t:Rebuild -m -v:m -nologo -p:Configuration=Release -p:Platform=x64 '-p:OutDir=$tools\\' '-p:IntDir=$Work\obj-$name\\' '-p:SolutionDir=$root\\' -p:SolutionName=GRIDE3"
    @{ name = "runtime-$name"; run = $line; judge = { param($out, $ok) $e = @($out | Where-Object { $_ -match ': error ' }); $ok, $(if ($e) { $e[0].Trim() } elseif ($ok) { 'built by the candidate' } else { "$($out | Select-Object -Last 1)" }) } }
}
if (@($Only | Where-Object { $_ -ne 'contract' }).Count -or $Only.Count -eq 0) {
    Run-All @((Library 'grt' 'toolchain\Windows\RT\grt.vcxproj'), (Library 'rts6x' 'toolchain\TI\RTS6x\rts6x.vcxproj')) 2
    if (@($checks | Where-Object { -not $_.passed }).Count) { Finish }
}

# ---- the suites, the longest first
$suite = 'toolchain\Compilers\C++Optimize\tests'
function Script([string]$path, [string]$arguments) { "& $(Q (Join-Path $root $path)) $arguments" }
$last = { param($out, $ok) $said = @($out | Where-Object { $_ -match '\d' }); $ok, "$($said | Select-Object -Last 1)".Trim() }
$counts = { param($out, $ok) $said = @($out | Where-Object { $_ -match '^(pos|neg|neg-warn) O\d: |^regressed against' }); $ok, ($said -join '; ') }
$jobs = @()
if ($Compiler -eq 'cpp11') {
    $jobs += @{ name = 'own-c6747'; run = (Script "$suite\conformance\run-conformance-c6747.ps1" "-Cpp11 $(Q $cc) -Out (Join-Path `$env:TEMP 'out') -Shards 8"); judge = $counts }
    $jobs += @{ name = 'own'; run = (Script "$suite\conformance\run-conformance.ps1" "-Cpp11 $(Q $cc) -Levels '-O0,-O1,-O2' -CompileSecs 240 -Out (Join-Path `$env:TEMP 'out')"); judge = $counts }
} else {
    $jobs += @{ name = 'own'; run = (Script 'toolchain\Compilers\Compiler-Ci\tests\run-c90.ps1' "-Bin $(Q $tools) -Out (Join-Path `$env:TEMP 'out')") }
}
# Black's programs of the first census, where this machine still has them, are what the outputs are compared with;
# thirdparty-mathx has no fixed output (its two rows differ on every run)
# In parts that run side by side: cppparse takes three quarters of the time and compilerpp most of the rest
$examples = Join-Path $root 'examples\projects'
$others = @(Get-ChildItem $examples -Directory | ForEach-Object Name | Where-Object { $_ -notin 'cppparse', 'compilerpp' } | ForEach-Object { $_; "$($_)_*" })
foreach ($part in @{ name = 'cppparse-debug'; only = @('cppparse'); config = 'Debug' }, @{ name = 'cppparse-release'; only = @('cppparse'); config = 'Release' }, @{ name = 'compilerpp'; only = @('compilerpp') }, @{ name = 'others'; only = $others }) {
    $jobs += @{ name = "examples-$($part.name)"; run = (Script 'common\compile\tests\run-examples.ps1' "-Tools $(Q $tools) -Examples $(Q $examples) -Only $(Q ($part.only -join ',')) -Configuration $(if ($part.config) { $part.config } else { 'Both' }) -Black $(Q (Join-Path $env:TEMP 'gcensus\w\Black')) -Work (Join-Path `$env:TEMP 'w')")
    judge = { param($out, $ok)
        $sum = "$($out | Where-Object { $_ -match '^\d+ builds: ' } | Select-Object -Last 1)"
        $differ = @($out | Where-Object { $_ -cmatch 'OUTPUT' -and $_ -notmatch 'thirdparty-mathx' })
        ($sum -match '^\d+ builds: [1-9]\d* built, 0 failed' -and $differ.Count -eq 0), $(if ($differ) { "$sum - $($differ[0].Trim())" } else { $sum }) } }
}
$jobs += @{ name = 'rts6x'; run = (Script 'toolchain\TI\RTS6x\tests\c6747.ps1' "-Bin $(Q $tools)") }
# cmath_c99_names is known to differ from Microsoft's runtime: acosh(2.0) by one unit in its last place (the suite's README)
$jobs += @{ name = 'grt-conformance'; run = (Script 'toolchain\Windows\RT\tests\conformance.ps1' "-Bin $(Q $tools) -CompileSecs 240")
    judge = { param($out, $ok)
        $new = @($out | Where-Object { $_ -match '^\s+O\d ' -and $_ -notmatch 'l7a/cmath/cmath_c99_names' })
        $sum = "$($out | Where-Object { $_ -match '^O2: ' } | Select-Object -Last 1)"
        ($sum -and $new.Count -eq 0), $(if ($new) { "$($new.Count) verdicts differ from Microsoft's CRT - $($new[0].Trim())" } else { "$sum, none new" }) } }
$jobs += @{ name = 'grt-complete'; run = (Script 'toolchain\Windows\RT\tests\completeness.ps1' "-Bin $(Q $tools)") }
if ($Compiler -eq 'cpp11') { $jobs += @{ name = 'volatile'; run = (Script "$suite\volatile\run-volatile-c6747.ps1" "-Cpp11 $(Q $cc)"); judge = $last } }
if ($Compiler -eq 'cpp11') { $jobs += @{ name = 'code-section'; run = (Script "$suite\code-section\run-code-section-c6747.ps1" "-Cpp11 $(Q $cc)"); judge = $last } }
$bash = @("$env:ProgramFiles\Git\bin\bash.exe") + @(Get-Command git.exe -ErrorAction SilentlyContinue | ForEach-Object { Join-Path (Split-Path (Split-Path $_.Source)) 'bin\bash.exe' }) | Where-Object { Test-Path $_ } | Select-Object -First 1
if ($bash -and (Get-Command node.exe -ErrorAction SilentlyContinue)) {
    $builds = $(if ($Compiler -eq 'cpp11') { 'cpp11:w:O0 cpp11:w:O1 cpp11:w:O2 cpp11:6:O0 cpp11:6:O1 cpp11:6:O2' } else { 'c90:w:O0 c90:w:O2 c90:6:O0 c90:6:O2' })
    $half = [int][math]::Ceiling($Seeds / 2)
    foreach ($part in @(1, $half), @(($half + 1), $Seeds)) {
        if ($part[0] -gt $part[1]) { continue }
        $jobs += @{ name = "random-$($part[0])-$($part[1])"; run = "`$env:FUZZ_BUILDS = $(Q $builds)`r`n& $(Q $bash) $(Q (Join-Path $root 'toolchain\Compilers\random-check\fuzz.sh').Replace('\', '/')) $($part[0]) $($part[1]) $(Q $tools.Replace('\', '/'))" }
    }
} elseif (Wanted 'random') { Note 'random' $false 0 'Git Bash or node is not here: the random check was not run' }
Run-All $jobs $Parallel

# ---- speed, after the suites and one at a time: what the candidate's programs take to run and what it takes to compile,
# held against the baselines kept in toolchain\Compilers\speed. A loss is a failure of the gate (the user, 2026-12-23:
# "more focus on speed loss checking")
$slow = { param($out, $ok)
    $lost = @($out | Where-Object { $_ -cmatch 'SLOWER' })
    $said = "$($out | Where-Object { $_ -match '\d' } | Select-Object -Last 1)".Trim()
    $ok, $(if ($lost) { "$said - $($lost[0].Trim())" } else { $said }) }
$speed = Join-Path $root 'toolchain\Compilers\speed'
if (Test-Path (Join-Path $speed 'loss.ps1')) {
    Run-All @(@{ name = 'speed'; run = (Script 'toolchain\Compilers\speed\loss.ps1' "-Bin $(Q $tools) -Compiler $Compiler -Out (Join-Path `$env:TEMP 'out')"); judge = $slow },
              @{ name = 'compile-time'; run = (Script 'toolchain\Compilers\speed\compile-time.ps1' "-Bin $(Q $tools) -Compiler $Compiler -Out (Join-Path `$env:TEMP 'out')"); judge = $slow }) 1
}
Finish
