"""Render the four original combat sounds offline, then run ImportSounds in Unreal."""

import numpy as np
from SoundDesign import noise, save, strike, timeline

rng = np.random.default_rng(431)
t = timeline(0.35)
# The low displacement of air leads the quicker, brighter edge of the swing.
rush = noise(rng, t, 85, 425) * np.exp(-(((t - 0.109) / 0.054) ** 2))
rush += 0.38 * noise(rng, t, 420, 1750) * np.exp(-(((t - 0.135) / 0.032) ** 2))
rush += 0.10 * noise(rng, t, 1800, 5600) * strike(t, 0.098, 0.04, 0.03)
save("Rush", rush * np.minimum(1, t * 50), 0.092, 0.14)

t = timeline(0.64)


def knock(low, high, decay):
    return noise(rng, t, low, high) * strike(t, 0, decay)


def metal(modes):
    # Each resonance loses energy at its own rate. The high partials die first.
    return sum(
        gain * np.sin(2 * np.pi * freq * t) * strike(t, 0.002, decay)
        for freq, gain, decay in modes
    )


hit = knock(75, 230, 0.056) + 0.78 * knock(350, 1600, 0.022)
hit += 0.6 * knock(1900, 5600, 0.011)
hit += metal([(312, 0.36, 0.054), (731, 0.18, 0.068), (1987, 0.16, 0.042)])
hit += 0.26 * noise(rng, t, 420, 3500) * strike(t, 0.036, 0.049)
save("Resound", hit, 0.152, 0.32)

guard = knock(170, 510, 0.054) + 0.9 * knock(900, 6100, 0.019)
guard += metal(
    [
        (428, 0.53, 0.102),
        (874, 0.34, 0.161),
        (887, 0.21, 0.112),
        (1421, 0.31, 0.091),
        (2310, 0.24, 0.067),
        (3652, 0.18, 0.042),
    ]
)
guard += 0.34 * noise(rng, t, 1300, 4500) * strike(t, 0.057, 0.041)
save("Chime", guard, 0.123)

hurt = knock(48, 134, 0.075) + 0.6 * knock(140, 420, 0.039)
hurt += 0.35 * noise(rng, t, 360, 1900) * strike(t, 0.015, 0.047, 0.004)
save("Bruise", hurt, 0.159, 0.13)
