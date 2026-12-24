<#
  compile-time.ps1 - has a compiler become slower at compiling? Fixed sets of sources, compiled to assembly (-S) by
  GRIDE's compilers, the processor time of each set held against baseline-compile.tsv.

  What is measured is the processor time the compiler's own process takes, added up over a set's files - not the time
  on the clock, so that how many compiles run side by side (-AtOnce) does not move it much. Other work on the machine
  still does (heavy work took the yardstick from 144 seconds to 244 in one run): measure where the machine is quiet.
  To take the machine's own speed out of it, a set's figure is that time beside a yardstick measured in the
  same run: Microsoft's cl compiling the cppparse example's sources (/O2 /c, on one thread a compile as GRIDE's
  compilers work: /cgthreads1). 1.00 is "as long as cl takes over cppparse".

  The compiles run on the fast cores only, a thread of each, where the processor has slow ones too (Intel's P and E
  cores): a slow core takes 40 % longer over the same file, and which a compile gets is chance. -Cores names the
  processors to use instead, as a mask; 0 is all of them.

  The sets:
    cpp11   cppparse      the cppparse example's sources, for Windows and for the C6747, -O2
            compilerpp    the compilerpp example's sources, for Windows and for the C6747, -O2
            switch-16384  one conformance case, a switch of 16,384 labels, for the C6747 at -O2 (the compile that
                          cpp11 2.12 made 7 to 12 % slower)
    c90     c-tests       the C cases of c90's own tests, for Windows and for the C6747, -O2 (short files: most
                          of this set's time is the compiler's start)
            int3mb        the c6747-int3mb example's sources (8 MB of C: 8,000 functions and the tables), for
                          both, -O1 and -O2
  A file a compiler refuses is counted with the time it took to refuse it; how many were refused is said, and a
  change in that number against the baseline is said too.

  Windows counts a process's time in steps of 15.6 ms, which is the whole of a small compile, and a set that is over
  in a few seconds takes all of a moment's other work on the machine. So a set that takes under -Least seconds (40)
  is compiled again, three times at the least and until it has them, and its time is the median of those passes.
  The yardstick is measured before the sets and after them, and the lesser of the two counts: other work on the
  machine can only add to a compile's time, and a yardstick that was held up would make every set look faster than
  it is.

  A set is SLOWER when its figure is above the baseline's by more than the tolerance: -Tolerance (15 %) for cpp11's
  sets, -ToleranceC90 (20 %) for c90's - seconds of compiling beside a yardstick of minutes, whose figures wavered
  by up to 17 % from run to run on a machine with other work, where cpp11's wavered by up to 10 (so 10 % left no margin). The sets found slower are
  measured a second time, with the yardstick, and one counts only if it is slower both times. FASTER is said the same
  way and is no failure.

    .\compile-time.ps1 [-Bin <toolchain>] [-Compiler c90|cpp11] [-Out <folder>] [-AtOnce 4] [-Accept [-Force]]
  -Out      the assembly the compiles write goes there, and compile-time.tsv: this run's figures
  -Accept   this run's figures go into baseline-compile.tsv. The mark moves one way only: a row is written where the
            set is new or its figure is better than the one there, and the others stay (the rows of a compiler not
            judged too). A run that found a set slower accepts nothing, and neither does one whose yardsticks
            are more than -Steady (15 %) apart: other work came over the machine in the middle of it, and a
            set measured beside the wrong yardstick is no mark. -Force with it writes every figure.
  Exit 0: nothing is slower. 1: a set is slower. 2: it could not measure.
#>
param([string]$Bin = '', [ValidateSet('', 'c90', 'cpp11')][string]$Compiler = '',
      [string]$Out = (Join-Path $env:TEMP 'gride-compile-time'), [int]$AtOnce = 4, [double]$Tolerance = 0.15, [double]$ToleranceC90 = 0.20,
      [string]$Baseline = '', [switch]$Accept, [switch]$Force, [int]$Limit = 900, [double]$Least = 40, [long]$Cores = -1, [double]$Steady = 0.15)
