<#
  linux-static.ps1 - c90's Linux x86-64 code held against its Windows code, with no Linux machine and no GCC here
  (the optimizer group's design, section 1.4: Linux is unproven until it runs on one).

  kernels.c is compiled to assembly twice at -O1 and at -O2: for x86_64-linux (System V) and for x86_64-windows in
  the same GNU spelling (-masm=gnu-elf). Linux and Windows share every x86 code path, so each function's instructions
  should be the same apart from the ABI: argument and callee-saved registers, the frame (Microsoft's shadow space and
  XMM saves), and System V's count of vector registers in al before a call. Registers are named by class (%R, %X), frame
  offsets dropped, prologue and epilogue left out; what then differs is listed per function, and each difference is a
  finding to explain (vincenty: System V keeps no XMM register across a call, so doubles live across one are spilled).

    .\linux-static.ps1 [-Bin <toolchain>] [-Extra '--ir'] [-Out <folder>] [-Show 12]
  Prints, for each level, one line per function: Windows and Linux instruction counts and how many differ, and the
  first -Show differing lines of each (- Windows only, + Linux only). Exits 0; it judges nothing by itself.
#>
param([string]$Bin = "", [string]$Extra = "", [string]$Out = (Join-Path $env:TEMP 'gride-linux-static'), [int]$Show = 12)
$ErrorActionPreference = 'Stop'
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\GRIDEd\x64\Release')).Path }
$c90 = Join-Path $Bin 'c90.exe'
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory $Out | Out-Null
$src = Join-Path $PSScriptRoot 'kernels.c'

# kernels.c's clock is QueryPerformanceCounter's on Windows and TSCL's on the C6747; for Linux the Windows one is
# compiled (-D_WIN32), never linked, so that the kernels themselves are the same source on both
function Build([string]$arch, [string[]]$more, [string]$level, [string]$file) {
    $a = @('-nologo', $level, '-S', '-arch', $arch, '-D_WIN32') + $more
    if ($Extra) { $a += $Extra.Split(' ', [StringSplitOptions]::RemoveEmptyEntries) }
    $a += @($src, '-o', $file)
    $o = & $c90 @a 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { throw "c90 $($a -join ' ')`n$($o -join "`n")" }
}

# Each function's instructions, normalised: registers by class, frame offsets dropped, labels local to the function
function Functions([string]$file) {
    $fns = [ordered]@{}; $name = $null; $body = $null; $al = $null
    foreach ($line in [IO.File]::ReadAllLines($file)) {
        if ($line -match '^([A-Za-z_][A-Za-z0-9_.$]*):\s*$' -and $line -notmatch '^\.L') { $name = $Matches[1]; $body = New-Object System.Collections.ArrayList; $fns[$name] = $body; continue }
        if ($null -eq $body) { continue }
        if ($line -match '^\s*\.size\s') { $body = $null; continue }
        $t = $line.Trim()
        if ($t -eq '' -or $t.StartsWith('.') -or $t.EndsWith(':') -or $t.StartsWith('#')) { continue }
        if ($t -match '^(push|pop|leave|ret)\b') { continue }
        if ($t -match '^(sub|add|lea|mov)\b.*%rsp\s*$') { continue }                 # the frame made and undone
        if ($t -match '^movaps\b.*\(%r[bs]p\)') { continue }                         # Microsoft's XMM saves
        if ($t -match '^(mov\s+\$\d+,\s*%eax|xor\s+%eax,\s*%eax)$') { $al = $t; continue }    # System V's count in al,
        if ($al) { if ($t -notmatch '^call\b') { [void]$body.Add(($al -replace '%eax', '%R')) }; $al = $null }   # if a call follows
        $t = $t -replace '\.L[A-Za-z0-9_.$]+', 'L'
        $t = $t -replace '-?\d+\(%r[bs]p\)', 'F(%rbp)'
        $t = $t -replace '%xmm\d+', '%X'
        $t = $t -replace '%(r[a-z0-9]+|e[a-z]{2}|[a-d][lhx]|[sd]il|[sb]pl|[sd]i|[sb]p)\b', '%R'
        $t = $t -replace '\s+', ' '
        [void]$body.Add($t)
    }
    $fns
}

# The lines of a not in b and of b not in a, in order (a longest common subsequence)
function Difference($a, $b) {
    $n = $a.Count; $m = $b.Count
    $l = New-Object 'int[,]' ($n + 1), ($m + 1)
    for ($i = $n - 1; $i -ge 0; $i--) { for ($j = $m - 1; $j -ge 0; $j--) {
        $i1 = $i + 1; $j1 = $j + 1
        if ($a[$i] -eq $b[$j]) { $l[$i, $j] = $l[$i1, $j1] + 1 }
        else { $down = $l[$i1, $j]; $right = $l[$i, $j1]; $l[$i, $j] = [Math]::Max($down, $right) } } }
    $d = New-Object System.Collections.ArrayList; $i = 0; $j = 0
    while ($i -lt $n -and $j -lt $m) {
        if ($a[$i] -eq $b[$j]) { $i++; $j++ }
        elseif ($l[($i + 1), $j] -ge $l[$i, ($j + 1)]) { [void]$d.Add("- $($a[$i])"); $i++ }
        else { [void]$d.Add("+ $($b[$j])"); $j++ }
    }
    while ($i -lt $n) { [void]$d.Add("- $($a[$i])"); $i++ }
    while ($j -lt $m) { [void]$d.Add("+ $($b[$j])"); $j++ }
    , $d
}

"c90: $((& $c90 --version 2>&1 | Select-Object -First 1))  (Linux unproven: compiled only, never run)"
foreach ($level in '-O1', '-O2') {
    $w = Join-Path $Out "windows$level.s"; $l = Join-Path $Out "linux$level.s"
    Build 'x86_64-windows' @('-masm=gnu-elf') $level $w
    Build 'x86_64-linux' @() $level $l
    $fw = Functions $w; $fl = Functions $l
    ''
    "$level  function: Windows / Linux instructions, differing"
    $same = 0
    foreach ($name in $fw.Keys) {
        if (-not $fl.Contains($name)) { "  $name : Windows only"; continue }
        $d = Difference $fw[$name] $fl[$name]
        if ($d.Count -eq 0) { $same++; continue }
        "  {0,-14} {1,4} / {2,-4} {3} differ" -f $name, $fw[$name].Count, $fl[$name].Count, $d.Count
        $d | Select-Object -First $Show | ForEach-Object { "      $_" }
    }
    foreach ($name in $fl.Keys) { if (-not $fw.Contains($name)) { "  $name : Linux only" } }
    "  $same functions the same"
}
