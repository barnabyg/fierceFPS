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

function Invoke-Step($name, $exe, [string[]]$arguments, [double]$minutes = 90, [switch]$ArtImport, $LogDirectory = $logs) {
    $start = [Diagnostics.ProcessStartInfo]::new($exe)
    $start.WorkingDirectory = $root
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    foreach ($arg in $arguments) { $start.ArgumentList.Add($arg) }
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    Write-Information -InformationAction Continue -MessageData "Running $name"
    $log = "$LogDirectory/$name.txt"
    $errorLog = "$LogDirectory/$name.stderr.txt"
    $stdout = [IO.File]::Create($log)
    $stderr = $null
    $p = $null
    try {
        $stderr = [IO.File]::Create($errorLog)
        $p = [Diagnostics.Process]::Start($start)
        $outCopy = $p.StandardOutput.BaseStream.CopyToAsync($stdout)
        $errCopy = $p.StandardError.BaseStream.CopyToAsync($stderr)
        $timedOut = !$p.WaitForExit([int]($minutes * 60000))
        if ($timedOut) {
            $p.Kill($true)
            if (!$p.WaitForExit(30000)) { throw "Could not stop $name. See $log and $errorLog" }
        }
        if (![Threading.Tasks.Task]::WaitAll([Threading.Tasks.Task[]]@($outCopy, $errCopy), 30000)) {
            throw "Output pipes did not close. See $log and $errorLog"
        }
        $exitCode = $p.ExitCode
    }
    finally {
        $stdout.Dispose()
        if ($stderr) { $stderr.Dispose() }
        if ($p) { $p.Dispose() }
    }
    [IO.File]::AppendAllText($log, [Environment]::NewLine + [IO.File]::ReadAllText($errorLog))
    if ($timedOut) { throw "$name timed out after $minutes minutes. See $log" }
    if ($exitCode) { throw "$name failed ($exitCode). See $log" }
    # Optional Blender/FBX rebuilds use their native exit status and retain full diagnostics.
    if ($ArtImport) { return }
    $output = [IO.File]::ReadAllText($log)
    # Engine-only exceptions and their review conditions are documented in README.md.
    $warnings = $output -split '\r?\n' | Where-Object {
        $_ -match '\b(?:warning|error)(?:\s+[A-Z]+\d+)?:' -and
        $_ -notmatch '^\s*Warning: Visual Studio compiler 14\.51\.36260 is not a preferred version\s*$' -and
        !(Test-EngineOverride -Line $_ -EngineRoot $engine) -and
        $_ -notmatch "^\s*Warning: Another instance of UAT at '[^']+' is running, and the -WaitForUATMutex parameter has been used\. Waiting for other UAT to finish\.\.\.\s*$" -and
        $_ -notmatch "LogEditorDataStorageUI: Warning: Unable to register widget factory '\w+' as purpose '0' isn't registered\."
    }
    if ($warnings) { throw "Unexpected diagnostics in $log$([Environment]::NewLine)$(@($warnings)[0])" }
}
