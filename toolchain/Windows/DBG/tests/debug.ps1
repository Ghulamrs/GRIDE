<#
  debug.ps1 - gride-dbg's debugger sessions (`gride-dbg prog.exe < commands`, the cdb-shaped commands Black and Grey
  send it), on programs built as GRIDE builds a Debug configuration for Windows: gride-plan -build, GRIDE's runtime.
  Kept by the full-scale audit's regression package (2026-12-16); sim6747's sessions are TI\SIM6747\tests\debug.ps1.

  Each <name>.cmds beside this file is a session. Its first lines, comments, say what it runs:
    # source: <folder>       a folder of sources\ beside this file (a .c project goes to c90, any .cpp to cpp11)
    # seconds: <n>           the session's limit, when it is not -Seconds
    # known-failing: <why>   a session for a fault not yet mended: reported as "known", not counted, while it is not
                             as expected; counted as a failure once it is - the package that mends it takes the line out
  The rest is given to gride-dbg on its standard input. What it prints - process and thread ids, addresses and the
  work folder masked - is checked against <name>.check, one pattern a line, each a regular expression on a line:
    + <regex>    such a line must be said, after the line the previous '+' matched
    = <regex>    such a line must be said, anywhere
    - <regex>    no line may match
  A session that has not ended in its limit is stopped and fails.

    d4-uncaught     D4 (known failing until WP1.4, gride-dbg 1.4): Continue after an exception nothing catches ran
                    the code after the throw, and the program "returned 0". The stop names std::runtime_error and its
                    what(); the next `g` ends the program as it ends outside: terminate's message, exit code 3; the
                    breakpoint after the throw is never hit.
    d5-crash        D5's input (passes): the line gride-dbg says for a crash, which Black and Grey are to read into
                    the stop's reason (WP1.6) - `(pid.tid): Access violation - code c0000005 (!!! second chance !!!)`,
                    and the C++ exception's the same way. The outlooks' half is checked in the outlooks.
    d13-catch       D13 (known failing until WP2.7, gride-dbg 1.6): stopped in risky(7) on the throw, `p` stops on the
                    first line of main's handler, 21.
    d13-stepover    D13: a Step Over of the `risky(7);` call line does the same.
    d14-loop        D14 (known failing until WP2.7): Step Over a loop written on one line ends at once on the next
                    line, i = 3000000; gride-dbg 1.3 took 4 min 35 s and stopped mid-loop.

    .\debug.ps1 [-Bin <toolchain folder>] [-Filter <regex>] [-Seconds 60]
