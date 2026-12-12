"""Burial robes and antlered death mask. Centimetres, facing -X."""

from math import cos, sin, tau
from pathlib import Path
import sys

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Plate.metalwork import Foundry  # noqa: E402
from Humans.surfaces import finish  # noqa: E402
from Humans.textures import save_rgb, wrapped_noise  # noqa: E402

shop = Foundry(Path(sys.argv[-1]))
shop.metal("Brass", "ffc269", 0.93, 0.31, 1.2, 26, 0.043, 0.72)
finish(shop, "wool", dict(tint="ecf4ff", wear=0.86, roughness=0.75, detail=1.2))
shop.scales["Wool"] = 24
shop.slots["Wool"]["fill"] = 0.052
# Fine mineral veins in the ivory. Keep the binding's pits in the polished face.
v, u = np.indices((256, 256)) / 256
noise = wrapped_noise(u, v, 813)
wash = np.maximum(noise(6, 14), 0)
veins = np.exp(-abs(noise(5) + 0.12 * noise(32)) * 36)
mineral = (
    0.92 + 0.061 * noise(20, 103) + 0.047 * noise(128) - 0.15 * wash - 0.12 * veins
)
save_rgb(shop, "Chalk", (mineral, mineral - 0.03 * wash, mineral - 0.08 * wash))
shop.material("Ivory", "BrassRoughness", 0, "Chalk", "BrassNormal")
shop.slots["Ivory"]["fill"] = 0.035
shop.material("Amber", 0.31)
shop.slots["Amber"]["fill"] = 1.24
shell, dome = shop.shell, shop.dome
ivory, bone, gold = "fffaff", "d6c0ae", "fff1ca"
jet, shade, teal, jade = "1c141d", "28334b", "48758a", "72b1b5"
light = "ff831d"


def sweep(path, material="Brass", tint=gold, *, side=1, n=12):
    """Follow (x,y,z,depth,height) along a curve drawn on the face of the figure."""
    rows = []
    for i, (x, y, z, d, h) in enumerate(path):
        _, y0, z0, *_ = path[max(0, i - 1)]
        _, y1, z1, *_ = path[min(len(path) - 1, i + 1)]
        dy, dz = y1 - y0, z1 - z0
        k = h / (dy * dy + dz * dz) ** 0.5
        rows.append(
            [
                (x + d * cos(a), side * (y - dz * k * sin(a)), z + dy * k * sin(a))
                for a in (tau * j / n for j in range(n))
            ]
        )
    shop.solid(rows, material, tint)


def seal(x, y, z, w, h, material="Amber", tint=light):
    shell(
        [
            (x, y, z - h, 0.22, 0.22),
            (x - 0.8, y, z, w * 0.59, w),
            (x, y, z + h, 0.22, 0.22),
        ],
        material,
        tint,
        count=6,
    )


def medallion(x, y, z, radius):
    dome((x, y, z), (radius * 0.32, radius, radius), "Brass", gold, 24)
    dome(
        (x - radius * 0.18, y, z),
        (radius * 0.2, radius * 0.82, radius * 0.82),
        "Wool",
        jet,
        24,
    )
    for i in range(12):
        a = tau * i / 12
        shop.rivet(
            (x - radius * 0.21, y + radius * 0.83 * sin(a), z + radius * 0.83 * cos(a)),
            radius * 0.083,
        )


def weave(profile, color, pleats, *, drop=0, folds=0.09, fray=0, twist=0):
    """A continuous pleated surface, with dark channels and a bleached, torn edge."""
    rows = []
    n = pleats * 8
    for j, (x, z, d, w) in enumerate(profile):
        row = []
        t = 1 - j / (len(profile) - 1)
        for i in range(n):
            a = tau * i / n
            phase = pleats * (a + twist * t) + 0.65 * sin(5 * a + 2 * t)
            r = 1 + folds * (cos(phase) - 0.29 * cos(phase * 2))
            tear = (
                fray
                * t**5
                * (
                    0.4 * sin(7 * a)
                    + 0.27 * sin(13 * a)
                    + 0.26 * sin(23 * a)
                    + 0.2 * sin(51 * a)
                )
            )
            row.append(
                (
                    x - r * d * cos(a),
                    r * w * sin(a),
                    z - drop * max(0, cos(a)) ** 3 - tear,
                )
            )
        rows.append(row)
    shop.solid(
        rows,
        "Wool",
        color,
        [
            1.32 if not i else 1 if i < len(profile) - 1 else 0.72
            for i in range(len(profile))
        ],
    )


