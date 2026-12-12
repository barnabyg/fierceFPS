# Runa’s conversation view

With the [Windows and Unreal prerequisites](../README.md), launch from the
repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Walk to the left of the fire, between the table and the hearth. Look down at
Runa. Check that **Talk to Runa** sits below her wrapped arm, including
when approaching from the side. Press **E** and immediately tap **Esc** while the
view is moving. The familiar prompt and your original view should return.
Press **E** again. The view settles with her eyes and supported arm to the
right of the panel. The player stays where the conversation began.

Press **E** for the mural clue. Try moving the mouse, pressing W, jumping
and opening the pack. The view and the clue should hold. Return with E,
then use Down and Enter for the Namesake answer. Choose **Leave** and
check the original view, prompt and controls. Walk around the far side of
the fire towards the bucket. From there, aim at her hood and press E.
Expect a fresh greeting, the same clear view and no collision with the
pillar. Wait a moment, then press Esc to resume from this side of the fire.

Try speaking while crouched. Release Left Ctrl during the greeting. Esc
should restore the crouched view before you stand. If you speak just after
jumping, the jump should pause and continue from the same height on exit.

## What the camera changes

[Runa’s preset](speaker-presentation.md) sets the close view relative to her
seat, so a breath, head turn or reply cannot move the camera. On entry
the game checks sight lines to her face and forearm. If scenery blocks
the centre, the game tries the nearer side and then the opposite side.
It cuts to the clear angle if the transition would hit scenery or her body. If every close angle is obstructed, the game keeps your
original first-person view and field of view. Held equipment disappears
during the close view. Closing the menu
resumes the normal first-person camera without changing the player’s aim.

## Review at 1280 × 720

These are Development Editor gameplay captures with the original character
and the close view from #60. Compare the [original framing](runa-baseline/CampDialogue.png)
with the [camp greeting](runa-camera/CampDialogue.png), the
[oblique approach](runa-baseline/CampOblique.png), the
[greeting from that approach](runa-camera/CampObliqueDialogue.png) and the
[two-speaker room](runa-camera/Dialogue.png). Check for both eyes under
the hood, the complete wrap and supporting hand, both questions, Leave
and all three key hints. The separate [dialogue checks](dialogue.md)
also exercise Tor without changing his usual framing.

Run these commands separately from the repository root to capture the
stills and a continuous silent walk.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Explorer -CaptureDialogue
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Dialogue -CaptureDialogue
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Explorer -CaptureRunaMotion
```

Find stills under `Saved/Screenshots/WindowsEditor`. The motion run saves
`RunaMotion/Runa0000.png` onwards there. Play the numbered frames in order
at 30 fps. The game advances at a fixed 60 Hz and records every other frame.
This run holds the idle for six seconds and the greeting for seven, takes
the mural reply, dismisses it and backs away. The usual Explorer run
continues around the fire for the angled approach instead. Use `Package`
in place of `Test` for the cooked build and find the images under
`Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`.
