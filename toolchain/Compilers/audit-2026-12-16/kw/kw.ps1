<#
  kw.ps1 - the name probes of the full-scale audit of 2026-12-16 (finding C4, and C3's registers).

  A C name the assembler takes for one of its own words - a MASM directive or operator (Windows) or a C6000 register
  or mnemonic (the C6747) - breaks the build or, worse, builds into a wrong program. For each name below this writes
  three small programs and builds each with c90 and with cpp11 -xc++, for Windows and for the C6747:
    f   int NAME(int x) { return x + 1; }  called with 41      - must print 42
    v   int NAME = 41; plus a static, added to it              - must print 44
    e   (C++, the e-names only) extern "C" function and object  - must print 42
  The Windows builds run here, the C6747 builds in sim6747 --run.

  kw-known.txt lists the builds that fail today (one per line: probe compiler target), C4's faults until WP2.4 mends
  them. A failure listed there is reported as known; one not listed is a regression; a listed one that now passes is
  reported too ("NOW PASSES"), so the package that mends it shortens the list. Two of its lines are not C4's but C3's
  (WP1.1), and say so after a '#': a function named IRP or NRP built by c90 for the C6747 at -O0 is called with
  `B IRP` / `B NRP`, which asm6x reads as the branch through that register - the program runs to address 0, where
  c90 1.18's printed 42. They are counted on their own.
  The list holds only what a package is to mend: the audit's name `extern`, a keyword of C, is not probed (every
  build refused it, rightly), and `public`, a keyword of C++, is probed with c90 only.
  kw-audit.txt is the audit's own result, kept as it was, `extern` and `public` in it (its f_A4/f_a4 pairs ran one
  file: the audit's folder could not hold two names differing in case). The programs are written under %TEMP% with
  numbered file names, for the same reason.

    .\kw.ps1 [-Bin <toolchain folder>] [-Filter <regex on the probe name>] [-Jobs 8] [-Record]
  -Record writes kw-known.txt from this run (for the package that mends C4, after checking each line it removes);
  C3's lines keep their mark.
#>
param([string]$Bin = "", [string]$Filter = "", [int]$Jobs = 8, [switch]$Record)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'gride-kw'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

# MASM's words, C6000 registers and mnemonics, and a few control names (the audit's list; A4/a4, B/b, B15/b15, DP/dp,
# FP/fp, MVK/mvk, NOP/nop, add/ADD, irp/IRP, text/TEXT both spellings; without the audit's `extern`, a keyword of C).
$names = @('A0', 'A4', 'a4', 'AMR', 'B', 'b', 'B15', 'b15', 'B3', 'CSR', 'DP', 'dp', 'FP', 'fp', 'ILC', 'LDW', 'MV', 'MVK', 'mvk',
    'NOP', 'nop', 'NRP', 'PCE1', 'RILC', 'STW', 'add', 'ADD', 'addr', 'al', 'alias', 'align', 'and_', 'asg', 'assume', 'ax', 'basic',
    'bss', 'byte', 'c', 'call', 'catstr', 'ch', 'cinit', 'cl', 'code', 'comment', 'const_', 'cref', 'cs', 'data', 'db', 'dd', 'def',
    'dosseg', 'dq', 'dup', 'dw', 'dword', 'dx', 'eax', 'echo', 'end', 'endloop', 'endm', 'endp', 'ends', 'eq', 'equ', 'eval', 'even',
    'exit', 'exitm', 'extrn', 'far', 'fardata', 'flat', 'fortran', 'frame', 'fs', 'fword', 'ge', 'global', 'goto_', 'group',
    'gt', 'high', 'imagerel', 'in', 'include', 'instr', 'invoke', 'irp', 'IRP', 'irpc', 'label', 'le', 'length', 'lengthof', 'listing',
    'local', 'lock', 'loop', 'loop_', 'low', 'lroffset', 'lt', 'macro', 'main2', 'mask', 'mod', 'model', 'mov', 'name', 'ne', 'near',
    'nolist', 'not_', 'offset', 'option', 'or_', 'org', 'out', 'oword', 'page', 'pascal', 'pop', 'proc', 'ptr', 'public', 'purge',
    'push', 'qword', 'radix', 'rax', 'real4', 'real8', 'record', 'ref', 'repeat', 'rept', 'ret', 'rsp', 'sbyte', 'sdword', 'sect',
    'sectionrel', 'seg', 'segment', 'set', 'shl', 'short_', 'size', 'sizeof_', 'sp', 'st', 'stack', 'startup', 'stdcall', 'str',
    'struc', 'substr', 'subtitle', 'sword', 'syscall', 'tbyte', 'test', 'text', 'TEXT', 'textequ', 'this_', 'title', 'type', 'usect',
    'uses', 'wait', 'width', 'word', 'xmm0', 'xor_')
