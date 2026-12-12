#requires -Version 7.2
[CmdletBinding()]
param(
    [Parameter(Mandatory)][ValidatePattern('\A[A-Za-z][A-Za-z0-9]*\z')][string]$Character,
    [ValidateSet('All', 'Outfit', 'Head', 'Hands', 'Presentation')][string]$Part = 'All'
)
$ErrorActionPreference = 'Stop'
if (!(Test-Path -LiteralPath "$PSScriptRoot/$Character.json" -PathType Leaf)) { throw "Unknown character $Character" }
$Character = (Get-ChildItem -LiteralPath $PSScriptRoot -Filter "$Character.json" -File).BaseName
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$format = & "$PSScriptRoot/../Get-ClangFormat.ps1"
$ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
$stage = "$root/Saved/$Character-$([guid]::NewGuid())"
$logs = "$stage/Saved"
$content = "$root/Content/$Character"
$output = "$stage/Content/$Character"
$parts = @('Outfit', 'Head', 'Hands' | Where-Object { $Part -eq 'All' -or $Part -eq $_ })
New-Item -ItemType Directory -Path $logs, "$output/Outfit" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
. "$PSScriptRoot/../Checks.ps1"
$rig = 'Outfit/Outfit_Skeleton.uasset'
if ($Part -ne 'All') {
    if (!(Test-Path "$content/$rig")) { throw "Build all of $Character before rebuilding $Part" }
    Copy-Item "$content/$rig" "$output/Outfit"
}
Copy-Item "$PSScriptRoot/hm08/*.png" $logs
try {
    Invoke-Step -Name Export -Exe (Get-Command blender).Source -Arguments (@('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/export.py", '--', $logs, $Character) + $parts)
}
catch {
    $reason = Select-String -Path "$logs/Export.txt" -Pattern '^\w+(Error|Exception): ' | Select-Object -Last 1
    throw "$Character export failed. $($reason.Line) $_"
}
$header = "$logs/$Character.h"
Invoke-Step Format $format @('--Werror', '-i', $header)
if ($parts.Count) {
    Invoke-Step -Name Import -Exe "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" -Arguments @(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$PSScriptRoot/import_human.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    )

    # Check the entire set before touching Content. The staging project is fresh,
    # so a missing package cannot be hidden by an earlier export.
    $manifest = Get-Content "$logs/materials.json" -Raw | ConvertFrom-Json -AsHashtable
    $packages = @(foreach ($name in $parts) {
            "$name/$name.uasset"
            foreach ($slot in $manifest.parts[$name].GetEnumerator()) {
                "$name/M_$($slot.Key).uasset"
                foreach ($key in 'texture', 'normal', 'roughness', 'metallic') {
                    $texture = $slot.Value[$key]
                    if ($texture -is [string]) { "$name/$texture.uasset" }
                }
            }
        })
    if ($Part -eq 'All') { $packages += $rig }
    foreach ($path in $packages) {
        if (!(Test-Path "$output/$path" -PathType Leaf) -or !(Get-Item "$output/$path").Length) {
            throw "$Character import missing $path"
        }
    }
}
# The selected folders are generated as a unit. Keep the old set in
# staging for recovery and remove obsolete material slots on a style change.
$backup = "$stage/Previous"
New-Item -ItemType Directory -Force $content, $backup | Out-Null
$files = @{
    "$root/Source/HollowVault/Presentation/$Character.h" = $header
    "$PSScriptRoot/Fitted/$Character.json"               = "$logs/$Character.json"
}
foreach ($name in $parts) { $files["$content/$name"] = "$output/$name" }
$replaced = @()
try {
    foreach ($target in $files.Keys) {
        foreach ($folder in $target, $files[$target], $backup) {
            if (![IO.Path]::GetFullPath($folder).StartsWith("$root\", [StringComparison]::OrdinalIgnoreCase)) {
                throw "Unexpected generated directory $folder"
            }
        }
        if (Test-Path -LiteralPath $target) {
            Move-Item -LiteralPath $target -Destination $backup
        }
        $replaced += $target
        Move-Item -LiteralPath $files[$target] -Destination $target
    }
}
catch {
    foreach ($target in $replaced) {
        $name = Split-Path $target -Leaf
        if (Test-Path -LiteralPath $target) {
            Move-Item -LiteralPath $target -Destination $files[$target]
        }
        if (Test-Path -LiteralPath "$backup/$name") {
            Move-Item -LiteralPath "$backup/$name" -Destination $target
        }
    }
    throw
}
Write-Output "$Character Blender project and import logs in $logs"
