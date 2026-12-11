# Antechamber review

**Owner decision, 10 December 2026.** “Approve the direction and continue” after reviewing the entrance, hearth and exit evidence with launch options and the stylised explorer and bright flame limitations identified. The direction can carry forward with those limitations. The owner requested no changes. The suggestions below remain optional. This decision does not establish that the owner played the build or approved its performance.

## Play the packaged room

Use the [Windows build prerequisites](../README.md), a DX12 GPU and stereo headphones. Close other games and builds. From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Gate -ReviewVault
```

Allow time for the cook, smoke test and three automated walks. The packaged game then opens at 1280 × 720 for free play on smaller displays. Append `-NoPlay` to collect evidence unattended. Keep the packaged files together under Saved/Package/Windows.

1. Stand at the entrance. Find the onward door and the occupied camp without moving. Walk straight for about three seconds with W, then look down to the left. Check the explorer’s silhouette, tabletop objects, ground contact and flame edges as you approach.
2. Walk up to the fire ring, back away and turn towards the door. Listen for the crackle moving across the stereo field and footsteps stopping when you stop. Watch the shadows and exposure while turning.
3. Approach the closed door along the centre aisle. Look at it and press E when prompted. Walk under it into the gallery, turn and return. Check for a hitch during the lift, visible seams and whether the return route reads clearly. Alt+F4 exits.

![Entrance](review-Arrival.png)
![Campfire](review-Hearth.png)
![Doorway](review-Exit.png)

## Comparison with the original Skyrim

My assessment from the packaged views is that the room already gives clear directions, but the camp and door need another art pass to reach the original game’s sense of an inhabited ruin. This is a qualitative comparison from memory. There was no matched Skyrim capture or listening test.

| Aspect | Observation and proposed change |
| --- | --- |
| Scale | The 2.5 m opening and high ribs give the hall weight. The straight, evenly spaced bays feel more formal than a broken Nordic tomb. Offset a pier or collapse part of a side aisle, keeping the central route clear. |
| Materials | Cracks and mineral variation hold up on the floor. Short repeating wood patches make the gate look tiled. Align grain along whole boards, vary board ends and tarnish the bright studs and emblem. |
| Lighting and atmosphere | The cool shaft and warm hearth separate the two destinations immediately. The flame centre loses detail, and the evenly clean floor around it weakens the impression of long use. Reduce the hottest emissive area, scatter ash and darken stone where soot would collect. |
| Readability | The door wins the entrance view. The explorer is partly hidden behind the jamb and table, and the dark book recedes beside the red flask. Move the seat into silhouette against a lighter patch, model more facial and cloth variation and add a pale page edge to the journal. |
| Sound | The [stereo camp evidence](camp.md#review-evidence) shows a directional fire cue. Four cycling footfalls and a silent gate give less material and movement feedback than Skyrim. Add scraping, settling and short room reflections, then check the balance on headphones. |

## Packaged frame timing

On 10 December 2026 the combined first room (game content at fcd78ea) exceeded 60 FPS on average. Both routes still missed individual 16.67 ms deadlines, especially during the lift and passage. This is a provisional result for this room.

Windows 11, Ryzen 5 7600, RTX 3090, driver 621.47, UE 5.8.3 Windows Development, DX12. Epic scalability (3), native 2560 × 1440 internal and output, both screen percentages 100, temporal AA, no upscaling or dynamic resolution, VSync off, no frame cap or fixed timestep. Dynamic global illumination and virtual shadow maps were off. Nanite was enabled globally, which alone says nothing about individual meshes. A [later controlled comparison](rendering.md) evaluates Lumen, Nanite and virtual shadows separately from these packaged timings.

One repeat after the capture pass, with other project GPU captures paused. Times in milliseconds.

| Route | Frames | FPS | Mean | Median | p95 | p99 | Worst | Over budget | Over 50 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Camp | 2807 | 138.23 | 7.23 | 7.14 | 8.29 | 9.08 | 42.99 | 9 | 0 |
| Gate | 1889 | 171.35 | 5.84 | 6.23 | 8.17 | 9.35 | 42.19 | 10 | 0 |
| After E | 722 | 239.06 | 4.18 | 3.70 | 6.97 | 20.21 | 42.19 | 10 | 0 |

An earlier run with concurrent work averaged 138.07 and 103.70 FPS respectively, with a 56.27 ms frame after E. The first screenshot pass logged a 100 ms pipeline creation wait. Its readbacks make it unsuitable for timing. The mixer also reported buffer starvation during both timed camp walks. Check for audible gaps and trace the gate and first-use stalls before assuming smooth playback.

The capture pass checks fresh 2560 × 1440 PNGs. Separate Camp and Gate runs use the same graphics settings and audio with no screenshot or recording work. They render offscreen, so window presentation, input latency and display pacing remain manual checks. The routes include standing intervals and scripted turns. Startup and cooking are excluded. The gate opens into an already resident gallery. Combat and room streaming remain untested.

The timer uses elapsed platform time and rejects gaps in Unreal’s game frame counter. Samples are buffered until each route ends. FPS is frames divided by elapsed seconds. Percentiles use nearest rank. The after-E row is the final three seconds of Gate, included in its total. Saved/Checks contains the PNGs, FrameTimes.csv and ProfileCamp.txt and ProfileGate.txt with settings and individual `VaultFrame <stage> <milliseconds>` records.

No new game assets or external comparison images were used. The screenshots show the project's [architecture](architecture.md), [camp](camp.md), [explorer](dialogue.md) and [supplies](inventory.md). Their existing credits and distribution limits apply.
