<#
  underscore.ps1 - TI COFF's leading underscore matched (lnk6x 1.13).

    .\underscore.ps1 [-Bin <toolchain folder>]

  Assembly of COFF's days (CCS 3.x, cl6x before 8.0) names C's `counter` `_counter`. Under EABI, which
  lnk6x links, C's name has no underscore, and lnk6x 1.12 stopped on "unresolved symbols: counter"; so do
  TI's cl6x 8.2.2, 8.3.13 and 8.5.0 (COFF ABI support ended with 8.0). lnk6x 1.13 gives a name that nothing
  defines its twin's definition, and says so (the user, 2026-12-18) - since 1.17 in one short note for all the
  names of a link, which shows each as its underscored one, and name by name in the map (notes.ps1 has the rest):
    c-asm      C asks for counter and get_count, a .asm defines _counter and _get_count  -> runs, prints "count 5"
    c-s        the same from a .s
    asm-rts    a .asm calls _puts (the runtime's puts, pulled from rts6x.lib) and reads _hello, C++'s
               extern "C" hello                                                         -> runs, prints its text
    real-wins  C defines counter and a .asm defines _counter as well: no match, C's is taken, no note
    vectors    an interrupt vector table in assembly: C takes the address of intcVectorTable, which the .asm defines as
               _intcVectorTable, and the table branches to _timer_isr, C's timer_isr    -> runs, on its 1024-byte boundary
    refused    a name nothing defines: the link is refused, and its map names the library each object came from,
               "memcpy.obj  (from rts6x.lib)" (lnk6x 1.14; "from a library" before)
  Each program is built by c90 or cpp11 -arch tms6747 and run by sim6747 --run.
  -Bin (c90, cpp11, asm6x, lnk6x, sim6747, lib\tms6747) defaults to GRIDEd\x64\Release.
  Exit code 0 when every case passes. The work folder (%TEMP%\lnk6x-underscore-<pid>) is removed then.
#>
param([string]$Bin = "")
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$repo = (Resolve-Path (Join-Path $here '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP "lnk6x-underscore-$PID"
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

function Invoke-Exe($exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'
    $o = & $exe @a 2>&1 | ForEach-Object { "$_" } | Out-String
    return @{ code = $LASTEXITCODE; text = $o.Trim() }
}
function Put($name, [string[]]$lines) { [IO.File]::WriteAllText((Join-Path $work $name), ($lines -join "`r`n") + "`r`n") }

$countAsm = @("`t.global _counter", "`t.global _get_count", "`t.bss _counter,4,4", "`t.text", "_get_count:",
              "`tMVKL _counter,A4", "`tMVKH _counter,A4", "`tLDW *A4,A4", "`tNOP 4", "`tB B3", "`tNOP 5")
Put 'count.asm' $countAsm
Put 'count.s' $countAsm
Put 'main.c' @('#include <stdio.h>', 'extern int counter;', 'extern int get_count(void);',
               'int main(void) { counter = 5; printf("count %d\n", get_count()); return get_count(); }')
Put 'say.asm' @("`t.global _say", "`t.global _puts", "`t.global _hello", "`t.text", "_say:", "`tSTW B3,*B15--[2]",
                "`tMVKL _hello,A4", "`tMVKH _hello,A4", "`tCALLP _puts,B3", "`tLDW *++B15[2],B3", "`tNOP 4", "`tB B3", "`tNOP 5")
Put 'say.cpp' @('extern "C" void say(void);', 'extern "C" { char hello[] = "from assembly"; }', 'int main() { say(); return 3; }')
Put 'own.asm' @("`t.global _counter", "`t.bss _counter,4,4")
Put 'own.c' @('#include <stdio.h>', 'int counter = 9;', 'int main(void) { printf("own %d\n", counter); return counter; }')

Put 'vec.asm' @("`t.global _intcVectorTable", "`t.global _timer_isr", "`t.sect `".vecs`"", "`t.align 1024", "_intcVectorTable:",
                "`tMVKL _timer_isr,B0", "`tMVKH _timer_isr,B0", "`tB B0", "`tNOP 5", "`tNOP", "`tNOP", "`tNOP", "`tNOP")
Put 'vec.c' @('#include <stdio.h>', 'extern unsigned int intcVectorTable[];', 'int ticks = 0;',
              'void timer_isr(void) { ticks++; }', 'typedef void (*vector)(void);',
              'int main(void) { ((vector)intcVectorTable)(); printf("ticks %d, off by %u\n", ticks, (unsigned int)intcVectorTable & 1023u); return ticks; }')
Put 'gone.c' @('#include <string.h>', 'extern int gone;', 'int a[2], b[2];', 'int main(void) { memcpy(b, a, sizeof b); return gone; }')
Put 'gone.cmd' @('--rom_model', '--stack_size=0x1000', '--heap_size=0x1000', 'MEMORY { RAM : o = 0xC0000000, l = 0x100000 }',
                 ('SECTIONS { ' + (('.text .const .switch .cinit .init_array .neardata .rodata .bss .data .far .fardata .cio .stack .sysmem .args' -split ' ' |
                  ForEach-Object { "$_ > RAM" }) -join ' ') + ' }'))

$cases = @(
    @{ name = 'c-asm';     cc = 'c90.exe';   src = @('main.c', 'count.asm'); out = 'count 5';       code = 5; notes = @('counter = _counter', 'get_count = _get_count') },
    @{ name = 'c-s';       cc = 'c90.exe';   src = @('main.c', 'count.s');   out = 'count 5';       code = 5; notes = @('counter = _counter', 'get_count = _get_count') },
    @{ name = 'asm-rts';   cc = 'cpp11.exe'; src = @('say.cpp', 'say.asm'); out = 'from assembly'; code = 3; notes = @('_puts = puts', '_hello = hello', 'say = _say') },
    @{ name = 'real-wins'; cc = 'c90.exe';   src = @('own.c', 'own.asm');   out = 'own 9';         code = 9; notes = @() },
    @{ name = 'vectors';   cc = 'c90.exe';   src = @('vec.c', 'vec.asm');   out = 'ticks 1, off by 0'; code = 1; notes = @('intcVectorTable = _intcVectorTable', '_timer_isr = timer_isr') }
)
$failed = 0
Push-Location $work
try {
    foreach ($c in $cases) {
        $why = @()
        $b = Invoke-Exe (Join-Path $Bin $c.cc) (@('-nologo', '-arch', 'tms6747') + $c.src + @('-o', "$($c.name).out"))
        if ($b.code -ne 0) { $why += "build: exit $($b.code)`n$($b.text)" }
        else {
            # 1.17: one note for all the names, each shown with its underscore, and the map's list of them - asked for, taken, defined in
            $said = @($b.text -split "`r?`n" | Where-Object { $_ -match '^lnk6x: note: .*leading underscore' })
            $map = if (Test-Path "$($c.name).map") { [IO.File]::ReadAllText((Join-Path $work "$($c.name).map")) } else { '' }
            if ($c.notes.Count -eq 0) {
                if ($said.Count) { $why += "a note on names, where none is matched:`n$($said -join "`n")" }
                if ($map -match 'NAMES MATCHED') { $why += 'the map lists matched names, where none is matched' }
            } elseif ($said.Count -ne 1) { $why += "$($said.Count) notes on the names, 1 wanted:`n$($said -join "`n")" }
            else {
                $one = if ($c.notes.Count -eq 1) { '1 name matched without its leading underscore' } else { "$($c.notes.Count) names matched without their leading underscore" }
                if ($said[0] -notlike "lnk6x: note: $one (*) - listed in $($c.name).map") { $why += "the note is not '$one (...) - listed in $($c.name).map':`n$($said[0])" }
                foreach ($n in $c.notes) {
                    $asked, $taken = $n -split ' = '
                    $shown = if ($asked.StartsWith('_')) { $asked } else { $taken }
                    if ($said[0] -notmatch "[(] ?(\S+, )*$([regex]::Escape($shown))[,)]") { $why += "the note does not name $shown`:`n$($said[0])" }
                    if ($map -notmatch "(?m)^$([regex]::Escape($asked)) +$([regex]::Escape($taken)) +\S") { $why += "the map does not list '$n'" }
                }
                if ($map -notmatch "(?m)^\[$($c.notes.Count) names?\]") { $why += "the map does not count $($c.notes.Count) names" }
            }
            $r = Invoke-Exe (Join-Path $Bin 'sim6747.exe') @('--run', "$($c.name).out")
            if ($r.text -ne $c.out) { $why += "printed '$($r.text)', wanted '$($c.out)'" }
            if ($r.code -ne $c.code) { $why += "exit code $($r.code), wanted $($c.code)" }
        }
        if ($why.Count) { $failed++; Write-Host "FAIL $($c.name)`n  $($why -join "`n  ")" } else { Write-Host "ok   $($c.name)" }
    }
    $why = @()
    $b = Invoke-Exe (Join-Path $Bin 'c90.exe') @('-nologo', '-arch', 'tms6747', '-c', 'gone.c', '-o', 'gone.obj')
    if ($b.code -ne 0) { $why += "build: exit $($b.code)`n$($b.text)" }
    $b = Invoke-Exe (Join-Path $Bin 'lnk6x.exe') @('gone.obj', 'gone.cmd', '-i', (Join-Path $Bin 'lib\tms6747'), '-l', 'rts6x.lib', '-m', 'gone.map', '-o', 'gone.out')
    if ($b.code -eq 0 -or $b.text -notmatch 'unresolved symbol: gone') { $why += "not refused for gone: exit $($b.code)`n$($b.text)" }
    $map = if (Test-Path 'gone.map') { [IO.File]::ReadAllText((Join-Path $work 'gone.map')) } else { '' }
    if ($map -notmatch 'memcpy\.obj  \(from rts6x\.lib\)') { $why += "the map does not name memcpy.obj's library:`n$map" }
    if ($why.Count) { $failed++; Write-Host "FAIL refused`n  $($why -join "`n  ")" } else { Write-Host "ok   refused" }
} finally { Pop-Location }
if ($failed) { Write-Host "underscore: $failed of $($cases.Count + 1) failed (work folder $work)"; exit 1 }
Remove-Item $work -Recurse -Force
Write-Host "underscore: $($cases.Count + 1) of $($cases.Count + 1) as expected"
exit 0
