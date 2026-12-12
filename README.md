# The Hollow Vault

Runa came to recover a silver relic engraved with the names of the valley’s lost. She made it as far as the fire. Take her supplies, find a way through the sealed barrow and bring the Namesake home.

![Inside the vault](docs/adventure-Arrival.jpg)

## Play on Windows

Use Windows 11 x64, a DX12 graphics card, Git, PowerShell 7.2 or later, and Unreal Engine 5.9 with Windows support. In Visual Studio Community 2026, install **Game development with C++**, **MSVC Build Tools v14.50 for x64/x86**, and Windows SDK 10.0.26100.0. The tested combination is UE 5.9.0 and MSVC 14.50.35739. MSVC 14.51 can stay installed alongside 14.50.

The scripts look up the registered Unreal 5.9 installation, then check `Program Files/Epic Games/UE_5.9`. For a custom location, set `UE_ROOT` to the directory containing `Engine`. An explicit `-UE` path takes precedence in Game.ps1 and CompareRendering.ps1. The art is checked in.

Double-click `run.bat` in the repository root to start the game. It opens the local packaged build if available. On a fresh checkout it builds and launches the game through Unreal.

To build, cook, test and launch a Windows package, run this from the repository root

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Allow time for the first build and shaders. Click the game window to capture the mouse. To play again, open `Saved/Package/Windows/HollowVault.exe` with its sibling directories intact. For quicker development runs use `pwsh -File ./Scripts/Game.ps1 Play`. Neither command requires opening the editor yourself.

