# The Hollow Vault

See the [packaged antechamber review](docs/review.md) for the owner’s decision, eye-level views, playable walkthrough and 1440p frame timings.

From the repository root, run `pwsh -File ./Scripts/Game.ps1 Play` to explore the [vault](docs/architecture.md). Walk up to the closed gate, look at it and press E. The gate should rise and let you through. Beyond it, match the [turning stones to the mural](docs/puzzle.md). Use `-OpenVault` for the original open gallery fixture.

See the [camp walkthrough, stereo recording and asset credits](docs/camp.md).
Collect [camp supplies](docs/inventory.md) with E. Press Tab to inspect the pack, Up or Down to select an item and E or Enter to read the journal. Escape backs out one screen at a time.

Equip [Sunbrand](docs/equipment.md) with E or Enter in the pack. Press R outside menus to draw or stow it.

Try the [echo stone](docs/combat.md) to practise quick and power actions, blocking and stamina recovery.

Approach the [injured explorer](docs/dialogue.md) on the left, aim at her and press E. Use Up or Down to choose a reply, E or Enter to confirm and Esc to leave.

See [health, stamina and healing](docs/resources.md) to try the damage fixture and drink Rowan tonic.

Beyond the solved seal, face the [barrow keeper](docs/guardian.md). If you fall, press Enter to [retry from the seal](docs/retry.md). Victory opens the treasury. The running-game checks are `HollowVault.Guardian` and `HollowVault.Keeper` (alternate encounter).

Try the [treasury and ending](docs/treasury.md) independently with `pwsh -File ./Scripts/Game.ps1 Play -TreasuryRoom`.

## Play the traversal room

Use Windows 11 x64, Git, PowerShell 7.2 or later, Epic's Unreal Engine 5.8.3
with Windows support, and Visual Studio Community 2026 with **Game development
with C++**, x64 MSVC and Windows SDK 10.0.22621.0. These tools are available
free for eligible individual developers. Install the engine in its default
location or set UE_ROOT to the directory containing Engine. No project generation,
editor configuration or asset download is required.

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

Install clang-format 22.1.3 on PATH or via Visual Studio's LLVM tools for Verify.
The command checks C++ formatting and Git whitespace, runs Unreal's header and
compiler checks and MSVC static analysis, drives the running game, scans tracked
text for common private keys and token patterns, builds a Windows Development
package and repeats the scenarios in the packaged game. Logs and fresh automation
reports go under Saved/Checks. Build, analysis and cook share Unreal intermediates
and run in sequence. Both build targets wait for UnrealBuildTool. Packaging waits for AutomationTool
because worktrees share the installed engine. Unreal parallelises compilation. No project package manager
dependencies exist to audit. The credential check has limited pattern coverage.
A CI runner would need the same licensed Windows engine and toolchain installed.
Until one is available run Verify locally on the commit being handed off.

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
- UE 5.8.3 prefers MSVC 14.50. The installed 14.51.36260 emits the specific
  non-preferred version advisory and C4996 on deprecated overrides inside Epic's
  shipped Runtime and Editor headers. Those headers belong to the binary engine.
  Project diagnostics remain enabled. Remove the exceptions when using the
  preferred compiler or when Epic updates the headers.
- In standalone headless play, LogEditorDataStorageUI reports widget factories
  whose purpose 0 is unregistered. These are editor outliner and asset widgets
  absent from gameplay. Recheck when the editor widget registration changes.

## Assets and rights

The traversal layout and lighting are original project work. The project grants
no separate redistribution licence for original work. The empty Entry map,
BasicShapes Cube and its default material come from Epic Games' installed engine.
The repository references them by path. Use and distribution are subject to the
[Unreal Engine EULA](https://www.unrealengine.com/eula/unreal). Distribute engine
content only as permitted within the cooked product, retain proprietary notices,
and include Epic's required Unreal Engine credits when the product has credits.
Do not redistribute standalone engine assets with the source. No paid packs
or third-party art are needed for this room.
