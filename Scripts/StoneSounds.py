"""Render moving stone, with stops timed to the pillar and door animations."""

import numpy as np
from SoundDesign import noise, save, strike, timeline

rng = np.random.default_rng(725)
for name, stop, level in (("Grind", 0.42, 0.16), ("Lift", 1.0, 0.26)):
    t = timeline(stop + 0.4)
    travel = np.clip(t / stop, 0, 1)
    pressure = np.sin(np.pi * travel) ** 0.6
    friction = np.clip(0.7 + 0.32 * noise(rng, t, 7, 32), 0, 1.5)
    rumble = noise(rng, t, 42, 153)
    grit = noise(rng, t, 230, 1350) + 0.19 * noise(rng, t, 1550, 4100)
    x = pressure * (0.58 * rumble + 0.32 * friction * grit)
    # Uneven catches under load, then the heavy stop and loose grit settling.
    for start in rng.uniform(0, stop, round(stop * 17)):
        x += rng.uniform(0.18, 0.48) * grit * strike(t, start, 0.013)
    knocks = 0.78 * strike(t, 0, 0.061) + 1.42 * strike(t, stop, 0.085)
    x += knocks * (rumble + 0.52 * noise(rng, t, 165, 460))
    for start, gain in ((stop, 0.84), (stop + 0.084, 0.39), (stop + 0.151, 0.21)):
        x += gain * grit * strike(t, start, 0.024)
    save(name, x, level, 0.31)
