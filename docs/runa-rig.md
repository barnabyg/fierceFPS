# Runa's seated rig

## Play and review

Install the [Windows prerequisites](../README.md#play-on-windows) including Unreal 5.9, PowerShell 7.2+ and the C++ toolchain. From the repository root, build the Windows game, run Explorer and launch into camp with

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Explorer -Launch
```

The ready-to-cook assets live under `Content/Runa`. Playing and cooking need no art tools or downloads. Walk from the entrance to the fire, turn left and approach Runa between the table and the fire. Watch for at least four seconds. The teal hood, braid, scarf and brass clasp should rise slightly with the shoulders. Her left palm should stay under her bandaged right arm and both boots and the seat should stay still. Inspect the silhouette from the side. Try walking through the seat, look at her face to get **Talk to Runa**, press E for the two questions, then Esc. Confirm the original viewpoint and controls return. Repeat from beside the bucket.

Use [the two-speaker room](dialogue.md) to check Tor after Runa. He should retain his own oilskin, hat and seated legs. Follow the [matched capture walk](dialogue.md#original-runa-in-camp) to compare the model from the same camera and under the same lights. [The first rigged idle](runa-idle.mp4) shows a complete breath at the prompt and another during the greeting. This excerpt uses frames 135 through 484 of the [Explorer capture](runa-camera.md) at 30 fps, before closing the back of the hood lining visible in the brighter test room. Hair strands, the hand pose, clothing details and reactive gaze are still first-pass work.

## Authoring

The editable source is in [Scripts/Runa](../Scripts/Runa). For art changes only, close the game, put Blender 5.2.2 on PATH and run the following at the repository root.

```powershell
pwsh -File ./Scripts/Runa/Rebuild.ps1
```

The script prints a fresh directory under `Saved/Runa-*/Saved`. Inspect the generated `Runa.blend` in Blender with the armature in Pose Mode. Mesh data include the UVs, vertex tint, named material slots and skin weights. Author persistent changes in the source modules, since the script rebuilds this scene. Blender exports one FBX per selected mesh with the same armature. Unreal's Python commandlet imports them into an isolated staging project, verifies the shared skeleton, assigns the materials by slot name and copies the selected cooked-build inputs back. Check `Export.txt` and `Import.txt` there, then run the playable review above.

The rebuild checks Blender and Unreal diagnostics before copying assets. Use the same command with a single case-insensitive `-Part` argument for an independent iteration.

| Argument | Editable source | Output under Content/Runa |
| --- | --- | --- |
| `-Part Head` | `head.py` for skin, eyelids, eyes, brows and braid | `Head` |
| `-Part Hands` | `hands.py` for skin, digits, cuffs, wrap and stain | `Hands` |
| `-Part Outfit` | `outfit.py` for clothing, boots and the original timber seat | `Outfit` |

Keep `body.py` and `Outfit/Outfit_Skeleton.uasset` stable across these passes. Rebuilds reuse the checked-in skeleton. Only a complete rebuild without this asset creates it anew. The hand and head modules have their own material and texture packages so their changes are independent. Use `Part.surface` for indexed loops and corner UVs or `Part.rings` and `Part.tube` for swept fabric. Supply a bone name or a callable returning weights per vertex. Material recipes pass from `Part.material` through the generated `materials.json` to `import_runa.py`. Use distinct Blender object names and bone names even across case changes to prevent FBX renaming.

For generated textures, use `textures.save` for RGBA arrays or `textures.save_rgb` for three separate channels. Set `data=False` for sRGB colour and `data=True` for linear data. Both helpers save PNGs in `part.output`. See `outfit.weave` for tileable wool using `textures.wrapped_noise`.

Pass stems such as `texture="Flax"` (sRGB), `normal="FlaxNormal"` (DirectX tangent space) and `roughness="FlaxRoughness"` (linear red channel). The importer also accepts numeric roughness and metallic values and supports alpha cutouts with `masked=True`. Keep names unique within a module. The original hm08 texture files are available by stem as a fallback.

Blender coordinates are centimetres with −Y forward and +X towards Runa's anatomical left. Unreal actor coordinates have +X forward. The eye midpoint is near (20, 0, 112) and the supported arm near (25, 4, 71). In [VaultRuna.cpp](../Source/HollowVault/VaultRuna.cpp), the outfit drives the head and hands on the same pose. The chest carries both arms through the breath. The pelvis carries the boots and timber, independent of the chest. The legacy `Explorer/Seat` contains legs too, so only the other seated speakers use that asset.

## Source and rights

The [MakeHuman core data](https://static.makehumancommunity.org/mpfb/faq/build_other_chargen.html) and [system assets](https://static.makehumancommunity.org/assets/assetpacks/makehuman_system_assets.html) used here carry the [CC0 1.0 dedication](https://creativecommons.org/publicdomain/zero/1.0/). They permit modification, commercial use and redistribution of originals and derivatives, including editable and packaged forms, without mandatory credit. Credit to the MakeHuman Community, Data Collection AB, Joel Palmius and Jonas Hauquier. The shape target also credits Manuel Bastioni. Only data were used from MakeHuman.

The following original files are preserved in [hm08](../Scripts/Runa/hm08) by basename. The first four come from [MakeHuman data at a8bc2d54](https://github.com/makehumancommunity/makehuman/tree/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data). The remaining paths are relative to the [CC0 system pack](https://files.makehumancommunity.org/asset_packs/makehuman_system_assets/makehuman_system_assets_cc0.zip).

| Source member | SHA-256 |
| --- | --- |
| `3dobjs/base.obj` | `8e761e6624b8f54536409135d1636da63b32486a90d4897f84e121d144f6fb4c` |
| `targets/macrodetails/caucasian-female-young.target` | `118379f6e8ba9266247fdb8788a20e1df40a239f97ced0b9905bcbcc74f6e820` |
| `rigs/default.mhskel` | `99f179bce0aa850b45d4191a1d0d234c5851f881c057439470ded3bddf729a24` |
| `rigs/default_weights.mhw` | `0f3641d651ae3d00ad6b4ccee43142edb109d3bd909d27d9e4139ef1beed8625` |
| `skins/young_caucasian_female/young_lightskinned_female_diffuse.png` | `b2a6ac8cd4f9febdb447368e29c76cd68410bb66e46d9dcfa2d5f75126eea8fc` |
| `eyes/materials/bluegreen_eye.png` | `653b3154e67f67e118c22acd19c472aa7543e0c229209f687c3f7f669f191fd9` |
| `eyes/low-poly/low-poly.obj` | `783fe1e6331162c876520b4c2bed7a8ca06354ca15497e8ebd68bb1b59f4d3de` |
| `eyes/low-poly/low-poly.mhclo` | `68582e28e9176cba7cfcf35208f671b6201b8d1bc95c32decff61a3160ec34d8` |
| `eyebrows/eyebrow001/eyebrow001.obj` | `88b13146395133f3901715e11706cdfd293e5d6087ad7c5e01efe1485a26b513` |
| `eyebrows/eyebrow001/eyebrow001.mhclo` | `54c8892c2ba577f4152d779ce1f20f7cd323beb8cbd9cb701796165c221b4f5b` |
| `eyebrows/eyebrow001/eyebrow001.png` | `9940f7d0b1b223709a19b05156ba6f6e9e4dbdbced02d7574f4d51d72c58967b` |

The seated rig, motion, clothing, material graphs, pose and scripts are original project work. The seat and costume adapt this project's earlier [traveller](../Scripts/Explorer/model.py). No external character likeness or game assets were imported. The project grants no separate redistribution licence for its original work. Unreal assets and cooked builds remain subject to the [engine terms](https://www.unrealengine.com/eula/unreal).
