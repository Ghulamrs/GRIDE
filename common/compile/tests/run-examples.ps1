# Builds the example projects from the block's plans - gride-plan.exe -build, which runs the steps as an outlook
# would - and runs what was built. Where Black's program of the same build is at hand (the census's working
# copies under %TEMP%\gcensus\w\Black), the two programs' output is compared.
#
#   run-examples.ps1 -Tools <folder with the tools and toolchain.json> [-Only c-bank,cpp-*] [-Configuration Debug|Release] [-Patterns]
#
# -Patterns rewrites each copy's .pro with its name lists as patterns first (compile-tests' rule), so the same
# builds are made from projects that list no file by name.
#
# A program that cannot be started ("Access is denied" - the machine's antivirus) or that has gone after its build is
# built and run once more; if that fails the same way its row says "blocked (antivirus?)", not a wrong output (the
# full-scale audit of 2026-12-16, C27). -SelfTest proves it on c-bank's Debug build for Windows, its program locked
# against execution.
#
# A folder with a workspace (.grws, compile 1.22) is one example: its projects are not built one by one, the copy of
# the whole folder is built by gride-plan <x.grws> -build, and the program it ends with is run; the line it prints is
# checked against the line in $expected.
param(
    [Parameter(Mandatory = $true)][string]$Tools,
    [string]$Examples = (Join-Path $env:TEMP "gcensus\examples\projects"),
    [string]$Black = (Join-Path $env:TEMP "gcensus\w\Black"),
    [string]$Work = (Join-Path $env:TEMP "gride-plan-examples"),
    [string[]]$Only = @(),
    [ValidateSet("Debug", "Release", "Both")][string]$Configuration = "Both",
    [switch]$Patterns,
    [switch]$SelfTest
)
Import-Module Microsoft.PowerShell.Utility
$ErrorActionPreference = "Stop"
$Only = @($Only | ForEach-Object { $_ -split "," } | Where-Object { $_ })      # -File hands a list over as one word
$plan = Join-Path $PSScriptRoot "..\x64\Release\gride-plan.exe"
$sim = Join-Path $Tools "sim6747.exe"
if (-not (Test-Path $plan)) { throw "gride-plan.exe is not built: $plan" }
# what a workspace's program prints, the same on both targets and in both configurations
$expected = @{ "ws-signal" = "ws-signal: 5 libraries and 1 prebuilt, checksum 16331" }
if (Test-Path $Work) { Remove-Item $Work -Recurse -Force }
New-Item -ItemType Directory $Work | Out-Null

