#requires -Version 7.2
function Invoke-SceneryBuild {
    param(
        [string]$Name, [string[]]$Dependencies, [string]$ExportScript, [string]$ImportScript,
        [string]$Packages, [scriptblock]$Prepare
    )
    $ErrorActionPreference = 'Stop'
    $root = Split-Path $PSScriptRoot
    . "$PSScriptRoot/Checks.ps1"
    $ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
    $stage = "$root/Saved/$Name-$([guid]::NewGuid())"
    $logs = "$stage/Saved"
    New-Item -ItemType Directory -Path $logs | Out-Null
    '{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
    foreach ($folder in $Dependencies) {
        $parent = Split-Path "$stage/Content/$folder"
        New-Item -ItemType Directory -Path $parent -Force | Out-Null
        Copy-Item -LiteralPath "$root/Content/$folder" -Destination $parent -Recurse
    }
    Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', $ExportScript, '--', $logs)
    if ($Prepare) { & $Prepare $logs }
    Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$ImportScript", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    )
    $destination = Split-Path "$root/Content/$Packages"
    New-Item -ItemType Directory -Force $destination | Out-Null
    Copy-Item -Path "$stage/Content/$Packages" -Destination $destination
    Write-Output "$Name art and logs in $logs"
}
