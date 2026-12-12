# The Last Crossing review

## First-visit observation sheet

**Status on 11 December 2026.** No first-time player was available. First-purchase reasoning, wayfinding, understanding of the missing names and the readability of the three encounter cues remain unobserved.

Give a new player the controls and this goal.

> Start in Hollowmere, follow whatever interests you and bring the Namesake home if you can.

Use the [fresh Windows launch command](../README.md#the-last-crossing). Keep the walkthrough and this sheet with the observer. Allow the player to leave by any route, skip a purchase or end the session at any time.

Keep these observations separate from any earlier runs starting at Runa’s fire. Record the build revision, start and stop times, route taken, stopping point and any help given. For each event, note the time, what the player saw or heard, what they did next and their exact words where possible. Mark skipped encounters or choices as unseen.

| Event | What to record |
| --- | --- |
| Finding the shop and barrow | First landmark noticed, which destination the player finds first, missed signs and any help needed. |
| First visit to Halvar’s counter | Whether the player finds the bronze pan, first item inspected, quoted price and balance the player noticed, purchase or decision to leave. Afterward ask “What influenced that choice?” |
| Choosing a way forward | First turn at each junction, hesitation, retracing, use of signs or a return passage. Ask “What were you looking for here?” |
| Making sense of the story | At departure or stopping, ask “What do you think happened here?” Record which clues or names the player brings up unaided. |
| First meeting with each creature | For the crab, moth and Warden separately, note first cue noticed, first response, damage or escape and any change on the next attack. Afterward ask “What told you when to act?” |

## Encounter cues in the rendered game

The first-person images show what reached the screen during each scripted action. In the frontal crab view, the blade crosses part of the raised pincer and the HUD reads **Shell held**. From the flank, a row of bright amber gills is visible below the shell. [Frontal cut](CrabRaised.jpg) · [Exposed flank](CrabFlank.jpg)

Looking back at the moth’s target shows a dark, wing-shaped mark edged in gold on the flagstones. The grounded moth has four bright eyespots and its health bar comes into view. The close, downward camera angle makes both shapes large in these captures. [Marked floor](InkShadow.jpg) · [Grounded moth](InkLanding.jpg)

A stone pier fills the centre of the sheltered view. On either side, bright arcs from the expanding pulse stand out against the dark flagstones. The HUD shows 88/100 health. The controller checks that health stays at its pre-pulse value when the wave has passed the player's position. The cue captures use a separate 1280 × 720 editor run. [Pulse seen from cover](BelfryPulse.jpg)

## Packaged encounter measurements

Run from the repository root after building the Windows Development package. Close other games and editors so the three runs have the GPU to themselves.

```powershell
foreach ($encounter in 'Crab', 'Registry', 'RelicBelfry') {
    ./Scripts/MeasureCistern.ps1 -CrossingEncounter $encounter | Format-List
}
```

Each command launches a warm-up and two repeats as separate processes. The controller walks from camp under real-time simulation, rendering the moving first-person view offscreen. The timer buffers one wall-clock interval per consecutive game frame within each fight and prints the intervals afterward. The crab sample covers the approach, frontal cut, sidestep and flank attacks. The moth sample covers the shadow, dodge, landing and counterattacks on both visits in the Registry scenario. The Warden sample covers taking shelter, crossing the floor, trying the guarded bell and striking the Warden. The figures exclude startup, travel between encounters, display presentation and audio. Raw logs are under `Saved/Checks/<scenario>{Warmup,Pass1,Pass2}.txt`.

On 11 December 2026 the reference PC ran Windows 11 26H2 (26300.10251), AMD Ryzen 5 7600, NVIDIA GeForce RTX 3090 (24 GiB), driver 621.47 and UE 5.9.0. The DX12 package selected shader model 5. The runtime reported 2560 × 1440, Epic (3) for all ten quality groups, temporal AA (2), primary and secondary scale at 100%, and zero for dynamic resolution mode, VSync and the frame cap. No fixed time step or screenshot capture was enabled. The budget is 1000/60 ms (16.67 ms rounded).

**Results.** All six measured repeats completed, with zero of 7,720 encounter frames over 16.67 ms. The slowest repeat frame took 14.57 ms. The Warden warm-up had one 61.74 ms hitch on the approach to cover.

The dedicated Silt Crab test ran on gameplay revision `8dcf08d1f4dbb2bc48c539679e77f8fc286be843`. A clean cook reported 705 cooked packages, zero incremental skips and seven platform skips. The packaged Crab smoke test passed before the rendered runs. The SHA-256 of the game executable under `HollowVault/Binaries/Win64` was `0beb6a0650d80e6366417fffe874c562524c8ba0d8bb7e0a225ac798ac4970f3`.

The Ink Moth and Bell Warden ran after the pack-open and dialogue fixes on `cbf84b766147f945c0202886589588b609904f98`. The cook again reported 705 cooked packages and no incremental skips, and the packaged Registry smoke test passed. The game executable SHA-256 was `6a85444257d9aaca4a0b7c18a505b0859d94aaeba8d7fbc672bf14ac9a9b2b90`. Every row below required the named gameplay scenario to pass.

| Encounter | Run | Frames | Mean ms | p95 ms | p99 ms | Worst ms | Over budget |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Silt Crab | Warm-up | 759 | 5.29 | 6.22 | 6.50 | 11.47 | 0 |
| Silt Crab | 1 | 746 | 5.39 | 6.18 | 6.78 | 12.84 | 0 |
| Silt Crab | 2 | 712 | 5.65 | 6.50 | 6.97 | 12.92 | 0 |
| Ink Moth | Warm-up | 1,437 | 5.02 | 5.89 | 6.37 | 14.71 | 0 |
| Ink Moth | 1 | 1,335 | 5.41 | 6.25 | 6.66 | 13.00 | 0 |
| Ink Moth | 2 | 1,311 | 5.52 | 6.33 | 6.81 | 13.32 | 0 |
| Bell Warden | Warm-up | 1,845 | 4.96 | 5.83 | 6.42 | 61.74 | 1 |
| Bell Warden | 1 | 1,802 | 5.07 | 6.04 | 6.50 | 14.04 | 0 |
| Bell Warden | 2 | 1,814 | 5.04 | 6.03 | 6.62 | 14.57 | 0 |

The relic-first route also fights the crab at the intake. On the reviewed revision those two extra samples found zero frames over budget in 686 and 694 intervals, with maxima of 12.57 and 12.15 ms respectively. These samples are additional to the table.

**Warden warm-up hitch.** The sole over-budget interval lasted 61.740801 ms during the first approach to the pier (stage 0). Counting backward from the buffered samples’ report timestamp places it at about 20:31:29.263–.325 UTC. At 20:31:29.262 the renderer logged a graphics pipeline state object (PSO) precache miss for ID `1661284788`. The same miss appeared in both repeat logs, where the slowest stage 0 frames took 7.22 and 6.82 ms. A first-use pipeline cost is plausible. The wall-clock timer cannot attribute the stall to a particular thread or compiler operation. The first-visit hitch remains a performance finding even though both repeats met the budget.
