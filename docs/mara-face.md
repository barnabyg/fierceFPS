# Mara’s portrait

[Watch the nine-second approach, greeting and exit](mara-face/Mara.mp4) · [Compare the first fit](mara-seat/Mara.mp4)

## Try it in play

Use the [Windows prerequisites](../README.md#play-on-windows), including PowerShell 7.2+, Unreal 5.9 and its C++ toolchain. Run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Speak to Runa at the campfire. Look at her jaw, brow and clasp. Follow the [Tollhouse walk](tollhouse.md) to the notched tally and read it.
2. From the side of the counter, aim at the clerk and press **E**. Watch her raise her head and blink. Her eyes should stay clear inside both rims and the cap should follow the turn. Use **Esc** to return to your starting view.
3. After the [Belfry rite](belfry.md), sound the restored rope. Talk to Mara again. Expect the same portrait with a greeting about Ivar.

## Compare the two fittings

| [First seated fitting](mara-seat.md) | Head rebuilt independently |
| --- | --- |
| ![Side approach to the clerk](mara-seat/Approach.jpg) | ![Shorter peak and pinned temple hair at the same prompt](mara-face/Approach.jpg) |
| ![Dark locks crossing the brows](mara-seat/Greeting.jpg) | ![Both brows and hazel eyes clear of the locks](mara-face/Greeting.jpg) |

Win64 Development Editor at `950b701` plus #72, Unreal 5.9, D3D12 SM5, 1280 × 720, fixed 60 Hz, no audio, original room lighting. [Capture Mara](cast-guide.md#repeat-a-view) on Epic (3). Frame 30 matches the approach at (4056.86, −1595.31, 154.15) cm, pitch −19.46°, yaw −1.76°, FOV 90°. Both portraits use frame 130 at (4210, −1478, 160) cm, pitch −39.81°, yaw −112°, FOV 63°.

The first pass put a dark wedge of hair behind each lens. Raising the hairline and bringing the lighter strands back over the ears revealed both brows. At 2.6 s the frames turn with the head. At [3 s](mara-face/Blink.jpg) the lids meet behind the wire and the eyes reopen by 3.2 s. The bridge stays on the nose and I saw no glint across either pupil. The clip keeps all 270 frames at 30 fps. At 8 s the original prompt and aim return. Idle and blink timing can vary.

| [Explorer](runa-camera.md) at the fire | [RelicBelfry](belfry.md) on returning to the counter |
| --- | --- |
| ![Runa’s high brows, narrow chin and broad brass clasp](mara-face/Camp.jpg) | ![Mara’s greying temples and broad jaw as she names Ivar](mara-face/Revisit.jpg) |

Runa retains her upward look, teal hood, plait and supported bandage. At a comparable portrait scale Mara has a wider, more angular chin, longer nose, lower uneven brows and creases radiating from the mouth. Both use [the same brass](../Scripts/Humans/surfaces.py). Runa’s clasp uses wear 0.8 and roughness 0.28. Mara’s frames use 0.31 and 0.23 with darker hinge plates and polished pins. The narrow rims pick up shorter highlights than the raised clasp. The openings are clear, with no reflective lens surface.

The walkthroughs passed. To repeat the separate captures use `-Tests HollowVault.Explorer -CaptureDialogue` or `-Tests HollowVault.RelicBelfry -CaptureBelfry` with [Game.ps1 Test](../Scripts/Game.ps1). The latter now holds the reply for 1.2 seconds before saving `BelfryGreeting.png` in the screenshot directory. This pause applies only to the Belfry capture.

## Edit and rebuild

With Unreal closed, Blender 5.2.2 on PATH and the [authoring prerequisites](runa-rig.md#authoring), run from the repository root.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara -Part Head
```

- [Mara.json](../Scripts/Humans/Mara.json) supplies the shape, complexion and hair. Optional `skin.lines` (0–2) controls folds and under-eye shading. `skin.iris` is a six-digit hex multiplier before the catchlight. Mara uses 1.25 and bb8957. Runa uses the original defaults of 0 and ffffff.
- [Face and hair](../Scripts/Humans/head.py) reuse the shared anatomical target, lid weights, eye fitting and strand textures. The swept style under a cap adds a side part and layered curls. [Cap and frames](../Scripts/Humans/millinery.py) fit the band, panel seams, hinges, bridge and saddle feet. The existing seated skeleton, movement and camera are unchanged.
- The new modelling and shading are original project work using the same [CC0 MakeHuman sources and rights](runa-rig.md#source-and-rights). [Cookable artwork](../Content/Mara/Head) needs no Blender installation to play. The part build left Runa, Mara’s outfit, hands and skeleton untouched. A repeat Blender export reproduced all 15 generated Mara maps and the material manifest. The unchanged Runa definition exported successfully with both optional fields omitted.

**Effort on 12 December 2026.** From 13:05 to 13:11 I inspected the baseline, fitted the face and frames, and added the two definition settings and revisit capture. The second fitting and gameplay comparison ran through 13:15. The two unattended Head builds took about 22 and 21 seconds. The return trip and camp captures finished at 13:18. Modelling, tooling and running the game overlapped, so these are elapsed intervals. No separate hands-on timer was recorded.
