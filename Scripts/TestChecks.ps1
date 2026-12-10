# Exercise the same runner used by editor and packaged suites without requiring Unreal.
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
$seen = [Collections.Generic.List[string]]::new()
foreach ($ci in $false, $true) {
    $seen.Clear()
    $failure = ''
    try {
        Invoke-ScenarioSuite -Names One, Two, Three -FailFast:$ci -Run {
            param($scenario)
            $seen.Add($scenario)
            if ($scenario -ne 'Two') { throw "failed $scenario" }
        }
    }
    catch { $failure = $_.Exception.Message }
    $expected = if ($ci) { 'One' } else { 'One,Two,Three' }
    if (($seen -join ',') -ne $expected -or $failure -notmatch 'failed One' -or
        (!$ci -and $failure -notmatch 'failed Three')) { throw "Incorrect scenario failures: $seen / $failure" }
}

$engine = 'D:/Epic/UE_5.8/Engine'
$known = "D:\Epic\UE_5.8\Engine\Source\Runtime\Engine\Classes\GameFramework\Character.h(798,31): warning C4996: 'APawn::GetMovementBase': deprecated"
if (!(Test-EngineOverride $known $engine)) { throw 'Expected known engine override' }
foreach ($other in $known.Replace('APawn', 'Other'), $known.Replace('Character.h', 'Other.h'), $known.Replace('Epic', 'Project')) {
    if (Test-EngineOverride $other $engine) { throw "Unexpected exception for $other" }
}

$root = Split-Path $PSScriptRoot
$logs = Join-Path $root 'Saved/Checks'
New-Item -ItemType Directory -Force $logs | Out-Null
$probe = '[Console]::WriteLine("before timeout"); $child = Start-Process pwsh -WindowStyle Hidden -ArgumentList "-NoProfile -Command Start-Sleep 120" -PassThru; [Console]::WriteLine("child=$($child.Id)"); [Console]::Error.WriteLine("stderr marker"); Start-Sleep 120'
$failure = ''
try {
    Invoke-Step -Name TimeoutProbe -Exe (Get-Command pwsh).Source -Arguments @('-NoProfile', '-Command', $probe) -Minutes 0.1
}
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'timed out') { throw "Expected timeout, got $failure" }
$trace = Get-Content "$logs/TimeoutProbe.txt" -Raw
if ($trace -notmatch 'before timeout' -or $trace -notmatch 'stderr marker') { throw 'Lost timeout output' }
if ($trace -notmatch 'child=(\d+)') { throw 'Timeout probe never launched its child' }
if (Get-Process -Id $Matches[1] -ErrorAction Ignore) { throw 'Timeout left a child running' }
