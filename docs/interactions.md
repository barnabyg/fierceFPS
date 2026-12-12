# Door interaction check

[Watch the camp gate open in first person](Oak.mp4). The silent
Unreal Editor gameplay recording runs at 30 fps. For an audio check follow the
[camp walk](camp.md#runas-camp) and listen for a creak during the swing and
a latch as the leaf comes to rest.

See the [shop walk](shop.md) for the lighter cottage door and its latch.

## Switch and retry

Use the Windows, PowerShell 7, Unreal 5.9 and Visual Studio prerequisites
in the [README](../README.md). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -InteractionRoom
```

1. Walk about 1.5 m forward with W. Aim at the centre of the first door.
   **[E] Open door** should appear. Look at the screen covering its left edge,
   look behind you or back out of the 2 m reach. The prompt should disappear
   and E should do nothing.
2. Approach until the door stops you. Both doors are now within reach. Press E
   several times. Only the first door should rise, taking about a second.
3. Walk through. The second door should explain the lock and stop you even
   after pressing E. Turn right and use the projecting wall switch. Turn back,
   open the oak door and walk through as it swings away. Both doors should
   stay open for the return journey unless you close the oak door.
4. To exercise retry, start the fixture again. After unlocking the oak door,
   stay at the switch and tap H four times. Press Enter. The lock and switch
   should be back. Unlock the door again, press E and immediately walk through.
   Tap H four more times beyond the threshold and press Enter. Look back.
   The door should finish the saved swing and offer **[E] Close door**.

## Door setup

Aim through the threshold or at the open leaf to close a hinged door.
The threshold catches interaction rays without blocking movement or attacks.
Solid walls still hide targets on the other side. To add a
target, implement `IVaultInteraction` on its actor. Return an action label and
availability from `Offer`, or an unavailable explanation for a locked target.
An empty unavailable offer hides the prompt. Handle the player in `Use`.
The HUD and E each resolve focus afresh.

Use `AVaultDoor::Configure` for a lift and leave the configured travel in
centimetres clear above it. For a swing, place the actor at the centre of
the sill with local X normal to the opening. Pass `ConfigureHinge` a
`FVaultHinge` with a bottom-centred mesh, one leaf's thickness, width and
height in centimetres, a one-second creak and a latch sound. Supply a fixed
frame and a second leaf mesh if needed. Leave both sweep areas clear. The
first hinge sits at local −Y and the optional second hinge at +Y. Both
leaves share the same lock, swing and obstruction check. An optional lock
reason replaces the Open action until the switch or encounter calls
`Unlock`. Checkpoints retain the lock, swing side, position and direction.

## Evidence

On UE 5.9 the closed doors stopped the player at 2.58 m and 3.88 m.
After the second retry the player returned to the doorway landing at
5.75 m and walked back to 0.32 m. The camp gate scenario also checks
closing and reopening from each approach and reversing safely.

With FFmpeg and libx264 on PATH, run
`pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Oak` from the repository
root to record the gate under `Saved/Checks/Oak.mp4`. Use `Package` in
place of `Test` for the packaged Windows game.

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Interaction -CaptureInteractions`
to repeat the player-input scenario and save rendered views under
`Saved/Screenshots/WindowsEditor`. Without the capture flag the test runs
headless, checking the HUD text and where the player can walk. It sets the view
through the player controller. Inspect the captures for appearance and use
the manual walkthrough to judge motion.

![First door in reach](Door.png)

![Second door locked](Locked.png)

![Bar visible from the chapel](ChapelBar.png)

## Assets

The oak meshes reuse the [vault materials](architecture.md). To rebuild
from the project root, run `Scripts/CarveOak.py` with Blender 5.2 and
`Scripts/OakSounds.py` with Python 3.12. Run `Scripts/ImportOak.py` through
Unreal's Python commandlet with the legacy FBX importer and editor scripting
enabled. The five imported assets are already included in `Content/Puzzle`.

The fixture cubes, default material and HUD font come from Epic's installed
Unreal Engine. The [asset and redistribution terms](../README.md#assets-and-rights)
apply.
