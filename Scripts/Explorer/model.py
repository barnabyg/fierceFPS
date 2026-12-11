"""Build the original seated traveller in centimetres. Run in Blender background mode."""

import math as m
import sys
from pathlib import Path

import bpy

x: float
y: float
z: float

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from vault_geometry import (  # noqa: E402
    box,
    colors,
    dark,
    export,
    fold,
    hair,
    hide,
    line,
    linen,
    out,
    oval,
    rng,
    skin,
    surface,
    trim,
    tube,
    verts,
    wool,
)

# Timber seat, staggered legs, turned boot cuffs and crossed bindings.
for i in range(5):
    box(0, 4, 4 + i * 8, 23, 19, 3.9, ["503626", "604330", "473224"][i % 3])
for s in [-1, 1]:
    box(19 * s, 4, 20, 2, 20, 20, dark)
    for z in [4, 36]:
        oval((19 * s, -16, z), (0.7, 0.35, 0.7), trim)
    x = 17 * s
    y = -40 + 9 * s
    tube(
        [(x, y, 43), (x * 0.97, -30, 48), (12 * s, -13, 49), (9 * s, 4, 49)],
        [8, 10, 11, 12],
        fold,
        36,
        0.045,
    )
    oval((x, y, 44), (9, 9, 9), fold)
    tube(
        [(x, y, z) for z in [7, 12, 15, 19, 25, 31, 34, 38, 43]],
        [6, 6.7, 6, 7, 7.3, 8, 8.5, 8, 8],
        dark,
        36,
        0.045,
    )
    tube([(x, y, z) for z in [27, 32, 35, 36]], [8, 8.6, 9.4, 8.1], hide, 40, 0.025)
    for direction in [-1, 1]:
        line(
            [
                (x + 7.8 * m.cos(t), y + 7.8 * m.sin(t), 14 + 15 * i / 80)
                for i in range(81)
                for t in [direction * m.tau * i / 40]
            ],
            0.6,
            "986847",
        )
    oval((x, y - 6, 3), (6.7, 14, 2.8), dark)
    oval((x, y - 6, 6), (6.5, 13.8, 5), hide)
    oval((x, y, 9), (6, 8, 7), hide)
export("Seat")

# Tunic, belt, layered travelling mantle and embroidered edge.
tube(
    [
        (0, 0, 41),
        (0, 0, 48),
        (0, -1, 58),
        (0, -2, 65),
        (0, -3, 75),
        (0, -4, 86),
        (0, -5, 96),
    ],
    [(20, 15), (23, 16), (19, 14), (17, 14), (20, 16), (23, 16), (12, 10)],
    wool,
    72,
    0.055,
)
tube([(0, -1, z) for z in (56, 62)], [(20, 16)] * 2, hide, 48)
box(0, -17, 59, 3, 0.5, 2.5, trim)
box(0, -17.6, 59, 2.3, 0.5, 1.8, dark)
for s in [-1, 1]:
    tube(
        [(23 * s, -5, 67), (24 * s, -3, 72), (23 * s, -4, 81), (18 * s, -4, 89)],
        [7, 8, 8.5, 9],
        wool,
        36,
        0.06,
    )
# Injured arm wrapped across the ribs. The other hand supports the wrist.
tube([(-24, -6, 68), (-20, -15, 66), (-15, -21, 67)], [7, 7, 6], wool, 36, 0.035)
wrap = []
for i in range(97):
    x = -18 + i * 0.28125
    y = -22 + max(0, -x - 10) * 0.32
    z = 69 + x * 0.18
    r = 5.3 - x * 0.065 + 0.075 * m.sin(i * m.pi / 4 + 0.6 * m.sin(i * 0.2))
    wrap.append(
        [
            (x + 0.32 * m.sin(t), y + r * m.cos(t), z + r * m.sin(t))
            for t in [m.tau * j / 40 for j in range(40)]
        ]
    )
