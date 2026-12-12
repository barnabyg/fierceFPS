# The Hollow Vault from Hollowmere to the well

**Spoilers follow.** For a first visit use the [Windows launch command](../README.md#play-on-windows) and the in-game controls. See the [two main routes and both ferry branches](routes.md) or the [Hollowmere packaged review](hollowmere-review.md) for the expanded adventure. The 25–35 minute target applied to the earlier journey from camp to the outer gate.

## Walkthrough and recovery

1. Cross Hollowmere’s square between the well and the fire. Follow the lanterns down into the barrow and look left at the campfire. Aim the centre dot at Runa. Ask about the passage, leave with Esc and return for her story. Take Sunbrand, the journal and Rowan tonic from the table. Tab opens the pack. Read the journal with E. Esc closes the book, then the pack, then pauses. The pause panel lists movement and combat controls. The pack shows equipment, consumable effects and available level choices.
2. Use the wooden gate. Stand facing the mural. Turn the drums until the marks below the pointers match **pine, sun, waves** from left to right. A wrong arrangement leaves the seal solid. You can circle the drums and keep trying.
3. Beyond the seal, cross the Bell Cistern. Take the stair opposite the bell to the Bridge of Names, or follow the lantern through the armoury and chapel to the bridge overlook. Both reach the burial hall. Turn left at the bell for [Mara’s tally and the ferry stone](tollhouse.md). See the [two-route walkthrough](routes.md).
4. Passing through the mural records the Bell Cistern checkpoint. Crossing the far bridge landing records the keeper approach checkpoint before the encounter. If you missed the sword, return to camp through the open seal. Press R with Sunbrand in the pack. Right click as the keeper’s hands start down. You can block from any direction. Face the keeper and hold left until the power prompt appears. Release to strike. Retreat from the burial hall onto the bridge to recover stamina. The keeper keeps its wounds. The pack leaves you vulnerable while drinking the tonic.
5. Try Esc while the keeper advances. The world should freeze and resume on the next Esc. Death takes precedence over menus. Enter restores the checkpoint, including missed supplies back at camp. Defeat the keeper to release the treasury.
6. Try the outer gate before taking the relic. It should direct you to the shrine on your left. Take the Namesake, press E on the double gate and walk through to Hollowmere. You can still return to the vault through the barrow. At the well, press E on **Return the Namesake** to finish. The [ending](treasury.md) reflects whether you tolled the burial bell. Esc quits the game.

`HollowVault.Adventure` drives this connected world through the controller and checks the HUD, locks, health, restored inventory and ending. It asks Runa for the clue, takes the sword and tonic, deliberately gets the puzzle wrong, corrects it, pauses under attack, dies twice and goes back for the journal. It retreats between successful hits and tries leaving empty-handed. `HollowVault.Guardian` separately misses the sword, tests the locked treasury, retreats to camp and wins. Tests use scripted aim and do not establish physical mouse capture, human comprehension or pacing.

## Original adventure review

From the repository root with the [build prerequisites](../README.md), a DX12 GPU and audio output, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Adventure -ReviewAdventure -NoPlay
```

Allow several minutes and keep other graphics work idle. Omit `-NoPlay` to launch free play afterwards. Saved/Checks receives the original 2560 × 1440 views, FrameTimes.csv, the raw logs and Adventure.wav. The three runs use the same route. Only the silent screenshot run fixes simulation to 60 steps per second. The timing run enables sound without screenshot readbacks or recording. The third run records the master mix independently.

The captures, audio and frame times below document the original four-room build. Running the command today uses the expanded adventure.

### What changed

The entrance now names the objective and points to Runa. A centre dot makes the small tabletop targets easier to aim at. Pack and pause keys stay visible during exploration. Runa warns about the keeper, and arriving without Sunbrand prompts a return to the table. The pause panel doubles as a controls reference. Pausing cancels a held charge so a release during pause cannot leave it armed.

The first capture showed fog and HUD while the architecture was still absent. The log reported pipeline compilation hitches. UE 5.8 normally defers mesh proxies while pipelines compile. The project now creates them immediately, which can trade missing scenery for a first-draw wait. The repeat showed the hall at the same one-second capture point. Driver caches were already warm, so cold startup still needs a fresh-machine check. The dialogue panel also moved left after it obscured part of Runa’s face.

![Runa at the fire](adventure-Runa.jpg)

![Mural and turning stones](adventure-Chamber.jpg)

![Opening the seal](adventure-Lifting.jpg)

![Pause during the encounter](adventure-Pause.jpg)

![Keeper advancing](adventure-Pursuit.jpg)

![Treasury after victory](adventure-Treasury.jpg)

![Departure](adventure-Departure.jpg)

The hearth and lit door read from the entrance. The mural and amber pointers stay distinct with the sword drawn. The lifting seal exposes the dark aisle and bright eclipse in one view. The keeper’s arms rise above the blade, the block costs stamina, the first strike throws the figure back and the empty aisle reveals the open gate. The blue standards and illuminated ring separate the treasury from the burial hall. The death, restored pack and ending panels stayed legible at 16:9.

Compared with the [approved room direction](review.md), the repeated arch kit and warm highlights hold the route together. The gate still shows short repeated wood patches. Runa’s face and the keeper’s segmented arms look more stylised than the stonework. Antlers and hands leave the frame at close range. The sampled views show no route-blocking geometry or persistent exposure jump. They cannot rule out brief clipping, flicker or problems on narrower screens. This is a review of rendered samples, without a matched Skyrim capture or a claim of visual parity.

### Sound

[Eight seconds from the final encounter](adventure-keeper.wav) are copied directly from 168–176 seconds of the separate 48 kHz stereo capture. The full recording lasted 203.4 seconds. Neither channel reached digital full scale. The left and right RMS levels were −33.0 and −31.8 dBFS in the first 14 seconds, −26.2 and −27.8 around the lift (42–49 s), −25.1 and −25.2 in the excerpt and −36.3 in both channels near departure (198–203 s). Both channels were silent during the sampled pause (55.8–59 s). Neither real-time run logged mixer starvation. These are signal checks. Judge direction, repetition, impact timing and listening comfort on headphones.

### Frame times

Windows 11, Ryzen 5 7600, RTX 3090 driver 621.47, UE 5.8.3 Windows Development, DX12, Epic scalability (3). Native 2560 × 1440, both screen percentages 100, temporal AA, no upscaling, dynamic resolution, VSync or frame cap. Dynamic GI and virtual shadows off, Nanite globally enabled. Compare the [first room](review.md) under the same settings. The [rendering experiment](rendering.md) uses an isolated SM6 project to measure alternative settings.

One warm run on 10 December 2026 took 204.29 seconds. **All 29,426 intervals met the 16.67 ms target**, including the door crossings and encounter. The slowest frame was in camp. There were no intervals over 50 ms. The earlier cold capture logged a 100 ms pipeline wait. The warm result cannot guarantee hitch-free first play.

| Area | Frames | FPS | Mean ms | Median ms | p95 ms | p99 ms | Worst ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Whole adventure | 29,426 | 144.04 | 6.94 | 6.96 | 8.31 | 9.39 | 13.92 |
| Camp | 4,569 | 125.73 | 7.95 | 7.84 | 9.47 | 9.95 | 13.92 |
| Gate | 1,237 | 139.49 | 7.17 | 7.09 | 8.21 | 8.55 | 9.64 |
| Puzzle | 5,253 | 169.06 | 5.91 | 5.80 | 6.84 | 7.21 | 8.39 |
| Seal | 6,402 | 152.83 | 6.54 | 6.54 | 7.44 | 7.76 | 8.36 |
| Encounter | 9,339 | 137.98 | 7.25 | 7.30 | 7.85 | 8.09 | 8.54 |
| Treasury threshold | 430 | 133.87 | 7.47 | 7.50 | 7.93 | 8.12 | 8.30 |
| Treasury | 1,078 | 149.30 | 6.70 | 6.72 | 7.21 | 7.45 | 7.68 |
| Paused | 1,118 | 139.67 | 7.16 | 7.13 | 7.81 | 8.01 | 8.44 |

The timer buffers wall-clock intervals at the end of consecutive game frames and checks continuity. FPS divides frames by elapsed time. Percentiles use nearest rank. Rows partition the same run by player position along the hall. From camp onward the boundaries are 14, 18, 24, 32, 42 and 45 m. Pause takes priority. The seal row includes the final turn and lift. The encounter row includes pursuit, contact, retreat, death and retry. The keeper can release the treasury while the player is still in the encounter zone. Standing, menus and backtracking count. All rooms are resident. Startup, display presentation and input latency are outside this offscreen measurement.

## Extending the game

| Example | Reproduction and boundary |
| --- | --- |
| [Connect a room](architecture.md#placement) | `HollowVault.Architecture` walks through the shared portal into the alternate two-bay gallery and back. Extend in 350 cm bays, move the end wall and keep the opening clear. The connected treasury also takes an entrance offset. |
| [Add a speaker](dialogue.md#author-another-speaker) | `HollowVault.Dialogue` visits Runa and Tor. Replace the speaker and line graph starting at Greeting. Tor gives directions to the ferry using the same input and model. |
| [Change an encounter](guardian.md) | `HollowVault.Keeper` substitutes the Frost form. Its opening hit costs 12 health and the first power strike leaves it with 20. The existing pursuit assumes a clear aisle. Session checkpoints restore enemy health together with the player and route locks. |
| [Change equipment](equipment.md#disposable-variant) | Rebuilt HeldFrost in a disposable project with Blender 5.2, changed only Sunbrand’s HeldMesh path and passed the rendered Inventory scenario. The shorter blue model appeared in the same hands. The alternate model stays out of the normal package. |

Placement here uses C++ room builders. Conversation and keeper definitions can be replaced on actors, and items live in DefaultGame.ini. There is no visual room editor supplied by the project.

![Disposable blue equipment variant](adventure-Ready.jpg)

## Asset audit

The following six directories supplied the original four-room build. The [expansion credits](routes.md#expansion-asset-credits) cover the later additions.

| Directory | Origin and terms |
| --- | --- |
| Vault | Original architecture and finishes with [five credited Poly Haven texture sets](architecture.md#source-and-rights). |
| Camp | [Individual sources and artists](camp.md#sources-and-rights) cover Poly Haven props, rock and bark, PagDev’s fireplace loop and the current CC0 footstep recordings by Fantozzi and GboxMikeFozzy. Flame, split logs, lighting, movement and synthesised sounds are project work. |
| Explorer | [Original traveller](dialogue.md#art-and-rights), motion and finishes. |
| Puzzle | [Original drums, reliefs, dust and sounds](puzzle.md) with vault materials. |
| Keeper | [Original articulated figure, scenery and calls](guardian.md#assets-and-rights) with the existing stone and supply finishes. |
| Supplies | Original [props](inventory.md), [hands](equipment.md), [combat cues](combat.md) and [treasury](treasury.md) with reused oak and traveller finishes. |

[Poly Haven’s asset licence](https://polyhaven.com/license) and the fireplace listing specify CC0. Those inputs permit modification and redistribution, including commercial use, without required attribution. The project grants no separate redistribution licence for its original work. The same underlying rights apply to the screenshots and mix. The installed Entry map, basic shapes, engine materials, UI font and runtime remain subject to the [Unreal Engine EULA](https://www.unrealengine.com/eula/unreal). Keep proprietary notices, observe the cooked-product distribution conditions and include Epic’s prescribed notices if adding product credits. Check applicable release, royalty and third-party notice obligations before public distribution. This inventory does not certify a redistribution package.
