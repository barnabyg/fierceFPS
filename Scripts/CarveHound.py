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
from VaultCuts import export, materials, parts, solid  # noqa: E402

for material in ("Ivory", "Amber", "Pelt"):
    materials[material] = bpy.data.materials.new(material)


def skin(rows, material, vertical=False, n=12):
    """Elliptical cross sections along a muzzle, muscle or bent limb."""
    if material == "Pelt":
        n = 24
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
    if material == "Pelt":
        for face in parts[-1].data.polygons:
            face.use_smooth = True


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
    "Pelt",
)
skin(
    [
        (-93, 0, -17, 1, 1),
        (-88, 0, -22, 4, 4),
        (-78, 0, -16, 6, 7),
        (-67, 0, 0, 8, 9),
        (-48, 0, 10, 8, 9),
    ],
    "Pelt",
)
for i in range(6):
    x = 19 - i * 8
    skin(
        [(x - 12, 0, 29 - i, 1, 1), (x - 5, 0, 36 - i, 4, 6), (x, 0, 28 - i, 7, 6)],
        "Iron",
    )
for x in (25, 31):
    skin([(x, 0, 15, 20, 23), (x + 2, 0, 16, 20, 23)], "Bronze")
# Swept hackles break the outline of the neck. Shorter outer tufts lie against the ribs.
for side in (-1, 1):
    for i in range(7):
        x = 29 - 6 * i
        ridge = 31 - i * 1.25
        skin(
            [
                (x - 15, side * 11, ridge + 9, 0.35, 0.35),
                (x - 8, side * 10, ridge + 5, 3.6, 5),
                (x, side * 8, ridge - 1, 4.5, 4),
            ],
            "Pelt",
        )
    for i in range(5):
        x = 20 - 6 * i
        y = 19.5 - 1.35 * i
        skin(
            [
                (x - 8, side * (y - 1), 1 + i, 0.5, 0.55),
                (x - 4, side * y, 10, 2.5, 5),
                (x, side * (y + 1), 18, 3.1, 6),
                (x + 2, side * (y - 3), 25, 1.8, 3),
            ],
            "Ivory",
        )
# A bronze bell and clapper hang below the throat.
skin([(32, 0, -11, 2, 2), (32, 0, -4, 2, 2)], "Iron", True)
skin(
    [
        (32, 0, -20, 5.5, 5.5),
        (32, 0, -19, 6, 6),
        (32, 0, -16, 4.3, 4.3),
        (32, 0, -11, 3.2, 3.2),
        (32, 0, -10, 1, 1),
    ],
    "Bronze",
    True,
)
skin([(32, 0, -22, 1.7, 1.7), (32, 0, -19.5, 2, 2)], "Iron", True)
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
        "Pelt",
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
    # Inner ears, hollow nares and sweeping cheek ridges give the mask depth in profile.
    skin(
        [
            (-0.8, side * 11, 17, 3, 3.6),
            (-2, side * 14, 24, 2.6, 2.8),
            (-10, side * 16, 32, 0.45, 0.5),
        ],
        "Iron",
        True,
    )
    skin([(43, side * 5.6, 1, 1, 1.1), (47.5, side * 4.2, 1.6, 1.6, 1.25)], "Hide")
    skin(
        [
            (-6, side * 12, 1, 2, 3),
            (3, side * 15.8, -1, 2.6, 3.5),
            (15, side * 13.7, 0, 2, 2.3),
            (25, side * 9.1, 2, 0.5, 0.8),
        ],
        "Bronze",
    )
    for x in (25, 30, 34, 39):
        tip = -16 if x == 39 else -11.5
        skin(
            [
                (x - 1.8, side * 6, tip, 0.25, 0.25),
                (x, side * 7, -7, 1.5, 1.3),
                (x, side * 7, -4, 1.8, 1.6),
            ],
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
        "Pelt",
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

# Bake a tile of brindled underfur and overlapping, ash-tipped guard hairs.
size = 256
pelt_rng = Random(419)
coat = [
    0.39 + 0.055 * sin(tau * (2 * x + y) / size + sin(tau * y / size))
    for y in range(size)
    for x in range(size)
]
for _ in range(11000):
    x, y = pelt_rng.randrange(size), pelt_rng.randrange(size)
    length = pelt_rng.randrange(6, 23)
    drift = 0.22 + 0.30 * sin(tau * y / size) + pelt_rng.uniform(-0.15, 0.15)
    tip = pelt_rng.uniform(-0.18, 0.37)
    for j in range(length):
        t = j / length
        index = ((y + round(drift * j + 1.4 * t * t)) % size) * size + (x - j) % size
        coat[index] = 0.6 * coat[index] + 0.4 * (0.36 + tip * sin(t * 2.5))
pixels = array("f")
for value in coat:
    pixels.extend((value * 1.09, value * 0.88, value * 0.72, 1))
texture = bpy.data.images.new("Brindle", size, size)
texture.pixels.foreach_set(pixels)
texture.filepath_raw = str(Path.cwd() / "Saved" / "Brindle.png")
texture.file_format = "PNG"
texture.save()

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
