#requires -Version 7.2
param([switch]$Variant)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
# The running game's class defaults hold references to these meshes. Replacing
# rooted objects in a commandlet can crash UE. Import in an empty project.
$stage = "$root/Saved/Hands-$([guid]::NewGuid())"
New-Item -ItemType Directory -Path "$stage/Saved", "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.8"}' | Set-Content "$stage/Art.uproject"
$modelArgs = if ($Variant) { @("--", "--frost") } else { @() }
. "$PSScriptRoot/../Checks.ps1"
$logs = "$stage/Saved"
$engine = "$ue/Engine"
Invoke-Step -Name Export -Exe (Get-Command blender).Source -ArtImport -LogDirectory $logs -Arguments (@('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/model.py") + $modelArgs)
$names = if ($Variant) { 'HeldFrost' } else { 'Grip', 'Reach', 'HeldSun' }
foreach ($name in $names) {
    $file = "$name.fbx"
    Copy-Item "$root/Saved/$file" "$stage/Saved"
}
Copy-Item "$root/Content/Explorer" "$stage/Content/Explorer" -Recurse
Invoke-Step -Name Import -Exe "$engine/Binaries/Win64/UnrealEditor-Cmd.exe" -ArtImport -LogDirectory $logs -Arguments @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/import_mesh.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
New-Item -ItemType Directory -Force "$root/Content/Supplies" | Out-Null
if (!$Variant) { $names += 'Inlay' }
foreach ($name in $names) {
    Copy-Item "$stage/Content/Supplies/$name.uasset" "$root/Content/Supplies"
}
