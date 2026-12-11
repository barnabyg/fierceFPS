"""Generate the Registry moth and its wing-shaped ink shadow, in centimetres."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import sys
import wave

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, materials, prism, solid  # noqa: E402

x: float

for name in ("Paper", "Amber", "Glaze", "Ivory"):
    materials[name] = bpy.data.materials.new(name)


def plate(outline, bottom, top, finish):
    n = len(outline)
    faces = [list(range(n)), list(range(n, 2 * n))] + [
        [i, (i + 1) % n, (i + 1) % n + n, i + n] for i in range(n)
    ]
    solid([(x, y, z) for z in (bottom, top) for x, y in outline], faces, finish, 0, 40)


def oval(x, y, z, long, wide, tall, finish):
    points = []
    count = 12
    for i in range(1, 8):
        a = tau * i / 16
        for j in range(count):
            b = tau * j / count
            points.append(
                (
                    x + long * cos(a),
                    y + wide * sin(a) * cos(b),
                    z + tall * sin(a) * sin(b),
                )
            )
    faces = [list(range(count)), list(range(len(points) - count, len(points)))]
    for k in range(0, len(points) - count, count):
        for j in range(count):
            p, q = k + j, k + (j + 1) % count
            faces.append([p, q, q + count, p + count])
    solid(points, faces, finish, 0, 35)


# Scalloped hindwings and long, hooked forewings share a hinge along the thorax.
fore = [
    (14, 0),
    (26, 22),
    (41, 62),
    (46, 84),
    (42, 81),
    (31, 75),
    (26, 76),
    (21, 69),
    (16, 68),
    (9, 57),
    (5, 56),
    (-7, 32),
    (-13, 9),
]
hind = [
    (0, 3),
    (0, 37),
    (-10, 53),
    (-16, 52),
    (-24, 56),
    (-28, 52),
    (-39, 58),
    (-47, 62),
    (-43, 49),
    (-38, 39),
    (-39, 34),
    (-28, 18),
    (-21, 4),
]
for edge, height in ((fore, 2), (hind, -1)):
    plate(edge, height - 1.4, height, "Glaze")
    # Paper-coloured panels on both faces leave the ink outline visible in flight.
    cx, cy = (12, 23) if height > 0 else (-17, 23)
    panel = [(cx + 0.84 * (x - cx), cy + 0.84 * (y - cy)) for x, y in edge]
    plate(panel, height - 1.7, height + 0.3, "Paper")
for x, y in ((21, 53), (-23, 37)):
    for size, z, finish in ((9, 2.8, "Glaze"), (5.7, 3.2, "Amber"), (2.8, 3.7, "Iron")):
        ring = [
            (x + size * cos(tau * i / 16), y + size * 1.3 * sin(tau * i / 16))
            for i in range(16)
        ]
        plate(ring, -z, z, finish)
for x, y in ((40, 76), (27, 68), (14, 58), (-33, 47), (-38, 55)):
    plate([(3, 3), (x, y), (x - 1.5, y), (-2, 4)], -2.3, 2.6, "Glaze")
export("MothWing")

for side in (1, -1):
    for edge in (fore, hind):
        outline = [(x, side * y) for x, y in edge]
        plate(outline, 0, 0.2, "Ivory")
        plate([(x * 0.91, y * 0.91) for x, y in outline], 0.24, 0.35, "Glaze")
oval(0, 0, 0.55, 29, 7, 0.5, "Glaze")
export("DiveShadow")

oval(-11, 0, 0, 28, 6, 6, "Hide")
for i in range(5):
    oval(-30 + i * 5, 0, 0, 2.2, 4.3 + i * 0.55, 4.3 + i * 0.55, "Bronze")
oval(9, 0, 1, 14, 12, 13, "Paper")
oval(21, 0, 3, 8, 8, 8, "Ivory")
for side in (-1, 1):
    oval(24, side * 6, 4, 4.5, 3.3, 4, "Amber")
    plate(
        [(23, side * 4), (37, side * 14), (48, side * 22), (38, side * 12)],
        6,
        7.4,
        "Bronze",
    )
    for j in range(6):
        x, y = 28 + 2.7 * j, side * (7 + 2 * j)
        plate([(x, y), (x - 1, y + side * 7), (x + 2, y + side * 1)], 5.4, 6.7, "Iron")
    for i in range(3):
        x = 13 - i * 9
        plate(
            [(x, side * 4), (x + 5, side * 12), (x - 3, side * 23), (x + 7, side * 12)],
            -7,
            -5,
            "Iron",
        )
export("MothBody")

# Accelerating papery wingbeats introduce the mark before the diving rush.
rng = Random(41)
rate = 44100
samples = array("h")
previous = 0.0
for frame in range(int(0.9 * rate)):
    t = frame / rate
    noise = rng.uniform(-1, 1)
    env = sum(
        exp(-58 * max(0.0, t - at)) * min(1.0, max(0.0, (t - at) * 220))
        for at in (0, 0.21, 0.38, 0.52, 0.63, 0.72)
    )
    samples.append(round(14000 * (noise - previous) * env))
    previous = noise
with wave.open(str(Path.cwd() / "Saved" / "WingRattle.wav"), "wb") as out:
    out.setparams((1, 2, rate, 0, "NONE", "not compressed"))
    out.writeframes(samples.tobytes())


# The west wall displays earlier sailings in recessed stone arches.

box(5, 0, 105, 10, 184, 210, "Granite")
for side in (-1, 1):
    box(9, side * 91, 95, 19, 20, 190, "Ashlar")
    box(11, side * 91, 180, 24, 26, 9, "Flagstone")
# Wedge blocks form a semicircle around the upper niche.
for j in range(11):
    a, b = j * tau / 22 + 0.009, (j + 1) * tau / 22 - 0.009
    prism(
        11,
        20,
        [
            (r * cos(t), 182 + r * sin(t))
            for r, t in ((81, a), (103, a), (103, b), (81, b))
        ],
        "Flagstone",
        0.6,
    )
box(13, 0, 29, 29, 196, 14, "Ashlar")
for column in (-1, 1):
    box(14, column * 37, 116, 9, 61, 145, "Flagstone")
    for j in range(9):
        length = 29 + ((j * 13 + column * 7) % 19)
        box(19, column * 37 + 2, 61 + j * 13, 1.6, length, 1.8, "Bronze")
        box(20, column * 37 - 21, 61 + j * 13, 2, 3.3, 3.3, "Ivory")
oval(16, 0, 217, 5, 14, 14, "Bronze")
export("TabletNiche")


# Edda wears a scalloped ivory shoulder cape, ink-blue stole and pendant bells.
def tier(rows, color):
    count = 40
    points = []
    for z, xr, yr, scallop in rows:
        for i in range(count):
            a = tau * i / count
            points.append((4 + xr * cos(a), yr * sin(a), z + scallop * cos(8 * a)))
    faces = [list(range(count)), list(range(len(points) - count, len(points)))]
    for k in range(0, len(points) - count, count):
        for i in range(count):
            p, q = k + i, k + (i + 1) % count
            faces.append([p, q, q + count, p + count])
    solid(points, faces, color, 0, 45)


tier([(29, 24, 34, 1.5), (36, 22, 30, 0.5), (49, 13, 17, 0)], "Ivory")
tier([(29, 24.5, 34.6, 1.5), (31, 24.2, 34.4, 1.5)], "Bronze")
for side in (-1, 1):
    y = side * 12
    # Stole hanging over her forearms onto her knees.
    prism(
        25,
        3,
        [(y - 4, 34), (y + 4, 34), (y + 4, -8), (y, -13), (y - 4, -8)],
        "Glaze",
        0.25,
    )
    for i in range(3):
        box(27, y, -3 + i * 3, 1, 7, 1, "Bronze", 0.1)
    oval(28, y, -12, 2.8, 3.2, 3.7, "Bronze")
export("EddaVestment")

# Crown of small bell-shaped bronze cups on a cream padded headband.
tier([(20, 13.8, 16.3, 0), (25, 13, 16, 0), (28, 12, 15, 0)], "Ivory")
tier([(20.5, 14.4, 16.6, 0), (22.5, 14.1, 16.7, 0)], "Bronze")
for i in range(9):
    a = i * tau / 9
    oval(4 + 13.5 * cos(a), 16.3 * sin(a), 25.5, 2.2, 2.2, 3.5, "Bronze")
export("EddaFillet")

# Iron-banded sheave; its axle is local X.
for j in range(24):
    a, b = tau * j / 24, tau * (j + 1) / 24
    prism(
        0,
        12,
        [(r * cos(t), r * sin(t)) for r, t in ((27, a), (34, a), (34, b), (27, b))],
        "Iron",
        0.15,
    )
    for x in (-6.5, 6.5):
        prism(
            x,
            2,
            [(r * cos(t), r * sin(t)) for r, t in ((30, a), (36, a), (36, b), (30, b))],
            "Bronze",
            0.15,
        )
for j in range(8):
    a = tau * j / 8
    prism(
        0,
        8,
        [
            (r * cos(a) - s * sin(a), r * sin(a) + s * cos(a))
            for r, s in ((0, -3), (30, -3), (30, 3), (0, 3))
        ],
        "Oak",
        0.15,
    )
oval(0, 0, 0, 11, 9, 9, "Bronze")
export("CageSheave")
