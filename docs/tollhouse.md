# The last ferry

With the Windows and Unreal 5.9 prerequisites in the [project README](../README.md#play-on-windows), run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Take the road through the barrow. At the fire, ask Runa **Why risk coming here?** She names her brother Ivar and points you to Mara. Leave with Esc and ask again. Take Sunbrand and draw it with R.
2. Open the gate and match the mural stones to pine, sun and waves from left to right. At the Bell Cistern, deal with the hound and turn left at the bell. Follow the lit **Tollhouse** sign through the arch.
3. Read the notched boarding tally with E. It counts twelve passengers. Ask Mara where the names went and follow her directions to the **Flooded Lock** and **Registry** signs at the far end of the hall. You can read either sign, reopen the tally and speak to Mara again.
4. Return through the same arch. On the direct stair to the Bridge of Names, look left for **Last ferry** on the first level stretch of the deck. Read the unlettered stone below the lintel. From the bell you can also reach the bridge by the armoury and chapel.

Mara is the ferry clerk. Her counter holds the tally. To sell salvage, walk back through the mural chamber and past the camp to [Halvar’s shop in Hollowmere](shop.md).

See [Mara and Runa](mara-rebuild.md) for the packaged greeting and a temporary character variant.

## Flooded Lock and Ferry Grave

From the Tollhouse, take the signed Flooded Lock doorway. The freight hatch in the west wall has its bar on the far side. Read the lock marks beside the water. A Silt Crab crouches at the intake. Its brass-edged shell turns toward you and catches frontal blows. When the crab taps twice and raises the ivory pincer, step diagonally past it. The pincer snaps along its original heading. Aim at the amber gills beneath the lifted shell and strike with Sunbrand before the crab turns again. Shut the intake wheel and look at the bronze gauge bands. Open the outfall wheel. As the water drops below the towpath, its timber gate lifts. Cross the lower walkway into the wreck.

To check pursuit, draw a snap and back up to the lock marks. After recovering, the crab should follow and snap again. Cross the doorway into the Tollhouse to send it back to the intake. It also breaks off if you leave the bank or get 6 m from its post.

![The intake windlass spans the bank above the wheel](FerryLock.jpg)

[![The Silt Crab raises its ivory pincer against a frontal cut](crab/Raised.jpg)](crab.md)

[Watch the snap and inspect the exposed gills](crab.md#compare-in-play).

Speak to Tor at the stern, ask about the roll and follow the deck to the bow seat. Pick up the oilskin roll and open it in the pack to read the twelve names. The bronze ferry fitting on the same seat is salvage. Follow the short cargo ramp past the bow, lift the freight hatch bar and walk back to Mara. The open hatch works in both directions.

![The split mast and torn sail mark the stranded ferry](FerryWreck.jpg)

[![Tor sits beside the oar in a belted oilskin](tor/Approach.jpg)](tor.md)

To check retry at the Bell Cistern checkpoint, return to the armoury and let its sentinel defeat you. Press Enter. The roll should be back on the bow seat, the water high, the crab guarding the intake again and the freight hatch barred. The `HollowVault.Ferry` scenario makes this journey twice across a retry.

The player-controller scenario `HollowVault.Tollhouse` follows this walk from a new game. `HollowVault.RouteDirect` and `HollowVault.RouteChapel` cover both original journeys to departure.

The [Registry and Counterweight Shaft](registry.md) lead from the second signed door to Edda and the return lift.
