# Runa's face

With [the Windows prerequisites](../README.md#play-on-windows) installed, run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Walk past the table to the fire and look down at Runa. Check both eyes at the talk prompt and press E. Her eyelids should frame dark pupils, pale irises and catchlights under the hood. Look for a slight lift in the inner brows, shadows beneath the eyes and a tense mouth. Watch one four-second breath and check the neck stays inside the scarf. Press Esc and approach again from beside the bucket. The cheek, nose, lips and jaw should form a continuous profile and the shoulder should stay covered. Check these before pressing E to judge the original first-person view independently of conversation framing.

Look for an uneven side part, individual wisps at the temples, strands crossing over and under each other down the braid, and tapered ends below the brass tie. The braid should emerge through the hood opening and lie over the trim and shoulder when viewed from both approaches.

## Matched gameplay checks

Use the original first-person camera at [the prompt](runa-face/CampExplorer.png) and [the bucket-side approach](runa-face/CampOblique.png). Compare the [previous prompt](runa-baseline/CampExplorer.png) and [previous angle](runa-baseline/CampOblique.png). The [camp greeting](runa-face/CampDialogue.png) shows the eyes and hair at conversation distance. [The two-speaker room](runa-face/Dialogue.png) puts the light on the opposite cheek.

These are 1280 × 720 Development Editor captures with the seated idle, before the later costume, hands and attention passes. Reproduce them with the two still-capture commands in the [conversation review](runa-camera.md#review-at-1280--720). The scenarios share a project and capture directory, so run them in sequence.

## Editing and rebuilding

Follow the [rig prerequisites](runa-rig.md#authoring) and run from the repository root with the editor closed.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa -Part Head
```

In [head.py](../Scripts/Humans/head.py), `portrait` shapes the cheeks and mouth on the continuous head and neck. The upper lash edges use the same blend of lid and head weights as the underlying skin. `complexion` bakes colour, roughness and tangent normals in the original skin UVs. `eyes` tints the iris, widens the pupil and paints a small catchlight to supplement the live specular response under the hood. The script generates those maps with Blender’s bundled NumPy. The source textures and meshes come from the [CC0 files already listed with the rig](runa-rig.md#source-and-rights). No additional third-party assets are required.

The editable hair guides in `fringe` store X, Y, Z and width in centimetres. The arcs on each card catch light across the lock. `strands` supplies the masked edges and longitudinal detail for these cards, with an opaque version for the plait. Use the hex tints on the guides to vary hair colour. Adjust the five spans of the plait’s centre line to fit a different hood or shoulder. Its weights change from the head to the chest so the brass tie and tail follow the mantle.
