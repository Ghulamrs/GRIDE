<#
  comments.ps1 - a comment written against a word of the command file is a comment (lnk6x 1.12).

    .\comments.ps1 [-Bin <toolchain folder>] [-Lnk <lnk6x.exe>]

  The command file GRIDE writes for the C6747 (toolchain.json's ti-link) is linked as it is, and then
  again with a comment written against every line of it - `//c` and `/*c*/`, with no blank before
  them: `MEMORY//c`, `{//c`, `length = 0x04000000//c`, `.text > RAM//c`, `}//c`,
  `--heap_size=0x1000000//c` - and with the same comments after a blank. Each link must succeed
  without a word on stderr and give the same program, byte for byte, as the file without comments.
  lnk6x 1.11 read `.text > RAM//c` as a range "RAM//c", and passed over a `SECTIONS//c` block with
  a warning a line and linked all the same. TI's cl6x 8.2.2, 8.3.13 and 8.5.0 take every one.
  -Bin (c90, asm6x, lib\tms6747) defaults to GRIDEd\x64\Release, -Lnk to the lnk6x.exe in -Bin.
  Exit code 0 when every variant passes. The work folder is the run's own
  (%TEMP%\lnk6x-comments-<pid>), removed when every variant passes.
#>
param([string]$Bin = "", [string]$Lnk = "")
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$repo = (Resolve-Path (Join-Path $here '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
if (-not $Lnk) { $Lnk = Join-Path $Bin 'lnk6x.exe' }
$lib = Join-Path $Bin 'lib\tms6747'
$work = Join-Path $env:TEMP "lnk6x-comments-$PID"
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null

$tc = Get-Content (Join-Path $repo 'common\toolchain.json') -Raw
if ($tc -notmatch '(?s)"ti-link"\s*:\s*\{.*?"lines"\s*:\s*(\[.*?\])') { throw 'toolchain.json has no ti-link command file' }
# (Windows PowerShell's ConvertFrom-Json hands an array on as one object: unrolled, one line each)
$lines = @(($Matches[1] | ConvertFrom-Json) | ForEach-Object { [string]$_ })
if ($lines.Count -lt 10) { throw "toolchain.json's ti-link command file read as $($lines.Count) lines" }

function Invoke-Exe($exe, [string[]]$a) {
    $ErrorActionPreference = 'Continue'
    $o = & $exe @a 2>&1 | ForEach-Object { "$_" } | Out-String
    return @{ code = $LASTEXITCODE; text = $o.Trim() }
}

$failed = 0; $count = 0
Push-Location $work
try {
    [IO.File]::WriteAllText((Join-Path $work 'main.c'), "int x = 3;`nint main(void) { return x; }`n")
    $r = Invoke-Exe (Join-Path $Bin 'c90.exe') @('-arch', 'tms6747', '-S', 'main.c', '-o', 'main.s', '-nologo')
    if ($r.code -ne 0) { throw "c90: $($r.text)" }
    $r = Invoke-Exe (Join-Path $Bin 'asm6x.exe') @('main.s', '-o', 'main.obj')
    if ($r.code -ne 0) { throw "asm6x: $($r.text)" }

    function Link($name, [string[]]$text) {
        [IO.File]::WriteAllText((Join-Path $work "$name.cmd"), ($text -join "`r`n") + "`r`n")
        return Invoke-Exe $Lnk @('-mv6740', '--abi=eabi', '-i', $lib, "$name.cmd", 'main.obj', '-l', 'rts6x.lib', '-o', "$name.out")
    }
    $r = Link 'plain' $lines
    if ($r.code -ne 0 -or $r.text) { throw "the command file without comments: $($r.code) $($r.text)" }
    $want = [IO.File]::ReadAllBytes((Join-Path $work 'plain.out'))

    $forms = [ordered]@{ 'glued-line' = '//c'; 'glued-block' = '/*c*/'; 'spaced-line' = ' //c'; 'spaced-block' = ' /*c*/' }
    foreach ($f in $forms.Keys) {
        $c = $forms[$f]
        $text = @($lines | ForEach-Object { if ($_.Trim() -and -not $_.TrimStart().StartsWith('/*')) { $_ + $c } else { $_ } })
        $count++
        $r = Link $f $text
        $why = @()
        if ($r.code -ne 0) { $why += "exit $($r.code)" }
        if ($r.text) { $why += $r.text }
        if ($r.code -eq 0) {
            $got = [IO.File]::ReadAllBytes((Join-Path $work "$f.out"))
            if ($got.Length -ne $want.Length -or [Linq.Enumerable]::SequenceEqual([byte[]]$got, [byte[]]$want) -eq $false) { $why += 'a program different from the one without comments' }
        }
        if ($why.Count) { $failed++; Write-Host "FAIL $f`n  $($why -join "`n  ")" } else { Write-Host "ok   $f" }
    }
}
finally { Pop-Location }
if ($failed) { Write-Host "comments: $failed of $count failed (work folder $work)"; exit 1 }
Remove-Item $work -Recurse -Force
Write-Host "comments: all $count as expected"
exit 0
