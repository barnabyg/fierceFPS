# Camp supplies

Use the [Windows prerequisites](../README.md) and run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Press Tab on the road into Hollowmere. The pack should be empty. Close it with Escape, follow the road through the barrow and turn left towards the wooden table before the fire. Look down at the journal until its name appears. Open the pack and try E, W and mouse look. The view should stay still and the journal should remain on the table.

Close the pack, take the journal with E and press E again without moving. Collect the red flask and the silver sword. Each should vanish as you take it. Tab should show one of each. Use Up and Down to inspect the descriptions and revisit the journal clue. Escape or Tab should restore walking, looking and interaction. Inventory inspection does not pause the simulation.

When wounded, select Rowan tonic and press E or Enter. One dose leaves the selected stack only when health increases. See the [damage fixture](resources.md) for a repeatable check. To make another healing item, set `Healing` to the number of points per dose and leave `Pages` empty. For a stamina provision, set `StaminaRestore` to the amount per dose. Set `bStackable=True` to combine separate pickups of that definition in one pack row. Readable pages take priority.

## Marks and appraisals

From the repository root in PowerShell 7, launch the adventure with the [Windows prerequisites](../README.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Open the empty pack on the village road. The purse shows 10 marks above the item details. Close and reopen it to check the balance. Walk through the square and down the barrow steps. Take the Rowan tonic from the camp table and inspect it. Its appraisal reads **8 marks each** for any stack size.

Follow the mural through to the Bell Cistern. Just inside, the stone plinth on the left holds the Cistern dagger and a small bronze mooring cleat. Aim at the cleat and press E to take the **Salvaged ferry fitting**. Inspect both items in the pack. The fitting is worth 10 marks each and the dagger is worth 20. Collecting either leaves the purse at 10. The Stamina draught in the Root Chapel is worth 6 marks per dose.

In the treasury, take the Namesake and inspect it before using the outer gate. Its details show **Quest item** and **60 marks each**. The Field journal and the passenger roll from the Ferry Grave also carry the quest designation. For catalogue additions, set `BaseValue` to the whole-number appraisal for one unit and set `bQuestItem=True` on protected story objects. The purse belongs to the player's pack and restores with it on retry.

## Trade in Hollowmere

From the repository root in PowerShell 7, start a fresh game with the [Windows prerequisites](../README.md#play-on-windows).

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

At the well, look left for [PROVISIONS](shop.md). Open the door with **E**. Aim at Halvar to talk or at the bronze pan to trade. Use **Up** and **Down** to choose **Buy** or **Sell**, then **E** or **Enter** to open the list. Highlight a row to see the price, your purse and Halvar’s stock. Press **E** or **Enter** again to exchange one unit. **Esc** backs out one screen.

| Opening stock | Quantity | Price |
| --- | ---: | ---: |
| Rowan tonic | 1 | 8 marks |
| Stamina draught | 1 | 6 marks |
| Cistern dagger | 1 | 20 marks |

Highlight the tonic and cancel twice. Check **Tab** for 10 marks and an empty pack. Reopen the counter and buy one tonic. Expect 2 marks, one dose and **Sold out**. Try the tonic again, then try the draught. Neither should change your purse, pack or Halvar’s stock. A free dose still waits by Runa’s fire.

### Sell salvage and return

Start a fresh game and skip the shop. Take the Field journal, Rowan tonic and Sunbrand at camp. Draw Sunbrand with **R**, solve the [mural](puzzle.md) and defeat the hound. Take the **Salvaged ferry fitting** and Cistern dagger from the plinth beside the bell. Retrace your steps through the open seal and past the fire to Hollowmere.

Choose **Sell** at Halvar’s pan. Try the journal and equipped sword. Both stay protected. Highlight the fitting for a 5-mark offer. Back out with **Esc**, then reopen **Sell** and confirm the fitting. Expect 15 marks and no fitting. A spare item sells for half its appraisal rounded down. You can sell a spare copy while keeping the equipped one.

Buy both provisions. Expect 1 mark, two tonic doses and one draught. Sell one tonic to bring the balance to 5 marks. For the spare equipment check in `HollowVault.TradeSale`, equip the dagger in **Tab**. Sell the unequipped Sunbrand for 16 marks. Buy Halvar’s dagger for 20, then sell the spare for 10. You should have 11 marks and one dagger still equipped.

Walk back down to the plinth. Both pickups should be gone. On the next visit to Halvar, expect one tonic, one dagger and no draught left in stock.

### Trade across a checkpoint

In a fresh game buy the tonic before entering the barrow. Take the free dose and Sunbrand at camp. Leave the dagger and fitting by the bell. Carry both doses across the bridge until the keeper approach checkpoint appears.

Backtrack to the cistern. Take both pickups and equip the dagger. Talk to Mara at the [Tollhouse](tollhouse.md) before reading the tally. She should direct you to the board. Return to Halvar and sell the fitting and one dose. Expect 11 marks. Descend again, read the tally and ask Mara about the twelve fares.

Let the keeper defeat you and press **Enter**. Expect Sunbrand equipped, two doses and 2 marks. Both pickups should be by the bell again. Take the fitting and dagger, equip the dagger and revisit Mara. She should direct you to the board again. Return to Halvar. Check that the tonic is sold out under **Buy**, then select the fitting under **Sell** and check for zero in stock. Repeat the sales, reading and defeat. The second retry should restore exactly the same inventory, world, dialogue and stock as the first. The controller scenario `HollowVault.TradeRetry` follows this route.

## Level increases

To review both rewards and retry, use the Windows prerequisites above. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

1. Open Tab at camp. Expect level 1 and zero XP. The level-up row first appears when you earn a point. Close the pack, take Sunbrand and draw it with R.
2. Solve the mural by turning the left stone once, the centre three times and the right once. A brief level 2 notice appears. Leave the choice unspent. Trying a solved stone again leaves the reward unchanged.
3. Walk through the seal and defeat the keeper. The final hit opens the treasury and shows the level 3 notice. Open Tab. The header shows the XP cap. The **Level up** row above the pack controls shows two available points and the keys for health and stamina.
4. With some health missing (press H outside the pack if needed), open the pack and press 1. Health should immediately read 110 / 110, with one point left. Close the pack and sprint until exhausted. Open the pack and press 2. Stamina should immediately read 110 / 110, exhaustion should clear and the level-up row should disappear.
5. Close the pack and press H four times. The resource fixture supplies two tonics and the H key deals 30 damage per press. Press Enter to retry. Expect the mural reward and its pending choice, both maxima at 100, a live keeper and a locked treasury. Defeat the keeper again to regain the second choice.

Each award has a stable discovery or encounter ID. The character grants it once per checkpoint history. Each 100 XP earns one increase, up to level 3.

## Add an item

The Tab menu displays both equipment slots, health and stamina above the pack. In Equipment, use E on the round shield to equip or remove it. Changing the main hand preserves the off hand. The selected item's portrait, description and attributes appear on the right. Use Left and Right to cycle through the categories you carry, then Up and Down to choose a stack. E or Enter performs the available action. Returning from a book keeps its category and selection.

For a new portrait, set the item's optional `Portrait` to a transparent texture asset path. Items without a portrait use the compass engraving. The four original portraits use the same models as the world pickups. After generating the FBX files with CarveSupplies.py and CarveTreasury.py, run Scripts/PackPortraits.py in Blender from the repository root and Scripts/ImportPackPortraits.py with the Unreal Python commandlet.

1. Put a static mesh under `Content/Supplies`. Use centimetres and a pivot at the base. The packaging settings cook this directory because the catalogue resolves meshes by path.
2. Add a unique `+Items` line in the VaultInventory section of `Config/DefaultGame.ini`. Set the definition ID, player-facing label, description and mesh object path. Keep descriptions short enough to read alongside six rows. To try a variant, copy the tonic definition with a new ID and label.
3. In `AVaultGameMode::BuildAntechamber`, place a stack with the Supply helper. For example, `Supply({TEXT("Camp.Reserve"), TEXT("Potion"), 2}, {55, 15, 78});` puts two doses in one stack at the right end of the table. The offset is relative to the table base. Replace Potion with the variant ID to use the new definition. Keep the first ID unique and stable across edits. Separate placements retain distinct identities even if they share a definition.
4. Relaunch and collect the new pickup. Expect its own row and quantity unless the definition is stackable. A stackable pickup increases the existing row’s quantity. The pickup transfers its instance, definition ID and quantity to the character's inventory. The catalogue remains unchanged.

For equipment, set the optional [held model](equipment.md) on the definition.

## Extend item actions

Use the character's `UVaultInventory` component. `Has(Item)` checks ownership by definition ID. `Consume(Item)` spends one unit from the first matching stack and returns false if none remains. Handle selected-item actions in `Confirm` and spend an item only when its effect succeeds. Add each available key and action to `Page().Help` as an `FVaultBinding`. The HUD draws those bindings in order in the footer. Gate separate world actions with `AVaultCharacter::HasMenu()`.

## Read the journal and a longer sample

With the same prerequisites, run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

Take the Field journal on the left of the supply table. Aim at the flask, press Tab and select the journal. E or Enter should open Runa's instructions for matching the mural. Press E again while reading. Escape should return to the same single copy, ready to reread. Close the pack and check that the flask is still there.

The switch adds the Watch ledger at the right end of the table. Collect it and open it from the pack. Down advances from first bell to second bell to last bell. Up turns back. Tab or Escape returns to the selected entry, then to play.

To write another book, add `Pages=("First passage.","Next passage.")` to an item in `Config/DefaultGame.ini`. Each string starts a new page. Keep each to a short paragraph like the ledger entries. The reader wraps words and scales down dense pages. Split longer prose across more entries to retain large type. Relaunch after edits.

## Sources

The prop geometry, colour finishes, text and menu layout are original project work with no separate redistribution licence. The trestle reuses the [architecture kit](architecture.md) oak finish with Rob Tuytel's CC0 Medieval Wood maps from Poly Haven. Credit is optional and redistribution is permitted. Epic's engine font is subject to the [engine terms](../README.md#assets-and-rights).

The meshes and materials are checked in. CarveSupplies.py also generates the ferry fitting and the passenger roll. Add `-FerryAssets` or `-PassengerRollAssets` to the Unreal import command below to import the corresponding mesh. To regenerate the original camp supplies with Blender 5.2 and the installed Unreal Python plugin, keep the vault kit in place and run from the repository root.

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
blender -b --python-exit-code 1 -P Scripts/CarveSupplies.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportSupplies.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

## Running-game evidence

Repeat the controller scenario and captures with `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Inventory -CaptureInventory`. Images go under Saved/Screenshots/WindowsEditor. The running game showed one journal after a repeated E press, then three separate rows after collecting the tonic and sword. While the pack was open, movement, jumping, looking and E left the player and journal in place. Movement and look resumed after closing. Inspect the captures for lighting and readability.

![Journal, flask and sword on the camp table](Supplies.png)

![Descriptions and quantities in the pack](Inventory.png)

The same scenario opens the journal beside the flask, returns to the pack, reopens the journal and turns through the ledger in both directions. These 2560 × 1440 game captures show the clue and the longest ledger entry.

![Field journal mural instructions](Journal.png)

![Second bell in the Watch ledger](Ledger.png)
