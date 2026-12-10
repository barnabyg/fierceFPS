"""Original mono breath and overtone calls. No sampled input."""

from array import array
from math import exp, sin, tau, tanh
from random import Random
import wave

rng = Random(87)
rate = 44100
for name, duration, start, rise in [
    ("Wake", 2.6, 58, 55),
    ("Call", 1.0, 83, 62),
    ("Fall", 2.1, 119, -85),
    ("Breath", 3.4, 64, -9),
]:
    samples = array("h")
    phase = air = bass = 0.0
    for i in range(round(duration * rate)):
        t = i / rate
        u = t / duration
        air += 0.08 * (rng.uniform(-1, 1) - air)
        bass += 0.008 * (air - bass)
        phase += tau * (start + rise * u + 3 * sin(17 * t) + 6 * air) / rate
        throat = sum(sin(phase * f + 3 * bass) / f for f in (1, 1.51, 2, 3, 4.1, 6))
        breath = 2 * bass + air * (0.8 + sin(phase) ** 2)
        envelope = sin(min(1, u * 1.3) * 1.57) * min(1, (1 - u) * 4)
        sound = breath + throat * (0.09 if name == "Breath" else 0.45)
        if name in ("Fall", "Wake"):
            sound += exp(-2 * t) * sin(tau * 249 * t)
        samples.append(round(28500 * tanh(sound) * envelope))
    with wave.open("Saved/" + name + ".wav", "wb") as output:
        output.setparams((1, 2, rate, 0, "NONE", ""))
        output.writeframes(samples.tobytes())