# The girdle covers a separate moving waist. The cowl enfolds the neck into the mask.
weave(
    [
        (0, -8, 17, 22),
        (0, 1, 18, 24),
        (0, 11, 20, 27),
        (0, 26, 22, 37),
        (0, 33, 20, 41),
        (0, 39, 16, 33),
        (0, 48, 14, 18),
        (0, 53, 11, 12),
    ],
    shade,
    16,
    twist=0.17,
)
for z, r in [(-5.0, 1.0), (0.0, 0.0), (4.0, 1.0)]:
    shell(
        [
            (0, 0, z, 19 + r, 24 + r),
            (0, 0, z + 0.6, 20 + r, 25 + r),
            (0, 0, z + 3, 20 + r, 25 + r),
            (0, 0, z + 4, 19 + r, 24 + r),
        ],
        "Brass" if r else "Wool",
        gold if r else jet,
        drop=3,
    )
for i in range(4):
    w = 39 - i * 4
    z = 24 + i * 5.8
    d = 23 + i * 0.2
    drop = 16 - i * 2.1
    weave(
        [
            (0, z, d - 2, w - 3),
            (0, z + 1, d, w),
            (0, z + 5, d + 0.7, w + 1),
            (0, z + 11, d - 1, w - 4),
            (0, z + 14, d - 3, w - 6),
        ],
        teal if i % 2 else shade,
        14,
        drop=drop,
        folds=0.032,
    )
    shell(
        [
            (0, 0, z + 1, d + 0.9, w + 1),
            (0, 0, z + 1.8, d + 1.3, w + 1.5),
            (0, 0, z + 2.4, d + 0.8, w + 1),
        ],
        "Brass",
        gold,
        drop=drop,
    )
for s in (-1, 1):
    # A scalloped collar falls in two strings on either side of the eclipse.
    for i in range(11):
        t = i / 10
        x = -25 + 8 * t * t
        y = 10 + 19 * t
        z = 8 + 14 * t * t
        shop.rivet((x, s * y, z), 1.15 if i % 2 else 1.52)
        if i % 2:
            seal(x, s * y, z - 3.6, 1.15, 3.5, "Ivory", ivory)
    dome((-14, s * 31, 32), (6, 8, 8), "Brass", gold)
    medallion(-19, s * 31, 32, 6)
    seal(-21, s * 31, 32, 2, 4)
medallion(-26, 0, 16, 11)
seal(-30, 0, 16, 6.1, 11, "Brass", gold)
seal(-33, 0, 16, 3.9, 8)
seal(-28, 0, 2, 2.8, 6, "Ivory", ivory)
shop.export("Shroud")

# A train raked back in flight. Unequal loose ends run to the edge of the underdress.
weave(
    [
        (21, -88, 15, 19),
        (17, -79, 20, 24),
        (9, -64, 25, 29),
        (3, -38, 24, 30),
        (0, -17, 22, 26),
        (0, 3, 16, 21),
    ],
    teal,
    15,
    twist=0.31,
    fray=16,
    folds=0.16,
)
for s in (-1, 1):
    for i in range(5):
        y = 6 + i * 5
        end = -103 + 6 * i + shop.rng.uniform(-5, 5)
        # Each strip emerges under the sash then curls clear of the pleated core.
        path = [
            (-15 + 0.4 * i * i, y * 0.6, 2, 1.4, 4),
            (-22 + 0.68 * i * i, y, -14, 2, 5),
            (-23 + 0.7 * i * i, y * 1.22, -36, 2.5, 5.2),
            (-16 + 0.82 * i * i, y * 1.43, -61, 2.2, 5),
            (-3 + 1.05 * i * i, y * 1.57, end + 12, 1.4, 4),
            (11 + i * i, y * 1.72, end, 0.38, 0.49),
        ]
        sweep(path, "Wool", shade if i % 2 else teal, side=s)
        sweep(
            [(x - 1, y - 0.84 * w, z, 0.61, 0.6) for x, y, z, d, w in path[:-1]],
            "Wool",
            jade,
            side=s,
            n=8,
        )
        x, y, z, *_ = path[-2]
        seal(x - 1, s * y, z + 1, 1.5, 4.7, "Brass", gold)