# Dye the actual folds, with a dark centre and an irregular absorbed edge.
first = len(verts)
surface(wrap, linen)
for index in range(first, len(verts)):
    x, y, z = verts[index]
    distance = ((x + 9) / 5) ** 2 + ((z - 69) / 3.8) ** 2 + ((y + 27) / 4) ** 2
    soak = max(0, min(1, 1.5 - distance + rng.uniform(-0.35, 0.35)))
    red, green, blue, _ = colors[index]
    colors[index] = (
        red * (1 - 0.8 * soak),
        green * (1 - 0.97 * soak),
        blue * (1 - 0.96 * soak),
        1,
    )
tube(
    [(24, -6, 69), (22, -13, 63), (15, -21, 62), (6, -24, 63)],
    [7, 7, 6, 4.5],
    hide,
    36,
    0.025,
)
for s, x, z in [(1, 10, 71), (-1, 4, 63)]:
    oval((x, -23, z), (6, 3.7, 4.3), dark)
    for j in range(4):
        line(
            [
                (x, -25, z + j * 1.6 - 2),
                (x + 5 * s, -26, z + j * 1.6 - 2),
                (x + 7 * s, -24, z + j * 1.6 - 2),
            ],
            0.9,
            hide,
        )
    line([(x, -25, z + 2), (x + s * 2, -26, z + 5)], 1.5, hide)
for i in range(3):
    z = 79 + i * 4
    a = 32 - i * 3
    tube(
        [(0, -4, z), (0, -4, z + 3), (0, -4, 98)],
        [(a, 21 - i), (a - 0.5, 21 - i), (12, 12)],
        ["253639", "364e51", "42595a"][i],
        72,
        0.039,
    )
    if i == 0:
        line(
            [
                ((a + 0.6) * m.cos(t), -4 + 21.6 * m.sin(t), z + 0.6 * m.sin(6 * t))
                for t in [m.tau * j / 120 for j in range(121)]
            ],
            0.48,
            trim,
        )
oval((0, -26, 84), (3.5, 1, 3.5), trim)
oval((0, -27, 84), (2.6, 0.5, 2.6), dark)
line(
    [
        (-1.6, -27.6, 84),
        (0, -27.6, 86),
        (1.6, -27.6, 84),
        (0, -27.6, 82),
        (-1.6, -27.6, 84),
    ],
    0.24,
    trim,
)
# Two woven bands follow the fall of the mantle from the neck across the shoulders.
for side in (-1, 1):
    for j in range(11):
        t = -m.pi / 2 + side * (0.16 + j * 0.12)
        line(
            [
                (radius * m.cos(t + shift), -4 + depth * m.sin(t + shift), height)
                for radius, depth, height, shift in [
                    (30, 21.3, 80, 0),
                    (29, 21.9, 82, side * 0.055),
                    (28, 20.6, 84, 0),
                ]
            ],
            0.48,
            "d0a76b",
        )

# A split half-cape falls past the left elbow. Its folds broaden towards the free hem.
cape = []
for j in range(23):
    t = j / 22
    angle = m.pi * (0.79 + 0.56 * t)
    pleat = m.cos(6 * m.pi * t)
    edge = 62 + 9 * t + 3 * pleat
    profile = [
        (15, 13, 96),
        (31, 20, 84),
        (33 + pleat, 23, 77),
        (32 + 2 * pleat, 24 + pleat, edge),
    ]
    outer = [(a * m.cos(angle), -4 + b * m.sin(angle), z) for a, b, z in profile]
    cape.append(outer + [(x * 0.965, y, z + 0.3) for x, y, z in reversed(outer)])
surface(cape, "384e51")
line([section[3] for section in cape], 0.65, trim)

