# Door interaction check

Use the Windows, PowerShell 7, Unreal 5.8.3 and Visual Studio prerequisites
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
   open the door, walk through and retrace your steps. Both doors stay open.
   Restart the fixture to reset them.

The centre of the view selects the first surface blocking visibility. To add a
target, implement `IVaultInteraction` on its actor. Return an action label and
availability from `Offer`, or an unavailable explanation for a locked target.
An empty unavailable offer hides the prompt. Handle the player in `Use`.
The HUD and E each resolve focus afresh. A door moves its colliding mesh up by
the configured travel in centimetres, so leave clearance above the opening.

## Evidence

On UE 5.8.3 the closed doors stopped the player at 2.58 m and 3.88 m.
After using the switch and opening the second door, the player reached
6.66 m and walked back to 0.39 m. Both prompts were legible in the captures.

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Interaction -CaptureInteractions`
to repeat the player-input scenario and save rendered views under
`Saved/Screenshots/WindowsEditor`. Without the capture flag the test runs
headless, checking the HUD text and where the player can walk. It sets the view
through the player controller. Inspect the captures for appearance and use
the manual walkthrough to judge motion.

![First door in reach](Door.png)

![Second door locked](Locked.png)

The fixture geometry, lighting, HUD layout and gameplay captures are original
project work under the same terms as the traversal room. Its cubes, default
material and HUD font come from Epic's installed Unreal Engine. The
[asset and redistribution terms](../README.md#assets-and-rights) apply.
No external packs or additional software are required.
