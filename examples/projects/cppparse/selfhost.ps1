# selfhost.ps1 - cppparse builds itself, twice, with nothing but this folder and GRIDE's tools.
#
#   powershell -ExecutionPolicy Bypass -File selfhost.ps1 [-Gride <folder>] [-Compiler <cppparse.exe>] [-Level 0|1|2]
#
# 1. cpp11 builds cppparse, unless -Compiler names one   -> out\self\cppparse.exe
# 2. that one compiles cppparse, GRIDE's link links it   -> out\self\cppparse1.exe
# 3. cppparse1.exe does the same                         -> out\self\cppparse2.exe
# The two generations' objects must be the same bytes, and so must the two programs.
# -Gride: the folder of cpp11.exe and link.exe; else GRIDE_ROOT, a source tree around this folder, the installed GRIDE.
param([string]$Gride = '', [string]$Compiler = '', [ValidateSet('0', '1', '2')][string]$Level = '2')
$ErrorActionPreference = 'Stop'
$here = $PSScriptRoot
$libraries = 'grtstart', 'grtcompat', 'grtcxx', 'grtc', 'grtwin', 'kernel32'

function Test-Gride([string]$f) { $f -and (Test-Path (Join-Path $f 'cpp11.exe')) -and (Test-Path (Join-Path $f 'link.exe')) }
function Find-Gride {
    foreach ($f in $Gride, $env:GRIDE_ROOT) { if ($f) { if (Test-Gride $f) { return (Resolve-Path $f).Path }; throw "no cpp11.exe and link.exe in $f" } }
    foreach ($outlook in 'GRIDEd', 'GRIDE 2.0', 'GRIDE 1.0') {
        $f = Join-Path $here "..\..\..\$outlook\x64\Release"
        if (Test-Gride $f) { return (Resolve-Path $f).Path }
    }
    foreach ($key in 'HKCU:\Software\G. R. Akhtar', 'HKLM:\Software\G. R. Akhtar') {
        if (-not (Test-Path $key)) { continue }
        foreach ($k in @(Get-ChildItem $key -Recurse)) { $f = $k.GetValue('InstallDir'); if (Test-Gride $f) { return (Resolve-Path $f).Path } }
    }
    throw 'GRIDE was not found: name the folder of its cpp11.exe with -Gride'
}
function Invoke-Tool([string]$exe, [string[]]$arguments) {
    $ErrorActionPreference = 'Continue'
    $said = @(& $exe @arguments 2>&1 | ForEach-Object { "$_" })
    if ($LASTEXITCODE -ne 0) { throw "$exe ended with $LASTEXITCODE`n$($said -join "`n")" }
}
# one generation: every object by $exe, linked into $program; the seconds the compiling took
function New-Generation([string]$exe, [string]$objects, [string]$program) {
    New-Item -ItemType Directory -Force $objects | Out-Null
    $watch = [Diagnostics.Stopwatch]::StartNew()
    Invoke-Tool $exe @('@selfhost.txt', "-O$Level", '-j', '1', '-o', $objects)
    $seconds = $watch.Elapsed.TotalSeconds
    $objs = @(Get-ChildItem "$objects\*.obj" | Sort-Object Name | ForEach-Object { "$objects\$($_.Name)" })
    Set-Content "$objects\link.rsp" (@('/nologo', '/subsystem:console', '/timestamp:0', '/stack:8388608', "/out:$program") + $objs + $script:libs) -Encoding Ascii
    Invoke-Tool (Join-Path $bin 'link.exe') @("@$objects\link.rsp")
    $seconds
}

$bin = Find-Gride
$libs = @($libraries | ForEach-Object { '"' + (Join-Path $bin "lib\x86_64-windows\$_.lib") + '"' })
if ($Compiler) { $Compiler = (Resolve-Path $Compiler).Path }
Push-Location $here
try {
    $self = 'out\self'
    if (Test-Path $self) { Remove-Item $self -Recurse -Force }
    New-Item -ItemType Directory $self | Out-Null
    "GRIDE's tools: $bin"
    if (-not $Compiler) {
        $folders = @(Get-ChildItem cppparse -Directory -Recurse | Where-Object { Get-ChildItem "$($_.FullName)\*.cpp" } | ForEach-Object { $_.FullName.Substring($here.Length + 1) })
        $sources = @(Get-ChildItem cppparse -Recurse -Filter *.cpp | ForEach-Object { $_.FullName.Substring($here.Length + 1) })
        Invoke-Tool (Join-Path $bin 'cpp11.exe') (@('-nologo', '-O2') + @($folders | ForEach-Object { "-I$_" }) + $sources + @('-o', "$self\cppparse.exe"))
        $Compiler = "$self\cppparse.exe"
    }
    "the starting compiler: $Compiler"
    $first = New-Generation $Compiler "$self\1" "$self\cppparse1.exe"
    '{0,-16} compiled cppparse in {1,6:N1} s' -f (Split-Path $Compiler -Leaf), $first
    $second = New-Generation "$self\cppparse1.exe" "$self\2" "$self\cppparse2.exe"
    '{0,-16} compiled cppparse in {1,6:N1} s' -f 'cppparse1.exe', $second
    $hash = { param($f) (Get-FileHash $f -Algorithm SHA256).Hash }
    $objects = @(Get-ChildItem "$self\1\*.obj")
    $differ = @($objects | Where-Object { (& $hash $_.FullName) -ne (& $hash "$self\2\$($_.Name)") })
    if ($differ.Count) { throw "the generations differ in $($differ.Count) of $($objects.Count) objects: $(($differ | ForEach-Object Name) -join ', ')" }
    if ((& $hash "$self\cppparse1.exe") -ne (& $hash "$self\cppparse2.exe")) { throw 'the objects are the same, the two programs are not' }
    "self-hosted: $($objects.Count) objects and the program are the same in both generations"
} finally { Pop-Location }
