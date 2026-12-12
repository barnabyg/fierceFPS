"""Camp door and chapel bar. Floor pivot centred in the 250 x 290 cm portal."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, export, lozenge, parts, prism, solid  # noqa: E402


def plank(y, z, depth, width, height):
    # Align the vault texture's long grain with the uprights.
    box(0, y, z, depth, width, height, "Oak", 1.1, 390)
    for loop in parts[-1].data.uv_layers.active.data:
        loop.uv = (loop.uv.y, loop.uv.x)


def pin(y, z, radius, height, finish):
    points = [math.tau * i / 16 for i in range(16)]
    solid(
        [
            (radius * math.cos(a), y + radius * math.sin(a), z + dz)
            for dz in (-height / 2, height / 2)
            for a in points
        ],
        [list(range(16)), list(range(16, 32))]
        + [(i, (i + 1) % 16, (i + 1) % 16 + 16, i + 16) for i in range(16)],
        finish,
        0.4,
    )


def pull(face):
    # Elliptical iron loop hanging from the bronze boss.
    x = face * 16
    lozenge(face * 9, 73, 149, 16, 28, 4, "Iron")
    lozenge(face * 11, 73, 149, 10, 15, 4, "Bronze")
    box(x, 73, 149, 10, 6, 10, "Iron", 1.4)
    lozenge(face * 21, 73, 149, 3, 3, 1.4, "Bronze")
    verts = []
    faces = []
    for i in range(40):
        a = math.tau * i / 40
        for j in range(10):
            b = math.tau * j / 10
            r = 2.2 * math.cos(b)
            verts.append(
                (
                    x + 2.2 * math.sin(b),
                    73 + (12 + r) * math.cos(a),
                    134 + (15 + r) * math.sin(a),
                )
            )
            edge = [10 * i + j, 10 * i + (j + 1) % 10]
            faces.append(edge + [(v + 10) % 400 for v in reversed(edge)])
    solid(verts, faces, "Bronze", 0)


hinges = [38, 173, 237]
# Leave room at the jamb for the corners of the turning leaf.
for side in (-1, 1):
    plank(side * 122, 145, 45, 12, 290)
    for z in hinges:
        box(0, side * 122, z, 48, 13, 18, "Iron", 1)
        for face in (-1, 1):
            lozenge(face * 24, side * 122, z, 3, 4, 2, "Bronze")
    for face in (-1, 1):
        box(face * 29, side * 127, 144, 14, 12, 285, "Granite", 1)
box(0, 0, 284, 46, 240, 14, "Oak", 1)
box(0, 0, 0, 78, 236, 3, "Granite", 0.8)
for face in (-1, 1):
    box(face * 37, 0, 1, 3, 233, 1.4, "Bronze", 0.2)
    box(face * 59, 0, 0, 39, 237, 2, "Flagstone", 0.4)
for z in hinges:
    pin(-110, z, 3.2, 32, "Bronze")
    for end in (-1, 1):
        pin(-110, z + end * 11, 4.3, 7, "Iron")
        box(0, -117, z + end * 11, 8, 13, 7, "Iron", 0.5)
export("OakFrame")

for i in range(9):
    plank((i - 4) * 24.4, 139, 16, 24.4, 272)
for z in hinges:
    pin(-110, z, 4.5, 14, "Iron")
for face in (-1, 1):
    for z in hinges:
        prism(
            face * 9,
            3.5,
            [
                (y, z + dz)
                for y, dz in (
                    (-109, -8),
                    (-75, -8),
                    (29, -3),
                    (43, -10),
                    (64, 0),
                    (43, 10),
                    (29, 3),
                    (-75, 8),
                    (-109, 8),
                )
            ],
            "Iron",
            0.55,
        )
        for y in (-99, -73, -49, -25, 0, 23, 44):
            lozenge(face * 11, y, z, 2.8, 2.8, 2.2, "Bronze")
    for z in (12, 266):
        box(face * 9, 0, z, 3, 218, 9, "Iron", 0.6)
        for y in range(-96, 97, 24):
            lozenge(face * 11, y, z, 2.1, 2.1, 1.8, "Bronze")
    pull(face)
export("OakLeaf")

# The +X face of the chapel gate is the side that lifts the bar.
box(21, 0, 143, 16, 265, 20, "Oak", 1.5)
for y in (-114, -79, 79, 114):
    box(31, y, 142, 5, 13, 33, "Iron", 1)
    box(20, y, 128, 24, 13, 6, "Iron", 1)
    lozenge(34, y, 143, 3.5, 4, 2, "Bronze")
export("ChapelBar")
