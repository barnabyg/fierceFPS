#requires -Version 7.2
function Invoke-PlateBuild([string]$Character, [string]$Folder, [string]$Source) {
    # These are the meshes the actors actually load. A successful import of
    # every exported FBX alone would not detect a missing limb.
    $required = @{
        Sentinel = 'Boot', 'Cuff', 'Cuirass', 'Fist', 'Greave', 'Helm', 'Mantle', 'Sleeve', 'Thigh'
        Warden   = 'Bracer', 'Canopy', 'Carillon', 'Clapper', 'Hinge', 'Knuckles', 'Mourner', 'Pedestal'
        Crab     = 'Carapace', 'Carpus', 'Dactyl', 'GillBed', 'Merus', 'Pincer', 'Thumb'
        Keeper   = 'Crown', 'Cuff', 'Hand', 'Shroud', 'Sleeve', 'Train'
        InkMoth  = 'Body', 'Shadow', 'Wing'
        Wisp     = 'Heart', 'Root', 'Seed', 'Sepal'
        Hound    = 'Flank', 'Mask', 'Jaw', 'Tail', 'Foreleg', 'Haunch', 'Shank', 'Hock', 'Paw'
    }
    if (!$required.ContainsKey($Character)) { throw "Unknown creature $Character" }
    if (($Character -eq 'Hound' -and $Folder -ne 'Hound') -or ($Character -ne 'Hound' -and $Folder -notmatch '\A[A-Za-z]+/[A-Za-z]+\z')) { throw "Expected a character subfolder, got $Folder" }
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
    foreach ($name in $required[$Character]) {
        if ($manifest.meshes -cnotcontains $name) { throw "$Character export missing $name" }
    }
    $manifest.folder = $folder
    $manifest | ConvertTo-Json -Depth 5 | Set-Content "$logs/materials.json"
    Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$PSScriptRoot/import_plate.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    )
    $packages = @($manifest.meshes) + @(foreach ($slot in $manifest.slots.GetEnumerator()) {
            "M_$($slot.Key)"
            foreach ($key in 'texture', 'normal', 'roughness', 'metallic') {
                if ($slot.Value[$key] -is [string]) { $slot.Value[$key] }
            }
        })
    foreach ($name in $packages) {
        $package = "$output/$name.uasset"
        if (!(Test-Path -LiteralPath $package -PathType Leaf) -or !(Get-Item -LiteralPath $package).Length) {
            throw "$Character import missing $name"
        }
    }
    if ($Character -eq 'Hound') {
        # The new WAV is for audition only. Preserve the existing encounter sound.
        Copy-Item -LiteralPath "$target/ClawScrape.uasset" -Destination $output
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
