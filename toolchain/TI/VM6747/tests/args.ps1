<#
  args.ps1 - main's arguments on vm6747 after static constructors (the gate of Setup 1.10.50). vm6747 set argc (A4)
  and argv (B4) before it ran the .init_array, and each constructor's call set A4 and B4 and left them as they ended:
  a C++ program with a global object read its arguments from what its last constructor left - the compilerpp
  example faulted on argv[1] ("a 4-byte access at ... is not aligned"), while sim6747 ran it. A C++ program with a
  global std::string and a C program without one, written by cpp11 -S and c90 -S for the C6747, are run with
  "-- one two"; each must print argc 3 and both words.
    args.ps1 [-Bin <folder with cpp11.exe, c90.exe and vm6747.exe>]       Exits 1 on any difference.
#>
param([string]$Bin = "")
$ErrorActionPreference = 'Continue'     # vm6747's fault, on stderr, is what a failing run shows
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'vm6747-args'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
$cases = @(
    @{ name = 'global.cpp'; tool = 'cpp11'; text = @(
        '#include <cstdio>',
        '#include <string>',
        'std::string greeting("made before main");      // a static constructor: the .init_array runs it',
        'int main(int argc, char **argv)',
        '{',
        '    std::printf("argc %d\n", argc);',
        '    for (int i = 1; i < argc; i++) std::printf("argv[%d] %s\n", i, argv[i]);',
        '    std::printf("%s\n", greeting.c_str());',
        '    return 0;',
        '}');
       expected = @('argc 3', 'argv[1] one', 'argv[2] two', 'made before main') },
    @{ name = 'plain.c'; tool = 'c90'; text = @(
        '#include <stdio.h>',
        'int main(int argc, char **argv)',
        '{',
        '    int i;',
        '    printf("argc %d\n", argc);',
        '    for (i = 1; i < argc; i++) printf("argv[%d] %s\n", i, argv[i]);',
        '    return 0;',
        '}');
       expected = @('argc 3', 'argv[1] one', 'argv[2] two') })
$bad = 0
foreach ($k in $cases) {
    $src = Join-Path $work $k.name
    $k.text | Set-Content -Encoding ASCII $src
    $s = [IO.Path]::ChangeExtension($src, '.s')
    $o = & (Join-Path $Bin "$($k.tool).exe") -nologo -S $src -arch tms6747 -o $s 2>&1
    if ($LASTEXITCODE -ne 0) { throw "$($k.tool) failed on $($k.name):`n$($o -join "`n")" }
    $said = @(& (Join-Path $Bin 'vm6747.exe') $s -- one two 2>&1 | ForEach-Object { "$_" })
    $code = $LASTEXITCODE
    if ($code -ne 0 -or (Compare-Object $k.expected $said -SyncWindow 0)) {
        $bad++; "$($k.name): exit $code"; $said | Select-Object -First 6 | ForEach-Object { "    $_" }
    } else { "$($k.name): $($said -join ' | ')" }
}
"vm6747 args: $($cases.Count) programs, $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