# A field satchel hangs against the uninjured hip, fastened with a horn toggle.
tube(
    [(23, -9, z) for z in (43, 45, 55, 59)],
    [(5, 5), (8, 6), (8.6, 6.8), (7.5, 5.4)],
    hide,
    32,
)
oval((23, -14.4, 55), (7.7, 2.5, 5.4), "87583b")
line([(23, -16.4, 58), (23, -17.1, 53), (23, -16.5, 50)], 0.85, dark)
line([(20.6, -17.3, 53.4), (25.1, -17.3, 52.8)], 0.8, "caad77")
export("Mantle")

# Recessed hood opening, folded inner lining and stitched rim.
hood = []
for y, a, b in [
    (10, 2, 3),
    (8, 9, 10),
    (3, 14, 16),
    (-5, 15, 18),
    (-13, 14, 18),
    (-19, 13, 17),
    (-22, 12, 16),
    (-22, 11, 15),
    (-18, 11, 15),
    (-12, 10, 14),
]:
    hood.append(
        [
            (a * m.cos(t) * (1 + 0.025 * m.sin(7 * t)), y, 110 + b * m.sin(t))
            for t in [m.tau * j / 80 for j in range(80)]
        ]
    )
surface(hood, wool)
line(
    [
        (12 * m.cos(t), -22.2, 110 + 16 * m.sin(t))
        for t in [m.tau * j / 100 for j in range(101)]
    ],
    0.45,
    trim,
)
oval((0, -14, 110), (11, 3, 15), "1b1617")
# A tapered jaw and cheekbones give the lit side of the face a continuous profile.
head = []
for z, width, depth in [
    (98.5, 2, 3.4),
    (100, 4.1, 5.4),
    (102.5, 6.3, 6.1),
    (104.5, 7.2, 6.3),
    (107, 8.1, 6.3),
    (109, 8.6, 6.4),
    (111, 8.6, 6.2),
    (113, 8.5, 6.5),
    (116, 8.4, 6.4),
    (119, 7.2, 5.6),
    (121.5, 4.5, 3.8),
    (122.5, 1, 1),
]:
    row = []
    for k in range(64):
        t = m.tau * k / 64
        x = width * m.cos(t)
        cheek = m.exp(-(((abs(x) - 4.5) / 2.6) ** 2) - ((z - 108) / 1.8) ** 2)
        row.append((x, -14.4 + depth * m.sin(t) - max(0, -m.sin(t)) * cheek, z))
    head.append(row)
surface(head, skin)
for s in [-1, 1]:
    # Eyelids, shadowed brows, irises and catchlights.
    x = s * 3.55
    oval((x, -20.3, 111), (2.15, 0.59, 0.78), "58382e")
    oval((x, -20.76, 111), (1.65, 0.24, 0.46), "bcae96")
    oval((x, -20.98, 111), (0.55, 0.13, 0.52), "354345")
    oval((x, -21.1, 111), (0.33, 0.08, 0.38), "161316")
    oval((x - 0.14, -21.19, 111.2), (0.09, 0.04, 0.09), "efd7b7")
    line(
        [
            (s * 1.3, -21, 112.3),
            (s * 3.7, -21, 113.1),
            (s * 5.5, -20, 113),
            (s * 6.3, -19, 112.4),
        ],
        0.43,
        hair,
    )
    for j in range(8):
        tube(
            [
                (s * (0.5 + j * 0.68), -18.4, 121),
                (s * (3.4 + j * 0.58), -20.4, 117.8),
                (s * (6.2 + j * 0.43), -20.3, 114.5),
                (s * (7.1 + j * 0.33), -19.6, 110),
                (s * (7.4 + j * 0.30), -19.1, 106),
                (s * (6.3 + j * 0.35), -20.7, 101 + 1.3 * m.cos(j)),
            ],
            [0.8, 0.84, 0.9, 0.8, 0.62, 0.16],
            ["74402a", hair, "8d4f30"][j % 3],
        )
