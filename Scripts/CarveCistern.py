"""Carve the bell cistern kit in Blender from the project root, in centimetres."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, lozenge, prism, ring, solid, parts  # noqa: E402

QUAD = [
    (0, 1, 2, 3),
    (4, 7, 6, 5),
    (0, 4, 5, 1),
    (1, 5, 6, 2),
    (2, 6, 7, 3),
    (3, 7, 4, 0),
]


def polar(radius, angle, z):
    radians = math.radians(angle)
    return (radius * math.cos(radians), radius * math.sin(radians), z)


def voussoir(inner, outer, start, end, low, high, thick, material, bevel=1):
    # The two elevations follow the slope from inner to outer radius.
    face = [
        (inner, start, low),
        (outer, start, high),
        (outer, end, high),
        (inner, end, low),
    ]
    solid(
        [polar(r, a, z + dz) for dz in (0, thick) for r, a, z in face],
        QUAD,
        material,
        bevel,
        260,
    )


# One twelfth of the drum. Joints in the dome run across neighboring radial courses.
for index in range(8):
    r0 = 30 + 125 * index
    r1 = r0 + 125

    def soffit(r):
        return 800 - 285 * (r / 1030) ** 1.8

    for start in range(-15, 15, 6):
        voussoir(r0, r1, start, start + 6, soffit(r0), soffit(r1), 36, "Ashlar", 0.75)
    for width, drop, stone in (
        (40, 3, "Granite"),
        (21, 14, "Granite"),
        (7, 22, "Granite"),
    ):
        verts = [
            (r, side * width / 2, soffit(r) - drop + dz)
            for dz in (0, 35)
            for r, side in ((r0, -1), (r1, -1), (r1, 1), (r0, 1))
        ]
        solid(verts, QUAD, stone, 1.4, 240)

# Walkway, bath coping and submerged courses. A continuous bed closes the joints.
for start in range(-15, 15, 5):
    voussoir(110, 1038, start, start + 5, -100, -100, 21, "Moss", 0)
    for inner, outer, z, stone in (
        (110, 270, -78, "Moss"),
        (270, 530, -78, "Moss"),
        (530, 707, -78, "Moss"),
        (707, 751, -53, "Granite"),
        (751, 792, -26, "Granite"),
        (792, 830, 0, "Granite"),
        (830, 942, 0, "Flagstone"),
        (942, 1038, 0, "Flagstone"),
    ):
        voussoir(inner, outer, start, start + 5, -101, -101, 101 + z, stone, 0.8)
    voussoir(813, 817, start, start + 5, 0, 0, 0.5, "Bronze", 0.1)

# An open, moulded arcade with recessed spandrels. Separate rear masonry closes blind bays.
for sign in (-1, 1):
    for z, height, width, depth in (
        (17, 34, 95, 86),
        (43, 18, 82, 74),
        (133, 162, 64, 59),
        (222, 16, 77, 77),
        (239, 18, 91, 88),
    ):
        box(974, sign * 218, z, depth, width, height, "Granite", 2)
    for y in (194, 235):
        box(941, sign * y, 137, 14, 12, 150, "Granite", 3)
    for row in range(5):
        box(992, sign * 249, 26 + 52 * row, 60, 33, 52, "Ashlar", 1.3)
    for i in range(6):
        t0, t1 = (math.pi / 2 * a / 6 for a in (i, i + 1))
        y0, y1 = (sign * 211 * math.cos(t) for t in (t0, t1))
        z0, z1 = (244 + 211 * math.sin(t) for t in (t0, t1))
        prism(989, 53, [(y0, z0), (y1, z1), (y1, 550), (y0, 550)], "Ashlar", 0.6)
    box(991, sign * 239, 393, 55, 55, 301, "Ashlar", 1)
ring(971, 244, 174, 43, 75, 17, "Granite", False, 1.6)
ring(947, 244, 187, 10, 38, 17, "Granite", False, 1.0)
ring(955, 244, 215, 10, 48, 17, "Granite", False, 1.0)
prism(930, 27, [(-18, 411), (18, 411), (25, 479), (-25, 479)], "Granite", 2)
lozenge(915, 0, 446, 9, 16, 4, "Bronze")
for z, height, d in ((475, 16, 81), (492, 17, 95), (511, 21, 106)):
    box(981, 0, z, d, 519, height, "Granite", 1.4)
export("DrumBay")

for row in range(9):
    cuts = [-274, -129, 32, 164, 274] if row % 2 else [-274, -199, -45, 83, 227, 274]
    for a, b in zip(cuts, cuts[1:]):
        box(
            1022,
            (a + b) / 2,
            29 + 58 * row,
            45,
            b - a,
            58,
            "Moss" if row < 3 else "Ashlar",
            1.3,
            310,
        )
# Recessed drainage inlet and iron bars at the base of each wall.
prism(
    997, 8, [(-66, 6), (66, 6), (66, 72), (38, 108), (-38, 108), (-66, 72)], "Iron", 1
)
for y in range(-52, 53, 13):
    box(990, y, 45, 9, 4, 76 if abs(y) > 40 else 94, "Granite", 1)
export("BlindWall")

# A half causeway is reused at the three spokes. Joints follow an alternating running bond.
box(472, 0, -43, 644, 212, 83, "Moss", 0)
for side in (-1, 1):
    for i in range(7):
        x = 196 + i * 92
        box(x, side * 94, -39, 92, 23, 78, "Granite", 1.2)
        box(x, side * 124, -53, 92, 37, 54, "Granite", 1)
        box(x, side * 163, -66, 92, 41, 28, "Granite", 1)
    for i in range(6):
        box(204 + i * 106, side * 80, -1.5, 103, 4, 3, "Bronze", 0.4)
for row in range(3):
    cuts = [150] + list(range(210 if row % 2 else 262, 794, 112)) + [794]
    for a, b in zip(cuts, cuts[1:]):
        box((a + b) / 2, (row - 1) * 54, -8, b - a, 54, 16, "Flagstone", 1, 270)
export("Causeway")


def lathe(profile, material, sides=72):
    verts = []
    for r, z in profile:
        for i in range(sides):
            t = math.tau * i / sides
            verts.append((r * math.cos(t), r * math.sin(t), z))
    faces = [
        (
            row * sides + i,
            row * sides + (i + 1) % sides,
            (row + 1) * sides + (i + 1) % sides,
            (row + 1) * sides + i,
        )
        for row in range(len(profile) - 1)
        for i in range(sides)
    ]
    solid(verts, faces, material, 0)
    if material in ("Iron", "Bronze"):
        for polygon in parts[-1].data.polygons:
            polygon.use_smooth = True


# The mouth turns up inside to a hollow waist. Bands cast small highlights from both approaches.
lathe(
    [
        (2, 418),
        (42, 418),
        (54, 412),
        (59, 402),
        (62, 382),
        (65, 356),
        (73, 332),
        (85, 310),
        (101, 292),
        (119, 280),
        (125, 275),
        (126, 268),
        (121, 263),
        (112, 263),
        (105, 273),
        (87, 288),
        (66, 318),
        (54, 351),
        (48, 382),
        (2, 391),
    ],
    "Bronze",
)
for r, z in ((56, 404), (62, 386), (65, 367), (68, 352), (113, 278), (121, 271)):
    lathe([(r - 1, z - 2), (r + 2, z - 1), (r + 2, z + 1), (r - 1, z + 2)], "Bronze")
for i in range(18):
    # Lozenge frieze following the slope of the sound bow.
    t = 360 * i / 18
    solid(
        [
            polar(r, a + t, z)
            for r, a, z in (
                (76, 0, 331),
                (84, -3, 318),
                (98, 0, 300),
                (84, 3, 318),
                (89, 0, 317),
            )
        ],
        [(0, 1, 4), (1, 2, 4), (2, 3, 4), (3, 0, 4)],
        "Bronze",
        0.15,
    )
lathe(
    [
        (4, 407),
        (5, 388),
        (5, 284),
        (14, 270),
        (17, 258),
        (13, 247),
        (7, 243),
        (6, 226),
        (2, 224),
    ],
    "Iron",
    32,
)


# Two crown loops and alternating forged chain links in perpendicular planes.
def link(x, y, z, rx, rz, tube, axis):
    verts = []
    for i in range(28):
        a = math.tau * i / 28
        for j in range(8):
            b = math.tau * j / 8
            u = (rx + tube * math.cos(b)) * math.cos(a)
            v = tube * math.sin(b)
            verts.append(
                (
                    x + (v if axis else u),
                    y + (u if axis else v),
                    z + (rz + tube * math.cos(b)) * math.sin(a),
                )
            )
    solid(
        verts,
        [
            (
                i * 8 + j,
                ((i + 1) % 28) * 8 + j,
                ((i + 1) % 28) * 8 + (j + 1) % 8,
                i * 8 + (j + 1) % 8,
            )
            for i in range(28)
            for j in range(8)
        ],
        "Iron",
        0,
    )


for x in (-17, 17):
    link(x, 0, 425, 14, 22, 5, 0)
box(0, 0, 444, 97, 28, 24, "Oak", 3)
for i in range(10):
    link(0, 0, 465 + 34 * i, 10, 22, 4, i % 2)
box(0, 0, 786, 196, 42, 35, "Oak", 3)
for x in (-77, 77):
    box(x, 0, 786, 10, 46, 40, "Iron", 1)
export("FoundersBell")

# A votive lectern holds the weapon on the entrance rim.
for z, h, w, d in (
    (6, 12, 88, 59),
    (19, 14, 75, 47),
    (44, 42, 62, 36),
    (67, 8, 76, 47),
    (74, 7, 86, 56),
):
    box(0, 0, z, w, d, h, "Granite", 2)
for face in (-1, 1):
    lozenge(face * 32, 0, 44, 8, 14, 4, "Bronze")
export("BladeRest")

# Central crossing has its own seal and covers the seams between the three spokes.
box(0, 0, -9, 20, 20, 18, "Granite", 0)
lathe([(2, -81), (192, -81), (192, -4), (184, 0), (2, 0)], "Flagstone")
for r in (112, 148):
    lathe([(r - 2, -0.5), (r - 2, 0.4), (r + 2, 0.4), (r + 2, -0.5)], "Bronze")
for i in range(16):
    t = 360 * i / 16
    solid(
        [
            polar(r, t + a, z)
            for z in (-0.5, 0.55)
            for r, a in ((26, 0), (62, -6), (101, 0), (62, 6))
        ],
        QUAD,
        "Granite",
        0.2,
    )
box(0, 0, 811, 62, 62, 36, "Granite", 2)
lathe([(2, 787), (37, 787), (44, 791), (44, 799), (37, 804), (2, 804)], "Granite")
export("Crossing")

# Still water lies 10 cm above the basin paving; the steps remain dry.
vertices = [polar(709, 5 * i, -68) for i in range(72)]
solid(vertices, [list(range(72))], "Iron", 0)
export("BasinWater")
