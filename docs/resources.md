# Health, stamina and Rowan tonic

Use the [Windows build prerequisites](../README.md) and PowerShell 7.2 or later.
From the repository root, launch the antechamber with two test doses in the pack.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

1. Press Tab, then E. At full health the pack explains why you cannot drink.
   Both doses remain. Escape closes the pack.
2. Tap H once. The red meter shows 70. Hold W and left Shift along the centre
   aisle. After about 2.5 seconds the green meter empties and you slow to a walk.
   Release the keys, wait five seconds, then sprint back with Shift and S.
   Full meters disappear during exploration. Open the pack to see both values.
3. Tap H once more. At 40 health, open the pack and press Enter. Health rises
   to 80 and one dose remains. Press E to reach 100 and empty the pack.
   Another press changes nothing.
4. Close the pack and tap H four more times. Health stops at zero, movement
   and interaction stop, and “You have fallen” appears. Relaunch to start over
   until checkpoint retry is available.

Only the fixture grants the starting stack and binds H. Each tap delivers a blockable 30-damage hit. Draw Sunbrand at the camp table, right click and tap H immediately. A catch costs 15 stamina. Tap H again during recovery to take the full hit.

In ordinary play,
collect the tonic at camp. Item definitions in `Config/DefaultGame.ini` set
`Healing` per dose. Successful use removes one from the selected stack.

## Evidence

The running game test passed on Windows in Unreal 5.8.3. The first capture
shows 70 health and 44 stamina with the centre aisle clear. The pack view
shows 40 health and two doses. Drinking raised health to 80, then 100, and
left the pack empty. Four more hits stopped movement at zero health.
Reproduce the views with
`pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Resource -CaptureResource`.
The captures are under `Saved/Screenshots/WindowsEditor`.

![Injured while sprinting down the aisle](Running.png)

![Two doses available while wounded](Wounded.png)

The meter artwork is original runtime drawing using the existing Unreal HUD
font. No external art or new licences are required. The [project and engine
redistribution terms](../README.md#assets-and-rights) apply.

## Gameplay interface

`AVaultCharacter` exposes `Health()`, `Stamina()`, `IsDefeated()`, `Hurt(amount)`,
`Heal(amount)` and `TrySpendStamina(cost)`. Both meters range from 0 to 100.
Healing returns whether health increased. Spending rejects unaffordable,
nonpositive or nonfinite costs. Spending delays recovery for 0.65 seconds.
Running uses 40 points per second. Rest restores 25 per second. Once exhausted,
sprinting resumes at 30 points if Shift is still held. Defeat prevents healing
and spending. A future retry can observe `IsDefeated()`.
