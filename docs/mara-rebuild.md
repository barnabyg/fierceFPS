# Rebuilding Mara and Runa

[Watch Mara’s packaged greeting and exit](mara-rebuild/Mara.mp4) · [See the original clerk](cast-baseline/Mara.mp4) · [Compare Runa’s greeting](speaker-presentation/Runa.mp4)

## Try both conversations

Use the [Windows prerequisites](../README.md#play-on-windows), including Unreal 5.9, its C++ toolchain and PowerShell 7.2+. From a clean checkout, run this at the repository root. It builds, cooks, checks the Tollhouse and opens the game in Hollowmere. The game loads checked-in assets without Blender or extra downloads.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Tollhouse -Launch
```

1. Follow the road through the barrow to the fire. Walk to the left. Press **E** to speak to Runa. Check her raised eyes and supporting fingers. Leave with **Esc**, then return to ask **Why risk coming here?** Take Sunbrand and follow the [route to the Tollhouse](tollhouse.md).
2. Aim at the notched board and read it twice. Move around the short end of the counter. Talk to Mara and check she mentions twelve fares. Ask where the names went. Both eyes, hands and replies should stay clear. Leave and check that aim, walking and turning return.
3. Return to the front of the counter. The board should still offer **Read boarding tally**. Check for a clear view of Mara from the short end.

| Runa by the fire | Mara at the counter |
| --- | --- |
| ![Teal mantle, supporting grip and brass clasp](mara-rebuild/Camp.jpg) | ![Spectacles, tally chain and hands on knees](mara-rebuild/Greeting.jpg) |

**Pass in the clean package.** Runa’s braid, high brows, narrow chin and stained wrap retain the [accepted look](runa-review.md). Mara has a broader jaw and lined cheeks. Both eyes stay clear inside the wire rims. The sharp highlights on her links stand out against the soft wool and darker leather. In the nine-second clip, follow her turn at 2.6 s, blink at 6.23 s, answer at 7.43 s and return to the side view at 8 s. Both cuffs meet the sleeves. The fingers stay on the trousers as the chain rises with the shoulder. The counter edge stays below her hands. Her boots are hard to judge in the shadow here.

## Make a temporary variant

Work in a separate clean checkout. Add Blender 5.2.2 to PATH and check the [authoring prerequisites](runa-rig.md#authoring). Both speakers use the same [CC0 anatomy and original project art](runa-rig.md#source-and-rights). Close the game and editor before each build. Run one line at a time from the repository root. Each build stages a fresh Unreal import under `Saved`, checks it and replaces the selected parts in `Content`.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara
```

Run `pwsh -File ./Scripts/Game.ps1 Play` to inspect each fitting with the walk above. This uses the current assets even if an older package still exists. The game build compiles the [Runa](../Source/HollowVault/Presentation/Runa.h) and [Mara](../Source/HollowVault/Presentation/Mara.h) attention and camera settings. Each build generates these headers from the corresponding definition. Leave motion and portrait values unchanged for the comparisons below. Edit only [Mara.json](../Scripts/Humans/Mara.json).

1. **Head only.** Under `shape`, set `jaw` to 0.84, `cheeks` to `-1.25`, `mouth` to 1.8 and `brows` to `[-0.25, -0.25]`. Set `skin.lines` to 0.2. Run `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara -Part Head`. Check for a narrower chin and lower brows above the russet coat.
2. **Rejected edit.** Change `jaw` to 1.8 and repeat the Head command. Expect `Mara.shape.jaw = 1.8` and the allowed range of 0.75–1.35. Put 0.84 back in the file. Without rebuilding, play again. The last successful head should still be in use.
3. **Cloth.** Keep the face edits and change `finishes.wool.tint` from `"ffdfd8"` to `"35fff8"`. Repeat the full Mara command above because the wool crosses parts. Compare the cap, sleeves and coat in the Tollhouse. Visit Runa to check the teal mantle and clasp.
4. **Restore.** In this disposable checkout only, run `git restore --worktree -- Scripts/Humans/Mara.json` and repeat the full Mara build. Check the original jaw and russet wool in play. Unreal can rewrite equivalent packages during import. Discard the experiment checkout after review.

**Check the fitted parts.** After restoring Mara, change the first knee depth from −44 to −40 and run `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Mara -Part Hands`. Expect `Mara.pose.knees`. A different wrist position needs the matching sleeve and skeleton. The same check rejects a Head pass after a body target change, Outfit after a shared wool tint change and Presentation after a lean change. Restore the original definition before continuing. All four failed trials and the out-of-range jaw trial preserved the installed Mara and Runa assets, fitted snapshots and compiled presets by SHA-256.

## Compare the fittings

| Clean rebuild | Head only, after the rejected edit |
| --- | --- |
| ![Original broad jaw and creased cheeks](mara-rebuild/Rebuilt.jpg) | ![Narrow chin, lowered brows and smoother cheeks](mara-rebuild/Head.jpg) |

| Temporary wool and face | Tracked approach and restored portrait |
| --- | --- |
| ![Variant at the side prompt](mara-rebuild/VariantApproach.jpg) | ![Packaged russet sleeves at the same prompt](mara-rebuild/Approach.jpg) |
| ![Variant speaking after the tally](mara-rebuild/Variant.jpg) | ![Restored face and coat after regenerating from the tracked definition](mara-rebuild/Restored.jpg) |

**Pass.** The new expression is clear under the same cap and glasses before the dye change. The saturated test dye turns the coat dark green and the cap, collar and cuffs bright mint. All three parts use the same wool. The leather and brass keep their colour.

**Isolation and recovery.** We checked installed files with SHA-256 before and after each edit.

- The Head pass left Runa and Mara’s outfit and hands unchanged (72 files). The rejected edit stopped at export and preserved all 98 installed files, including the working head.
- Runa’s 42 files stayed unchanged throughout. Compare [her first rebuild](mara-rebuild/RebuiltCamp.jpg) with [her greeting during the variant](mara-rebuild/VariantCamp.jpg).
- Restoring Mara reproduced all 33 generated PNGs and the material manifest from her first full export. Only review images preserve the variant.

**Camera and build.** On 12 December 2026 we started at `730786d` in a clean checkout. The fresh Win64 Development package used tracked assets before the first art build. The Mara clip, opening pair of portraits and russet side prompt came from that package. All fittings ran in Development Editor gameplay. [Repeat the Mara capture](cast-guide.md#repeat-a-view) and use `-Tests HollowVault.Explorer -CaptureDialogue` for Runa. Both use Unreal 5.9, D3D12 SM5, 1280 × 720, Epic (3), original lights and silent fixed 60 Hz. The Mara clip preserves all 270 frames at 30 fps. Blink phase and firelight can vary.

- Frame 30 at the side prompt matches the [original approach](cast-baseline/Mara.jpg) at (4056.86, −1595.31, 154.15) cm, pitch −19.46°, yaw −1.76°, FOV 90°. The [old conversation](cast-baseline/MaraGreeting.jpg) stayed there.
- Frame 130 settles at (4210, −1478, 160) cm, pitch −39.81°, yaw −112°, FOV 63°. Runa’s portrait keeps the [original camp camera](runa-review.md#matched-gameplay).

**Player checks.** Camp, Explorer, Dialogue, Tollhouse, TradeBuy, TradeSale, TradeRetry and Belfry passed in both builds. These cover dismissal and control recovery, reading the tally again, the two leads, buying, selling, protected goods and the Ivar greeting. TradeRetry buys before reaching the keeper checkpoint, then sells and reads the tally. Both retries restore two marks, sold-out tonic stock and the earlier greeting. Scenarios in the same build run one at a time because they share logs and saved state.

## What the second speaker cost

| Work | Reuse and individual changes | Recorded time on 12 December |
| --- | --- | --- |
| Shared tools | [Definition, fitting, materials and staged import](runa-rig.md#rebuild-review) plus [attention and framing](speaker-presentation.md). Runa kept her original artwork, upward gaze and supported arm. | About 17 minutes for the art workflow and 8 minutes for presentation. Both intervals include checks and overlap. Original modelling time is unknown. |
| Mara | Shared seated anatomy, skin weights, eyelids, articulated fingers, wool, brass and motion. New [cap and posture](mara-seat.md), [face and frames](mara-face.md), [coat, cuffs and chain](mara-coat.md). | About 12 minutes for the initial seat. Face work and checks spanned 13 minutes. The coat fitting spanned 6 minutes in parallel. These intervals include tooling and gameplay. |
| Temporary variant | Five face settings and one dye. No new modelling, code, camera or gameplay work. | 13:21–13:23 covered choosing the values and preparing test commands. |
| Unattended work here | Blender exports and Unreal imports, measured separately from the choices. | Runa 32 s, Mara 22 s, Head 20 s, variant 25 s, restoration 25 s. Clean package through clip encoding took 190 s. |

These are elapsed work intervals. We had no separate hands-on timer and no comparable baseline for a percentage saving. A new pose or silhouette still needs fitting and a camera check. Changing wool affects all three parts, and each review still requires the walk to the counter.
