# Retry from a safe checkpoint

From the repository root with the [Windows and Unreal prerequisites](../README.md), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Walk from Hollowmere between the well and the fire, then down the barrow steps. Take Rowan tonic and Sunbrand from the camp table with E. Leave the field journal. Draw with R. Open the camp gate and turn the mural stones once, three times and once from left to right.
2. Walk through the raised seal onto the Bell Cistern landing. The checkpoint message names the cistern. Your current health, stamina, pack, equipped gear, experience and outstanding level choices are recorded here.
3. Take the optional wing and lift the bar from the chapel side. Cross the bridge and descend its far stairs. The keeper approach checkpoint activates on the landing inside the burial arch, before the keeper wakes. The open shortcut and any collected gear or defeated enemies are now recorded. Return through the Bell Cistern, past Runa and up the steps to Hollowmere. Walk back to the burial arch. The chapel shortcut should stay open and the keeper approach checkpoint should remain active.
4. Let the keeper hit you. Open the pack with Tab, select the tonic, and press E to drink it. Allow the keeper to defeat you. Press Enter. You should face the resting keeper from the approach with your captured health, stamina and tonic. Stamina resumes its normal recovery. Walk back through the overlook and the mural, and collect the field journal at camp.
5. Fall to the keeper and retry again. The journal should be back on the camp table, the tonic in your pack and the chapel shortcut open. Defeat the keeper, take the Namesake and walk through the [double gate](treasury.md). Return it at the well in Hollowmere when ready.

The optional Mourning Belfry has its own checkpoint just inside the door, before the Warden. Bring the passenger roll and learn the rite from Edda to enter. If you reach the keeper first, you can still return to the Belfry before tolling the bell and save at its threshold, including the Namesake if you already collected it. A death before your next checkpoint restores the standing Warden, the untolled bell and the position of the double gate. Try shutting the gate after a Belfry checkpoint that recorded it open, then retry. The passage should be clear again. After the rite, crossing the keeper approach replaces the Belfry checkpoint and saves the restored crossing.

Quitting ends the session and discards your checkpoint. A retry restores the latest checkpoint, including the enemy health and experience awards recorded there. A door opened or supply collected after that checkpoint returns to its earlier state. A trip to Hollowmere leaves the checkpoint intact. Your purse, pack and Halvar’s stock all return to their recorded quantities on retry. See [trade across a checkpoint](inventory.md#trade-across-a-checkpoint) to check a purchase and two sales over repeated defeats.

The `HollowVault.Checkpoints`, `HollowVault.Retry`, `HollowVault.Guardian` and `HollowVault.Progression` controller scenarios exercise retry, repeat deaths, backtracking and the keeper fight. The `HollowVault.Belfry` and `HollowVault.RelicBelfry` scenarios cover the optional threshold in both route orders.