# Bound stole bridges the opening between the two longest panels.
stole = [
    (-18, 0, -1, 2, 8),
    (-25, 0, -12, 2, 7.6),
    (-27, 0, -29, 2, 7),
    (-24, 0, -44, 2, 6.2),
    (-20, 0, -62, 1.8, 5.5),
    (-14, 0, -74, 1.5, 4.7),
    (-10, 0, -82, 0.4, 0.45),
]
sweep(stole, "Wool", "53344b")
for s in (-1, 1):
    sweep([(x - 0.8, w * 0.87, z, 0.72, 0.59) for x, _, z, depth, w in stole], side=s)
for i, x in enumerate((-24, -27, -28, -29, -28, -26, -25, -23, -21)):
    seal(x, 0, -8 - i * 7, 2.6 - 0.13 * i, 3.6, "Brass", gold)
seal(-15, 0, -74, 2.6, 6, "Ivory", bone)
shop.export("Train")

# Draw the mask forward out of a deep veil. Its cheek flutes cup a bed of soot.
weave(
    [
        (0, -22, 12, 14),
        (2, -13, 17, 21),
        (4, 3, 19, 22),
        (5, 13, 18, 21),
        (6, 22, 15, 16),
        (4, 27, 8, 9),
        (3, 28, 2, 3),
    ],
    shade,
    16,
    twist=-0.12,
)
dome((-5, 0, 1), (15, 19.5, 23), "Wool", jet, 32)
for s in (-1, 1):
    # Branched antlers with a scorched root, gilt bindings and ivory tips.
    for branch in [
        [
            (3, 15, 11, 7),
            (4, 24, 16, 5.5),
            (4, 35, 22, 5),
            (5, 44, 31, 4.4),
            (8, 50, 46, 3.2),
            (12, 49, 57, 2),
            (12, 43, 68, 0.29),
        ],
        [
            (4, 33, 21, 4.2),
            (1, 32, 31, 3),
            (-2, 28, 43, 2.2),
            (-1, 28, 54, 1.4),
            (3, 31, 60, 0.19),
        ],
        [(5, 43, 31, 3.4), (6, 53, 35, 2.6), (6, 63, 42, 2), (7, 69, 54, 0.28)],
        [(11, 49, 50, 2.1), (9, 57, 57, 1.6), (7, 61, 65, 0.29)],
        [(1, 32, 30, 2.7), (-7, 25, 34, 2), (-10, 21, 42, 0.35)],
        [(5, 40, 29, 3.2), (12, 36, 41, 2.9), (17, 37, 51, 1.5), (18, 35, 59, 0.36)],
    ]:
        sweep([(x, y, z, r, r) for x, y, z, r in branch], "Ivory", bone, side=s)
    for j in range(4):
        y = 21 + 3 * j
        z = 14.4 + 1.6 * j
        r = 6.3 - 0.16 * j
        sweep(
            [
                (3.5, y, z, r, r),
                (3.5, y + 0.5, z + 0.26, r + 0.52, r + 0.52),
                (3.5, y + 1.3, z + 0.65, r, r),
            ],
            side=s,
            n=18,
        )
    # Ear bosses and hanging funerary beads.
    medallion(-6, s * 21, 8, 6.6)
    for j in range(6):
        dome((-5, s * 21, -j * 3.4 + 1), (1.25, 1.45, 1.82), "Brass", gold)
    seal(-5, s * 21, -22, 2.35, 5.8, "Ivory", ivory)

    # The upper planes sweep into the root of each horn, exposing a narrow eye.
    def facet(*points, material="Ivory", tint=ivory):
        sweep(points, material, tint, side=s, n=16)

    facet(
        (-21, 0, 10, 3.2, 5.4),
        (-20, 6, 13, 3.6, 7.2),
        (-16, 12, 15.5, 4, 7.5),
        (-10, 18, 18, 3.4, 7.3),
        (-3, 23, 23, 1.7, 4.7),
        (1, 24, 29, 0.4, 0.5),
    )
    facet(
        (-23, 1, 5, 2, 1.4),
        (-22, 7, 7, 2.5, 2.3),
        (-18, 14, 9, 2.4, 2.1),
        (-12, 19, 12, 2.1, 2.6),
        (-6, 23, 16, 1.8, 1.6),
        (-3, 27, 22, 0.36, 0.4),
        material="Brass",
        tint=gold,
    )
    facet(
        (-20, 3, -1, 1, 0.46),
        (-19.5, 7, 0, 1.7, 2.1),
        (-17.6, 11, 1.7, 1.6, 2.4),
        (-15, 15, 4.5, 1, 0.38),
        material="Amber",
        tint=light,
    )
    facet(
        (-21, 4, -5, 2, 1.9),
        (-19, 10, -4, 3, 3),
        (-15, 16, 0, 3, 3.3),
        (-10, 19, 6, 2, 2),
        (-8, 20, 11, 0.4, 0.55),
    )
    for j in range(3):
        x = -19 + 3.5 * j
        y = 6 + 4 * j
        z = -24 + 3 * j
        facet(
            (x, y + 1, z, 0.42, 0.5),
            (x + 0.7, y, z + 5, 2.2, 1.7),
            (x + 0.8, y + 1, -10, 2.6, 2.4),
            (x, y + 2, -5 + j * 2, 2.4, 2.3),
        )
        facet(
            (x - 1.5, y + 0.5, z + 2, 0.36, 0.24),
            (x - 2, y + 0.9, -11, 0.92, 0.7),
            (x - 2, y + 2, -6 + j * 2, 0.88, 0.85),
            material="Brass",
            tint=gold,
        )
    # Raised tracery across the brow follows the rounded cheek planes.
    facet(
        (-24.7, 4, 12, 0.5, 0.4),
        (-23.6, 7, 12.8, 0.9, 0.75),
        (-20.4, 12, 15.3, 0.8, 0.66),
        (-15.2, 17, 17.2, 0.63, 0.6),
        (-11.6, 20, 21, 0.33, 0.36),
        material="Brass",
        tint=gold,
    )
    for x, y, z in [(-23.2, 8, 13), (-20.5, 12, 15), (-16.4, 16, 17)]:
        shop.rivet((x, s * y, z), 1.04)
    facet(
        (-23, 2, 17, 1.5, 1.5),
        (-19, 9, 21, 1.9, 1.7),
        (-11, 15, 24, 1.8, 2),
        (-5, 17, 31, 1.32, 1.4),
        (-4, 16, 40, 0.29, 0.29),
        material="Brass",
        tint=gold,
    )

