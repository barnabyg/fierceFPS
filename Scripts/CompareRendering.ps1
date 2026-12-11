#requires -Version 7.2
param([string]$UE = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }))
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
& "$PSScriptRoot/Game.ps1" Test -Tests HollowVault.Camp -UE $UE
$source = Split-Path $PSScriptRoot
$root = "$source/Saved/Render-$([guid]::NewGuid())"
$logs = "$root/Saved"
$engine = "$UE/Engine"
$editor = "$engine/Binaries/Win64/UnrealEditor-Cmd.exe"
$project = "$root/HollowVault.uproject"
New-Item -ItemType Directory -Path $logs -Force | Out-Null
Write-Output "Rendering comparison in $root"
foreach ($item in 'Config', 'Content', 'Binaries', 'HollowVault.uproject') {
    Copy-Item "$source/$item" $root -Recurse
}
Add-Content "$root/Config/DefaultEngine.ini" @"

[/Script/Engine.RendererSettings]
r.GenerateMeshDistanceFields=True
r.DynamicGlobalIlluminationMethod=1
r.Shadow.Virtual.Enable=1
r.Nanite.ProjectEnabled=True

[/Script/WindowsTargetPlatform.WindowsTargetSettings]
DefaultGraphicsRHI=DefaultGraphicsRHI_DX12
+D3D12TargetedShaderFormats=PCD3D_SM6
"@
$common = @($project, '-unattended', '-nosplash', '-stdout', '-FullStdOutLogOutput')
Invoke-Step -Name Prepare -Exe $editor -Arguments ($common + @('-nullrhi',
        '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript', "-script=$PSScriptRoot/PrepareComparison.py"))

function Measure-Route([string]$Mode, [switch]$Views) {
    if (Get-Process HollowVault* -ErrorAction Ignore) { throw 'Close other game instances before profiling' }
    $settings = [ordered]@{
        'r.DynamicRes.OperationMode'               = 0
        'r.ScreenPercentage'                       = 100
        'r.SecondaryScreenPercentage.GameViewport' = 100
        'r.AntiAliasingMethod'                     = 2
        'r.VSync'                                  = 0
        't.MaxFPS'                                 = 0
        'r.DynamicGlobalIlluminationMethod'        = [int]($Mode -like 'Lumen*')
        'r.ReflectionMethod'                       = 0
        'r.Shadow.Virtual.Enable'                  = [int]($Mode -like 'Shadow*')
        'r.Nanite'                                 = [int]($Mode -like 'Nanite*' -or $Mode -like 'Shadow*')
    }
    $set = foreach ($key in $settings.Keys) { "$key $($settings[$key])" }
    $settings['r.GenerateMeshDistanceFields'] = 1
    $settings['r.Lumen.DiffuseIndirect.Allow'] = 1
    $settings['r.RayTracing'] = 0
    $settings['r.Nanite.ProjectEnabled'] = 1
    $commands = @('Scalability 3') + @($set) + @($settings.Keys) + @('Automation RunTests HollowVault.Camp')
    $extra = if ($Views) { '-ReviewViews', '-UseFixedTimeStep', '-FPS=60' } else { '-ProfileVault' }
    $name = if ($Views) { "View$Mode" } else { "Time$Mode" }
    $start = [datetime]::UtcNow
    Invoke-Step -Name $name -Exe $editor -Arguments ($common + @('-game', '-nosound', '-RenderOffscreen',
            '-windowed', '-ForceRes', '-ResX=2560', '-ResY=1440', '-d3d12', '-sm6', '-NoVSync',
            "-ExecCmds=$($commands -join ',')", '-TestExit=Automation Test Queue Empty') + $extra)
    $log = Get-Content "$logs/$name.txt" -Raw
    if (!$log.Contains('Result={Success} Name={Camp}') -or !$log.Contains('shaderplatform="PCD3D_SM6"')) {
        throw "Missing Camp pass or SM6 in $name"
    }
    foreach ($key in $settings.Keys) {
        $pattern = [regex]::Escape($key) + ' = "' + $settings[$key] + '(?:\.0+)?"\s+LastSetBy:'
        if ($log -notmatch $pattern) { throw "Unconfirmed $key in $name" }
    }
    if ($Views) {
        foreach ($view in 'Arrival', 'Hearth', 'Exit') {
            $file = Get-Item "$logs/Screenshots/WindowsEditor/$view.png"
            if ($file.LastWriteTimeUtc -lt $start) { throw "Stale $view" }
            Copy-Item $file.FullName "$logs/$Mode-$view.png"
        }
        return
    }
    [double[]]$frames = foreach ($sample in [regex]::Matches($log, 'VaultFrame \d+ ([0-9.]+)')) {
        [double]$sample.Groups[1].Value
    }
    if (!$frames.Count) { throw "No samples in $name" }
    [array]::Sort($frames)
    [pscustomobject]@{
        Run    = $Mode
        Frames = $frames.Count
        MeanMs = ($frames | Measure-Object -Average).Average
        P95Ms  = $frames[[math]::Ceiling(.95 * $frames.Count) - 1]
    }
}
foreach ($mode in 'Base', 'Lumen', 'Shadow', 'Nanite') { Measure-Route -Mode $mode -Views }
$results = foreach ($mode in 'Base', 'Lumen', 'Shadow', 'Nanite', 'Nanite2', 'Shadow2', 'Lumen2', 'Base2') {
    Measure-Route -Mode $mode
}
$results | Export-Csv "$logs/Comparison.csv" -NoTypeInformation
$results | Format-Table
