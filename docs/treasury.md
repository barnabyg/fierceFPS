# The treasury

Use the [Windows build prerequisites](../README.md#play-the-traversal-room). From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -TreasuryRoom
```

Walk between the red standards to the timber gate. Aim at it and press E. The gate should explain that you need the Namesake relic. Turn left and take the small silver-rimmed sun from the stone shrine with E. Press E again and check Tab. There should be one relic in your pack and none on the shrine. Close the pack with Esc, face the gate and press E. The ending should remain on screen when you press E or Tab again. Esc should now quit the game.

The fixture starts inside the treasury and closes the wall behind you. To connect it in the adventure, place the shared entrance portal and its encounter gate in the preceding room. Call `BuildTreasury(4400)` from the game mode. The room extends 10.5 m along +X from that threshold. Only the standalone fixture adds its own rear wall, spawn and exposure.

## Running-game checks

`pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Treasury -CaptureTreasury` repeats the walk and saves eye-level views under Saved/Screenshots/WindowsEditor. The controller scenario saw the missing-relic prompt, collected one copy despite repeated input, then left through the same gate. The ending blocked further movement and kept its quit instruction visible. The regular test leaves the process running long enough to write its report. In a separate run, injecting Esc on the ending requested a normal engine exit with status 0 before the report could be written.

![Processional aisle and shrine to the left of the gate](Treasury.png)

![Namesake on the shrine](Namesake.png)

![Completed adventure and quit instruction](Departure.png)

## Sources and rebuilding

The standards, shrine, Namesake, luminous inlay, layout and text are original project work with no separate redistribution licence. The [vault kit](architecture.md) and [supply finishes](inventory.md) retain their existing terms. The kit uses Poly Haven CC0 maps, which allow redistribution without mandatory credit. See those pages for individual artists and the [engine terms](../README.md#assets-and-rights) for Epic content including the font.

The assets are checked in. To rebuild them from the repository root with Blender 5.2 and Unreal's Python plugin, keep the existing kit and supply materials in place and run

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
blender -b --python-exit-code 1 -P Scripts/CarveTreasury.py
$ue = if ($env:UE_ROOT) { $env:UE_ROOT } else { 'C:/Program Files/Epic Games/UE_5.8' }
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportSupplies.py" -TreasuryAssets -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```
