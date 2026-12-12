# A walk through Hollowmere

With the [Windows prerequisites](../README.md#play-on-windows), run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -Launch
```

Listen for birdsong over the wind on the road into town. The striped produce stands and shuttered houses have no interaction prompts. Follow the taller roofs to the right, walk between the cart and the well and cross towards the stairs. Opposite the market, look for [Halvar’s shop](shop.md). Aim at the bronze pan on his counter to trade. Turn towards the bronze sun on the old stone wall. Pass under it and follow the lanterns down to Runa. The breeze should fade before the campfire. Walk back out and check that both the fire and the well remain visible as your eyes adjust. Follow the village edge to the last cottage, try to walk through the stone banks and return to the road.

## First-person views

See the [packaged walk with the finished shop and well](hollowmere-review.md). The earlier village art study below predates [Halvar’s shop](shop.md).

| Village | Barrow |
| --- | --- |
| ![Approach between grasses](village-Hollowmere.jpg) | ![Outer sun sign](village-Barrow.jpg) |
| ![Square and well](village-Square.jpg) | ![Stairs towards the camp](village-Descent.jpg) |
| ![Village from the arch](village-Home.jpg) | ![Sunlit stairwell](village-Climb.jpg) |

## Verification

The Camp controller scenario follows the flagged road in both directions, visits the fire, walks behind the well and past the stalls, reaches the cottage beyond the shop and checks its collision before returning to the square. The route samples the village perimeter. It does not exhaustively test jumps or every angle of approach.

Repeat the [packaged review](camp.md#review-evidence) for screenshots and separate wall-clock timing runs with no screenshot readback. The three Hollowmere series include the outdoor portions of both walks, the descent and the climb. The 16.67 ms reference corresponds to 60 FPS.

The Windows 11 machine used a Ryzen 5 7600 and RTX 3090. The packaged Development build ran offscreen with D3D12, 2560 × 1440 at 100% resolution, Epic quality, temporal AA, dynamic GI and virtual shadow maps off, Nanite enabled, uncapped with VSync off. Intervals include any host scheduling stalls.

| Route | Frames | Mean ms | P95 ms | Worst ms | Over 16.67 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| Hollowmere | 2127 | 7.26 | 8.63 | 9.84 | 0 |
| Descent | 496 | 8.57 | 9.83 | 11.34 | 0 |
| Climb | 1015 | 7.26 | 8.67 | 10.48 | 0 |

The table uses a dedicated GPU pass. With another Unreal capture running, the same package averaged 15.15 ms outdoors, 17.08 ms on descent and 10.50 ms on the climb. Before the last lighting and trunk collision changes, a separate run averaged 6.81, 8.56 and 7.10 ms respectively. For comparable results, close other rendering sessions first.

[Listen to the packaged approach](village-approach.wav). Bird calls and wind accompany the footfalls on the road. The engine reported audio buffer underruns during real-time capture. Use free play to judge continuity. To repeat the recording on both walks, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -CaptureCamp
```

Under Saved/Package/Windows/HollowVault/Saved/BouncedWavFiles, compare VillageApproach.wav and VillageClimb.wav. CampWalk.wav covers the indoor visit. Real-time captures include controller motion, footfalls and screenshot overhead. Use the dedicated timing pass for performance figures.

## Art and audio

The checked-in village meshes, branch mask, smoke material, wind and bird calls were authored for this project. The material layers use the existing [Vault](architecture.md) and [Camp](camp.md#sources-and-rights) texture sets. The stone ring, lanterns, crates, bucket and mossy rocks come from the Camp kit. No downloads are needed.

To rebuild the village art, add Blender 5.2 to PATH and run from the repository root with the game closed.

```powershell
pwsh -File ./Scripts/Village/Build.ps1
```

The script creates a scratch project under Saved, reuses the Vault and Camp assets there, exports the meshes and sound, then runs the Unreal Python commandlet. A successful import replaces matching files in Content/Village. Look under Saved/Village-*/Saved for the FBX files, source WAV and import logs.
