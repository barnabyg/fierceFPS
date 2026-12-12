# Runa at the fire

[Watch the Windows package walk](runa-motion/attention.mp4) · [Inspect the opening conversation at 1280 × 720](runa-review/CampDialogue.png)

**Use Runa as the benchmark for the next seated speaker.** Compare the [named rebuild and temporary variants](runa-rig.md#rebuild-review). The clearest change is visible before pressing E. The fingers curl up around the stained wrap, and she turns to meet the player from either side of the fire. This [#57](https://github.com/barnabyg/fierceRPG/issues/57) review covers Runa only.

## Repeat the walk

Install the [Windows prerequisites](../README.md#play-on-windows), including Unreal Engine 5.9 with Windows support, the C++ tools and PowerShell 7.2 or later. From the repository root, build and cook the checked-in assets, run Explorer and launch the game with

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Explorer -Launch
```

1. Click the 1280 × 720 window. Walk towards the fire, then pass between it and the table. Look down at Runa. Wait six seconds at **Talk to Runa**. The prompt should sit below the wrap and supporting fingers. Her shoulders should rise and fall while her boots stay planted. Aim lower for a [second view of the grip](runa-review/CampHands.png).
2. Aim back at her face. Press **E** and immediately **Esc**. Check that your aim and prompt return. Reopen and wait seven seconds. Expect a blink and a small change of gaze. Check her eyes and bandage beside both questions, Leave and the key hints.
3. Ask about the passage. Try W, Space, mouse movement and Tab. The view and mural clue should hold. Choose **Ask something else**, then **Why risk coming here?** with Down and Enter. Expect the Namesake answer. Choose **Leave**. Walk and turn to check control returns.
4. Walk around the far side of the fire towards the bucket. Looking away should clear the prompt. Aim at her hood and check the prompt still leaves the wrap visible. Speak again. Expect a [fresh greeting clear of the pillar](runa-review/CampObliqueDialogue.png). Esc should restore this angled view.
5. Crouch, speak, then release Left Ctrl while reading. Esc should restore the crouched view before you stand. Try speaking just after jumping. The jump should pause during the greeting and resume from the same height on exit.

## Matched gameplay

The [original walk](dialogue.md#original-runa-in-camp) used the Win64 Development Editor at `ba96734` with the capture additions from [#58](https://github.com/barnabyg/fierceRPG/issues/58). The Runa images and clip below use a fresh Win64 Development package built from a clean Git archive of `dc592b5`. This evidence update records the lower talk prompt and the camera regression checks.

Both runs used Unreal 5.9.0, D3D12 SM5, Epic quality (3), 1280 × 720 offscreen, fixed 60 Hz, no sound and the existing camp lights. The logged hearth, prompt and bucket cameras match the original coordinates and angles. The greeting starts from the same player position, then the new camera settles at (747.050, −226.320, 133.000) cm, pitch −20.497°, yaw −84°, roll 0°, from either approach. Firelight, breathing and blink phase vary.

| Original | Packaged |
| --- | --- |
| ![Original hearth](runa-baseline/Hearth.png) | ![Packaged hearth](runa-review/Hearth.png) |
| ![Original talk prompt](runa-baseline/CampExplorer.png) | ![Packaged talk prompt](runa-review/CampExplorer.png) |
| ![Original bucket approach](runa-baseline/CampOblique.png) | ![Packaged bucket approach](runa-review/CampOblique.png) |
| ![Original greeting](runa-baseline/CampDialogue.png) | ![Packaged greeting](runa-review/CampDialogue.png) |

The [continuous clip](runa-motion/attention.mp4) uses all 683 numbered captures in order at 30 fps, one for every two simulation frames. During the idle at 4.5–10.4 s, the prompt sits across the knees and leaves the entire grip visible for a full breath. Watch the entry around 10.5 s, another breath from 12–16 s, the [blink at 14.63 s](runa-motion/Blink.png), the mural answer around 18 s and the return to play after 21 s. The clip shows simulated timing, so use a live run to judge performance.

## Visual verdict

The supplied Skyrim image shows a standing worker gripping a broom in daylight. It sets a useful standard for a recognisable face, weight in the fabric and fingers meeting a surface. Runa’s pose, light and camera differ. Her hair has broader locks and the scarf has more regular folds than the fabric in that image.

| Criterion | Result in the package |
| --- | --- |
| Face and expression | **Pass.** The old join at the nose is gone. The cheek runs into the jaw even from the bucket side. Both eyes catch light beneath the hood. The raised inner brows and parted lips give her a weary expression. |
| Costume and materials | **Pass.** The teal mantle, rust scarf, auburn braid and brass clasp identify her across the hearth. Light catches the clasp and eyes sharply. The wool stays matte, the linen shows threads and the boot leather takes a broader highlight. Folds follow her bent arms and lap. |
| Weight and injury | **Pass.** Her left fingers cup the stained linen on the right forearm. The other hand rests on the cuff. I checked the grip at one-third-second intervals through the close-up, including the reply. It holds through the rise and fall. The knees and boots stay put in the wide view. The close view crops the seat and feet. |
| Motion and fit | **Pass.** Both eyes close and reopen together, the gaze shifts briefly and the shoulders settle. I saw no distracting separation, clipping through the hood, braid, scarf or cuffs, missing materials or sudden pose reset on reply. |
| Reading and recovery | **Pass.** The old panel cut into the forearm. Both approaches now show the complete gesture and panel. The settled camera stays still through replies. Early Esc, repeated visits and Leave restore the original viewpoint and controls. |
| Benchmark | **Pass.** The matched world views show an improvement independent of the closer camera. Reuse the rig, material setup and review walk. Give the next speaker a distinct face and gesture. |

## Checks and source material

Camp, Explorer and Dialogue passed in the Development Editor and the Windows package at `dc592b5`. They cover the route, both approaches, movement and look isolation, both answers, reopening, interruption, Leave and restoration of position, orientation and field of view. Dialogue also checked that the game keeps the original view when all close angles are blocked, restores a crouch before standing and resumes a suspended jump. Tor retained his own framing in the two-speaker room.

The other speakers’ appearances are unchanged. These checks and images come from the earlier review at `6d7c85d`. All three scenarios passed in the Development Editor and Windows package then.

- **Tollhouse** checked the boarding tally and Mara’s leads. [Mara at the counter](runa-review/RegistryMara.png) retains her cap and coat. The counter hides her lower legs.
- **Ferry** checked the bow-seat answer and a return visit. [Tor by the wreck](runa-review/FerryTor.png) retains his storm hat, beard and oilskin.
- **Registry** checked the rite and Edda’s remembered greeting. [Edda upstairs](runa-review/RegistryEdda.png) retains her fillet and vestment. None of the three showed a second body or Runa’s outfit.

For repeat captures use the [fixed-step walk](dialogue.md#original-runa-in-camp) and [Explorer motion instructions](runa-camera.md#review-at-1280--720) with `Package` in place of `Test`. Run the still and motion passes separately. The package writes to `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`.

Playing and cooking use [checked-in Unreal assets](../Content/Runa) and require no Blender installation or separate art download. The [editable sources](../Scripts/Humans), [shared rig, material recipes and rebuild](runa-rig.md#authoring), [face](runa-face.md), [hands](runa-hands.md), [outfit](runa-outfit.md) and [motion](runa-motion.md) cover the authoring process. All 11 archived MakeHuman files matched the hashes in the [source and rights record](runa-rig.md#source-and-rights).
