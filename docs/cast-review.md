# The cast in the Windows game

Compare each approach or encounter across a row. For speakers, the second row shows the settled greeting. The left column uses [the accepted Runa](runa-review.md) and the [original cast walks](cast-guide.md). The right column shows the fitted cast. The silent clips run at normal speed. Select an image to inspect the full 1280 × 720 frame.

| Speakers | Creatures | Review notes |
| --- | --- | --- |
| [Runa](#runa) · [Mara](#mara) | [Vault hound](#vault-hound) · [Oathbound sentinel](#oathbound-sentinel) | [Play the game](#play-the-game) · [Build and cameras](#build-and-cameras) |
| [Edda](#edda) · [Tor](#tor) | [Root wisp](#root-wisp) · [Keeper](#keeper) | [Player checks](#player-checks) · [Frame times](#frame-times) |
| [Rebuild a speaker](#rebuild-a-speaker) | [Ink Moth](#ink-moth) · [Silt Crab](#silt-crab) · [Bell Warden](#bell-warden) | [Shared surfaces](#shared-surfaces) · [Effort](#effort) |

## Play the game

Use the [Windows prerequisites](../README.md#play-on-windows), including Unreal 5.9, Visual Studio and PowerShell 7.2+. From the repository root, this builds a Windows Development package, runs the relic-first journey and opens a new game in Hollowmere. The package uses the tracked artwork. No art tools are needed.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.RelicBelfry -Launch
```

**A short check.** Take the road down through the barrow. Speak to Runa beside the table with **E** and leave with **Esc**. Repeat from the bucket. Her eyes and supporting hand should stay beside the replies. Your view and movement should return on exit. Take Sunbrand, draw with **R**, set the mural to pine, sun and waves, then sidestep the hound at the bell. Turn left into the [Tollhouse](tollhouse.md). Read the twelve notches and talk to Mara at the end of the counter. The tally and conversation should have separate prompts. Check for her clues about the Flooded Lock and the Registry.

**For the rest of the cast**, take the [Registry](registry.md) and [Flooded Lock](tollhouse.md#flooded-lock-and-ferry-grave) branches. Learn the rite above the moth and find the roll beyond the crab. Shelter in the [belfry](belfry.md) and toll the bell. Return to the cistern and follow the [armoury and chapel route](routes.md) past the sentinel and wisp to the bridge and keeper. Compare the other bridge party on a fresh direct run.

## Speakers

### Runa

[Accepted walk](runa-motion/attention.mp4) · [Greeting and exit](speaker-presentation/Runa.mp4) · [Bucket approach and grip](speaker-presentation.md#compare-the-views) · [Rebuild](runa-rig.md#authoring)

| Camp · accepted | Shared rig |
| --- | --- |
| ![Hood and supporting hand above the prompt](runa-review/CampExplorer.png) | ![The same silhouette from beside the table](speaker-presentation/CampExplorer.jpg) |
| ![Runa by the fire with her injured arm](runa-review/CampDialogue.png) | ![Both eyes, clasp, braid and bandage beside the replies](mara-rebuild/Camp.jpg) |

**Pass.** Firelight still picks out the teal hood, rust scarf and small chin. Her eyes lift before her head. The wrapped forearm and supporting fingers rise together without a gap. Both remain clear of the replies from either side. After the answer the camera returns to the table.

### Mara

[Original](cast-baseline/Mara.mp4) · [Greeting and exit](mara-rebuild/Mara.mp4) · [Spectacles](mara-face.md) · [Coat and hands](mara-coat.md)

| Tollhouse · original | Fitted clerk |
| --- | --- |
| ![Clerk seen side-on across the counter](cast-baseline/Mara.jpg) | ![Pale cap and russet sleeves at the corner of the counter](mara-rebuild/Approach.jpg) |
| ![Clerk stays in profile beside the panel](cast-baseline/MaraGreeting.jpg) | ![Brass spectacles and chain, both hands resting beyond the counter edge](mara-rebuild/Greeting.jpg) |

**Pass.** The approach keeps the tally clear. The closer view reveals the angular chin, longer nose and lower brows behind the brass rims. Both eyes sit inside the rims through the turn. Her lids close cleanly. The chain rises with the wool while the cuffs stay over the wrists and fingers rest on the knees. Check her boots from another angle as the counter casts a deep shadow.

### Edda

[Original](cast-baseline/Edda.mp4) · [Greeting and exit](edda/Edda.mp4) · [Rebuild](edda.md#rebuild-or-adapt-edda)

| Counterweight Shaft · original | Bell tender |
| --- | --- |
| ![Twin plaits beside the handbell](cast-baseline/Edda.jpg) | ![Coiled silver braid over a low cape and long indigo dress](cast-review/Edda.jpg) |
| ![The panel cuts across one braid and the lap](cast-baseline/EddaGreeting.jpg) | ![Hollow cheeks, studded fillet and both hands beside the lesson](cast-review/EddaGreeting.jpg) |

**Pass.** The forward lean gives way to a slow upward look. A hooked nose, compressed mouth and deep-set eyes distinguish her from Mara. The bell catches a sharper highlight than the cape and follows it as she breathes. Her fingers stay on the gathered lap above the prompt. The lesson leaves both hands visible.

### Tor

[Original](cast-baseline/Tor.mp4) · [Greeting and exit](tor/Tor.mp4) · [Switching from Runa](tor/Switch.jpg) · [Rebuild](tor.md#rebuild-the-ferryman)

| Ferry Grave · original | Ferryman |
| --- | --- |
| ![Wide hat over the old seated pose](cast-baseline/Tor.jpg) | ![The brim, broad cape and belt stand out against the wreck](cast-review/Tor.jpg) |
| ![Original reply beside Tor at deck height](cast-baseline/TorGreeting.jpg) | ![Weathered cheeks, visible eyes and two braced hands beneath the waxed cape](cast-review/TorGreeting.jpg) |

**Pass.** The raised brim clears both eyes. His crooked nose and flushed cheeks remain readable above the beard. The head and brim turn together above broad, reflective shoulders. The hands stay spread against the darker trousers through the reply and return. The prompt covers his shins, so step back to inspect the boots.

## Creatures

### Vault hound

[Original](cast-baseline/Hound.mp4) · [Scrape, spring and landing](Hound.mp4) · [Bridge approach](HoundBridge.jpg) · [Rebuild](hound.md#rebuild)

| Bell Cistern · original | Fitted hound |
| --- | --- |
| ![Dark forefeet beneath the old mask](cast-baseline/Hound.jpg) | ![Pale claws set against the causeway as the mask drops](HoundScrape.jpg) |
| ![Old straight hind leg](cast-baseline/HoundRecovery.jpg) | ![The brindled flank over flexed legs after landing](HoundRecovery.jpg) |

**Pass.** The [updated editor clip](hound.md#matched-review) includes the shorter final step into the warning. At frame 110 the near toes hold against the stone as the shoulders dip. The mask hides the far paw briefly. Watch the jaw open and the legs reach around 4 s, then the hocks fold by frame 130. The pale muzzle and feet still stand out under the bridge shadow where the pelt darkens.

### Oathbound sentinel

[Original](cast-baseline/Sentinel.mp4) · [Guard, swing and opening](sentinel-review/Sentinel.mp4) · [Bridge guard](sentinel-review/Bridge.jpg) · [Rebuild](sentinel-review.md#rebuild-the-suit)

| Forge · original | Layered suit |
| --- | --- |
| ![Guard in the dark aisle](cast-baseline/Sentinel.jpg) | ![Comb, steel shoulder and bright wheel on the shield](sentinel-review/Guard.jpg) |
| ![Old body after the overhead stroke](sentinel-review/PreviousRecovery.jpg) | ![Lowered guard exposing the breastplate](sentinel-review/Recovery.jpg) |

**Pass.** Between guard (8) and recovery (62) the cap overlaps the moving arm. The cuff stays with the fist through [the overhead stroke](sentinel-review/Raise.jpg). Fire picks out the edges on the left. The player's block briefly cuts across the arm. The lowered shield makes the opening clear even before the hit message. The same crest and wheel read on the bridge.

### Root wisp

[Original](cast-baseline/Wisp.mp4) · [Charge, release and recoil](wisp-review/Wisp.mp4) · [Bridge flight](wisp-review/Overlook.jpg) · [Rebuild](wisp-review.md#rebuild-the-wisp)

| Root Chapel · original | Curling calyx |
| --- | --- |
| ![Pale spikes framing the heart](cast-baseline/Wisp.jpg) | ![Curled tips around the charge at the top of the stair](wisp-review/Charge.jpg) |
| ![A spot of light left of the stairs](cast-baseline/WispSeed.jpg) | ![Blue spiral moving away from the closing cup](WispFlight.jpg) |

**Pass.** Against the warm doorway, the tips open around the bright heart (112). After the flash the tips fold back towards the collar. The next seed passes left (256), clear of the smaller core. On the [bridge](wisp-review/Bridge.jpg) the glow leaves the pier edges and nearby armour legible.

### Keeper

[Original](cast-baseline/Keeper.mp4) · [Wake, pursuit and sweep](keeper-review/Keeper.mp4) · [Rebuild](keeper-review.md#rebuild-the-keeper)

| Burial hall · original | Mask and shroud |
| --- | --- |
| ![Original keeper beneath the eclipse](cast-baseline/Keeper.jpg) | ![Ivory antlers, gold brow and layered cuffs above the hovering hem](cast-review/Keeper.jpg) |

**Pass.** Compare the tines against the eclipse at frame 100. The mask leads the floating pleats down the aisle. The player's block crosses the chest, but both wrists emerge from the cuffs for [the warning](keeper-review/Warning.jpg) around 5 s. The raised hands sweep down and separate. The top bar overlaps the antlers up close. The eyes stay visible.

### Ink Moth

[Original](cast-baseline/Moth.mp4) · [Folded wings through the return to flight](moth/Moth.mp4) · [Rebuild](moth.md#regenerate-the-artwork)

| Registry · original | Dive and landing |
| --- | --- |
| ![The old mark runs beyond the view](cast-baseline/MothShadow.jpg) | ![A gold line follows the ink across the flagstones](cast-review/MothShadow.jpg) |
| ![Yellow rings above the flat cream panels](cast-baseline/Moth.jpg) | ![Cream and teal wings spread around a segmented abdomen](cast-review/Moth.jpg) |

**Pass.** The folded V opens overhead. At 49 the player's fingers overlap one tip of the mark. At 88 four eyespots fill that outline. The wings hinge at the ruff as the body pitches down and settles. The linked Registry clip delays the player's first hit so the moth can lift again at 5.3 s.

### Silt Crab

[Original](cast-baseline/Crab.mp4) · [Pincer rise, snap and flank](crab/Crab.mp4) · [Rebuild](crab.md#rebuild-one-animal)

| Flooded Lock · original | Segmented shell |
| --- | --- |
| ![Pincer raised over the shell](cast-baseline/Crab.jpg) | ![Ivory teeth and orange wrist standing clear of wet plates](cast-review/Crab.jpg) |
| ![Amber slits under the old shell](cast-baseline/CrabGills.jpg) | ![Separate gill folds under the lifted brass rim](cast-review/CrabGills.jpg) |

**Pass.** The ivory fingers open above the guard (37). Follow the orange joint in the [closer snap](crab/Snap.jpg) at about 1.7 s. The linked Crab walk turns during the dodge to keep it in view. The original Crossing camera looks away briefly. Listen for the two taps during live play. From the flank (64), four tips meet the floor and the rim lifts clear of the amber gills.

### Bell Warden

[Original](cast-baseline/Warden.mp4) · [Shelter, peal and recovery](warden-review/Warden.mp4) · [Rebuild](warden-review.md#rebuild-the-warden)

| Mourning Belfry · original | Recast bronze |
| --- | --- |
| ![High striker above the old warning ring](cast-baseline/Warden.jpg) | ![The crown and descending arm above the tight ring](cast-review/Warden.jpg) |
| ![Wave reaching a pier](cast-baseline/WardenPulse.jpg) | ![Expanding amber wave against the stone floor](cast-review/WardenPulse.jpg) |

**Pass.** The crown, rivets and green seams distinguish this heavy bronze figure from the forge guard. After the [lift](warden-review/Lift.jpg) the elbow opens and the wrist leads the drop (358). The clapper crosses the left edge of the ring. Its front arc remains clear as the wave passes the pier (375). The low arm marks [recovery](warden-review/Recovery.jpg).

## Build and cameras

On 12 December 2026 the clean source tree at `3ae3a03` produced a fresh Win64 Development package from tracked assets without rebuilding art. The in-game executable SHA-256 was `EA63BB2BD2E899F2E7B9168497C5D08DA8B4F3E7F24DE4E4666BCAD8A6FB582E`. The initial clean build exposed a name collision when Unreal compiled the crab and hound together. Renaming a local variable fixed it without changing pose calculations.

**Visual pass.** All eleven loaded with distinct surfaces and movement under the existing lights. The package used Unreal 5.9.0, D3D12 SM5, Epic (3), 100% scale and a 1280 × 720 offscreen window. The gameplay clips keep the HUD and every second frame of 60 Hz simulation at 30 fps, without audio. Flicker and idle phase can vary. The [baseline](cast-guide.md#repeat-a-view) records the original builds and capture setup.

* **Crossing.** The new stills of Edda, Tor, the keeper, moth, crab and Warden come from this package. Run `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Crossing` at the repository root with FFmpeg and libx264 on PATH. The six uncut takes in `Saved/Checks` contained 270 keeper, 110 moth, 270 Edda, 123 crab, 270 Tor and 480 Warden frames. The [approach and encounter cameras](cast-guide.md#match-the-camera) match at the listed frames. Compare Edda and Tor at frame 30, then at 120 for the new portraits.
* **Other views.** In the same package we checked [Explorer](runa-review.md#matched-gameplay), Tollhouse, Hound, Sentinel and Chapel against the earlier stills retained here. Use the [individual capture commands](cast-guide.md#repeat-a-view) with `Package` to reproduce them. Runa keeps the accepted camp camera. Mara uses frame 30 for the prompt and 130 for the portrait. The earlier portrait was at frame 120. Neither her definition nor her installed artwork changed after the [clean rebuild trial](mara-rebuild.md).
* **Motion.** Links reuse the individual reviews where they show the same art and movement. Mara’s clip is packaged. The other fitted clips use Development Editor gameplay. The shorter Registry, Ferry and Guardian walks reach the subject from slightly different positions. Use the package stills for exact comparisons and the standalone clips to follow a full gesture.

| Settled portrait | Camera XYZ in cm | Pitch, yaw | Horizontal field |
| --- | --- | --- | --- |
| Runa | 747.05, −226.32, 133 | −20.50°, −84° | 57° |
| Mara | 4210, −1478, 160 | −39.81°, −112° | 63° |
| Edda | 5124.27, −2476.35, 501 | −31.98°, 40.34° | 65° |
| Tor | 2238, −3550, 52 | −23.81°, −101.09° | 69° |

## Player checks

The rendered package passed Explorer, Dialogue, Tollhouse, Hound, Sentinel, Chapel and RelicBelfry. Dialogue switched from Runa to Tor and back, kept a clear view when the middle angle was blocked and restored movement and aim. Their [breathing cycles](speaker-presentation.md#set-a-speakers-pose-and-camera) differ (4 s and 5 s). Only the active speaker takes the listening pose. The other can still follow a nearby visitor. The clips show gestures individually. No sliding contact, floating accessories or intersecting hands stood out in the visible poses. A prompt or counter can still hide the boots and seat.

Use [full verification](../README.md#verification-and-packaging) to repeat the controller scenarios in both Development Editor and packaged play. These checks cover the combined game beyond the recorded frames.

| Scenarios | What to check |
| --- | --- |
| Camp, Explorer, Dialogue | Two approaches, immediate exit, repeated replies, alternate lens and return to play |
| Tollhouse, TradeBuy, TradeSale, TradeRetry | Separate tally, talk and trade targets. A sale restores stock. Retry preserves the earlier purchase and reverses the later sale. |
| Registry, Crab, Ferry | Moth landing and award, repeat lesson, lift, shell guard, lock, passenger roll and changed state after retry |
| Hound, Sentinel, Chapel, RouteDirect, RouteChapel | Warnings, recovery hits, XP, cover, both bridge parties and a route to the treasury |
| Guardian, Keeper, Adventure, Retry | Awakening and block, gate passage, checkpoint inventory and return after defeat |
| Belfry, RelicBelfry | Pier cover, restored Warden and rope, rite, stair, outcome greetings and the relic bearing Ivar’s name |

## Rebuild a speaker

Use the [clean rebuild walkthrough](mara-rebuild.md#make-a-temporary-variant) in a disposable checkout with Blender 5.2.2 and the [authoring prerequisites](runa-rig.md#authoring). The steps cover full Runa and Mara builds, a head-only edit, validation failure, a new dye and restoration. Edit [motion and portrait](speaker-presentation.md#set-a-speakers-pose-and-camera) in the JSON, rebuild with `-Part Presentation` and recompile.

| [Temporary face and wool](mara-rebuild.md#compare-the-fittings) | [Restored from the tracked definition](../Scripts/Humans/Mara.json) |
| --- | --- |
| ![Mint cap and cuffs above a dark green coat, narrow chin and low brows](mara-rebuild/Variant.jpg) | ![Broad jaw, russet clothing and pale cap after restoration](mara-rebuild/Restored.jpg) |

The rejected jaw value of 1.8 left the last good head installed. Runa’s assets stayed unchanged. The packaged greeting above shows the restored face and russet wool. Only the review images retain the temporary look.

## Shared surfaces

Compare the 18 cm [brass swatch](../Scripts/Humans/surfaces.py) on [Runa’s clasp](../Scripts/Humans/Runa.json) and [Mara’s rims](../Scripts/Humans/Mara.json). The clasp has broad worn edges (wear 0.80, roughness 0.28). The narrow rims take a sharper glint (0.31, 0.23). The [sentinel](sentinel-review.md#reuse-for-the-bell-warden) stretches the same recipe to 23 cm on the rims (0.73, 0.28). The [keeper](keeper-review.md#rebuild-the-keeper) also borrows the wool, with a 24 cm tile, pale hems and torn pleats.

The [MakeHuman inputs and hashes](runa-rig.md#source-and-rights) cover the CC0 anatomy, eyes, brows and skin data. The fitted clothing, creature forms, procedural surfaces and motion are original project work. The linked builds above identify the editable scripts and ready-to-cook packages under [Content](../Content). The project grants no separate redistribution licence for original work. [Engine terms](../README.md#assets-and-rights) apply to Unreal assets and cooked builds.

## Effort

These are elapsed intervals recorded on 12 December 2026. The automated jobs often ran alongside editing. There was no separate stopwatch for hands-on work and no comparable original modelling time for Runa. Summing these intervals or quoting a percentage saving would misstate the evidence.

| Work | Reused and bespoke elements | Work and review interval | Examples of unattended work |
| --- | --- | --- | --- |
| [Runa](runa-rig.md#rebuild-review) | Retained her existing likeness, gaze and supported arm. Extracted the fitted body, materials and staged import. | About 17 min including shared tooling | Full art build 22 s, package and captures about 3 min |
| [Shared presentation](speaker-presentation.md) | One-off seated motion, gaze, framing and tests | About 8 min overlapping the rig work | Motion pass about 2 min |
| [Mara](mara-seat.md) | Reused seated anatomy, sleeves and motion. Fitted cap, resting hands, [face and spectacles](mara-face.md), [coat and chain](mara-coat.md). | Seat 12 min, face 13 min and coat 6 min. Face and coat overlapped. | Two full builds 22 and 23 s, head 21–22 s, outfit 17–18 s, hands 20 s |
| [Definition-only trial](mara-rebuild.md#what-the-second-speaker-cost) | Five face settings and one wool tint, no generator changes | About 2 min for values and commands | Head 20 s, variant 25 s, restoration 25 s |
| [Edda](edda.md) | Reused hand support, boots and sleeve folds. Added mature features, coil, work dress and stoop. | About 13 min through two fittings, including shared generator work | Full builds 25, 28 and 34 s |
| [Tor](tor.md) | Reused ageing, fitted eyes and seated rig. Added broken nose, beard, brim, braced hands and oilskin. | About 14 min including camera and test changes | Full builds 26 and 23 s, head 22 s |

The trial changed a face and fabric without new modelling. A different occupation or posture still needed individual work at the wrists, sleeves, headwear and camera. A shared finish that crosses parts still requires a full build.

### Record the next fitting

Copy this table into the next review. Use one row per speaker and session, plus separate rows for tools shared across speakers. Record the date, revision, artist and the scope of the starting artwork. Start and stop an active timer when switching activities. Log automated build and capture durations separately, even when they run alongside editing.

| Speaker or shared tool | Reused parts and new work | Modelling and fitting (active min) | Reusable tooling (active min) | Visual and gameplay checks (active min) | Unattended builds and captures (elapsed min) |
| --- | --- | ---: | ---: | ---: | ---: |
| Name and session | Starting assets and changes | — | — | — | — |

Use zero only for work that did not occur. Leave unknown times blank. Count each active minute once per artist and exclude unattended time from hands-on totals. Compare like-for-like starting assets, scope and acceptance checks before estimating savings.

## Frame times

We repeated the [packaged baseline](cast-guide.md#packaged-frame-times) on the same Windows 11 26H2 (26300.10251) PC, Ryzen 5 7600, GeForce RTX 3090 and driver 621.47. The two commands in that section run [MeasureCistern](../Scripts/MeasureCistern.ps1) against the package above. Run one encounter at a time and leave the GPU free. Each warm-up ran separately from the two timed repeats.

The [timer](last-crossing-review.md#packaged-encounter-measurements) samples consecutive game frames during the fight, excluding startup, route traversal and display presentation. Unreal ran D3D12 SM5 offscreen at 2560 × 1440, Epic (3), temporal AA (2), both scales 100%, with dynamic resolution, VSync, frame cap and audio off. There was no screenshot capture or fixed step. The reference budget is 1000/60 ms.

| Encounter | Run | Frames | Mean ms | P95 ms | P99 ms | Worst ms | Over budget |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Crab | Warm-up | 770 | 5.22 | 5.69 | 5.98 | 11.70 | 0 |
| Crab | 1 | 724 | 5.56 | 6.09 | 6.30 | 10.44 | 0 |
| Crab | 2 | 696 | 5.78 | 6.31 | 6.61 | 10.42 | 0 |
| Warden | Warm-up | 1,831 | 4.99 | 5.63 | 6.04 | 13.34 | 0 |
| Warden | 1 | 1,840 | 4.97 | 5.61 | 5.93 | 13.20 | 0 |
| Warden | 2 | 1,816 | 5.03 | 5.75 | 6.10 | 12.90 | 0 |

**All 5,076 frames in the four measured repeats met the 16.67 ms budget.** The warm-ups also stayed within budget. The mean increased slightly in both encounters. With only two repeats per encounter, these runs cannot establish a typical cost across machines.

**Crab.** The two means rose from 5.36 and 5.38 ms to 5.56 and 5.78 ms. Stage means increased across the approach, sidestep and flank, with no single stage explaining the change. The slowest frame was the third sample after turning to the flank in stage 4, just as in the original three runs. The repeat peaks fell from 11.07 and 12.22 ms to 10.44 and 10.42 ms. Both 99th percentiles also fell. The timer measures the entire frame and cannot isolate the cost of the new shell.

**Warden.** The two means rose from 4.86 and 4.88 ms to 4.97 and 5.03 ms. The slowest frame in each run came just after leaving the pier in stage 3. Both 99th percentiles fell below the earlier 6.37 and 6.45 ms. The previous single 17.01 ms frame did not recur.

**A brief hitch in the Registry.** Outside the Warden sample, the relic-first route also logged the Ink Moth. The warm-up peaked at 14.52 ms. Each repeat had one frame above budget (16.87 and 18.43 ms). All three peaks fell in the first four frames of [stage 1](../Source/HollowVault/InkMothTest.cpp), when the view turns abruptly from the roost to start the sidestep. In the repeats the next two frames took about 7.9 and 5.2 ms. Counting back from the buffered sample report places the logged graphics pipeline miss for `2713478885` about 0.39 s after each peak. The timer cannot identify the stall’s cause. The older route logs show the same peak position. Other GPU work may have overlapped that earlier Registry section, so the samples cannot establish a speed change.
