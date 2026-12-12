# Mourning Belfry

From the repository root, with Unreal Engine 5.9 installed, start the connected adventure in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

At the Bell Cistern, turn south toward the Tollhouse. Face the timber door marked **Mourning Belfry** in the east wall, between the fare counter and the branch signs. Its prompt names the leads you still need. Recover the passenger roll from the Ferry Grave and ask Edda in the Counterweight Shaft to teach you the rite. You can take either branch first and keep all your marks.

Open the door and walk through the low vestibule to the bell floor. The threshold saves a checkpoint with both leads and any relic already in your pack. The Bell Warden lifts a long-handled striker. A metallic warning sounds and a tight amber ring forms at its feet. Step behind a square pier so the stone lies between you and the Warden. The hammer drops and the ring expands across the flags. Stay behind the pier until the wave passes, then close on the lowered hammer and strike the bronze casing. Sunbrand from camp is sufficient. Standing in the open through repeated strokes leads to the ordinary retry prompt at the Belfry threshold.

To [time a block in the open](guard-cues.md#last-crossing), watch the leading edge of the amber wave. With Sunbrand drawn, right click when it is about 1.5 m away. At the entrance the hammer falls well before the wave reaches you. An early hold can leave you exposed for 24 damage.

After the Warden falls, approach the bronze pull near the far wall and press **E** to read the roll and toll the bell. Twelve strokes honour the passengers and the last honours the crossing. Return to the fare counter, sound the taut rope and speak to Mara in her brass spectacles and clerk's coat. The far stair in the Belfry's north wall leads under the bridge tablets and up to the gap in the parapet. Turn east and read the **Last ferry** stone.

The keeper still guards the treasury. Inspect the Namesake in your pack and walk through the double gate to Hollowmere. Aim at the stone rim of the well and press **E** on **Return the Namesake**. After the rite, both the engraving in the pack and Runa's ending name Ivar.

You can also take the relic first and use the double gate before the rite. At the well, leave the prompt alone. Walk down through the barrow, return to the Tollhouse and complete the crossing. The gate stays open for the journey home. To see the ordinary ending, take either original route and return the relic at the well without tolling the bell.

**Retry check.** Complete the rite, take the stair and let the bridge hound defeat you before reaching the keeper approach. Press **Enter**. The Warden is standing again, the rope hangs slack and the stair is closed. After you toll the bell and reach the keeper approach, retry keeps the restored crossing. The controller scenarios `HollowVault.Belfry` and `HollowVault.RelicBelfry` exercise these routes, including two successive Belfry retries and a return from the treasury with the relic already in the pack.

| Inside the Mourning Belfry | Back at the fare counter |
| --- | --- |
| ![The Bell Warden beneath the burial bell, with a stone pier at the edge of the player's view](BelfryWarden.jpg) | ![Mara and her tally at the counter, with the open Belfry door behind her](BelfryMara.jpg) |

These earlier 1280 × 720 editor captures come from `HollowVault.RelicBelfry` with `-CaptureBelfry`. The [Bell Warden review](warden-review.md) shows the recast bronze figure, moving arm and floor wave in play.
