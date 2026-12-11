"""Masons' memorial bridge in centimetres, pivot halfway along the deck."""

from math import cos, pi, sin
from pathlib import Path
import random
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, prism, solid  # noqa: E402

rng = random.Random(219)


def slab(profile, y, width, material, bevel=1.4):
    """Extrude a chiselled X/Z silhouette across the span or its parapet."""
    n = len(profile)
    solid(
        [(x, y + dy, z) for dy in (-width / 2, width / 2) for x, z in profile],
        [list(range(n)), list(range(n, 2 * n))]
        + [(i, (i + 1) % n, n + (i + 1) % n, n + i) for i in range(n)],
        material,
        bevel,
    )


# Paired stone arch rings and staggered spandrel masonry between the cutwater piers.
for bay in range(5):
    cx = -960 + 480 * bay
    for side in (-1, 1):
        cy = side * 242
        for joint in range(13):
            a, b = joint * pi / 13 + 0.003, (joint + 1) * pi / 13 - 0.003
            profile = [
                (cx + rx * cos(t), -230 + rz * sin(t))
                for t, rx, rz in (
                    (a, 209, 225),
                    (b, 209, 225),
                    (b, 244, 272),
                    (a, 244, 272),
                )
            ]
            slab(
                profile,
                cy,
                88 if joint != 6 else 99,
                "Ashlar" if joint != 6 else "Granite",
            )
            if joint not in (0, 12):
                slab(
                    [profile[3], profile[2], (profile[2][0], 47), (profile[3][0], 47)],
                    cy,
                    64,
                    "Moss",
                )
        box(cx, cy, 49, 479, 99, 16, "Granite")

for cx in range(-1200, 1201, 480):
    for side in (-1, 1):
        cy = side * 245
        for course in range(6):
            width = 96 - 4 * course
            outline = [
                (-44, -49),
                (44, -49),
                (width / 2, 44),
                (0, 78),
                (-width / 2, 44),
            ]
            solid(
                [
                    (cx + x, cy + y * side, -501 + course * 48 + dz)
                    for dz in (0, 47)
                    for x, y in outline
                ],
                [[0, 1, 2, 3, 4], [5, 6, 7, 8, 9]]
                + [[i, (i + 1) % 5, 5 + (i + 1) % 5, 5 + i] for i in range(5)],
                "Moss" if course < 3 else "Granite",
            )

# Shallow, segmented transverse ribs spring from corbels on the ravine walls.
# Leave the upper landing's headroom clear between the two central ribs.
for cx in (-955, -474, 478, 956):
    for side in (-1, 1):
        cy = 33 + side * 635
        for tier in range(3):
            box(
                cx,
                cy - side * tier * 4,
                368 + tier * 19,
                42 + tier * 12,
                29 + tier * 9,
                18,
                "Granite",
            )
        box(cx, cy, 171, 40, 23, 366, "Moss")
    for voussoir in range(17):
        a, b = voussoir * pi / 17 + 0.003, (voussoir + 1) * pi / 17 - 0.003
        arch = [
            (33 + ry * cos(t), 425 + rz * sin(t))
            for t, ry, rz in (
                (a, 625, 231),
                (b, 625, 231),
                (b, 665, 261),
                (a, 665, 261),
            )
        ]
        prism(
            cx,
            50 if voussoir == 8 else 42,
            arch,
            "Granite" if voussoir != 8 else "Bronze",
            1.4,
        )
    for row in range(2):
        for panel in range(3):
            # The moulded blank niches echo the tablets on the bridge face.
            x = cx - 142 + 142 * panel
            cy = -623 + 4 * row
            z = 188 + 113 * row
            slab(
                [
                    (x - 54, z - 46),
                    (x + 54, z - 46),
                    (x + 54, z + 23),
                    (x + 35, z + 44),
                    (x - 35, z + 44),
                    (x - 54, z + 23),
                ],
                cy,
                15,
                "Granite",
            )
            box(x, cy, z - 48, 120, 23, 8, "Ashlar")

# The walks and stairs are faced with individual flags. A bonded course across the
# centreline leads the eye toward the far door, even where the parapet is missing.
for index in range(32):
    if index < 8:
        cx, length = -1175 + 50 * index, 50
    elif index < 24:
        cx, length = -750 + 100 * (index - 8), 100
    else:
        cx, length = 825 + 50 * (index - 24), 50
    floor = min((index + 1) * 15, (32 - index) * 15, 120)
    edges = [
        -299,
        -160 + rng.uniform(-25, 25),
        -66,
        66,
        175 + rng.uniform(-26, 26),
        299,
    ]
    for left, right in zip(edges, edges[1:]):
        box(
            cx,
            (left + right) / 2,
            floor,
            length - 1,
            right - left - 1,
            4,
            "Flagstone",
            0.65,
        )

# Stone memorials carry hand-cut bronze letter strokes between moulded cornices.
for side in (-1, 1):
    cy = 285 * side
    for bay in range(12):
        if (side < 0 and bay == 0) or (side > 0 and 5 <= bay <= 7):
            continue
        cx = -1100 + 200 * bay
        floor = min((bay + 1) * 60, (12 - bay) * 60, 120)
        broken = (side + bay) % 4 == 0
        crest = floor + (66 if broken else 99)
        slab(
            [
                (cx - 98, -12),
                (cx + 98, -12),
                (cx + 98, crest - 24),
                (cx + 59, crest - (31 if broken else 24)),
                (cx + 27, crest),
                (cx - 98, crest),
            ],
            cy,
            31,
            "Ashlar",
        )
        if broken:
            continue
        box(cx, cy, crest + 3, 196, 43, 9, "Granite")
        box(cx, cy, crest + 10, 190, 36, 6, "Flagstone")
        plaque = cy - side * 17
        box(cx, plaque, crest - 36, 112, 4, 39, "Granite", 2)
        for glyph in range(7):
            x = cx - 43 + 14 * glyph
            z = crest - 47
            slab(
                [(x - 1, z), (x + 1, z), (x + 1, z + 22), (x - 1, z + 22)],
                plaque - side * 2.5,
                2,
                "Bronze",
                0.25,
            )
            for stroke in range(1 + (glyph + bay) % 2):
                h = z + 9 + stroke * 7
                dx = 6 if (bay + glyph) % 3 else -6
                slab(
                    [(x, h), (x + dx, h + 7), (x + dx, h + 9), (x, h + 2)],
                    plaque - side * 2.5,
                    2,
                    "Bronze",
                    0.25,
                )

# The overlook has a projecting corbel under each corner and two capped watch posts.
for side in (-1, 1):
    cx = 208 * side
    for course in range(5):
        box(
            cx,
            610 - course * 12,
            86 + 37 * course,
            60 + 4 * course,
            145 + 21 * course,
            36,
            "Ashlar",
        )
    for z, width, height, mat in (
        (325, 53, 10, "Granite"),
        (364, 42, 68, "Ashlar"),
        (403, 50, 10, "Granite"),
        (411, 56, 6, "Bronze"),
    ):
        box(cx, 516, z, width, width, height, mat)
export("NamesBridge")