#>
param([string]$Bin = "", [string]$Filter = "", [int]$Seconds = 60)
$ErrorActionPreference = 'Stop'
$here = $PSScriptRoot
$repo = (Resolve-Path (Join-Path $here '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'gride-dbg-sessions'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

# what was said against <name>.check: '' when it holds, else the first pattern that does not
function Check([string[]]$said, [string]$file) {
    $at = 0
    foreach ($p in (Get-Content $file)) {
        if ($p -match '^\+\s(.*)$') {
            $re = $Matches[1]; $found = $false
            for ($i = $at; $i -lt $said.Count; $i++) { if ($said[$i] -match $re) { $at = $i + 1; $found = $true; break } }
            if (-not $found) { return "not said (in order): $re" }
        } elseif ($p -match '^=\s(.*)$') {
            $re = $Matches[1]
            if (-not @($said | Where-Object { $_ -match $re }).Count) { return "not said (anywhere): $re" }
        } elseif ($p -match '^-\s(.*)$') {
            $re = $Matches[1]
            $hit = @($said | Where-Object { $_ -match $re } | Select-Object -First 1)
            if ($hit.Count) { return "said, and must not be: $($hit[0])" }
        }
    }
    return ''
}

$failed = 0; $ran = 0; $known = 0
foreach ($cmds in @(Get-ChildItem $here -Filter *.cmds | Sort-Object Name | Where-Object { -not $Filter -or $_.Name -match $Filter })) {
    $ran++
    $name = $cmds.BaseName
    $why = $null
    try {
        $all = @(Get-Content $cmds.FullName)
        $head = @($all | ForEach-Object -Begin { $in = $true } -Process { if ($in -and $_ -match '^#') { $_ } else { $in = $false } })
        $commands = @($all | Select-Object -Skip $head.Count)
        $folder = $null; $limit = $Seconds
        foreach ($h in $head) {
            if ($h -match '^#\s*source:\s*(\S+)') { $folder = Join-Path $here "sources\$($Matches[1])" }
            elseif ($h -match '^#\s*seconds:\s*(\d+)') { $limit = [int]$Matches[1] }
            elseif ($h -match '^#\s*known-failing:\s*(.*)$') { $why = $Matches[1] }
        }
        if (-not $folder) { throw "$($cmds.Name) names no '# source: <folder of sources>'" }
        $dir = Join-Path $work $name
        New-Item -ItemType Directory $dir | Out-Null
        Copy-Item (Join-Path $folder '*') $dir -Include *.c, *.cpp, *.h
        $pro = Join-Path $dir "$name.pro"
        $kind = if (Get-ChildItem $dir -Filter *.cpp) { '*.cpp' } else { '*.c' }
        [IO.File]::WriteAllText($pro, "{`n  `"name`": `"$name`",`n  `"groups`": { `"Sources`": [`"$kind`"], `"Headers`": [`"*.h`"] },`n  `"build`": { `"target`": `"$name`", `"groups`": [`"Sources`"] },`n  `"toolchain`": `"auto`"`n}`n")
        $log = & (Join-Path $Bin 'gride-plan.exe') $pro -config Debug -target x86_64-windows -tools $Bin -no-settings -build 2>&1
        if ($LASTEXITCODE -ne 0) { throw "the build failed: $(($log | Select-Object -Last 3) -join ' | ')" }
        $exe = Join-Path $dir "out\Debug\Win\$name.exe"
        if (-not (Test-Path $exe)) { throw "the build wrote no $exe" }

        $t = [Diagnostics.Stopwatch]::StartNew()
        [IO.File]::WriteAllText((Join-Path $dir 'session.in'), (($commands -join "`n") + "`n"), [Text.Encoding]::ASCII)
        $p = Start-Process -FilePath (Join-Path $Bin 'gride-dbg.exe') -ArgumentList "`"$exe`"" -WorkingDirectory $dir `
             -RedirectStandardInput (Join-Path $dir 'session.in') -RedirectStandardOutput (Join-Path $dir 'session.out') `
             -RedirectStandardError (Join-Path $dir 'session.err') -NoNewWindow -PassThru
        $ended = $p.WaitForExit($limit * 1000)
        if (-not $ended) {
            # this session's own debugger, and the program it started under it (its only child), and no other
            Get-CimInstance Win32_Process -Filter "ParentProcessId = $($p.Id)" | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
            $p.Kill(); $p.WaitForExit()
        }
        $text = [IO.File]::ReadAllText((Join-Path $dir 'session.out')) + [IO.File]::ReadAllText((Join-Path $dir 'session.err'))
        $said = $text.Replace("`r`n", "`n").Replace($dir, '<folder>')
        $said = [regex]::Replace($said, '[0-9a-f]{8}`[0-9a-f]{8}', '<address>')
        $said = [regex]::Replace($said, '(?m)^\(?[0-9a-f]+\.[0-9a-f]+\)?: ', '(pid.tid): ')
        [IO.File]::WriteAllText((Join-Path $work "$name.said"), $said)
        if (-not $ended) {
            $wrong = "NOT ENDED in $limit s - stopped; it had said: " + ((($said -split "`n") | Where-Object { $_ } | Select-Object -Last 3) -join ' | ')
        } else {
            $wrong = Check ($said -split "`n") ([IO.Path]::ChangeExtension($cmds.FullName, '.check'))
            if ($wrong) { $wrong = "not as $name.check asks - $wrong" }
        }
        if ($wrong -and $why) { $known++; "${name}: known failing ($why) - $wrong" }
        elseif ($wrong) { $failed++; "${name}: $wrong" }
        elseif ($why) { $failed++; "${name}: NOW AS EXPECTED - take its known-failing line out of $($cmds.Name)" }
        else { "{0}: as expected ({1:N1} s)" -f $name, $t.Elapsed.TotalSeconds }
    } catch {
        $failed++
        "${name}: $($_.Exception.Message.Split("`n")[0..3] -join ' | ')"
    }
}
"$($ran - $failed - $known) of $ran sessions as expected$(if ($known) { ", $known known failing (faults not yet mended)" }); what each said: $work\<name>.said"
exit $(if ($failed -gt 0) { 1 } else { 0 })
