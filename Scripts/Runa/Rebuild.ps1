#requires -Version 7.2
param([ValidateSet('All', 'Outfit', 'Head', 'Hands')][string]$Part = 'All')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
$stage = "$root/Saved/Runa-$([guid]::NewGuid())"
$logs = "$stage/Saved"
$parts = 'Outfit', 'Head', 'Hands' | Where-Object { $Part -eq 'All' -or $Part -eq $_ }
New-Item -ItemType Directory -Path $logs, "$stage/Content/Runa/Outfit" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
. "$PSScriptRoot/../Checks.ps1"
$rig = "$root/Content/Runa/Outfit/Outfit_Skeleton.uasset"
if (Test-Path $rig) {
    Copy-Item $rig "$stage/Content/Runa/Outfit"
}
Copy-Item "$PSScriptRoot/hm08/*.png" $logs
Invoke-Step -Name Export -Exe (Get-Command blender).Source -ArtImport -Arguments (@('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/export.py", '--', $logs) + $parts)
Invoke-Step -Name Import -Exe "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" -ArtImport -Arguments @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/import_runa.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
if (!(Test-Path "$stage/Content/Runa/Outfit/Outfit_Skeleton.uasset")) { throw "Missing shared skeleton" }
foreach ($name in $parts) {
    if (!(Test-Path "$stage/Content/Runa/$name/$name.uasset")) { throw "Import failed for $name" }
    New-Item -ItemType Directory -Force "$root/Content/Runa/$name" | Out-Null
    foreach ($file in Get-ChildItem "$stage/Content/Runa/$name/*.uasset") {
        if ($file.Name -eq 'Outfit_Skeleton.uasset' -and (Test-Path $rig)) { continue }
        Copy-Item $file.FullName "$root/Content/Runa/$name"
    }
}
Write-Output "Blender project and import logs in $logs"
