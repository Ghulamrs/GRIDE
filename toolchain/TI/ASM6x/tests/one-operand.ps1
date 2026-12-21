# one-operand.s assembled by asm6x with 16-bit instructions and without, read back by `sim6747 --dis`: every instruction
# must come back as it was written. -Ti compares the words with those of the cl6x 8.2.2 of CCS 7.4 as well.
#   one-operand.ps1 [-Bin <folder with asm6x.exe and sim6747.exe>] [-Ti]      Exits 1 on any difference.
param([string]$Bin = (Join-Path $PSScriptRoot '..\..\..\..\GRIDEd\x64\Release'), [switch]$Ti)
$ErrorActionPreference = 'Stop'
$src = Join-Path $PSScriptRoot 'one-operand.s'; $w = Join-Path $env:TEMP 'asm6x-tests'
New-Item -ItemType Directory -Force $w | Out-Null
$want = @(Get-Content $src | Where-Object { $_ -match '^\t[A-Z]' -and $_ -notmatch 'NOP' } | ForEach-Object { ($_ -replace '\s+\.(\w+)\s+', '.$1 ' -replace ', ', ',').Trim() })
$bad = 0
foreach ($how in '--no_compress', '--compress') {
    $obj = Join-Path $w "one$how.obj"
    & (Join-Path $Bin 'asm6x.exe') $how $src -o $obj
    if ($LASTEXITCODE -ne 0) { "asm6x $how failed"; exit 1 }
    $got = @(& (Join-Path $Bin 'sim6747.exe') --dis $obj | Where-Object { $_ -match '^[0-9a-f]{8} +[0-9a-f]{4,8} ' -and $_ -notmatch 'NOP|\.fphead' } | ForEach-Object { ($_ -replace '^[0-9a-f]+ +[0-9a-f]+ +', '').Trim() })
    $short = @(& (Join-Path $Bin 'sim6747.exe') --dis $obj | Where-Object { $_ -match '^[0-9a-f]{8} +[0-9a-f]{4} ' }).Count
    for ($i = 0; $i -lt $want.Count; $i++) {
        # a copy has several spellings, and .D or .L may take it: only its registers are compared
        $a = $want[$i] -replace '^MV\.\w+', 'MV'; $b = "$($got[$i])" -replace '^MV\.\w+', 'MV' -replace '^OR\.\w+ 0,', 'MV '
        if ($a -cne $b) { $bad++; "$how instruction $($i + 1): $($got[$i]), written $($want[$i])" }
    }
    if ($how -eq '--compress' -and $short -eq 0) { $bad++; 'nothing was written in 16 bits: the test proves nothing' }
    if ($Ti -and $how -eq '--no_compress') {
        $bytes = { param($o) @(& (Join-Path $Bin 'sim6747.exe') --dis $o | Where-Object { $_ -match '^[0-9a-f]{8} +[0-9a-f]{8} ' } | ForEach-Object { ($_ -split ' +')[1] }) -join ' ' }
        & 'C:\ti\ccsv7\tools\compiler\ti-cgt-c6000_8.2.2\bin\cl6x.exe' -mv6740 --abi=eabi -q --no_compress -c $src "--output_file=$w\ti.obj"
        if ((& $bytes $obj) -cne (& $bytes "$w\ti.obj")) { $bad++; 'the words differ from cl6x 8.2.2''s' } else { 'the words are cl6x 8.2.2''s' }
    }
}
"asm6x one-operand: $($want.Count) instructions twice, $bad wrong"
exit $(if ($bad) { 1 } else { 0 })
