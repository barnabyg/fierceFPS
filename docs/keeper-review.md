# The barrow keeper

[Watch the keeper wake, glide and sweep](keeper-review/Keeper.mp4) · [Earlier relic route](cast-baseline/Keeper.mp4)

Use PowerShell 7.2+, Unreal 5.9 and the [Windows build prerequisites](../README.md#play-on-windows). From the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Take Sunbrand from camp with **E** and draw with **R**. Turn the left, middle and right stones once, three times and once to match the [mural](puzzle.md). Follow the cistern and bridge to the burial arch. Look for the bowed mask beneath the eclipse. Step forward, let the keeper reach you and listen for the rising call. The hands should climb clear of the shroud, swing towards you and drop. Right click as the hands start down, then hold left mouse until the power prompt, then release. The first hit leaves 45 health. Retreat to the landing, return and repeat. Check that the treasury gate lifts when the keeper falls. For a retry before victory, take the next hits without blocking and press **Enter**. The checkpoint returns you to the landing.

## Compare in play

| Earlier keeper | New keeper |
| --- | --- |
| ![Old pursuit in the burial hall](keeper-review/BeforePursuit.jpg) | ![The keeper glides below the eclipse](keeper-review/Pursuit.jpg) |
| ![Old warning with both hands out of frame](keeper-review/BeforeWarning.jpg) | ![The keeper lifts both arms](keeper-review/Warning.jpg) |
| ![Old recovery with straight arms](keeper-review/BeforeRecovery.jpg) | ![The keeper lowers the cuffs and opens the hands](keeper-review/Recovery.jpg) |

Both columns use the Guardian approach in Win64 Development Editor gameplay under the original burial hall lights. The earlier take uses `193c528`, the final take `86b4e42` plus #80. These are frames 100, 160 and 189 at the [guide settings](cast-guide.md), 1280 × 720, Epic, 100% screen percentage and 90° field of view. The eye is at (7744.44, 5.42, 154.15) cm facing +X with zero pitch. The camera positions in the paired frames match. The silent clip contains 270 consecutive samples at 30 fps from 60 Hz gameplay. The older [Crossing reference](cast-baseline/Keeper.jpg) approaches slightly farther left with a different loadout.

| [At rest](keeper-review/Wake.jpg) | [Recoil](keeper-review/Recoil.jpg) | [Fall](keeper-review/Fall.jpg) |
| --- | --- | --- |
| ![Bowed antlers and shroud beneath the eclipse](keeper-review/Wake.jpg) | ![The mask tilts back as both wrists turn](keeper-review/Recoil.jpg) | ![The keeper dropping as the treasury gate opens](keeper-review/Fall.jpg) |

* **Silhouette and materials** — White tines stand off the arch above a gold-edged brow. The beads and soft folds catch light in separate bands. The cloak trails behind the sash while the hem stays clear of the floor. The first pass showed cloth through the bottom of the cuffs and partially buried studs. Recessing the cloth and setting the inlays along the mask corrected these. The keeper's own warning light is softer to keep the ivory and seals distinct at full brightness.
* **Movement** — The bowed mask rises before pursuit. Around 5 s both elbows bend and the palms turn up, then sweep down through the block. The wrists stay inside the cuffs. The raised blade cuts across the chest and some fingertips leave the bottom of the frame on impact. The antler tips still pass behind the HUD at close range. The eyes and the raised gesture remain visible. During recovery the hands drop to either side, exposing the chest. The hit then tips the mask back.
* **Play** — Guardian and the alternate Frost Keeper check the locked gate, pursuit, damage, block, return with wounds, victory and repeated passage. Adventure checks two deaths, retry, restored supplies and the route through the treasury. The first native arm change exposed an obsolete arm array on the existing Blueprint. Separate fixed sleeve, cuff and hand bindings passed both forms. Timing, calls, collision, damage, targeting and rewards remain unchanged.

To repeat the clip, add FFmpeg with libx264 to PATH and run the first line from the repository root. It writes `Saved/Checks/Keeper.mp4`. The second walk writes the separate fall view under `Saved/Screenshots/WindowsEditor`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Keeper
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Guardian -CaptureGuardian
```

## Rebuild the keeper

Close Unreal and add Blender 5.2.2 to PATH. In PowerShell 7 from the repository root, run

```powershell
pwsh -File ./Scripts/Keeper/Rebuild.ps1
```

Edit [Keeper.py](../Scripts/Keeper/Keeper.py) in centimetres with the mask facing local −X. The [shared importer](../Scripts/Plate/import_plate.py) checks the staged meshes and material bindings in a disposable Unreal project. The rebuild replaces only `Content/Keeper/Raiment` after checking the packages and retains the prior set under `Saved/Keeper-<id>/Previous`. The game uses the tracked Unreal assets directly. Geometry, surface maps and motion are original project work. No third-party artwork or new redistribution terms apply. The [hall props, audio and alternate form](guardian.md#assets-and-rights) remain separate.

* The [human wool and brass](../Scripts/Humans/surfaces.py) swatches supply dye, tangent detail and roughness. The larger 24 cm wool tile, bleached hems and torn lower pleats suggest a shroud pulled from a damp vault. The binding uses a 26 cm brass tile with 0.93 wear. The nonmetallic ivory borrows its pitting and roughness.
* The [sentinel foundry](../Scripts/Plate/metalwork.py) supplies profile lofts, vertex wear, studs, pivots and exports. The branching rack, curved cheek inlays, eclipse seals, pleats and curling fingers are specific to this keeper. The sleeve ends 34 cm below the shoulder and the wrist sits 29 cm below the elbow. Keep these contacts aligned in [VaultKeeper](../Source/HollowVault/VaultKeeper.cpp) when changing lengths. The hands turn at the wrists. The fingers retain their sculpted curl.

Work on #80 took about 25 minutes elapsed, including two Blender exports and imports, editor builds, waits for a free GPU and multiple gameplay runs. The last export and import took about 20 seconds. I did not time hands-on modelling separately. The existing rebuild handled staging and checks. Fitting the forearms to the player’s close view and keeping trim clear of moving cloth required the most visual iteration.
