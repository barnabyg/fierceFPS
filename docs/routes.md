# Walk both dungeon routes

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Walk from camp with WASD and look with the mouse. Aim at Sunbrand on the table and press E to take it. Open the gate and turn the three mural stones to **pine, sun, waves** from left to right. Walk through the raised seal.
2. At the [cistern threshold](cistern.md), sight the bronze bell suspended over the basin. Look across the central walkway for the rising stair, then right for the amber lantern. Walk around the bell on the rim and return to the central walkway.
3. **Direct route.** Take the stair opposite the mural and cross the raised bridge. Halfway across, climb the steps on the right to the overlook. Try the door from this side. The bar should hold. Return to the bridge, descend the far stair and pass through the arch into the keeper�s burial hall.
4. **Optional route.** On a second run turn right at the bell. Pass the lantern, walk through the armoury and turn left at the back wall. The [armoury sentinel](armoury.md) guards the rack beside the forge. Follow the aisle past the forge into the [Root Chapel](chapel.md). Use its pillars to approach the wisp, then visit the shrine on the upper landing. At the upper door, press E to lift the bar. Step onto the overlook and look right along the bridge towards the burial hall. Walk down to the bridge, turn around and retrace the steps through the open door. Both routes should let you return to camp for missed supplies.
5. From either route, draw Sunbrand with R, face the keeper, block with right mouse and hold then release left mouse to strike. After victory enter the treasury, take the Namesake and use the outer door. The ending should read **Adventure complete**.

Throughout the route, check that both stairs and the chapel landing clear the standing player in both directions, that the armoury bend hides the exit until you turn, and that the bridge and burial arch are visible from the overlook. The armoury and Root Chapel occupy the optional wing.

The editor and packaged automation scenarios `HollowVault.RouteDirect` and `HollowVault.RouteChapel` walk from camp to departure using player controls. Passing `-CaptureRoutes` to the test runner also records eye-height views under `Saved/Screenshots`.
