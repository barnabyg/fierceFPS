#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
. "$PSScriptRoot/../Checks.ps1"
$ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
$stage = "$root/Saved/Village-$([guid]::NewGuid())"
$logs = "$stage/Saved"
New-Item -ItemType Directory -Path $logs, "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
Copy-Item "$root/Content/Vault", "$root/Content/Camp" -Destination "$stage/Content" -Recurse
Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/village.py", '--', $logs)
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/import_village.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
New-Item -ItemType Directory -Force "$root/Content/Village" | Out-Null
Copy-Item -Path "$stage/Content/Village/*.uasset" -Destination "$root/Content/Village"
Write-Output "Village art and logs in $logs"
