<#
  stack.ps1 - a stack that overflows on vm6747 is said to be one (the gate of Setup 1.10.50). A recursion with no end,
  written by c90 -S for the C6747, is run at the default memory (32 MB: the stack ends above Timer0's registers at
  0x01C20080), at -m 64 (the same floor, a longer stack) and at -m 8 (the registers beyond memory: the stack ends at the
  heap's end). Each run must end with status 70 and a line "stack overflow:" on standard error - before, the default
  run faulted as "a register of Timer0 or the interrupt controller is read and written as an aligned 32-bit word" and
  the -m 8 run went through the heap and the program to "memory access at 3832 is through a null pointer". A program
  that uses its stack and the timer within bounds must run as before: c6747-timer's main.c and vectors.asm.
    stack.ps1 [-Bin <folder with c90.exe and vm6747.exe>]       Exits 1 on any difference.
#>
param([string]$Bin = "")
$ErrorActionPreference = 'Continue'     # vm6747's fault, on stderr, is what the runs read
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'vm6747-stack'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
$c = Join-Path $work 'deep.c'
@('#include <stdio.h>',
  'int deep(int n) { volatile char pad[256]; pad[0] = (char)n; return deep(n + 1) + pad[0]; }',
  'int main(void) { printf("a recursion with no end\n"); printf("%d\n", deep(0)); return 0; }') | Set-Content -Encoding ASCII $c
$s = Join-Path $work 'deep.s'
$o = & (Join-Path $Bin 'c90.exe') -nologo -S $c -arch tms6747 -o $s 2>&1
if ($LASTEXITCODE -ne 0) { throw "c90 failed:`n$($o -join "`n")" }
$bad = 0
foreach ($m in @(), @('-m', '64'), @('-m', '8')) {
    $said = @(& (Join-Path $Bin 'vm6747.exe') @m $s 2>&1 | ForEach-Object { "$_" })
    $code = $LASTEXITCODE
    $line = "$($said | Where-Object { $_ -match '^vm6747: fault' } | Select-Object -First 1)"
    if ($code -ne 70 -or $line -notmatch 'stack overflow: B15 = 0x[0-9a-f]+, under the stack''s bottom') {
        $bad++; "vm6747 $($m -join ' '): exit $code, $line"
    } else { "vm6747 $($m -join ' '): $($line -replace '^.*stack overflow', 'stack overflow')" }
}
# within bounds: the timer example, whose registers lie under the stack
$t = Join-Path $repo 'examples\projects\c6747-timer'
$ts = Join-Path $work 'timer.s'
$o = & (Join-Path $Bin 'c90.exe') -nologo -S (Join-Path $t 'main.c') -arch tms6747 -o $ts 2>&1
if ($LASTEXITCODE -ne 0) { throw "c90 failed on c6747-timer:`n$($o -join "`n")" }
$said = @(& (Join-Path $Bin 'vm6747.exe') $ts (Join-Path $t 'vectors.asm') 2>&1 | ForEach-Object { "$_" })
if ($LASTEXITCODE -ne 0 -or ($said -match 'fault')) { $bad++; "c6747-timer: exit $LASTEXITCODE`n$($said -join "`n")" }
else { "c6747-timer: $($said | Select-Object -Last 1)" }
"vm6747 stack: 4 runs, $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
