"""Round oak shield with a riveted bronze rim, iron boss and wrapped rear grip."""

from math import acos, ceil, cos, pi, sin, tau
from pathlib import Path
import sys

from mathutils import Matrix

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, lozenge, parts, prism, ring, solid  # noqa: E402

# Cut matching arcs on the ends of each plank and leave the seams visible.
radius = 24.5
for i in range(7):
    left = max(-radius, (i - 3.5) * 7 + 0.12)
    right = min(radius, (i - 2.5) * 7 - 0.12)
    a, b = acos(left / radius), acos(right / radius)
    steps = ceil((a - b) / 0.12)
    edge = [
        (radius * cos(t), radius * sin(t))
        for t in (a + (b - a) * j / steps for j in range(steps + 1))
    ]
    prism(5, 2.8, edge + [(y, -z) for y, z in reversed(edge)], "Oak", 0.12)

ring(5, 0, 22.6, 2.7, 4.4, 48, "Bronze", True, 0.12)
ring(6.6, 0, 8.3, 1.7, 1.3, 32, "Bronze", True, 0.08)
points = [
    (x, r * cos(tau * i / 24), r * sin(tau * i / 24))
    for x, r in [(6.4, 8.6), (7.8, 8.4), (10.8, 6.6), (13.2, 3.2), (13.6, 0.9)]
    for i in range(24)
]
faces = [
    (row + i, row + (i + 1) % 24, row + 24 + (i + 1) % 24, row + 24 + i)
    for row in range(0, 96, 24)
    for i in range(24)
]
solid(points, faces + [tuple(range(96, 120))], "Iron", 0.13, 40)
for i in range(12):
    a = tau * i / 12
    for x in (2.7, 7.3):
        lozenge(x, 24 * cos(a), 24 * sin(a), 0.85, 0.85, 0.65, "Iron")
for z in (-12, 12):
    box(3.3, 0, z, 1.4, 38, 3.3, "Iron", 0.22)
for y in (-7, 7):
    box(2, y, 0, 4.8, 2, 4, "Bronze", 0.3)
box(0, 0, 0, 2.2, 15, 3.2, "Hide", 0.55)
for y in (-5, -3, -1, 1, 3, 5):
    box(0, y, 0, 2.5, 0.7, 3.5, "Hide", 0.3)

# The same mesh lies face up on the rack and turns outward on the wrist.
face_up = Matrix.Rotation(-pi / 2, 4, "Y")
for part in parts:
    part.data.transform(face_up)
export("RoundShield")
