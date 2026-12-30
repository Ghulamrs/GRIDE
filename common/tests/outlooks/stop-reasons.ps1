# The outlooks' stop reasons (the mending plan's WP1.6; the full-scale audit of 2026-12-16, debug findings 3 and 5):
# each outlook is started on four small projects and driven by its keys, and its own window is read by UI Automation
# for what the debugger's stop and end lines say - in the Debug pane, the Locals head or the status bar.
#
#   stop-reasons.ps1 [-Outlooks Black,Grey,White] [-Only win-null,c6x-throw] [-Seconds 60]
#
#   win-null    gride-dbg  a store through a null pointer: the access violation at main.c:17, then Continue ends
#                          the program with c0000005
#   win-throw   gride-dbg  a breakpoint at main.cpp:23, Step Over the call that throws and nothing catches: an
#                          unhandled C++ exception std::runtime_error at main.cpp:10 in risky, then e06d7363
#   c6x-null    sim6747    the same store on the C6747: SIGSEGV, a 4-byte store at 0x00000000 at main.c:8, then 70
#   c6x-throw   sim6747    a breakpoint at main.cpp:17, Step Over an uncaught throw: SIGABRT at main.cpp:9, then 134
#
# Each outlook runs from its own x64\Release, beside the tools ToolchainBeside stages there. Keys only - SendKeys to
# the outlook's own window, no mouse and nothing injected (the machine's antivirus removes such helpers); White has
# no key that starts a project's debugging, so Debug > Debug project is invoked by UI Automation. Only the outlook's
# own windows are searched: a search of the whole desktop can hang. %APPDATA%\GRIDE\settings.json and
# %USERPROFILE%\.gride\state.json are copied first and put back at the end; a GRIDE this script started is ended by
# its process id, none other. Run it in an interactive session with nothing typed meanwhile: the keys go to the
# window in front.
#
# Not yet run as a whole (2026-12-17). Its cases were checked by hand, by the same keys and UI Automation, only on
# Black (4 of 4) and on Grey's win-null, and that before the corrections of WP1.6's review; Grey's other three and
# White's four have never been seen. The machine's antivirus removed the outlooks' GRIDE.exe, gride-dbg.exe and
# link.exe while those checks ran, and the package was finished without the rest.
param(
    [string[]]$Outlooks = @("Black", "Grey", "White"),
    [string[]]$Only = @(),
    [int]$Seconds = 60
)
$ErrorActionPreference = "Stop"
$Outlooks = @($Outlooks | ForEach-Object { $_ -split "," } | Where-Object { $_ })
$Only = @($Only | ForEach-Object { $_ -split "," } | Where-Object { $_ })
# Add-Type is this module's: loaded first, so no file of that name on the PATH runs in its place
Import-Module Microsoft.PowerShell.Utility
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes, System.Windows.Forms
$shell = New-Object -ComObject WScript.Shell
$root = Resolve-Path (Join-Path $PSScriptRoot "..\..\..")
$work = Join-Path $env:TEMP "gride-stop-reasons"
$A = [System.Windows.Automation.AutomationElement]

# Start the debugging, continue, step over, toggle a breakpoint; White starts a project's debugging by its menu.
$keys = @{
    Black = @{ Folder = "GRIDEd";    Start = "{F5}"; Continue = "{F5}"; Step = "{F10}"; Open = "pro" }
    Grey  = @{ Folder = "GRIDE 2.0"; Start = "{F8}"; Continue = "{F8}"; Step = "{F7}";  Open = "pro" }
    White = @{ Folder = "GRIDE 1.0"; Start = $null;  Continue = "{F8}"; Step = "{F7}";  Open = "folder" }
}
# What each case shows: the stop (after the step where there is a breakpoint first) and the end after Continue.
$cases = @(
    @{ Name = "win-null"; Break = 0; Stop = 'Access violation \(code c0000005\) - main\.c:17 in main'
       End = 'ended by its Access violation \(code c0000005\) - exit code -1073741819 \(0xC0000005\)' }
    @{ Name = "win-throw"; Break = 23; First = 'main\.cpp:23'
       Stop = 'unhandled C\+\+ exception std::runtime_error, what\(\): "too big" - main\.cpp:10 in risky'
       End = 'ended by its unhandled C\+\+ exception std::runtime_error.* - exit code -529697949 \(0xE06D7363\)' }
    @{ Name = "c6x-null"; Break = 0
       Stop = 'SIGSEGV, Segmentation fault: a 4-byte store at 0x00000000, where the C6747 has no memory - main\.c:8 in put'
       End = 'ended by its signal SIGSEGV, Segmentation fault - exit code 70' }
    @{ Name = "c6x-throw"; Break = 17; First = 'main\.cpp:17'
       Stop = 'SIGABRT, Aborted: std::terminate was called - main\.cpp:9'
       End = 'ended by its signal SIGABRT, Aborted - exit code 134' }
)
if ($Only.Count) { $cases = @($cases | Where-Object { $Only -contains $_.Name }) }

