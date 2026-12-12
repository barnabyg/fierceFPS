# Edda on the upper landing

[Watch the nine-second greeting](edda/Edda.mp4) · [Original walk](cast-baseline/Edda.mp4) · [Compare Runa and Mara](mara-rebuild.md)

## Play the lesson

From the repository root, use PowerShell 7.2+, Unreal 5.9 and the [Windows build prerequisites](../README.md#play-on-windows). The game uses the checked-in assets under `Content/Edda`.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take Sunbrand, reach [Mara’s counter](tollhouse.md), read the tally and follow the [Registry route](registry.md) past the moth. Turn beside the blank tablets and climb to the handbell.
2. From the top step, look for the silver braid above bowed shoulders. Walk close enough to see both boots under the indigo hem. Press **E**, wait for her to look up, then press **Esc**. Check that your eye height, aim and controls return.
3. Speak again, choose **Teach me the burial rite**, then leave and return. Edda should offer to repeat it. Release the counterweight and use the lift. After [tolling the bell](belfry.md), come back up. She should remember hearing the last stroke.

## Check the fitting

| [Original landing](runa-review.md) | Registry walk |
| --- | --- |
| ![Twin plaits on the old landing](runa-review/RegistryEdda.png) | ![A coiled braid and low shoulders beside the handbell](edda/Approach.jpg) |
| ![Old panel covering the lap](cast-baseline/EddaGreeting.jpg) | ![Edda’s lined cheeks, bell and both hands beside the lesson](edda/Greeting.jpg) |

The [Runa portrait](mara-rebuild/Camp.jpg) shows a small chin, raised inner brows and a fuller lower lip. [Mara](mara-rebuild/Greeting.jpg) has a much squarer jaw, long bridge and asymmetric mouth. Edda’s nose hooks lower above compressed lips, the chin tips up and there is a hollow below each cheekbone. The lines continue beneath the eyes. In the warm light, the silver locks read against the dark fillet and the stud and bell catch sharper highlights than the wool.

The clip keeps all 270 frames at 30 fps. The greeting opens just after 2 s. Both eyes close together around 2.8 s and again around 5.8 s. By 8 s the prompt and the player’s hands are back. Watch the fingers resting over the knees as the chest lifts. The palms stay planted and the bell moves with the cape. The boot toes are at the very bottom of the approach view. The handbell beside the crate is easiest to see before speaking. The portrait favours Edda’s eyes, both hands and the reply panel.

**Development Editor.** Built from `050e70b` with the #75 changes on 12 December 2026. The first pair uses the same Registry route and room. The earlier greeting and clip use the relic-first approach, about 4 cm away. The original room lights, D3D12 SM5, Epic (3), 1280 × 720, silent fixed 60 Hz and frame numbers follow the [cast guide](cast-guide.md#repeat-a-view). Run `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Edda` for this short walk, with FFmpeg 9.0.2 on PATH. Use `-CaptureCast Crossing` to match the original relic-first approach exactly.

| Frame | Location in cm | Pitch, yaw | Horizontal field |
| --- | --- | --- | --- |
| 30, original Crossing | 5094.73, −2494.22, 514.15 | −20.44°, 55.53° | 90° |
| 30, Registry | 5096.43, −2497.74, 513.91 | −20.12°, 56.81° | 90° |
| 120, settled portrait | 5124.27, −2476.35, 501 | −31.98°, 40.34° | 65° |

**Player checks.** Both Registry and Belfry passed in the Development Editor. Registry exercises leaving without learning, moving in for the greeting, returning to the same viewpoint and aim, repeating the lesson and riding the lift. A Bell Cistern retry resets the lesson and the brake. A keeper retry preserves the lowered lift and the lesson. Belfry checks the outcome greeting and its reset after defeat.

## Rebuild or adapt Edda

Close the game and editor. Add Blender 5.2.2 to PATH and use the [shared authoring prerequisites](runa-rig.md#authoring). From the repository root run

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Edda
```

Start with [Edda.json](../Scripts/Humans/Edda.json). The [version 1 settings](runa-rig.md#version-1-choices) still apply. Rebuild the full figure for a new pose, body proportions, age, dress or a finish shared by multiple parts. Inspect the fit again after any such change.

| Setting | Effect |
| --- | --- |
| `shape.age` | Optional 0–1, default 0. [Mature profile and skin](../Scripts/Humans/age.py) reshape the nose, cheeks, chin and lips on the base target. The face and hand maps gain fine folds and mottling. Edda uses 1. Adjust `skin.lines` separately. |
| `hair.style` and `accessories` | [Coil](../Scripts/Humans/coil.py) uses `"coil"` without a cap or hood. The optional `"fillet"` requires the coil. Use `-Part Head` for a local change. |
| `layers` | Use `["dress"]` with `"resting"` arms. The [work dress](../Scripts/Humans/dress.py) replaces the trousers with a gathered lap and adds a scalloped shoulder cape and bell. The sleeves cross into Hands. |
| [Presentation](../Source/HollowVault/Presentation/Edda.h) | The shared rig supports the hands independently of the chest. Edda leans forward 9.8 cm and sits 3.7 cm lower. Her greeting runs at 0.69 tempo and one breath takes about 5.9 s. Edit [motion and portrait](speaker-presentation.md#set-a-speakers-pose-and-camera) in the JSON, rebuild with `-Part Presentation` and recompile. |

**Source and rights.** The hm08 body, rig, eye and skin sources are the same [CC0 data and hashes](runa-rig.md#source-and-rights) as Runa. Sculpt offsets, surface treatments, hair, fillet, bell and textiles are original project work. The [project and engine terms](runa-rig.md#source-and-rights) continue to apply. The shared generator supplies the seat, boots, sleeve folds, articulated hands, lashes, wool, leather, brass and fitted motion. Registry scenery and the moth remain independent of this rebuild. A separate Blender export and Unreal import reproduced the six moth and scenery assets without Edda.

**Effort.** Initial inspection and the failing Registry check started around 13:36. The definition, sculpt, hair, dress and camera took shape from 13:39 to 13:42. Two fitting reviews through 13:49 lightened over-dark age spots, adjusted the lap under the left thumb, cleared a wisp from the fillet and seated the bell cord against the cape. Those intervals also included editing the shared generator, packing the hand atlas and checking contacts in Blender. No separate hands-on timer was available. The three unattended art builds took about 25, 28 and 34 seconds. Game checks and recording ran separately, overlapping some editing. The shared generator also exported Mara and Runa in isolation without replacing their game assets. These intervals do not establish a percentage saving.
