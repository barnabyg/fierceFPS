# Tor at the wreck

[Watch the greeting and return to play](tor/Tor.mp4) · [Switch speakers in the test room](dialogue.md) · [Original Crossing clip](cast-baseline/Tor.mp4)

## Visit the ferry

Use PowerShell 7.2+, Unreal 5.9 and the [Windows build prerequisites](../README.md#play-on-windows). From the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take Sunbrand and follow the [Tollhouse walk](tollhouse.md) through the intake. Drain the lock and follow the deck towards the stern. Look across the planks for a broad green cape and a turned-up brim. Approach from the oar side, then step across to the other side before speaking.
2. Press **E** and wait. The ferryman should straighten, blink and look up beneath the brim. Both palms should stay against his knees. The chest, head and beard should move together above the belt, with his feet and seat still. Check the reply panel clears his eyes and hands.
3. Press **Esc** and check that your aim, movement and the talk prompt return. Speak again and ask where the roll came to rest. Leave, walk to the bow seat, pick up the passenger roll and read it from **Tab**. Look for Ivar at the end of the twelve names.

## Compare the same walk

| Before | Fitted Tor |
| --- | --- |
| ![Original prompt with the hands sunk into the knees](tor/Before.jpg) | ![The upturned storm brim, weathered face and two braced palms](tor/Approach.jpg) |
| ![Old conversation covering the left shoulder](tor/BeforeGreeting.jpg) | ![Tor lifts his chin above the waxed cape while the reply stays clear](tor/Greeting.jpg) |

Both runs follow **Ferry**, first from `eadf9f6` and then from `193c528` with the Tor changes. The shorter walk reaches the wreck 4 cm closer than [Crossing](cast-guide.md#match-the-camera). Recorded 12 December 2026, Win64 Development Editor, Unreal 5.9, original lights, D3D12 SM5, Epic (3), 1280 × 720, fixed 60 Hz, silent. Run `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Tor` with FFmpeg 9.0.2 on PATH. Each second of the clip contains 30 consecutive samples of alternate game frames.

| Frame | Camera in cm | Pitch, yaw | Horizontal field |
| --- | --- | --- | --- |
| 30, both approaches and 120, old greeting | 2257.20, −3528.70, 97.10 | −27.58°, −92.73° | 90° |
| 120, fitted greeting | 2238, −3550, 52 | −23.81°, −101.09° | 69° |

**Fit.** At the prompt the brim curves up above the nose and falls behind the ears. The prompt crosses the lower legs, so look down or step back to inspect the boots. In the greeting the cheek flush sits below the grey brows and the ridge bends back towards the nose tip. The raised lip, leather band and brass studs catch separate highlights. The broad, wet shoulders reflect more light than the trousers. A short cape sheds over the upper sleeve gathers.

**Motion.** Watch the change from the high deck view to eye level around 2.6 s. Both eyelids close around 4.3 s. His chin and hat lift clear of the collar while the palms stay put. By 8 s the talk prompt, player hands and initial view are back. In the first fitting the right fingertips sank into the wool. Raising the wrists and changing the grip reduced the deepest sampled vertical overlap from 2.5 cm to about 4 mm in the Blender bind pose.

**Player checks.** Ferry covers asking about the bow seat, leaving twice, reading the roll, returning through the hatch, a Bell Cistern retry and finding the roll again. Dialogue switches from Runa to [Tor](tor/Switch.jpg) and back to Runa. It checks that Tor gets his own close view, that the player stays still through his reply and that dismissal restores aim and controls. Check individual timing in the [two-speaker room](dialogue.md). Only the person addressed should raise their head in greeting. The other can still track a nearby visitor.

## Rebuild the ferryman

Close the game and editor. With Blender 5.2.2 on PATH and [the shared prerequisites](runa-rig.md#authoring), run this command from the repository root.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Tor
```

[Tor.json](../Scripts/Humans/Tor.json) selects the neutral hm08 body, 1.23 shoulder breadth, 1.30 jaw and 0.65 age. Use the [version 1 settings](runa-rig.md#version-1-choices) plus the following options.

| Setting | Effect |
| --- | --- |
| `shape.crook` | Optional −1 to 1, default 0. Offset the bridge and turn the tip slightly back. |
| `hair.style` | `beard` adds the [brows, sideburns, moustache and beard](../Scripts/Humans/ferryman.py) fitted to the neutral head. Use `-Part Head` for a local change to these, the nose or the brim. |
| `pose.arms` | `braced` moves the wrists independently and curves the left fingers over the further knee. The rig holds both forearms still while the elbows take up the breath. |
| `layers` | [Oilskin](../Scripts/Humans/oilskin.py) uses `oilskin` with braced or resting arms, no bag and only the optional `storm-brim`. The brim fits the beard or bare head without other headwear. |
| `finishes.oilskin` | Required for coat or brim. The [oilskin surface](../Scripts/Humans/surfaces.py) uses the standard tint, wear, detail and roughness controls. Rain trails lower roughness and salt collects at the folds. Rebuild the entire figure for this finish, coat, pose or proportions. |
| [Presentation](../Source/HollowVault/Presentation/Tor.h) | Tor rests looking to one side. His breath takes 5 s and the blink clock runs at 0.83 speed with a 2.6 s phase offset. Edit [motion and portrait](speaker-presentation.md#set-a-speakers-pose-and-camera) in the JSON, rebuild with `-Part Presentation` and recompile. |

**Reuse and rights.** The [CC0 sources, hashes and redistribution terms](runa-rig.md#source-and-rights) cover the shared body, skin, eyes and rig. Tor uses the existing fitted eyelids, maturity treatment, hair fibres, hand articulation, bent sleeves, boots, crate, leather, wool, brass and attention controller. The broken bridge, beard, hat, braced pose, waxed coat, straps and belt are original project work. The ready-to-cook meshes and materials live in `Content/Tor`. The crab authoring scripts no longer supply any of his clothes.

**Effort.** Inspection and baseline began at 13:59. The face, beard, hat, clothing and first fitting took shape from 14:01 to 14:05. Wrist contact, finger curl, brows, beard edges and placket adjustments continued intermittently through 14:13. The same interval included generator, camera and Dialogue test work. No separate hands-on timer was available. The unattended full art builds took about 26 and 23 seconds. A final Head rebuild removed duplicate brows and took 22 seconds. Gameplay captures ran separately and overlapped edits. The shared generator also exported Runa, Mara and Edda in isolation without replacing their game assets.
