# Retry from a safe checkpoint

From the repository root with the [Windows and Unreal prerequisites](../README.md), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take Rowan tonic and Sunbrand from the camp table with E. Leave the field journal. Draw with R. Open the camp gate and turn the mural stones once, three times and once from left to right.
2. Walk through the raised seal onto the Bell Cistern landing. The checkpoint message names the cistern. Your current health, stamina, pack, equipped gear, experience and outstanding level choices are recorded here.
3. Take the optional wing and lift the bar from the chapel side. Cross the bridge and descend its far stairs. The keeper approach checkpoint activates on the landing inside the burial arch, before the keeper wakes. The open shortcut and any collected gear or defeated enemies are now recorded. Backtracking to the bell leaves the keeper approach checkpoint active.
4. Let the keeper hit you. Open the pack with Tab, select the tonic, and press E to drink it. Allow the keeper to defeat you. Press Enter. You should face the resting keeper from the approach with your captured health, stamina and tonic. Stamina resumes its normal recovery. Walk back through the overlook and the mural, and collect the field journal at camp.
5. Fall to the keeper and retry again. The journal should be back on the camp table, the tonic in your pack and the chapel shortcut open. Defeat the keeper, take the Namesake from the treasury and depart.

Quitting ends the session and discards both checkpoints. A retry restores the latest checkpoint, including the enemy health and experience awards recorded there. A door opened or supply collected after that checkpoint returns to its earlier state.

The `HollowVault.Checkpoints`, `HollowVault.Retry`, `HollowVault.Guardian` and `HollowVault.Progression` controller scenarios exercise retry, repeat deaths, backtracking and the keeper fight.
