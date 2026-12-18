# cpp11's assembler-word names over several files (2.6, Fable 5.2's review of the mending plan's WP2.4) - what the
# conformance suite, one file to a case, cannot ask:
#   threads  eight files in one run, each with C-linkage names the assembler reserves, thirty times: every .s has
#            its OPTION NOKEYWORD line and no run hangs (the first 2.6 filled its word list on two threads at once);
#   shared   `lock`, `frame` and `setp` defined in one file and called from another, neither with an atomic, in both
#            MASM spellings: built, and the program's output right (the first 2.6 refused the import of `lock`).
#   powershell -File run-files.ps1 -Cpp11 <cpp11.exe>      ends "masm-words: as expected", exit 0
param(
    [Parameter(Mandatory = $true)][string]$Cpp11,
    [string]$Out = (Join-Path $env:TEMP "cpp11-masm-words"),
    [int]$Runs = 30
)
$Cpp11 = (Resolve-Path $Cpp11).Path
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory -Force $Out | Out-Null
$failed = 0
function Say([bool]$ok, [string]$what, [string]$more = "") {
    if ($ok) { "ok    $what" } else { "FAIL  $what"; if ($more) { "      $more" }; $script:failed++ }
}
function Run([string[]]$list, [int]$secs) {
    $p = Start-Process -FilePath $Cpp11 -ArgumentList $list -WorkingDirectory $Out -NoNewWindow -PassThru `
        -RedirectStandardOutput (Join-Path $Out "out.txt") -RedirectStandardError (Join-Path $Out "err.txt")
    $null = $p.Handle       # kept, or ExitCode is empty once the process has gone
    if (-not $p.WaitForExit($secs * 1000)) { $p.Kill(); return -1 }
    return $p.ExitCode
}

# threads
$names = 1..8 | ForEach-Object { "r$_.cpp" }
foreach ($i in 1..8) {
    Set-Content (Join-Path $Out "r$i.cpp") "extern `"C`" { extern int wait, loop; int f$i(int x) { return x + wait + loop; } }"
}
$wrong = 0; $hung = 0
foreach ($run in 1..$Runs) {
    Remove-Item (Join-Path $Out "r*.s") -ErrorAction SilentlyContinue
    $code = Run ($names + @("-S")) 60
    if ($code -eq -1) { $hung++; continue }
    $good = @(Get-ChildItem (Join-Path $Out "r*.s") | Where-Object { (Get-Content $_.FullName -Raw) -match "NOKEYWORD:<[^>]*\bloop\b[^>]*\bwait\b" }).Count
    if ($code -ne 0 -or $good -ne 8) { $wrong++ }
}
Say ($wrong -eq 0 -and $hung -eq 0) "threads: 8 files in one run, $Runs runs, every file's words given up" "$wrong wrong, $hung hung"

# shared
Set-Content (Join-Path $Out "a.cpp") @'
extern "C" { int lock(int x) { return x * 2; } int frame(int x) { return x + 1; } int setp = 5; }
'@
Set-Content (Join-Path $Out "b.cpp") @'
#include <cstdio>
extern "C" { int lock(int x); int frame(int x); extern int setp; }
int main() { std::printf("%d %d %d\n", lock(21), frame(41), setp); return 0; }
'@
foreach ($spelling in "masm", "ml64") {
    $exe = Join-Path $Out "shared-$spelling.exe"
    $code = Run @("a.cpp", "b.cpp", "-masm=$spelling", "-o", "`"$exe`"") 120
    Say ($code -eq 0) "shared: lock, frame, setp across two files built (-masm=$spelling)" ((Get-Content (Join-Path $Out "err.txt") -Raw) + (Get-Content (Join-Path $Out "out.txt") -Raw))
    if ($code -eq 0) { $got = (& $exe | Out-String).Trim(); Say ($got -eq "42 42 5") "shared: (-masm=$spelling) prints 42 42 5" "got: $got" }
}

if ($failed -eq 0) { "masm-words: as expected"; exit 0 } else { "masm-words: $failed failed"; exit 1 }
