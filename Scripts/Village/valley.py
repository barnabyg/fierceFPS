"""Procedural fir boughs, grass drifts, hills and a seamless breeze with distant calls."""

from math import cos, sin, tau
from random import Random
import wave

import bpy
import numpy as np
from mathutils import Vector, noise

from Village.joinery import Sheet, shaft, cuts, colour, u, rng, block


def fir():
    # Paint a single cutout with branching sprays, including the warm spring growth at their ends.
    image = bpy.data.images.new("Needles", 512, 512, alpha=True)
    rgba = np.zeros((512, 512, 4), dtype=np.float32)

    def line(x, y, a, b, w, shade):
        n = int(max(abs(x - a), abs(y - b))) + 1
        xx, yy = np.linspace(x, a, n).astype(int), np.linspace(y, b, n).astype(int)
        for i in range(-w, w + 1):
            for j in range(-w, w + 1):
                rgba[np.clip(yy + i, 0, 511), np.clip(xx + j, 0, 511)] = (
                    shade * 0.88,
                    shade,
                    shade * 0.83,
                    1,
                )

    line(256, 0, 256, 482, 3, 0.31)
    for i in range(36):
        sign = 1 if i % 2 else -1
        y = 9 + 12 * i
        length = u(119, 222) * (1 - i / 41)
        for k in range(17):
            x1 = 256 + sign * length * k / 17
            y1 = y + k * 4
            x2 = x1 + sign * u(16, 32)
            y2 = y1 + u(8, 38) * (1 if k % 2 else -1)
            line(256, y, x1, y1, 1, 0.21)
            line(x1, y1, x2, y2, 2, u(0.32, 0.61))
            for j in range(7):
                line(
                    x1 + sign * j * 2,
                    y1 + (y2 - y1) * j / 8,
                    x2 + u(-16, 16),
                    y2 + u(-17, 18),
                    1,
                    u(0.37, 0.95),
                )
    image.pixels.foreach_set(rgba.ravel())
    image.filepath_raw = str(cuts.out / "Needles.png")
    image.file_format = "PNG"
    image.save()
    boughs = Sheet("Needles")
    shaft((0, 0, -46), (8, -17, 1030), 32, "Bark", "c0a180", 12, 3)
    for i in range(135):
        h = 176 + i * 6.33
        t = i * 2.4 + u(-0.25, 0.25)
        a = Vector((cos(t), sin(t), 0))
        b = Vector((-sin(t), cos(t), 0))
        r = (1 - i / 155) ** 0.7 * u(142, 260)
        base = Vector((8 * h / 1030, -17 * h / 1030, h))
        tip = base + a * r + Vector((0, 0, u(-0.44, -0.07) * r + i * 0.44))
        if i % 3 == 0:
            shaft(base, tip, 6, "Bark", "968872", 6, 0.9)
        for j in range(4):
            start = base.lerp(tip, j * 0.188)
            end = (
                tip
                if not j
                else base.lerp(tip, j * 0.16 + 0.36)
                + b * r * (0.36 if j % 2 else -0.36)
            )
            w = (b + Vector((0, 0, u(-0.9, 0.9)))) * r * (0.43 if j else 0.49)
            low = colour("3b583d", u(0.74, 1.04))
            high = colour(
                rng.choice(["739245", "819850", "6e9769", "96ae64"]), u(0.86, 1.18)
            )
            boughs.face(
                [start - w, start + w, end + w, end - w],
                [low, low, high, high],
                [(0, 0), (1, 0), (1, 1), (0, 1)],
            )
    boughs.build()
    cuts.export("Fir")


def turf():
    blades = Sheet("Paint")
    for i in range(203):
        x, y = u(-95, 95), u(-95, 95)
        tint = rng.choice(["659235", "989d4a", "659e34", "819337", "b4ab56"])
        height = u(10, 34)
        for j in range(18):
            a = u(0, tau)
            p = Vector((x + u(-10, 10), y + u(-10, 10), -3))
            tip = p + Vector((cos(a) * 13 + 6, sin(a) * 14, height * u(0.66, 1.35)))
            edge = Vector((-sin(a), cos(a), 0)) * u(0.7, 1.7)
            blades.face(
                [p - edge, p + edge, tip],
                [colour("345021"), colour("495826"), colour(tint)],
                [(0, 0), (1, 0), (0.5, 1)],
            )
        if i % 7 == 0:
            for s in (-1, 1):
                c = Vector((x, y, height + 5))
                blades.face(
                    [(x - 1, y, -2), (x + 1, y, -2), c],
                    "798635",
                    [(0, 0), (1, 0), (0.5, 1)],
                )
                for j in range(6):
                    t = tau * j / 6
                    p = Vector((cos(t), sin(t), 0))
                    q = Vector((-sin(t), cos(t), 0))
                    blades.face(
                        [
                            c,
                            c + p * 4 + q * 1.9 + Vector((0, 0, 2)),
                            c + p * 4 - q * 1.9 + Vector((0, 0, 2)),
                        ],
                        "fed060" if s == 1 else "e8decd",
                    )
    blades.build()
    cuts.export("Turf")