Compare [the original four speakers and seven creatures](docs/cast-review.md) in the Windows game. Meet the fifth speaker, Halvar, in [his shop in Hollowmere](docs/shop.md). The review pairs gameplay views with motion clips, [frame times](docs/cast-review.md#frame-times) and a [character rebuild](docs/cast-review.md#rebuild-a-speaker). See [Runa at the fire](docs/runa-review.md) for the original benchmark and the [cast guide](docs/cast-guide.md) to repeat the captures.

| Action | Controls |
| --- | --- |
| Walk and look | WASD and mouse. Hold left Shift to sprint or left Ctrl to crouch. Space jumps. |
| Talk, take or operate | Aim the centre dot at something nearby and press E. |
| Pack and conversation | Tab opens the pack. Up and Down select an item or a reply. Left and Right filter pack categories. E or Enter confirms. Esc backs out one screen. The pack leaves the world running. |
| Trade | Aim at the bronze pan in [Halvar’s shop](docs/shop.md) and press E. Choose Buy or Sell with Up and Down. E or Enter confirms one unit. Esc backs out. |
| Drink | In Tab select Rowan tonic for health or Stamina draught for stamina. Press E or Enter. A full resource preserves the dose. |
| Level increase | Open Tab and find the **Level up** row above the pack controls. Press 1 for health or 2 for stamina. Spending a point raises the chosen maximum by 10 and immediately fills that stat. Close the pack to save unspent points for later. |
| Weapons | Take a weapon, equip it in Tab, then press R to draw or stow. Click left to strike, hold and release for a stronger strike, or right click just before impact to block one blow from any direction. A weapon guards for 300 ms and costs 15 stamina on success. |
| Shield | Equip or unequip the round shield in Tab. It stays on the off hand when you switch weapons. With a weapon drawn, a right click guards for 450 ms and a catch costs 6 stamina. Allow 400 ms to recover before clicking again. See the [armoury comparison](docs/armoury.md#compare-the-shield-and-weapon-block). |
| Foe health | Aim the centre dot at a foe within 20 m to see its name, health bar and current / maximum health at the top of the screen. |
| Pause and retry | Esc in the world pauses and shows controls. Esc resumes. Q opens the quit prompt. Press Q again to end the run or Esc to return to pause. After defeat press Enter to retry. The checkpoint lasts only for this session. |

The [combat HUD screenshot](docs/hud.png) shows a blocked strike, the keeper's remaining health and the stamina cost. To check the HUD in camp, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Start on the road into Hollowmere. Press Tab to check your 10 marks and Tab again to close the pack. Walk between the well and the fire. Take the stone steps beneath the sun emblem and find Runa on the left. Aim at her. A framed **E** should appear beside **Talk to Runa** below the centre dot. Look away to dismiss it. Sprint with Shift and W to see the stamina gauge at the lower right. Stop and let it refill to clear the gauge. Press Esc to compare the lettering and key hints with the pause menu.

See the [menu screenshots, including the ending](docs/menus.jpg). To try the menus from camp with the journal and multi-page watch ledger available, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

Speak to Runa and move between replies. Take the books, open the pack with Tab, select the ledger and press Enter. Turn a page with Down, then press Esc twice to return to camp. Open pause with Esc and try Q followed by Esc. The controls should reappear with the world still paused.

For a first visit, try finishing with just the in-game clues. For a short pause check, speak to Runa and press Esc twice. The first press should return to the camp and the second should pause. Resume, look around and walk to the table. Repeat during the encounter and check that you take no damage until you resume. With the relic, the double gate leads back to Hollowmere. Aim at the well and press E on **Return the Namesake** to finish.

## The Last Crossing

Ask Runa about her journey. Six optional rooms beyond the Bell Cistern explore the fate of the valley’s last ferry. Mara keeps the boarding tally at the Tollhouse. Bring salvage back to [Halvar in Hollowmere](docs/inventory.md#trade-in-hollowmere) to pay for provisions. You can still bring the Namesake home by either original route.

For a first visit, use the Windows prerequisites above. From the repository root in PowerShell 7, build and launch a fresh packaged game with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Crab -Launch
```

You start in Hollowmere with 10 marks. The path through the barrow leads down to Runa’s fire and free supplies. You can walk back to the square at any time. Follow whichever lead interests you and try to bring the relic home. An observer can use the [first-visit sheet and packaged encounter results](docs/last-crossing-review.md). The [Tollhouse](docs/tollhouse.md), [Registry](docs/registry.md) and [Belfry](docs/belfry.md) walkthroughs contain spoilers.

The direct stair and the optional armoury and chapel meet at the Bridge of Names. Both lead to the keeper and the Namesake. For spoilers, see the [two route scenarios and expansion playtest](docs/routes.md). Earlier captures and authoring examples are in the [original adventure review](docs/adventure.md).

## Development rooms and systems

Normal play connects [Hollowmere](docs/camp.md#hollowmere-and-the-barrow), the [camp](docs/camp.md), [mural](docs/puzzle.md), [Bell Cistern](docs/cistern.md), [two routes beyond the mural](docs/routes.md), [Vault hound](docs/hound.md), [Root Chapel](docs/chapel.md), [keeper](docs/guardian.md) and [treasury](docs/treasury.md). The [explorer](docs/dialogue.md), [pack](docs/inventory.md), [equipment](docs/equipment.md), [combat](docs/combat.md), [resources](docs/resources.md) and [retry](docs/retry.md) guides include focused checks. Use `Play -OpenVault` for the [open gallery](docs/architecture.md).

### Play the traversal room

From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -TraversalRoom
```

Allow time for the first build and shader compilation. Click the game window to
capture the mouse. Look around, walk with WASD, hold left Shift to sprint and
press Space to jump. Walk up the steps on the left and down the other side.
Walk into the central passage standing. Its lintel should stop you. Hold left
Ctrl to enter, release halfway through and keep walking. You should stay low
until clear, stand automatically and stop at the far wall. Use Alt+F4 to quit.

See the [door interaction check](docs/interactions.md) for a separate playable
fixture with E prompts, a locked door and a wall switch.

## Verification and packaging

From the repository root, the canonical check is

```powershell
pwsh -File ./Scripts/Game.ps1 Verify
```

For Verify, install Python 3.12 and the pinned check tools once from PowerShell 7.4 or newer (or install clang-format 22.1.3 through Visual Studio).

```powershell
python -m pip install clang-format==22.1.3 ruff==0.14.10 mypy==1.19.1
Install-PSResource PSScriptAnalyzer -Version 1.24.0 -Scope CurrentUser -TrustRepository
```

Hosted Windows CI runs `pwsh -File ./Scripts/Portable.ps1` on pushes and pull requests. It checks tracked C++ formatting, Git whitespace, Python formatting, lint and types, PowerShell formatting and static diagnostics, runner failure handling and credential patterns. Fix PowerShell formatting with the pinned module's default Invoke-Formatter. Python checking covers unannotated bodies but cannot validate embedded Blender and Unreal APIs or optional audio libraries without portable stubs. Revisit those named imports when stubs are available. Blender and Unreal scripts add the local helper directory to the embedded interpreter's search path before importing those helpers. Remove each inline E402 exception when its host can import the helper without this path setup. The optional art downloader compares Poly Haven's MD5 transfer checksums over HTTPS. Switch to a stronger digest when the provider supplies one.

Full Verify includes these portable checks.
The command checks C++ formatting and Git whitespace, runs Unreal's header and
compiler checks and MSVC static analysis, drives the running game, scans tracked
text for common private keys and token patterns, builds a Windows Development
package and repeats the scenarios in the packaged game. Logs and fresh automation
reports go under Saved/Checks. Build, analysis and cook share Unreal intermediates
and run in sequence. Scenarios also run serially because each executable writes
to the same Unreal Saved directory, including logs, screenshots and audio. Local
runs collect failures across the suite. Setting CI stops at the first failure.
Both build targets wait for UnrealBuildTool. Packaging waits for AutomationTool
because worktrees share the installed engine. Unreal parallelises compilation. No project package manager
dependencies exist to audit. The credential check has limited pattern coverage.
The hosted runner has no licensed Unreal installation. Run Verify locally on the exact handoff commit for the Unreal compiler, MSVC analysis, gameplay, cook and packaged checks. Keep GPU reviews local too.

For quicker checks substitute Test to build and run headless gameplay automation,
or Package to build, cook, archive and smoke-test Windows. Launch
`Saved/Package/Windows/HollowVault.exe` and keep its sibling directories intact.
Use `-Tests HollowVault.Gate` to check the closed gate, the E prompt and passage
into the gallery. Use `HollowVault.Puzzle` for the mural, passage and return to camp. Other filters are `HollowVault.Architecture` (clear passage),
`HollowVault.Traversal`, `HollowVault.Interaction`, `HollowVault.Inventory`, `HollowVault.Dialogue` (two-speaker room), `HollowVault.Explorer` (camp conversation) and `HollowVault.Camp`. Close running game instances before
rebuilding. The automation injects controller key and mouse events at a fixed
simulation rate and checks the resulting eye position and orientation. It does
not exercise physical mouse capture or judge rendering quality.

### Traversal evidence

![Eye-level view of the traversal room](docs/traversal.png)

Reproduce the capture with `pwsh -File ./Scripts/Game.ps1 Test -CaptureTraversal`
on a graphics-capable machine. Look under Saved/Screenshots/WindowsEditor.

On UE 5.8.3 the running game stopped at x = 3.16 m before the lintel. Eye height
was 1.54 m standing, 0.74 m after releasing crouch under cover, 1.54 m again at
the far wall and 2.36 m during the jump. The view rose to 2.33 m on the steps.
The room is a collision fixture. Its plain surfaces are temporary.

### Engine diagnostics

Game.ps1 retains raw logs and fails on unexpected warning diagnostics. Revisit
these exceptions whenever upgrading UE or MSVC.

- AutomationTool reports waiting for another instance as a warning. Only its
  exact mutex wait notice is allowed. Recheck if Epic changes the mutex or its
  diagnostic. A timeout or failed package still fails verification.
- In standalone headless play, LogEditorDataStorageUI reports widget factories
  whose purpose 0 is unregistered. These are editor outliner and asset widgets
  absent from gameplay. Recheck when the editor widget registration changes.

## Assets and rights

See the [asset audit](docs/adventure.md#asset-audit) for engine and CC0 credits, and the [expansion asset credits](docs/routes.md#expansion-asset-credits) for the new rooms, enemies and equipment.

The traversal layout and lighting are original project work. The project grants
no separate redistribution licence for original work. The empty Entry map,
BasicShapes Cube and its default material come from Epic Games' installed engine.
The repository references them by path. Use and distribution are subject to the
[Unreal Engine EULA](https://www.unrealengine.com/eula/unreal). Distribute engine
content only as permitted within the cooked product, retain proprietary notices,
and include Epic's required Unreal Engine credits when the product has credits.
Do not redistribute standalone engine assets with the source. No paid packs
or third-party art are needed for this room.
