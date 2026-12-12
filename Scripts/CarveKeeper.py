"""Original burial carvings, centimetres, facing -X."""

import sys
from pathlib import Path
from math import sin, cos, tau
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, prism, ring, lozenge, solid, materials, export  # noqa: E402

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
