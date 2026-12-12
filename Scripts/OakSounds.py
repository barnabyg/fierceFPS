"""Synthesize the oak or cottage leaf's one-second swing and separate latch stop."""

import math
import random
import sys
import wave
from array import array

rate = 48000
rng = random.Random(90)


def render(name, duration, sound, peak=24500):
    samples = [sound(i / rate) for i in range(int(rate * duration))]
    scale = peak / max(map(abs, samples))
    data = array("h", (int(s * scale) for s in samples))
    with wave.open("Saved/" + name + ".wav", "wb") as wav:
        wav.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        wav.writeframes(data.tobytes())


def tap(t, pitch, decay):
    if t < 0:
        return 0
    phase = math.tau * pitch * t
    return math.exp(-t / decay) * (
        math.sin(phase)
        + 0.45 * math.sin(2.39 * phase)
        + rng.uniform(-1, 1) * math.exp(-t * 135)
    )


def swing(t):
    # A sliding fundamental and stick-slip pulses under the squeal of the pin.
    a = math.tau * t
    phase = 104 * a - 27 * math.sin(a) + 0.22 * math.sin(a * 10)
    strain = math.sin(math.pi * t) ** 2 * (0.7 + 0.3 * math.sin(23 * a))
    voice = sum(math.sin(n * phase) / n for n in (1, 2, 4, 6, 9, 13))
    return 0.45 * tap(t, 470, 0.045) + strain * (
        voice + 0.26 * math.sin(phase * 3.08) + 0.06 * rng.uniform(-1, 1)
    )


def latch(t):
    return (
        tap(t, 73, 0.085)
        + 0.72 * tap(t - 0.036, 327, 0.108)
        + 0.3 * tap(t - 0.10, 884, 0.061)
    )


def cottage(t):
    # Small brass latch and a short rising squeak as the weight comes off the pin.
    note = math.tau * (254 * t + 129 * t * t)
    return (
        tap(t, 1100, 0.026)
        + 0.45 * tap(t - 0.041, 515, 0.034)
        + math.sin(math.pi * t) ** 4
        * (0.27 * math.sin(note) + 0.09 * math.sin(2.03 * note))
    )


if "--cottage" in sys.argv:
    render("CottageSwing", 1, cottage, 14800)
    render(
        "CottageLatch",
        0.38,
        lambda t: tap(t, 620, 0.04)
        + 0.84 * tap(t - 0.056, 1180, 0.028)
        + 0.4 * tap(t - 0.06, 213, 0.05),
        17400,
    )
else:
    render("OakSwing", 1, swing)
    render("OakLatch", 0.8, latch)
