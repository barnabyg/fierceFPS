#requires -Version 7.2
param(
    [ValidateSet('Play', 'Test', 'Package', 'Verify')] [string]$Action = 'Play',
    [string]$UE = (& "$PSScriptRoot/Get-UnrealRoot.ps1"),
    [string]$Tests = 'HollowVault',
    [string]$CaptureCast,
    [string]$FFmpeg = 'ffmpeg.exe',
    [switch]$CaptureHound,
    [switch]$CaptureRegistry,
    [switch]$CaptureBelfry,
    [switch]$CaptureCrab,
    [switch]$CaptureCistern,
    [switch]$HoundRoom,
    [switch]$CombatRoom,
    [switch]$ArmouryRoom,
    [switch]$ChapelRoom,
    [switch]$CaptureChapel,
    [switch]$CaptureArmoury,
    [switch]$CaptureCombat,
    [switch]$TreasuryRoom,
    [switch]$CaptureTreasury,
    [switch]$ResourceRoom,
    [switch]$CaptureResource,
    [switch]$DialogueRoom,
    [switch]$CaptureDialogue,
    [switch]$CaptureRunaMotion,
    [switch]$TraversalRoom,
    [switch]$OpenVault,
    [switch]$CaptureGuardian,
    [switch]$FrostKeeper,
    [switch]$CapturePuzzle,
    [switch]$CaptureRoutes,
    [switch]$CaptureCamp,
    [switch]$CaptureInventory,
    [switch]$SampleBook,
    [switch]$CaptureArchitecture,
    [switch]$InteractionRoom,
    [switch]$CaptureInteractions,
    [switch]$ReviewVault,
    [switch]$ReviewAdventure,
    [switch]$Launch,
    [switch]$NoPlay,
    [switch]$CaptureTraversal
)
$ErrorActionPreference = 'Stop'
if (@($ReviewVault, $ReviewAdventure, $Launch | Where-Object { $_ }).Count -gt 1) {
    throw 'Choose one of -ReviewVault, -ReviewAdventure or -Launch'
}
if (($ReviewVault -or $ReviewAdventure -or $Launch) -and $Action -ne 'Package') {
    throw 'Use review and launch switches with Package'
}
$subjects = @()
if ($CaptureCast) {
    if ($Action -notin 'Test', 'Package' -or $PSBoundParameters.ContainsKey('Tests')) {
        throw 'Use -CaptureCast with Test or Package. It selects its own scenario.'
    }
    $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
    $cast = @{
        Mara = 'Tollhouse'; Edda = 'Registry'; Tor = 'Ferry'; Oak = 'Gate'; Shop = 'Shop'; Treasury = 'Treasury'
        Seal = 'Puzzle'
        Hound = 'Hound'; Sentinel = 'Sentinel'; Warden = 'RelicBelfry'; Keeper = 'Guardian'
        GuardCues = 'GuardCues'
        Portcullis = 'Sentinel'
        Crab = 'Crab'; Moth = 'Registry'; Wisp = 'Chapel'; Crossing = 'RelicBelfry'
    }
    if (!$cast.ContainsKey($CaptureCast)) { throw "Choose a cast member from $($cast.Keys -join ', ')" }
    $Tests = "HollowVault.$($cast[$CaptureCast])"
    $subjects = if ($CaptureCast -eq 'Crossing') { 'Keeper', 'Moth', 'Edda', 'Crab', 'Tor', 'Warden' }
    elseif ($CaptureCast -eq 'GuardCues') { 'Snap', 'Dive', 'Pulse' }
    else { $CaptureCast }
}
$root = Split-Path $PSScriptRoot
$project = "$root/HollowVault.uproject"
$engine = "$UE/Engine"
$editor = "$engine/Binaries/Win64/UnrealEditor"
$batch = "$engine/Build/BatchFiles"
$logs = "$root/Saved/Checks"
New-Item -ItemType Directory -Force $logs | Out-Null

