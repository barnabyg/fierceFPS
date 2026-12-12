# Runa's travelling clothes

## Playable review

With the [Windows prerequisites](../README.md#play-on-windows), launch from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Approach the fire. Identify Runa by her peaked teal hood, embroidered mantle, rust scarf and brass pin.
2. Walk around the seat. Check for a closed hood lining, folds over both shoulders and gathered sleeves that cover both elbows. Check that the satchel hangs at her hip, the seat supports her trousers and the bound boots meet the ground.
3. Look down at her from the bucket side. Wait through a full breath (four seconds). Check the mantle clears her wrapped right arm, the supporting hand stays visible and the lap and boots stay still.
4. At **Talk to Runa**, press **E**. Wait four seconds. Check that the hood frames both eyes clear of the stitches and the braid hangs over the mantle. Look for the different responses of wool, scuffed leather and brass to the fire. Press **Esc** to resume the walk.

## Outfit review

These Win64 Development Editor screenshots use the [matched camp walk](dialogue.md#original-runa-in-camp) at 1280 × 720 with the [updated face](runa-face.md), before the hands and attention passes. Run the scenarios in sequence since they share a game project and capture directory.

| View | Points to compare |
| --- | --- |
| [Hearth](runa-outfit/Hearth.png) | Hood silhouette and boots at approach distance |
| [Prompt](runa-outfit/CampExplorer.png) | Knee seams, folds, boots and bound leggings |
| [Side](runa-outfit/CampOblique.png) | Hood profile, satchel and seat contact |
| [Close conversation](runa-outfit/CampDialogue.png) | Teal double mantle, gold stitching, scarf folds and brass diamond clasp |
| [Dialogue room](runa-outfit/Dialogue.png) | Opposite light across the lining and raised sleeve folds |

The [Explorer motion capture](runa-camera.md#review-at-1280--720) showed the lap and boots holding steady at the prompt. In conversation the stitches cleared the eyes and the lower mantle stayed above the wrapped arm. I checked frames 130–250 and 350–470 at one-second intervals, covering one four-second breath at each distance with the original #59 head and hands. The later stills above check the fit against the new braid. The prompt obscures the clasp during the approach, so use the conversation view to inspect the full embroidery.

## Rebuild the clothing

Use [the rig prerequisites](runa-rig.md#authoring), close the game and run this from the repository root.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa -Part Outfit
```

Edit [outfit.py](../Scripts/Humans/outfit.py) for persistent changes. [`finish`](../Scripts/Humans/surfaces.py) uses Blender's bundled NumPy to bake deterministic colour, DirectX tangent-space normals and linear roughness for wool, leather and brass. Adjust `wear` from 0 to 1 to control scuffing, edge fray and tarnish. The garments use sRGB hex vertex tints, with `teal` and `gold` in the embroidery bake controlling the mantle colours. The hem uses its own UVs so the chevrons stay aligned around the longer back. The hood and lower mantle stitches also have volume.

The room, lighting and shared skeleton are unchanged. The geometry, dye recipes and maps are original project work. This pass adds no third-party inputs. The [rig's rights record](runa-rig.md#source-and-rights) applies to the underlying character and authoring process.
