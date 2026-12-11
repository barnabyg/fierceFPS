"""Original monster calls. A turbulent breath excites a resonating throat."""

import numpy as np
from SoundDesign import RATE, band, noise, save, timeline

rng = np.random.default_rng(87)


def voice(name, level, times, pressure, pitch, opening):
    t = timeline(times[-1])
    envelope = np.interp(t, times, pressure)
    mouth = np.interp(t, times, opening)
    # Uneven pulses of air give the voice a rough edge without a steady buzz.
    hz = np.interp(t, times, pitch)
    hz *= np.clip(1 + 0.18 * noise(rng, t, 8, 74), 0.45, 1.6)
    phase = np.cumsum(hz) / RATE
    pulses = np.maximum(0, np.sin(2 * np.pi * phase)) ** 4
    air = noise(rng, t, 60, 3900)
    source = air * (0.22 + pulses) + 0.85 * pulses
    chest = band(source, 66, 196)
    closed = band(source, 246, 372) + 0.46 * band(source, 730, 880)
    open_vowel = band(source, 430, 590) + 0.62 * band(source, 1010, 1260)
    throat = chest + closed * (1 - mouth) + open_vowel * mouth
    rasp = 0.07 * noise(rng, t, 1360, 3300) * (0.45 + mouth)
    if name in ("Wake", "Call"):
        # The bronze mask resonates most strongly as the mouth opens.
        throat += mouth * (1.3 * band(source, 809, 839) + band(source, 1480, 1501))
    save(name, envelope * (throat + rasp), level, 0.37)


# Break between inhalation and exhalation. The next breath starts at 4.5 seconds.
voice(
    "Breath",
    0.116,
    [0, 0.63, 1.02, 1.28, 1.7, 2.45, 3.4],
    [0, 0.48, 0, 0, 0.86, 0.5, 0],
    [27, 35, 41, 34, 31, 27, 21],
    [0.3, 0.7, 0.5, 0.4, 0.23, 0.11, 0],
)
voice(
    "Wake",
    0.279,
    [0, 0.24, 0.43, 0.71, 1.14, 1.48, 2.26],
    [0, 0.32, 0.16, 0.87, 1, 0.48, 0],
    [32, 38, 34, 51, 64, 45, 23],
    [0, 0.24, 0.1, 0.5, 0.95, 0.63, 0],
)
# The second, sharper snarl crests just before the attack.
voice(
    "Call",
    0.236,
    [0, 0.09, 0.23, 0.39, 0.71, 0.84, 0.99],
    [0, 0.68, 0.36, 0.69, 1, 0.67, 0],
    [42, 63, 41, 45, 81, 70, 39],
    [0.4, 0.8, 0.17, 0.43, 0.93, 1, 0.52],
)
voice(
    "Fall",
    0.235,
    [0, 0.07, 0.41, 0.76, 1.13, 1.4, 1.91],
    [0, 1, 0.78, 0.45, 0.14, 0.22, 0],
    [81, 73, 65, 41, 29, 33, 21],
    [1, 0.89, 0.58, 0.26, 0.17, 0.1, 0],
)