tube(
    [(0, -21.7, 106), (0, -21.8, 107), (0, -21, 109), (0, -20, 113)],
    [(1.2, 0.8), (1.6, 1.9), (1, 1.5), (0.8, 1)],
    skin,
    24,
)
for i in range(5):
    z = 91.2 + i * 1.9
    a = 16 - i
    scarf = []
    for width, depth, lift in [
        (a - 1, 12, -2.1),
        (a, 13.7, -0.5),
        (a, 13.3, 0.7),
        (a - 1, 12, 2),
    ]:
        scarf.append(
            [
                (
                    width * m.cos(t),
                    -9 + depth * m.sin(t),
                    z + lift + 1.7 * m.sin(t) + 1.3 * m.cos(t + i * 0.45),
                )
                for t in [m.tau * j / 64 for j in range(64)]
            ]
        )
    surface(scarf, ["522c25", "743e2e", "623328", "804534", "69362c"][i])
# Woven strands continue out of the hood past one shoulder, ending in a brass ferrule.
for strand, shade in enumerate((hair, "805039", "69412f")):
    path = []
    for j in range(45):
        t = j / 44
        twist = m.tau * (2.35 * t + strand / 3)
        path.append(
            (
                8.5 + 4 * t + 1.25 * m.cos(twist),
                -19 - 3.5 * t + 0.83 * m.sin(twist),
                109 - 19 * t,
            )
        )
    tube(path, [1.05 - 0.32 * j / 44 for j in range(45)], shade, 10)
tube([(12.5, -22.5, 88.3), (12.5, -22.5, 91)], [1.55, 1.7], trim, 18)
tube(
    [(12.5, -22.5, 89), (12.6, -22.6, 87), (11.8, -22.3, 84.5)], [1.2, 1.6, 0.24], hair
)
# Shape the cheeks, lower lids and wind-chapped lips inside the hood opening.
for side in (-1, 1):
    oval((side * 1.1, -21.3, 106.8), (0.85, 0.92, 0.6), skin)
    line(
        [
            (side * 2, -20.8, 110.8),
            (side * 3.8, -21, 110.4),
            (side * 5.3, -20.4, 110.8),
        ],
        0.21,
        "995f48",
    )
    line(
        [(0, -20.8, 104.2), (side * 0.9, -20.9, 104.45), (side * 2.4, -20.1, 104.1)],
        0.32,
        "874d43",
    )
oval((0, -20.3, 103.7), (1.85, 0.55, 0.46), "b77963")
# A soft peaked lip casts a real shadow; the tablet-woven edging follows its curve.
brim = []
for depth, drop in [(0, 0), (2.4, 0.35), (4.1, 0.9), (4.3, 1.65)]:
    brim.append(
        [
            (12.8 * m.cos(t), -21 - depth * m.sin(t), 110 + 16.9 * m.sin(t) - drop)
            for t in [m.pi * j / 48 for j in range(49)]
        ]
    )
for j in range(1, 48, 4):
    line([brim[1][j], brim[3][j + 1]], 0.34, trim)
surface(list(zip(*brim)), "446063")
export("Hood")

# Seamless mottling and fine thread grain, shared by the dyed surfaces.
size = 256
grain = bpy.data.images.new("Grain", size, size)
pixels: list[float] = []
for y in range(size):
    for x in range(size):
        u, v = m.tau * x / size, m.tau * y / size
        fleck = 0.048 * m.sin(4 * u + 2 * m.sin(5 * v)) + 0.035 * m.cos(
            7 * v + 3 * m.sin(4 * u)
        )
        thread = 0.055 * m.sin(64 * u) * m.cos(32 * v) + 0.045 * m.cos(64 * v)
        value = max(0.15, min(1, 0.74 + fleck + thread + rng.gauss(0, 0.13)))
        pixels.extend((value, value, value, 1))
grain.pixels[:] = pixels
grain.filepath_raw = str(out / "Grain.png")
grain.file_format = "PNG"
grain.save()
