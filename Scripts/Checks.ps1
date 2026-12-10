function Invoke-ScenarioSuite([string[]]$Names, [scriptblock]$Run, [switch]$FailFast = [bool]$env:CI) {
    $failures = foreach ($scenarioName in $Names) {
        try { & $Run $scenarioName | Out-Host }
        catch {
            if ($FailFast) { throw }
            "$scenarioName failed. $($_.Exception.Message)"
        }
    }
    if ($failures) { throw ($failures -join [Environment]::NewLine) }
}

# UE 5.8.3 binary headers under MSVC 14.51. Recheck on either upgrade.
$engineOverrides = Get-Content "$PSScriptRoot/EngineOverrides.txt"
function Test-EngineOverride([string]$Line, [string]$EngineRoot) {
    $prefix = $EngineRoot.Replace('\', '/').TrimEnd('/') + '/Source/'
    $normalized = $Line.TrimStart().Replace('\', '/')
    if (!$normalized.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) { return $false }
    $relative = $normalized.Substring($prefix.Length)
    return $relative -match "^(.+\.h\(\d+,\d+\): warning C4996: '[^']+':)" -and $engineOverrides -contains $Matches[1]
}
