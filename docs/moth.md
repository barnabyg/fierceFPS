# Ink Moth in the Registry

[Watch the six-second dive and return](moth/Moth.mp4) · [Earlier encounter on the relic route](cast-baseline/Moth.mp4)

With the [Windows build prerequisites](../README.md#play-on-windows) and Unreal 5.9, run this in PowerShell 7.2+ from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Pick up Sunbrand in camp with **E**, draw with **R** and solve the [mural](puzzle.md). Defeat the hound in the Bell Cistern. Read the boarding tally at Mara’s counter and follow the [Registry sign](registry.md). Look up for a narrow pair of wings above the records. When the beats accelerate, sidestep and look back at the mark. Let the moth rise once. Dodge again and use two quick left clicks on the landed body. Check the pack with **Tab**. On this route the mural gives 100 XP, the hound 50 and the moth 25. Expect level 2 and 75 / 100 XP. Fall on the bridge and retry from Bell Cistern to repeat the fight.

To [block the dive](guard-cues.md#last-crossing), stand still and watch the gold edge of the mark. Right click as the wings on the floor pull inward and the rush sounds. The moth lands where the mark first appeared. Holding from the folded-wing pose above you costs 24 health. The earlier art comparison below shows the mark before the new fold.

## Compare the same dodge

| Earlier Registry | New Registry |
| --- | --- |
| ![Open wings on first sight](moth/BeforeRoost.jpg) | ![Folded wings against the ceiling](moth/Roost.jpg) |
| ![Near wing tips cut off by the frame](moth/BeforeShadow.jpg) | ![Gold rim around the dive mark](moth/Shadow.jpg) |
| ![Level body and flat feet in the dive](moth/BeforeDive.jpg) | ![Head pitched down and feet extending below the thorax](moth/Dive.jpg) |
| ![Flat wings and bright rings after impact](moth/BeforeLanding.jpg) | ![Four eyespots on the fully spread wings](moth/Landing.jpg) |

Both columns use the Registry walk in Win64 Development Editor gameplay, first at `86b4e42` and then at `56c4dab` plus #82. They use the [guide settings](cast-guide.md) and existing room lights. Compare frames 0, 49, 84 and 88 at 1280 × 720, Epic, 100% screen percentage and 90° field of view. The old player attacks as soon as the moth lands. The new walk delays that attack to show the recovery. The relic route still strikes at once.

All 110 camera samples in the earlier take matched the first 110 in the new one. At the mark and landing the camera is at (4339.68, −2788.03, 154.15) cm. At the mark it faces 177.76° yaw and −58.87° pitch. At rest it faces 177.87° yaw and −52.84° pitch. The Registry scenario passed both award checks, including the fight after retry.

* **Approach and warning.** The forewings unfold from a steep V. At 1.6 seconds the dark mark stays behind on the light and dark flagstones. The original mark lost both near tips offscreen. A smaller spread now shows the whole outline apart from the player’s fingers. The centre, landing position and damage radius are unchanged.
* **Dive and landing.** The camera turns quickly from the ink to the descending insect. The hinged wings stay in the ruff as the body pitches down and levels out. The first pass left a near-white band around the eye. Lower local glow and a warmer tint keep the highlight distinct. Four amber eyespots, teal bases and cream panels separate the resting wings from the dark mark.
* **Recovery.** The wing edges rebound while the feet stay planted beneath the spread wings. Look for the legs below the body on the way back up at 5.3 seconds. The coat and segmented abdomen move with the head. The combs and legs retain their sculpted pose. The first-person hand briefly covers the nearest tip.

To repeat the silent 180-frame clip at 30 fps from 60 Hz gameplay, put FFmpeg with libx264 on PATH. This runs the Registry walk through retry and writes `Saved/Checks/Moth.mp4`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Moth
```

## Regenerate the artwork

Close the editor and add Blender 5.2.2 to PATH. From the root in PowerShell 7, run

```powershell
pwsh -File ./Scripts/RebuildInkMoth.ps1
```

Edit [InkMoth.py](../Scripts/InkMoth.py) in centimetres. The leading and trailing vein tips control both the pleated wing and the floor silhouette. The colour field follows the folds on both faces. The eyespots use plan coordinates so they stay round across multiple cells. Keep the wing hinges 6 cm either side and 4 cm above the body origin and the feet 26 cm below it when changing the [pose](../Source/HollowVault/VaultInkMoth.cpp).

The [plate foundry](../Scripts/Plate/metalwork.py) supplies the lofts, domes, vertex shading and exports. The [human texture tools](../Scripts/Humans/textures.py) supply tileable noise and map output. The wing shaping, scale pattern, combs, segmented body, leg profiles and dive poses are original project work with no third-party artwork or additional redistribution terms. [The staged import](../Scripts/Plate/Build.ps1) checks bindings and packages before replacing only `Content/Registry/Moth`. The previous assets stay under `Saved/InkMoth-<id>/Previous`. The checked-in Unreal assets run without Blender. The room pieces and wingbeat audio remain in the [Registry source](../Scripts/CarveInkMoth.py).

The work took about 15 minutes elapsed, including two staged art builds and three Registry runs. Hands-on modelling time was not measured separately. Fitting the two-sided colour field and judging the shadow against the actual sidestep view took most of the iteration.
