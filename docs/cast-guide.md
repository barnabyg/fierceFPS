# Reviewing the cast in play

[Compare the finished Windows cast](cast-review.md) with these baselines, including the [shared finishes](cast-review.md#shared-surfaces) and [packaged frame times](cast-review.md#frame-times).

The [approved Runa walk](runa-review.md) sets the standard. See [Mara and Runa](mara-rebuild.md) for the finished clerk and a step-by-step rebuild. Start at playing distance and leave the controls, prompts and room lights on. The other ten subjects below show the **starting game**, including its shortcomings. Compare new art in the same place before judging a closer camera.

## Three things to look for

| Across the hearth | In conversation |
| --- | --- |
| ![Runa seated between the table and fire with her arms across her lap](runa-review/Hearth.png) | ![Her raised brows, brass clasp and fingers under the stained wrap beside two replies](runa-review/CampDialogue.png) |

**Read the outline first.** Cover the name. Runa's hood rises above sloping shoulders, her elbows tuck inward and her knees sit over grounded boots. A dark teal mantle and a small rust scarf separate her from the warm stone. Give another person their own mass, stance and work detail. Mara's cap and tally should say clerk even under dim counter light. Keep bright accents scarce enough for an eye, a glint of brass or a warning to draw attention.

**Look for contact and material scale.** In the [downward view](runa-review/CampHands.png), follow the weight of the wrapped forearm into the supporting fingers. At the closer distance, compare the broad folds around the shoulder with the tiny linen threads. Check for a sharp highlight on the clasp, a softer one on the boots and a matte mantle. Put wear on working edges and stains where the cloth meets the injury. [Watch the breath and blink](runa-motion/attention.mp4) at 12–16 s. The grip must stay connected while her gaze changes. Check the feet in the wide shot and both eyes beside the whole reply panel in the greeting.

| Warning | Recovery |
| --- | --- |
| ![The Vault hound facing the player before springing](cast-baseline/Hound.jpg) | ![Hound after the sidestep](cast-baseline/HoundRecovery.jpg) |

**Read a movement at full speed.** [Play the hound](cast-baseline/Hound.mp4) once without pausing. Identify the set of the shoulders, the instant the paws leave the stone and the landing. Then step through the frames. Look for a foot skating before take-off, a gap at a joint or a highlight that hides the shape. Apply the same test to the Warden's lift and expanding floor ring. Judge the outline against the room, including what the player's hands and HUD obscure.

## Repeat a view

Install the [Windows game prerequisites](../README.md#play-on-windows) and, for the ten new clips, FFmpeg with libx264 on PATH (reviewed with 9.0.2). A full executable path also works with `-FFmpeg`. From the repository root in PowerShell 7, each command builds and launches one offscreen gameplay review. Pick one line. The first replays Runa's existing walk. The last captures six subjects together on the relic-first route.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Explorer -CaptureRunaMotion
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Mara
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Hound
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Sentinel
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Wisp
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Crossing
```

For iteration, `Keeper` uses Guardian, `Moth` and `Edda` use Registry, `Crab` uses Crab, `Tor` uses Ferry and `Warden` uses RelicBelfry. Supply one of these names after `-CaptureCast`. The shorter walks may arrive a few centimetres away or with a different loadout. Use `Crossing` for a matched comparison with the six RelicBelfry clips. That walk brings the relic back over the bridge, visits the Registry and wreck, then enters the belfry.

Replace `Test` with `Package` to build, cook and run the Windows Development package. For a hands-on walk, run `pwsh -File ./Scripts/Game.ps1 Play`, follow the [routes](routes.md) or the [Tollhouse branches](tollhouse.md) and check the landmarks below. Allow extra time on the first run for shaders.

**Older, accepted evidence.** Runa uses the clean Win64 Development package at `dc592b5` from [#66](https://github.com/barnabyg/fierceRPG/pull/66). Use [Camp and Explorer](runa-review.md#matched-gameplay) for the separate stills, [RunaMotion](runa-camera.md#review-at-1280--720) for the numbered PNGs. Check [the prompt](runa-review/CampExplorer.png) at the table, [the greeting](runa-review/CampDialogue.png) and [the bucket side](runa-review/CampOblique.png). In the clip E is at about 10.5 s, blink at 14.63 s and return around 21 s.

**New evidence.** The other ten clips use Win64 Development Editor gameplay at `7eb5148` with the [#68](https://github.com/barnabyg/fierceRPG/issues/68) capture changes. All eleven use Unreal 5.9.0, D3D12 SM5, Epic (3), 1280 × 720, first person, existing room lights, no audio, fixed 60 Hz and every other game frame at 30 fps. Flicker, eye movement and breathing phase can vary. These clips preserve simulated timing. Measure performance separately.

`-CaptureCast` chooses the scenario and keeps the first encounter on routes that repeat. It checks for missing frames before encoding `Saved/Checks/<subject>.mp4`. An earlier MP4 with the same name is replaced. The command prints the unique PNG directory under `Saved/Screenshots/WindowsEditor/Cast` or `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast`.

Match zero-based frame numbers and compare `CastFrame` camera entries in `Saved/Checks/Tests<scenario>.txt` (or `Packaged<scenario>.txt`). The first four digits after the subject are the frame number. Divide by the logged `CastRate` for seconds from the start of that clip. Unreal derives this rate from the fixed timestep and the sample interval. The encoder reads it from the same log (30 fps for these takes). Keep the log with the take if you run another subject in the same scenario.

**Repeat check.** Two independent Hound runs produced 150 consecutive frames each. All 150 logged positions, angles and fields of view matched. The encoded files differed. Judge pose and timing against the matching frame, allowing for changes in light.

## Speakers

Hold at the talk prompt for two seconds, press E, read the opening panel for four seconds and watch for the prompt to return. Compare the prompt at frame 30 and the settled greeting at frame 120. New portraits can move independently of that first viewpoint. Check whether the eyes, hands and replies remain visible together.

| Walk and clip | Approach | Settled greeting | Baseline observation |
| --- | --- | --- | --- |
| [Mara](cast-baseline/Mara.mp4) · Tollhouse | [Prompt](cast-baseline/Mara.jpg) | [Greeting](cast-baseline/MaraGreeting.jpg) | Stand beside the lantern-lit counter after reading the tally. The cap and russet coat stand out. Her spectacles are edge-on and the prompt covers her torso. The reply panel clears the tally. |
| [Edda](cast-baseline/Edda.mp4) · RelicBelfry | [Prompt](cast-baseline/Edda.jpg) | [Greeting](cast-baseline/EddaGreeting.jpg) | Climb from the tablets to the warm upper landing. Twin pale plaits and the brass band stand out against stone. The panel covers one braid and most of the lap. |
| [Tor](cast-baseline/Tor.mp4) · RelicBelfry | [Prompt](cast-baseline/Tor.jpg) | [Greeting](cast-baseline/TorGreeting.jpg) | Drain the lock, cross the towpath and turn toward the wreck. Hard warm light throws the brim’s shadow on the wall. The face stays just clear of the panel, which covers one shoulder. Hands disappear into the knees. |

## Encounters

| Walk and clip | Frame | What to compare |
| --- | --- | --- |
| [Vault hound](cast-baseline/Hound.mp4) · Hound | [Scrape](cast-baseline/Hound.jpg) | Approach along the Bell Cistern causeway. In the mixed torchlight and shadow the eyes read first. The camera follows the low scrape (110) through the spring to the pale flank (130). The dark feet are harder to separate from the shadow. |
| [Oathbound sentinel](cast-baseline/Sentinel.mp4) · Sentinel | [Guard](cast-baseline/Sentinel.jpg) | Turn from the armoury rack toward the forge. The rim catches the fire at guard (8). The player’s block cuts across the torso. The dark helmet and lowered shield come back into view by 2 s. |
| [Bell Warden](cast-baseline/Warden.mp4) · RelicBelfry | [Lift](cast-baseline/Warden.jpg) | Shelter behind the first pier, then step into the bell light. The walk waits in the open for the next lift (358), [pulse](cast-baseline/WardenPulse.jpg) (375) and lowered arm. The player takes the second hit so all three phases remain in view. |
| [Keeper](cast-baseline/Keeper.mp4) · RelicBelfry | [Pursuit](cast-baseline/Keeper.jpg) | Cross the burial hall between the tombs. The bright mask leads the shroud between the warm doorway and cool stone (100). The arms rise around 5 s and settle after the block. The health bar briefly cuts into the crown at close range. |
| [Silt Crab](cast-baseline/Crab.mp4) · RelicBelfry | [Pincer](cast-baseline/Crab.jpg) | Approach the Flooded Lock intake under the cool overhead light. The pincer rises above the shell (37). It slips briefly out of view on the diagonal dodge. The [amber gills](cast-baseline/CrabGills.jpg) show clearly beneath the raised side (64). |
| [Ink Moth](cast-baseline/Moth.mp4) · RelicBelfry | [Landing](cast-baseline/Moth.jpg) | In the Registry, look up at the dark wings in the cool ceiling light, sidestep and look down at the [shadow](cast-baseline/MothShadow.jpg) (49). The camera turns sharply to catch the dive. Four amber spots mark the grounded pose (88). |
| [Root wisp](cast-baseline/Wisp.mp4) · Chapel | [Charge](cast-baseline/Wisp.jpg) | Look up from the foot of the Root Chapel stair. The warm doorway silhouettes the calyx. The cold charge fills it (112) and the [next seed](cast-baseline/WispSeed.jpg) passes left after the sidestep (256). |

## Match the camera

The new stills use the regular 90° field of view and zero roll. XYZ are camera coordinates in centimetres. Pitch and yaw are in degrees. Read the comparable Runa positions in the [camp comparison](runa-review.md#matched-gameplay). Her portrait uses 57°.

| Subject | Frame | X | Y | Z | Pitch | Yaw |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Mara | 30, 120 | 4056.86 | −1595.31 | 154.15 | −19.46 | −1.76 |
| Hound | 110 | 3578.07 | 104.74 | 154.14 | −25.89 | −27.22 |
| Hound | 130 | 3578.07 | 104.74 | 154.14 | −43.32 | −118.04 |
| Sentinel | 8 | 5003.64 | 1625.92 | 154.00 | −5.08 | −177.55 |
| Wisp | 112 | 6143.48 | 1631.26 | 154.00 | 24.84 | −89.30 |
| Wisp | 256 | 6243.28 | 1632.49 | 154.00 | 24.84 | −89.30 |
| Keeper | 100 | 7743.44 | −8.03 | 154.35 | 0 | 0 |
| Moth | 49 | 4342.74 | −2789.19 | 154.24 | −58.89 | 177.76 |
| Moth | 88 | 4342.74 | −2789.19 | 154.24 | −52.87 | 177.87 |
| Edda | 30, 120 | 5094.73 | −2494.22 | 514.15 | −20.44 | 55.53 |
| Crab | 37 | 3723.73 | −2699.32 | 154.15 | −35.82 | −88.94 |
| Crab | 64 | 3586.75 | −2806.47 | 154.15 | −30.50 | 1.05 |
| Tor | 30, 120 | 2257.21 | −3524.70 | 97.10 | −26.97 | −92.66 |
| Warden | 358, 375 | 5535.58 | −1745.20 | 154.00 | −6.33 | −18.66 |

## Packaged frame times

On 12 December 2026, the existing Win64 Development package at `10c3597` had the same game source, assets and settings as `7eb5148`. Game executable SHA-256 `DC3AB84B3C7D09F1FC75E8A5BA7A0B728E54433AA3222A48919D793EED4D1C46`. We used the [encounter method](last-crossing-review.md#packaged-encounter-measurements) on Windows 11 26H2 (26300.10251), Ryzen 5 7600, GeForce RTX 3090, driver 621.47. Unreal 5.9.0 ran DX12 SM5 offscreen at 2560 × 1440, Epic (3), temporal AA (2), both scales 100%, dynamic resolution, VSync, frame cap and audio off. No screenshots or fixed step. Each row times consecutive game frames in the fight, excluding the route to it. The budget is 1000/60 ms.

From the root, first build the package with `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Crab`. Leave the GPU free, then run one line per review. Each starts a separate warm-up and two timed repeats, with logs in `Saved/Checks`.

```powershell
pwsh -File ./Scripts/MeasureCistern.ps1 -CrossingEncounter Crab
pwsh -File ./Scripts/MeasureCistern.ps1 -CrossingEncounter RelicBelfry
```

| Fight | Run | Frames | Mean ms | P95 ms | P99 ms | Worst ms | Over budget |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Crab | Warm-up | 765 | 5.25 | 6.08 | 6.39 | 9.76 | 0 |
| Crab | 1 | 750 | 5.36 | 6.17 | 6.57 | 11.07 | 0 |
| Crab | 2 | 748 | 5.38 | 6.31 | 6.74 | 12.22 | 0 |
| Warden | Warm-up | 1,813 | 5.04 | 5.98 | 6.35 | 13.07 | 0 |
| Warden | 1 | 1,881 | 4.86 | 5.85 | 6.37 | 17.01 | 1 |
| Warden | 2 | 1,871 | 4.88 | 5.90 | 6.45 | 13.31 | 0 |

All six walks passed. The first Warden repeat had one 17.01 ms frame, 0.34 ms over budget. The second repeat stayed within budget. Compare later captures to the same sections of play, including the Crab's approach and flank and the Warden's shelter, crossing and recovery.