$ErrorActionPreference = 'Stop'
# not among the param's defaults: Windows PowerShell has no $PSScriptRoot there under -File
if (-not $Baseline) { $Baseline = Join-Path $PSScriptRoot 'baseline-compile.tsv' }
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\GRIDEd\x64\Release')).Path }
$Bin = (Resolve-Path $Bin).Path
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..')).Path
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory -Force $Out | Out-Null
$plain = [Globalization.CultureInfo]::InvariantCulture
function Number([string]$s) { [double]::Parse($s.Replace(',', '.'), $plain) }
function Quoted([string]$s) { if ($s -match '[\s"]') { '"' + $s + '"' } else { $s } }

# Microsoft's compiler, as speed.ps1 finds it: the newest Visual Studio's, with the SDK's headers
$vc = Get-ChildItem 'C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe' -ErrorAction SilentlyContinue | Sort-Object FullName | Select-Object -Last 1
$kit = Get-ChildItem 'C:\Program Files (x86)\Windows Kits\10\Include\*\ucrt' -ErrorAction SilentlyContinue | Sort-Object FullName | Select-Object -Last 1
if (-not $vc -or -not $kit) { 'compile-time: Visual Studio''s C++ compiler or the Windows SDK was not found - no yardstick'; exit 2 }
$msvc = $vc.Directory.Parent.Parent.Parent.FullName
$clInc = @("$msvc\include") + @('ucrt', 'um', 'shared' | ForEach-Object { Join-Path $kit.Parent.FullName $_ })

# the processors the compiles run on, where -Cores does not say: Windows numbers the fast cores first, two threads
# each, so a processor with more threads than cores and fewer than twice as many has (threads - cores) fast ones
if ($Cores -lt 0) {
    $Cores = 0
    try {
        $cpu = @(Get-CimInstance Win32_Processor)
        $c = [int]$cpu[0].NumberOfCores; $l = [int]$cpu[0].NumberOfLogicalProcessors
        $fast = $(if ($l -gt $c -and $l -lt 2 * $c) { $l - $c } elseif ($l -eq 2 * $c) { $c } else { 0 })
        if ($cpu.Count -eq 1 -and $fast -ge $AtOnce -and $fast -le 31) { for ($i = 0; $i -lt $fast; $i++) { $Cores = $Cores -bor (1L -shl (2 * $i)) } }
    } catch { $Cores = 0 }
}

# the processor time of a list of commands, -AtOnce of them side by side: seconds, and how many ended with an error
function Spent($commands) {
    $waiting = New-Object System.Collections.Queue
    foreach ($c in $commands) { $waiting.Enqueue($c) }
    $running = @(); $seconds = 0.0; $refused = 0
    # a compile takes over the processors of the process that starts it
    $me = [System.Diagnostics.Process]::GetCurrentProcess(); $all = $me.ProcessorAffinity
    if ($Cores) { $me.ProcessorAffinity = [IntPtr]$Cores }
    try { while ($waiting.Count -or $running.Count) {
        while ($waiting.Count -and $running.Count -lt $AtOnce) {
            $c = $waiting.Dequeue()
            $i = New-Object System.Diagnostics.ProcessStartInfo
            $i.FileName = $c.exe; $i.Arguments = $c.line; $i.WorkingDirectory = $Out
            $i.UseShellExecute = $false; $i.CreateNoWindow = $true; $i.RedirectStandardOutput = $true; $i.RedirectStandardError = $true
            $p = [System.Diagnostics.Process]::Start($i)
            $p.BeginOutputReadLine(); $p.BeginErrorReadLine()      # read and dropped: a full pipe would hold the compiler
            $running += [pscustomobject]@{ process = $p; since = Get-Date; what = $c.line }
        }
        Start-Sleep -Milliseconds 15
        $still = @()
        foreach ($r in $running) {
            if ($r.process.HasExited) {
                $r.process.WaitForExit()
                $seconds += $r.process.TotalProcessorTime.TotalSeconds
                if ($r.process.ExitCode -ne 0) { $refused++ }
                $r.process.Dispose()
            } elseif (((Get-Date) - $r.since).TotalSeconds -gt $Limit) {
                try { $r.process.Kill() } catch { }
                throw "a compile ran for over $Limit seconds: $($r.what)"
            } else { $still += $r }
        }
        $running = $still
    } } finally { $me.ProcessorAffinity = $all }
    [pscustomobject]@{ seconds = $seconds; refused = $refused }
}

