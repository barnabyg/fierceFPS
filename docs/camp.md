# The antechamber camp

Use the [Windows prerequisites](../README.md) and stereo headphones. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Walk through the arch. Look across the blue shaft of light and follow the crackle to the left. Approach the stone ring, turn in place, then walk towards the sun emblem and return. Check that embers rise, shadows move gently, the path stays legible and the crackle changes sides when you turn. Listen for air above the right aisle and occasional distant impacts towards the gallery. Walk, sprint, crouch, jump and push against a wall. Steps should follow ground travel and stop when blocked or airborne.

## Review evidence

The running-game test originally walked through the planned fire to y = −2.63 m. It now stops at the ring near y = −1.13 m and continues towards the door after backing away. The first rendered pass had an almost solid white flame and regular pale logs. The revised pass uses a narrower bright core, broken flame edges, split dark timber and less intense light. Responsive antialiasing on the small moving particles reduces trails. Both landmarks remained readable in sampled views along the walk.

These views isolate the atmosphere work before the separate explorer and supplies additions.

![Entrance and cool light crossing the aisle](camp-Arrival.png)
![Fire, split wood and camp gear](camp-Hearth.png)
![Lantern and gate](camp-Exit.png)

[Listen to the stereo walkthrough](camp-walk.wav). In the 48 kHz master recording, I measured the mix above 1.8 kHz during stationary intervals to emphasise crackle. The left channel rose from about −70 dBFS at the entrance to −49 beside the fire. Near the gate the channels were almost level. On returning, the left led by 9.5 dB at 15.6–16.9 s. After turning around, the right led by 12.4 dB at 17.6–18.9 s. These measurements include other sounds.

To repeat with graphics and audio output available, run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Camp -CaptureCamp`. This plays audio even when the window lacks focus. Inspect named views and moving samples under Saved/Screenshots/WindowsEditor and CampWalk.wav under Saved/BouncedWavFiles. Ordinary automated runs use fixed time and check movement silently. Capture runs use real time to keep audio aligned. Frame sampling can miss transient artefacts. Judge motion, sound balance and the visual target in free play.

## Sources and rights

The following assets are [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Modification, commercial use and redistribution are permitted. Credit is optional.

- Sebastian Platen made [Stone Fire Pit](https://polyhaven.com/a/stone_fire_pit).
- James Ray Cock made [Wooden Lantern 01](https://polyhaven.com/a/wooden_lantern_01), [Wooden Bucket 01](https://polyhaven.com/a/wooden_bucket_01) and [Wooden Crate 01](https://polyhaven.com/a/wooden_crate_01).
- Kless Gyzen made [Rock Moss Set 01](https://polyhaven.com/a/rock_moss_set_01). Three stones appear at varied scales.
- Dimitrios Savva made [Pine Bark](https://polyhaven.com/a/pine_bark), darkened here for the logs.
- PagDev recorded [Fireplace Sound loop](https://opengameart.org/content/fireplace-sound-loop), mixed down to mono for spatial playback.

The split log geometry, flame shader, particle motion, lighting, synthesised footfalls and room sounds are project work with no separate redistribution licence. Epic’s Plane and Sphere are referenced from the installed engine under the [engine terms](../README.md#assets-and-rights). Do not redistribute those engine assets separately.

## Optional art rebuild

Playing needs only the checked-in assets. For authoring, copy Scripts into a blank Unreal 5.8.3 content-only project with no Content/Camp directory. Use Blender 5.2 and a Python 3.12 environment with NumPy, SciPy and SoundFile. From that staging project root run

```powershell
pwsh -File ./Scripts/FetchCamp.ps1
blender -b -P Scripts/ShapeCamp.py
python Scripts/CampSounds.py
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
$project = (Get-Item *.uproject).FullName
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" $project -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportCamp.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

Review the generated Content/Camp assets before copying them into the game at the same path.
