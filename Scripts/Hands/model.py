"""Original player gloves and Sunbrand close-up, in centimetres."""

import math as m
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Explorer"))
# Blender needs the path and bytecode setup above until these are installed modules.
from vault_geometry import export, faces, line, oval, surface, tube, verts  # noqa: E402

variant = "--frost" in sys.argv
leather, seam, pad, thread = "784932", "352523", "532f24", "c39760"
brass, gold, teal = "b67832", "e9ba65", "304d53"


def save(name, flat_faces=()):
    # Model in game coordinates. Undo the FBX import reflection.
    verts[:] = [(x, -y, z) for x, y, z in verts]
    faces[:] = [tuple(reversed(face)) for face in faces]
    export(name, flat_faces)


def cuff(side):
    # Right arm is sculpted in the tilted grip frame.
    def at(t, a=0, r=0):
        u, v = r * m.cos(a), r * m.sin(a)
        if side == 1:
            return (-3 + 0.18 * t + u, 2 + 0.25 * t + v, -2 - t + 0.18 * u + 0.25 * v)
        return (-2 - t - 0.25 * v - 0.38 * u, -1 - 0.25 * t + v, -1 - 0.38 * t + u)

    def band(rows, colour, wrinkle=0):
        surface(
            [
                [at(t, a, r + wrinkle * m.sin(7 * a + 0.4 * t)) for a in angles]
                for t, r in rows
            ],
            colour,
        )

    angles = [-side * 2 * m.pi * i / 48 for i in range(48)]
    band([(0, 2.6), (3, 3.4), (6, 3.6), (10, 4.6), (17, 5), (28, 6), (44, 6)], seam)
    band(
        [(15, 4.9), (16, 6), (17, 6.5), (18, 6), (20, 7), (25, 7), (29, 8), (45, 9)],
        teal,
        0.23,
    )
    band([(4, 3.7), (5, 4), (14, 5.4), (16, 5.5)], leather, 0.04)
    for t, r in [(4, 4), (13, 5.4)]:
        band([(t, r), (t + 0.25, r + 0.27), (t + 1.8, r + 0.4), (t + 2, r + 0.23)], pad)
        for dt in [0.35, 1.7]:
            line([at(t + dt, a, r + 0.32) for a in angles + [0]], 0.09, brass)
        for a in angles[::4]:
            oval(at(t + 1, a, r + 0.35), (0.22,) * 3, gold)
    for a in angles[::4]:
        line(
            [
                at(7, a, 4.42),
                at(9.5, a + 0.24, 4.82),
                at(12.5, a, 5.3),
                at(9.5, a - 0.24, 4.82),
                at(7, a, 4.42),
            ],
            0.085,
            thread,
        )


def finger(path, size):
    tube(
        path,
        [size * r for r in [1, 1.03, 0.92, 1, 0.87, 0.91, 0.72, 0.26]],
        leather,
        20,
        0.018,
    )
    for i in [2, 4]:
        p, q = path[i : i + 2]
        end = tuple(a + 0.14 * (b - a) for a, b in zip(p, q))
        tube([p, end], [size * 0.97] * 2, pad, 20)


cuff(1)
oval((-2.6, 1, 0), (2.65, 3.25, 5), pad)
for i in range(4):
    z = 3.1 - 2.04 * i
    finger(
        [
            (-2, 2, z),
            (0, 2.6, z),
            (2, 2, z),
            (2.65, 0.4, z),
            (2.4, -1.3, z),
            (1, -2.35, z),
            (-0.35, -2.35, z),
            (-1, -2.2, z),
        ],
        1.13 - 0.045 * i,
    )
finger(
    [
        (-4, 0, 1),
        (-4, -1, 2),
        (-3.65, -2.45, 3),
        (-2.7, -3, 3.4),
        (-1.2, -3.3, 3.3),
        (0, -3.45, 2.8),
        (0.8, -3.45, 2.25),
        (1, -3.4, 2),
    ],
    1.35,
)
save("Grip")

