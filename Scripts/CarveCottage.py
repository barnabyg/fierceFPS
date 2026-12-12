"""The shop's narrow, iron-hung plank door. Origin at the centre of the sill."""

import math
import sys
from pathlib import Path

# Embedded Blender and Unreal need this path before local imports until these modules are packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, lozenge, parts, prism, solid  # noqa: E402
from Village import shop  # noqa: E402


def upright(y, z, d, w, h):
    box(0, y, z, d, w, h, "Oak", 0.8, 210)
    for loop in parts[-1].data.uv_layers.active.data:
        loop.uv = (loop.uv.y, loop.uv.x)


def rod(x, y, z, r, length, material):
    solid(
        [
            (
                x + r * math.cos(i * math.tau / 12),
                y + r * math.sin(i * math.tau / 12),
                z + dz,
            )
            for dz in (-length / 2, length / 2)
            for i in range(12)
        ],
        [list(range(12)), list(range(12, 24))]
        + [(i, (i + 1) % 12, (i + 1) % 12 + 12, i + 12) for i in range(12)],
        material,
        0.28,
    )


for side in (-1, 1):
    upright(side * 84, 115, 33, 16, 230)
    box(0, side * 84, 12, 40, 18, 24, "Granite", 1)
    for z in (29, 216):
        box(0, side * 84, z, 35, 17, 7, "Iron", 0.6)
    for face in (-1, 1):
        lozenge(face * 17, side * 84, 124, 5, 20, 2, "Bronze")
box(0, 0, 238, 36, 200, 19, "Oak", 1)
box(0, 0, 1, 50, 153, 6, "Flagstone", 0.6)
for z in (38, 188):
    rod(0, -72, z, 2.2, 27, "Bronze")
    for end in (-10, 10):
        rod(0, -72, z + end, 3.2, 6, "Iron")
        box(0, -78, z + end, 6, 14, 5, "Iron", 0.4)
export("CottageFrame")

for i in range(8):
    upright((i - 3.5) * 18, 116, 8, 18, 222)
for z in (38, 188):
    rod(0, -72, z, 3.4, 13, "Iron")
    for face in (-1, 1):
        prism(
            face * 4.8,
            2.4,
            [
                (y, z + dz)
                for y, dz in [
                    (-72, -6),
                    (-53, -6),
                    (9, -2),
                    (20, -8),
                    (31, 0),
                    (20, 8),
                    (9, 2),
                    (-53, 6),
                    (-72, 6),
                ]
            ],
            "Iron",
            0.4,
        )
        for y in (-64, -46, -27, -9, 20):
            lozenge(face * 6.2, y, z, 1.8, 1.8, 1.4, "Bronze")

for face in (-1, 1):
    # A brass handhold between two diamond-shaped escutcheons and a thumb latch.
    for z in (93, 118):
        lozenge(face * 4.6, 54, z, 7, 10, 2, "Iron")
        box(face * 9, 54, z, 10, 4, 4, "Bronze", 0.6)
    rod(face * 14, 54, 105.5, 2.1, 29, "Bronze")
    for z in (95, 116):
        rod(face * 14, 54, z, 2.7, 3, "Iron")
    box(face * 9, 58, 124, 10, 15, 2, "Bronze", 0.6)
    lozenge(face * 4.7, 0, 139, 12, 17, 2, "Iron")
    lozenge(face * 6, 0, 139, 8, 12, 2, "Bronze")
export("CottageLeaf")

shop.build()
