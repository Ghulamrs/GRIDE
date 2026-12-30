<#
  strto.ps1 - vm6747's string conversions (the gate of Setup 1.10.50): strtod and its C99 siblings strtof, strtold,
  strtoll, strtoull, strtoimax and strtoumax, each with its end pointer, a value out of range setting errno to ERANGE.
  Before, vm6747 refused a program that names one of the six ("undefined symbol 'strtold'": the compilerpp example,
  whose std::stold calls strtold), though sim6747 runs it with rts6x.lib. The program is written by c90 -S for the
  C6747 and run by vm6747; its lines must be the ones below, which are what sim6747 prints for it with rts6x.lib.
    strto.ps1 [-Bin <folder with c90.exe and vm6747.exe>]       Exits 1 on any difference.
#>
param([string]$Bin = "")
$ErrorActionPreference = 'Continue'     # vm6747's refusal, on stderr, is what a failing run shows
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'vm6747-strto'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
$c = Join-Path $work 'strto.c'
@('#include <stdio.h>',
  '#include <errno.h>',
  'double strtod(const char *, char **);',
  'float strtof(const char *, char **);',
  'long double strtold(const char *, char **);',
  'long long strtoll(const char *, char **, int);',
  'unsigned long long strtoull(const char *, char **, int);',
  'long long strtoimax(const char *, char **, int);',
  'unsigned long long strtoumax(const char *, char **, int);',
  'int main(void)',
  '{',
  '    char *end; const char *s;',
  '    s = "  -12345678901234xyz"; errno = 0;',
  '    { long long v = strtoll(s, &end, 10); printf("strtoll %lld end+%d errno %d\n", v, (int)(end - s), errno); }',
  '    s = "ffffffffffffffff"; errno = 0;',
  '    { unsigned long long v = strtoull(s, &end, 16); printf("strtoull %llu end+%d errno %d\n", v, (int)(end - s), errno); }',
  '    s = "99999999999999999999"; errno = 0;',
  '    { long long v = strtoll(s, &end, 10); printf("strtoll %lld errno %d\n", v, errno); }',
  '    s = "0x1F rest"; errno = 0;',
  '    { long long v = strtoimax(s, &end, 0); printf("strtoimax %lld end+%d\n", v, (int)(end - s)); }',
  '    s = "077";',
  '    { unsigned long long v = strtoumax(s, &end, 0); printf("strtoumax %llu end+%d\n", v, (int)(end - s)); }',
  '    s = "2.5e3 m";',
  '    { float f = strtof(s, &end); printf("strtof %.1f end+%d\n", (double)f, (int)(end - s)); }',
  '    s = "-0.125";',
  '    { long double d = strtold(s, &end); printf("strtold %.4f end+%d\n", (double)d, (int)(end - s)); }',
  '    s = "1e999"; errno = 0;',
  '    { double d = strtod(s, &end); printf("strtod %s errno %d\n", d > 1e308 ? "inf" : "finite", errno); }',
  '    return 0;',
  '}') | Set-Content -Encoding ASCII $c
$expected = @(
  'strtoll -12345678901234 end+17 errno 0',
  'strtoull 18446744073709551615 end+16 errno 0',
  'strtoll 9223372036854775807 errno 34',
  'strtoimax 31 end+4',
  'strtoumax 63 end+3',
  'strtof 2500.0 end+5',
  'strtold -0.1250 end+6',
  'strtod inf errno 34')
$s = Join-Path $work 'strto.s'
$o = & (Join-Path $Bin 'c90.exe') -nologo -S $c -arch tms6747 -o $s 2>&1
if ($LASTEXITCODE -ne 0) { throw "c90 failed:`n$($o -join "`n")" }
$said = @(& (Join-Path $Bin 'vm6747.exe') $s 2>&1 | ForEach-Object { "$_" })
$code = $LASTEXITCODE
$bad = 0
if ($code -ne 0) { $bad++; "vm6747: exit $code"; $said | Select-Object -First 5 }
for ($i = 0; $i -lt $expected.Count; $i++) {
    if ($said[$i] -ne $expected[$i]) { $bad++; "line $($i + 1): expected '$($expected[$i])'"; "line $($i + 1): got      '$($said[$i])'" }
    else { "ok   $($expected[$i])" }
}
"vm6747 strto: $($expected.Count) lines, $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
