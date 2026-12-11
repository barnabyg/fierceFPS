#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks"
$exe = "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe"
if (!(Test-Path $exe)) { throw 'Package HollowVault with Scripts/Game.ps1 Package first' }
. "$PSScriptRoot/Checks.ps1"
$settings = [ordered]@{
    'r.DynamicRes.OperationMode'               = 0
    'r.ScreenPercentage'                       = 100
    'r.SecondaryScreenPercentage.GameViewport' = 100
    'r.AntiAliasingMethod'                     = 2
    'r.VSync'                                  = 0
    't.MaxFPS'                                 = 0
}
$set = foreach ($key in $settings.Keys) { "$key $($settings[$key])" }
$commands = @('Scalability 3') + @($set) + @($settings.Keys) + @('Automation RunTests HollowVault.Hound')
foreach ($run in 'Warmup', 'Pass1', 'Pass2') {
    $name = "Cistern$run"
    Invoke-Step $name $exe @('-game', '-HoundRoom', '-ProfileVault', '-unattended', '-nosplash', '-nosound',
        '-stdout', '-FullStdOutLogOutput', '-RenderOffscreen', '-d3d12', '-windowed', '-ForceRes',
        '-ResX=2560', '-ResY=1440', '-NoVSync', "-ExecCmds=$($commands -join ',')",
        '-TestExit=Automation Test Queue Empty') 30
    $log = Get-Content "$logs/$name.txt" -Raw
    if (!$log.Contains('Result={Success} Name={Hound}')) { throw "Missing hound encounter pass in $name" }
    foreach ($key in $settings.Keys) {
        $pattern = [regex]::Escape($key) + ' = "' + $settings[$key] + '(?:\.0+)?"\s+LastSetBy:'
        if ($log -notmatch $pattern) { throw "Unconfirmed $key in $name" }
    }
    [double[]]$frames = foreach ($sample in [regex]::Matches($log, 'VaultFrame \d+ ([0-9.]+)')) {
        [double]$sample.Groups[1].Value
    }
    if (!$frames.Count) { throw "Missing frame intervals in $name" }
    [array]::Sort($frames)
    [pscustomobject]@{
        Run    = $run
        Frames = $frames.Count
        MeanMs = ($frames | Measure-Object -Average).Average
        P95Ms  = $frames[[math]::Ceiling(.95 * $frames.Count) - 1]
        MaxMs  = $frames[-1]
    }
}