# ---- the sources
$cp = Join-Path $root 'examples\projects\cppparse\cppparse'
$cpSources = @(Get-ChildItem $cp -Recurse -Filter *.cpp | Sort-Object FullName | ForEach-Object FullName)
$cpFolders = @('driver', 'common', 'frontend', 'middle', 'backend', 'eh', 'cv', 'target', 'analyzer', 'analyzer\report' | ForEach-Object { Join-Path $cp $_ })
$cc = Join-Path $root 'examples\projects\compilerpp'
$ccSources = @(Get-ChildItem $cc -Filter *.cpp | Where-Object { $_.Name -ne 'sample.cpp' } | Sort-Object FullName | ForEach-Object FullName)
$labels = Join-Path $root 'toolchain\Compilers\C++Optimize\tests\conformance\pos\q200\limits\b12_case_labels_16384.cpp'
$cTests = @(Get-ChildItem (Join-Path $root 'toolchain\Compilers\Compiler-Ci\tests\cases') -Filter *.c | Sort-Object FullName | ForEach-Object FullName)
$big = Join-Path $root 'examples\projects\c6747-int3mb'
$bigSources = @(Get-ChildItem $big -Filter *.c | Sort-Object FullName | ForEach-Object FullName)
foreach ($need in @($cp, $cc, $labels, $big)) { if (-not (Test-Path $need)) { "compile-time: $need is not here"; exit 2 } }

$n = 0
function Compiles([string]$exe, [string[]]$sources, [string[]]$folders, [string]$target, [string]$level) {
    foreach ($s in $sources) {
        $script:n++
        $a = @('-nologo', '-S', $level) + $(if ($target -eq 'c6747') { @('-arch', 'tms6747') } else { @('-arch', 'x86_64-windows') })
        foreach ($f in $folders) { $a += @('-I', $f) }
        $a += @($s, '-o', (Join-Path $Out "s$($script:n).s"))
        [pscustomobject]@{ exe = $exe; line = (($a | ForEach-Object { Quoted $_ }) -join ' ') }
    }
}
$sets = @()
$cpp11 = Join-Path $Bin 'cpp11.exe'; $c90 = Join-Path $Bin 'c90.exe'
if ($Compiler -ne 'c90') {
    foreach ($t in 'windows', 'c6747') {
        $sets += @{ compiler = 'cpp11'; set = 'cppparse'; target = $t; level = '-O2'; exe = $cpp11; sources = $cpSources; folders = $cpFolders }
        $sets += @{ compiler = 'cpp11'; set = 'compilerpp'; target = $t; level = '-O2'; exe = $cpp11; sources = $ccSources; folders = @($cc) }
    }
    $sets += @{ compiler = 'cpp11'; set = 'switch-16384'; target = 'c6747'; level = '-O2'; exe = $cpp11; sources = @($labels); folders = @() }
}
if ($Compiler -ne 'cpp11') {
    foreach ($t in 'windows', 'c6747') {
        $sets += @{ compiler = 'c90'; set = 'c-tests'; target = $t; level = '-O2'; exe = $c90; sources = $cTests; folders = @() }
        foreach ($l in '-O1', '-O2') { $sets += @{ compiler = 'c90'; set = 'int3mb'; target = $t; level = $l; exe = $c90; sources = $bigSources; folders = @($big) } }
    }
}
foreach ($s in $sets) { if (-not (Test-Path $s.exe)) { "compile-time: no $($s.exe)"; exit 2 } }