$enames = @('A4', 'B3', 'a10', 'alias', 'b9', 'code', 'frame', 'option', 'repeat', 'str')
$cppWords = @('public')     # keywords of C++: probed with c90 only
# C3's faults among the failures (WP1.1), not C4's: marked in kw-known.txt and counted apart
$c3 = @('f_IRP.c c90 6', 'f_NRP.c c90 6')
$c3Mark = '   # C3 (WP1.1): called with B IRP / B NRP, the program runs to address 0'

$probes = @(); $i = 0
foreach ($n in $names) {
    $i++
    $probes += @{ probe = "f_$n.c"; file = ('f{0:000}.c' -f $i); want = '42'; conly = ($cppWords -ccontains $n)
                  text = "#include <stdio.h>`nint $n(int x) { return x + 1; }`nint main(void) { printf(`"%d\n`", $n(41)); return 0; }`n" }
    $probes += @{ probe = "v_$n.c"; file = ('v{0:000}.c' -f $i); want = '44'; conly = ($cppWords -ccontains $n)
                  text = "#include <stdio.h>`nint $n = 41; static int q = 3;`nint main(void) { $n += q; printf(`"%d\n`", $n); return 0; }`n" }
}
$i = 0
foreach ($n in $enames) {
    $i++
    $probes += @{ probe = "e_$n.cpp"; file = ('e{0:00}.cpp' -f $i); want = '42'; cpp = $true
                  text = "#include <stdio.h>`nextern `"C`" int $n(int x) { return x + 1; }`nextern `"C`" { int v$n; }`nnamespace { int zz; }`nint main() { printf(`"%d\n`", $n(41)); return 0; }`n" }
}
if ($Filter) { $probes = @($probes | Where-Object { $_.probe -match $Filter }) }
$runs = @()
foreach ($p in $probes) {
    [IO.File]::WriteAllText((Join-Path $work $p.file), $p.text)
    foreach ($comp in $(if ($p.cpp) { @('cpp11') } elseif ($p.conly) { @('c90') } else { @('c90', 'cpp11') })) {
        foreach ($t in @('w', '6')) { $runs += [pscustomobject]@{ probe = $p.probe; file = $p.file; want = $p.want; comp = $comp; target = $t } }
    }
}

$one = {
    param($runs, $Bin, $work)
    function Run([string]$exe, [string[]]$a, [int]$secs) {
        $psi = New-Object Diagnostics.ProcessStartInfo $exe
        $psi.Arguments = ($a | ForEach-Object { if ($_ -match '\s') { '"' + $_ + '"' } else { $_ } }) -join ' '
        $psi.UseShellExecute = $false; $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true; $psi.WorkingDirectory = $work
        $pr = [Diagnostics.Process]::Start($psi)
        $o = $pr.StandardOutput.ReadToEndAsync(); $e = $pr.StandardError.ReadToEndAsync()
        if (-not $pr.WaitForExit($secs * 1000)) { try { $pr.Kill() } catch {}; return @{ rc = -1; text = "did not end in $secs s" } }
        return @{ rc = $pr.ExitCode; text = ($o.Result + $e.Result).Trim() }
    }
    foreach ($r in $runs) {
        $stem = [IO.Path]::GetFileNameWithoutExtension($r.file) + "-$($r.comp)-$($r.target)"
        $src = Join-Path $work $r.file
        $x = @(); if ($r.comp -eq 'cpp11') { $x += '-xc++' }
        if ($r.target -eq 'w') { $prog = Join-Path $work "$stem.exe"; $arch = 'x86_64-windows' } else { $prog = Join-Path $work "$stem.out"; $arch = 'tms6747' }
        $b = Run (Join-Path $Bin "$($r.comp).exe") ($x + @('-nologo', $src, '-arch', $arch, '-o', $prog)) 120
        $result = ''
        if ($b.rc -ne 0 -or -not (Test-Path $prog)) {
            $line = @($b.text -split "`r?`n" | Where-Object { $_ -match 'error|fail' })[0]; if (-not $line) { $line = ($b.text -split "`r?`n")[0] }
            $result = "BUILD FAIL: $line"
        } else {
            $s = if ($r.target -eq 'w') { Run $prog @() 30 } else { Run (Join-Path $Bin 'sim6747.exe') @('--run', $prog) 60 }
            $said = ($s.text -split "`r?`n")[0]
            if ($s.rc -ne 0 -or $said -cne $r.want) { $result = "RUN: $said$(if ($s.rc -ne 0) { " (exit $($s.rc))" })" }
        }
        [pscustomobject]@{ key = "$($r.probe) $($r.comp) $($r.target)"; result = $result }
    }
}
$slices = @(for ($k = 0; $k -lt $Jobs; $k++) { , @(for ($j = $k; $j -lt $runs.Count; $j += $Jobs) { $runs[$j] }) })
$running = @(foreach ($s in $slices) { if ($s.Count) { Start-Job -ScriptBlock $one -ArgumentList $s, $Bin, $work } })
$results = @($running | Wait-Job | Receive-Job); $running | Remove-Job

$knownFile = Join-Path $PSScriptRoot 'kw-known.txt'
$known = New-Object System.Collections.Hashtable ([StringComparer]::Ordinal)    # f_irp.c and f_IRP.c are two probes
if (Test-Path $knownFile) { foreach ($l in Get-Content $knownFile) { $l = ($l -replace '#.*$', '').Trim(); if ($l) { $known[$l] = $true } } }
if ($Record) {
    @('# The name probes that fail today (kw.ps1 -Record): probe compiler target (w = Windows, 6 = the C6747). C4, until WP2.4,',
      '# but for the lines marked C3, which are WP1.1''s.') +
        @($results | Where-Object { $_.result } | Sort-Object key | ForEach-Object { if ($c3 -ccontains $_.key) { $_.key + $c3Mark } else { $_.key } }) | Set-Content -Encoding ASCII $knownFile
    "kw: $($results.Count) builds; the $(@($results | Where-Object { $_.result }).Count) that fail recorded in kw-known.txt"
    exit 0
}
$failed = 0; $stillKnown = 0; $knownC3 = 0
foreach ($r in @($results | Sort-Object key)) {
    if ($r.result -and $known[$r.key]) { if ($c3 -ccontains $r.key) { $knownC3++ } else { $stillKnown++ } }
    elseif ($r.result) { $failed++; "$($r.key): $($r.result)" }
    elseif ($known[$r.key]) { $failed++; "$($r.key): NOW PASSES - take it out of kw-known.txt" }
}
"kw: $($results.Count) builds, $($results.Count - $failed - $stillKnown - $knownC3) as they should be, $stillKnown known failing (C4, until WP2.4), $knownC3 known failing (C3, WP1.1: a wrong program on the C6747), $failed other"
exit $(if ($failed -gt 0) { 1 } else { 0 })