. "$PSScriptRoot/Checks.ps1"
Push-Location $root
try {
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/Portable.ps1" -SourceOnly
    }
    Invoke-Step Build "$batch/Build.bat" @('HollowVaultEditor', 'Win64', 'Development', $project, '-WaitMutex', '-NoHotReloadFromIDE')
    if ($Action -eq 'Verify') {
        Invoke-Step Analysis "$batch/Build.bat" @('HollowVaultEditor', 'Win64', 'Development', $project,
            '-WaitMutex', '-StaticAnalyzer=Default', '-StaticAnalyzerProjectOnly')
    }
    if (@($HoundRoom, $ArmouryRoom, $ChapelRoom, $CombatRoom, $TreasuryRoom, $ResourceRoom, $TraversalRoom, $InteractionRoom, $OpenVault, $DialogueRoom | Where-Object { $_ }).Count -gt 1) { throw "Choose one room" }
    $room = if ($HoundRoom) { '-HoundRoom' } elseif ($ArmouryRoom) { '-ArmouryRoom' } elseif ($ChapelRoom) { '-ChapelRoom' } elseif ($CombatRoom) { '-CombatRoom' } elseif ($TreasuryRoom) { '-TreasuryRoom' } elseif ($ResourceRoom) { '-ResourceRoom' } elseif ($DialogueRoom) { '-DialogueRoom' } elseif ($InteractionRoom) { '-InteractionRoom' } elseif ($TraversalRoom) { '-TraversalRoom' } elseif ($OpenVault) { '-OpenVault' }
    if ($Action -eq 'Play') {
        if ($FrostKeeper) { $room += " -FrostKeeper" }
        if ($SampleBook) { $room += " -SampleBook" }
        Start-Process "$editor.exe" -WorkingDirectory $root -ArgumentList """$project"" -game -windowed $room"
    }
    $cases = [ordered]@{
        Sentinel     = @{ Fixture = '-ArmouryRoom'; Capture = if ($CaptureArmoury) { '-CaptureArmoury' } }
        Traversal    = @{ Fixture = '-TraversalRoom'; Capture = if ($CaptureTraversal) { '-CaptureTraversal' } }
        Interaction  = @{ Fixture = '-InteractionRoom'; Capture = if ($CaptureInteractions) { '-CaptureInteractions' } }
        Architecture = @{ Fixture = '-OpenVault'; Capture = if ($CaptureArchitecture) { '-CaptureArchitecture' } }
        Gate         = @{  }
        Shop         = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Progression  = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Puzzle       = @{ Capture = if ($CapturePuzzle) { '-CapturePuzzle' } }
        Chapel       = @{ Fixture = '-ChapelRoom'; Capture = if ($CaptureChapel) { '-CaptureChapel' } }
        RouteChapel  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        GuardCues    = @{  }
        Belfry       = @{  }
        RelicBelfry  = @{ Capture = if ($CaptureBelfry) { '-CaptureBelfry' } }
        Registry     = @{ Capture = if ($CaptureRegistry) { '-CaptureRegistry' } }
        Tollhouse    = @{  }
        TradeBuy     = @{  }
        TradeSale    = @{  }
        TradeRetry   = @{  }
        Crab         = @{ Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        Ferry        = @{ Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        RouteDirect  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Adventure    = @{  }
        Cistern      = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureCistern) { '-CaptureCistern' } }
        Checkpoints  = @{  }
        Retry        = @{ Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Hound        = @{ Fixture = '-HoundRoom'; Capture = if ($CaptureHound) { '-CaptureHound' } }
        Guardian     = @{ Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Keeper       = @{ Fixture = '-FrostKeeper' }
        Combat       = @{ Fixture = '-CombatRoom'; Capture = if ($CaptureCombat) { '-CaptureCombat' } }
        Timing       = @{ Fixture = '-CombatRoom' }
        GuardEdges   = @{ Fixture = '-CombatRoom' }
        Resource     = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureResource) { '-CaptureResource' } }
        Inventory    = @{ Fixture = '-SampleBook'; Capture = if ($CaptureInventory) { '-CaptureInventory' } }
        Dialogue     = @{ Fixture = '-DialogueRoom'; Capture = if ($CaptureDialogue) { '-CaptureDialogue' } }
        Explorer     = @{ Capture = if ($CaptureRunaMotion) { '-CaptureRunaMotion' } elseif ($CaptureDialogue) { '-CaptureDialogue' } }
        Camp         = @{ Capture = if ($CaptureCamp) { '-CaptureCamp' } elseif ($CaptureDialogue) { '-ReviewViews' } }
        Treasury     = @{ Fixture = '-TreasuryRoom'; Capture = if ($CaptureTreasury) { '-CaptureTreasury' } }
    }
    function Test-Game($exe, $prefix, $scenario, $packaged) {
        $name = if ($packaged) { "Packaged$scenario" } else { "Tests$scenario" }
        $filter = "HollowVault.$scenario"
        $fixture = @($cases[$scenario].Fixture | Where-Object { $_ })
        $capture = $cases[$scenario].Capture
        $report = "$logs/$([guid]::NewGuid())"
        $render = if ($CaptureCast) {
            $takes = @{}
            foreach ($subject in $subjects) {
                $takes[$subject] = [guid]::NewGuid()
                "-Cast$subject=$($takes[$subject])"
            }
            @('-RenderOffscreen', '-d3d12', '-windowed', '-ForceRes', '-ResX=1280', '-ResY=720')
        }
        elseif ($capture) {
            $size = if ($scenario -in 'Inventory', 'Cistern', 'Hound') { '-ForceRes', '-ResX=2560', '-ResY=1440' } else { '-ResX=1280', '-ResY=720' }
            @($capture, '-RenderOffscreen', '-windowed') + $size
        }
        else { @('-nullrhi') }
        # Cooked builds omit the editor HTML report template. Require the named success event there.
        $export = if (!$packaged) { @("-ReportExportPath=$report") }
        # Record the offscreen mix in real time. Unreal otherwise mutes unfocused windows.
        $timing = if (!$CaptureCast -and $capture -in '-CaptureCamp', '-CaptureCombat', '-CaptureArmoury') {
            @('-AudioMixer', '-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0')
        }
        else { @('-nosound', '-UseFixedTimeStep', '-FPS=60') }
        $quality = if ($CaptureCast) { 'Scalability 3,r.ScreenPercentage 100,' }
        Invoke-Step $name $exe ($prefix + $export + $render + $fixture + $timing + @('-game', '-unattended', '-nosplash',
                '-stdout', '-FullStdOutLogOutput', "-ExecCmds=${quality}Automation SetFilter Product;RunTests $filter",
                '-TestExit=Automation Test Queue Empty')) 30
        if ($packaged) {
            if (!(Select-String -Quiet -Path "$logs/$name.txt" -SimpleMatch "Result={Success} Name={$scenario} Path={$filter}")) {
                throw "Packaged $scenario did not pass. See $logs/$name.txt"
            }
        }
        else {
            $result = Get-Content "$report/index.json" -Raw | ConvertFrom-Json
            if (!$result.succeeded -or $result.failed -or $result.notRun -or $result.succeededWithWarnings) {
                throw "Incomplete or failed automation. See $report/index.json"
            }
            Write-Output "$($result.succeeded) tests passed"
        }
        foreach ($subject in $subjects) {
            $base = if ($packaged) { "$root/Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows" } else { "$root/Saved/Screenshots/WindowsEditor" }
            $frames = "$base/Cast/$($takes[$subject])"
            $rate = Select-String -Path "$logs/$name.txt" -Pattern "CastRate $subject ([1-9]\d*)\b" | Select-Object -First 1
            if (!$rate) { throw "Missing $subject frame rate in $name" }
            $fps = [int]$rate.Matches[0].Groups[1].Value
            $records = @(Select-String -Path "$logs/$name.txt" -Pattern "CastFrame $subject (\d{4}) ")
            if ($records.Count -lt $fps) { throw "Missing $subject capture in $name" }
            for ($index = 0; $index -lt $records.Count; $index++) {
                $id = '{0:D4}' -f $index
                if ($records[$index].Matches[0].Groups[1].Value -ne $id -or !(Test-Path "$frames/$id.png")) {
                    throw "Incomplete take at frame $id in $frames"
                }
            }
            Invoke-Step "Encode$subject" $FFmpeg @('-nostdin', '-y', '-v', 'error', '-xerror', '-framerate', $fps,
                '-i', "$frames/%04d.png", '-c:v', 'libx264', '-preset', 'slow', '-crf', '23', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/$subject.mp4") 15
            Write-Output "$($records.Count) frames at $fps fps in $frames and $logs/$subject.mp4"
        }
    }
    $scenarios = $cases.Keys | Where-Object { "HollowVault.$_".StartsWith($Tests, [StringComparison]::OrdinalIgnoreCase) }
    if (!$scenarios) { throw "Unknown automation filter $Tests" }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/TestChecks.ps1"
    }
    if ($Action -in 'Package', 'Verify') {
        # Keep Zen alive between short-lived editor, cook and staging processes.
        Invoke-Step ZenLaunch "$engine/Binaries/Win64/ZenLaunch.exe" @($project, "-SponsorProcessID=$PID")
    }
    if ($Action -in 'Test', 'Verify') {
        Invoke-ScenarioSuite -Names $scenarios -Run { param($scenario) Test-Game -Exe "$editor-Cmd.exe" -Prefix @($project) -Scenario $scenario -Packaged $false }
    }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/Scan.ps1"
    }
    if ($Action -in 'Package', 'Verify') {
        # UAT puts -UbtArgs inside a target, where the process-wide UBT mutex ignores -WaitMutex.
        Invoke-Step BuildGame "$batch/Build.bat" @('HollowVault', 'Win64', 'Development', $project, '-WaitMutex')
        Invoke-Step Package "$batch/RunUAT.bat" @('BuildCookRun', '-WaitForUATMutex', "-project=$project", '-noP4', '-platform=Win64',
            '-clientconfig=Development', '-skipbuild', '-cook', '-stage', '-pak', '-archive', "-archivedirectory=$root/Saved/Package",
            '-unattended', '-utf8output') 180
        if (!(Test-Path 'Saved/Package/Windows/HollowVault.exe')) { throw 'Windows executable missing' }
        Invoke-ScenarioSuite -Names $scenarios -Run {
            param($scenario)
            Test-Game -Exe "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe" -Prefix @() -Scenario $scenario -Packaged $true
        }
    }
    if ($Launch) {
        Start-Process "$root/Saved/Package/Windows/HollowVault.exe" -WorkingDirectory $root -ArgumentList "-windowed -ResX=1280 -ResY=720 $room"
    }
    if ($ReviewVault -or $ReviewAdventure) {
        & "$PSScriptRoot/ReviewVault.ps1" -NoPlay:$NoPlay
    }
}
finally { Pop-Location }
