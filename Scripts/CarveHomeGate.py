"""The Namesake gate. Two 110 cm leaves, origin at the foot of each panel."""

import sys
from math import cos, sin, tau
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
from VaultCuts import box, export, lozenge, parts, prism, solid  # noqa: E402


def plank(y, z, depth, width, height):
    box(0, y, z, depth, width, height, "Oak", 1.2, 296)
    for loop in parts[-1].data.uv_layers.active.data:
        loop.uv = (loop.uv.y, loop.uv.x)


def pull(f, y):
    # A thick, swollen hand grip under a ribbed axle and a leaf-shaped escutcheon.
    lozenge(f * 14, y, 148, 15, 35, 4, "Iron")
    lozenge(f * 17, y, 148, 11, 20, 4, "Bronze")
    box(f * 21, y, 148, 11, 8, 14, "Bronze", 1)
    lozenge(f * 27, y, 148, 4, 5, 2, "Iron")
    verts = []
    faces = []
    for i in range(40):
        a = i * tau / 40
        for j in range(10):
            b = j * tau / 10
            wire = 2.75 - 0.7 * sin(a)
            dr = wire * cos(b)
            verts.append(
                (
                    f * (22 + wire * sin(b)),
                    y + (12 + dr) * cos(a),
                    131 + (17 + dr) * sin(a),
                )
            )
            edge = [10 * i + j, 10 * i + (j + 1) % 10]
            faces.append(edge + [(v + 10) % 400 for v in reversed(edge)])
    solid(verts, faces, "Bronze", 0)
    for offset in (-6, 6):
        box(f * 22, y + offset, 148, 8, 3, 8, "Iron", 0.8)


def sun(f, s):
    # A single sun is split by the centre joint. Its twelve rays recall the last ferry.
    def relief(x, path, material):
        prism(
            f * x,
            2,
            [(s * (r * cos(a) - 55), 201 + r * sin(a)) for a, r in path],
            material,
            0.35,
        )

    for i in range(-3, 3):
        a = i * tau / 12
        b = (i + 1) * tau / 12
        mid = (a + b) / 2
        inner = a + 0.05 if i == -3 else a
        outer = b - 0.05 if i == 2 else b
        for x, r, width, metal in [
            (13, 22, 13, "Iron"),
            (14.8, 23, 2, "Bronze"),
            (14.8, 32, 2, "Bronze"),
        ]:
            for p, q in ((inner, mid), (mid, outer)):
                relief(x, [(p, r), (q, r), (q, r + width), (p, r + width)], metal)
        relief(16, [(mid, 11), (a + 0.08, 29), (mid, 48), (b - 0.08, 29)], "Bronze")
        relief(17.5, [(mid, 19), (mid - 0.09, 29), (mid, 40), (mid + 0.09, 29)], "Iron")
        relief(
            18.6, [(mid, 24), (mid - 0.06, 29), (mid, 33), (mid + 0.06, 29)], "Bronze"
        )
    prism(
        f * 15,
        3,
        [(s * (r - 55), 201 + z) for r, z in ((1, -19), (12, 0), (1, 19))],
        "Bronze",
        0.5,
    )


for s, name in [(-1, "SunLeft"), (1, "SunRight")]:
    for y in range(-40, 41, 20):
        plank(y, 139, 15, 20, 271)
    for side in (-1, 1):
        plank(side * 48, 139, 22, 12, 271)
    for f in (-1, 1):
        # Recessed fields with a carved oak surround, bronze fillets and pegged corners.
        for y in (-39, 39):
            box(f * 9, y, 139, 5, 7, 250, "Oak", 1)
            box(f * 12, y, 139, 1.4, 1.6, 239, "Bronze", 0.2)
        for z in (14, 101, 259):
            box(f * 10, 0, z, 7, 106, 17, "Oak", 1)
            box(f * 13, 0, z, 3, 105, 6, "Iron", 0.6)
            for y in (-46, -29, 0, 29, 46):
                lozenge(f * 15, y, z, 2.6, 3.5, 2, "Bronze")
        for z in (57, 168, 226):
            prism(
                f * 12,
                4,
                [
                    (s * y, z + h)
                    for y, h in (
                        (53, -9),
                        (40, -9),
                        (25, -3),
                        (15, -7),
                        (4, 0),
                        (15, 7),
                        (25, 3),
                        (40, 9),
                        (53, 9),
                    )
                ],
                "Iron",
                0.65,
            )
            for y in (15, 31, 46):
                lozenge(f * 14.5, s * y, z, 2.5, 3, 2, "Bronze")
        for z in (57, 135):
            for w, h, x, finish in (
                (28, 32, 9, "Iron"),
                (23, 29, 11, "Oak"),
                (15, 22, 13, "Bronze"),
                (12, 18, 14, "Iron"),
                (6, 13, 15, "Oak"),
            ):
                lozenge(f * x, 0, z, w, h, 2.8, finish)
        sun(f, s)
        pull(f, -s * 30)
    export(name)

for s in (-1, 1):
    plank(s * 122, 145, 48, 12, 290)
    for z in (57, 168, 226):
        box(0, s * 118, z, 53, 16, 25, "Iron", 1)
        for f in (-1, 1):
            lozenge(f * 27, s * 118, z, 6, 10, 3, "Bronze")
        for dz in (-13, 0, 13):
            box(0, s * 110, z + dz, 10, 10, 12, "Bronze" if dz else "Iron", 1.8)
    for f in (-1, 1):
        box(f * 36, s * 122, 145, 20, 12, 290, "Granite", 2)
        box(f * 47, s * 122, 145, 4, 4, 286, "Bronze", 0.6)
box(0, 0, 284, 50, 238, 16, "Oak", 1)
box(0, 0, 0, 145, 238, 3, "Granite", 0.7)
for f in (-1, 1):
    for x in (47, 65):
        box(f * x, 0, 1.5, 3, 232, 1, "Bronze", 0.1)
    box(f * 26, 0, 283, 3, 232, 4, "Bronze", 0.5)
# A rising stone stair in the daylight beyond the point of passage.
for i in range(13):
    box(186 + i * 30, 0, 10 * i, 30, 288, 20 * (i + 1), "Granite", 1.2)
    box(186 + i * 30, 0, 20 * i + 11, 34, 288, 4, "Flagstone", 0.6)
for s in (-1, 1):
    for j in range(6):
        for i in range(3):
            box(175 + 150 * i, s * 165, 40 + 80 * j, 150, 43, 80, "Ashlar", 1.6, 355)
export("SunFrame")
