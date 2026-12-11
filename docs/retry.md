# Retry from the seal

Use the [Windows and Unreal 5.8.3 prerequisites](../README.md). From the repository root in PowerShell 7, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take Rowan tonic and Sunbrand from the camp table with E. Leave the journal. Press R to draw. Open the wooden gate and turn the stones once, three times and once from left to right.
2. Walk through the seal until the checkpoint message appears. The first awakening fixes this checkpoint for the session. Retreating leaves the keeper wounded. Quitting discards the checkpoint.
3. Let the keeper hurt you. Open the pack with Tab, select the tonic and press E. Let the keeper defeat you with the pack open. Press Enter at the death screen.
4. Expect to face the resting keeper from safety. Check health, stamina and the pack. The tonic should be back and Sunbrand drawn. Stamina resumes its normal recovery. Walk back through both open doors and collect the journal.
5. Fall and retry again. The journal should be back on the table. The tonic and Sunbrand should each exist only in your pack. Defeat the [keeper](guardian.md) to open the treasury. If you missed Sunbrand before the checkpoint, you can always walk back to camp for it.

![The retry choice after defeat](retry-Fallen.jpg)

![The restored pack at the seal](retry-Restored.jpg)

## Running-game evidence

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Retry -CaptureGuardian` to reproduce these views under Saved/Screenshots/WindowsEditor. The rendered UE 5.8.3 run passed. After each death, the pack showed one tonic and one equipped Sunbrand, with both meters at 100. The journal returned to camp after the second death. The keeper survived the first power hit on each attempt, and the final victory opened the treasury. The separate `HollowVault.Guardian` check passed with an empty starting pack. Sprinting into the encounter and retrying restored partially spent stamina. The player could still retrieve Sunbrand and win.

The entrance and seal only open once. The treasury stays locked until victory. The checkpoint preserves the solved stones and their experience. Retry restores your level, unused choices and maximum resources. If you have since defeated the keeper, retry restores it and closes the treasury gate so you can earn that reward again. Collected supplies stay hidden without collision so retry can return later pickups to their original positions.

The overlay and gameplay captures are original project work with no separate redistribution licence. No new external assets or attribution requirements were added. Existing [guardian credits](guardian.md) and [engine terms](../README.md) apply.
