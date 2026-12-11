# Rendering choices for the vault

Keep the current room lighting and conventional meshes. The experiment below changes only a disposable copy. The [packaged review](review.md) remains the reference for the approved look and packaged timings.

## Reproduce the comparison

Close other GPU-heavy applications. From the repository root on the [Windows development machine](../README.md), with a DX12 Shader Model 6 GPU and Unreal's bundled Python and Editor Scripting plugins available, run

```powershell
pwsh -File ./Scripts/CompareRendering.ps1
```

The command builds and checks Camp, creates a project copy under `Saved/Render-<id>`, then runs the same walk for each configuration. Its nested Saved directory contains original PNGs, logs with individual frame intervals and settings, and Comparison.csv. Keep the files needed for review before removing that disposable copy. Allow several minutes for shader compilation and the serial walks. They share a GPU and screenshot paths.

## What the images show

Compare the linked 2560 × 1440 JPEGs at the same landmark. The original PNGs avoid JPEG loss. Fire, dust and exposure can vary slightly between runs.

| Configuration | Entrance | Fire | Door | Observation |
| --- | --- | --- | --- | --- |
| Control | [View](render-Base-Arrival.jpg) | [View](render-Base-Hearth.jpg) | [View](render-Base-Exit.jpg) | The gate and fire are distinct from the entrance. The hearth casts hard, angular shadows. |
| Lumen diffuse GI | [View](render-Lumen-Arrival.jpg) | [View](render-Lumen-Hearth.jpg) | [View](render-Lumen-Exit.jpg) | Warm fill lifts the wall behind Runa and the stone beside the door. The two main landmarks read much as before. |
| Nanite architecture | [View](render-Nanite-Arrival.jpg) | [View](render-Nanite-Hearth.jpg) | [View](render-Nanite-Exit.jpg) | Floor borders appear more prominent and shadowing changes around the arch. The repeated gate planks remain visible. Inspect overlapping surfaces and fallback geometry before converting the kit. |
| Nanite with virtual shadow maps | [View](render-Shadow-Arrival.jpg) | [View](render-Shadow-Hearth.jpg) | [View](render-Shadow-Exit.jpg) | The fire-ring shadow softens and the arch shadow follows the curve more closely. The dark horizontal joints at the entrance stand out. |

## Measured cost

10–11 December 2026, Windows 11, Ryzen 5 7600, RTX 3090 driver 621.47, Unreal 5.8.3 Development editor running standalone with DX12 SM6. Epic scalability, native 1440p, temporal AA, no dynamic resolution, frame cap, VSync or audio. The dynamic reflection method stayed at zero. These are elapsed game-frame intervals including CPU work. They cannot isolate GPU pass times or predict packaged performance on another card.

Each pair gives the first and second run. All eight walks passed the Camp assertions and the settings checks.

| Configuration | Frames | Mean ms | p95 ms |
| --- | ---: | ---: | ---: |
| Control | 2805 / 2783 | 7.24 / 7.30 | 8.07 / 8.12 |
| Lumen diffuse GI | 2008 / 2000 | 10.13 / 10.16 | 11.09 / 11.11 |
| Nanite architecture | 472 / 473 | 43.61 / 43.35 | 60.03 / 57.25 |
| Nanite with virtual shadow maps | 1896 / 1899 | 10.73 / 10.71 | 11.88 / 11.81 |

Lumen added about 2.9 ms per frame for modest fill. The Nanite conversion with conventional shadows exceeded the 16.67 ms target even on average. Virtual shadows recovered about 33 ms in that configuration, leaving the pair about 3.5 ms slower than the control. This is a result for this kit and lighting. Identifying the expensive passes would require a GPU trace. Revisit the pair if denser geometry or softer shadows become a priority.

The control and Lumen view sets were collected before the virtual-shadow trial was revised. The remaining views and all timing runs used the same prepared project. The image runs fix simulation at 60 steps per second. Separate uncapped walks run in forward and reverse configuration order after those captures warm the caches. Each walk includes standing, turning and moving through the camp. The timer checks consecutive frames and buffers samples until the walk ends. The 95th percentile uses nearest rank. Two repeats show run variation only. Startup, display presentation, the deeper rooms and combined Lumen plus virtual shadows remain unmeasured.

## Controls and rejected trials

- Every comparison uses the same SM6 project with mesh distance fields built. The control disables dynamic GI, virtual shadows and Nanite rendering. It draws the fallback meshes from the converted kit, so it is a comparison baseline and may differ from the original assets.
- The Lumen row enables software diffuse GI alone. Hardware ray tracing stays off. Nanite applies to Bay0, Bay1, Rib, Portal, EndWall and Gate. The preparation log records the original flags, enables Nanite material usage and rebuilds those six meshes with full fallback triangle percentage and zero fallback relative error.
- DX12 alone selected SM5 in an early trial. Another trial warned of missing Nanite material usage. Both were discarded. The command now requires logged SM6, checks runtime console values and fails on unexpected diagnostics.
- Virtual shadows with conventional geometry overflowed Unreal’s non-Nanite marking queue. That trial was discarded. Compare the final shadow row with **Nanite architecture** to isolate the incremental cost. Compare Lumen and Nanite individually with the control.
