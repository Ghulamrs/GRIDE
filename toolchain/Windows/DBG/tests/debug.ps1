<#
  debug.ps1 - gride-dbg's debugger sessions (`gride-dbg prog.exe < commands`, the cdb-shaped commands Black and Grey
  send it), on programs built as GRIDE builds a Debug configuration for Windows: gride-plan -build, GRIDE's runtime.
  Kept by the full-scale audit's regression package (2026-12-16); sim6747's sessions are TI\SIM6747\tests\debug.ps1.

  Each <name>.cmds beside this file is a session. Its first lines, comments, say what it runs:
    # source: <folder>       a folder of sources\ beside this file (a .c project goes to c90, any .cpp to cpp11)
    # seconds: <n>           the session's limit, when it is not -Seconds
    # options: <opt>=<value> ...   the Debug configuration's options in the project (toolchain.json's names:
                             cpp11.opt=-O2), so a session runs on an optimised build
    # known-failing: <why>   a session for a fault not yet mended: reported as "known", not counted, while it is not
                             as expected; counted as a failure once it is - the package that mends it takes the line out
  The rest is given to gride-dbg on its standard input. A line `# wait <ms>` among the commands makes it a pipe
  instead of a file: the commands go down it one by one, and that line is a pause before the next, so that a
  command comes while the program runs (Break All's .break). What it prints - process and thread ids, addresses and the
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
    d13-more        D13 (WP2.7): a step over a call that catches its own throw (own(9)), and over a recursive call
                    whose deepest call catches (rec(2)), stops on the next line, not in their handlers; a step over a
                    one-line loop whose throw main catches stops on main's handler, 51; a step off the handler goes on
                    to where the catch continues, 53.
    d13-gu          D13 (WP2.7): gu from the throw stops in the handler of the caller that catches (own's, 20; rec's,
                    30); a step off rec(0)'s `return n;` in its catch returns to rec(1), and the next to rec(2), 28.
    d14-into        D14 (WP2.7): t on a one-line loop with a call steps into sq; t on one with none ends at once on
                    the next line, i = 2000000.
    d6-entry        D6 (WP2.5: cpp11 2.7, gride-dbg 1.5): Step Into twice(9), a one-line function, shows v = 9 (609,
                    the slot before the store, until then); a breakpoint on Rect::area()'s line shows a valid this.
    d6-entry-c90    D6 in c90 (1.23, DbgStart after the stores): the same for its twice and area(const struct Rect *).
    d7-o2           D7 at -O2: a breakpoint on twice, inlined, says "line 14 has no code of its own (inlined at
                    -O1/-O2)" and sets none; dv shows the right values or <optimised away> - biggest's i and best and
                    main's t and big in registers (t = 126, big = 0 until then, read from slots they were never in).
    d7-o1           D7 at -O1: biggest is called and stopped in, i = 1 and best = 3; main's locals right. Since cpp11 2.9 -O1
                    walks a tiny function in place, so a breakpoint on twice says it has no code of its own, as at -O2.
    d21a-catch      D21 (a): in the catch funclet, dv shows e with its what() text, "too big".
    d21a-after      D21 (a): after the handler, in main, e is not listed (it was, for the whole function, until then).
    d8-break-g      D8 (WP2.8, gride-dbg 1.7): Break All. sources\d8-break spins until a debugger sets its stop; a .break
                    2.5 s into g stops it - cdb's break-in line, "- paused" - in spin, lines 11 to 13, its frame the
                    one ln, k and dv answer for (turns counted, never ntdll's DbgBreakPoint); stop = 1 and g end it.
    d8-break-p      D8: the same in a Step Over of the call, line 24 (the run over a call), then gu back to main.
    d8-break-stray  D8: a .break heard while the program is stopped - at its start, at a breakpoint - is dropped: the
                    Step Over of the one-line loop and the g after it run on to the end, with no pause.
    d17-watch       D17 (WP3.3, gride-dbg 1.8): sources\d17-expr's Watch expressions by common\debug\Expr.cpp -
                    alice.balance + 1 is double 101.5, a == 25 int 1, sizeof(struct account) unsigned int64 32,
                    (char)x char 65('A') - members through a pointer, logic, casts, an assignment from an expression,
                    and the evaluator's words for what cannot be evaluated (1.7: "Syntax error in 'a == 25'"). A bp
                    whose condition does not parse is refused; bp `main.c:22` if i == 7 is set, bl shows its condition.
    d17-cond        D17: bp `main.c:22` if i == 7 stops once, i 7 and total 21, and g runs the program to its end.
    d22-bare        D22 (gride-dbg 1.8): bp main.c:11, the name alone, binds sources\d22-bare's main.c only - 1.7 bound
                    the runtime's start\main.c too and stopped first in mainCRTStartup; @rsp, @rip and @nosuch in ??,
                    and db @rsp, db @rsp+0x10, db &n (1.7: "Syntax error in '@rsp'", db read address 0).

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

# this session's own debugger, and the program it started under it (its only child), and no other
function Stop-Session($p) {
    Get-CimInstance Win32_Process -Filter "ParentProcessId = $($p.Id)" | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
    $p.Kill(); $p.WaitForExit()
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
        $folder = $null; $limit = $Seconds; $options = @()
        foreach ($h in $head) {
            if ($h -match '^#\s*source:\s*(\S+)') { $folder = Join-Path $here "sources\$($Matches[1])" }
            elseif ($h -match '^#\s*options:\s*(.*)$') {
                foreach ($o in ($Matches[1].Trim() -split '\s+')) { if ($o -match '^([^=]+)=(.*)$') { $options += "`"$($Matches[1])`": `"$($Matches[2])`"" } }
            }
            elseif ($h -match '^#\s*seconds:\s*(\d+)') { $limit = [int]$Matches[1] }
            elseif ($h -match '^#\s*known-failing:\s*(.*)$') { $why = $Matches[1] }
        }
        if (-not $folder) { throw "$($cmds.Name) names no '# source: <folder of sources>'" }
        $dir = Join-Path $work $name
        New-Item -ItemType Directory $dir | Out-Null
        Copy-Item (Join-Path $folder '*') $dir -Include *.c, *.cpp, *.h
        $pro = Join-Path $dir "$name.pro"
        $kind = if (Get-ChildItem $dir -Filter *.cpp) { '*.cpp' } else { '*.c' }
        $optionsLine = if ($options.Count) { "  `"options`": { `"debug`": { $($options -join ', ') } },`n" } else { '' }
        [IO.File]::WriteAllText($pro, "{`n  `"name`": `"$name`",`n  `"groups`": { `"Sources`": [`"$kind`"], `"Headers`": [`"*.h`"] },`n  `"build`": { `"target`": `"$name`", `"groups`": [`"Sources`"] },`n$optionsLine  `"toolchain`": `"auto`"`n}`n")
        $log = & (Join-Path $Bin 'gride-plan.exe') $pro -config Debug -target x86_64-windows -tools $Bin -no-settings -build 2>&1
        if ($LASTEXITCODE -ne 0) { throw "the build failed: $(($log | Select-Object -Last 3) -join ' | ')" }
        $exe = Join-Path $dir "out\Debug\Win\$name.exe"
        if (-not (Test-Path $exe)) { throw "the build wrote no $exe" }

        $t = [Diagnostics.Stopwatch]::StartNew()
        $dbg = Join-Path $Bin 'gride-dbg.exe'
        if (@($commands | Where-Object { $_ -match '^#\s*wait\s+\d+' }).Count) {
            # the commands down a pipe, one by one, with the pauses between them (Break All's sessions)
            $psi = New-Object Diagnostics.ProcessStartInfo $dbg, "`"$exe`""
            $psi.WorkingDirectory = $dir; $psi.UseShellExecute = $false
            $psi.RedirectStandardInput = $true; $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true
            $psi.StandardOutputEncoding = [Text.Encoding]::UTF8; $psi.StandardErrorEncoding = [Text.Encoding]::UTF8
            $p = [Diagnostics.Process]::Start($psi)
            $outRead = $p.StandardOutput.ReadToEndAsync(); $errRead = $p.StandardError.ReadToEndAsync()
            $pipe = $p.StandardInput.BaseStream
            try {
                foreach ($c in $commands) {
                    if ($c -match '^#\s*wait\s+(\d+)') { Start-Sleep -Milliseconds ([int]$Matches[1]); continue }
                    $bytes = [Text.Encoding]::ASCII.GetBytes($c + "`n"); $pipe.Write($bytes, 0, $bytes.Length); $pipe.Flush()
                }
                $pipe.Close()
            } catch { }     # the debugger ended early, and its pipe with it
            $ended = $p.WaitForExit($limit * 1000)
            if (-not $ended) { Stop-Session $p }
            $p.WaitForExit()
            [IO.File]::WriteAllText((Join-Path $dir 'session.out'), $outRead.Result)
            [IO.File]::WriteAllText((Join-Path $dir 'session.err'), $errRead.Result)
        } else {
            [IO.File]::WriteAllText((Join-Path $dir 'session.in'), (($commands -join "`n") + "`n"), [Text.Encoding]::ASCII)
            $p = Start-Process -FilePath $dbg -ArgumentList "`"$exe`"" -WorkingDirectory $dir `
                 -RedirectStandardInput (Join-Path $dir 'session.in') -RedirectStandardOutput (Join-Path $dir 'session.out') `
                 -RedirectStandardError (Join-Path $dir 'session.err') -NoNewWindow -PassThru
            $ended = $p.WaitForExit($limit * 1000)
            if (-not $ended) { Stop-Session $p }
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
