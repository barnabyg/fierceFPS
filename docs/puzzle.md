# The turning stones

From the repository root with the [Windows prerequisites](../README.md#play-on-windows), run this in PowerShell 7 to build, check and launch the game.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Puzzle -Launch
```

Follow the path from Hollowmere to the barrow. Walk past Runa’s fire and press **E** at the wooden gate. Look up as you enter. The three panels above the seal show the marks in the same order as the pillars. Each amber pointer identifies the active face. Runa and the field journal offer hints, but you can solve the puzzle without either.

![Three panels and three amber pointers seen from the chamber entrance](Chamber.png)

## Manual check and solution

Centre a mark beneath its pointer and press **E**. The drum should scrape through one quarter turn. A second press while it moves should have no effect. Keep turning to cycle back to the first mark. Leave one mark wrong, walk around the row and find the recessed stone ferry between the two upright guides. Try **E** twice and walk against it. The seal should stay shut and the prompt should direct you to the mural.

![The last drum from directly in front of its pointer](TurningStone.png)

![The carved ferry and the ascending cuts on the stone guides](StoneSeal.png)

Match **pine, sun, waves**, from left to right. From a fresh start, turn the left stone once, the middle three times and the right once. As the last drum settles, look between the guides. The slab should rise through falling dust with a low rumble and a single heavy stop. Walk through and return. The stones should stay fixed. Pressing **E** from either side should leave the route clear.

Cross into the Bell Cistern, then let the hound defeat you. Press **Enter** to retry, turn around and walk back to camp. You should still see a clear passage. You can cross it again without solving the puzzle or earning the award twice.

[Watch the approach and lift in the Windows game](seal.mp4). The clip is silent. Check the sound in the live game.

![The rising seal exposes the cistern floor before the top of the passage](Lifting.png)

## Verification

`HollowVault.Puzzle` cycles a drum, tries a wrong arrangement, checks the lock and collision, repeats the final input and checks the view underneath the moving slab. It crosses twice, returns within reach of the journal and checks the award. `HollowVault.Checkpoints` retries from the Bell Cistern, tries the raised gate and a solved drum and crosses again.

To regenerate the editor stills and packaged clip, put FFmpeg on PATH and run these from the root. The outputs are in `Saved/Screenshots/WindowsEditor` and `Saved/Checks/Seal.mp4`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Puzzle -CapturePuzzle
pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Seal
```

## Art and sound sources

The triptych, drums, stands, carved ferry, enamel finishes and synthesised mono sounds are original project work. No external samples, fonts or images were added. No separate redistribution licence is granted for original work. The chamber reuses the [vault materials](architecture.md) under their existing terms. The dust geometry references Epic’s BasicShapes sphere under the engine terms in the README.

The checked-in assets suffice for play. See the [sound rebuild steps](camp.md#rebuild-just-the-sound-effects) for audio alone. To rebuild just the fixed mural and moving seal, leave the existing kit and puzzle materials in place. Build the editor target with the test command above, then run these from the root with Blender 5.2 and Unreal’s Python plugin.

```powershell
blender -b --python-exit-code 1 -P Scripts/CarvePuzzle.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportPuzzle.py" -MuralSeal -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

For a full puzzle rebuild, use a separate checkout. Move `Content/Puzzle` outside Content before import. Run `python Scripts/StoneSounds.py` with NumPy, SciPy and SoundFile installed, then run the commands above without `-MuralSeal`. Restore the unrelated shop and gate assets from that directory before playing.
