# The treasury and the well

From the repository root with the [Windows prerequisites](../README.md#play-on-windows), run this in PowerShell 7 to build, check and launch the focused treasury.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -TreasuryRoom -Launch
```

Walk between the standards towards the split bronze sun. Try **E** at the gate before taking the relic. It should direct you to the shrine. Turn left, aim at the small silver sun and press **E** twice. Check **Tab** for a single Namesake relic. Close the pack with **Esc**.

Press **E** to open the double gate. Watch the sun split and listen for two stops as the leaves settle. Step just past the sill, turn around and try to close the gate. It should reopen around you. Walk towards the lit stairs. You emerge on the road facing Hollowmere’s square.

At the well, check that you can move around, inspect your pack and walk away. Aim at the stone rim and press **E** on **Return the Namesake**. The families can read the names again. **E**, **Tab** and movement leave the ending in place. **Esc** quits.

## In the full adventure

Follow [either route](routes.md). The gate is a shortcut. You can also retrace your steps through the burial hall, the Bell Cistern and Runa’s camp. Leave the well alone to visit the shop or return to the barrow. Complete [the burial rite](belfry.md) before handing over the relic to hear how Runa finds Ivar’s name. Only the focused treasury fixture closes off the rest of the dungeon.

[Watch the paired gate open in the Windows game](treasury-gate.mp4). The clip is silent. Use the live game to hear the two pins and stops.

| Treasury | Homecoming |
| --- | --- |
| ![The split sun from the processional aisle](Treasury.png) | ![The well offers a choice](Homecoming.png) |
| ![The Namesake on the shrine](Namesake.png) | ![The standard ending](Departure.png) |

## Running-game checks

`HollowVault.Camp` visits the well empty-handed. `HollowVault.Treasury`, `RouteDirect` and `RouteChapel` check the lock, pickup, obstruction, return and standard ending. `Belfry` finishes after the rite. `RelicBelfry` uses the shortcut, defers the handover, returns through the barrow, retries at the Belfry with the relic, checks that retry reopened the gate and completes the restored ending.

For new captures, run the following from the root with FFmpeg on PATH. The clip goes to `Saved/Checks/Treasury.mp4`. The stills go to `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Treasury
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -CaptureTreasury
```

## Sources and rebuilding

The standards, shrine, Namesake, gate, synthesised sounds, layout and text are original project work. See the [vault kit](architecture.md), [supply finishes](inventory.md) and [engine terms](../README.md#assets-and-rights) for third-party sources.

The assets are checked in. To rebuild from the repository root with Blender 5.2, Python and Unreal’s Python plugin, keep the existing kit and supply materials in place and run

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
blender -b --python-exit-code 1 -P Scripts/CarveTreasury.py
blender -b --python-exit-code 1 -P Scripts/CarveHomeGate.py
python Scripts/OakSounds.py --treasury
$ue = & ./Scripts/Get-UnrealRoot.ps1
$editor = "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe"
$common = @("$pwd/HollowVault.uproject", '-EnablePlugins=PythonScriptPlugin', '-run=pythonscript', '-unattended', '-nullrhi', '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0')
& $editor @common "-script=$pwd/Scripts/ImportSupplies.py" -TreasuryAssets
& $editor @common "-script=$pwd/Scripts/ImportOak.py" -TreasuryGate
```
