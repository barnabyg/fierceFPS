"""Offline mono sound design. Run with NumPy, SciPy and SoundFile."""

import numpy as np
from scipy import signal
import soundfile as sf
from StepSounds import footsteps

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

footsteps()
