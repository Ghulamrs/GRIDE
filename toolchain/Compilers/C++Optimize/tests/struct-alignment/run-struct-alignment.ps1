# cpp11 2.18, Struct Member Alignment: -Zp<n> (/Zp<n>) and #pragma pack - what the conformance suite, one command line
# for every case, cannot ask. Built on Windows with -masm=masm (GRIDE's masm and GRIDE's link beside cpp11, Microsoft's
# CRT on LIB, as the conformance suite links) and run; the C6747 compiled to assembly.
#   layout   layout.cpp: sizes, alignments and offsets under pack(1) to pack(16) and pack(), push and pop by name, a
#            struct in a packed one, bit-fields, a derived class, alignas(8) in a packed struct, a union, an array -
#            the layout cl gives (struct { char c; double d; short s; int i; }: 15, 16, 20, 24, 24 bytes)
#   bytes    bytes.cpp: a packed struct filled, its bytes printed, its members read back through every kind of access,
#            at -O0 and -O2, and with -Zp1
#   zp       zp.cpp with -Zp1, -Zp, -Zp2, /Zp2, -Zp4, -Zp8, -Zp16 and none: the packing a file starts with, and what
#            pack() and a pop return to (a line of zp.expected for each); c6x.cpp with -Zp1, -Zp2, -Zp4
#   refused  -Zp3, -Zp32, /Zp0, -Zpx; pack(push, 3); -Zp in --help
#   c6747    -Zp1, -Zp2, -Zp4 (and /Zp1, -Zp) refused, #pragma pack refused as before; -Zp8 and -Zp16 taken, the
#            assembly the same as with no -Zp
# cpp11 2.19, the struct-alignment study (docs\reviews\struct-alignment-study-2026-12-31.md):
#   abi      abi.cpp, the study's probe set (its C part is c90's cases\abi41.h): 862 sizes, alignments, offsets and bit
#            positions, Microsoft cl's with the same /Zp - none, 1, 2, 4, 8, 16 (abi.expected, abi.zp<n>.expected)
#   static   abi-static.cpp: the probe set, nothing packed, as static_asserts written from TI's cl6x (tms6747) and
#            from clang (x86_64-linux, arm64-darwin), compiled to assembly
#   headers  headers.cpp: the headers shared with the run-time library fix their own packing - the same sizes with
#            no -Zp and with -Zp1, -Zp2, -Zp4, and included under #pragma pack(1)
#   library  library.cpp: the C++ library's headers fix their packing too - std::string, the containers, the streams
#            the same size with no -Zp and with -Zp1, -Zp2, -Zp4, and included under #pragma pack(1)
#   c6747    c6x-pack8.cpp: #pragma pack(8), (16), () and push and pop of them taken; below 8 refused as before
#   powershell -File run-struct-alignment.ps1 -Cpp11 <cpp11.exe>      ends "struct-alignment: as expected", exit 0
param(
    [Parameter(Mandatory = $true)][string]$Cpp11,
    [string]$Out = (Join-Path $env:TEMP "cpp11-struct-alignment")
)
$Cpp11 = (Resolve-Path $Cpp11).Path
$here = $PSScriptRoot
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory -Force $Out | Out-Null
$failed = 0
$built = 0
function Say([bool]$ok, [string]$what, [string]$more = "") {
    if ($ok) { "ok    $what" } else { "FAIL  $what"; if ($more) { "      $more" }; $script:failed++ }
}
function Run([string]$exe, [string[]]$arguments) {
    try { $o = & $exe @arguments 2>&1 | ForEach-Object { "$_" }; $code = $LASTEXITCODE }
    catch { $o = @("$_"); $code = -998 }
    return @{ Code = $code; Text = ($o -join "`n") }
}
function Expected([string]$name) { ((Get-Content (Join-Path $here "$name.expected")) -join "`n").TrimEnd() }
function Keyed([string]$name) { $t = @{}; foreach ($l in (Get-Content (Join-Path $here "$name.expected"))) { $k, $v = $l -split ' ', 2; $t[$k] = $v }; return $t }
# a program built and run; a second build and run where it could not be started or has gone (the antivirus)
function Program([string]$exe, [string[]]$build) {
    for ($try = 1; ; $try++) {
        if (-not (Test-Path $exe)) { Run $Cpp11 $build | Out-Null }
        $r = if (Test-Path $exe) { Run $exe @() } else { @{ Code = -997; Text = "the program has gone" } }
        if (-not ($r.Code -eq -997 -or $r.Code -eq -998 -or ($r.Code -ne 0 -and $r.Text -match 'Access is denied'))) { return $r.Text.TrimEnd() }
        if ($try -ge 2) { return "blocked (antivirus?): $($r.Text)" }
        Start-Sleep -Seconds 2
    }
}
function Built([string]$what, [string]$src, [string[]]$opts, [string]$want) {
    $script:built++     # every program a name of its own: -Zp2 and /Zp2 are two
    $exe = Join-Path $Out ("$([IO.Path]::GetFileNameWithoutExtension($src))-$($script:built)$(($opts -join '') -replace '[-/=]', '_').exe")
    $build = @("-nologo", "-masm=masm") + $opts + @((Join-Path $here $src), "-o", $exe)
    $b = Run $Cpp11 $build
    Say ($b.Code -eq 0) "$($what): built" $b.Text
    if ($b.Code -eq 0) { $got = Program $exe $build; Say ($got -eq $want) "$($what): as expected" "got: $got" }
}

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = (& $vswhere -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
$msvc = Get-ChildItem (Join-Path $vs 'VC\Tools\MSVC') -Directory | Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1
$kitLib = Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10\Lib'
$sdk = (Get-ChildItem $kitLib -Directory | Where-Object { Test-Path (Join-Path $_.FullName 'um\x64') } | Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1).Name
$env:LIB = (Join-Path $msvc.FullName 'lib\x64') + ";$kitLib\$sdk\ucrt\x64;$kitLib\$sdk\um\x64"
Push-Location $Out
try {
    # layout and bytes
    foreach ($lv in "-O0", "-O2") {
        Built "layout $lv" "layout.cpp" @($lv) (Expected "layout")
        Built "bytes $lv" "bytes.cpp" @($lv) (Expected "bytes")
    }
    Built "bytes -Zp1" "bytes.cpp" @("-O2", "-Zp1") (Expected "bytes")

    # zp
    $zp = Keyed "zp"
    foreach ($sw in "-Zp1", "-Zp", "-Zp2", "/Zp2", "-Zp4", "-Zp8", "-Zp16", "none") {
        Built "zp $sw" "zp.cpp" @(if ($sw -ne "none") { $sw }) $zp[$sw]
    }
    $c6x = Keyed "c6x"
    foreach ($sw in "-Zp1", "-Zp2", "-Zp4") { Built "c6x $sw (Windows)" "c6x.cpp" @("-O2", $sw) $c6x[$sw] }

    # refused
    foreach ($sw in "-Zp3", "-Zp32", "/Zp0", "-Zpx") {
        $b = Run $Cpp11 @("-nologo", "-S", $sw, (Join-Path $here "zp.cpp"), "-o", (Join-Path $Out "bad.s"))
        Say ($b.Code -ne 0 -and $b.Text -match ([regex]::Escape($sw) + ": the packing is 1, 2, 4, 8 or 16")) "refused: $sw" $b.Text
    }
    $b = Run $Cpp11 @("-nologo", "-S", (Join-Path $here "bad-push.cpp"), "-o", (Join-Path $Out "bad.s"))
    Say ($b.Code -ne 0 -and $b.Text -match "'#pragma pack\(push, 3\)' - the packing is 1, 2, 4, 8 or 16") "refused: #pragma pack(push, 3)" $b.Text
    $b = Run $Cpp11 @("--help")
    Say ($b.Code -eq 0 -and $b.Text -match "-Zp<n> \(or /Zp<n>\) aligns no member of a struct, union or") "--help: -Zp said" $b.Text

    # c6747
    foreach ($sw in "-Zp1", "-Zp2", "-Zp4", "/Zp1", "-Zp") {
        $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", $sw, (Join-Path $here "c6x.cpp"), "-o", (Join-Path $Out "c6x-bad.s"))
        Say ($b.Code -ne 0 -and $b.Text -match ([regex]::Escape($sw) + " is not supported for the C6747: its loads are aligned only")) "c6747: $sw refused" $b.Text
    }
    $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", (Join-Path $here "c6x-pragma.cpp"), "-o", (Join-Path $Out "c6x-pragma.s"))
    Say ($b.Code -ne 0 -and $b.Text -match "is under '#pragma pack\(1\)', and the C6000 backend loads words aligned only") "c6747: #pragma pack refused" $b.Text
    foreach ($lv in "-O0", "-O2") {
        $plain = Join-Path $Out "c6x$lv.s"
        $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", $lv, (Join-Path $here "c6x.cpp"), "-o", $plain)
        Say ($b.Code -eq 0) "c6747 $($lv): built with no -Zp" $b.Text
        foreach ($sw in "-Zp8", "-Zp16") {
            $s = Join-Path $Out "c6x$lv$sw.s"
            $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", $lv, $sw, (Join-Path $here "c6x.cpp"), "-o", $s)
            $same = $b.Code -eq 0 -and (Test-Path $plain) -and ((Get-Content $s -Raw) -eq (Get-Content $plain -Raw))
            Say $same "c6747 $lv $($sw): taken, the assembly as with no -Zp" $b.Text
        }
    }

    # abi (2.19): the probe set against cl, with each /Zp
    foreach ($sw in "none", "-Zp1", "-Zp2", "-Zp4", "-Zp8", "-Zp16") {
        $want = if ($sw -eq "none") { "abi" } else { "abi.zp$($sw.Substring(3))" }
        Built "abi $sw" "abi.cpp" @(if ($sw -ne "none") { $sw }) (Expected $want)
    }
    # static (2.19): the probe set against cl6x and clang
    foreach ($t in @(@("tms6747", "-DABI_C6X"), @("x86_64-linux", "-DABI_LINUX"), @("arm64-darwin", "-DABI_DARWIN"))) {
        $b = Run $Cpp11 @("-nologo", "-arch", $t[0], "-S", $t[1], (Join-Path $here "abi-static.cpp"), "-o", (Join-Path $Out "abi-static-$($t[0]).s"))
        Say ($b.Code -eq 0) "static $($t[0]): the layout its oracle gives" $b.Text
    }
    # headers (2.19): the library's types whatever the program's packing
    foreach ($sw in "none", "-Zp1", "-Zp2", "-Zp4") {
        Built "headers $sw" "headers.cpp" @(if ($sw -ne "none") { $sw }) (Expected "headers")
    }
    # library (2.19): the C++ library's containers, strings and streams whatever the program's packing
    foreach ($sw in "none", "-Zp1", "-Zp2", "-Zp4") {
        Built "library $sw" "library.cpp" @(if ($sw -ne "none") { $sw }) (Expected "library")
    }
    # c6747 (2.19): a packing of 8 or 16 by pragma taken, as -Zp8 and -Zp16 are
    $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", (Join-Path $here "c6x-pack8.cpp"), "-o", (Join-Path $Out "c6x-pack8.s"))
    Say ($b.Code -eq 0) "c6747: #pragma pack(8), (16), () and their push and pop taken" $b.Text
    $b = Run $Cpp11 @("-nologo", "-arch", "tms6747", "-S", "-DBELOW", (Join-Path $here "c6x-pack8.cpp"), "-o", (Join-Path $Out "c6x-pack8-bad.s"))
    Say ($b.Code -ne 0 -and $b.Text -match "is under '#pragma pack\(2\)', and the C6000 backend loads words aligned only") "c6747: #pragma pack(push, 2) after them refused" $b.Text
} finally { Pop-Location }

if ($failed -eq 0) { "struct-alignment: as expected"; exit 0 } else { "struct-alignment: $failed failed"; exit 1 }
