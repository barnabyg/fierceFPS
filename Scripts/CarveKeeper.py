"""Original burial carvings and articulated revenant, centimetres, facing -X."""

import sys
from pathlib import Path
from math import sin, cos, tau
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, prism, ring, lozenge, solid, materials, export, rng  # noqa: E402

for name in ("Ivory", "Glaze", "Amber"):
    materials[name] = bpy.data.materials.new(name)


def loft(rows, mat, bevel=0.35, n=12, folds=0):
    vertices = []
    for x, y, z, depth, width in rows:
        for i in range(n):
            a = tau * i / n
            k = 1 - folds * (i % 2)
            vertices.append((x + depth * cos(a) * k, y + width * sin(a) * k, z))
    faces = [list(range(n)), list(range(len(vertices) - n, len(vertices)))]
    for j in range(0, len(vertices) - n, n):
        for i in range(n):
            a, b = j + i, j + (i + 1) % n
            faces.append([a, b, b + n, a + n])
    solid(vertices, faces, mat, bevel if min(row[3] for row in rows) >= 1 else 0, 72)


# Tattered shroud drawn upwards into the collar. Separate strips break the hem.
loft(
    [
        (6, 0, -94, 6, 9),
        (2, 0, -48, 23, 27),
        (0, 0, 0, 17, 21),
        (0, 0, 37, 26, 45),
        (0, 0, 48, 16, 22),
    ],
    "Glaze",
    0.22,
    48,
    0.19,
)
for i in range(28):
    a = tau * i / 28
    end = rng.uniform(-111, -69)
    loft(
        [
            (10 + 21 * cos(a), 30 * sin(a), end, 0.35, 0.35),
            (25 * cos(a), 31 * sin(a), -53, 6, 7),
            (17 * cos(a), 21 * sin(a), -4, 4, 5),
        ],
        "Iron" if i % 3 else "Hide",
        0.18,
        7,
    )
for z in (-7, 0, 32, 40):
    w = 24 if z < 20 else 46
    loft([(0, 0, z, 23, w), (0, 0, z + 4, 24, w + 2)], "Bronze")
for s in (-1, 1):
    for i in range(5):
        z = 34 - i * 7
        prism(
            -23 + i * 0.8,
            5,
            [(s * 5, z - 13), (s * 32, z + 2), (s * 36, z + 8), (s * 6, z - 7)],
            "Ivory",
            0.8,
        )
    for i in range(3):
        y = s * (39 + i * 5)
        loft(
            [
                (0, y, 20 + i * 8, 22, 13),
                (0, y, 31 + i * 8, 25, 16),
                (0, y + s * 10, 41 + i * 12, 2, 2),
            ],
            "Bronze" if i == 1 else "Iron",
        )
lozenge(-29, 0, 20, 12, 24, 6, "Bronze")
lozenge(-33, 0, 20, 8, 17, 4, "Amber")
for i in range(7):
    lozenge(-24, 0, -12 - i * 6, 2, 4, 2, "Bronze")
# Buried with its office: layered lappets, tipped in bone, hang below the gorget.
for side in (-1, 1):
    for i in range(3):
        y = side * (9 + i * 8)
        z = -67 + i * 11
        prism(
            -23 + i * 2,
            3,
            [(y - 3.5, -5), (y + 4, -5), (y + 5, z + 7), (y, z), (y - 4, z + 8)],
            "Hide",
            0.45,
        )
        lozenge(-25 + i * 2, y, z + 9, 3.3, 7, 2.3, "Ivory")
    # Two rows of overlapping gilt scales shelter the joint below each pauldron.
    for row in range(2):
        for i in range(4):
            y = side * (30 + i * 5)
            z = 22 + i * 3 - row * 8
            lozenge(-21 - row, y, z, 4.4, 9.5, 4, "Bronze" if row == 0 else "Iron")
ring(-35, 20, 9, 1.8, 2, 20, "Bronze", True, 0.18)
export("Shroud")

