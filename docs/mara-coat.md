# Mara’s tally chain

[Watch the greeting](mara-coat/Mara.mp4) · [Earlier fitting](mara-seat/Mara.mp4) · [Original clerk](cast-baseline/Mara.mp4)

## Walk to the counter

Use the [Windows prerequisites](../README.md#play-on-windows) including PowerShell 7.2+, Unreal 5.9 and its C++ tools. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take the Rowan tonic and Sunbrand at camp. Follow the [Tollhouse route](tollhouse.md). Face the notched board with the FARES sign to your right, look down until **Read boarding tally** appears and press **E**. Expect twelve passengers. Close it and read it again.
2. Walk around the short end on your left. Aim at Mara. Check the sleeve folds at the elbows and the pale cuff inside each leather band. Open the conversation and watch the brass links while she breathes. The ends should stay fastened to the shoulder tab and second button. Her fingers should stay on the trousers clear of the board. Ask about the names, close with **Esc** and check that the same aim returns. Talk again.
3. Return to **FARES** and trade. Buy one Rowan tonic for eight of the ten starting marks. Sell one for four marks. Reopen the counter and check that you have six marks and the tonic is back in stock.

![The boarding tally prompt from the front](mara-coat/Counter.jpg)

## Compare the fitting

| [First fitting](mara-seat.md) | Coat and hands |
| --- | --- |
| ![Earlier side prompt](mara-seat/Approach.jpg) | ![Sleeve seams, bands and finger contact from the same side](mara-coat/Approach.jpg) |
| ![Earlier greeting](mara-seat/Greeting.jpg) | ![Tally chain, turned collar and resting hands](mara-coat/Greeting.jpg) |

The captures use `950b701` plus #73, Win64 Development Editor gameplay, Unreal 5.9, D3D12 SM5, Epic (3), 1280 × 720, fixed 60 Hz and the existing Tollhouse lights. They isolate the clothing and hands with the #71 head. Repeat the [Mara walk](cast-guide.md#repeat-a-view). Compare frames 30 and 130 at the [same camera positions](mara-seat.md#compare-the-first-fitting). The extra front still used a temporary screenshot step 0.35 s after the tally prompt. Reproduce it by centring the reticle on the board as in step 1.

**What changed.** From the front the brass curve is visible just above all twelve strokes. From the side the sleeve seam leads into the folds at the elbow. In the portrait the running stitches and button rims separate from the matte cloth. The first pass exposed red wool through the collar and lost part of the shoulder tab in the sleeve. Deepening the collar overlap and refitting the tab to the shoulder resolved both. The tag is small enough that its three grooves are hard to count at approach distance.

**Contact.** A fit check in Blender found a gap of about 8 mm under the left thumb in the original pose. After adjusting the individual bends the nearest point of each fingertip sat within about 2 mm of the trouser surface, allowing some compression into the folds. In the nine-second clip at 30 fps, check the nearer fingers at 1 s, the links and hands together at 3–7 s and the return to the side view after 8 s. No visible sliding or movement through the counter.

Across frames 90–210, both sets of fingers held position while the tab and lapel each moved 3 pixels vertically. This is an image check. For each uncompressed frame we compared small greyscale patches around each feature to frame 130, choosing the whole-pixel offset within ±6 pixels with the lowest mean absolute difference. It cannot resolve motion below a pixel or measure depth.

**Play checks.** Tollhouse passed repeated tally reading, talking, following both leads and returning to the original aim. TradeBuy, TradeSale and TradeRetry passed separate counter selection, purchase and resale, stock changes and restoration at retry. The shared editor binaries, logs and save directories require sequential walks in this checkout. These captures cover the development build. Combined head and costume review and packaging are separate steps.

## Rebuild one part

Use [Blender 5.2.2 and the shared import prerequisites](runa-rig.md#authoring). Close the editor first. From the root, run either line in PowerShell 7.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara -Part Outfit
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara -Part Hands
```

- **Outfit** builds the [collar, stitched lapels, tab, buttons and links](../Scripts/Humans/coat.py). In [Mara.json](../Scripts/Humans/Mara.json), adding `tally-chain` to `accessories` requires `coat` in `layers`. Omit the accessory for a plain coat. The chain follows the chest and spine with the coat. It has no separate physics simulation.
- **Hands** builds [asymmetric finger curls and layered cuffs](../Scripts/Humans/resting.py) using the existing palms, finger articulation and forearm attachment. The coat layer affects both parts. Use a full rebuild after changing layers, proportions, pose or finishes shared with the head.
- **Materials** reuse the shared 18 cm swatches. Mara’s brass has lighter tarnish and more polish than [Runa’s clasp](runa-review/CampDialogue.png) with wear 0.31 and roughness 0.23 versus 0.8 and 0.28. A darker seat and bright rolled rim distinguish each button from the wool. Runa’s definition and assets are unchanged.

The new tailoring, fittings and pose work are original to the project. The [existing CC0 MakeHuman sources and redistribution terms](runa-rig.md#source-and-rights) apply to the hands. All required [Unreal assets](../Content/Mara) are tracked. No other source art was used.

**Artist time, 12 December 2026.** The fitting interval ran from about 13:06 to 13:12, including the modelling, checking finger contact and revising the collar and shoulder tab. Including export, the two successful Outfit rebuilds took 18 s and 17 s. Hands took 20 s. These ran alongside the work. Further time went into a temporary screenshot marker, gameplay review and writing up the comparison. No separate hands-on stopwatch was used. An isolated `MaraNoCoat` rebuild rejected the chain without its coat before import, naming both choices.
