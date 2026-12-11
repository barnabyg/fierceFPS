"""Build three left/right stone pairs from the CC0 recordings in docs/camp.md."""

import numpy as np
from scipy import signal
import soundfile as sf
from SoundDesign import RATE, band, save


def recording(path, speed, low, high):
    samples, rate = sf.read("Saved/" + path, always_2d=True)
    x = signal.resample_poly(samples.mean(axis=1), RATE, round(speed * rate))
    x = band(x, low, high)
    return x / x.std()


def footsteps():
    # The three subway takes have different amounts of lead-in before the heel.
    heels = [(4, 0.0), (3, 0.044), (6, 0.022)]
    for i in range(6):
        foot = "LR"[i % 2]
        sole = recording(
            f"Fantozzi-footsteps/flac/Fantozzi-Stone{foot}{1 + i // 2}.flac",
            0.87,
            140,
            3200,
        )
        number, lead = heels[i % 3]
        speed = 0.94 if foot == "L" else 0.88
        heel = recording(f"0{number}-footstep.ogg", speed, 62, 2400)
        heel = heel[round(RATE * lead / speed) :]
        heel *= np.linspace(1, 0, len(heel)) ** 1.5
        # Round off the sharp heel peaks without masking the softer sole contact.
        heel = 4 * np.tanh(heel / 4)
        heel += 0.38 * band(heel, 80, 330)
        delay = round(RATE * (0.021 + 0.007 * (i % 3)))
        sole[:144] *= np.linspace(0, 1, 144)
        x = np.zeros(max(len(heel), delay + len(sole)))
        x[: len(heel)] += heel
        x[delay : delay + len(sole)] += 0.20 * sole
        x[:96] *= np.linspace(0, 1, 96)
        save(f"Step{i}", x, 0.09, 0.21)


if __name__ == "__main__":
    footsteps()
