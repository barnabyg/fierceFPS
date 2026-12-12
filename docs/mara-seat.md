# Mara at the fare counter

[Watch the new greeting](mara-seat/Mara.mp4) · [Compare the original](cast-baseline/Mara.mp4)

## Try the counter

With the [Windows prerequisites](../README.md#play-on-windows) including Unreal 5.9, its C++ toolchain and PowerShell 7.2+, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Talk to Runa by the fire. Check her raised eyes, teal hood and bandaged arm. Follow the [walk to the Tollhouse](tollhouse.md) and turn towards the shelves.
2. Move around the short end of the counter and aim at the clerk in the pale cap. Press **E**. Expect her to look up, both hands on her knees and the replies to the left. Leave with **Esc**. Check the original aim, move and look around.
3. Read the notched board out front. Speak to Mara again and expect her to mention twelve fares. At the **FARES** sign choose **Trade with Mara**. A Rowan tonic costs eight of the ten starting marks. Close and reopen the counter and check two marks remain and the tonic is sold out.

## Compare the first fitting

| [Original clerk](cast-guide.md#match-the-camera) | Seated rig |
| --- | --- |
| ![Original side approach](cast-baseline/Mara.jpg) | ![Cap, turned lapels and hands at the same prompt](mara-seat/Approach.jpg) |
| ![Original side greeting](cast-baseline/MaraGreeting.jpg) | ![Conversation across the counter](mara-seat/Greeting.jpg) |

Win64 Development Editor at `921b2e6` plus #71, Unreal 5.9, D3D12 SM5, Epic (3), 1280 × 720, unchanged Tollhouse lights, silent fixed 60 Hz. Reproduce with the [Mara capture](cast-guide.md#repeat-a-view). Both takes use frame 30 at (4056.86, −1595.31, 154.15) cm, pitch −19.46°, yaw −1.76°, FOV 90°. At frame 130 (after the blink at 120) the new portrait settles at (4210, −1478, 160) cm, pitch −39.81°, yaw −112°, FOV 63°. The earlier camera stayed beside the clerk.

**Contact and attention.** The first fit left a gap of about 2 cm between palms and trousers. Lower wrists, a stronger finger curl and anchoring the relaxed forearms to the pelvis keep the hands down while the sleeves bend. Lowering the lens by 24 cm and lifting the peak gave a clearer look at the eyes. The 270-frame clip preserves simulated time at 30 fps. The talk prompt clears the folded sleeves. The greeting starts around 2.2 s. Both eyes blink inside the frames around 4 s, and the hands stay against the knees through the answer at 7.4 s. At 8 s the original aim and sword return. The boots sit deep in shadow at this approach.

**Play checks.** Tollhouse checks the tally twice, the twelve-fare greeting and both leads. It also checks a closer viewpoint and the return of position and aim. TradeBuy, TradeSale and TradeRetry cover separate counter selection, payment, stock, protected goods, resale, the initial greeting and checkpoint restoration. Belfry checks the greeting about Ivar after the rite. All passed, along with Explorer. [Runa in camp after the build](mara-seat/Camp.jpg) keeps her lifted gaze, teal hood, clasp and supported arm. Her assets are unchanged. The combined Windows package is a separate check.

## Rebuild and edit

Playing uses [checked-in assets](../Content/Mara). To regenerate, close Unreal, add Blender 5.2.2 to PATH and follow the [shared prerequisites and staging instructions](runa-rig.md#authoring). From the repository root run

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara
```

[Mara.json](../Scripts/Humans/Mara.json) uses the shared young target, slightly broader lower jaw, more projecting nose, fuller cheeks, asymmetric brows, warmer complexion and dark swept hair. The shared seated figure supplies the seat, eyelids, fingers, sleeves, boots, belt and skinning. Wool, hide and brass use local versions of the existing swatches. The [presentation preset](../Source/HollowVault/Presentation/Mara.h) sets a 13° upward bind pitch, faster turns and blinks, slower breathing and the two palm positions for portrait visibility. Edit [motion and portrait](speaker-presentation.md#set-a-speakers-pose-and-camera) in the JSON, rebuild with `-Part Presentation` and recompile. Targeting, the counter, the tally and room lights are unchanged.

- Use `-Part Head` for [cap and spectacles](../Scripts/Humans/millinery.py). Add `cap` to layers instead of the hood. The band holds the temple locks back. The `spectacles` accessory follows the eyes in the bind pose and moves with the skull. The openings are clear, with no lens surface. The crown and hair adjustment used an independent Head rebuild.
- Use `-Part Outfit` for [lapels, facing and buttons](../Scripts/Humans/coat.py). Use `-Part Hands` for the [finger curl or cuffs](../Scripts/Humans/resting.py). Rebuild all when adding the `coat` layer, changing pose, shifting wrists, changing proportions or changing a finish used across parts.
- Fine facial work and the tally chain follow in #72 and #73. This is the initial seated fitting.

The cap, wire frames, coat pattern, pose changes and camera are original project work. The same [CC0 MakeHuman inputs, credits and redistribution terms](runa-rig.md#source-and-rights) apply. No additional external art or likeness was used.

**Effort on 12 December 2026.** The first working interval (12:52–12:57) included reading the shared settings, adding the player-view check, hooking up the actor and modelling the new pieces. Three rounds of fitting and gameplay inspection followed through 13:04. The two unattended full rebuilds took 22 and 23 seconds, the Head pass 20 seconds. The final offscreen walk and encode took about 90 seconds. Work overlapped automated runs. Separate hands-on minutes for modelling and tooling were not measured.
