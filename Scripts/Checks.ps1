function Invoke-Scenarios([string[]]$Names, [scriptblock]$Run, [switch]$FailFast = [bool]$env:CI) {
    $failures = foreach ($scenarioName in $Names) {
        try { & $Run $scenarioName | Out-Host }
        catch {
            if ($FailFast) { throw }
            "$scenarioName failed. $($_.Exception.Message)"
        }
    }
    if ($failures) { throw ($failures -join [Environment]::NewLine) }
}