function Get-Window([int]$procId) {
    $c = New-Object System.Windows.Automation.PropertyCondition($A::ProcessIdProperty, $procId)
    $deadline = (Get-Date).AddSeconds(30)
    while ((Get-Date) -lt $deadline) {
        $w = $A::RootElement.FindFirst([System.Windows.Automation.TreeScope]::Children, $c)
        if ($w) { return $w }
        Start-Sleep -Milliseconds 300
    }
    throw "no window for process $procId"
}
function Send-Keys([int]$procId, [string]$text) {
    [void]$shell.AppActivate($procId)
    Start-Sleep -Milliseconds 300
    [System.Windows.Forms.SendKeys]::SendWait($text)
}
# every text of the outlook's own top windows: names, and the text of each TextPattern or ValuePattern
function Get-Texts([int]$procId) {
    $c = New-Object System.Windows.Automation.PropertyCondition($A::ProcessIdProperty, $procId)
    $out = New-Object System.Collections.Generic.List[string]
    foreach ($w in $A::RootElement.FindAll([System.Windows.Automation.TreeScope]::Children, $c)) {
        foreach ($e in $w.FindAll([System.Windows.Automation.TreeScope]::Subtree, [System.Windows.Automation.Condition]::TrueCondition)) {
            try {
                $out.Add([string]$e.Current.Name)
                $p = $null
                if ($e.TryGetCurrentPattern([System.Windows.Automation.TextPattern]::Pattern, [ref]$p)) { $out.Add($p.DocumentRange.GetText(100000)) }
                elseif ($e.TryGetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern, [ref]$p)) { $out.Add([string]$p.Current.Value) }
            } catch { }    # an element gone meanwhile
        }
    }
    return ($out -join "`n")
}
function Wait-For([int]$procId, [string]$pattern) {
    $deadline = (Get-Date).AddSeconds($Seconds)
    do {
        $t = Get-Texts $procId
        if ($t -match $pattern) { return $true }
        Start-Sleep -Milliseconds 800
    } while ((Get-Date) -lt $deadline)
    return $false
}
function Invoke-Menu([int]$procId, [string]$top, [string]$item) {
    [void]$shell.AppActivate($procId)
    $w = Get-Window $procId
    $menu = New-Object System.Windows.Automation.AndCondition(
        (New-Object System.Windows.Automation.PropertyCondition($A::ControlTypeProperty, [System.Windows.Automation.ControlType]::MenuItem)),
        (New-Object System.Windows.Automation.PropertyCondition($A::NameProperty, $top)))
    $m = $w.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $menu)
    if (-not $m) { throw "no menu $top" }
    $m.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern).Expand()
    Start-Sleep -Milliseconds 600
    $c = New-Object System.Windows.Automation.PropertyCondition($A::ProcessIdProperty, $procId)
    $named = New-Object System.Windows.Automation.PropertyCondition($A::NameProperty, $item)
    foreach ($t in $A::RootElement.FindAll([System.Windows.Automation.TreeScope]::Children, $c)) {
        $hit = $t.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $named)
        if ($hit) { $hit.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern).Invoke(); return }
    }
    [System.Windows.Forms.SendKeys]::SendWait("{ESC}{ESC}")
    throw "no item $item under $top"
}

$saved = @(
    @{ Live = Join-Path $env:APPDATA "GRIDE\settings.json"; Copy = Join-Path $work "settings.json" }
    @{ Live = Join-Path $env:USERPROFILE ".gride\state.json"; Copy = Join-Path $work "state.json" }
)
if (Test-Path $work) { Remove-Item $work -Recurse -Force }
New-Item -ItemType Directory $work | Out-Null
foreach ($s in $saved) { if (Test-Path $s.Live) { Copy-Item $s.Live $s.Copy } }

$failed = 0; $ran = 0
try {
    foreach ($o in $Outlooks) {
        $k = $keys[$o]
        $exe = Join-Path $root "$($k.Folder)\x64\Release\GRIDE.exe"
        if (-not (Test-Path $exe)) { Write-Host "$o`: not built ($exe)"; $failed++; continue }
        foreach ($case in $cases) {
            $ran++
            $folder = Join-Path $work "$o\$($case.Name)"
            New-Item -ItemType Directory $folder -Force | Out-Null
            Copy-Item (Join-Path $PSScriptRoot "stop-reasons\$($case.Name)\*") $folder -Recurse
            $arg = if ($k.Open -eq "pro") { Join-Path $folder "$($case.Name).pro" } else { $folder }
            $p = Start-Process $exe -ArgumentList "`"$arg`"" -PassThru
            $why = $null
            try {
                $null = Get-Window $p.Id
                Start-Sleep 5
                if ($case.Break) { Send-Keys $p.Id "^g"; Start-Sleep 1; Send-Keys $p.Id "$($case.Break){ENTER}"; Start-Sleep 1; Send-Keys $p.Id "{F9}" }
                if ($k.Start) { Send-Keys $p.Id $k.Start } else { Invoke-Menu $p.Id "Debug" "Debug project" }
                if ($case.First) {
                    if (-not (Wait-For $p.Id $case.First)) { $why = "no stop at the breakpoint ($($case.First))" }
                    else { Start-Sleep 1; Send-Keys $p.Id $k.Step }
                }
                if (-not $why -and -not (Wait-For $p.Id $case.Stop)) { $why = "no stop reason /$($case.Stop)/" }
                if (-not $why) {
                    Send-Keys $p.Id $k.Continue
                    if (-not (Wait-For $p.Id $case.End)) { $why = "no end line /$($case.End)/" }
                }
            } catch { $why = $_.Exception.Message }
            finally { if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force } }
            if ($why) { $failed++; Write-Host ("{0,-6} {1,-10} FAILED: {2}" -f $o, $case.Name, $why) }
            else { Write-Host ("{0,-6} {1,-10} as expected" -f $o, $case.Name) }
            Start-Sleep 1
        }
    }
}
finally {
    foreach ($s in $saved) { if (Test-Path $s.Copy) { Copy-Item $s.Copy $s.Live -Force } }
}
Write-Host "$($ran - $failed) of $ran as expected"
exit $(if ($failed) { 1 } else { 0 })
