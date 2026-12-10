#requires -Version 7.2
param(
    [ValidateSet('Play','Test','Package','Verify')] [string]$Action = 'Play',
    [string]$UE = $(if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }),
    [string]$Tests = 'HollowVault',
    [switch]$TraversalRoom,
    [switch]$CaptureTraversal,
    [switch]$OpenVault,
    [switch]$CaptureArchitecture
)
$ErrorActionPreference = 'Stop'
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
        $_ -notmatch "LogEditorDataStorageUI: Warning: Unable to register widget factory '\w+' as purpose '0' isn't registered\."
    }
    if ($warnings) { throw "Unexpected diagnostics in $log$([Environment]::NewLine)$(@($warnings)[0])" }
}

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
    $room = if ($TraversalRoom) { '-TraversalRoom' } elseif ($OpenVault) { '-OpenVault' }
    if ($Action -eq 'Play') {
        Start-Process "$editor.exe" -WorkingDirectory $root -ArgumentList """$project"" -game -windowed $room"
    }
    function Test-Game($name, $exe, $prefix, $filter) {
        $report = "$logs/$([guid]::NewGuid())"
        $architecture = $filter -eq 'HollowVault.Architecture'
        $scenario = if ($architecture) { '-OpenVault' } else { '-TraversalRoom' }
        $render = if ($architecture -and $CaptureArchitecture) {
            @('-CaptureArchitecture','-RenderOffscreen','-windowed','-ResX=1280','-ResY=720')
        } elseif (!$architecture -and $CaptureTraversal) {
            @('-CaptureTraversal','-RenderOffscreen','-windowed','-ResX=1280','-ResY=720')
        } else { @('-nullrhi') }
        # Cooked builds omit the editor HTML report template. Require the named success event there.
        $export = if ($name -ne 'PackagedTests') { @("-ReportExportPath=$report") }
        Invoke-Step $name $exe ($prefix + $export + $render + @('-game',$scenario,'-unattended','-nosplash','-nosound',
            '-UseFixedTimeStep','-FPS=60','-stdout','-FullStdOutLogOutput',"-ExecCmds=Automation RunTests $filter",
            '-TestExit=Automation Test Queue Empty')) 30
        if ($name -eq 'PackagedTests') {
            if (!(Select-String -Quiet -Path "$logs/$name.txt" -SimpleMatch "Result={Success} Name={$($filter.Split('.')[-1])} Path={$filter}")) {
                throw "Packaged $filter did not pass. See $logs/$name.txt"
            }
            return
        }
        $result = Get-Content "$report/index.json" -Raw | ConvertFrom-Json
        if (!$result.succeeded -or $result.failed -or $result.notRun -or $result.succeededWithWarnings) {
            throw "Incomplete or failed automation. See $report/index.json"
        }
        Write-Host "$($result.succeeded) tests passed"
    }
    if ($Action -in 'Test','Verify') {
        foreach ($filter in 'HollowVault.Traversal','HollowVault.Architecture') {
            if ($Tests -eq 'HollowVault' -or $Tests -eq $filter) {
                Test-Game ($filter.Split('.')[-1] + 'Tests') "$editor-Cmd.exe" @($project) $filter
            }
        }
        if ($Tests -notin 'HollowVault','HollowVault.Traversal','HollowVault.Architecture') {
            throw "Unknown test filter $Tests"
        }
    }
    if ($Action -eq 'Verify') {
        # No third-party package manifests. Check tracked text for leaked common credentials.
        git grep -IlE '(SecurityToken=[[:alnum:]]{16}|BEGIN (RSA |EC |OPENSSH )?PRIVATE KEY|gh[pousr]_[[:alnum:]]{36}|AKIA[A-Z0-9]{16})'
        if ($LASTEXITCODE -ne 1) { throw 'Credential scan failed or found a match' }
    }
    if ($Action -in 'Package','Verify') {
        Invoke-Step Package "$batch/RunUAT.bat" @('BuildCookRun',"-project=$project",'-noP4','-platform=Win64',
            '-clientconfig=Development','-build','-cook','-stage','-pak','-archive',"-archivedirectory=$root/Saved/Package",
            '-unattended','-utf8output') 180
        if (!(Test-Path 'Saved/Package/Windows/HollowVault.exe')) { throw 'Windows executable missing' }
        foreach ($filter in 'HollowVault.Traversal','HollowVault.Architecture') {
            Test-Game PackagedTests "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe" @() $filter
        }
    }
} finally { Pop-Location }
