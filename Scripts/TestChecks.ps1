# Exercise the same runner used by editor and packaged suites without requiring Unreal.
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
$seen = [Collections.Generic.List[string]]::new()
foreach ($ci in $false, $true) {
    $seen.Clear()
    $failure = ''
    try {
        Invoke-Scenarios -Names One,Two,Three -FailFast:$ci -Run {
            param($scenario)
            $seen.Add($scenario)
            if ($scenario -ne 'Two') { throw "failed $scenario" }
        }
    } catch { $failure = $_.Exception.Message }
    $expected = if ($ci) { 'One' } else { 'One,Two,Three' }
    if (($seen -join ',') -ne $expected -or $failure -notmatch 'failed One' -or
        (!$ci -and $failure -notmatch 'failed Three')) { throw "Incorrect scenario failures: $seen / $failure" }
}
