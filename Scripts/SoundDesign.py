"""Offline helpers for mono one-shots. Times are in seconds, frequencies in Hz."""

import numpy as np
from scipy import signal
import soundfile as sf

RATE = 48000


def timeline(duration):
    return np.arange(round(duration * RATE)) / RATE


def band(x, low, high):
    sos = signal.butter(2, (low, high), "bandpass", fs=RATE, output="sos")
    return signal.sosfilt(sos, x)


def noise(rng, t, low, high):
    x = band(rng.normal(size=len(t)), low, high)
    return x / x.std()


def strike(t, start, decay, attack=0.001):
    age = np.maximum(0, t - start)
    return (1 - np.exp(-age / attack)) * np.exp(-age / decay)


def save(name, dry, level, wet=0.23):
    # A few early reflections followed by diffuse, treble-damped room decay.
    t = timeline(0.46)
    room = noise(np.random.default_rng(816), t, 145, 3700)
    room *= strike(t, 0.026, 0.081, 0.015)
    room /= np.linalg.norm(room)
    for delay, gain in ((0.013, 0.5), (0.031, -0.4), (0.048, 0.26)):
        room[round(RATE * delay)] += gain
    room *= wet
    room[0] = 1
    x = signal.fftconvolve(dry, room)
    # Match energy over a fixed window across takes, with headroom for overlaps.
    x *= min(level * np.sqrt(RATE * 0.25) / np.linalg.norm(x), 0.78 / abs(x).max())
    x[-960:] *= np.linspace(1, 0, 960)
    sf.write("Saved/" + name + ".wav", x, RATE, subtype="PCM_16")
