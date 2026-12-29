# sploop.ps1 - the loop buffer's instructions (asm6x 1.11). sploop.s and sploop-plain.s are assembled by asm6x, with
# 16-bit instructions and without, and their .text words compared with sploop.expected, which holds cl6x 8.2.2's; then
# every case of sploop-errors.txt is assembled and asm6x must say what the case says, or nothing for "ok".
# -Ti does it all again against the cl6x of CCS 7.4 (8.2.2), 8.3.13 and 8.5.0 LTS under C:\ti: the same words, and every
# case refused by cl6x exactly when by asm6x (a "ti-only" case only by cl6x).
#   sploop.ps1 [-Bin <folder with asm6x.exe>] [-Ti]      Exits 1 on any difference.
param([string]$Bin = (Join-Path $PSScriptRoot '..\..\..\..\GRIDEd\x64\Release'), [switch]$Ti)
$ErrorActionPreference = 'Continue'      # asm6x's messages on stderr are what the cases read
$w = Join-Path $env:TEMP 'asm6x-sploop'
if (Test-Path $w) { Remove-Item $w -Recurse -Force }
New-Item -ItemType Directory $w | Out-Null
$asm = Join-Path $Bin 'asm6x.exe'
$cl6x = @('C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\bin\cl6x.exe', 'C:\ti\ccs2002\ccs\tools\compiler\ti-cgt-c6000_8.3.13\bin\cl6x.exe',
          'C:\ti\ccs2100\ccs\tools\compiler\ti-cgt-c6000_8.5.0.LTS\bin\cl6x.exe')

# the .text section's words of an ELF object, in hex, as one string
function Get-TextWords([string]$obj) {
    $b = [IO.File]::ReadAllBytes($obj)
    $shoff = [BitConverter]::ToUInt32($b, 0x20); $size = [BitConverter]::ToUInt16($b, 0x2e); $num = [BitConverter]::ToUInt16($b, 0x30)
    $strs = [BitConverter]::ToUInt32($b, $shoff + [BitConverter]::ToUInt16($b, 0x32) * $size + 16)
    for ($i = 0; $i -lt $num; $i++) {
        $h = $shoff + $i * $size
        $at = $strs + [BitConverter]::ToUInt32($b, $h); $name = ''
        while ($b[$at] -ne 0) { $name += [char]$b[$at]; $at++ }
        if ($name -ne '.text') { continue }
        $off = [BitConverter]::ToUInt32($b, $h + 16); $len = [BitConverter]::ToUInt32($b, $h + 20)
        return (@(for ($k = 0; $k -lt $len; $k += 4) { [BitConverter]::ToUInt32($b, $off + $k).ToString('x8') }) -join ' ')
    }
    return ''
}

$expected = @{}; $key = $null
foreach ($line in Get-Content (Join-Path $PSScriptRoot 'sploop.expected')) {
    if ($line -match '^\[(.+)\]$') { $key = $Matches[1]; $expected[$key] = @() }
    elseif ($key -and $line -match '^[0-9a-f]') { $expected[$key] += $line.Trim() -split ' +' }
}
$bad = 0; $checks = 0
foreach ($k in $expected.Keys | Sort-Object) {
    $src, $how = $k -split ' '
    $obj = Join-Path $w ("$src$how.obj" -replace '[^\w.]', '')
    $said = & $asm $how (Join-Path $PSScriptRoot $src) -o $obj 2>&1
    $checks++
    if ($LASTEXITCODE -ne 0) { $bad++; "asm6x $how $src failed: $said"; continue }
    $got = Get-TextWords $obj
    if ($got -cne ($expected[$k] -join ' ')) {
        $bad++; $g = $got -split ' '; $e = $expected[$k]; $i = 0
        while ($i -lt $g.Count -and $i -lt $e.Count -and $g[$i] -eq $e[$i]) { $i++ }
        "$k : word $i is $(if ($i -lt $g.Count) { $g[$i] }), cl6x writes $(if ($i -lt $e.Count) { $e[$i] })"
    }
    if ($Ti) {
        foreach ($c in $cl6x) {
            $tiObj = Join-Path $w 'ti.obj'
            & $c -mv6740 --abi=eabi -q $(if ($how -eq '--no_compress') { '--no_compress' }) -c (Join-Path $PSScriptRoot $src) "--output_file=$tiObj" | Out-Null
            $checks++
            if ($LASTEXITCODE -ne 0) { $bad++; "$c refused $src" }
            elseif ((Get-TextWords $tiObj) -cne $got) { $bad++; "$k : the words differ from $c's" }
        }
    }
}

# the rules
$cases = @(); $cur = $null
foreach ($line in Get-Content (Join-Path $PSScriptRoot 'sploop-errors.txt')) {
    if ($line -match '^=== (\S+): (.*)$') { $cur = [pscustomobject]@{ Name = $Matches[1]; Want = $Matches[2]; Lines = @() }; $cases += $cur }
    elseif ($cur) { $cur.Lines += $line }
}
foreach ($c in $cases) {
    $src = Join-Path $w "$($c.Name).s"
    [IO.File]::WriteAllText($src, (($c.Lines -join "`r`n") + "`r`n"))
    $said = (& $asm --no_compress $src -o (Join-Path $w "$($c.Name).obj") 2>&1 | ForEach-Object { "$_" }) -join ' | '
    $refused = $LASTEXITCODE -ne 0
    $checks++
    if ($c.Want -eq 'ok' -or $c.Want -eq 'ti-only') { if ($refused) { $bad++; "$($c.Name): refused - $said" } }
    elseif (-not $refused) { $bad++; "$($c.Name): taken, should say '$($c.Want)'" }
    elseif (-not $said.Contains($c.Want)) { $bad++; "$($c.Name): says '$said', should say '$($c.Want)'" }
    if ($Ti) {
        & $cl6x[0] -mv6740 --abi=eabi -q --no_compress -c $src "--output_file=$(Join-Path $w 'ti.obj')" *> $null
        $tiRefused = $LASTEXITCODE -ne 0
        $checks++
        $want = if ($c.Want -eq 'ti-only') { $true } else { $refused }
        if ($tiRefused -ne $want) { $bad++; "$($c.Name): cl6x 8.2.2 $(if ($tiRefused) { 'refuses' } else { 'takes' }) it" }
    }
}
"asm6x sploop: $checks checks ($($expected.Count) word lists, $($cases.Count) rule cases$(if ($Ti) { ', against cl6x as well' })), $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
