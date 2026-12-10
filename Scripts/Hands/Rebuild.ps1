#requires -Version 7.2
param([switch]$Variant)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
# The running game's class defaults hold references to these meshes. Replacing
# rooted objects in a commandlet can crash UE. Import in an empty project.
$stage = "$root/Saved/Hands-$([guid]::NewGuid())"
New-Item -ItemType Directory -Path "$stage/Saved","$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.8"}' | Set-Content "$stage/Art.uproject"
$modelArgs = if ($Variant) { @("--", "--frost") } else { @() }
blender -b --factory-startup --python-exit-code 1 -P "$PSScriptRoot/model.py" @modelArgs
if ($LASTEXITCODE) { throw 'Blender export failed' }
$names = if ($Variant) { 'HeldFrost' } else { 'Grip','Reach','HeldSun' }
foreach ($name in $names) {
    $file = "$name.fbx"
    Copy-Item "$root/Saved/$file" "$stage/Saved"
}
Copy-Item "$root/Content/Explorer" "$stage/Content/Explorer" -Recurse
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$stage/Art.uproject" '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities' -run=pythonscript "-script=$PSScriptRoot/import_mesh.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
if ($LASTEXITCODE) { throw "Import failed. See $stage/Saved/Logs" }
New-Item -ItemType Directory -Force "$root/Content/Supplies" | Out-Null
if (!$Variant) { $names += 'Inlay' }
foreach ($name in $names) {
    Copy-Item "$stage/Content/Supplies/$name.uasset" "$root/Content/Supplies"
}
