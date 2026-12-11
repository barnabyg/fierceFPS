# Building with the vault kit

Use the Windows prerequisites in the [README](../README.md). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -OpenVault
```

Walk straight through both thresholds with W. The smaller gallery ends at a solid wall. Return through the same opening, strafe behind the piers and walk both side aisles. Look closely at the floor joins and the carved sun above the opening. The stone should stay solid and the player should pass the pier bases without jumping. Ordinary Play starts with the onward gate closed. Play -TraversalRoom retains the original movement fixture.

## Placement

All pieces in Content/Vault use centimetres at unit scale. Local +X points onward, Y runs across the hall and Z=0 is the walking surface. Align pivots on the floor centreline.

| Piece | Placement |
| --- | --- |
| Bay0, Bay1 | Alternate these 350 cm lengths end to end. Each contains the floor, side masonry and barrel vault. Leave 662 cm to either side and 844 cm overhead for the shell. |
| Rib | Centre on an internal bay seam. Paired piers carry the transverse arch. Keep the narrow aisles outside their bases clear. |
| Portal | Centre on the shared seam between halls. The clear opening is 250 cm wide and 290 cm tall. Keep 106 cm clear on both faces for the relief. |
| Gate | Match the portal pivot. The iron-bound oak leaf rises vertically into the lintel. |
| EndWall | Centre across a terminal seam. Its inner face projects 35 cm into the room. |

BuildAntechamber in VaultGameMode.cpp demonstrates one entrance bay, four main bays and two gallery bays in the open fixture. Ordinary play uses four [puzzle chamber](puzzle.md) bays and a second shared portal at x=3000 cm. The second hall begins at x=1600 cm and shares the onward portal. Change the bay count and move the terminal wall by 350 cm per added bay. The static meshes use their visible triangles for collision. The smaller gallery exercises reuse and backtracking.

## Source and rights

The geometry, metal finishes and layout are original project work. No separate redistribution licence is granted for that work. The following [Poly Haven](https://polyhaven.com/license) texture sets are CC0. Attribution is optional and redistribution, modification and commercial use are permitted. The project includes 2K JPEG diffuse, DirectX normal and packed ambient occlusion, roughness and metallic maps as Unreal assets.

- Rob Tuytel supplied [Medieval Blocks 03](https://polyhaven.com/a/medieval_blocks_03) and [Medieval Wood](https://polyhaven.com/a/medieval_wood).
- Amal Kumar supplied [Monastery Stone Floor](https://polyhaven.com/a/monastery_stone_floor) and [Mossy Stone Wall](https://polyhaven.com/a/mossy_stone_wall).
- Dario Barresi photographed [Rock Face 03](https://polyhaven.com/a/rock_face_03) and Rico Cilliers processed it.

The checked-in assets are sufficient to play. To rebuild the original art in a separate checkout, use Blender 5.2 and the Python plugin shipped with UE 5.8.3. Begin with an empty Content/Vault directory. From the root run

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
foreach ($name in 'medieval_blocks_03','medieval_wood','monastery_stone_floor','mossy_stone_wall','rock_face_03') {
    $files = Invoke-RestMethod "https://api.polyhaven.com/files/$name"
    foreach ($map in 'Diffuse','nor_dx','arm') {
        $file = $files.$map.'2k'.jpg
        $path = "Saved/${name}_$map.jpg"
        Invoke-WebRequest $file.url -OutFile $path
        if ((Get-FileHash $path -Algorithm MD5).Hash -ne $file.md5) { throw "Checksum mismatch for $path" }
    }
}
blender -b -P Scripts/CarveVault.py
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportVault.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```


## Walkthrough evidence

The running-game test first failed in the traversal fixture at its low lintel. With the kit in place, the player walked through the opening, stopped at x=21.75 m against the memorial, returned and completed the perimeter at y=±5.45 m. Standing eye height stayed near 1.54 m. The first captures exposed overlapping jamb faces, discontinuous floor mapping, clipped highlights and nearly black aisles. The revised kit uses full-depth jambs and aligned paving. Lower exposure and local aisle fill preserve the relief.

These 1280 × 720 views show the architecture before camp dressing. Repeat with `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Architecture -CaptureArchitecture` and inspect Saved/Screenshots/WindowsEditor. The automated walk checks clearance along these routes. Close inspection in free play remains useful for other angles and transient artefacts.

![Entrance looking down the main aisle](architecture-Entrance.png)

![Sun seal and transverse piers](architecture-Camp.png)

![Side aisle behind the piers](architecture-EastAisle.png)

![Memorial through the shared threshold](architecture-Threshold.png)
