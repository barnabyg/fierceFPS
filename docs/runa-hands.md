# Runa's supported arm

## Review in camp

With the [Windows prerequisites](../README.md#play-on-windows), launch from the repository root using PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Approach Runa on the left of the fire, between the table and the hearth. Before pressing E, look down at her lap. Expect her left fingers to curl up against the bandage on her right forearm and her right hand to relax over the opposite cuff. Watch through one whole breath (at least four seconds). Look for slivers of daylight between fingertips and cloth, fingers vanishing inside a fold or a break at either wrist. Her weight should stay on the seat, with both boots planted.

Press E to inspect the wrap in the greeting. Expect overlapping, uneven strips with a visible folded edge, rough woven fibres and an irregular stain that follows the fabric across folds. The stain should remain distinct from the shadows between fingers. Exit with Esc and move towards the table for a second, unobstructed angle. Aim just below the hands so the prompt stays clear.

## Gameplay evidence

Compare the [earlier greeting](runa-outfit/CampDialogue.png) with [the supported arm](runa-hands/CampDialogue.png) in the same 1280 × 720 Development Editor view. The [angle from the aisle](runa-hands/CampHands.png) shows the grip after closing dialogue.

The [continuous gameplay excerpt](runa-hands/grip.mp4) covers the camera move and a full breath in the greeting. It uses frames 300 through 539 at 30 fps, captured with the same hands before the new outfit was integrated. Through the rise and fall of both arms the fingertips stay against the linen and the braid clears the right hand.

Use the [Explorer still and motion commands](runa-camera.md#review-at-1280--720) to repeat these checks. The still capture returns to the aisle after closing the second conversation and saves `CampHands.png` alongside the existing matched views. The motion capture follows the first conversation instead. Run them separately because they share the same project, logs and screenshot directory.

## Editing the pose and fabric

With [Blender and the rig prerequisites](runa-rig.md#authoring) installed, close the editor and run from the repository root.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa -Part Hands
```

In [injury.py](../Scripts/Humans/injury.py), `grip` sets each wrist in centimetres and aims three segments per digit, from thumb to little finger. [The shared hand generator](../Scripts/Humans/hands.py) bakes that shape into the skin using the original finger weights. The shared bind skeleton stays unchanged. Adjust the pose here before rebuilding, since the individual finger pivots on the shared skeleton still refer to the original hand position. Both forearms follow the same chest movement during the idle.

`forearm` controls the taper under the fingers. Change the seam positions and slopes in `dressing` to vary the overlap. The turned edges have their own geometry. The strips share a texture across the arm so the stain continues from one to the next. In `linen`, adjust the flax and rust colours, stain shapes and thread relief. Blender’s bundled NumPy generates colour, tangent normal and roughness maps at import time. The game uses only the imported assets.

The hands reuse the [CC0 mesh, weights and skin texture](runa-rig.md#source-and-rights). The pose, cuff, stitches, folds and linen maps are original project work. No additional third-party art is required.
