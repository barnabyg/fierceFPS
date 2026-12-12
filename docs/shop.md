# Halvar’s provisions

With the [Windows game prerequisites](../README.md#play-on-windows) installed,
run this command in PowerShell 7 from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Follow the road into Hollowmere and look left at the well. Find the green
**PROVISIONS** board hanging between two lanterns. Look for the brass handle
and iron straps on the plank door. Approach to within 2 m and press **E**.
Listen for the little double click when the door comes to rest.

![Provisions seen from the village square](shop/Square.jpg)

Walk along the runner to the counter. Aim at Halvar in the green mantle.
He should look up as you approach. Press **E** to read his directions,
then **Esc** to leave the conversation. Lower your aim to the bronze pan
and press **E** for **Trade with Halvar**. Choose **Buy** to see three items,
one of each. Check your 10 marks against the prices. Back out twice with
**Esc** to leave without spending anything. See the [trade walkthrough](inventory.md#trade-in-hollowmere)
for purchases, protected items and a return trip with salvage.

![The swing into the shop](shop/Swing.jpg)

![The shelves and clear way to the counter](shop/Interior.jpg)

![Halvar’s greeting at the counter](shop/Greeting.jpg)

| Aim at the pan | Open Buy |
| --- | --- |
| ![Trade prompt on the counter](shop/Trade.jpg) | ![The starting purse, price and stock](shop/Offers.jpg) |

Aim back through the doorway and press **E** to close it. Open it again
from inside. It should swing out towards the square. Cross the threshold,
close it behind you and come back for a second greeting.

![The way back to the well](shop/Return.jpg)

## Repeat the walk

`HollowVault.Shop` follows that route twice using player controls.
`HollowVault.TradeBuy` checks confirmation and refusals, then uses a purchased
dose and the free camp dose. `HollowVault.TradeSale` revisits the plinth
and the shop after selling salvage. `HollowVault.TradeRetry` checks the
purse, inventory and shop before and after two defeats.

For screenshots of the shop walk, use the first command below.
It writes stills to `Saved/Screenshots/WindowsEditor`.
To record the swing at 30 fps use `-CaptureCast Shop` instead of the test
filter. That command requires [FFmpeg](cast-guide.md#repeat-a-view)
and writes `Saved/Checks/Shop.mp4`. The captures are silent.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Shop -CaptureRoutes
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Shop
```

`HollowVault.Checkpoints` also tests closing the leaf while occupying the
threshold. The leaf should reverse, leaving room to walk through. After
defeat and retry, the shop should be closed as it was when the explorer
first reached the Bell Cistern.

The images show Unreal Editor gameplay with the HUD at 1280 × 720.
The door, shop and sounds are generated from the project’s existing vault
and village materials. The checked-in assets can be rebuilt with Blender
5.2, Python 3.12 and Unreal’s Python and editor scripting plugins using
`pwsh -File ./Scripts/RebuildShop.ps1`. Halvar uses the [shared speaker
rig](mara-rebuild.md) with his own fitted definition. Rebuild him separately
with `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Halvar`.
