<#
  programs.ps1 - programs run on sim6747 (`sim6747 --run`) whose output is known, for the simulator itself: code
  TI's cl6x built, which neither of GRIDE's compilers writes, so neither compiler's suite would notice a fault in
  the instructions it uses (the full-scale audit of 2026-12-16).

  programs\programs.tsv lists them: a name; its inputs - a .c is compiled by c90 for the C6747, a .s (a cl6x -k listing,
  kept in the tree) is assembled by GRIDE's asm6x, a .obj (TI's, kept in the tree) is linked as it is, a .out is run as
  it is; the file holding the output it must print, with a last line
  "exit N" when the program is to end with a code other than 0; its state, "pass"
  or "known <WP>" for a fault not yet mended - reported as "known" and not counted while it differs, counted as a
  failure once it no longer does, so the package that mends it sets the state to pass.

    d16n-audit   C5: the audit's own reproducer, kept as it was - d16n.out, linked by the audit from its caller
            d16n.c (kept beside it, to read) and cl6x 8.2.2 -O2's dot16. It prints nothing and returns the sum: 136.
    d16-*   C5 (known failing until WP1.2, sim6747 1.12): dot16 built by cl6x 8.2.2, 8.3.13 and 8.5.0 LTS at -O2
            (`-mv6740 --abi=eabi -O2`), called on shorts at an address 2 mod 4. Each version writes the compact
            LDNW in its pipelined loop, and sim6747 1.11 aligned that load down to a word: 120 for 136. d16-c90 is
            the same pair of files built by c90 - the sums the TI objects must give.
    spl-*   sim6747 1.19: the C674x's software pipelined loop buffer. spl-k.c - dot16, saxpy and absdiff of speed.ps1's
            kernels.c, and the same with the count a parameter - built by cl6x at -O2, which writes every loop as an
            SPLOOP or SPLOOPD with SPMASK and SPKERNEL (-O3 writes the same object), called by spl-main.c, built by
            cl6x 8.2.2 -O2 too. Each line: a checksum and the cycles of the call, by TSCL. The checksums are c90's for
            the same source; the counted loops' cycles at 1024, 512 and 256 are exactly ii times the iterations apart
            (dot16n ii 1, saxpyn and absdiffn ii 2), and the counts are the listing's own, packet by packet: an empty
            call is 18 or 22 (12 or 16 of it the caller's); from the SPLOOP(D) packet's end to the first packet after
            the loop is trips x ii + fstg x ii + fcyc (SPKERNEL fstg,fcyc's fetch delay), an SPLOOPD's trips ILC +
            ceil(4 / ii) - dot16n(256) 16 + 8 + (256 x 1 + 8 x 1) + 6, absdiffn(256) 16 + 8 + (256 x 2 + 3 x 2) + 6,
            dot16 12 + 5 + ((127 + 1) x 4 + 2 x 4) + 11, absdiff 12 + 5 + ((254 + 2) x 3 + 2 x 3) + 6.
            spl-8.2.2-asm6x is cl6x's -k listing assembled by GRIDE's asm6x.

    .\programs.ps1 [-Bin <toolchain folder>] [-Filter <regex>]
#>
param([string]$Bin = "", [string]$Filter = "")
$ErrorActionPreference = 'Stop'
$here = Join-Path $PSScriptRoot 'programs'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..\..')).Path
if (-not $Bin) { $Bin = (Resolve-Path (Join-Path $repo 'GRIDEd\x64\Release')).Path }
$work = Join-Path $env:TEMP 'sim6747-programs'
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
$cmd = Join-Path $work 'ti-link.cmd'
@('--rom_model', '--stack_size=0x100000', '--heap_size=0x1000000', '--args=0x1000', 'MEMORY', '{', '    STACK : origin = 0xC0000000, length = 0x01000000', '    RAM   : origin = 0xC1000000, length = 0x03000000', '}',
  'SECTIONS', '{', '    .stack       > STACK', '    .text        > RAM', '    .const       > RAM', '    .data        > RAM', '    .bss         > RAM',
  '    .far         > RAM', '    .fardata     > RAM', '    .neardata    > RAM', '    .rodata      > RAM', '    .cinit       > RAM',
  '    .init_array  > RAM', '    .switch      > RAM', '    .cio         > RAM', '    .sysmem      > RAM',
  '    .args        > RAM', '    .vm6747.eh   > RAM', '    .c6xabi.exidx > RAM', '    .c6xabi.extab > RAM', '    vectors      > RAM', '}') |
    Set-Content -Encoding ASCII $cmd

function Tool([string]$tool, [string[]]$a) {
    $o = & (Join-Path $Bin "$tool.exe") @a 2>&1
    if ($LASTEXITCODE -ne 0) { throw "$tool failed:`n$($o -join "`n")" }
}

$failed = 0; $known = 0; $ran = 0
foreach ($p in @(Import-Csv (Join-Path $here 'programs.tsv') -Delimiter "`t")) {
    if ($Filter -and $p.name -notmatch $Filter) { continue }
    $ran++
    try {
        $inputs = @($p.inputs -split ' ')
        if ($inputs.Count -eq 1 -and $inputs[0] -like '*.out') { $program = Join-Path $here $inputs[0] }
        else {
            $objs = @()
            foreach ($i in $inputs) {
                if ($i -like '*.c') {
                    $o = Join-Path $work "$($p.name)-$([IO.Path]::GetFileNameWithoutExtension($i)).obj"
                    Tool c90 @('-nologo', '-c', (Join-Path $here $i), '-arch', 'tms6747', '-o', $o)
                    $objs += $o
                } elseif ($i -like '*.s') {
                    $o = Join-Path $work "$($p.name)-$([IO.Path]::GetFileNameWithoutExtension($i)).obj"
                    Tool asm6x @((Join-Path $here $i), '-o', $o)
                    $objs += $o
                } else { $objs += (Join-Path $here $i) }
            }
            $program = Join-Path $work "$($p.name).out"
            Tool lnk6x (@('-mv6740', '--abi=eabi', '-i', (Join-Path $Bin 'lib\tms6747'), $cmd) + $objs + @('-l', 'rts6x.lib', '-o', $program))
        }
        $said = ((& (Join-Path $Bin 'sim6747.exe') --run $program 2>&1 | ForEach-Object { "$_" }) -join "`n").TrimEnd()
        if ($LASTEXITCODE -ne 0) { $said = ($said + "`nexit $LASTEXITCODE").TrimStart() }
        $want = ([IO.File]::ReadAllText((Join-Path $here $p.expected)).Replace("`r`n", "`n")).TrimEnd()
        $wrong = if ($said -ceq $want) { '' } else {
            $a = $said -split "`n"; $b = $want -split "`n"; $k = 0
            while ($k -lt $a.Count -and $k -lt $b.Count -and $a[$k] -ceq $b[$k]) { $k++ }
            "line $($k + 1): said '$(if ($k -lt $a.Count) { $a[$k] })', expected '$(if ($k -lt $b.Count) { $b[$k] })'"
        }
        if ($wrong -and $p.state -like 'known*') { $known++; "$($p.name): known failing (until $($p.state -replace '^known\s*', '')) - $wrong" }
        elseif ($wrong) { $failed++; "$($p.name): DIFFERS - $wrong" }
        elseif ($p.state -like 'known*') { $failed++; "$($p.name): NOW AS EXPECTED - set its state in programs.tsv to pass" }
        else { "$($p.name): as expected" }
    } catch {
        $failed++
        "$($p.name): $($_.Exception.Message.Split("`n")[0..3] -join ' | ')"
    }
}
"$($ran - $failed - $known) of $ran programs as expected$(if ($known) { ", $known known failing (faults not yet mended)" })"
exit $(if ($failed -gt 0) { 1 } else { 0 })
