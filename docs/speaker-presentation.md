# Seated speakers in conversation

[Watch Runa from the aisle through the greeting and exit](speaker-presentation/Runa.mp4) · [Compare the approved walk](runa-motion/attention.mp4) · [See the alternate angle](speaker-presentation/ClearSide.jpg)

## Try it in camp

Install the [Windows prerequisites](../README.md#play-on-windows), including PowerShell 7.2+, Unreal Engine 5.9 and its C++ toolchain. From the repository root, build and launch with

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Approach Runa between the fire and the table. Wait six seconds. Check that her gaze lifts, her supporting fingers stay against the wrap and the talk prompt sits below both arms.
2. Press **E**, immediately **Esc**, then **E** again. Her eyes should turn before her chin. Wait for a blink and a full breath, then take the mural reply. The view should stay still, with both eyes, her hands and the replies visible. Leave and check your aim, mouse and walk.
3. Walk around the fire towards the bucket. Aim at the hood and repeat. Try releasing crouch during a visit and speaking just after jumping. Expect to see the initial view again on exit, then to stand or finish the jump.

## Compare the views

| Approved [Windows package](runa-review.md) | Shared presentation |
| --- | --- |
| ![Talk prompt between table and fire](runa-review/CampExplorer.png) | ![Prompt remains below the supporting fingers](speaker-presentation/CampExplorer.jpg) |
| ![Fire-side greeting](runa-review/CampDialogue.png) | ![Eyes, clasp and arm beside the panel](speaker-presentation/CampDialogue.jpg) |
| ![Approach from the bucket](runa-review/CampOblique.png) | ![Oblique head turn with planted boots](speaker-presentation/CampOblique.jpg) |
| ![Greeting from the bucket](runa-review/CampObliqueDialogue.png) | ![Both replies and the bandage remain clear](speaker-presentation/CampObliqueDialogue.jpg) |

The new images use Win64 Development Editor gameplay at `d567218` with the #70 changes and unchanged Runa assets. Both runs use Unreal 5.9, D3D12 SM5, Epic quality, 1280 × 720, existing camp lights and fixed 60 Hz. Both [approach positions and angles](dialogue.md#original-runa-in-camp) match. Both greetings settle at (747.050, −226.320, 133.000) cm, pitch −20.497°, yaw −84°, roll 0°. Firelight, blink and breath can vary. The [capture commands](runa-camera.md#review-at-1280--720) reproduce the still and motion passes separately.

The opening view leaves the hood, braid and full supporting grip clear of the replies from either approach. The [closer hand view](speaker-presentation/CampHands.jpg) shows the contact at the cuff. The 683 continuous frames at 30 fps match the approved sequence. The prompt leaves the grip clear during the idle, the greeting starts around 10.5 s and the mural answer appears around 18 s. In this take, both lids close around 12.3, 15.5 and 17.8 s. The hands stay together through the breath and answer in samples every third of a second. The player backs away after 21 s. This recording shows simulated timing.

Camp, Explorer and Dialogue passed in the Development Editor. Dialogue adds a switch from Tor back to Runa on foot. A collision-only screen blocks the centre angle. The old camera crossed to the far side at Y = +43 cm. The [new view](speaker-presentation/ClearSide.jpg) stays on the approach side at Y = −43 cm. When a low screen hides the arm from all three angles, the camera keeps the original gameplay view. The tests also check immediate exit, repeat replies, aim and movement recovery, releasing crouch, resuming a jump and Tor’s original first-person framing in this build. These checks exercise player input and the visible camera. Judge gaze, contacts and expression in the captures.

The shared pose, camera and test work used the existing rig and captures, with no new modelling. The first test build started at 12:31:59 and the final Camp check ended at 12:39:56 on 12 December 2026. That eight-minute interval included changes and automated checks, with an unattended motion pass of about two minutes. It excludes initial investigation and later review. It cannot establish hands-on modelling time.

## Set a speaker’s pose and camera

Start with [Runa.json](../Scripts/Humans/Runa.json). Edit `motion` and `portrait` there. If you have an early version 1 definition without those two sections, copy them from the closest speaker before rebuilding. Follow the [authoring prerequisites](runa-rig.md#authoring). For a timing or camera change alone, run from the repository root

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Runa -Part Presentation
```

Every build writes the [compiled preset](../Source/HollowVault/Presentation/Runa.h) from the fitted figure. Keep this generated file with the definition in Git. The presentation pass skips Unreal asset import. Rebuild all parts for a new physical pose, then check the framing in the room. The launch command above recompiles the game. No JSON or art tools are needed during play.

| Fields | How to set them |
| --- | --- |
| `motion.EyeOffset`, `BindOffset` | Start at zero. The build fits the eye midpoint and adds the calibration in seat-local centimetres (±5 per axis, +X forward, +Y right, +Z up). Bind pitch is the negative of the modelled pitch plus calibration (±10°). Runa uses [1.1, 0, −0.1] and −1° to retain (20, 0, 112) and 10° lift from a −11° model. Edda also has 10° lift. |
| `Rest`, `HeadBias`, `Slouch` | Set resting gaze and chin pitch, yaw and roll in degrees (±90°). Leave resting roll at zero. Negative slouch (±20°) leans the chest forward at rest, easing out as the player speaks. |
| `Phase`, `Tempo`, `BreathRate`, `BlinkRate` | Offset elapsed time by 0–60 seconds, then use multipliers of 0.1–3. Tempo changes the turn, glance and greeting. Breath and blink run independently. At 1, one breath takes 4 s and four uneven blinks span 13.7 s. Only the active speaker adopts the listening posture. |
| `MotionRange`, `ChestRange` | Start at 1 (range 0–2). Reduce head travel and glances with the first, chest pitch and lift with the second. Runa’s hands share the chest motion. For a fixed support, anchor the contact in the rig and blend movement into the sleeves. Leave the pelvis, seat and feet planted. |
| `portrait.Lens`, `Target`, `YawOffset`, `FieldOfView` | Position the camera and a distinct aim point in the same seat coordinates (±500 cm). Use degrees for the horizontal offset (±90°) and field of view (20–120°). Adjust these and the detail points manually after changing fit. Look over Mara’s tally, under Tor’s brim and below Edda’s landing lamp. Check the panel and prompt at the smallest supported window. |
| `Details` | Optional list of up to 16 local points (±500 cm) to keep visible. Runa adds the wrapped forearm. The camera checks 12 cm clearance to the eyes and each point, first centrally and then 43 cm to either side, nearer side first. A blocked transition cuts directly to a clear view. |

All five speakers derive from `AVaultPosedSpeaker`. The constructors for [Runa, Mara, Edda and Tor](../Source/HollowVault/VaultSpeaker.cpp) and [Halvar](../Source/HollowVault/VaultShop.cpp) call `Dress` with the Unreal folder name and generated preset. This loads Outfit, Head and Hands together using the [seated rig conventions](runa-rig.md). Keep [conversation and targeting](dialogue.md) independent.
