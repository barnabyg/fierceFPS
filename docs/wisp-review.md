# Root wisp in the chapel and on the bridge

[Watch nine seconds on the stairs](wisp-review/Wisp.mp4) · [Compare the previous encounter](cast-baseline/Wisp.mp4)

## Play the chapel

With the [Windows game prerequisites](../README.md#play-on-windows), Unreal Engine 5.9 and PowerShell 7.2+, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ChapelRoom
```

Draw Sunbrand with **R** and look up the stair on the left. Listen for the glass call as the curved tips spread and the centre swells. Move behind a pillar to stop the blue seed. Sidestep the next one in the open and climb while the calyx folds in. Aim at the heart, hold left mouse and release for a power cut. Look for 25 XP in the pack with **Tab**. Continue to the [shrine and door](chapel.md).

## Compare the warning and flight

| Earlier chapel | New chapel |
| --- | --- |
| ![Pale spikes against the doorway](cast-baseline/Wisp.jpg) | ![Curled tips spread around the charged heart](wisp-review/Charge.jpg) |
| ![A white spot passes left](cast-baseline/WispSeed.jpg) | ![Blue seed passing the stair while the cup closes](WispFlight.jpg) |

Both takes use the [guide settings and stair cameras](cast-guide.md#match-the-camera) in Win64 Development Editor gameplay with D3D12, Epic, 100% screen percentage, 1280 × 720, 90° field of view and the existing room lights. Compare #68 with `442c723` plus #83 at frames 112 and 256. The clip keeps the HUD and 270 consecutive samples at 30 fps from fixed 60 Hz gameplay.

* **Calyx and contact.** The curled tips now stand out against the doorway. Five branches open on the same collar while the aerial roots twist underneath. One branch crosses the centre as the cup turns. The lit ribs remain visible on both sides.
* **Charge and recovery.** The heart grows as the cup opens. At release the local light drops and the tips slowly close around the smaller heart. The first pass lost the seed’s ribs in a near-white patch on approach. Reducing emission separates the blue centre from the bright spiral. One shot lands a direct hit. The next passes left when the player sidesteps. The pillar edge and health readout stay clear.

| From the overlook | Descending onto the bridge |
| --- | --- |
| ![A blue spiral above the player’s shield rim on the left](wisp-review/Overlook.jpg) | ![Curled branches stand out against the dark pier](wisp-review/Bridge.jpg) |

**Bridge.** From the overlook, the blue spiral separates from the pale heart even as they overlap at release. On approach, the tips catch small warm highlights against the dark wall. A narrow pool of light reaches the parapet. The player’s sword cuts across the sentinel but the wisp’s glow leaves the nearby armour and distant keeper distinct.

**Play checks.** Chapel covers retry, pillar cover, a direct hit, a sidestep, defeat, 25 XP, the shrine and the way out. RouteChapel meets the wisp in the chapel and again before the bridge sentinel. The same target sphere of radius 33 cm, release timing, shot path, sweep, damage, reward and sounds remain in use. The silent clips check visual timing only.

To repeat these player-control scenarios, run each line separately from the root. The first needs FFmpeg with libx264 on PATH and writes `Saved/Checks/Wisp.mp4`. The second saves `Overlook.png` and `BridgeWisp.png` under `Saved/Screenshots/WindowsEditor`. The latter records the first approach within 245 cm.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Wisp
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.RouteChapel -CaptureRoutes
```

## Rebuild the wisp

Close the editor and game, put Blender 5.2.2 on PATH and run this from the repository root.

```powershell
pwsh -File ./Scripts/Wisp/Rebuild.ps1
```

Edit [Wisp.py](../Scripts/Wisp/Wisp.py) in centimetres. Keep the sepal pivot at the collar, 19 cm below the heart, and the seed pointing along local +Z for the [in-game pose](../Source/HollowVault/VaultWisp.cpp). The [foundry](../Scripts/Plate/metalwork.py) supplies lofts, domes, vertex shading and FBX export. The [human texture tools](../Scripts/Humans/textures.py) supply seamless noise and map output. The ridged curls, waxy bark, bands of luminous sap and flight shape are original project art with no third-party assets or extra redistribution terms.

The [staged import](../Scripts/Plate/Build.ps1) checks bounds, material bindings and packages before replacing only `Content/Supplies/Wisp`. Find the previous set under `Saved/Wisp-<id>/Previous`. The checked-in assets run without Blender. The apse roots and glass call remain in [CarveRootChapel.py](../Scripts/CarveRootChapel.py).

The work took about 12 minutes elapsed, including two staged imports, two Chapel runs and a RouteChapel run. Hands-on time was not measured separately. The main iteration was tuning bright surfaces against the doorway and the dark stair.