# Deep eye sockets under a forked elk crown, long tapering death mask.
loft([(0, 0, -22, 17, 19), (0, 0, 8, 21, 23), (4, 0, 30, 11, 13)], "Iron")
for s in (-1, 1):

    def panel(x, points, mat, d=4):
        prism(x, d, [(s * y, z) for y, z in points], mat, 0.45)

    panel(-19, [(0, 2), (21, 13), (17, 24), (0, 18)], "Ivory")
    panel(-21, [(2, 0), (15, 6), (13, 1), (5, -3)], "Amber", 2)
    panel(-19, [(6, -7), (20, 2), (16, -14), (7, -26)], "Ivory")
    panel(-22, [(1, 7), (22, 18), (26, 28), (0, 14)], "Bronze")
    for i in range(3):
        panel(
            -22,
            [
                (7 + 3 * i, -9 + 2 * i),
                (9 + 3 * i, -8 + 2 * i),
                (8 + 3 * i, -21 + i * 3),
            ],
            "Iron",
            1,
        )

    def tine(rows):
        loft([(x, s * y, z, r, r) for x, y, z, r in rows], "Ivory", 0.2, 9)

    tine(
        [
            (0, 15, 13, 7),
            (0, 31, 24, 6),
            (2, 45, 43, 4),
            (5, 49, 63, 2),
            (6, 44, 75, 0.2),
        ]
    )
    tine([(1, 31, 24, 4), (-3, 29, 46, 2), (-5, 34, 60, 0.2)])
    tine([(2, 41, 37, 4), (1, 60, 48, 2), (0, 68, 64, 0.2)])
    tine([(0, 31, 29, 3), (-8, 18, 41, 0.2)])
    # Growth rings at the fork and a rear branch give the antlers depth in three-quarter view.
    for y, z, r in [(20, 17, 7), (25, 20, 6.5), (38, 32, 5.2)]:
        loft(
            [(0, s * y, z, r, r), (0.5, s * (y + 2), z + 2, r + 0.3, r)],
            "Bronze",
            0.2,
            14,
        )
    tine([(2, 36, 31, 4.4), (10, 38, 41, 3.2), (16, 37, 56, 1.7), (17, 31, 65, 0.25)])
    # Pierced cheek guards frame the eye light and descend into articulated jaw plates.
    for i in range(3):
        cheek = 7 + i * 3.8
        panel(
            -23.5,
            [
                (cheek - 1.5, -8 + i),
                (cheek + 2, -6 + i),
                (cheek + 0.5, -18 + i),
                (cheek - 2, -23 + i),
            ],
            "Bronze",
            2,
        )
    panel(-24, [(1, 14), (4, 18), (16, 22), (11, 18)], "Ivory", 2)
lozenge(-24, 0, 0, 6, 29, 8, "Ivory")
lozenge(-29, 0, 16, 4, 10, 2, "Amber")
export("Crown")

# Shoulder pivot at the origin. Curled fingers follow the whole sweeping arm.
loft(
    [
        (-18, 0, -79, 8, 10),
        (-10, 0, -54, 12, 12),
        (0, 0, -42, 9, 9),
        (0, 0, -8, 13, 14),
        (0, 0, 5, 9, 9),
    ],
    "Iron",
)
for z in (-75, -68, -52, -25, -19):
    x = min(0, (z + 40) * 0.5)
    loft([(x, 0, z, 12, 13), (x, 0, z + 3, 13, 14)], "Bronze")
for i in range(5):
    y = (i - 2) * 4
    z = -96 + abs(i - 2) * 4
    loft(
        [
            (-38, y, z - 5, 0.25, 0.25),
            (-25, y, z, 2, 2),
            (-19, y, -80, 2.6, 2.1),
            (-16, y, -74, 2, 2),
        ],
        "Ivory",
    )
export("Hand")

# Recumbent effigy beneath the eclipse. Lid and shroud taper towards the feet.
for z, d, w, h, m in [
    (10, 295, 132, 20, "Granite"),
    (24, 275, 120, 8, "Bronze"),
    (64, 262, 111, 74, "Ashlar"),
    (102, 275, 121, 7, "Bronze"),
    (114, 291, 132, 19, "Granite"),
]:
    box(0, 0, z, d, w, h, m, min(2, h / 5))
for s in (-1, 1):
    for i in range(-3, 4):
        box(i * 36, s * 56, 63, 24, 4, 52, "Iron", 1)
        box(i * 36, s * 59, 63, 4, 2, 36, "Bronze", 0.5)
        box(i * 36, s * 60, 63, 14, 2, 14, "Ivory", 1)
loft(
    [(18, 0, 121, 99, 36), (16, 0, 145, 95, 30), (14, 0, 158, 76, 12)],
    "Granite",
    2,
    36,
    0.09,
)
loft([(-96, 0, 123, 22, 21), (-96, 0, 149, 24, 23), (-96, 0, 165, 16, 16)], "Ivory", 1)
for s in (-1, 1):
    box(-100, s * 8, 165, 3, 9, 2, "Iron", 0.5)
box(-93, 0, 166, 12, 5, 5, "Ivory", 1)
ring(-97, 146, 29, 4, 6, 28, "Bronze", True, 0.5)
export("Bier")

# Suspended eclipse against the high end wall.
for r, w, d, m in [
    (0, 100, 12, "Iron"),
    (99, 6, 18, "Amber"),
    (106, 21, 14, "Glaze"),
    (126, 5, 21, "Bronze"),
    (151, 4, 10, "Bronze"),
]:
    if r:
        ring(0, 0, r, w, d, 48, m, True, 0.5)
    else:
        prism(
            0,
            d,
            [(100 * cos(tau * i / 64), 100 * sin(tau * i / 64)) for i in range(64)],
            m,
            1,
        )
for i in range(48):
    a = tau * i / 48
    tip = 191 if i % 4 == 0 else 158 if i % 2 == 0 else 140
    prism(
        0,
        9,
        [
            (r * cos(a + b), r * sin(a + b))
            for r, b in [(116, 0), (131, 0.05), (tip, 0), (131, -0.05)]
        ],
        "Bronze",
        0.5,
    )
    lozenge(-10, 116 * cos(a), 116 * sin(a), 2, 4, 2, "Ivory")
export("Eclipse")
