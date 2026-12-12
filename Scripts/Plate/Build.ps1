#requires -Version 7.2
function Invoke-PlateBuild([string]$Character, [string]$Folder, [string]$Source) {
    if ($Folder -notmatch '^[A-Za-z]+/[A-Za-z]+$') { throw "Expected a character subfolder, got $Folder" }
    $ErrorActionPreference = 'Stop'
    $root = (Resolve-Path "$PSScriptRoot/../..").Path
    $ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
    $stage = "$root/Saved/$Character-$([guid]::NewGuid())"
    $logs = "$stage/Saved"
    $target = "$root/Content/$folder"
    $output = "$stage/Content/$folder"
    New-Item -ItemType Directory -Path $logs | Out-Null
    '{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
    . "$PSScriptRoot/../Checks.ps1"
    Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', $Source, '--', $logs)
    $manifest = Get-Content "$logs/materials.json" -Raw | ConvertFrom-Json -AsHashtable
    $manifest.folder = $folder
    $manifest | ConvertTo-Json -Depth 5 | Set-Content "$logs/materials.json"
    Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$PSScriptRoot/import_plate.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    )
    $packages = @($manifest.meshes) + @(foreach ($slot in $manifest.slots.GetEnumerator()) {
            "M_$($slot.Key)"
            foreach ($key in 'texture', 'normal', 'roughness') {
                if ($slot.Value[$key] -is [string]) { $slot.Value[$key] }
            }
        })
    foreach ($name in $packages) {
        if (!(Get-Item -LiteralPath "$output/$name.uasset").Length) { throw "$Character import missing $name" }
    }
    # Keep the old validated set beside the build logs while installing the new one.
    if (Test-Path -LiteralPath $target) { Move-Item -LiteralPath $target -Destination "$stage/Previous" }
    try {
        Move-Item -LiteralPath $output -Destination $target
    }
    catch {
        if (Test-Path -LiteralPath "$stage/Previous") { Move-Item -LiteralPath "$stage/Previous" -Destination $target }
        throw
    }
    Write-Output "$Character FBX files, maps and logs in $logs"
}
