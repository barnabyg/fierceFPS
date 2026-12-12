"""Blender 5.2. Run from the project root after creating Saved."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, bpy, export, lozenge, materials, parts, prism, ring, rng  # noqa: E402

for name in ("Amber", "Glaze", "Ivory"):
    materials[name] = bpy.data.materials.new(name)


def disc(x, y, z, r, depth, mat, sides=32):
    prism(
        x,
        depth,
        [
            (
                y + r * math.cos(math.tau * i / sides),
                z + r * math.sin(math.tau * i / sides),
            )
            for i in range(sides)
        ],
        mat,
        0.6,
    )


def emblem(x, y, z, scale, kind):
    def cut(points):
        prism(x, 2, [(y + a * scale, z + b * scale) for a, b in points], "Amber", 0.32)

    if kind == "Pine":
        cut([(-1.6, -14), (1.6, -14), (1.6, 9), (-1.6, 9)])
        for h, w in ((-9, 12), (-3, 10), (3, 7)):
            cut([(-w, h), (0, h + 11), (w, h), (0, h + 5)])
    elif kind == "Sun":
        disc(x, y, z, 6 * scale, 2, "Amber")
        for i in range(8):
            a = math.tau * i / 8
            cut(
                [
                    (r * math.cos(a + t), r * math.sin(a + t))
                    for r, t in ((7, 0), (9, -0.21), (15, 0), (9, 0.21))
                ]
            )
    elif kind == "Waves":
        for h in (-9, 0, 9):
            for i in range(4):
                a = -14 + 7 * i
                b = h + (i % 2) * 4 - 2
                c = h - (i % 2) * 4 + 2
                cut([(a, b - 2), (a, b + 2), (a + 7, c + 2), (a + 7, c - 2)])
    else:
        cut([(-15, -10), (0, 14), (15, -10), (9, -10), (0, 5), (-9, -10)])
        cut([(-5, -10), (0, -2), (5, -10)])


# Each positive quarter turn brings the next face to the entrance.
box(0, 0, 148, 76, 76, 81, "Granite", 5)
for i, kind in enumerate(("Pine", "Sun", "Waves", "Peak")):
    first = len(parts)
    lozenge(-38, 0, 148, 36, 37, 3, "Bronze")
    disc(-40, 0, 148, 30, 3, "Iron")
    disc(-42, 0, 148, 26, 2, "Bronze")
    disc(-43, 0, 148, 23, 2, "Glaze")
    emblem(-45, 0, 148, 1.25, kind)
    for side in (-1, 1):
        for h in (118, 178):
            lozenge(-39, side * 29, h, 3, 5, 3, "Ivory")
    for obj in parts[first:]:
        obj.rotation_euler.z = i * math.pi / 2
export("Drum")

for z, w, h, m in (
    (9, 108, 18, "Granite"),
    (24, 96, 12, "Ashlar"),
    (60, 75, 60, "Moss"),
    (96, 92, 12, "Granite"),
    (104, 84, 4, "Bronze"),
    (108, 46, 4, "Iron"),
    (189, 46, 4, "Iron"),
    (193, 84, 4, "Bronze"),
    (201, 94, 12, "Granite"),
):
    box(0, 0, z, w, w, h, m, min(3, h / 5))
for side in (-1, 1):
    box(-36, side * 30, 60, 7, 8, 61, "Bronze", 1)
prism(-48, 4, [(-10, 205), (10, 205), (0, 190)], "Amber", 0.5)
lozenge(-39, 0, 60, 16, 28, 4, "Bronze")
lozenge(-42, 0, 60, 10, 20, 3, "Iron")
export("Stand")

# A triptych of the journey from the forest to the sea.
for i, kind in enumerate(("Pine", "Sun", "Waves")):
    y = (i - 1) * 177
    z = 444
    crown = 28 if i == 1 else 0
    box(-94, y, 434 + crown / 2, 52, 175, 182 + crown, "Granite", 4)
    box(-122, y, 434 + crown / 2, 6, 164, 171 + crown, "Bronze", 1)
    box(-126, y, 434 + crown / 2, 4, 156, 163 + crown, "Glaze", 1)
    for k in range(26):
        lozenge(
            -129,
            y + rng.uniform(-72, 72),
            rng.uniform(390, 509 + crown),
            0.8,
            2,
            1,
            "Ivory",
        )
    for k in range(6):
        a = y - 75 + 25 * k
        peak = rng.uniform(380, 415)
        prism(
            -130 - k * 0.5, 2, [(a, 360), (a + 13, peak), (a + 25, 360)], "Granite", 0.4
        )
        prism(
            -132 - k * 0.5,
            1,
            [
                (a + 9, peak - (peak - 360) * 4 / 13),
                (a + 13, peak),
                (a + 17, peak - (peak - 360) * 4 / 12),
            ],
            "Ivory",
            0.2,
        )
    for k in range(3):
        box(-135, y, 359 + 4 * k, 2, 149, 1.4, "Bronze", 0.2)
    for j, (r, m) in enumerate(
        ((60, "Bronze"), (56, "Iron"), (52, "Ivory"), (51, "Glaze"))
    ):
        disc(-136 - 2 * j, y, z, r, 4, m, 48)
    emblem(-145, y, z, 2.8, kind)
    for side in (-1, 1):
        lozenge(-131, y + side * 68, 493 + crown, 4, 9, 3, "Bronze")
    box(-96, y, 531 + crown, 73, 177, 12, "Granite", 2)
    box(-95, y, 339, 77, 177, 14, "Granite", 2)
# A guide on each side holds the slab in the 250 cm wide portal. The
# stationary masonry shares the mural's origin, clear of the moving relief.
box(0, 0, 0, 174, 248, 7, "Granite", 1.6)
for face in (-1, 1):
    for x in (48, 77):
        box(x * face, 0, 3.5, 3, 227, 1, "Bronze", 0.2)
    box(100 * face, 0, 307, 14, 358, 37, "Granite", 2)
    for z in (293, 321):
        box(107 * face, 0, z, 4, 358, 3, "Bronze", 0.6)
    for side in (-1, 1):
        box(69 * face, 121 * side, 145, 60, 21, 290, "Iron", 1)
        box(82 * face, 111 * side, 145, 22, 5, 290, "Bronze", 0.7)
        for row in range(6):
            z = 24 + 48 * row
            box(99 * face, 147 * side, z, 23, 63, 47.5, "Granite", 2)
            box(111 * face, 147 * side, z, 4, 32, 46, "Iron", 0.7)
            # Ascending cuts in the runners indicate the direction of travel.
            for k in (-10, 10):
                prism(
                    114 * face,
                    4,
                    [
                        (147 * side + y, z + k + h)
                        for y, h in (
                            (-13, -7),
                            (0, 5),
                            (13, -7),
                            (13, 0),
                            (0, 12),
                            (-13, 0),
                        )
                    ],
                    "Bronze",
                    0.5,
                )
        for z in (19, 269):
            box(108 * face, 147 * side, z, 24, 72, 37, "Granite", 2)
            lozenge(121 * face, 147 * side, z, 11, 16, 5, "Bronze")
            lozenge(124 * face, 147 * side, z, 5, 9, 2, "Amber")
    for i in range(-5, 6):
        lozenge(108 * face, 28 * i, 307, 11, 11, 4, "Bronze")
        lozenge(110 * face, 28 * i, 307, 7, 7, 2, "Glaze")
export("Mural")


def ferry(face):
    # The lost ferry. Keep its lantern small so only the mural reads as a clue.
    def cut(x, path, finish, bevel=0.6):
        prism(x * face, 3, [(face * y, 144 + z) for y, z in path], finish, bevel)

    # Raised ends and strakes, with five shield bosses along the gunwale.
    cut(
        24,
        [
            (-62, 0),
            (-46, -12),
            (-21, -15),
            (32, -15),
            (48, -8),
            (59, 8),
            (63, -2),
            (51, -25),
            (33, -38),
            (-30, -38),
            (-49, -26),
        ],
        "Ivory",
    )
    cut(
        26,
        [
            (-57, -10),
            (-40, -16),
            (34, -18),
            (55, -8),
            (41, -29),
            (28, -34),
            (-27, -34),
            (-46, -25),
        ],
        "Bronze",
    )
    for y in range(-32, 33, 16):
        disc(28 * face, y, 121, 7, 3, "Iron", 16)
        disc(30 * face, y, 121, 5, 2, "Ivory", 16)
        disc(31 * face, y, 121, 2, 2, "Bronze", 12)
    # Wind-blown striped sail and pennant.
    box(24 * face, -6 * face, 167, 3, 4, 83, "Bronze", 0.4)
    cut(25, [(-4, 64), (22, 58), (13, 54), (20, 51), (-4, 50)], "Ivory")
    for i in range(7):
        y = -46 + i * 11
        cut(
            26,
            [
                (y, 43),
                (y + 10, 43),
                (y + 20, 22),
                (y + 17, 1),
                (y + 7, 1),
                (y + 10, 22),
            ],
            "Ivory" if i % 2 == 0 else "Bronze",
        )
    cut(28, [(-49, 45), (33, 45), (33, 42), (-49, 42)], "Granite")
    lozenge(25 * face, 58 * face, 155, 4, 7, 3, "Amber")
    for y, z in (
        (-36, 52),
        (42, 39),
        (-55, 22),
        (53, 25),
        (-18, -48),
        (0, -58),
        (18, -48),
    ):
        lozenge(24 * face, y * face, 144 + z, 2, 4, 2, "Ivory")


def inscription(face):
    # Wedge stones separated by deep V-shaped incisions exposing the dark bed.
    disc(19 * face, 0, 144, 102, 6, "Iron", 64)
    disc(21 * face, 0, 144, 71, 4, "Glaze", 64)
    for radius in (71, 99):
        ring(25 * face, 144, radius, 3, 8, 48, "Bronze", True, 0.35)
    for i in range(24):

        def wedge(points, x=25, depth=8, finish="Granite"):
            path = []
            for step, radius in points:
                angle = math.tau * (i + step) / 24
                path.append((radius * math.cos(angle), 144 + radius * math.sin(angle)))
            prism(face * x, depth, path, finish, 0.75)

        wedge([(0.02, 75), (0.5, 88), (0.98, 75)])
        wedge([(0.02, 79), (0.5, 92), (0.98, 79), (0.98, 98), (0.02, 98)])
        wedge([(0.34, 77), (0.5, 82), (0.66, 77)], 30, 3, "Ivory")


box(0, 0, 144, 24, 248, 288, "Moss", 1)
for face in (-1, 1):
    for row in range(6):
        cuts = [-124, -62, 62, 124] if row % 2 else [-124, 0, 124]
        for a, b in zip(cuts, cuts[1:]):
            box(14 * face, (a + b) / 2, 24 + row * 48, 9, b - a - 1, 47, "Ashlar", 1.8)
    for side in (-1, 1):
        box(19 * face, 106 * side, 144, 6, 4, 286, "Bronze", 0.6)
        for z in (20, 268):
            box(21 * face, 52.5 * side, z, 8, 105, 12, "Granite", 1.5)
            for i in range(4):
                lozenge(25 * face, side * (13 + i * 26), z, 9, 4, 3, "Bronze")
        for vertical in (-1, 1):
            cut = [(100, 110), (100, 45), (86, 77), (54, 105)]
            prism(
                21 * face,
                6,
                [(side * y, 144 + vertical * z) for y, z in cut],
                "Granite",
                1,
            )
            lozenge(25 * face, 89 * side, 144 + vertical * 90, 6, 11, 4, "Ivory")
    inscription(face)
    ferry(face)
export("Seal")