cuff(-1)
oval((1, -0.4, 0), (5, 2.15, 4.7), pad)
for i in range(4):
    z = 3.1 - 2 * i
    reach = [1, 1.08, 0.96, 0.77][i]
    finger(
        [
            (3 + x * reach, y, z + dz - 0.25 * i * x / 7)
            for x, y, dz in [
                (0, -0.45, 0),
                (1.8, -0.65, 0),
                (3.4, -0.5, 0.18),
                (4.7, 0.2, 0.26),
                (5.7, 1, 0.22),
                (6.4, 2, 0.05),
                (6.7, 2.6, 0),
                (6.8, 2.95, 0),
            ]
        ],
        1.08 - 0.05 * i,
    )
finger(
    [
        (-1, 0.6, 1),
        (0, 1.4, 2),
        (1, 2.1, 3.3),
        (2, 2.65, 4.4),
        (3, 3, 5),
        (4, 3.1, 5.7),
        (4.7, 3, 6),
        (5, 3, 6.1),
    ],
    1.28,
)
save("Reach")


def turned(rows, colour):
    tube([(0, 0, z) for z, r in rows], [r for z, r in rows], colour, 32)


if variant:
    brass, gold = "226785", "87f5ff"
turned([(-13, 1), (-12, 2.7), (-10, 2.7), (-9, 1.6), (8, 1.6)], pad)
turned([(-13, 1), (-12, 2.8), (-10, 2.8), (-9, 1.7)], brass)
for z in range(-9, 8, 2):
    turned([(z, 1.63), (z + 0.22, 1.72), (z + 0.34, 1.62)], brass)
tube(
    [(0, y, 8 + 0.025 * y * y) for y in range(-11, 12)],
    [(1.7 if abs(y) < 3 else 1.1, 1.35 if abs(y) < 9 else 1.7) for y in range(-11, 12)],
    brass,
    16,
)
for s in [-1, 1]:
    line([(-1.08, y, 8 + 0.025 * y * y + s * 0.6) for y in range(-10, 11)], 0.11, gold)
oval((0, 0, 8), (2.05, 3.55, 3.55), seam)
for r in [3, 1.72]:
    line(
        [
            (-2, r * m.cos(i * m.pi / 24), 8 + r * m.sin(i * m.pi / 24))
            for i in range(49)
        ],
        0.16,
        gold,
    )
for i in range(12):
    a = i * m.pi / 6
    line([(-2, r * m.cos(a), 8 + r * m.sin(a)) for r in [1.8, 2.65]], 0.13, brass)
oval((-2, 0, 8), (0.62, 1.38, 1.38), "39daff" if variant else "bc212c")

# Contrasting planar facets and a narrow gold constellation down the centre.
first_facet = len(faces)
for face in [-1, 1]:
    profile = [
        (-1, 0),
        (-0.79, 0.55),
        (-0.23, 1),
        (-0.18, 0.77),
        (0.18, 0.77),
        (0.23, 1),
        (0.79, 0.55),
        (1, 0),
    ]
    for i, c in enumerate(
        ["e2ebef", "8499ab", "dce9ed", "344657", "dce9ed", "b6c9d2", "e2ebef"]
    ):
        rows = []
        for z, w, h in [
            (8, 3.55, 0.83),
            (17, 3.55, 0.83),
            (23, 2.88, 0.75),
            (75, 1.9, 0.48),
            (89, 0.025, 0.01),
        ]:
            left, right = [(face * x * h, y * w, z) for y, x in profile[i : i + 2]]
            rows.append(
                [
                    left,
                    right,
                    (right[0] - face * 0.025, right[1], z),
                    (left[0] - face * 0.025, left[1], z),
                ][::face]
            )
        surface(rows, c)
facets = range(first_facet, len(faces))
for z in [15, 21, 27, 33, 39, 45]:
    x = -0.72 + 0.004 * (z - 15)
    line(
        [
            (x, 0, z - 1.8),
            (x, 0.35, z),
            (x, 0, z + 1.8),
            (x, -0.35, z),
            (x, 0, z - 1.8),
        ],
        0.072,
        gold,
    )
if variant:
    verts[:] = [
        (x, y * 1.5 if z > 12 else y, 12 + (z - 12) * 0.55 if z > 12 else z)
        for x, y, z in verts
    ]
save("HeldFrost" if variant else "HeldSun", facets)
