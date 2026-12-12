# The echo stone

Use the [Windows, PowerShell 7 and Unreal 5.9 prerequisites](../README.md#play-on-windows). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Timing -Launch -CombatRoom
```

Take Sunbrand and the Cistern dagger from the table on your left with E. Take the round shield from the right table. Press R to draw Sunbrand. Leave the shield in the pack for the first attempt.

## Practise a block

Face the echo stone straight ahead. Press E to call a returning blow without damaging the stone. Watch the orange glow brighten. **Right click once when it flashes white.** Look for recoil, a metallic ring and **Blocked**. With full stamina, Sunbrand leaves you at 85. For the same exercise with the round shield, equip it in Tab, let stamina refill and repeat. A catch leaves you at 94.

Unequip the shield and try holding right mouse about half a second after pressing E. Sunbrand drops after 300 ms. The shield lasts 450 ms. Once the guard drops, the next 400 ms are recovery. A hit then shows **Too early** and costs 20 health. Holding or clicking again during recovery cannot start another attempt. Release and click afresh after recovery. A late click leaves damage in place. **Guard exhausted** means you need to rest.

Each attempt protects against one hit from any direction. A miss costs no stamina. Esc freezes the window. Opening the pack or stowing cancels it. A click during a committed strike is ignored.

## Compare weapons

Aim the centre dot at the stone. The bar at the top of the screen should read **Echo stone** and **100 / 100**. After two close dagger thrusts it should read **72 / 100**. Look away to hide it, then aim back to check the remaining health. The same display works on dungeon foes.

1. Open Tab, select Sunbrand with Up or Down, then press Enter. Highlight the dagger. Its portrait and handling appear alongside Sunbrand's values. Sunbrand has 2.15 m reach, costs 20 stamina on a quick cut and has 2 stagger. The dagger has 1.15 m reach, costs 12 stamina and has 1 stagger. The main-hand label stays on Sunbrand until you confirm the swap.
2. Equip the dagger and close Tab. Press R to draw, then tap left mouse from your starting position. The thrust falls short. Step closer and tap twice, about a third of a second apart. Each thrust removes 14 health from the stone. With the shield unequipped, right click on the flash to catch the returning echo for 15 stamina. Press R to stow.
3. Switch to Sunbrand in Tab and draw again. Tap left mouse twice with a short recovery between presses for a crossing cut and a rising return cut. Hold left until **Power** appears and release for an overhead cut. Right click on the flash to see the weapon recoil. Either weapon can block.
4. Step back and tap repeatedly. Misses still spend stamina. At exhaustion another tap should request rest. Wait for recovery and try again. Opening Tab during a hold cancels it, even if you release after closing the pack.

## Review evidence

[Listen to the game mix](combat-echo.wav). The sequence covers the quick action, block, power action and unblocked return. These recordings predate timed blocking. The sampled 1280 × 720 frames show distinct poses and readable health and stamina. The raised guard briefly covers the centre mark. Check other aspect ratios, physical mouse response and subjective sound balance in play.

![Quick contact](combat-Quick.jpg)
![Prevented damage](combat-Block.jpg)
![Power ready](combat-Power.jpg)
![Unblocked return](combat-Wound.jpg)

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Combat -CaptureCombat` for fresh frames under Saved/Screenshots/WindowsEditor and EchoStone.wav under Saved/BouncedWavFiles. This mode needs graphics and audio. The ordinary automated check runs headless at a fixed simulation rate. It drives player input and reads HUD outcomes, including one health change per action, timed catches, cancellation, stowing, misses, exhaustion and reuse after rest. `HollowVault.Timing` compares weapon and shield against the same echo at 60 and 120 frames per second. `HollowVault.GuardEdges` checks the last protected frame and exact expiry at both rates, including health and stamina costs. It cannot judge animation or sound.

## Reuse

On a held item in Config/DefaultGame.ini, choose `Gesture=Cut` or `Gesture=Thrust`. Set `ChargeTime` (seconds held for a power attack), `QuickImpact` / `PowerImpact` (seconds from release to contact), and `QuickRecovery` / `PowerRecovery` (seconds from contact until the next attack). Set QuickDamage, PowerDamage, QuickCost, PowerCost, BlockCost, ActionReach (centimetres), Stagger, GestureScale and ActionPitch. For example, adding `GestureScale=0.8,ActionPitch=1.2` to Sunbrand gives shorter motions and higher sounds with the same bindings. Use positive durations, costs and scales. The pack compares reach, quick stamina cost and stagger with the equipped main hand. The shared poses assume the [held mesh frame](equipment.md).

A target needs visibility collision and a UVaultVitality component. Set Label and Health and bind OnHit to react to remaining health and incoming stagger. Zero health signals defeat. Each action checks the first visible surface once at the animation peak. The default reach is 2.15 m. For a returning effect call AVaultCharacter::ReceiveImpact once. The stone builds one echo at a time and returns it after 0.95 s within 3 m. This stationary fixture is separate from the guardian.

## Sources and rights

The dagger mesh and portrait, poses, stone arrangement and four sounds are original project work with no additional attribution or separate redistribution licence. The stone reuses the [vault materials](architecture.md) and Epic cube under the [engine terms](../README.md#assets-and-rights). The recording includes the existing [camp mix](camp.md). No external sound samples or paid tools are needed.

Scripts/CombatSounds.py renders the swing, hit, block and wound effects offline. Listen for a brief rush on a miss, a heavier impact on contact and a bright metallic ring on a block. The imported assets are checked in. Follow the [sound rebuild steps](camp.md#rebuild-just-the-sound-effects) to regenerate them.
