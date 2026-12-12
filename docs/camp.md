# The antechamber camp

Use the [Windows prerequisites](../README.md) and stereo headphones. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

## Hollowmere and the barrow

Follow the flagged road through the firs to the striped awnings. Walk around the well on the market side and return past the fire. The cottages with shuttered windows are scenery. Look for the shop sign and the bronze sun over the steps. See the [village walkthrough and packaged measurements](hollowmere.md).

Press Tab at the village approach. You should have 10 marks. Close the pack and walk straight between the fire and the well. [Halvar’s shop](shop.md) is on the left under the PROVISIONS sign. You can buy supplies now or return with salvage later. Follow the road under the sun emblem and down the stone steps. Runa waits by the fire on your left. Her table supplies are free.

For a round trip, take Sunbrand and solve the [mural](puzzle.md). Defeat the hound and take the salvaged ferry fitting from the table just beyond the seal. Retrace your steps past Runa and climb the stairs to the square. Check the pack for the fitting and the same balance. Go back down. The gate and seal should still be open, the hound should stay down and the table should have no second fitting. You can also make this trip carrying the Namesake. Visiting the square keeps the run and your latest checkpoint active.

## Runa’s camp

Walk through the arch. Look across the blue shaft of light and follow the crackle to the left. Approach the stone ring, turn in place, then walk towards the sun emblem and return. Check that embers rise, shadows move gently, the path stays legible and the crackle changes sides when you turn. Listen for air above the right aisle and occasional distant impacts towards the gallery.

Walk with W, sprint with left Shift and crouch with left Ctrl. Listen for alternating boots, quicker and louder at a sprint and softer in a crouch. Jump with Space or push against a wall. No new steps should start while airborne or blocked. Approach the sun gate. Look for iron straps, hinge pins and a bronze ring pull before the prompt appears. Press E once. The oak leaf should swing away from you with a creak and a knock at the stop. Step just through the doorway and look back. Press E again to close it. If you stand in its path the leaf should reverse without moving you. Step clear, aim at the open leaf and try again. You can reopen it from either side. See the [first-person recording and switch check](interactions.md).

## Review evidence

The running-game test originally walked through the planned fire to y = −2.63 m. It now stops at the ring near y = −1.13 m and continues towards the door after backing away. The first rendered pass had an almost solid white flame and regular pale logs. The revised pass uses a narrower bright core, broken flame edges, split dark timber and less intense light. Responsive antialiasing on the small moving particles reduces trails. Both landmarks remained readable in sampled views along the walk.

These views isolate the atmosphere work before the separate explorer and supplies additions.

![Entrance and cool light crossing the aisle](camp-Arrival.png)
![Fire, split wood and camp gear](camp-Hearth.png)
![Lantern and gate](camp-Exit.png)

[Listen to the stereo walkthrough](camp-walk.wav). The first walk starts at 2 s. The 48 kHz master mix measured −36.1 dBFS RMS from 2–5 s, down from −32.3 dBFS on the previous run. These readings include the room and fire. Above 1.8 kHz the left channel led by about 20 dB at 15.6–16.9 s. After turning around, the right led by about 16 dB at 17.6–18.9 s.

To repeat with graphics and audio output available, run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Camp -CaptureCamp`. This plays audio even when the window lacks focus. Inspect named views and moving samples under Saved/Screenshots/WindowsEditor and CampWalk.wav under Saved/BouncedWavFiles. Ordinary automated runs use fixed time and check movement silently. Capture runs use real time to keep audio aligned. Frame sampling can miss transient artefacts. Judge motion, sound balance and the visual target in free play.

The Camp walk includes the approach, square, barrow and climb back out. Use the named Hollowmere, Square, Barrow, Descent, Climb and Home views to compare lighting on the way in and out. The packaged review separates the outdoor walk, descent and climb in Saved/Checks/FrameTimes.csv. From the repository root use

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -ReviewVault -NoPlay
```

## Sources and rights

The following assets are [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Modification, commercial use and redistribution are permitted. Credit is optional.

- Sebastian Platen made [Stone Fire Pit](https://polyhaven.com/a/stone_fire_pit).
- James Ray Cock made [Wooden Lantern 01](https://polyhaven.com/a/wooden_lantern_01), [Wooden Bucket 01](https://polyhaven.com/a/wooden_bucket_01) and [Wooden Crate 01](https://polyhaven.com/a/wooden_crate_01).
- Kless Gyzen made [Rock Moss Set 01](https://polyhaven.com/a/rock_moss_set_01). Three stones appear at varied scales.
- Dimitrios Savva made [Pine Bark](https://polyhaven.com/a/pine_bark), darkened here for the logs.
- PagDev recorded [Fireplace Sound loop](https://opengameart.org/content/fireplace-sound-loop), mixed down to mono for spatial playback.
- Fantozzi recorded [Fantozzi’s Footsteps](https://opengameart.org/content/fantozzis-footsteps-grasssand-stone), uploaded by qubodup. The six stone takes supply the left and right sole contacts.
- GboxMikeFozzy recorded [Footsteps](https://opengameart.org/content/footsteps-0). Takes 03, 04 and 06 supply the heel strikes. Both layers are filtered, retimed and mixed with short room reflections.

The split log geometry, flame shader, particle motion, lighting and synthesised room sounds are project work with no separate redistribution licence. Epic’s Plane and Sphere are referenced from the installed engine under the [engine terms](../README.md#assets-and-rights). Do not redistribute those engine assets separately.

## Rebuild just the sound effects

The game uses the checked-in assets. To regenerate the six steps, four combat effects, four Keeper calls and two stone sounds, copy Scripts into a blank Unreal 5.9 content-only project. From that project root, use PowerShell 7 and a Python 3.12 environment with NumPy 2.2.6, SciPy 1.15.3 and SoundFile 0.13.1.

```powershell
pwsh -File ./Scripts/FetchSteps.ps1
python Scripts/StepSounds.py
python Scripts/CombatSounds.py
python Scripts/StoneSounds.py
python Scripts/KeeperSounds.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
$project = (Get-Item *.uproject).FullName
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" $project -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportSounds.py" -unattended -nullrhi
```

Audition the WAVs in Saved. Copy the generated sound assets from Content/Camp, Content/Supplies, Content/Puzzle and Content/Keeper into the matching game folders.

## Optional art rebuild

Playing needs only the checked-in assets. For authoring, copy Scripts into a blank Unreal 5.9 content-only project with no Content/Camp directory. Use Blender 5.2 and a Python 3.12 environment with NumPy, SciPy and SoundFile. From that staging project root run

```powershell
pwsh -File ./Scripts/FetchCamp.ps1
blender -b -P Scripts/ShapeCamp.py
python Scripts/CampSounds.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
$project = (Get-Item *.uproject).FullName
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" $project -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportCamp.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

Review the generated Content/Camp assets before copying them into the game at the same path.
