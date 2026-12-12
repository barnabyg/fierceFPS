# The barrow keeper

See the [current keeper in motion and the character rebuild](keeper-review.md). The stills below document the earlier encounter.

Use the Windows, Unreal 5.9 and Visual Studio prerequisites in the [README](../README.md). From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Open the first gate with E. Match the [mural](puzzle.md) by turning the left stone once, the middle three times and the right once. Walk through the cistern and across the bridge. Stop just inside the burial arch. Eight stone effigies flank the aisle beneath a bronze eclipse. Turn your head to locate the keeper's breathing.

![The keeper at rest beneath the eclipse](keeper-Burial.jpg)

## Try the encounter

1. Step into the aisle. The mask rises and the keeper calls and glides towards you. Pass down one side and try the far gate. It stays shut and explains why. When the keeper raises its arms, stand in front once to see health fall by 20.
2. Retreat to the bridge landing. The keeper returns to its post. Go back for Sunbrand on the camp table. Press E to collect it, Tab to open the pack, select Sunbrand and press Enter to equip. Close the pack and press R to draw.
3. Return, face the mask and wait through the rising call. Right click as the hands start their downward sweep. A successful block spends stamina and preserves health. Aim at the chest, hold left until the power prompt and release. The mask should recoil and the hit should leave 45 health.
4. Retreat again. The same wounded keeper should fall on the next power hit. Listen for the descending call and the gate sliding up. Cross into the [treasury](treasury.md), return and cross again. The gate stays open.

For a [timing check](guard-cues.md), hold right mouse while the hands are still rising. Sunbrand drops and the sweep costs 20 health. Release and wait for the next call. A single right click when the hands turn down should show **Blocked** and cost 15 stamina.

![The keeper approaches](keeper-Pursuit.jpg)

![The mask brightens and both arms rise](keeper-Warning.jpg)

![A blocked sweep](keeper-Guard.jpg)

![The mask recoils after the first hit](keeper-Recoil.jpg)

![The keeper falls](keeper-Fall.jpg)

![Open route to the treasury](keeper-Released.jpg)

## Reuse and retry

Place one `AVaultKeeper` per encounter, with its origin 116 cm above the floor and the mask (local âˆ’X) facing the approach. Give it a clear, level aisle. Pursuit uses swept movement and a sight check at contact. It cannot plan a path around a maze. Assign a locked `AVaultDoor` to Gate before play. Edit Form on the instance or Blueprint to set the name, health, damage, speed, warning duration, light colour and voice pitch. The shared vitality component handles incoming hits. The keeper applies one impact at the end of each warning if the player is still visible, in front and in reach.

For the alternate encounter add `-FrostKeeper` to the Play command. The Form on `/Game/Keeper/BP_Frost` gives the same actor cold light, a higher voice, 65 health and 12 damage. Its first power hit leaves 20 health.

RetreatDistance measures the safe boundary from the home position towards the entrance. In the expanded adventure the keeper sleeps at x = 82 m and wakes beyond x = 76 m. The keeper approach checkpoint is at x = 75 m. Ordinary retreat preserves wounds. Retry restores the health recorded in each vitality component, then broadcasts its `OnCheckpointRestore(int32 RestoredHealth)` delegate. Encounters use that event to clear pending attacks and restore their resting or defeated presentation. The checkpoint separately restores the treasury gate.

## Verification

`HollowVault.Guardian` and `HollowVault.Keeper` exercise the ordinary and alternate routes through player input. Both check the gate prompt and collision, damage, return for supplies, blocking, health after retreat, victory and repeated passage. The shared commands in `VaultWalk.h` can also drive the solved approach and victory separately. Replay the eye-level views with `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Guardian -CaptureGuardian`. The originals go to Saved/Screenshots/WindowsEditor. The UE 5.8.3 capture run passed. The eclipse frames the whole silhouette on entry. At close range the antler tips leave the frame, while the bright mask, rising arms and recoil stay visible. Captures are silent. Check directional sound, movement and timing in Play.

## Assets and rights

The articulated mask, shroud, hands, effigies, eclipse, animation and four synthesised mono calls are original project work. No separate redistribution licence is granted. No external samples or new third-party artwork are used. Existing [vault](architecture.md), [puzzle](puzzle.md) and [supply](inventory.md) materials and the stone lift sound retain their documented sources, credits and terms. Engine terms are in the README.

Play uses the checked-in assets. See the [sound rebuild steps](camp.md#rebuild-just-the-sound-effects) to regenerate just the audio. To rebuild the effigies, eclipse and calls, use a disposable checkout, build the editor target first, then move Content/Keeper outside Content. Leave the two Blueprints and the Raiment folder intact in your main checkout. Copy back only the generated scenery and audio packages. From the root with Blender 5.2 and Python 3 on PATH and NumPy, SciPy and SoundFile installed, run

```powershell
blender -b --python-exit-code 1 -P Scripts/CarveKeeper.py
python Scripts/KeeperSounds.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportKeeper.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

### Edit the encounter in Unreal

From the project root run `pwsh -File ./Scripts/Game.ps1 Play -FrostKeeper` to build and preview the alternate encounter. Close the game and open HollowVault.uproject in Unreal. Under Content → Keeper open BP_Barrow (normal adventure) or BP_Frost. In Class Defaults adjust Adventure Placement, then expand Form and change Glow or Voice. Compile, save and repeat the preview. The keeper should appear at the new position with the chosen light or voice. Omit the switch for BP_Barrow.

These are data-only Actor Blueprints. The adventure builds its hall at runtime and spawns the selected Blueprint at its authored transform translated 44 m along X to the expanded burial hall, then supplies its gate. The checked-in Frost variant exercises different presentation and encounter values in both editor and cooked tests. Keep the placement near (3800, 0, 116) cm on the clear aisle. Movement, timing and checkpoint rules remain native.

For a separate hand-built level drag a keeper Blueprint into the level, use its level transform and assign Gate on the instance. A Blueprint subclass of VaultDoor can call Configure from its construction script with a panel mesh, lift distance in centimetres and nonempty lock message. The main adventure still uses its own generated gate.
