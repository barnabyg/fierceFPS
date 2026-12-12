# The Silt Crab

[Watch the warning, snap and recovery](crab/Crab.mp4) · [Original Crossing walk](cast-baseline/Crab.mp4)

For a [timed block](guard-cues.md#last-crossing), wait through both knocks and the raised claw. Right click as the ivory tips start forward. Holding from the top of the lift costs 16 health. A catch spends 15 stamina with Sunbrand alone. The recorded art comparison below predates the change to the forward sweep.

## Visit the intake

With PowerShell 7.2+, Unreal 5.9 and the [Windows build prerequisites](../README.md#play-on-windows), run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take Sunbrand with **E**, draw with **R** and follow the [Tollhouse walk](tollhouse.md) from the fire to the Flooded Lock. Read the marks. Approach the intake, let the crab snap, then step back to the marks. Watch it turn and scuttle after you. Its feet should ease into the first step and settle on the bank as it raises its claw. Retreat through the doorway and check that it returns to its post.
2. Approach again and cut the front with the left mouse button. Check for **Shell held**. Listen for two taps and watch the ivory pincer open. Step diagonally left past it with **W+A**, then turn right. The pincer should close along the original line. The shell lifts after a miss. Aim down at the amber folds under the brass strip, strike the flank and check the hit and remaining health.
3. Finish the crab, pass its body and use the intake wheel before the outfall wheel. The lower towpath should open. Cross to the wreck and check that you can still talk to Tor and collect the roll at the bow.

## Compare in play

| Original | Rebuilt |
| --- | --- |
| ![Old frontal guard under the windlass](crab/BeforeGuard.jpg) | ![Lowered pair of pincers flanking the brass strip](crab/Guard.jpg) |
| ![Original pincer before the dodge](crab/BeforeRaised.jpg) | ![Open ivory pincer above the wet shell](crab/Raised.jpg) |
| ![Old extended pincer in the dodge](crab/BeforeSnap.jpg) | ![Articulated wrist sweeping down](crab/Snap.jpg) |
| ![Small bright slits under the old shell](crab/BeforeGills.jpg) | ![Separate amber folds under the brass rim](crab/Gills.jpg) |

These are frames 0, 37, 52 and 64 of the standalone Crab walk. On 12 December 2026 we used Win64 Development Editor gameplay, the unaltered Flooded Lock lights and the [guide settings](cast-guide.md#repeat-a-view) at 1280 × 720, Epic, D3D12 SM5, horizontal field of view 90°. The position, angles and field of view in the camera logs match for all 122 frames.

**Guard and warning.** Read the brass edge between the claws before closing the distance. In the raised pose the ivory fingers separate against the stone and the inner edges carry blunt teeth. Across the shell, highlights break at the overlapping plates. The first pass came out pale cyan with nearly white gills. Linear vertex colours, a darker green swatch and less amber emission restored the contrast.

**Snap and recovery.** Around 1.7 s follow the orange joint from the raised claw into the forward sweep. The player's blade briefly crosses the end of the closing pincer. The wrist stays on the arm and the shell rises over the amber folds. The near knees flex above four planted ivory tips. The first dodge looked away during the snap. Stopping early kept the attack in view but hid several gills behind the player's hand. The standalone camera now turns during the step and continues to the flank. The [Crossing route](cast-guide.md#encounters), Ferry and the performance walk keep their original inputs.

For the new take put FFmpeg with libx264 on PATH and run `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Crab` from the root. The silent, uncut `Saved/Checks/Crab.mp4` contains 122 samples at 30 fps from 60 Hz simulation. Both recordings use revision `56c4dab` and the same camera controls. The right column adds the #81 artwork and animation. To repeat the left column, export `Config`, `Content`, `Source`, `Scripts` and `HollowVault.uproject` from that revision into a separate directory. Apply only the #81 test changes to `CrabTest.cpp`, `FerryTest.cpp` and `VaultWalk.h` in `Source/HollowVault`. Run the same capture command there.

**Player checks.** The Crab walk includes two standing hits, pursuit, retreat, return, a deflected frontal cut, an unharmed dodge, a damaging flank cut and defeat. Ferry tests the lock, towpath, wreck, freight hatch and a second crossing after a checkpoint retry. Both use the existing player controls. The hit box, direction test, 16 damage, 25 XP and sounds remain unchanged.

## Rebuild one animal

The [Unreal assets](../Content/Crab/Silt) are ready for packaging. To edit, close Unreal and add Blender 5.2.2 to PATH alongside the game prerequisites. From the root, run

```powershell
pwsh -File ./Scripts/RebuildCrab.ps1
```

- Edit [Crab.py](../Scripts/Plate/Crab.py) in centimetres with +X forward and +Z up. The swept dorsal plates, hooked side spines, hooded eyes, pleated abdomen and hinged inner finger belong to this animal. The [plate workshop](../Scripts/Plate/metalwork.py) supplies closed profiles, domes, rivets and the [human brass swatch](../Scripts/Humans/surfaces.py). Here the rim uses a 24 cm repeat. A separate 34 cm shell swatch varies colour, normal and roughness together beneath the pale speckling. Ivory takes finer striations. Vertex colours use the hound’s linear FBX convention.
- Match the 40 cm link spans, thumb socket and toe height to [the pose](../Source/HollowVault/VaultSiltCrab.cpp). The shoulder and wrist centres define each arm. Opposite sets of four legs alternate over 44 cm of travel. Foot travel, lift and body sway ease in and out over 125 ms. The knees move as the body lunges over stationary toes. Contact assumes a level bank. It does not trace individual stones. A miss opens the skirt above the gills and eases it down over the existing 2.3 s recovery. On defeat the body sinks and the legs fold.
- The [shared build](../Scripts/Plate/Build.ps1) stages a fresh Unreal project at `Saved/Crab-<id>`, validates imported meshes and finishes, then replaces only `Content/Crab/Silt`. It keeps the previous set in that stage’s `Previous` directory. Regeneration replaces edits made directly in these packages. The [earlier generator](../Scripts/CarveCrab.py) retains the lock, wreck and sound sources. The geometry, swatches and synthesized sounds are original project work with no external art or samples.

The first build, revisions and paired review took about 21 minutes elapsed, including a cold editor build for the original crab and shared GPU waits. Artist time was not measured separately.
