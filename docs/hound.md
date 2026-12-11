# Vault hound

From the repository root, launch the encounter at the west end of the Bell Cistern.

```powershell
./Scripts/Game.ps1 Play -HoundRoom
```

Pick up Sunbrand from the flagstones ahead with **E**, then draw it with **R**. Walk toward the suspended bell. The hound closes low to the ground, plants its forefeet and rakes one claw twice across the stone. Step sideways during the scrape. It springs straight through the space you occupied, lands chest-low and holds there to recover. Turn, aim down at its flank and tap the left mouse button to strike. Keep moving if it gathers for another spring.

![The hound plants its forefeet and drops its mask before lunging](HoundScrape.jpg)

![The hound skids past and exposes its flank to Sunbrand](HoundRecovery.jpg)

The hound falls onto its side after the killing blow. Open **Tab** to check the 50 XP award. Walk away and return. The body stays down, and further strikes or **E** presses leave the award unchanged. The same hound lives on the main adventure route. The practice start supplies a second copy of Sunbrand for the short walk-in.

The hound’s articulated meshes and claw scrape are original. `Scripts/CarveHound.py` models the hound, paints its brindled coat and synthesizes the audio. `Scripts/ImportHound.py` imports the coat and binds the ivory mask, amber eyes, iron plates and bronze bell in Unreal.
