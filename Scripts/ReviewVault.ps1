param([switch]$NoPlay)
# Called by Game.ps1 after packaging. Keep writes and screenshot readback out of timing runs.
$game = "$root/Saved/Package/Windows/HollowVault"
$exe = "$game/Binaries/Win64/HollowVault.exe"
$settings = 'Scalability 3,r.DynamicRes.OperationMode 0,r.ScreenPercentage 100,r.SecondaryScreenPercentage.GameViewport 100,r.AntiAliasingMethod 2,r.VSync 0,t.MaxFPS 0'
$display = @('-windowed', '-ForceRes', '-ResX=2560', '-ResY=1440', '-d3d12', '-NoVSync')
function Invoke-Walk($name, $scenario, $mode) {
    Invoke-Step $name $exe ($display + @('-RenderOffscreen', '-unattended', '-nosplash', '-stdout', '-FullStdOutLogOutput',
            '-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0') + @($mode) + @(
            "-ExecCmds=$settings,Scalability,r.ScreenPercentage,r.SecondaryScreenPercentage.GameViewport,r.DynamicRes.OperationMode,r.AntiAliasingMethod,r.VSync,t.MaxFPS,r.DynamicGlobalIlluminationMethod,r.Shadow.Virtual.Enable,r.Nanite,Automation SetFilter Product;RunTests HollowVault.$scenario", '-TestExit=Automation Test Queue Empty')) 15
    if (!(Select-String -Quiet -Path "$logs/$name.txt" -SimpleMatch "Result={Success} Name={$scenario} Path={HollowVault.$scenario}")) {
        throw "Incomplete $scenario walk. See $logs/$name.txt"
    }
}
function Get-Timing($label, [double[]]$frames) {
    if (!$frames.Count -or ($frames | Where-Object { $_ -le 0 })) { throw "Invalid $label timing" }
    [array]::Sort($frames)
    $n = $frames.Count
    $mean = ($frames | Measure-Object -Average).Average
    [pscustomobject]@{
        Route      = $label
        Frames     = $n
        FPS        = 1000 / $mean
        MeanMs     = $mean
        P50Ms      = $frames[[math]::Ceiling(.50 * $n) - 1]
        P95Ms      = $frames[[math]::Ceiling(.95 * $n) - 1]
        P99Ms      = $frames[[math]::Ceiling(.99 * $n) - 1]
        WorstMs    = $frames[-1]
        OverBudget = @($frames | Where-Object { $_ -gt (1000 / 60) }).Count
        Over50ms   = @($frames | Where-Object { $_ -gt 50 }).Count
    }
}
$start = [datetime]::UtcNow
if ($ReviewAdventure) {
    # Fixed simulation keeps screenshot readback stalls out of input timing.
    Invoke-Walk -Name AdventureViews -Scenario Adventure -Mode @('-CaptureGuardian', '-CaptureTreasury', '-UseFixedTimeStep', '-FPS=60', '-nosound')
    $views = 'Arrival', 'Runa', 'Gate', 'Chamber', 'Lifting', 'Passage', 'Pause', 'Fallen', 'Restored', 'Pursuit', 'Guard', 'Fall', 'Released', 'Treasury', 'Namesake', 'Departure'
}
else {
    Invoke-Walk -Name ReviewViews -Scenario Camp -Mode '-ReviewViews'
    $views = 'Hollowmere', 'Square', 'Barrow', 'Descent', 'Arrival', 'Hearth', 'Exit', 'Climb', 'Home'
}
foreach ($name in $views) {
    $file = Get-Item "$game/Saved/Screenshots/Windows/$name.png"
    if ($file.LastWriteTimeUtc -lt $start) { throw "Stale capture $name" }
    $image = [Drawing.Image]::FromFile($file.FullName)
    try {
        if ($image.Width -ne 2560 -or $image.Height -ne 1440) { throw "Wrong resolution for $name" }
    }
    finally { $image.Dispose() }
    Copy-Item $file.FullName "$logs/$name.png"
}
$routes = if ($ReviewAdventure) { 'Adventure' } else { 'Camp', 'Gate' }
$results = foreach ($scenario in $routes) {
    Invoke-Walk -Name "Profile$scenario" -Scenario $scenario -Mode '-ProfileVault'
    $samples = @(Select-String -Path "$logs/Profile$scenario.txt" -Pattern 'VaultFrame (\d+) ([0-9.]+)' | ForEach-Object {
            [pscustomobject]@{ Stage = [int]$_.Matches[0].Groups[1].Value; Ms = [double]$_.Matches[0].Groups[2].Value }
        })
    Get-Timing $scenario $samples.Ms
    if ($scenario -eq 'Camp') {
        $village = @(Select-String -Path "$logs/ProfileCamp.txt" -Pattern 'HollowmereFrame (\d+) ([0-9.]+)' | ForEach-Object {
                [pscustomobject]@{ Stage = [int]$_.Matches[0].Groups[1].Value; Ms = [double]$_.Matches[0].Groups[2].Value }
            })
        $zones = 'Hollowmere', 'Descent', 'Climb'
        for ($i = 0; $i -lt $zones.Count; $i++) {
            Get-Timing $zones[$i] ($village | Where-Object Stage -EQ $i).Ms
        }
    }
    if ($scenario -eq 'Adventure') {
        $zones = 'Paused', 'Camp', 'Gate', 'Puzzle', 'Seal', 'Encounter', 'Treasury threshold', 'Treasury'
        for ($i = 0; $i -lt $zones.Count; $i++) {
            Get-Timing $zones[$i] ($samples | Where-Object Stage -EQ $i).Ms
        }
    }
    if ($scenario -eq 'Gate') { Get-Timing 'After E' ($samples | Where-Object Stage -EQ 2).Ms }
}
$results | Export-Csv "$logs/FrameTimes.csv" -NoTypeInformation
$results | Format-Table
if ($ReviewAdventure) {
    Invoke-Walk -Name AdventureAudio -Scenario Adventure -Mode '-RecordAdventure'
    $wave = Get-Item "$game/Saved/BouncedWavFiles/Adventure.wav"
    if ($wave.LastWriteTimeUtc -lt $start) { throw 'Stale audio capture' }
    Copy-Item $wave.FullName "$logs/Adventure.wav"
}
if (!$NoPlay) {
    Start-Process $exe -WorkingDirectory $root -ArgumentList (@('-windowed', '-ResX=1280', '-ResY=720', '-d3d12', "-ExecCmds=""$settings"""))
}
