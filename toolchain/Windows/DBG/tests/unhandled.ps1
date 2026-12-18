<#
  unhandled.ps1 - gride-dbg's sessions on a program that ends on an exception it does not handle (gride-dbg 1.4,
  the full-scale audit of 2026-12-16, D4). Before 1.4 a second chance was continued as handled: after an uncaught
  C++ throw the program ran on past the throw to "Exit ... code 0", and after an access violation the faulting
  instruction ran again, for ever.

  The programs, in unhandled\, are each built four ways: by GRIDE's compilers as GRIDE builds its Debug
  configuration (c90 or cpp11 -g, masm, link /DEBUG with GRIDE's runtime's Debug libraries) and its Release one
  (-O2, no -g, no PDB), and by Microsoft's cl with /Zi (and link /DEBUG) and with /O2 alone (no PDB). The cl builds
  are left out, and said so, where no Visual Studio with the C++ tools is found.

    uncaught.cpp  an exception it catches (the program's own catch sees it: no stop), then one nothing catches, thrown
               as std::runtime_error, std::out_of_range, MyError (a class of the program's derived from
               std::runtime_error), a string literal and an int. g stops at the second chance on a line that names
               what was thrown, and its what(); the next g ends the program with the exception's code, e06d7363:
               the breakpoints on the lines after the throw are never hit, and those lines never print.
    null.c     a store through a null pointer: g stops at the access violation's second chance (on the store's
               line, with -g); p from there ends the program with code c0000005.

  The std::runtime_error is also run with t and with gu as the move from the second chance (uncaught-<build>-runtime-t,
  -gu): each ends the program as g does. Every session must be done within -Quick seconds (3): gride-dbg ends the
  program itself at a second chance; left to Windows, the move would wait some five seconds on Windows Error
  Reporting, which would also file a crash report for each session (the review of WP1.4).

    .\unhandled.ps1 [-Bin <toolchain folder>] [-Dbg <gride-dbg.exe>] [-Filter <regex>] [-Seconds 60] [-Quick 3]

  -Bin is the folder with GRIDE's tools and lib\ (by default the tree's GRIDEd\x64\Release); -Dbg the debugger to
  test (by default the one in -Bin). Each session is named <program>-<build>[-<kind>] (uncaught-gride-g-runtime,
  null-cl-O2); -Filter picks sessions by that name. The programs are built in a folder of this run's own under
  %TEMP% (two runs at once do not meet); it is removed at the end, and kept, and named, when a session was wrong.
