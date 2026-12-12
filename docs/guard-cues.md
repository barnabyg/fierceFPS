# When to right click

[Watch the hound, wisp, sentinel and keeper at game speed](guard-cues.mp4). The first two show a missed guard followed by a catch. The last two show the swing, a block and a counterattack.

From the repository root on Windows with [the game prerequisites](../README.md#play-on-windows), use PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -HoundRoom
```

Pick up Sunbrand with **E**, draw with **R** and walk towards the suspended bell. Look down at the hound. Hold right mouse during the second scrape. Watch **Blocking** change to **Guard expired**, then **Too early** as the bite takes 12 health. Release the button, turn around and right click once as the mask lifts on the next spring. **Blocked** means your health stayed put and you spent 15 stamina. A sidestep during the scrape also works.

| Clip | Watch for | When a hold is too early | Another way through |
| --- | --- | --- | --- |
| 0 s · [Vault hound](hound.md) | The muzzle lifts after two scrapes. The side view shows the jaws clearly. From above, follow the pale mask and ears. | During the second scrape, 12 damage | Sidestep, then turn to hit during the landing. |
| 8 s · [Root wisp](chapel.md) | A blue spiral separates from the flower. Watch it grow as it travels. Click at about 1.4 m. | With 3 m left to travel, 12 damage | Move behind a pillar or sidestep after it takes aim. |
| 16 s · [Oathbound sentinel](armoury.md) | Let the mace rise past the helm. Click when it starts down. | While the mace is rising, 24 damage | Back out of reach or stagger the sentinel with the axe. |
| 21 s · [Barrow keeper](guardian.md) | Wait through the rising call and watch both hands start down. | While the hands are rising, 20 damage | Move behind the sweep or withdraw to the bridge. |

## Last Crossing

[Watch the three attacks at normal speed](crossing-guards.mp4). The player draws Sunbrand without a shield and deliberately holds too early on the first attack in each pair. Health drops to 84, then 60 and finally 36. Each miss leaves 100 stamina. A fresh tap catches the next attack, preserving health and leaving 85 stamina.

| Encounter | Too early | When to right click | If you prefer to move |
| --- | --- | --- | --- |
| 0 s · [Silt Crab](crab.md) | As the pincer reaches full height, 16 damage | Watch the ivory tips start to swing forward after the two taps. The claw closes on the snap. | Step diagonally past the claw, turn and cut the exposed gills. |
| 3.7 s · [Ink Moth](moth.md) | As the wings fold above the fully spread mark, 24 damage | Look down. Click when the gold outline pinches inward and you hear the rush. The mark vanishes as the feet land. | Step off the ink during the wingbeats. The centre stays put even as the outline narrows. |
| 10.1 s · [Bell Warden](belfry.md) | While the wave is still about 3.5 m away, 24 damage | Follow the bright front edge across the flags. Click with about 1.5 m left. The peal starts the wave and your distance changes the time it takes to reach you. | Keep a stone pier between you and the Warden until the wave passes. |

To try it in the adventure, use PowerShell 7 from the repository root with the [Windows prerequisites](../README.md#play-on-windows).

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

From Hollowmere follow the barrow steps to Runa. Take Sunbrand with **E**, draw with **R** and follow the [Tollhouse route](tollhouse.md). At the intake, aim down and hold right mouse through the first snap. Look for **Guard expired** and **Too early**. Release and tap on the next lunge for **Blocked**. Dodge the third snap to reach the flank. Try the same pair of guards in the Registry and the Belfry using the cues above.

With FFmpeg and libx264 on PATH, `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast GuardCues` records the controller walk to `Saved/Checks` as `Snap.mp4`, `Dive.mp4` and `Pulse.mp4`. The silent clips use D3D12 at 1280 × 720, Epic quality and 30 fps sampled from 60 Hz Unreal Editor gameplay. The edit skips the waits between dives and between waves. The first dive follows the moth. The second watches the mark underfoot. In the aisle a pier partly hides the hammer, but the wave is clear. The camera turns down quickly to follow it. The [closer view](warden-review.md) shows the hammer landing at the peal. This walk checks that both damage and a catch happen when the leading edge reaches the player. The separate Belfry and RelicBelfry walks cover both branch orders, shelter behind the pier and the rite.

## Review and repeat

The first-person views use Unreal 5.9 Win64 Development Editor gameplay, D3D12, Epic, 1280 × 720. The silent recording samples every other frame at 60 Hz and plays at 30 fps. The quick turns between hound attacks come from the controller walk. The HUD briefly covers the muzzle once the blade rises. On the stairs, the wisp and its shot overlap at release. The moving spiral is easier to judge once it drops below the flower. The first unguarded hit there leaves 88 health. The early hold drops it to 76, and the next catch leaves 76 health and 85 stamina.

Use the [cast capture setup](cast-guide.md#repeat-a-view) with `-CaptureCast Hound`, `Wisp`, `Sentinel` or `Keeper`. The clip starts 3 seconds into Hound and 1 second into Wisp, uses the full Sentinel take and starts 1 second into Keeper. The Hound walk now continues past the first sidestep. The Wisp take starts after a first direct hit so the next two shots have the same approach. Older art comparisons use their original walks.

At the forge the raised mace is clearest against the ceiling, to the left of the helm. Sunbrand crosses the mace on the downswing. In the burial hall the keeper takes the player from 24 health to 4 with one unguarded sweep. The next sweep stops at **Blocked**, still at 4 health and now at 85 stamina. Both hands stay visible even when the antlers leave the frame.

The Hound, Chapel, Sentinel and Guardian controller scenarios check an early hold and a fresh press against the same attack. Each checks health and stamina at impact. Separate Keeper, RouteDirect and RouteChapel walks cover the frost variant and both adventure routes. For directional sound and hands-on input timing, use **Play**.
