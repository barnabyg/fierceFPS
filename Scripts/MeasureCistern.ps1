#requires -Version 7.2
param([switch]$ChapelRoute)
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
$scenario = if ($ChapelRoute) { 'RouteChapel' } else { 'Hound' }
$fixture = if (!$ChapelRoute) { '-HoundRoom' }
$commands = @('Scalability 3') + @($set) + @($settings.Keys) + @("Automation SetFilter Product;RunTests HollowVault.$scenario")
foreach ($run in 'Warmup', 'Pass1', 'Pass2') {
    $name = if ($ChapelRoute) { "RouteChapel$run" } else { "Cistern$run" }
    Invoke-Step $name $exe (@($fixture | Where-Object { $_ }) + @('-game', '-ProfileVault', '-unattended', '-nosplash', '-nosound',
            '-stdout', '-FullStdOutLogOutput', '-RenderOffscreen', '-d3d12', '-windowed', '-ForceRes',
            '-ResX=2560', '-ResY=1440', '-NoVSync', "-ExecCmds=$($commands -join ',')",
            '-TestExit=Automation Test Queue Empty')) 30
    $log = Get-Content "$logs/$name.txt" -Raw
    if (!$log.Contains("Result={Success} Name={$scenario} Path={HollowVault.$scenario}")) { throw "Missing $scenario pass in $name" }
    foreach ($key in $settings.Keys) {
        $pattern = [regex]::Escape($key) + ' = "' + $settings[$key] + '(?:\.0+)?"\s+LastSetBy:'
        if ($log -notmatch $pattern) { throw "Unconfirmed $key in $name" }
    }
    foreach ($group in 'ViewDistance', 'AntiAliasing', 'Shadow', 'GlobalIllumination', 'Reflection',
        'PostProcess', 'Texture', 'Effects', 'Foliage', 'Shading') {
        if (!$log.Contains("${group}Quality (0..3): 3")) { throw "Unconfirmed Epic $group quality in $name" }
    }
    $regions = [ordered]@{ Cistern = 'VaultFrame' }
    if ($ChapelRoute) { $regions.Bridge = 'BridgeFrame' }
    foreach ($region in $regions.Keys) {
        [double[]]$frames = foreach ($sample in [regex]::Matches($log, "$($regions[$region]) \d+ ([0-9.]+)")) {
            [double]$sample.Groups[1].Value
        }
        if (!$frames.Count) { throw "Missing $region frame intervals in $name" }
        [array]::Sort($frames)
        [pscustomobject]@{
            Run        = $run
            Region     = $region
            Frames     = $frames.Count
            MeanMs     = ($frames | Measure-Object -Average).Average
            P95Ms      = $frames[[math]::Ceiling(.95 * $frames.Count) - 1]
            P99Ms      = $frames[[math]::Ceiling(.99 * $frames.Count) - 1]
            MaxMs      = $frames[-1]
            OverBudget = @($frames | Where-Object { $_ -gt (1000 / 60) }).Count
        }
    }
}
