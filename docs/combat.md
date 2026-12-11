# The echo stone

Use the [Windows, PowerShell 7 and Unreal 5.8 prerequisites](../README.md#play-the-traversal-room). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -CombatRoom
```

The fixture places a bronze-marked stone in the entrance and puts Sunbrand in your pack. Ordinary play still requires collecting it.

1. Face the stone, press R and let the hands rise. Tap left mouse. A rush and a resonant note accompany the motion. The stone flashes, its health falls from 100 to 80 and the action spends 20 stamina.
2. Hold right mouse through the returning glow. The guard rises after the action finishes. A chime and **Blocked** confirm that 15 stamina absorbed the echo. Release right mouse.
3. Hold left mouse until **Power** appears, then release. The larger motion spends 45 stamina and leaves 35 health on the stone. Stay close and let the echo return. Expect a low thud, **Wounded** and 80 player health. Another power action after resting should collapse the stone.
4. Step back and tap repeatedly. Misses still spend stamina. At exhaustion another tap should request rest. Wait for recovery and try again. Opening Tab during a hold cancels it, even if you release after closing the pack.

Tap twice with a short recovery between presses. Sunbrand alternates a crossing cut and a rising return cut. Hold until **Power** and release to see the blade drop through contact. The free hand shifts with each swing. Hold guard through an echo to see the blade kick back and settle.

## Review evidence

[Listen to the game mix](combat-echo.wav). The sequence covers the quick action, block, power action and unblocked return. The sampled 1280 × 720 frames show distinct poses and readable health and stamina. The raised guard briefly covers the centre mark. Check other aspect ratios, physical mouse response and subjective sound balance in play.

![Quick contact](combat-Quick.jpg)
![Prevented damage](combat-Block.jpg)
![Power ready](combat-Power.jpg)
![Unblocked return](combat-Wound.jpg)

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Combat -CaptureCombat` for fresh frames under Saved/Screenshots/WindowsEditor and EchoStone.wav under Saved/BouncedWavFiles. This mode needs graphics and audio. The ordinary automated check runs headless at a fixed simulation rate. It drives player input and reads HUD outcomes, including one health change per action, holding block through recovery, cancellation, stowing, misses, exhaustion and reuse after rest. It cannot judge animation or sound.

## Reuse

On a held item in Config/DefaultGame.ini, override QuickDamage, PowerDamage, QuickCost, PowerCost, BlockCost, ActionReach (centimetres), GestureScale and ActionPitch. For example, adding `GestureScale=0.8,ActionPitch=1.2` to Sunbrand gives shorter motions and higher sounds with the same bindings. Keep costs and scales positive. The shared poses assume the [held mesh frame](equipment.md).

A target needs visibility collision and a UVaultVitality component. Set Label and Health and bind OnHit to react to remaining health, including zero. Each action checks the first visible surface once at the animation peak. The default reach is 2.15 m. For a returning effect call AVaultCharacter::ReceiveImpact once. The stone builds one echo at a time and returns it after 0.95 s within 3 m. This stationary fixture is separate from the guardian.

## Sources and rights

The poses, stone arrangement and four sounds are original project work with no additional attribution or separate redistribution licence. The stone reuses the [vault materials](architecture.md) and Epic cube under the [engine terms](../README.md#assets-and-rights). The recording includes the existing [camp mix](camp.md). No external sound samples or paid tools are needed.

Scripts/CombatSounds.py synthesises noise and tones and imports them using Unreal Python. To regenerate, run it with the PythonScriptPlugin commandlet in a blank UE 5.8.3 project and copy Bruise, Chime, Resound and Rush from Content/Supplies to the same game path. The imported assets are checked in.
