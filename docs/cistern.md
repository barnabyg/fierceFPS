# The Bell Cistern

From the repository root on Windows with the [game prerequisites](../README.md#play-on-windows), build, check and launch directly at the cistern checkpoint.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Cistern -HoundRoom -Launch
```

The practice start puts Sunbrand on the flagstones ahead. In the adventure it comes from the camp. The dagger rests on the carved stone stand to the left in both versions. Aim the dot at the weapon and press **E**. Use **Tab**, the arrow keys and **Enter** to choose a main hand if carrying both. Close the pack and press **R** to draw.

### The room at eye height

| View | What to look for |
| --- | --- |
| [Greybox entrance](cistern-before.jpg) and [finished entrance](cistern-arrival.jpg) | Follow the iron chain from the ribbed dome to the bellâ€™s flared mouth and clapper. The bridge stairs and distant burial arch stay in view beyond the hound. |
| [Dagger stand](cistern-dagger.jpg) | The blade catches light against the pale stone. The player can inspect it before the hound starts to close. |
| [Returning from the bridge](cistern-return.jpg) | The bell reads against the opposite arcade. The dark water reveals the submerged masonry beneath the crossing. Three stepped spokes connect that crossing to the outer walk. |
| [Armoury entrance](cistern-fork.jpg) | Turn right at the crossing. A lantern lights the pier at the mouth of the side aisle. The bridge has an ascending stair with a long sightline. |

The imported meshes carry the stone, timber and metal at a consistent physical scale. Twelve radial bays reuse the same arched opening, with separate masonry backing on the blind bays. A player can leave the causeway, wade through the water, climb the basin steps and return along the circular walk.

### The fight and the checkpoint

| Eye-height capture | What to try |
| --- | --- |
| [Hound plants its forefeet](cistern-scrape.jpg) | Move toward the hound until it braces. Step sideways during the scrape. Its amber eyes and pale head plate remain visible as it lowers against the dark stone. |
| [Sunbrand recovery cut](cistern-sunbrand.jpg) | Turn toward the flank and cut as the hound lands. The sword reaches across the gap left by the sidestep. |
| [Dagger recovery thrust](cistern-thrust.jpg) | Close the extra step, aim down at the flank and tap left mouse. The short thrust hits at close range. At this angle the player sees the houndâ€™s back and the contact message, with little of the room in view. |

To check a retry by hand, take the dagger, kill the hound and note the 50 XP in the pack. Follow the lantern to the armoury and let the sentinel defeat you. Press **Enter**. The dagger should be back on the stand, the hound at the crossing and XP at the checkpoint value. Repeat once more. The practice checkpoint starts with an empty pack.

The packaged `HollowVault.Cistern` scenario walks from camp, takes Sunbrand, solves the mural and banks a drawn sword and one pending level choice. It collects and equips the dagger, evades the lunge, kills the hound and checks the 50 XP award. The first defeat leaves the choice pending. On the second pass the player spends it on stamina before falling. Both retries restore the original main hand, dagger pickup, enemy, XP, choice and resource maxima. A third fight uses the restored drawn Sunbrand immediately. The fixtureâ€™s wound key supplies lethal damage after the encounter is clear.

### Packaged frame times

Run `pwsh -File ./Scripts/MeasureCistern.ps1` from the repository root after packaging. It runs one warm-up and repeats the Sunbrand encounter twice, including approach, sidestep, counter, pack inspection and return to the carcass. Each run checks the viewport and render settings and requires a successful fight. Per-frame elapsed times are buffered in memory and written to `Saved/Checks/CisternPass1.txt` and `CisternPass2.txt`.

Measured 11 December 2026 on Windows 11, Ryzen 5 7600, RTX 3090 driver 621.47, Unreal 5.8.3 Windows Development package, DX12 SM5. Each run rendered a 2560 × 1440 offscreen viewport at 100% primary and secondary screen percentage, Epic scalability and temporal AA, with dynamic resolution, VSync, frame cap and sound disabled.

| Run | Frames | Mean elapsed ms | p95 ms | Longest ms |
| --- | ---: | ---: | ---: | ---: |
| Warm-up | 1,496 | 5.738 | 6.413 | 7.941 |
| Pass 1 | 1,490 | 5.766 | 6.463 | 8.153 |
| Pass 2 | 1,486 | 5.772 | 6.496 | 8.267 |

Every sampled interval was below the 16.67 ms budget for 60 FPS. The timer measures consecutive wall-clock game frames during the encounter, including CPU and rendering work. The samples exclude startup, display presentation and the rest of the dungeon. The screenshots use a separate fixed-step run. A greybox timing baseline was unavailable for this route.
