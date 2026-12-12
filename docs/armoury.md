# The Collapsed Armoury

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ArmouryRoom
```

At the lantern, listen for the pair of iron knocks around the corner. Take Sunbrand from the entrance bench with E and press R to draw it. Follow the aisle around the bend to the forge. The Oathbound Sentinel stands watch beside the barred equipment rack. Look for the iron portcullis with two chains and a sun like the one on the sentinel’s shield. Walk against the grille and press E. You should see **Defeat the Oathbound sentinel** and stay outside the rack.

Stand about 2 m from the sentinel and try a quick cut against the raised shield. Listen for the ring and look for **Shield held**. Even a deflected blow draws the sentinel forward. When the mace rises overhead, step back about 2 m. The swing should miss. After recovering, the sentinel follows and raises the mace again. Retreat more than 6 m from its original post to see it turn back. It keeps any damage you dealt.

For a [timing check](guard-cues.md), stay within reach and hold right mouse halfway through the lift. The guard drops and the mace costs 24 health. Release and watch the mace head on the next swing.

Right click as the mace starts down. The shield drops away. Tap left mouse while the sentinel recovers. Three well-timed Sunbrand cuts win the fight. Turn to the rack on the last hit. The chains rattle faster as the portcullis rises, then slow before a heavy double knock. Keep walking towards the rack and press E several times. The bars should hold you back until you fit underneath. Check Tab for 40 XP and double back past the forge to check that the rack stays open.

[Watch the last block, lift and walk to the rack](portcullis.mp4). The clip pairs the first-person view with the game audio from a second run of the same inputs, aligned on the final hit.

Take the **Hand axe** from the right end of the rack with E. In Tab, select the axe with Down. Its portrait shows the bearded iron head. Compare its 3 stagger and 26 stamina per quick swing with Sunbrand's 2 stagger and 20 stamina.

The practice room has a fresh sentinel through the doorway beyond the rack. Before engaging, select the axe in Tab, press E to equip, close Tab and press R to draw. Approach to about 2 m and tap left mouse. The axe takes a wider swing and lands in 0.29 s. The shield drops and the sentinel twists sideways. Sunbrand lands in 0.16 s. The axe needs another 0.52 s to recover from contact, compared with 0.28 s for Sunbrand. Retreat past the rack before switching back to Sunbrand. Relaunch with the same command to reset both fights.

![Hand axe portrait and Sunbrand comparison](armoury-AxeComparison.jpg)

![Axe drawn against the raised shield](armoury-AxeReady.jpg)

![Shield lowered after an axe hit](armoury-AxeOpening.jpg)

## Compare the shield and weapon block

Use the armoury launch command above. After the grille rises, take the **Round shield** from the middle of the rack. In the practice room a **Cistern dagger** lies at the left end. Take it for the weapon swap.

1. In Tab select the shield and press E. Check that **Main hand** reads **Sunbrand** and **Off hand** reads **Round shield**. Equip the dagger, check both slots, then equip Sunbrand again. Close the pack and draw with R.
2. Approach the practice sentinel with full stamina. Right click as the raised mace starts to fall. The shield rises into view and kicks back when the mace lands. Health stays at 100 and stamina falls to 94.
3. Retreat past the rack and open Tab. Use E on the selected shield to unequip it. With Sunbrand still drawn, return at full stamina and right click as the mace starts down again. Sunbrand catches the blow. Health stays at 100 and stamina falls to 85.
4. The practice checkpoint just inside the sparring area records both slots and the resources you bring in. If you fall, press Enter and check the restored equipment in Tab. Retreat past the forge. The first sentinel should still be down, and you should be able to walk back under the portcullis.

![The pack shows the shield and Sunbrand in separate slots](armoury-ShieldPack.jpg)

![The shield raised against the incoming mace](armoury-ShieldGuard.jpg)

![Impact pushes the shield and glove back and leaves 94 stamina](armoury-ShieldRecoil.jpg)

The adventure uses the same shield and axe rewards. The extra sparring partner, spare dagger and sparring checkpoint belong to the practice room.

See the [Sentinel review and rebuild](sentinel-review.md) for the new articulated suit. The Blender source in `Scripts/CarveArmoury.py` generates the shield, flanged mace, forge and two iron cues. The meshes use the vault's existing iron, bronze, hide, oak and stone materials. `HollowVault.Sentinel` checks the fight, XP, rack pickup and weapon comparison through player controls. The axe meshes come from `Scripts/CarveAxe.py`. The round shield mesh comes from `Scripts/CarveShield.py`. Both pack portraits are renders of the rack meshes.

## Portcullis assets and capture

The checked-in grille carries the chains and a single convex collision hull. The guides stay fixed. `AVaultDoor::ConfigureLiftSounds` uses the chain recording’s duration for the lift and plays a separate stop on arrival. The chain impacts follow each 12 cm of the 2.16 m rise. The door resumes at the matching point in the recording after a mid-lift restore.

To rebuild the grille, guides and sounds from the repository root, use Blender 5.2 on PATH and Unreal 5.9 with its Python plugin.

```powershell
pwsh -File ./Scripts/RebuildPortcullis.ps1
```

To repeat the first-person recording, use FFmpeg on PATH. The fixed-step pass writes a silent clip to `Saved/Checks/Portcullis.mp4`. The real-time pass records the game mix from the last block through the lift as `Saved/BouncedWavFiles/RackRelease.wav`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Portcullis
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Sentinel -CaptureArmoury
```
