#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
. "$PSScriptRoot/Checks.ps1"
$ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
$stage = "$root/Saved/Portcullis-$([guid]::NewGuid())"
$logs = "$stage/Saved"
New-Item -ItemType Directory -Path $logs, "$stage/Content/Armoury" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
Copy-Item "$root/Content/Vault" -Destination "$stage/Content" -Recurse
Copy-Item "$root/Content/Armoury/Sentinel" -Destination "$stage/Content/Armoury" -Recurse
Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/CarvePortcullis.py", '--', $logs)
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/ImportPortcullis.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
Copy-Item -Path "$stage/Content/Armoury/Rack*.uasset" -Destination "$root/Content/Armoury"
Write-Output "Portcullis art and logs in $logs"
