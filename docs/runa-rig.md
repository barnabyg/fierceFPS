# Runa's seated rig

## Play and review

Install the [Windows prerequisites](../README.md#play-on-windows) including Unreal 5.9, PowerShell 7.2+ and the C++ toolchain. From the repository root, build the Windows game, run Explorer and launch into camp with

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Explorer -Launch
```

The ready-to-cook assets live under `Content/Runa`. Playing and cooking need no art tools or downloads. Walk from the entrance to the fire, turn left and approach Runa between the table and the fire. Watch for at least four seconds. The teal hood, braid, scarf and brass clasp should rise slightly with the shoulders. Her left palm should stay under her bandaged right arm and both boots and the seat should stay still. Inspect the silhouette from the side. Try walking through the seat, look at her face to get **Talk to Runa**, press E for the two questions, then Esc. Confirm the original viewpoint and controls return. Repeat from beside the bucket.

Use [the two-speaker room](dialogue.md) to check Tor after Runa. He should retain his own oilskin, hat and seated legs. Follow the [matched capture walk](dialogue.md#original-runa-in-camp) to compare the model from the same camera and under the same lights. [The first rigged idle](runa-idle.mp4) shows a complete breath at the prompt and another during the greeting. This excerpt uses frames 135 through 484 of the [Explorer capture](runa-camera.md) at 30 fps, before closing the back of the hood lining visible in the brighter test room. Hair strands, the hand pose, clothing details and reactive gaze are still first-pass work.

## Authoring

Close the game and editor. In addition to the Windows prerequisites above, put Blender 5.2.2 on PATH and install clang-format 22.1.3 on PATH or through Visual Studio. Blender’s bundled NumPy and the Unreal 5.9 Python Script and Editor Scripting Utilities plugins are sufficient. From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa
```

Edit [Runa.json](../Scripts/Humans/Runa.json) or the [source modules](../Scripts/Humans) for lasting changes. The JSON stem names the output folder. Copying it under a new name builds an independent model. Set the [motion and portrait](speaker-presentation.md#set-a-speakers-pose-and-camera) in the same JSON and commit the generated presentation header. Creating the actor and placing it in a room are separate game changes. The runtime loads checked-in Unreal assets directly.

**Rebuild everything** on the first pass, after changing the skeleton, body target, breadth, knees, arms, pitch, lean or rise, or when a change crosses parts. A full build makes a fitted skeleton under `Outfit`. Independent passes use that speaker’s existing skeleton. Every successful build records the fitted choices in [Fitted](../Scripts/Humans/Fitted). Commit this generated snapshot with the artwork. A part-only pass compares your definition with the installed snapshot before export. An incompatible change reports the speaker and choice and leaves the previous files in place. Restore the choice or rebuild all parts. Append one of these arguments to the command for a local change.

| Argument | Editable choices | Output under Content/Runa |
| --- | --- | --- |
| `-Part Head` | Jaw, nose, cheeks, mouth, brows, complexion or hair | `Head` |
| `-Part Hands` | Hand tint, finger curl, wrap, bracer and stain | `Hands` |
| `-Part Outfit` | Seat, mantle, scarf, bag, clasp and tally chain | `Outfit` |
| `-Part Presentation` | Only motion or portrait settings | No asset changes |

A hood change affects the hair underneath. A wool or leather edit also affects resting cuffs. Rebuild all for shared changes including age, coat, dress, oilskin, hood and finishes. Runa’s supported arms and bare hair under the hood leave her finishes local to Outfit. Use Head for spectacles, fillet, cap or storm brim. Rebuild all after editing common source code or base geometry. The snapshot checks definition choices only.

### Version 1 choices

See [Edda](edda.md#rebuild-or-adapt-edda) for the optional age control, coiled braid, fillet and work dress. [Tor](tor.md#rebuild-the-ferryman) adds a crooked bridge, beard, braced hands, storm brim and oilskin. Start with the checked-in values below. Use pairs in anatomical left, right order, distances in centimetres and six-digit RGB strings without a leading hash. These ranges constrain the tools. Inspect the resulting fit in the room, particularly at the extremes.

| Group | Runa’s settings and available changes |
| --- | --- |
| `shape` | `target` selects `young` or the unmodified `neutral` hm08 body. `breadth` 1 (0.85–1.25) scales the shoulders. `jaw` 1 (0.75–1.35) widens the lower face and `nose` 1 (0.6–1.6) changes bridge projection. `cheeks` and `mouth` 1 (−2 to 2) scale the cheek hollow and uneven mouth. `brows` [0.53, 0.38] (−0.5 to 0.9) lift the inner brows. |
| `skin` | `face` dabfad and `hands` ac9586 tint the atlas. `freckles`, `flush` and pore `detail` 1 (0–2) and `roughness` 0.59 (0–1) affect the face. Optional `lines` (0–2, default 0) adds expression lines and under-eye shading. Optional `iris` (hex, default ffffff) tints the blue-green irises before the catchlights are applied. See [Mara](mara-face.md) for both. |
| `hair` | `style` selects `plait`, `swept` or `none`. `tint` ffffff multiplies the strands and `brow` 9f6346 sets the brow colour. |
| `pose` | `seat` is a `crate` with a 40 cm top or `external` to supply the seat in the room. `knees` [−31, −49] give the depth of each bent leg (−54 to −28). `pitch` −11° (−15° to 12°) raises the face for a standing visitor. `lean` 0 (−6 to 10) shifts the upper body forward and `rise` 0 (−4 to 7) changes its height. `arms` selects the `supported` injury or `resting` palms on the thighs. |
| `layers`, `accessories` | Choose any subset of `mantle`, `scarf`, `hood` over the belted tunic and boots. Add `bag` or `clasp` independently. The clasp requires the mantle. Runa wears all five. |
| `finishes` | `wool`, `leather` and `brass` each take `tint` ffffff, `wear` 0.8 (0–1), normal `detail` 1 (0–2) and base `roughness` (0–1) of 0.83, 0.52 and 0.28 respectively. The wool settings carry through to embroidery. |

### Output and recovery

The command prints a fresh directory under `Saved/Runa-*/Saved`. Inspect `Runa.blend` in Pose Mode for UVs, vertex colours, material slots and skin weights. This scene, the FBX files and generated PNGs are disposable. Check `Export.txt` and `Import.txt` there for diagnostics. Blender validates the definition and geometry. Unreal imports into a temporary project and checks skeleton and material assignments. The script checks every selected package before swapping the generated folders, keeping the previous versions in the adjacent `Previous` folder. Keep hand-authored files outside these generated directories. Run one rebuild per checkout at a time.

### Adding detail

The [fitted figure](../Scripts/Humans/body.py) supplies the head pivot, eye sockets, knees, arm and finger locations to both geometry and bones. [The hand generator](../Scripts/Humans/hands.py) applies three directions per digit to the same weighted skin for [resting hands](../Scripts/Humans/resting.py) and [Runa’s injury](../Scripts/Humans/injury.py). The latter adds the palm correction, bracer and overlapping linen. Use `Part.surface` for indexed loops and corner UVs or `Part.rings` and `Part.tube` for swept fabric. Supply a bone name or callable returning weights per vertex. Recipes pass from `Part.material` through `materials.json` to `import_human.py`. Keep object names and bone names distinct even across case changes.

[Shared finishes](../Scripts/Humans/surfaces.py) bake local maps into the selected part. For example `finish(part, "brass")` takes that figure’s finish. Pass an explicit settings dictionary as the third argument for a separate part such as frames. The routine uses `part.output` and `part.material`. The 18 cm swatch size comes from the UVs. Use `textures.save` for RGBA arrays or `textures.save_rgb` for three channels, with `data=False` for sRGB colour and `data=True` for linear data.

Pass stems such as `texture="Flax"` (sRGB), `normal="FlaxNormal"` (DirectX tangent space) and `roughness="FlaxRoughness"` (linear red channel). The importer also accepts numeric roughness and metallic values and supports alpha cutouts with `masked=True`. Keep names unique within a part. The original hm08 texture files are available by stem as a fallback.

Blender uses −Y forward and +X towards Runa’s anatomical left. Unreal actor coordinates have +X forward. The eye midpoint is near (20, 0, 112) and the supported arm near (25, 4, 71). In [VaultRuna.cpp](../Source/HollowVault/VaultRuna.cpp), the outfit drives the head and hands on the same pose. The chest carries both arms through the breath. The pelvis carries the boots and timber, independent of the chest.

## Rebuild review

[Watch the rebuilt Windows package](runa-rebuild/Runa.mp4) · [Compare the accepted clip from 4.5 s](runa-motion/attention.mp4) · [Check the grip and boots](runa-rebuild/CampHands.jpg)

| Approved [camp walk](runa-review.md) | Regenerated from Runa.json |
| --- | --- |
| ![Original hearth](runa-review/Hearth.png) | ![Rebuilt silhouette across the fire](runa-rebuild/Hearth.jpg) |
| ![Original prompt](runa-review/CampExplorer.png) | ![Rebuilt figure at the prompt](runa-rebuild/CampExplorer.jpg) |
| ![Original portrait](runa-review/CampDialogue.png) | ![Rebuilt face and supporting hand](runa-rebuild/CampDialogue.jpg) |
| ![Original side view](runa-review/CampOblique.png) | ![Rebuilt figure beside the bucket](runa-rebuild/CampOblique.jpg) |

**Pass.** Camp and Explorer ran in the Development Editor and a fresh Win64 Development package from `d567218` plus the #69 generator and regenerated model. This comparison isolates art changes before the [shared presentation changes](speaker-presentation.md). The regenerated parts also passed Camp, Explorer and Dialogue together in the editor with the shared presentation at `3049a24`. Unreal 5.9, D3D12 SM5, Epic (3), 1280 × 720, silent fixed 60 Hz and existing camp lights match the approved walk. The logged [approach cameras](dialogue.md#original-runa-in-camp) match. Both conversations settle at (747.050, −226.320, 133.000) cm, pitch −20.497°, yaw −84°, roll 0°.

The raised brows, freckles, parted lips, auburn braid and hood read as before. Light picks out the brass clasp and leather cuff against matte teal wool. The prompt clears the wrap. The silhouette, seat and planted boots hold from the hearth and bucket. Firelight, blinks and breathing phase vary. In the 30 fps excerpt (frames 135–682), watch the six-second idle, camera entry, blink around 10.1 s, mural reply at 13.5 s and exit after 16.5 s. Half-second samples through the conversation show the fingers moving with the wrap. Both eyes close together and the player regains the original view on exit. The clip preserves simulated timing.

**Artist checks.** Make temporary edits in a disposable checkout and use the [launch command](#play-and-review) after each pass. These two test looks used the same Explorer walk in the editor. Restore the JSON values and rebuild after inspection.

- [Head-only edit](runa-rebuild/HeadEdit.jpg). Set `shape.jaw` to 1.3, `shape.brows` to [−0.45, −0.45], `skin.freckles` to 0 and `skin.flush` to 0.3. Run `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa -Part Head`. The wider jaw and lowered brows changed the expression. The outfit and hands retained their hashes through the edit and restoration. Separate `-Part Hands` and `-Part Outfit` passes retained the fitted skeleton.
- [Full variant](runa-rebuild/Resting.jpg). Use `neutral`, breadth 1.15, jaw 1.32, face a68669, `swept`, pitch 0, lean 2 and `resting`. Clear layers and accessories with empty arrays. Set the hair and all finish tints to ff7045. Rebuild all. The first fitting buried the fingers in the trousers and exposed the crown. Moving the wrists 2 cm forward and 2.2 cm up and fitting a crown under the locks corrected the test pose. This is an anatomy check. The words and camera still belong to Runa.
- [Invalid choice](../Scripts/Humans/definition.py). Using `unknown` for `hair.style` stopped the export with `Runa.hair.style` and the invalid value. Every installed asset retained its hash. Restore `plait` and rebuild. All 21 generated PNG maps in the restored full build matched the old export. The existing ready-to-cook assets remain checked in to avoid rewriting equivalent Unreal packages.

The initial reference export through the packaged captures took about 17 minutes on 12 December 2026 (12:31–12:48). This covered shared tooling, fitting the ordinary arms, hair and collar, and unattended builds and captures. The final full art build took 22 seconds and the package and recordings took about three minutes. The original Runa artwork was reused. No comparable hands-on modelling time was measured.

## Source and rights

The [MakeHuman core data](https://static.makehumancommunity.org/mpfb/faq/build_other_chargen.html) and [system assets](https://static.makehumancommunity.org/assets/assetpacks/makehuman_system_assets.html) used here carry the [CC0 1.0 dedication](https://creativecommons.org/publicdomain/zero/1.0/). They permit modification, commercial use and redistribution of originals and derivatives, including editable and packaged forms, without mandatory credit. Credit to the MakeHuman Community, Data Collection AB, Joel Palmius and Jonas Hauquier. The shape target also credits Manuel Bastioni. Only data were used from MakeHuman.

The following original files are preserved in [hm08](../Scripts/Humans/hm08) by basename. The first four come from [MakeHuman data at a8bc2d54](https://github.com/makehumancommunity/makehuman/tree/a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data). The remaining paths are relative to the [CC0 system pack](https://files.makehumancommunity.org/asset_packs/makehuman_system_assets/makehuman_system_assets_cc0.zip).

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

The fitted crown, resting pose, collar, seated rig, motion, clothing, material graphs and scripts are original project work. The seat and costume adapt this project's earlier [traveller](../Scripts/Explorer/model.py). No external character likeness or game assets were imported. The project grants no separate redistribution licence for its original work. Unreal assets and cooked builds remain subject to the [engine terms](https://www.unrealengine.com/eula/unreal).