#>
param([string]$Bin = "", [string]$Dbg = "", [string]$Filter = "", [int]$Seconds = 60, [double]$Quick = 3)
$ErrorActionPreference = 'Stop'
$here = $PSScriptRoot
$repo = (Resolve-Path (Join-Path $here '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
if (-not $Dbg) { $Dbg = Join-Path $Bin 'gride-dbg.exe' }
$Dbg = (Resolve-Path $Dbg).Path
"$((& $Dbg --version | Select-Object -First 1)): $Dbg"
$lib = Join-Path $Bin 'lib\x86_64-windows'
$work = Join-Path $env:TEMP "gride-dbg-unhandled-$PID"
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

# Microsoft's cl, through vcvars64: a batch file that sets the environment and runs one command
$vcvars = $null
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (Test-Path $vswhere) {
    $vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if ($vs) { $v = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'; if (Test-Path $v) { $vcvars = $v } }
}

function Tool([string]$exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'         # a compiler's banner on stderr is no failure; its exit code says
    $o = & $exe @a 2>&1
    if ($LASTEXITCODE -ne 0) { throw "$([IO.Path]::GetFileName($exe)) failed:`n$($o -join "`n")" }
}

function Cl([string]$dir, [string]$line) {
    $bat = Join-Path $dir 'cl.bat'
    [IO.File]::WriteAllText($bat, "@call `"$vcvars`" >nul 2>nul`r`n@cd /d `"$dir`"`r`n@$line`r`n", [Text.Encoding]::ASCII)
    $ErrorActionPreference = 'Continue'
    $o = & cmd.exe /c "`"$bat`"" 2>&1
    if ($LASTEXITCODE -ne 0) { throw "cl failed:`n$($o -join "`n")" }
}

# a program built one way in its own folder, by its bare name (so the debugger names the source as a session's
# bp `uncaught.cpp:20` does); the path of the program built
function Build([string]$source, [string]$build) {
    $base = [IO.Path]::GetFileNameWithoutExtension($source)
    $dir = Join-Path $work "$base-$build"
    New-Item -ItemType Directory $dir | Out-Null
    Copy-Item (Join-Path $here "unhandled\$source") $dir
    $leaf = [IO.Path]::GetFileName($source)
    $cpp = $leaf -like '*.cpp'
    Push-Location $dir
    try {
        switch ($build) {
            { $_ -like 'gride-*' } {
                $debug = $build -eq 'gride-g'
                $compiler = Join-Path $Bin $(if ($cpp) { 'cpp11.exe' } else { 'c90.exe' })
                $flags = if ($debug) { @('-g', '-D_DEBUG=1') } else { @('-O2', '-DNDEBUG=1') }
                Tool $compiler (@('-S', $leaf, '-o', "$base.s", '-arch', 'x86_64-windows') + $flags + @('-masm=masm'))
                Tool (Join-Path $Bin 'masm.exe') @('-t', 'x64', "$base.s", '-o', "$base.obj")
                $d = if ($debug) { 'd' } else { '' }
                $libs = @("grtstart$d.lib", "grtcompat$d.lib", "grtcxx$d.lib", "grtc$d.lib", "grtwin$d.lib", 'kernel32.lib') | ForEach-Object { Join-Path $lib $_ }
                $none = @('libcmt', 'libcmtd', 'msvcrt', 'msvcrtd', 'libucrt', 'libucrtd', 'ucrt', 'ucrtd', 'libvcruntime', 'libvcruntimed',
                          'vcruntime', 'vcruntimed', 'libcpmt', 'libcpmtd', 'msvcprt', 'msvcprtd', 'oldnames', 'legacy_stdio_definitions') | ForEach-Object { "/NODEFAULTLIB:$_" }
                $link = @('/nologo', '/subsystem:console', '/stack:8388608', "/out:$base.exe", "$base.obj") + $libs + $none
                if ($debug) { $link += '/DEBUG' }
                Tool (Join-Path $Bin 'link.exe') $link
            }
            'cl-Zi' { Cl $dir "cl /nologo /EHsc /Zi /Od $leaf /Fe:$base.exe /link /DEBUG >cl.log" }
            'cl-O2' { Cl $dir "cl /nologo /EHsc /O2 $leaf /Fe:$base.exe >cl.log" }
        }
    } finally { Pop-Location }
    return (Join-Path $dir "$base.exe")
}

# the line of a source that carries "line: <mark>"
function MarkLine([string]$source, [string]$mark) {
    $all = @(Get-Content (Join-Path $here "unhandled\$source"))
    for ($i = 0; $i -lt $all.Count; $i++) { if ($all[$i] -match "line: $mark\b") { return $i + 1 } }
    throw "no 'line: $mark' in $source"
}

# a session: the commands on the debugger's standard input (a file of bytes, as a shell's < gives them), what it
# said on its standard output; $script:took is how long it took, in seconds
function Session([string]$program, [string[]]$arguments, [string[]]$commands) {
    $dir = Split-Path $program
    $in = Join-Path $dir 'session.in'
    [IO.File]::WriteAllText($in, (($commands -join "`n") + "`n"), [Text.Encoding]::ASCII)
    $out = Join-Path $dir 'session.out'
    $watch = [Diagnostics.Stopwatch]::StartNew()
    $p = Start-Process -FilePath $Dbg -ArgumentList (@("`"$program`"") + $arguments) -WorkingDirectory $dir `
         -RedirectStandardInput $in -RedirectStandardOutput $out -RedirectStandardError (Join-Path $dir 'session.err') -NoNewWindow -PassThru
    $ended = $p.WaitForExit($Seconds * 1000)
    $script:took = $watch.Elapsed.TotalSeconds
    if (-not $ended) { $p.Kill(); $p.WaitForExit() }        # this session's own debugger, and no other
    $text = [IO.File]::ReadAllText($out).Replace("`r`n", "`n")
    if (-not $ended) { throw "NOT ENDED in $Seconds s - stopped; it had said:`n$text" }
    return $text
}

# what a session must say (regular expressions, each matching a whole line) and must not say (anywhere): the
# session's verdict (too slow is wrong too), "as expected" or WRONG with what was wrong and what it said; $script:failed counts the wrong
function Check([string]$name, [string]$said, [string[]]$must, [string[]]$mustNot) {
    $lines = $said -split "`n"
    $wrong = @()
    foreach ($m in $must) { if (-not ($lines | Where-Object { $_ -cmatch "^$m$" })) { $wrong += "missing: $m" } }
    foreach ($m in $mustNot) { if ($said -cmatch $m) { $wrong += "said: $m" } }
    if ($script:took -gt $Quick) { $wrong += ('took {0:0.0} s, over the {1} s a session may take (Windows Error Reporting?)' -f $script:took, $Quick) }
    if ($wrong.Count -eq 0) { "${name}: as expected"; return }
    $script:failed++
    "${name}: WRONG"
    $wrong | ForEach-Object { "    $_" }
    "    it said:"
    $lines | Where-Object { $_ } | ForEach-Object { "      $_" }
    [IO.File]::WriteAllText((Join-Path $work "$name.said"), $said)
}

$builds = @('gride-g', 'gride-O2', 'cl-Zi', 'cl-O2')
$ran = 0; $failed = 0; $skipped = @()
$stopHead = '\([0-9a-f]+\.[0-9a-f]+\): '

# what each kind of throw is said as, after "(!!! second chance !!!)"
# the moves from a second chance that the std::runtime_error is run with besides g
$moves = @('t', 'gu')
$thrown = [ordered]@{
    runtime = ' - thrown: std::runtime_error, what\(\): "too big"'
    range   = ' - thrown: std::out_of_range, what\(\): "index 7"'
    mine    = ' - thrown: MyError, what\(\): "mine"'
    text    = ' - thrown: char const \*, the text: "no memory"'      # cl throws a string literal as char *
    int     = ' - thrown: int'
}

foreach ($build in $builds) {
    if ($build -like 'cl-*' -and -not $vcvars) { $skipped += $build; continue }
    $debug = $build -in 'gride-g', 'cl-Zi'

    # uncaught.cpp
    $names = @(@($thrown.Keys) + @($moves | ForEach-Object { "runtime-$_" }) | ForEach-Object { "uncaught-$build-$_" } | Where-Object { -not $Filter -or $_ -match $Filter })
    if ($names.Count -gt 0) {
        try { $exe = Build 'uncaught.cpp' $build }
        catch { $ran += $names.Count; $failed += $names.Count; "uncaught-${build}: $($_.Exception.Message.Split("`n")[0..3] -join ' | ')"; $names = @() }
        foreach ($kind in $thrown.Keys) {
            $name = "uncaught-$build-$kind"
            if ($names -notcontains $name) { continue }
            $ran++
            try {
                $commands = @()
                # where there are lines: breakpoints after the throw, which the program must never reach
                if ($debug) { $commands += 'bp `uncaught.cpp:' + (MarkLine 'uncaught.cpp' 'after-throw') + '`'; $commands += 'bp `uncaught.cpp:' + (MarkLine 'uncaught.cpp' 'after-main') + '`' }
                $commands += @('g', '.lastevent', 'g', '.lastevent', 'q')
                $said = Session $exe @($kind) $commands
                $named = $thrown[$kind]
                if ($kind -eq 'text' -and $build -like 'cl-*') { $named = $named.Replace(' const', '') }
                $must = @('caught: first',
                          "${stopHead}C\+\+ EH exception - code e06d7363 \(!!! second chance !!!\)$named",
                          "Last event: [0-9a-f]+\.[0-9a-f]+: C\+\+ EH exception - code e06d7363 \(!!! second chance !!!\)$named",
                          'ntdll!NtTerminateProcess\+0x14:',
                          'Last event: [0-9a-f]+\.[0-9a-f]+: Exit process 0:[0-9a-f]+, code e06d7363')
                # the caught exception stops nothing; nothing after the throw runs; Windows runs no unhandled-exception
                # filter under a debugger, so the runtime's terminate message is not printed either
                $mustNot = @('Breakpoint \d+ hit', 'after the throw', 'first chance\)', 'terminate called', 'Couldn''t resolve')
                Check $name $said $must $mustNot
            } catch { $failed++; "${name}: $($_.Exception.Message.Split("`n")[0..3] -join ' | ')" }
        }
        # t and gu from the second chance: each ends the program as g does
        foreach ($move in $moves) {
            $name = "uncaught-$build-runtime-$move"
            if ($names -notcontains $name) { continue }
            $ran++
            try {
                $said = Session $exe @('runtime') @('g', $move, '.lastevent', $move, 'q')
                $must = @('caught: first',
                          "${stopHead}C\+\+ EH exception - code e06d7363 \(!!! second chance !!!\)$($thrown['runtime'])",
                          'ntdll!NtTerminateProcess\+0x14:',
                          'Last event: [0-9a-f]+\.[0-9a-f]+: Exit process 0:[0-9a-f]+, code e06d7363',
                          'No runnable debuggees')
                Check $name $said $must @('after the throw', 'first chance\)', 'terminate called', 'Couldn''t resolve')
            } catch { $failed++; "${name}: $($_.Exception.Message.Split("`n")[0..3] -join ' | ')" }
        }
    }

    # null.c
    $name = "null-$build"
    if ($Filter -and $name -notmatch $Filter) { continue }
    $ran++
    try {
        $exe = Build 'null.c' $build
        $store = MarkLine 'null.c' 'store'
        $commands = @()
        if ($debug) { $commands += 'bp `null.c:' + (MarkLine 'null.c' 'after-store') + '`' }
        $commands += @('g', 'ln', 'p', '.lastevent', 'g', 'q')
        $said = Session $exe @() $commands
        $must = @('before the store',
                  "${stopHead}Access violation - code c0000005 \(!!! second chance !!!\)",
                  'ntdll!NtTerminateProcess\+0x14:',
                  'Last event: [0-9a-f]+\.[0-9a-f]+: Exit process 0:[0-9a-f]+, code c0000005',
                  'No runnable debuggees')
        if ($debug) { $must += ".*null\.c\($store\)" }
        $mustNot = @('Breakpoint \d+ hit', 'after the store', 'thrown:', 'Couldn''t resolve')
        Check $name $said $must $mustNot
    } catch { $failed++; "${name}: $($_.Exception.Message.Split("`n")[0..3] -join ' | ')" }
}
if ($skipped.Count -gt 0) { "left out: the $($skipped -join ' and ') builds (no Visual Studio with the C++ tools found)" }
"$($ran - $failed) of $ran sessions as expected"
if ($failed -gt 0) { "kept: $work" } else { Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue }
exit $(if ($failed -gt 0) { 1 } else { 0 })
