# Vault hound

With the [Windows game prerequisites](../README.md#play-on-windows), run from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -HoundRoom
```

Take Sunbrand from the flagstones with **E** and draw it with **R**. Walk towards the suspended bell. Wait for the hound to lower its head, then step sideways during the double scrape. It springs straight through your old position. Turn and aim down at its flank. Strike with the left mouse button during the low recovery. Step away after it falls onto its side, return and check **Tab** for the single 50 XP award.

To [block a spring](guard-cues.md), face the mask. Keep your guard down through the second scrape. As the muzzle lifts and the jaws open, right click once. Turn to follow the hound as it passes. At close range the bite comes almost as soon as the paws leave the ground. Holding from the second scrape costs 12 health.

On the [direct adventure route](routes.md), pass through the cistern and continue east onto the bridge. The next hound is worth 25 XP. Let the bridge hound defeat you, press **Enter** to retry from the cistern and look for the first hound on its feet again.

## Matched review

[Original motion](cast-baseline/Hound.mp4) · [Rebuilt motion](Hound.mp4)

| Moment | Original | Rebuilt |
| --- | --- | --- |
| Scrape, frame 110 | ![Dark forefeet against the causeway](cast-baseline/Hound.jpg) | ![The ivory mask drops between pale paws](HoundScrape.jpg) |
| Recovery, frame 130 | ![Rigid leg and pale flank](cast-baseline/HoundRecovery.jpg) | ![Bent hock and swept mantle on landing](HoundRecovery.jpg) |

Both clips use the [cast guide’s Hound walk and cameras](cast-guide.md#match-the-camera). The stills use the #77 changes on `050e70b`. The updated clip uses the stride correction on `c516f7b` with the same Win64 Development Editor, Unreal 5.9, D3D12 SM5, Epic, 1280 × 720 and the existing cistern lights. There are 150 consecutive frames at 30 fps from 60 Hz simulation. The clips are silent. Use the live walk to hear the two strokes.

The earlier trot could move a paw 22 cm in one frame when pursuit began or ended. The updated take eases in the stride, shortens the last step over 36 cm and holds the claw positions through both strokes. The last approach briefly goes below the bottom of the screen, so the clip cannot show every contact. At frame 96 the ears, central brass ridge and four toes on each forepaw stand out against the causeway. Watch the shoulders dip twice around the anchored claws. From 119 to 128 the jaw opens and the forelegs reach while the hocks tuck. At 130–134 the shoulders sink and rise again over planted feet. The near forepaw stays visible through the scrape. The mask briefly hides the far one. At landing the player’s hand overlaps the end of the brush.

An early take washed the eyes white and left the coat too bright in shadow. Exporting linear vertex colours, reducing local fill and softening the stripes brought back the amber eyes, warm chest and dark mantle. On the [bridge approach](HoundBridge.jpg), the mantle blends into the shade but the mask, eyes and pale toes remain distinct. This still uses the [#78](https://github.com/barnabyg/fierceRPG/issues/78) bridge capture as the distance closes below 2.45 m in RouteDirect with `-CaptureRoutes`.

The [fallen pose](HoundFallen.jpg) uses a separate revisit in the Hound walk with `-CaptureHound`. The amber light goes out and the legs spread across the stone. Earlier, the upper legs hung stiffly in the air after the roll. Turning the joint plane with the ribs and giving each paw a resting place on the floor fixed this.

Reproduce the paired views with the [guide’s FFmpeg setup](cast-guide.md#repeat-a-view) and `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Hound`. The **Hound** walk checks the straight spring, unharmed sidestep, hit on recovery and single 50 XP award. **RouteDirect** checks cumulative XP after the bridge. **Registry** returns from defeat to fight the cistern hound again.

## Rebuild

The ready-to-cook [hound assets](../Content/Hound) need no art tools for play. For edits, close Unreal, install Blender 5.2.2 on PATH alongside the game prerequisites and run from the repository root.

```powershell
pwsh -File ./Scripts/RebuildHound.ps1
```

The script exports into a new `Saved/Hound-<id>` project, checks the Unreal import and material bindings, then replaces the generated `Content/Hound` folder. The previous set stays in `Previous` in that staging project. The original scrape asset is carried over unchanged. The synthesized WAV is available beside the FBX files for comparison. Edit the source before rebuilding since direct changes to generated packages will be lost.

- [CarveHound.py](../Scripts/CarveHound.py) uses centimetres, +X forward and +Z up. Give `skin` successive centre positions and two radii for sections along a rib cage, muzzle or vertical leg. Align the long UV direction with the hair. `lock` breaks up a rim with a tapering guard tuft. The shoulder mane, folded ears, cheek bones, nose pads, teeth and mask inlay belong to this hound.
- `brindle` bakes a 46 cm swatch with warped stripes and finer directional hairs in colour and tangent normals. Vertex tints place charcoal on the mantle and cream on the throat and toes. The collar and bell reuse the [speaker brass recipe](../Scripts/Humans/surfaces.py) with local tarnish and polish. The [shared static importer](../Scripts/Plate/import_plate.py) binds [local surfaces](../Scripts/VaultFinishes.py) for the hound and sentinel. These meshes, recipes, generated textures and sound are original project work, with no external art or samples.
- [VaultHound.cpp](../Source/HollowVault/VaultHound.cpp) moves the hips with the torso, then solves two links to each ankle. Model both links along −Z with overlapping ends. Match lengths in `BendLeg` and the paw socket offset in `Pose`. Front elbows fold back while the rear stifles fold forward. Diagonal pairs alternate by distance during pursuit. The paw rolls about the claw tips as the shoulder dips, with both pulses timed to the existing scrape. The leg targets use the actor’s floor height. They do not trace individual steps.

The first implementation and review took about 20 minutes elapsed on 12 December 2026, including builds, warm-up and gameplay captures. A shared GPU extended one warm-up by about 2½ minutes. Other work ran alongside editing. No separate artist-time measurement was taken.
