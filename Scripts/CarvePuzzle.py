"""Blender 5.2. Run from the project root after creating Saved."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, bpy, export, lozenge, materials, parts, prism, rng  # noqa: E402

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
export("Mural")

box(0, 0, 144, 24, 254, 288, "Moss", 1)
for side in (-1, 1):
    for j in range(6):
        box(12 * side, 0, 24 + 48 * j, 8, 253, 48, "Ashlar", 2)
    for y in (-110, 110):
        box(17 * side, y, 144, 5, 7, 286, "Bronze", 1)
    for j, (w, h, m) in enumerate(
        (
            (94, 139, "Granite"),
            (83, 127, "Bronze"),
            (77, 120, "Iron"),
            (68, 109, "Granite"),
        )
    ):
        lozenge((18 + 3 * j) * side, 0, 144, w, h, 6, m)
    for y, h in ((-31, 144), (0, 144), (31, 144)):
        lozenge(32 * side, y, h, 14, 25, 5, "Bronze")
        lozenge(35 * side, y, h, 8, 16, 4, "Glaze")
export("Seal")