# A high, ridged beak below a small copy of the eclipse in the hall.
shell(
    [
        (-24, 0, -25, 0.25, 0.38),
        (-25, 0, -15, 2.4, 2.4),
        (-25, 0, -7, 4, 3.8),
        (-23, 0, 1, 4.5, 3.1),
        (-21, 0, 8, 4.3, 4.5),
        (-16, 0, 17, 1, 2),
    ],
    "Ivory",
    ivory,
    count=8,
)
shell(
    [
        (-25, 0, -23, 0.24, 0.3),
        (-29, 0, -8, 0.84, 1.1),
        (-27, 0, 4, 0.78, 1.3),
        (-24, 0, 13, 1, 1.1),
    ],
    "Brass",
    gold,
    count=8,
)
sweep(
    [
        (-22, 0, 12, 3, 4),
        (-17, 0, 21, 5.5, 6.1),
        (-11, 0, 28, 4.7, 4.4),
        (-7, 0, 35, 2.2, 2.4),
        (-3, 0, 45, 0.32, 0.33),
    ],
    "Brass",
    gold,
)
medallion(-23.5, 0, 14.5, 7.2)
seal(-26.4, 0, 14.5, 3.3, 6.7)
shop.export("Crown")

# Each elbow sits inside the next sleeve, and each wrist inside its bell cuff.
weave(
    [
        (0, -39, 7, 7),
        (0, -32, 9, 9),
        (0, -23, 10, 10),
        (0, -11, 12, 12),
        (0, -3, 12, 13),
        (0, 6, 9, 9),
        (0, 10, 4, 4),
    ],
    teal,
    10,
    twist=0.32,
)
dome((0, 0, -34), (9, 9, 9), "Wool", shade, 20)
weave(
    [
        (0, -18, 14, 14),
        (0, -13, 15, 15),
        (0, -7, 16, 16),
        (0, 0, 16, 16),
        (0, 7, 14, 14),
        (0, 12, 10, 10),
        (0, 15, 6, 6),
        (0, 16, 2, 2),
    ],
    shade,
    12,
    folds=0.044,
)
for z, r in [(-17, 15), (-14, 15.3), (-4, 16.4)]:
    shell(
        [(0, 0, z, r, r), (0, 0, z + 0.7, r + 0.47, r + 0.47), (0, 0, z + 1.4, r, r)],
        "Brass",
        gold,
    )
