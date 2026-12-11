# Sunbrand in first person

Use the [Windows and Unreal prerequisites](../README.md). From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Press R on arrival. Your hands should stay out of sight. Take Sunbrand from the left supply table with E.
2. Open Tab, highlight Sunbrand with Up or Down and press Enter or E. The pack marks it equipped and stowed. Browsing another row leaves it equipped. R in the pack, a book or conversation should do nothing.
3. Close the pack and press R. Both gloves rise into view. Walk towards the fire, turn, crouch and approach the gate. The centre should stay clear for interaction. The hands should sway with movement and stay visible against the gate.
4. Press R twice in quick succession. The motion should reverse smoothly. Press once more and wait for both hands to leave the frame. The pack still marks Sunbrand equipped and stowed.

R also selects the first owned equippable item when none is selected. Equipping another model starts it stowed. The gloves have fixed finger poses and independent arm motion. See the [echo stone](combat.md) for attacks and blocking.

## Running-game checks

`pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Inventory -CaptureInventory` drives collection, menu selection, draw, reversal and stow at a fixed simulation rate. It checks the labels players see. Inspect the 2560 × 1440 frames in `Saved/Screenshots/WindowsEditor`, including the numbered reversal sequence. The images here are reduced for review.

The centre stayed clear at rest and on the walk. The gate prompt remained readable at contact and neither glove cut through the door. The metal is dark in the table's shadow, where some banding is visible, and catches the firelight closer to the hearth. The captures sample the animation at 16:9. The sampled reversal retraced the arc without a visible jump. Other aspect ratios and unsampled frames remain unchecked.

![Drawing beside the hearth](equipment-rising.jpg)
![Idle](equipment-ready.jpg)
![Walking](equipment-stride.jpg)
![Interrupted stow and return, left to right at roughly 83 ms intervals](equipment-reversal.jpg)
![Against the gate](equipment-close.jpg)
![Stowed](equipment-stowed.jpg)

## Content and rights

`Config/DefaultGame.ini` separates the pickup mesh from the optional `HeldMesh` on each item. Supply a static mesh under the cooked `/Game/Supplies` directory, with the hand centre at the origin, the decoration facing local -X and the long axis pointing up (+Z). Each item selects a camera-relative gesture for meshes in this frame. The two gloves use Unreal first-person depth scaling and have no collision.

The gloves, close-up Sunbrand, alternate study, colour patterns and motion are original project work. They reuse the original traveller grain and dye. No external art, additional attribution or separate redistribution licence applies to these additions. The engine terms in the README still apply. The checked-in assets need no modelling tools to play. To rebuild them, put Blender 5.2 on PATH and run `pwsh -File ./Scripts/Hands/Rebuild.ps1` with the installed UE 5.8 editor.

### Disposable variant

In a disposable checkout run `pwsh -File ./Scripts/Hands/Rebuild.ps1 -Variant`. Change only Sunbrand’s `HeldMesh` to `/Game/Supplies/HeldFrost.HeldFrost` and repeat the capture command. The same pickup, selection and R controls now show the shorter blue study. Discard the checkout after inspection. The Cistern dagger uses its own mesh and thrust gesture in combat practice.

![Alternate model during the same walk](equipment-variant.jpg)