function Run-Program([string]$program, [string]$folder, [string[]]$arguments) {
    $psi = New-Object Diagnostics.ProcessStartInfo
    if ($program -like "*.out") { $psi.FileName = $sim; $psi.Arguments = "--run -c `"$program`"" }
    else { $psi.FileName = $program; $psi.Arguments = ($arguments | ForEach-Object { if ($_ -match '\s') { "`"$_`"" } else { $_ } }) -join " " }
    $psi.WorkingDirectory = $folder
    $psi.UseShellExecute = $false
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
    $psi.RedirectStandardInput = $true
    try { $p = [Diagnostics.Process]::Start($psi) }
    catch { return @{ Code = -998; Text = "could not start: $(if ($_.Exception.InnerException) { $_.Exception.InnerException.Message } else { $_.Exception.Message })" } }
    $p.StandardInput.Close()
    $out = $p.StandardOutput.ReadToEndAsync()
    $err = $p.StandardError.ReadToEndAsync()
    if (-not $p.WaitForExit(60000)) { try { $p.Kill() } catch { }; return @{ Code = -999; Text = "(did not end in 60 s)" } }
    # the simulator's own count of cycles and packets is not the program's output: it moves with the order of the
    # objects in the link and with the length of a path the program holds (__FILE__)
    $text = (($out.Result + $err.Result) -split "`r?`n" | Where-Object { $_ -notmatch '^CYCLES count=' }) -join "`n"
    # nor is the folder the program was run in, which one of the examples prints
    $text = $text.Replace($folder, "<folder>").Replace($folder.Replace('\', '/'), "<folder>")
    return @{ Code = $p.ExitCode; Text = $text }
}

# The program, built again when it has gone and started once more when it could not be; "blocked" after the second try.
function Run-Guarded([string]$program, [string]$folder, [string[]]$arguments, [scriptblock]$rebuild) {
    for ($try = 1; ; $try++) {
        if (-not (Test-Path $program)) { & $rebuild | Out-Null }
        if (-not (Test-Path $program)) { $r = @{ Code = -997; Text = "the program has gone" } }
        else {
            if ($SelfTest) { & icacls $program /deny "$($env:USERNAME):(RX)" | Out-Null }
            $r = Run-Program $program $folder $arguments
            if ($SelfTest) { & icacls $program /remove:d "$($env:USERNAME)" | Out-Null }
        }
        if (-not ($r.Code -eq -997 -or $r.Code -eq -998 -or ($r.Code -ne 0 -and $r.Text -match 'Access is denied'))) { return $r }
        if ($try -ge 2) { return @{ Code = -997; Text = "blocked (antivirus?): $($r.Text)" } }
        Start-Sleep -Seconds 2
    }
}
if ($SelfTest) { $Only = @("c-bank") }

$rows = @()
$pros = Get-ChildItem $Examples -Recurse -Filter *.pro | Where-Object { $_.FullName -notmatch '\\(obj|out|build)\\' } | Sort-Object FullName
# a workspace stands for the projects in and under its folder
$grws = @(Get-ChildItem $Examples -Recurse -Filter *.grws | Where-Object { $_.FullName -notmatch '\\(obj|out|build)\\' })
$pros = @($pros | Where-Object { $p = $_.FullName; -not ($grws | Where-Object { $p.StartsWith($_.DirectoryName + "\") }) }) + $grws | Sort-Object FullName
foreach ($pro in $pros) {
    $json = Get-Content $pro.FullName -Raw | ConvertFrom-Json
    $rel = $pro.DirectoryName.Substring($Examples.Length).TrimStart('\')
    $id = ($rel -replace '\\', '_')
    if ($pros | Where-Object { $_.DirectoryName -eq $pro.DirectoryName -and $_.Name -ne $pro.Name }) { $id = $id + "_" + $pro.BaseName }
    if ($Only.Count -gt 0 -and -not ($Only | Where-Object { $id -like $_ })) { continue }
    $targets = @("x86_64-windows", "tms6747")
    if ($json.arch) { $targets = @($json.arch) | Where-Object { $_ -in "x86_64-windows", "tms6747" } }
    $arguments = @()
    if ($json.build -and $json.build.args) { $arguments = @($json.build.args) }
    if ($SelfTest) { $targets = @("x86_64-windows") }
    foreach ($target in $targets) {
        foreach ($config in $(if ($SelfTest) { @("Debug") } elseif ($Configuration -ne "Both") { @($Configuration) } else { @("Debug", "Release") })) {
            $case = "$id.$config.$target"
            # in a folder of the project's own name, as the census has it: a program may print its folder's name
            New-Item -ItemType Directory (Join-Path $Work $case) | Out-Null
            $copy = Join-Path (Join-Path $Work $case) $pro.Directory.Name
            Copy-Item $pro.DirectoryName $copy -Recurse
            foreach ($d in "obj", "out", "build") { $x = Join-Path $copy $d; if (Test-Path $x) { Remove-Item $x -Recurse -Force } }
            $file = Join-Path $copy $pro.Name
            if ($Patterns) {
                $tests = Join-Path $PSScriptRoot "..\x64\Release\compile-tests.exe"
                $rewrite = if ($pro.Extension -eq ".grws") { Get-ChildItem $copy -Recurse -Filter *.pro | ForEach-Object FullName } else { @($file) }
                foreach ($r in $rewrite) { & $tests rewrite $r (Join-Path $Tools "toolchain.json") | Out-Null }
            }
            $log = & $plan $file -config $config -target $target -tools $Tools -no-settings -rebuild -build 2>&1
            $built = $LASTEXITCODE
            # a workspace names each project's file; the program is the last that is no library
            $programLine = & $plan $file -config $config -target $target -tools $Tools -no-settings -steps | Where-Object { $_ -like "program`t*" -and $_ -notlike "*.lib" } | Select-Object -Last 1
            $program = if ($programLine) { ($programLine -split "`t")[1] } else { "" }
            $row = [ordered]@{ Case = $case; Build = $(if ($built -eq 0) { "built" } else { "FAILED" }); Run = ""; Black = "" }
            if ($built -eq 0 -and $program -and -not (Test-Path $program)) {
                # built, and the program has gone already: built once more before it counts
                Start-Sleep -Seconds 2
                $log = & $plan $file -config $config -target $target -tools $Tools -no-settings -build 2>&1
                if (-not (Test-Path $program)) { $row.Run = "blocked (antivirus?): built, and the program had gone" }
            }
            if ($built -eq 0 -and $program -and (Test-Path $program)) {
                $mine = Run-Guarded $program $copy $arguments { & $plan $file -config $config -target $target -tools $Tools -no-settings -build 2>&1 }
                $row.Run = $(if ($mine.Code -eq -997) { $mine.Text } else { "exit " + $mine.Code })
                if ($mine.Code -ne -997 -and $expected.ContainsKey($id)) {
                    $row.Run += $(if ($mine.Text.Trim() -eq $expected[$id]) { ", the line expected" } else { ", OUTPUT DIFFERS from the line expected: " + $mine.Text.Trim() })
                }
                $theirs = Join-Path (Join-Path $Black $case) ($pro.Directory.Name + $program.Substring($copy.Length))
                # a program that was blocked said nothing to compare: its row is "blocked", never "OUTPUT DIFFERS"
                if ($mine.Code -eq -997) { $row.Black = "(not compared: blocked)" }
                elseif (Test-Path $theirs) {
                    $their = Run-Program $theirs (Join-Path (Join-Path $Black $case) $pro.Directory.Name) $arguments
                    $row.Black = if ($their.Code -eq $mine.Code -and $their.Text -eq $mine.Text) { "same output" } else { "OUTPUT DIFFERS (Black exit " + $their.Code + ")" }
                } else { $row.Black = "(Black built none)" }
            } elseif ($built -ne 0) {
                $row.Run = (($log | Select-Object -Last 4) -join " | ")
                if ($row.Run.Length -gt 150) { $row.Run = $row.Run.Substring(0, 150) }
            }
            $rows += New-Object psobject -Property $row
        }
    }
}
if ($SelfTest) {
    $r = @($rows)[0]
    "self-test: $($r.Case), its program locked against execution: $($r.Run)"
    "self-test: against Black's: $($r.Black)"
    if ($r.Run -like "blocked (antivirus?)*" -and $r.Black -notlike "OUTPUT*") { "self-test: as it should be"; exit 0 }
    else { "self-test: FAILED - a locked program must be blocked, and not a wrong output"; exit 1 }
}
$rows | Format-Table Case, Build, Run, Black -AutoSize | Out-String -Width 250
"{0} builds: {1} built, {2} failed; {3} programs with the same output as Black's, {4} that differ, {5} Black has no program for" -f `
    $rows.Count, @($rows | Where-Object Build -eq "built").Count, @($rows | Where-Object Build -eq "FAILED").Count,
    @($rows | Where-Object Black -eq "same output").Count, @($rows | Where-Object Black -like "OUTPUT*").Count, @($rows | Where-Object Black -like "(Black*").Count
$blocked = @($rows | Where-Object { $_.Run -like "blocked*" }).Count
if ($blocked) { "$blocked program(s) blocked (antivirus?) - not a wrong output; run them again" }
$lines = @($rows | Where-Object { $_.Run -like "*, the line expected" -or $_.Run -like "*, OUTPUT DIFFERS from the line expected*" })
if ($lines.Count) { "{0} printed line(s) checked: {1} as expected, {2} that differ" -f $lines.Count, @($lines | Where-Object Run -like "*, the line expected").Count, @($lines | Where-Object Run -like "*OUTPUT DIFFERS from the line*").Count }