def uplands():
    # A separate radial skyline keeps the underground rooms clear underneath.
    for far in (False, True):
        mountains = Sheet("Peaks" if far else "Grass")
        prev: list[tuple] = []
        for j in range(27):
            row = []
            for i in range(256):
                a = tau * i / 256
                r = (5600 + 430 * j) if far else 1800 + 158 * j
                x, y = r * cos(a), r * sin(a)
                if not far:
                    scale = max(abs(cos(a)), abs(sin(a)))
                    x, y = x / scale, y / scale
                n = noise.fractal(Vector((x / 2440, y / 2440, 3.5)), 0.82, 2.1, 6)
                if far:
                    z = 1200 + j * 176 + 2600 * n + 1470 * sin(7 * a)
                    color = "d7e2ef" if z > 4910 + 490 * sin(a * 27) else "64799d"
                else:
                    z = 35 + j * 58 + 442 * n
                    color = "779148"
                if j == 0:
                    z = -300
                # Both rings cross the vault east of the arch. Keep even their
                # sunken inner edges above the side passages and the bridge.
                if x > 1600:
                    z = max(z, 1050 + min(400, (x - 1800) * 0.38))
                row.append(((x - 2800, y, z), colour(color, u(0.96, 1.04))))
            if j:
                for i in range(256):
                    points, colors = zip(prev[i - 1], row[i - 1], row[i], prev[i])
                    mountains.face(
                        points, list(colors), [(x / 860, y / 860) for x, y, z in points]
                    )
            prev = row
        mountains.build()
    cuts.export("Hills")


def ground():
    # Flush walk collision beneath the paving avoids edges catching the capsule.
    block(-2800, 0, 293, 3200, 3600, 14, "Grass", "779444", 0)
    block(-2800, 0, 299.5, 3200, 288, 4, "Paving", "baa285", 0)
    block(-2640, -64, 300, 1380, 1360, 4, "Paving", "e4c79c", 0)
    for s in (-1, 1):
        for i in range(56):
            x = -4375 + i * 57
            if -3350 < x < -1930:
                continue
            block(
                x,
                s * u(140, 157),
                298,
                u(51, 56),
                u(24, 42),
                u(8, 14),
                "Slate",
                "ad9a80",
                2,
            )
        for i in range(24):
            block(
                -3302 + 57 * i,
                -64 + s * 680,
                299,
                56,
                u(28, 41),
                u(8, 12),
                "Slate",
                "c6b29a",
            )
    cuts.export("Meadow")
    # Weathered stairs and repeated pilasters, with a single connected landing per tread.
    block(-1150, 0, 285, 100, 280, 30, "Paving", "dfd5b3", 0)
    for i in range(19):
        block(-1075 + i * 50, 0, 268 - 15 * i, 50, 280, 34, "Paving", "e8d2b4")
    block(-675, 0, 665, 1050, 280, 70, "Ashlar", bevel=0)
    for s in (-1, 1):
        block(-630, s * 230, 340, 980, 200, 720, "Moss", bevel=0)
        for i in range(4):
            x = -1000 + 238 * i
            for j in range(7):
                block(x, s * 132, 258 + j * 54 - i * 69, 54, 27, 54, "Granite", bevel=2)
            block(x, s * 132, 622 - i * 69, 66, 43, 18, "Granite")
    cuts.export("Steps")


def meadow_sound():
    # Circular FFT filtering leaves a seamless, gusting wind bed.
    audio = Random(9874)
    hz = 24000
    n = hz * 23
    t = np.arange(n) / hz
    frequencies = np.fft.rfftfreq(n, 1 / hz)
    roll = 1 / (1 + (frequencies / 540) ** 1.6)
    breeze = np.fft.irfft(np.fft.rfft(np.random.default_rng(77).normal(size=n)) * roll)
    samples = breeze * (
        0.09 + 0.025 * np.sin(tau * 3 * t / 23) + 0.014 * np.sin(tau * 7 * t / 23)
    )
    for start in (0.6, 2.9, 6.5, 10.0, 12.2, 17.0, 21.0):
        base = audio.uniform(1690, 3250)
        for note in range(audio.randrange(3, 7)):
            count = int(hz * audio.uniform(0.055, 0.19))
            q = np.arange(count) / count
            freq = base * (1 + 0.23 * np.sin(q * 5 + note) + 0.04 * np.sin(q * 28))
            envelope = np.sin(q * np.pi) ** 2
            offset = int(hz * start)
            samples[offset : offset + count] += (
                0.047 * envelope * np.sin(np.cumsum(freq * tau / hz))
            )
            start += count / hz + audio.uniform(0.022, 0.096)
    with wave.open(str(cuts.out / "Breeze.wav"), "w") as stream:
        stream.setparams((1, 2, hz, 0, "NONE", ""))
        stream.writeframes((samples * 32767).astype("<i2").tobytes())
