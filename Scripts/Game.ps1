#requires -Version 7.2
param(
    [ValidateSet('Play','Test','Package','Verify')] [string]$Action = 'Play',
    [string]$UE = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }),
    [string]$Tests = 'HollowVault',
    [switch]$CombatRoom,
    [switch]$CaptureCombat,
    [switch]$TreasuryRoom,
    [switch]$CaptureTreasury,
    [switch]$ResourceRoom,
    [switch]$CaptureResource,
    [switch]$DialogueRoom,
    [switch]$CaptureDialogue,
    [switch]$TraversalRoom,
    [switch]$OpenVault,
    [switch]$CaptureGuardian,
    [switch]$FrostKeeper,
    [switch]$CapturePuzzle,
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
if (@($ReviewVault,$ReviewAdventure,$Launch | Where-Object { $_ }).Count -gt 1) {
    throw 'Choose one of -ReviewVault, -ReviewAdventure or -Launch'
}
if (($ReviewVault -or $ReviewAdventure -or $Launch) -and $Action -ne 'Package') {
    throw 'Use review and launch switches with Package'
}
$root = Split-Path $PSScriptRoot
$project = "$root/HollowVault.uproject"
$engine = "$UE/Engine"
$editor = "$engine/Binaries/Win64/UnrealEditor"
$batch = "$engine/Build/BatchFiles"
$logs = "$root/Saved/Checks"
New-Item -ItemType Directory -Force $logs | Out-Null

function Invoke-Step($name, $exe, [string[]]$arguments, $minutes = 90) {
    $start = [Diagnostics.ProcessStartInfo]::new($exe)
    $start.WorkingDirectory = $root
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    foreach ($arg in $arguments) { $start.ArgumentList.Add($arg) }
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    Write-Host "Running $name"
    $p = [Diagnostics.Process]::Start($start)
    $stdout = $p.StandardOutput.ReadToEndAsync()
    $stderr = $p.StandardError.ReadToEndAsync()
    if (!$p.WaitForExit($minutes * 60000)) {
        $p.Kill($true)
        throw "$name timed out after $minutes minutes"
    }
    $output = $stdout.Result + $stderr.Result
    $log = "$logs/$name.txt"
    [IO.File]::WriteAllText($log, $output)
    if ($p.ExitCode) { throw "$name failed ($($p.ExitCode)). See $log" }
    # Engine-only exceptions and their review conditions are documented in README.md.
    $warnings = $output -split '\r?\n' | Where-Object {
        $_ -match '\b(?:warning|error)(?:\s+[A-Z]+\d+)?:' -and
        $_ -notmatch '^\s*Warning: Visual Studio compiler 14\.51\.36260 is not a preferred version\s*$' -and
        $_ -notmatch '\\UE_5\.8\\Engine\\Source\\(?:Runtime|Editor)\\.*\.h\(\d+,\d+\): warning C4996:' -and
        $_ -notmatch "^\s*Warning: Another instance of UAT at '[^']+' is running, and the -WaitForUATMutex parameter has been used\. Waiting for other UAT to finish\.\.\.\s*$" -and
        $_ -notmatch "LogEditorDataStorageUI: Warning: Unable to register widget factory '\w+' as purpose '0' isn't registered\."
    }
    if ($warnings) { throw "Unexpected diagnostics in $log$([Environment]::NewLine)$(@($warnings)[0])" }
}

