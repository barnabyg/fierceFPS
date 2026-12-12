# Hollowmere in the Windows package

On 12 December 2026 the controller completed both routes without shopping, both orders of the ferry branches and both endings. It also returned to the village with salvage, deferred the handover with the Namesake in the pack and repeated the trade and defeat cycle twice. For a fresh visit, use the [Windows launch command](../README.md#play-on-windows) and keep the [observation sheet](last-crossing-review.md#first-visit-observation-sheet) with the observer.

**Build.** All results on this page use gameplay revision `b2dcfc060349dd4d827ab816f657a2e22145610d`, UE 5.9.0 Windows Development. The fresh cook reported 1,082 packages cooked, zero incremental skips and seven platform skips. The SHA-256 of `HollowVault/Binaries/Win64/HollowVault.exe` was `a51bdbf2932e65f4e86816da677e7d1010af6e22bf382c33b090defa194aead2`. These are focused checks. The later HUD reminder to return the relic to the well and guard changes around the pack menu postdate this build. See the [verification instructions](../README.md#verification-and-packaging) for the full release checks.

## From daylight to the fire and back

![Hollowmere with the provisions board on the left and the sun arch straight ahead](hollowmere-review/Approach.jpg)

The shop sign and the sun over the barrow are both visible from the road. Walking straight between the fire and well takes the sign off the left edge of the screen. The descent is dark, with a lantern and the fire visible through the lower opening. On the climb the bright exit briefly obscures the houses, then the well, fire and shop sign come back into view. Check whether a new player notices the sign before passing it.

| Into the barrow | Back to the square |
| --- | --- |
| ![Looking down the stairs at the fire](hollowmere-review/Descent.jpg) | ![Daylight at the top of the steps](hollowmere-review/Climb.jpg) |
| ![The table and the camp gate below](hollowmere-review/Arrival.jpg) | ![The fire and shop on the right when coming home](hollowmere-review/Home.jpg) |

| [Shop from the well](shop.md) | Starting stock | [Handing over the relic](treasury.md) |
| --- | --- | --- |
| ![Provisions sign before the door prompt](hollowmere-review/Shop.jpg) | ![Halvar’s opening prices](hollowmere-review/Offers.jpg) | ![The optional interaction at the well](hollowmere-review/Homecoming.jpg) |

## What the controller checked

These scenarios passed in a separate copy of the same cooked package with rendering and sound off. Each started a new session and used the controls. The numbers below let a second player repeat the checks.

| Scenario | Observed outcome |
| --- | --- |
| [TradeBuy](inventory.md#trade-in-hollowmere) | Cancelling kept 10 marks. One 8-mark tonic left 2 marks, one dose and zero stock. Trying another tonic or an unaffordable draught kept the purse intact. The free camp dose remained available. |
| [TradeSale](inventory.md#sell-salvage-and-return) | The journal and equipped sword stayed protected. The fitting fetched 5 marks. After the equipment exchanges the purse held 11 marks, the plinth was empty and Halvar still had one tonic, one dagger and no draught. |
| [TradeRetry](inventory.md#trade-across-a-checkpoint), [Checkpoints and Retry](retry.md) | The earlier purchase survived both defeats. Each retry undid the later sales together, restoring 2 marks, two doses, equipped Sunbrand and the sold-out tonic. Walking back through the village preserved the deeper checkpoint. |
| [RouteDirect and RouteChapel](routes.md) | The stair and the armoury route both reached the keeper without a purchase. The overlook bar worked from the chapel side. Returning the relic at the well gave the ending about the families. |
| [Tollhouse](tollhouse.md), [Belfry and RelicBelfry](belfry.md) | Mara’s tally gave the leads. Ferry first and Registry first both led to the rite, the restored rope and Ivar’s name. The relic-first walk left the well without handing it over, re-entered the barrow, revisited the square by the long route and retried at the Belfry. The double gate reopened from the checkpoint. Returning the Namesake after the rite gave Runa’s ending. |

## Door approaches and movement

[Watch the five openings in the packaged game](hollowmere-review/Doors.mp4). This silent edit uses 1280 × 720 first-person views at 30 fps, sampled every other frame of a 60 Hz simulation. The camera turns and pauses come from the controller walks.

| Time | What moves | What to try |
| --- | --- | --- |
| 0:00 · [Shop](shop.md) | A small brass handle and straps identify a single plank leaf. It swings in, revealing the runner. | Close and reopen from inside. Step into the closing path and the door should reopen. |
| 0:02 · [Camp](camp.md#runas-camp) | The iron bands, broad oak planks and hanging ring become visible before **Open door**. The gate pivots away to reveal the mural. | The shut gate blocks walking. A second E during movement has no effect. The occupied gate reverses and leaves the player in place. |
| 0:08 · [Mural](puzzle.md) | The ferry carving rises between fixed chevrons. Dust briefly obscures the top edge. | Leave one mark wrong to see **Sealed - match the stones to the mural**. The floor clears after the last correct turn. |
| 0:14 · [Armoury](armoury.md) | The iron grille slides up the guides. The viewpoint turns from the defeated sentinel towards the rack. | Check **Defeat the Oathbound sentinel** first. The moving bars still stop the player until there is room underneath. |
| 0:18 · [Treasury](treasury.md) | The bronze sun splits down the middle. Both pulls move outwards together. | Before pickup the prompt names the relic and shrine. The open leaves reverse around an occupied threshold. |

The [switch room](interactions.md#switch-and-retry) also restored a moving swing on retry. In the adventure, the shop door returned to its saved closed position and the camp gate and solved seal stayed open after retry.

### Audio checks

With `-LogCmds="LogAudio VeryVerbose"`, the rendered walks logged active cottage and oak swings and latches, the lift at the mural, the rack chain and stop, and the paired gate swing and latch. The full adventure also logged both paired gate cues. A headless audio probe culled distant sounds, including the paired swing, so only rendered runs count here.

The separate rendered Adventure, Sentinel and Camp walks used `-DeterministicAudio` at a fixed 60 Hz. Their 48 kHz stereo mixes had signal. FFmpeg reported peaks of −5.2 dBFS for Adventure, −2.7 for the rack release, −20.0 approaching the village and −18.4 on the climb. The offline recordings ran to roughly twice the simulated duration, so these checks establish levels only. No listening test was performed. Check sound balance, direction, continuity and timing by ear in free play.

## One press, one blow

The rendered Hound, Sentinel, Chapel, Guardian and GuardCues scenarios exercised an early hold and a timed catch against the same attack from each foe. An early hold cost health and no stamina. A timed catch with Sunbrand alone cost 15 stamina and no health. The separate Timing scenario compared a 350 ms lead at 60 and 120 Hz. The weapon guard expired and the shield caught the blow for 6 stamina.

| Encounter | Cue | Early damage | Packaged first-person views |
| --- | --- | ---: | --- |
| Vault hound | The mask rises after the scrapes. | 12 | [Early](hollowmere-review/HoundEarly.jpg) · [Caught](hollowmere-review/HoundCatch.jpg) |
| Oathbound sentinel | The mace tips down above the helm. | 24 | [Caught at the forge](hollowmere-review/SentinelCatch.jpg) |
| Root wisp | A blue spiral separates from the flower. | 12 | [Early](hollowmere-review/WispEarly.jpg) · [Caught](hollowmere-review/WispCatch.jpg) |
| Barrow keeper | Both hands descend towards the player. | 20 | [Caught at 4 health](hollowmere-review/KeeperCatch.jpg) |
| Silt Crab | The ivory claw swings forward. | 16 | [Early](hollowmere-review/CrabEarly.jpg) · [Caught](hollowmere-review/CrabCatch.jpg) |
| Ink Moth | The gold outline contracts underfoot. | 24 | [Early](hollowmere-review/MothEarly.jpg) · [Caught](hollowmere-review/MothCatch.jpg) |
| Bell Warden | The leading edge of the wave crosses the floor. | 24 | [Early](hollowmere-review/WardenEarly.jpg) · [Caught](hollowmere-review/WardenCatch.jpg) |

| An early hold | Fresh tap on the next shot |
| --- | --- |
| ![Too early leaves 76 health](hollowmere-review/WispEarly.jpg) | ![Blocked preserves 76 health and leaves 85 stamina](hollowmere-review/WispCatch.jpg) |

The sentinel and keeper takes show successful guards. Their early failures occurred outside those clips. The close camera crops the keeper’s antlers, but both hands stay visible. An immediate counterattack can replace **Blocked** quickly. The [cue guide](guard-cues.md) has earlier motion examples and ways to evade each attack.

## Frame times

The PC ran Windows 11 26H2 (26300.10251), Ryzen 5 7600 and GeForce RTX 3090 with driver 621.47. The viewport ran offscreen in D3D12 SM5, Epic quality, 2560 × 1440 at 100% primary and secondary scale with temporal AA. Dynamic resolution, dynamic GI, virtual shadows, VSync and the frame cap were off. The global Nanite setting was on.

The timed runs used real time with no screenshot readback. Camp and Gate had sound on. The dedicated hound fixture had sound off. Intervals span consecutive game frames and include host stalls. The 60 FPS reference is 1000/60 ms (16.67 ms rounded). Percentiles use nearest rank. Startup, display presentation and physical input latency fall outside these samples.

| Sample | Frames | Mean ms | p95 ms | p99 ms | Worst ms | Over budget |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Hollowmere, both directions | 2,057 | 7.50 | 9.06 | 9.73 | 10.60 | 0 |
| Descent | 488 | 8.70 | 10.03 | 11.31 | 16.76 | 1 |
| Climb | 1,006 | 7.32 | 8.57 | 9.20 | 10.21 | 0 |
| Campfire walk | 2,170 | 9.36 | 10.82 | 11.65 | 37.57 | 7 |
| Camp gate | 1,274 | 9.65 | 11.21 | 12.13 | 30.92 | 1 |
| Hound warm-up | 1,907 | 7.61 | 9.41 | 10.24 | 15.92 | 0 |
| Hound pass 1 | 1,898 | 7.65 | 9.40 | 10.25 | 15.87 | 0 |
| Hound pass 2 | 1,893 | 7.67 | 9.40 | 10.23 | 16.77 | 1 |

**10 of 12,693 sampled frames exceeded the reference.** The slowest took 37.57 ms in camp. One of 5,698 hound frames exceeded the reference by 0.11 ms. The hound is the representative encounter here. The other fights used fixed-step video captures, so their timings cannot be inferred from these figures.

The [earlier village pass](hollowmere.md#verification) averaged 7.26, 8.57 and 7.26 ms outdoors, descending and climbing. Those means rose by 0.24, 0.13 and 0.06 ms here. One pass cannot separate a change in rendering cost from host variation. Six of the seven late camp frames occurred while facing the gate. The other occurred while facing the stairs. The gate outlier occurred after opening.

The separate screenshot pass logged pipeline waits up to 200 ms during startup and one 100 ms wait during the walk. Unreal reported two audio buffer underruns on that pass and one during the Camp profile. Cold-start smoothness and uninterrupted audio remain open checks.

## Repeat the review

Use the [Windows prerequisites](../README.md#play-on-windows), a working audio device and PowerShell 7 in the repository root. Close other GPU workloads for the timing runs.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -ReviewVault -NoPlay
pwsh -File ./Scripts/MeasureCistern.ps1
```

Inspect `Saved/Checks/FrameTimes.csv` and the hound results printed by MeasureCistern. The [cast guide](cast-guide.md#repeat-a-view) explains FFmpeg setup. Run `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Shop` for a silent take. Substitute Oak, Seal, Portcullis, Treasury, Hound, Sentinel, Wisp, Keeper or GuardCues for the other takes. Use separate runs for Sentinel and Portcullis.
