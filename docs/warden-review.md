# Bell Warden

[Watch the complete peal](warden-review/Warden.mp4) · [Earlier encounter](cast-baseline/Warden.mp4) · [Oathbound sentinel in the forge](sentinel-review.md)

## Play the encounter

Install the [Windows game prerequisites](../README.md#play-on-windows) including Unreal Engine 5.9. Start at the repository root with PowerShell 7.2 or later.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Take Sunbrand at camp. Follow the [Belfry walk](belfry.md) through the Tollhouse, collect the passenger roll and learn the rite from Edda. Open the east door and step behind a square pier on the bell floor. Look for the ring at the Warden’s feet as its arm lifts. Listen for the peal and watch the wave expand past the pier. Health should hold behind the stone. Step out for the next stroke to see the contrast. When the wave is gone, close on the lowered arm and strike the casing. After the Warden falls, press **E** at the pull to toll the bell and open the bridge stair.

## Compare at playing distance

| Original | Recast |
| --- | --- |
| ![One-piece arm on the raised stroke](warden-review/PreviousLift.jpg) | ![Crowned Warden raising its clapper above the tight amber ring](warden-review/Lift.jpg) |
| ![The previous arm at the top of the warning](cast-baseline/Warden.jpg) | ![The wrist leading the downward arc](warden-review/Drop.jpg) |
| ![Wave passing the pier on the left](cast-baseline/WardenPulse.jpg) | ![The arm down as the wave crosses the flags](warden-review/Pulse.jpg) |

See the [cast guide](cast-guide.md) for the original take. Both use the same first-person view in RelicBelfry with existing room lights and HUD. Win64 Development Editor, Unreal 5.9, D3D12 SM5, Epic settings, 1280 × 720, 90° field of view. To repeat the normal-speed capture, put FFmpeg with libx264 on PATH and run the following at the repository root. It writes `Saved/Checks/Warden.mp4` without audio.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Warden
```

### What to watch

The recast take uses `193c528` with #79. The 16 seconds cover 480 consecutive samples at 30 fps from fixed 60 Hz play. The pairs show frames 350, 358 and 375. The first original is from the #68 clip and the next two are its review stills. Camera position in cm is (5535.58, −1745.20, 154.00) at pitch −6.33° and yaw −18.66°.

* **Shape and metal** — Compare the [forge guard](sentinel-review/Guard.jpg) with the Warden between the piers. The low comb, cold steel and forward guard give way to a three-point crown, broad bell shoulders and green seams in warm bronze. The first casting looked too evenly lit across the front, with a strip of breastplate showing through the collar. I lowered the local fill and widened the collar so the shadow under the rim separates the layers.
* **Weight and contact** — The planted feet stay inside the warning. The left side of the picture shows the arm lifting, the elbow folding and the wrist turning over. At frame 358 the earlier striker was still high. The recast arm accelerates down during the last quarter second of the warning, reaches the flags at the peal and rebounds once. The other arm swings out as a counterweight. The [lowered pose](warden-review/Recovery.jpg) remains readable after the wave.
* **Floor cue** — The first pier hides the figure but leaves both sides of the moving ring visible. On the open view the clapper crosses a small part of the ring on the left as it lands. The front arc stays clear. Health holds at 88 behind cover and falls to 64 in the open.

The development checks use ordinary player input. `HollowVault.RelicBelfry` covers shelter, the guarded pull, recovery hits, defeat, the rite and returning with the relic. `HollowVault.Belfry` also tests successive retries, the restored Warden, the slack rope and the locked stair before repeating the rite and reaching the bridge. They use the same Unreal project and log directory so run them separately. The existing box still handles collision and targeting. The encounter’s sound triggers, timings, damage, reward and checkpoint rules are unchanged.

## Rebuild the Warden

With Blender 5.2.2 on PATH, the Unreal editor and game closed, run this command in PowerShell 7 at the repository root.

```powershell
pwsh -File ./Scripts/Plate/Rebuild.ps1 -Character Warden
```

Edit [Warden.py](../Scripts/Plate/Warden.py) for profiles, metal and wear. Change matching pivots and phase curves in [VaultBellWarden.cpp](../Source/HollowVault/VaultBellWarden.cpp) if altering the reach. The [staged build](../Scripts/Plate/Build.ps1) keeps FBX files, textures and logs under `Saved/Warden-<id>/Saved`. It checks the Unreal imports, material bindings and package files before replacing `Content/Belfry/Warden` and keeping the previous set beside the logs. The original project geometry, vertex colours and procedural maps need no external assets or additional redistribution rights. Play and cooking use the tracked Unreal packages.

The [sentinel](sentinel-review.md#reuse-for-the-bell-warden) supplies profiled shells, rolled plates, domes, rivets and the linked shoulder, cuff and hand pivots. Both use the human brass swatch. Here the polished fittings tile at 31 cm and the rougher bronze at 59 cm, with the oxide pattern carried into roughness. A fixed skirt conceals a moving waist drum. The crown, twelve studs for the passengers, clapper and rocking motion belong to this casting.

Modelling through the second visual review took about 16 minutes elapsed, including overlapping Unreal builds and captures. Hands-on time was not measured separately.
