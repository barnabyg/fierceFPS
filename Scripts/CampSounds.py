"""Offline mono sound design. Run with NumPy, SciPy and SoundFile."""

import numpy as np
from scipy import signal
import soundfile as sf

rng = np.random.default_rng(412)
rate = 44100


def noise(t, low, high):
    band = signal.butter(2, [low, high], "bandpass", fs=rate, output="sos")
    x = signal.sosfilt(band, rng.normal(size=len(t)))
    return x / x.std()


def save(name, x):
    sf.write("Saved/" + name + ".wav", x * (0.89 / abs(x).max()), rate)


fire, sr = sf.read("Saved/fire.wav")
assert sr == rate
save("Crackle", fire.mean(axis=1))

# Two independently placed sources. Crossfade the tail into the loop head.
for name in ("Draught", "Gallery"):
    t = np.arange(rate * 25) / rate
    x = noise(t, 53, 230) * (0.8 + 0.2 * np.sin(1.7 * t))
    x += 0.22 * noise(t, 250, 970) * (1 + 0.4 * np.cos(0.9 * t))
    if name == "Gallery":
        for start in (4, 4.8, 6.1, 17, 18.2):
            age = np.maximum(0, t - start)
            x += 8 * noise(t, 73, 390) * (1 - np.exp(-180 * age)) * np.exp(-4 * age)
            x += 2 * np.sin(680 * age) * np.exp(-2.6 * age)
    fade = np.linspace(0, 1, rate)
    x[:rate] = fade * x[:rate] + (1 - fade) * x[-rate:]
    save(name, x[:-rate])

for i in range(4):
    t = np.arange(rate // 2) / rate
    # Heel impact, gritty sole contact and a short stone reflection.
    age = np.maximum(0, t - rng.uniform(0.055, 0.095))
    x = noise(t, 60, 230) * np.exp(-35 * t)
    x += 0.45 * noise(t, 260, 3100) * np.exp(-60 * t)
    x += noise(t, 95, 490) * (1 - np.exp(-350 * age)) * np.exp(-31 * age)
    x += 0.30 * noise(t, 900, 5600) * (1 - np.exp(-75 * age)) * np.exp(-20 * age)
    x += 0.19 * np.roll(x, 1750) + 0.09 * np.roll(x, 3270)
    save("Step" + str(i), x)
