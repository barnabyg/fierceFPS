# Exercise the same runner used by editor and packaged suites without requiring Unreal.
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
$seen = [Collections.Generic.List[string]]::new()
foreach ($ci in $false, $true) {
    $seen.Clear()
    $failure = ''
    try {
        Invoke-ScenarioSuite -Names One,Two,Three -FailFast:$ci -Run {
            param($scenario)
            $seen.Add($scenario)
            if ($scenario -ne 'Two') { throw "failed $scenario" }
        }
    } catch { $failure = $_.Exception.Message }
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
