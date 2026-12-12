#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
$stage = "$root/Saved/Hound-$([guid]::NewGuid())"
$logs = "$stage/Saved"
$content = "$root/Content/Hound"
$output = "$stage/Content/Hound"
New-Item -ItemType Directory -Path $logs, $output | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
. "$PSScriptRoot/Checks.ps1"
Invoke-Step Export (Get-Command blender).Source @(
    '-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/CarveHound.py", '--', $logs
)
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/Plate/import_plate.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
# Keep the checked-in sound. The new WAV beside the FBX files is for audition only.
$expected = @('Flank', 'Mask', 'Jaw', 'Tail', 'Foreleg', 'Haunch', 'Shank', 'Hock', 'Paw')
$expected += Get-ChildItem "$logs/*.png" | Select-Object -ExpandProperty BaseName
$expected += (Get-Content "$logs/materials.json" -Raw | ConvertFrom-Json -AsHashtable).slots.Keys | ForEach-Object { "M_$_" }
foreach ($name in $expected) {
    if (!(Test-Path "$output/$name.uasset" -PathType Leaf) -or !(Get-Item "$output/$name.uasset").Length) {
        throw "Missing hound asset $name"
    }
}
Copy-Item -LiteralPath "$content/ClawScrape.uasset" -Destination $output
$backup = "$stage/Previous"
foreach ($dir in $content, $output, $backup) {
    if (![IO.Path]::GetFullPath($dir).StartsWith("$root\", [StringComparison]::OrdinalIgnoreCase)) {
        throw "Unexpected hound directory $dir"
    }
}
Move-Item -LiteralPath $content -Destination $backup
try { Move-Item -LiteralPath $output -Destination $content }
catch {
    Move-Item -LiteralPath $backup -Destination $content
    throw
}
Write-Output "Hound export and logs in $logs"
