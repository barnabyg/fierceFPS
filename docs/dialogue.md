# Talking to the explorer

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
ferry. The fixture deliberately reuses the same model. In ordinary play omit
`-DialogueRoom` and find Runa beside the fire. Tor only appears in the fixture.

## Author another speaker

Place a VaultSpeaker or a Blueprint child with its origin on the floor and local
+X facing the visitor. In Conversation set Speaker and replace Lines. For rooms
built in C++, see the Tor example in VaultGameMode.cpp. Each map entry has a
name, the speaker's Text and ordered Replies. Start with `Greeting`. Each reply
has a short Label and the name of its Next line. Link back to Greeting to repeat
questions. A line with no replies still offers Leave. A missing destination ends
the conversation. A missing Greeting or empty speaker name disables talk.
Keep text short enough to fit a single panel. Check each branch at the smallest
target resolution. Visits start afresh and do not change quest state.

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

The default-room check walks from the entrance, approaches Runa from the aisle,
checks her prompt and opens the same greeting. Repeat with
`pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Explorer -CaptureDialogue`.

![Runa at the camp](CampExplorer.png)

![Opening conversation and available replies](CampDialogue.png)
