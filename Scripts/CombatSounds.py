"""Run with Unreal's Python commandlet. Original mono cues, no samples."""

from array import array
from math import exp, pi, sin, tau
from pathlib import Path
from random import Random
import wave
import unreal as ue


def cue(name, duration, tones=(), air=0, swell=False):
    path = Path(ue.Paths.project_saved_dir()) / (name + ".wav")
    rng = Random(name)
    pcm = array("h")
    noise = 0
    rate = 48000
    for i in range(round(rate * duration)):
        t = i / rate
        x = t / duration
        noise += (0.05 + 0.22 * x) * (rng.uniform(-1, 1) - noise)
        envelope = sin(pi * x) ** 2 if swell else exp(-5 * x) * min(1, t * 500)
        ring = sum(sin(tau * f * t) for f in tones) / max(1, len(tones))
        pcm.append(round(28000 * envelope * (ring + air * noise)))
    with wave.open(str(path), "wb") as out:
        out.setparams((1, 2, rate, 0, "NONE", ""))
        out.writeframes(pcm.tobytes())
    task = ue.AssetImportTask()
    for key, value in dict(
        filename=str(path.absolute()),
        destination_path="/Game/Supplies",
        automated=True,
        replace_existing=True,
        save=True,
    ).items():
        task.set_editor_property(key, value)
    ue.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    assert task.imported_object_paths


cue("Rush", 0.22, air=1.6, swell=True)
cue("Resound", 0.42, (96, 151, 421, 883), 0.65)
cue("Chime", 0.62, (647, 984, 1733, 2410), 0.25)
cue("Bruise", 0.32, (60, 83, 122), 0.65)
