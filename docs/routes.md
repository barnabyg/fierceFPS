# Walk both dungeon routes

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Walk from camp with WASD and look with the mouse. Aim at Sunbrand on the table and press E to take it. Open the gate and turn the three mural stones to **pine, sun, waves** from left to right. Walk through the raised seal.
2. At the [cistern threshold](cistern.md), sight the bronze bell suspended over the basin. Look across the central walkway for the rising stair, then right for the amber lantern. Walk around the bell on the rim and return to the central walkway.
3. **Direct route.** Draw Sunbrand with R. Dodge the solitary hound at the bell and cut it during recovery. Take the stair opposite the mural. A second hound hunts among the broken name tablets. It can lunge along the deck or the stairs. A sidestep keeps you on the crossing. Open Tab after the fight. The mural, cistern hound and bridge hound give 175 XP in total, leaving you at level 2 with one choice to spend before the keeper. At the side stair, climb to the overlook. Its door is barred from this side.
4. **Optional route.** On a fresh run, turn right at the bell. Pass the lantern and follow the armoury aisle to the forge. Block the [sentinel's](armoury.md) mace, strike during recovery and search the opened rack. Continue into the [Root Chapel](chapel.md). Approach the wisp under cover of the pillars and visit the shrine on the upper landing. These fights, the mural and the shrine bring you to level 3. Open the bar with E and look along the bridge from above. On the deck the wisp covers the sentinel. Close on the wisp first, then meet the mace with your guard. The party on the crossing depends on which creatures you fought or saw attack before your first approach. The open overlook and the direct stair both lead back to the bell.
5. From either route, draw Sunbrand with R, face the keeper, block with right mouse and hold then release left mouse to strike. After victory enter the treasury, take the Namesake and use the outer door. The ending should read **Adventure complete**.

![The memorial parapets and burial arch from the direct stair](bridge-deck.jpg)

![The chapel overlook gives a view of both defenders and the keeper approach](bridge-overlook.jpg)

Throughout the route, check that both stairs and the chapel landing clear the standing player in both directions, that the armoury bend hides the exit until you turn, and that the bridge and burial arch are visible from the overlook. The armoury and Root Chapel occupy the optional wing.

The editor and packaged automation scenarios `HollowVault.RouteDirect` and `HollowVault.RouteChapel` walk from camp to departure using player controls. Passing `-CaptureRoutes` to the test runner also records eye-height views under `Saved/Screenshots`.

The engraved parapets, five pairs of stone arches, cutwater piers, flagstones, corbels and overhead ribs are original Blender geometry in `Scripts/CarveBridge.py`. They share the [vault kit materials](architecture.md). If you drop into the ravine, follow the stair along the south wall back to the cistern end of the span.