function Yardstick {
    $commands = foreach ($s in $cpSources) {
        $script:n++
        $a = @('/nologo', '/c', '/O2', '/EHsc', '/w', '/cgthreads1') + @($clInc + $cpFolders | ForEach-Object { "/I$_" }) + @($s, "/Fo$(Join-Path $Out "y$($script:n).obj")")
        [pscustomobject]@{ exe = $vc.FullName; line = (($a | ForEach-Object { Quoted $_ }) -join ' ') }
    }
    $y = Spent $commands
    if ($y.refused) { throw "cl refused $($y.refused) of cppparse's $($cpSources.Count) sources: no yardstick" }
    $y.seconds
}
function Key($s) { "$($s.compiler)`t$($s.set)`t$($s.target)`t$($s.level)" }
# a set's time: the median of its passes - one where a pass takes -Least seconds, else three and as many as have them
function Taken($s) {
    $each = @()
    do {
        $m = Spent @(Compiles $s.exe $s.sources $s.folders $s.target $s.level)
        $each += $m.seconds
    } while ($each[0] -lt $Least -and ($each.Count -lt 3 -or ($each | Measure-Object -Sum).Sum -lt $Least) -and $each.Count -lt 50)
    $each = @($each | Sort-Object); $n = $each.Count
    [pscustomobject]@{ seconds = $(if ($n % 2) { $each[[int](($n - 1) / 2)] } else { ($each[[int]($n / 2) - 1] + $each[[int]($n / 2)]) / 2 }); refused = $m.refused; passes = $n }
}

try {
    $before = Yardstick
    $now = [ordered]@{}
    foreach ($s in $sets) {
        $m = Taken $s
        $now[(Key $s)] = [pscustomobject]@{ figure = 0.0; seconds = $m.seconds; refused = $m.refused; files = $s.sources.Count; passes = $m.passes; first = 0.0 }
    }
    $after = Yardstick
    $yard = [Math]::Min($before, $after)
    foreach ($k in @($now.Keys)) { $now[$k].figure = $now[$k].seconds / $yard; $now[$k].first = $now[$k].figure }
} catch { "compile-time: $_"; exit 2 }

$base = @{}; $kept = @()
if (Test-Path $Baseline) {
    foreach ($b in @(Import-Csv $Baseline -Delimiter "`t")) {
        $base["$($b.compiler)`t$($b.set)`t$($b.target)`t$($b.level)"] = $b
        if ($Compiler -and $b.compiler -ne $Compiler) { $kept += $b }
    }
}

# the sets over the tolerance, a second time with the yardstick: the smaller figure of the two is the set's
$yard2 = 0.0
function Allowed($s) { if ($s.compiler -eq 'c90') { $ToleranceC90 } else { $Tolerance } }
$suspects = @($sets | Where-Object { $base[(Key $_)] -and $now[(Key $_)].figure -gt (Number $base[(Key $_)].figure) * (1 + (Allowed $_)) })
if ($suspects.Count) {
    "measured again: $($suspects.Count) set$(if ($suspects.Count -ne 1) { 's' }) over the baseline the first time"
    try {
        $yard2 = Yardstick
        foreach ($s in $suspects) {
            $m = Taken $s
            if ($m.seconds / $yard2 -lt $now[(Key $s)].figure) { $now[(Key $s)].figure = $m.seconds / $yard2; $now[(Key $s)].seconds = $m.seconds }
        }
    } catch { "compile-time: the second measurement failed - $_" }
}

