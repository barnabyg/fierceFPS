# The Collapsed Armoury

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ArmouryRoom
```

At the lantern, listen for the pair of iron knocks around the corner. Take Sunbrand from the entrance bench with E and press R to draw it. Follow the aisle around the bend to the forge. The Oathbound Sentinel stands watch beside the barred equipment rack. Aim at the grille to read its lock.

Try a quick cut against the raised shield. Listen for the ring and look for **Shield held**. Step within striking distance. When the mace rises overhead, hold right mouse or step back. The mace sweeps down and the shield drops away. Release block and tap left mouse while the sentinel recovers. Three well-timed Sunbrand cuts win the fight. Check Tab for 40 XP, walk through the raised grille and double back past the forge to check that the rack stays open.

The same encounter stands in the optional aisle in the adventure. In a fresh practice session the sentinel and the equipment rack return to their starting state. The sentinel holds its assigned post, so later encounters can place it alongside other enemies without changing its guard, attack or recovery timing.

The Blender source in `Scripts/CarveArmoury.py` generates the articulated armour, shield, flanged mace, forge, grille and the two synthesised iron cues. The meshes use the vault's existing iron, bronze, hide, oak and stone materials. `HollowVault.Sentinel` checks the fight, XP and access through player controls.
