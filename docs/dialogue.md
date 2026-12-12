# Talking to the explorer

See [Runa’s conversation view](runa-camera.md) for the close-up, early
cancellation, oblique approach and continuous capture instructions.

Use the [Windows and Unreal prerequisites](../README.md). The meshes and material
are checked in. From the repository root, launch the two-speaker test room with

```powershell
pwsh -File ./Scripts/Game.ps1 Play -DialogueRoom
```

Look down slightly at Runa ahead. Her head should move independently of her
breathing. Press E, then E again to read the clue about the mural. Try moving,
looking around, jumping and opening inventory while the text is up. The view
should stay put. Press Esc, reopen with E and use Down and Enter to ask why she
came. Return to the questions, recover the clue, then select Leave. Walk and
turn right towards Tor. He should have a different question and answer about a
ferry. Check his storm hat and oilskin. Outside the fixture you can find
Runa by the campfire and Tor beside the wreck.

## Author another speaker

Place a VaultSeatedSpeaker or a Blueprint child with its origin on the floor and local
+X facing the visitor. In Conversation set Speaker and replace Lines. For rooms
built in C++, see the Tor example in VaultGameMode.cpp. Each map entry has a
name, the speaker's Text and ordered Replies. Start with `Greeting`. Each reply
has a short Label and the name of its Next line. Link back to Greeting to repeat
questions. A line with no replies still offers Leave. A missing destination ends
the conversation. A missing Greeting or empty speaker name disables talk.
Keep text short enough to fit a single panel. Check each branch at the smallest
target resolution. A visit starts on Greeting unless a discovery unlocks
Revisit or the outcome greeting. Replies can record discoveries.

`AVaultSpeaker` owns collision, interaction and the script. `AVaultSeatedSpeaker`
supplies the shared seat, legs, torso and head animation for Mara, Tor and Edda.
Both the camp and the dialogue room spawn `AVaultRuna`. During a visit,
`UVaultDialogue::ActiveSpeaker()` gives the actor, so presentation code can
identify Runa independently of the displayed name. It returns null once the
menu closes or the actor is gone.

## Art and rights

The model, fabric grain, material graph, motion and dialogue are original
project work. No external art, rig, fonts or recordings were imported for the
speaker. No third-party attribution is required for these additions. The
project grants no separate redistribution licence. Unreal assets and cooked
builds remain subject to the [engine terms](https://www.unrealengine.com/eula/unreal).
Blender 5.2.2 LTS is free software under the GPL. Its licence does not attach
to original meshes exported with it.

To rebuild the art, close running instances, put Blender on PATH and run
`pwsh -File ./Scripts/Explorer/Rebuild.ps1` at the repository root. It imports
into an empty Unreal project under Saved to avoid replacing meshes held by
the game's class defaults, then copies the five assets into Content/Explorer.

## Review

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Dialogue -CaptureDialogue`
to repeat the controller and HUD checks and save eye-level views under
Saved/Screenshots/WindowsEditor. The test checks branching, repeat visits,
dismissal, a second script and control isolation. Judge motion in play.
The test reached both answers, recovered the mural clue after interruption,
closed with Leave and opened Tor's ferry conversation. In the 1280 × 720
camp captures the selected reply is legible and the hood leaves the eyes
visible. The hands and face still look stylised up close. The torso and hood
move as separate rigid pieces. There is no voice or lip sync.

## Original Runa in camp

From the repository root, launch the normal game with the same prerequisites.

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Walk from the entrance to the fire. Approach between the table and the fire,
look down at Runa and press E when Talk to Runa appears. Expect both questions
and Leave. Dismiss with Esc, walk back into the aisle and around the far side
of the fire towards the bucket. The prompt should disappear when looking away.
Aim at her hood from beside the fire and press E to read the greeting again.

These four PNGs preserve the game at `ba967348dd2f7bbefaed75a8e0a29f875bddadcc`
with only the capture walk and logging changes from #58. They use the Win64
Development Editor in game mode, Unreal 5.9.0, D3D12 SM5, default Epic quality
(level 3), 1280 × 720 offscreen, fixed 60 Hz, no sound and unchanged camp lights.
Positions are camera coordinates in centimetres. Angles are degrees with zero roll.

| Original view | X | Y | Z | Pitch | Yaw |
| --- | ---: | ---: | ---: | ---: | ---: |
| [Hearth](runa-baseline/Hearth.png) | 851.405 | 0 | 154.150 | −26 | −90 |
| [Talk to Runa](runa-baseline/CampExplorer.png) | 727.584 | −210.778 | 154.150 | −21.824 | −63.331 |
| [Opening greeting](runa-baseline/CampDialogue.png) | 727.584 | −210.778 | 154.150 | −21.824 | −63.331 |
| [Oblique approach outside dialogue](runa-baseline/CampOblique.png) | 935.187 | −164.481 | 154.336 | −10.251 | −127.832 |

To repeat all four views in a new build, run the following from the repository
root. Camp uses its fixed-step landmark captures here. The separate
`-CaptureCamp` audio review uses real time and can produce different positions.

```powershell
foreach ($walk in 'Camp', 'Explorer') {
    pwsh -File ./Scripts/Game.ps1 Test -Tests "HollowVault.$walk" -CaptureDialogue
    if ($LASTEXITCODE) { throw "$walk failed" }
}
```

Compare the matching files in `Saved/Screenshots/WindowsEditor` with the links
above. Check the eye positions and angles in `Saved/Checks/TestsCamp.txt` and
`Saved/Checks/TestsExplorer.txt`. The fire, breath and head turn can vary between
runs. Keep both approaches outside dialogue in the comparison so changes to
conversation framing cannot hide changes to the model.

After separating the speakers in #58, the four camera transforms matched.
The hood, braid, wrap, seated pose and HUD placement were unchanged. The panel
still hid part of the wrapped arm. This is a limitation of the original framing.

For a visual check of the other seated speakers, use the same Test command with
`-Tests HollowVault.Ferry -CaptureCrab` for `FerryTor.png`, then
`-Tests HollowVault.Registry -CaptureRegistry` for `RegistryEdda.png` and
`RegistryMara.png`. Check Tor's storm hat, Edda's fillet and vestment, Mara's
coat and the shared seated legs. Check the boarding tally and Mara's replies
with `-Tests HollowVault.Tollhouse`.