'{0,-7} {1,-13} {2,-8} {3,-4} {4,6} {5,8} {6,9} {7,9}   {8}' -f 'by', 'set', 'for', '', 'files', 'refused', 'seconds', 'beside cl', 'the baseline'
$slower = 0; $faster = 0; $new = 0
foreach ($s in $sets) {
    $k = Key $s; $m = $now[$k]; $said = 'new'
    if ($base[$k]) {
        $was = Number $base[$k].figure; $by = $m.figure / $was - 1
        $said = '{0:N4} ({1:+0.0;-0.0} %)' -f $was, (100 * $by)
        if ($by -gt (Allowed $s)) { $said += '  SLOWER'; $slower++ } elseif ($by -lt -(Allowed $s)) { $said += '  faster'; $faster++ }
        if ("$($base[$k].refused)" -ne "$($m.refused)") { $said += "  ($($m.refused) refused, the baseline $($base[$k].refused))" }
    } else { $new++ }
    '{0,-7} {1,-13} {2,-8} {3,-4} {4,6} {5,8} {6,9:N2} {7,9:N4}   {8}' -f $s.compiler, $s.set, $s.target, $s.level, $m.files, $m.refused, $m.seconds, $m.figure, $said
}
"the yardstick: cl over cppparse's $($cpSources.Count) sources, {0:N1} seconds of processor time ({1:N1} before the sets, {2:N1} after); $AtOnce compiles at once$(if ($Cores) { ' on processors 0x{0:X}' -f $Cores })" -f $yard, $before, $after
# this run's figures, for whoever asks how they waver: "first" is the figure before a second measurement
$tsv = @("compiler`tset`ttarget`tlevel`tfiles`tpasses`trefused`tseconds`tfigure`tfirst`tyardstick`tbefore`tafter")
$tsv += $sets | ForEach-Object { $m = $now[(Key $_)]; "$(Key $_)`t$($m.files)`t$($m.passes)`t$($m.refused)`t$($m.seconds.ToString('0.000', $plain))`t$($m.figure.ToString('0.000000', $plain))`t$($m.first.ToString('0.000000', $plain))`t$($yard.ToString('0.000', $plain))`t$($before.ToString('0.000', $plain))`t$($after.ToString('0.000', $plain))" }
[IO.File]::WriteAllText((Join-Path $Out 'compile-time.tsv'), ($tsv -join "`r`n") + "`r`n")
# the yardsticks of a steady machine are within a tenth of each other; other work in the middle of a run pulls them apart
$yards = @(@($before, $after, $yard2) | Where-Object { $_ } | Sort-Object)
$unsteady = $yards[-1] / $yards[0] - 1 -gt $Steady
if ($unsteady) { 'the machine was not steady: the yardstick took {0:N1} to {1:N1} seconds - other work came over this run, and its figures are doubtful' -f $yards[0], $yards[-1] }

$versions = @{}
foreach ($x in 'c90', 'cpp11') {
    $v = "$(& { $ErrorActionPreference = 'Continue'; & (Join-Path $Bin "$x.exe") --version 2>&1 } | Select-Object -First 1)"
    $versions[$x] = $(if ($v -match "^$x (\d+\.\d+)") { $Matches[1] } else { '?' })
}
if ($Accept -and $unsteady -and -not $Force) { 'not accepted: the machine was not steady (-Force accepts it all the same)' }
elseif ($Accept -and ($slower -eq 0 -or $Force)) {
    $text = @("compiler`tset`ttarget`tlevel`tfigure`tseconds`trefused`tversion`tdate")
    $rows = @($kept | ForEach-Object { "$($_.compiler)`t$($_.set)`t$($_.target)`t$($_.level)`t$($_.figure)`t$($_.seconds)`t$($_.refused)`t$($_.version)`t$($_.date)" })
    $moved = 0
    foreach ($s in $sets) {
        $m = $now[(Key $s)]; $b = $base[(Key $s)]
        # better as it is written: a figure the same to the last place written is no new mark
        if ($b -and -not $Force -and (Number $b.figure) -le (Number $m.figure.ToString('0.000000', $plain))) { $rows += "$($b.compiler)`t$($b.set)`t$($b.target)`t$($b.level)`t$($b.figure)`t$($b.seconds)`t$($b.refused)`t$($b.version)`t$($b.date)"; continue }
        $moved++
        $rows += "$(Key $s)`t$($m.figure.ToString('0.000000', $plain))`t$($m.seconds.ToString('0.00', $plain))`t$($m.refused)`t$($versions[$s.compiler])`t$((Get-Date).ToString('yyyy-MM-dd'))"
    }
    [IO.File]::WriteAllText($Baseline, (($text + ($rows | Sort-Object)) -join "`r`n") + "`r`n")
    "accepted: $moved of $($sets.Count) figures are new marks in $Baseline"
} elseif ($Accept) { 'not accepted: a set is slower (-Force accepts it all the same)' }

$who = @($versions.Keys | Where-Object { -not $Compiler -or $_ -eq $Compiler } | Sort-Object | ForEach-Object { "$_ $($versions[$_])" }) -join ', '
$of = @($base.Values | Where-Object { -not $Compiler -or $_.compiler -eq $Compiler } | ForEach-Object { "$($_.compiler) $($_.version)" } | Sort-Object -Unique) -join ', '
"compile time: $($sets.Count) sets of $who against the baseline$(if ($of) { " of $of" } else { ' (none yet)' }): $slower slower, $faster faster, $new new"
if ($slower) { exit 1 }
exit 0