. "$PSScriptRoot/Checks.ps1"
Push-Location $root
try {
    if ($Action -eq 'Verify') {
        $format = (Get-Command clang-format.exe -ErrorAction Ignore).Source
        if (!$format) {
            $format = (Get-Item 'C:/Program Files/Microsoft Visual Studio/*/*/VC/Tools/Llvm/x64/bin/clang-format.exe' |
                Select-Object -Last 1).FullName
        }
        if ((& $format --version) -notmatch 'version 22\.1\.3 ') { throw 'Install clang-format 22.1.3' }
        $files = (Get-ChildItem Source -Recurse -Include *.cpp,*.h).FullName
        Invoke-Step Format $format (@('--dry-run','--Werror') + $files)
        git diff --check HEAD
        if ($LASTEXITCODE) { throw 'Whitespace check failed' }
    }
    Invoke-Step Build "$batch/Build.bat" @('HollowVaultEditor','Win64','Development',$project,'-WaitMutex','-NoHotReloadFromIDE')
    if ($Action -eq 'Verify') {
        Invoke-Step Analysis "$batch/Build.bat" @('HollowVaultEditor','Win64','Development',$project,
            '-WaitMutex','-StaticAnalyzer=Default','-StaticAnalyzerProjectOnly')
    }
    if (@($CombatRoom,$TreasuryRoom,$ResourceRoom,$TraversalRoom,$InteractionRoom,$OpenVault,$DialogueRoom | Where-Object { $_ }).Count -gt 1) { throw "Choose one room" }
    $room = if ($CombatRoom) { '-CombatRoom' } elseif ($TreasuryRoom) { '-TreasuryRoom' } elseif ($ResourceRoom) { '-ResourceRoom' } elseif ($DialogueRoom) { '-DialogueRoom' } elseif ($InteractionRoom) { '-InteractionRoom' } elseif ($TraversalRoom) { '-TraversalRoom' } elseif ($OpenVault) { '-OpenVault' }
    if ($Action -eq 'Play') {
        if ($FrostKeeper) { $room += " -FrostKeeper" }
        if ($SampleBook) { $room += " -SampleBook" }
        Start-Process "$editor.exe" -WorkingDirectory $root -ArgumentList """$project"" -game -windowed $room"
    }
    function Test-Game($exe, $prefix, $scenario, $packaged) {
        $name = if ($packaged) { "Packaged$scenario" } else { "Tests$scenario" }
        $filter = "HollowVault.$scenario"
        $fixture = @(switch ($scenario) {
            'Architecture' { '-OpenVault' }
            'Camp' { @() }
            'Gate' { @() }
            'Inventory' { '-SampleBook' }
            'Adventure' { @() }
            'Retry' { @() }
            'Guardian' { @() }
            'Keeper' { '-FrostKeeper' }
            'Puzzle' { @() }
            'Explorer' { @() }
            default { "-${scenario}Room" }
        })
        $capture = if ($scenario -in 'Dialogue','Explorer' -and $CaptureDialogue) { '-CaptureDialogue' }
            elseif ($scenario -eq 'Combat' -and $CaptureCombat) { '-CaptureCombat' }
            elseif ($scenario -eq 'Treasury' -and $CaptureTreasury) { '-CaptureTreasury' }
            elseif ($scenario -eq 'Resource' -and $CaptureResource) { '-CaptureResource' }
            elseif ($scenario -in 'Guardian','Retry' -and $CaptureGuardian) { '-CaptureGuardian' }
            elseif ($scenario -eq 'Puzzle' -and $CapturePuzzle) { '-CapturePuzzle' }
            elseif ($scenario -eq 'Camp' -and $CaptureCamp) { '-CaptureCamp' }
            elseif ($scenario -eq 'Interaction' -and $CaptureInteractions) { '-CaptureInteractions' }
            elseif ($scenario -eq 'Inventory' -and $CaptureInventory) { '-CaptureInventory' }
            elseif ($scenario -eq 'Architecture' -and $CaptureArchitecture) { '-CaptureArchitecture' }
            elseif ($scenario -eq 'Traversal' -and $CaptureTraversal) { '-CaptureTraversal' }
        $report = "$logs/$([guid]::NewGuid())"
        $render = if ($capture) {
            $size = if ($scenario -eq 'Inventory') { '-ForceRes','-ResX=2560','-ResY=1440' } else { '-ResX=1280','-ResY=720' }
            @($capture,'-RenderOffscreen','-windowed') + $size
        } else { @('-nullrhi') }
        # Cooked builds omit the editor HTML report template. Require the named success event there.
        $export = if (!$packaged) { @("-ReportExportPath=$report") }
        # Record the offscreen mix in real time. Unreal otherwise mutes unfocused windows.
        $timing = if ($capture -in '-CaptureCamp','-CaptureCombat') {
            @('-AudioMixer','-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0')
        } else { @('-nosound','-UseFixedTimeStep','-FPS=60') }
        Invoke-Step $name $exe ($prefix + $export + $render + $fixture + $timing + @('-game','-unattended','-nosplash',
            '-stdout','-FullStdOutLogOutput',"-ExecCmds=Automation RunTests $filter",
            '-TestExit=Automation Test Queue Empty')) 30
        if ($packaged) {
            if (!(Select-String -Quiet -Path "$logs/$name.txt" -SimpleMatch "Result={Success} Name={$scenario} Path={$filter}")) {
                throw "Packaged $scenario did not pass. See $logs/$name.txt"
            }
            return
        }
        $result = Get-Content "$report/index.json" -Raw | ConvertFrom-Json
        if (!$result.succeeded -or $result.failed -or $result.notRun -or $result.succeededWithWarnings) {
            throw "Incomplete or failed automation. See $report/index.json"
        }
        Write-Host "$($result.succeeded) tests passed"
    }
    $scenarios = @('Traversal','Interaction','Architecture','Gate','Puzzle','Adventure','Retry','Guardian','Keeper','Combat','Resource','Inventory','Dialogue','Explorer','Camp','Treasury') | Where-Object { "HollowVault.$_".StartsWith($Tests, [StringComparison]::OrdinalIgnoreCase) }
    if (!$scenarios) { throw "Unknown automation filter $Tests" }
    if ($Action -in 'Test','Verify') {
        Invoke-Scenarios -Names $scenarios -Run { param($scenario) Test-Game "$editor-Cmd.exe" @($project) $scenario $false }
    }
    if ($Action -eq 'Verify') {
        # No third-party package manifests. Check tracked text for leaked common credentials.
        git grep -IlE '(SecurityToken=[[:alnum:]]{16}|BEGIN (RSA |EC |OPENSSH )?PRIVATE KEY|gh[pousr]_[[:alnum:]]{36}|AKIA[A-Z0-9]{16})'
        if ($LASTEXITCODE -ne 1) { throw 'Credential scan failed or found a match' }
    }
    if ($Action -in 'Package','Verify') {
        # UAT puts -UbtArgs inside a target, where the process-wide UBT mutex ignores -WaitMutex.
        Invoke-Step BuildGame "$batch/Build.bat" @('HollowVault','Win64','Development',$project,'-WaitMutex')
        Invoke-Step Package "$batch/RunUAT.bat" @('BuildCookRun','-WaitForUATMutex',"-project=$project",'-noP4','-platform=Win64',
            '-clientconfig=Development','-skipbuild','-cook','-stage','-pak','-archive',"-archivedirectory=$root/Saved/Package",
            '-unattended','-utf8output') 180
        if (!(Test-Path 'Saved/Package/Windows/HollowVault.exe')) { throw 'Windows executable missing' }
        Invoke-Scenarios -Names $scenarios -Run {
            param($scenario)
            Test-Game "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe" @() $scenario $true
        }
    }
    if ($Launch) {
        Start-Process "$root/Saved/Package/Windows/HollowVault.exe" -WorkingDirectory $root -ArgumentList '-windowed -ResX=1280 -ResY=720'
    }
    if ($ReviewVault -or $ReviewAdventure) {
        . "$PSScriptRoot/ReviewVault.ps1"
    }
} finally { Pop-Location }