for i in range(12):
    a = tau * i / 12
    seal(16.2 * cos(a), 16.2 * sin(a), -8, 1.9, 4, "Ivory", bone)
shop.export("Sleeve")
weave(
    [
        (0, -29, 12, 12),
        (0, -26, 13, 13),
        (0, -20, 11, 11),
        (0, -8, 9, 9),
        (0, 1, 8, 8),
        (0, 4, 6, 6),
    ],
    teal,
    10,
    folds=0.11,
    twist=-0.4,
)
for z, r in [(-30, 14), (-26, 14), (-9, 10.2)]:
    shell(
        [(0, 0, z, r, r), (0, 0, z + 1, r + 0.66, r + 0.66), (0, 0, z + 2.3, r, r)],
        "Brass",
        gold,
    )
dome((0, 0, -29), (12.3, 12.3, 3), "Wool", jet, 20)
for i in range(14):
    a = tau * i / 14
    shop.rivet((14 * cos(a), 14 * sin(a), -28.8), 0.81)
shop.export("Cuff")

# Splayed, curling phalanges. The thumb opposes the long fan across the palm.
dome((0, 0, 0), (5.5, 6.5, 8), "Ivory", bone, 18)
dome((0, 0, -9), (4.5, 8.8, 9.6), "Ivory", bone, 20)
for j in range(4):
    y = (j - 1.5) * 4.3
    k = abs(j - 1.3)
    z = -30 + k * 2.4
    sweep(
        [
            (-2, y * 0.52, -3, 1.6, 1.65),
            (-3, y * 0.84, -10, 2.1, 1.72),
            (-1, y, -15, 2.2, 2.1),
            (1, y * 1.31, -22, 1.65, 1.54),
            (0, y * 1.67, z, 1.27, 1.23),
            (-4, y * 1.79, z - 5, 1.08, 0.83),
            (-9, y * 1.81, z - 7, 0.26, 0.24),
        ],
        "Ivory",
        ivory,
    )
    for x, offset, h, r in [
        (-1, y, -15, 2.34),
        (1, y * 1.31, -22, 1.9),
        (0, y * 1.67, z, 1.53),
    ]:
        dome((x, offset, h), (r, r, r), "Ivory", bone)
sweep(
    [
        (0, -4, -6, 3.4, 3.5),
        (-3, -9, -11, 2.8, 2.58),
        (-5, -14, -15, 1.8, 2),
        (-10, -16, -20, 1.61, 1.57),
        (-14, -14, -25, 0.3, 0.32),
    ],
    "Ivory",
    ivory,
)
medallion(-4, 0, -8, 4)
seal(-5.6, 0, -8, 1.6, 3.2)
shop.export("Hand")
shop.save()
