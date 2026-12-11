"""Bell hound, facing +X. Meshes are in centimetres. Claw scrape uses no samples."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import sys
import wave

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import export, materials, solid  # noqa: E402

for material in ("Ivory", "Amber"):
    materials[material] = bpy.data.materials.new(material)


def skin(rows, material, vertical=False, n=12):
    """Elliptical cross sections along a muzzle, muscle or bent limb."""
    points = []
    faces = [list(range(n))]
    for x, y, z, a, b in rows:
        for j in range(n):
            c, s = cos(tau * j / n), sin(tau * j / n)
            points.append(
                (x + a * c, y + b * s, z) if vertical else (x, y + a * c, z + b * s)
            )
    for start in range(0, len(points) - n, n):
        for i in range(n):
            p = start + i
            q = start + (i + 1) % n
            faces.append([p, q, q + n, p + n])
    faces.append(list(range(len(points) - n, len(points))))
    solid(points, faces, material, 0, 46)


# Slender waist sweeps up into the hindquarters; deep chest and high withers carry the head.
skin(
    [
        (-56, 0, 4, 3, 4),
        (-49, 0, 8, 15, 15),
        (-35, 0, 9, 20, 20),
        (-14, 0, 11, 14, 13),
        (4, 0, 8, 19, 20),
        (21, 0, 7, 23, 28),
        (34, 0, 14, 18, 22),
        (43, 0, 21, 13, 15),
    ],
    "Hide",
)
skin(
    [
        (-93, 0, -17, 1, 1),
        (-88, 0, -22, 4, 4),
        (-78, 0, -16, 6, 7),
        (-67, 0, 0, 8, 9),
        (-48, 0, 10, 8, 9),
    ],
    "Hide",
)
for i in range(6):
    x = 19 - i * 8
    skin(
        [(x - 12, 0, 29 - i, 1, 1), (x - 5, 0, 36 - i, 4, 6), (x, 0, 28 - i, 7, 6)],
        "Iron",
    )
for x in (25, 31):
    skin([(x, 0, 15, 20, 23), (x + 2, 0, 16, 20, 23)], "Bronze")
export("Flank")

# Skull mask, brows, pricked ears, split jaw and hooked canines.
skin(
    [
        (-10, 0, 1, 12, 12),
        (0, 0, 5, 17, 16),
        (13, 0, 5, 14, 14),
        (22, 0, 1, 10, 9),
        (44, 0, -2, 7, 6),
        (48, 0, -2, 5, 4),
    ],
    "Ivory",
)
skin([(12, 0, -5, 9, 6), (25, 0, -13, 7, 3), (42, 0, -12, 5, 2)], "Iron")
skin([(41, 0, 0, 7, 5), (47, 0, 0, 6, 4)], "Iron")
for side in (-1, 1):
    skin(
        [
            (-4, side * 11, 14, 9, 6),
            (-6, side * 14, 23, 6, 4),
            (-13, side * 16, 36, 0.4, 0.4),
        ],
        "Hide",
        True,
    )
    skin(
        [(8, side * 14, 8, 3, 4), (14, side * 14, 9, 3, 3), (19, side * 11, 9, 1, 1)],
        "Amber",
    )
    skin(
        [(6, side * 13, 13, 4, 4), (13, side * 13, 14, 4, 3), (22, side * 9, 9, 1, 1)],
        "Iron",
    )
    for x in (28, 38):
        skin(
            [(x - 1, side * 6, -14, 0.25, 0.25), (x, side * 7, -5, 2, 1.8)],
            "Ivory",
            True,
            7,
        )
export("Mask")

for rear in (False, True):
    knee = 9 if rear else -4
    ankle = -10 if rear else -2
    skin(
        [
            (ankle, 0, -37, 3, 3),
            (ankle - 2, 0, -26, 4, 4),
            (knee, 0, -15, 6, 5),
            (2, 0, -5, 9, 7),
            (0, 0, 4, 8, 7),
        ],
        "Hide",
        True,
    )
    skin(
        [
            (ankle - 4, 0, -38, 4, 4),
            (ankle + 1, 0, -38, 6, 5),
            (ankle + 11, 0, -40, 5, 3),
        ],
        "Iron",
    )
    for toe in (-1, 0, 1):
        skin(
            [(ankle + 7, toe * 3, -39, 2, 2), (ankle + 15, toe * 3, -41, 0.2, 0.2)],
            "Ivory",
            False,
            7,
        )
    export("Haunch" if rear else "Foreleg")

# Two accelerating strokes across grit with a pitched iron rasp on the second.
rng = Random(193)
rate = 44100
samples = array("h")
grain = phase = 0.0
for frame in range(round(rate * 0.74)):
    t = frame / rate
    grain = 0.55 * grain + 0.45 * rng.uniform(-1, 1)
    envelope = sum(
        sin(min(1, max(0, (t - at) / length)) * tau / 2) ** 2
        for at, length in ((0, 0.22), (0.24, 0.43))
    )
    phase += tau * (280 + 950 * t + 65 * grain) / rate
    rasp = (
        grain * (0.6 + 0.4 * sin(phase * 0.11))
        + 0.28 * sin(phase)
        + 0.12 * sin(phase * 2.73)
    )
    click = exp(-80 * abs(t - 0.66)) * sin(tau * 154 * t)
    samples.append(round(27700 * (rasp * envelope + 0.28 * click)))
with wave.open(str(Path.cwd() / "Saved" / "ClawScrape.wav"), "wb") as out:
    out.setparams((1, 2, rate, 0, "NONE", ""))
    out.writeframes(samples.tobytes())
