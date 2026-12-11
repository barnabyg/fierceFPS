# The turning stones

Use the Windows, Unreal and Visual Studio prerequisites in the [README](../README.md). From the repository root in PowerShell 7, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Walk past Runa and press E at the wooden gate. Stop just inside and look up. The three panels above the stone seal show the marks in the same order as the pillars. Each amber pointer identifies the active face. Runa and the field journal offer hints, but you can solve the puzzle without either.

![The three panels as seen from the chamber entrance](Chamber.png)

## Manual check and solution

Face the mural. Approach a pillar, centre the mark and press E. Its drum should scrape through one quarter turn. A second press while it moves should have no effect. Keep turning to cycle back to the first mark. Leave one mark wrong, walk around the row and check that the seal blocks you and explains the lock.

Match **pine, sun, waves**, from left to right. From a fresh start, turn the left stone once, the middle three times and the right once. The last turn should release the seal automatically. Listen for a longer grind and a thud, watch the dust fall and walk through. Return to camp for missed supplies and come back. The stones should stay fixed and the passage should remain clear for the session.

![A marked drum at interaction distance](TurningStone.png)

![The seal rising through falling dust](Lifting.png)

## Verification

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Puzzle -CapturePuzzle` to replay the route and regenerate the views under Saved/Screenshots/WindowsEditor. The running-game check uses movement and interaction input, the visible prompts and the player's eye position. It cycles a drum, checks a wrong arrangement against collision, solves the mural, crosses the threshold, returns within reach of the journal and crosses again. The UE 5.8.3 capture run passed all of these checks. The views above show the weathered inlays, the interaction prompt and dust at the moving seal. The capture run is silent. Check sound and the feel of the motion in Play.

## Art and sound sources

The triptych, drums, stands, seal, enamel finishes and synthesised mono sounds are original project work. No external samples, fonts or images were added. No separate redistribution licence is granted for original work. The chamber reuses the [vault materials](architecture.md) under their existing terms. The dust geometry references Epic's BasicShapes sphere under the engine terms in the README.

The checked-in assets suffice for play. See the [sound rebuild steps](camp.md#rebuild-just-the-sound-effects) for audio alone. To rebuild the full chamber, use a separate checkout, build the editor target through the test command above and move Content/Puzzle outside Content before importing. Run the following from the root with Blender 5.2 and Python 3 on PATH, with NumPy, SciPy and SoundFile installed. The import uses Unreal's bundled Python plugin. VaultCuts.py contains the shared centimetre-scale carving and UV helpers.

```powershell
blender -b --python-exit-code 1 -P Scripts/CarvePuzzle.py
python Scripts/StoneSounds.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportPuzzle.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```
