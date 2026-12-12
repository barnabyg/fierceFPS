# Runa’s attention

With the [Windows prerequisites](../README.md#play-on-windows) installed, launch from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

## Review walk

Walk between the table and fire, aim down at Runa and wait six seconds at the talk prompt. Expect Runa to lift her gaze and meet yours. Keep watching the fingers under the bandage as she breathes.

Press E. Expect a slight change in posture as she acknowledges you. Wait seven seconds. Check that both eyes close and reopen together at least once, and that her gaze briefly moves and returns. Check the scarf against the neck, the braid over the mantle and both cuffs. Her palm and fingers should follow the wrap through a full breath, with no movement at the seat or boots.

Choose the mural question. The view should stay still, with no new greeting gesture. Press Esc and watch her settle back. Press E and immediately Esc, then reopen. Ask about the Namesake, return and choose Leave. Check for the original view and walk around to the bucket side. She should turn only partway towards you. Repeat the greeting here, then back away and check she stops following you.

## Gameplay evidence

The [continuous Explorer recording](runa-motion/attention.mp4) uses the Windows package at `dc592b5`. It includes all 683 game captures at 30 fps, from the approach to the return to play. From 4.5 to 10.4 seconds the prompt sits below the wrapped arm, leaving the supporting fingers visible for a full breath. The view closes in at about 10.5 seconds. [Frame 439](runa-motion/Blink.png) shows both lids closed at 14.63 seconds. Check the fingers and braid from 12 to 16 seconds, the mural answer around 18 seconds and the return to the aisle after 21 seconds. See the [packaged review](runa-review.md) for the matched stills.

Compare the [packaged bucket approach](runa-review/CampOblique.png) with the earlier 1280 × 720 Development Editor captures [before](runa-outfit/CampOblique.png) and [after](runa-motion/CampOblique.png) adding the head turn. Both earlier images predate the lower prompt. Use the [still and motion commands](runa-camera.md#review-at-1280--720) with `Package` to repeat the current walk. The two-speaker test also holds the greeting for seven seconds before checking both answers, immediate cancellation, reopening, Leave and Tor. The exact blink frames vary with game startup.

## Editing the motion

Use the [speaker preset](speaker-presentation.md#set-a-speakers-pose-and-camera) to adjust Runa’s gaze, posture or timing independently. Changes to the shared curves below affect all fitted speakers.

The curves and poses are original project work in [VaultRuna.cpp](../Source/HollowVault/VaultRuna.cpp). They drive the existing [seated rig](runa-rig.md) at runtime. No new art, animation files or downloads are needed. Edit the source and run the launch command above with the game closed. The build recompiles the animation code.

- `Attention` moves towards the current conversation state. Change the entry and return rates to adjust how long the shoulders take to lift and settle. Both arms inherit the same chest movement. Keep that shared motion to preserve the grip.
- `Focus` follows the local player’s viewpoint relative to the seat. Adjust the angle and distance limits here. The eyes move sooner than the chin. The neck takes a third of the turn and the head takes the rest.
- `Blink` gives the start times in seconds and the closure curve. The lids rotate in opposite directions around the eyes. Tune their end angles together and check for exposed iris, eyelashes passing through skin and gaps at both corners. For changes to skin weights, see [the face rebuild](runa-face.md#editing-and-rebuilding).

The blink, glance and four-second breath use elapsed game time. Asking another question or tapping Escape during entry leaves those cycles running.
