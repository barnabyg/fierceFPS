#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
# The running game's class defaults hold references to these meshes. Replacing
# rooted objects in a commandlet can crash UE. Import in an empty project.
$stage = "$root/Saved/Explorer-$([guid]::NewGuid())"
New-Item -ItemType Directory -Path "$stage/Saved", "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.8"}' | Set-Content "$stage/Art.uproject"
. "$PSScriptRoot/../Checks.ps1"
$logs = "$stage/Saved"
$engine = "$ue/Engine"
Invoke-Step -Name Export -Exe (Get-Command blender).Source -ArtImport -LogDirectory $logs -Arguments (@('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/model.py"))
foreach ($file in 'Seat.fbx', 'Mantle.fbx', 'Hood.fbx', 'Grain.png') {
    Copy-Item "$root/Saved/$file" "$stage/Saved"
}
Invoke-Step -Name Import -Exe "$engine/Binaries/Win64/UnrealEditor-Cmd.exe" -ArtImport -LogDirectory $logs -Arguments @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/import_mesh.py", '-unattended', '-AllowCommandletRendering', '-RenderOffscreen', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
New-Item -ItemType Directory -Force "$root/Content/Explorer" | Out-Null
foreach ($name in 'Seat', 'Mantle', 'Hood', 'Dye', 'Grain') {
    Copy-Item "$stage/Content/Explorer/$name.uasset" "$root/Content/Explorer"
}
