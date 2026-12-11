"""Blender 5.2. Centimetres, facing local -X."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, export, lozenge, prism, ring  # noqa: E402


def rays(x, z, inner, outer, count, depth, metal, bevel=True):
    for i in range(count):
        angle = math.tau * i / count
        tip = outer if i % 2 == 0 else (outer + inner) / 2
        points = [
            (r * math.cos(angle + a), z + r * math.sin(angle + a))
            for r, a in [
                (inner, 0),
                (inner * 1.15, 2 / count),
                (tip, 0),
                (inner * 1.15, -2 / count),
            ]
        ]
        prism(x, depth, points, metal, depth / 9 if bevel else 0)


# The hand-sized memorial stands on a narrow foot. The notches around
# its rim echo the strokes of the names on the larger shrine.
for z, width, height, mat in [
    (1, 19, 2, "Iron"),
    (2.4, 17, 1, "Bronze"),
    (4, 12, 2.5, "Iron"),
    (5.4, 11, 1, "Bronze"),
]:
    box(0, 0, z, width * 0.5, width, height, mat, 0.18)
lozenge(0, 0, 9, 5, 6, 4, "Bronze")
ring(0, 22, 11, 4, 3, 32, "Iron", True, 0.14)
for radius in (10.7, 14.7):
    ring(0, 22, radius, 0.7, 3.7, 32, "Bronze", True, 0.09)
rays(0, 22, 4.4, 15, 16, 2, "Bronze")
rays(-1.6, 22, 12, 14, 48, 0.25, "Silver")
lozenge(0, 0, 22, 6, 10, 4, "Bronze")
lozenge(0, 0, 22, 4.3, 8, 5, "Ice")
export("Namesake")

# Stepped altar, with the open circular crown standing behind the offering.
for z, width, height, mat in [
    (9, 104, 18, "Granite"),
    (21, 92, 6, "Bronze"),
    (57, 80, 66, "Granite"),
    (91, 88, 3, "Bronze"),
    (99, 108, 13, "Granite"),
    (106, 56, 1, "Iron"),
]:
    box(18, 0, z, width * 0.8, width, height, mat, min(height / 5, 2))
lozenge(-23, 0, 56, 26, 32, 3, "Bronze")
lozenge(-25, 0, 56, 21, 27, 2, "Iron")
lozenge(-26, 0, 56, 7, 19, 2, "Ice")
ring(47, 169, 48, 19, 15, 32, "Granite", True, 1)
for r in (48, 65):
    ring(38, 169, r, 2, 4, 32, "Bronze", True, 0.4)
rays(39, 169, 55, 105, 32, 5, "Bronze")
rays(36, 169, 53, 62, 48, 1, "Ice")
export("SunSeat")

# Twin funeral standards flank the processional aisle. The stepped stone
# counterweights support a pierced bronze finial above the tapered enamel field.
for z, w, h in [(14, 97, 28), (37, 76, 19), (78, 64, 63), (118, 79, 17)]:
    box(0, 0, z, w, w, h, "Granite", 2)
for z in (29, 109, 127):
    box(0, 0, z, 80, 80, 3, "Bronze", 0.6)
box(0, 0, 236, 14, 14, 220, "Bronze", 1)
for side in (-1, 1):
    prism(
        side * 10,
        6,
        [(-49, 302), (49, 302), (44, 190), (0, 138), (-44, 190)],
        "Bronze",
        1,
    )
    prism(
        side * 14,
        3,
        [(-44, 297), (44, 297), (39, 193), (0, 146), (-39, 193)],
        "Hide",
        0.6,
    )
    for z in (192, 233, 274):
        lozenge(side * 16, 0, z, 19, 30, 3, "Bronze")
        lozenge(side * 18, 0, z, 13, 23, 2, "Iron")
        lozenge(side * 20, 0, z, 4, 13, 2, "Ice")
ring(0, 351, 34, 8, 10, 24, "Bronze", True, 0.6)
rays(0, 351, 9, 43, 16, 5, "Bronze", bevel=False)
lozenge(0, 0, 351, 8, 17, 9, "Ice")
export("Standard")
