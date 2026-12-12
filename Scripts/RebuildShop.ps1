#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
. "$PSScriptRoot/Checks.ps1"
$ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
$stage = "$root/Saved/Shop-$([guid]::NewGuid())"
$logs = "$stage/Saved"
New-Item -ItemType Directory -Path $logs, "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
Copy-Item "$root/Content/Vault", "$root/Content/Village", "$root/Content/Camp" -Destination "$stage/Content" -Recurse
Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/CarveCottage.py", '--', $logs)
Invoke-Step Sound (Get-Command python).Source @("$PSScriptRoot/OakSounds.py", '--cottage')
Copy-Item "$root/Saved/Cottage*.wav" -Destination $logs
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/ImportShop.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
Copy-Item -Path "$stage/Content/Puzzle/*.uasset" -Destination "$root/Content/Puzzle"
Write-Output "Cottage art and logs in $logs"
