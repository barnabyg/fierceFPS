# Walk both dungeon routes

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

The command builds and cooks the Windows game, checks both journeys and opens a fresh game in Hollowmere. For a second visit, exit and reopen `Saved/Package/Windows/HollowVault.exe` with its sibling folders in place. The scenarios below contain spoilers.

1. Walk with WASD and look with the mouse. Follow the road past the well and fire and descend the steps to Runa’s camp. Aim at Sunbrand on the table and press E to take it. Open the gate and turn the three mural stones to **pine, sun, waves** from left to right. Walk through the raised seal.
2. At the [cistern threshold](cistern.md), sight the bronze bell suspended over the basin. Look across the central walkway for the rising stair, then right for the amber lantern. Walk around the bell on the rim and return to the central walkway.
3. **Direct route.** Draw Sunbrand with R. Dodge the solitary hound at the bell and cut it during recovery. Take the stair opposite the mural. A second hound hunts among the broken name tablets. It can lunge along the deck or the stairs. A sidestep keeps you on the crossing. Open Tab after the fight. The mural, cistern hound and bridge hound give 175 XP in total, leaving you at level 2 with one choice to spend before the keeper. At the side stair, climb to the overlook. Its door is barred from this side.
4. **Optional route.** On a fresh run, take the dagger from its stand, defeat the cistern hound, then turn right at the bell. Pass the lantern and follow the armoury aisle to the forge. Block the [sentinel's](armoury.md) mace, strike during recovery and search the opened rack. Continue into the [Root Chapel](chapel.md). Approach the wisp under cover of the pillars and visit the shrine on the upper landing. The mural grants 100 XP, the cistern hound 50, the armoury sentinel 40, the wisp 25 and the shrine 25. Together they put you over the 200 XP threshold for level 3 before the keeper. Skipping the hound leaves you at 190 XP before the bridge. Open the bar with E and look along the bridge from above. On the deck the wisp covers the sentinel. Close on the wisp first, then meet the mace with your guard. The party on the crossing depends on which creatures you fought or saw attack before your first approach. The open overlook and the direct stair both lead back to the bell.
5. From either route, make sure Sunbrand is drawn (R toggles draw and stow), face the keeper, right click as its hands start down, then hold and release left mouse to strike. After victory enter the treasury, take the Namesake from the shrine on the left and open the double gate. Walk through to Hollowmere. The village objective should now read **Return the Namesake at the well.**
6. Stop by the well. For the ordinary ending, press **E** on **Return the Namesake**. **Adventure complete** describes the families reading the names. To keep exploring, leave the prompt alone. The barrow steps still lead to the open seal.

### Two ways to restore the crossing

Neither route requires a purchase. Follow the [Tollhouse directions](tollhouse.md) to Mara’s tally and the [Registry guide](registry.md) to Edda.

- **Ferry first.** Recover the passenger roll. Try the Mourning Belfry door and check which lead it names. Learn the rite from Edda, return to the Belfry, defeat the Warden and toll the bell. Try the restored rope by Mara and ask about Ivar. Take the stair to the bridge, defeat the keeper and collect the Namesake.
- **Relic first.** Use the double gate after the direct route, then leave the well without handing over the Namesake. Go back through the barrow. Visit Edda first. The Belfry door should still ask for the roll. Recover it at the ferry and [complete the rite](belfry.md). Check your pack for Ivar’s name.

After either sequence, return the Namesake at the well. The ending should describe Runa finding Ivar. See the [integrated review](hollowmere-review.md) for the scripted routes.

![The memorial parapets and burial arch from the direct stair](bridge-deck.jpg)

![The chapel overlook gives a view of both defenders and the keeper approach](bridge-overlook.jpg)

Throughout the route, check that both stairs and the chapel landing clear the standing player in both directions, that the armoury bend hides the exit until you turn, and that the bridge and burial arch are visible from the overlook. The armoury and Root Chapel occupy the optional wing.

The editor and packaged automation scenarios `HollowVault.RouteDirect` and `HollowVault.RouteChapel` walk from Hollowmere to the treasury and back to the well using player controls. Passing `-CaptureRoutes` to the test runner records eye-height views under `Saved/Screenshots/WindowsEditor` in the editor and `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows` in the package.

The engraved parapets, five pairs of stone arches, cutwater piers, flagstones, corbels and overhead ribs are original Blender geometry in `Scripts/CarveBridge.py`. They share the [vault kit materials](architecture.md). If you drop into the ravine, follow the stair along the south wall back to the cistern end of the span.

## Expansion playtest

| Check | What the player should see |
| --- | --- |
| Direct journey | The bridge-side bar resists E. Return to the bell, cross again and finish with Sunbrand. The locked treasury opens after the keeper falls. Trying the last door before taking the Namesake explains what is missing. |
| Optional journey | Take the dagger, axe and shield, visit the shrine twice and open the bar from the chapel side. Defeat the bridge party, return to the bell via the optional wing and use the shortcut again. Tab shows level 3 with two deferred choices before spending. |
| Equipment | At the armoury sparring sentinel, the same overhead blow costs 15 stamina with each weapon alone and 6 with each weapon and shield. Health stays unchanged. The dagger lands a close thrust on the recovering hound. The axe opens the sentinel's raised shield. |
| Consumables | At full health or stamina, trying to drink preserves the selected stack. A wound makes Rowan tonic usable. At zero stamina the last draught restores 40 stamina, clears exhaustion and disappears from the pack. Drinking one dose from a two-dose stack leaves one. |
| Retry | The cistern checkpoint returns its dagger and hound after defeat. At the keeper approach the chapel route banks its gear, draught, cleared bridge and health increase. Spend the other choice on stamina, sprint back along the cleared bridge until exhausted, drink the draught and fall to the keeper. Two retries restore the banked pack and stats, the pending choice and the dose. |

### Shield visibility at the overlook

Drawing Sunbrand with a shield equipped hid both bridge defenders behind the idle shield on the chapel overlook. Lowering the resting hand by 16 cm and moving it 5 cm outward exposes the wisp and the sentinel’s head and upper body. Raising the guard still brings the shield up to meet the blow. The paired views use the same approach, facing and 1280 × 720 viewport.

| Original resting pose | Revised resting pose |
| --- | --- |
| ![The resting shield hides the wisp and sentinel](bridge-shield-before.jpg) | ![The wisp and sentinel are visible above the resting shield](bridge-shield-after.jpg) |

### First visits

The original target was 25–35 minutes from camp to the outer gate. For the Hollowmere journey, time the full trip from the village approach to returning the Namesake at the well. No uncoached fresh-player observations have been supplied for either route. First-visit duration, missed exits, attack readability and players’ reasons for choosing equipment remain unmeasured. The controller runs deliberately revisit rooms and retry fights.

Use the [first-visit observation sheet](last-crossing-review.md#first-visit-observation-sheet) to record the revision, timing, route and actual decisions. Keep the walkthrough with the observer.

### Packaged frame times

From the repository root after packaging, run `pwsh -File ./Scripts/MeasureCistern.ps1 -ChapelRoute`. The warm-up and two repeat runs render the moving player’s viewpoint while the cistern hound approaches and while the wisp and sentinel fight on the bridge. The offscreen DX12 viewport is native 2560 × 1440 at 100% primary and secondary scale, Epic quality and temporal AA, with sound, dynamic resolution, VSync and the frame cap disabled. The 60 FPS frame budget is 16.67 ms. Logs are in `Saved/Checks/RouteChapel{Warmup,Pass1,Pass2}.txt`.

The reference PC ran Windows 11, a Ryzen 5 7600, RTX 3090 driver 621.47 and the Unreal 5.8.3 Development package (DX12 SM5). The timer buffers consecutive wall-clock game frames. The cistern sample spans the hound approach, sidestep, counterattacks and return to its carcass. The bridge sample starts at the chapel-side threshold, follows the descent and both fights, then ends after the pack inspection. Screenshots are taken in a separate run. Startup, display presentation and the rest of the route fall outside these samples.

These measurements predate Hollowmere and were taken on 11 December 2026. The two repeat runs recorded 7,797 intervals across the two encounters. The slowest took 9.19 ms. Both encounters met the 16.67 ms budget on every sampled frame at the current quality settings.

| Run | Encounter | Frames | Mean ms | p95 ms | p99 ms | Worst ms | Over budget |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Warm-up | Cistern | 1,417 | 5.96 | 6.59 | 6.82 | 8.24 | 0 |
| Warm-up | Bridge | 2,815 | 6.02 | 6.54 | 6.76 | 7.92 | 0 |
| Pass 1 | Cistern | 1,318 | 6.40 | 7.02 | 7.27 | 8.42 | 0 |
| Pass 1 | Bridge | 2,636 | 6.42 | 6.94 | 7.16 | 9.19 | 0 |
| Pass 2 | Cistern | 1,285 | 6.57 | 7.23 | 7.47 | 8.60 | 0 |
| Pass 2 | Bridge | 2,558 | 6.62 | 7.17 | 7.36 | 8.57 | 0 |

### Expansion asset credits

| Content | Origin |
| --- | --- |
| Bell Cistern, dagger and Vault Hound | Original Blender stonework, bell, basin, blade, articulated hound and synthesized scrape. See the [cistern](cistern.md) and [hound](hound.md) guides. |
| Collapsed Armoury | Original forge, barred rack, sentinel, hand axe, round shield, portraits and synthesized iron cues. The amber entrance lantern reuses James Ray Cock’s CC0 Wooden Lantern 01. See the [armoury](armoury.md) and [camp credits](camp.md#sources-and-rights). |
| Root Chapel | Original apse roots, shrine, hovering wisp, projectile, synthesized charge call and stamina phial. The pack portrait uses the phial model. See the [chapel guide](chapel.md). |
| Bridge of Names | Original Blender masonry and memorial carvings. Architecture throughout the expansion reuses the vault kit, including CC0 Poly Haven materials from Rob Tuytel, Amal Kumar, Dario Barresi and Rico Cilliers. See the [vault kit credits](architecture.md#source-and-rights). |

The expansion uses the project's existing Unreal runtime and engine shapes. Original project art carries the same terms as the [original asset audit](adventure.md#asset-audit).
