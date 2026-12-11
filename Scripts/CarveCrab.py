"""Silt Crab, lock machinery, wreck planking and Tor's tarred hat, in centimetres."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import sys
import wave

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import export, materials, solid  # noqa: E402

for name in ("Ivory", "Amber", "CastBronze"):
    materials[name] = bpy.data.materials.new(name)


def rings(rows, material):
    n = len(rows[0])
    faces = [list(range(n)), list(range(n * (len(rows) - 1), n * len(rows)))]
    for j in range(len(rows) - 1):
        for i in range(n):
            a, b = j * n + i, j * n + (i + 1) % n
            faces.append([a, b, b + n, a + n])
    solid([v for row in rows for v in row], faces, material, 0.12, 60)


def plate(rows, material, teeth=0, n=24):
    outline = []
    for x, y, z, rx, ry in rows:
        rim = []
        for i in range(n):
            t = tau * i / n
            scallop = 1 + teeth * (i % 2)
            rim.append((x + rx * cos(t), y + ry * sin(t) * scallop, z))
        outline.append(rim)
    rings(outline, material)


def limb(rows, material):
    outline = []
    for i, (x, y, z, height, width) in enumerate(rows):
        a = Vector(rows[max(0, i - 1)][:3])
        b = Vector(rows[min(len(rows) - 1, i + 1)][:3])
        tangent = (b - a).normalized()
        cross = tangent.cross(Vector((0, 0, 1))).normalized()
        up = cross.cross(tangent)
        origin = Vector((x, y, z))
        outline.append(
            [
                tuple(
                    origin
                    + width * cos(j * tau / 10) * cross
                    + height * sin(j * tau / 10) * up
                )
                for j in range(10)
            ]
        )
    rings(outline, material)


# Scalloped blue-green shell with a gilt leading edge and a pair of eye stalks.
plate([(-1, 0, 5, 42, 47), (3, 0, 10, 54, 57), (5, 0, 15, 52, 56)], "Bronze", 0.08)
plate(
    [(4, 0, 12, 55, 57), (1, 0, 20, 48, 55), (-2, 0, 29, 31, 35), (-1, 0, 33, 4, 8)],
    "CastBronze",
    0.13,
)
for side in (-1, 1):
    for j in range(3):
        limb(
            [
                (18 - j * 10, side * 14, 29, 1, 2),
                (10 - j * 10, side * 31, 26, 2, 3),
                (-2 - j * 10, side * 48, 21, 1, 1),
            ],
            "Bronze",
        )
    limb([(31, side * 18, 13, 5, 5), (40, side * 22, 27, 3, 4)], "Iron")
    plate(
        [
            (40, side * 22, 23, 3, 3),
            (42, side * 22, 28, 6, 6),
            (43, side * 22, 32, 3, 3),
        ],
        "Amber",
    )
export("Carapace")

# The plated abdomen and ochre gills show beneath the lifted shell.
plate([(0, 0, -18, 26, 35), (0, 0, -10, 40, 48), (0, 0, 9, 44, 50)], "Hide")
for side in (-1, 1):
    for j in range(6):
        x = -27 + j * 10
        y = side * (34 + 7 * sin(j * tau / 10))
        limb(
            [
                (x, y, -11, 2, 2),
                (x + 5, y + 7 * side, -2, 6, 4),
                (x + 7, y + 5 * side, 10, 4, 2),
            ],
            "Amber",
        )
    for j in range(4):
        x = 23 - j * 17
        tip = x + 16 - j * 12
        limb(
            [
                (x, 35 * side, -7, 6, 6),
                (x + 7, (53 + j) * side, -1, 6, 7),
                (tip, (69 + j) * side, 2, 4, 5),
                (tip - 6, (83 - j) * side, -29, 2, 2),
                (tip - 9, (86 - j) * side, -42, 0.5, 0.5),
            ],
            "CastBronze",
        )
export("GillBed")

# Two tapered fingers leave a broad gap that reads in silhouette.
limb(
    [
        (0, 0, 0, 8, 8),
        (9, 13, 3, 10, 10),
        (16, 27, 10, 9, 10),
        (31, 32, 12, 13, 15),
        (47, 30, 13, 12, 13),
    ],
    "CastBronze",
)
limb(
    [
        (38, 36, 13, 10, 8),
        (54, 39, 18, 8, 8),
        (68, 37, 17, 5, 4),
        (77, 29, 12, 0.6, 0.6),
    ],
    "Ivory",
)
limb(
    [(43, 26, 10, 9, 8), (59, 22, 7, 6, 7), (74, 22, 8, 4, 4), (80, 25, 10, 0.6, 0.6)],
    "Ivory",
)
export("Pincer")

# Tarred, broad-brimmed storm hat. The long skirt hangs down behind the hood.
plate([(-4, 0, -2, 27, 24), (1, 0, 2, 26, 23), (2, 0, 4, 17, 17)], "Hide")
plate([(2, 0, 3, 17, 16), (2, 0, 13, 15, 14), (2, 0, 18, 9, 9)], "Oak")
plate([(2, 0, 4, 17, 16), (2, 0, 6, 17, 16)], "Bronze")
export("StormHat")

# Curved lapstrake planks with snapped ends. Each section follows the ferry's narrowing bow.
for side in (-1, 1):
    for j in range(11):
        y = -460 + j * 84
        next_y = y + 83
        for course in range(2 if j in (2, 3, 7) else 3):
            height = 7 + 16 * course
            ends = []
            for station in (y, next_y):
                beam = 177 - 0.00065 * station**2 + 7 * course
                sheer = height + 0.00009 * station**2
                ends.append(
                    [
                        (side * (beam + thickness), station, sheer + h)
                        for thickness, h in ((0, 0), (7, 0), (12, 16), (5, 16))
                    ]
                )
            rings(ends, "Oak")
# The fractured mast has fallen against the hull, with the head of its sail caught on the yard.
limb(
    [
        (-100, -120, 1, 11, 11),
        (-119, -89, 112, 10, 10),
        (-147, -58, 238, 7, 7),
        (-149, -50, 247, 2, 3),
    ],
    "Oak",
)
limb([(-180, -225, 165, 4, 5), (-136, -70, 190, 6, 6), (-95, 70, 217, 3, 4)], "Oak")
for j in range(12):
    t = j / 11
    sail_y = -220 + 282 * t
    sail_x = -179 + 83 * t
    z = 164 + 51 * t
    hem = -16 if j in (3, 5, 10) else 0
    rows = []
    for u in (0.0, 1.0):
        rows.append(
            [
                (sail_x + u * 7 + dx, sail_y + u * 24 + dy, z + u * 4.4 + dz)
                for dx, dy, dz in (
                    (0, 0, 0),
                    (-1, 1, -1),
                    (-15, 10, -53 + hem),
                    (-13, 10, -53 + hem),
                )
            ]
        )
    rings(rows, "Hide")
for side in (-1, 1):
    limb(
        [
            (-146, -58, 238, 1.4, 1.4),
            (-124 + side * 16, 12, 142, 1.4, 1.4),
            (-118 + side * 50, 92, 34, 1.5, 1.5),
        ],
        "Hide",
    )
export("WreckStrakes")

# Drum and toothed wheels in the lock headgear with wooden spokes and iron hubs.
for x in (-45, 45):
    plate([(0, 0, x - 4, 54, 54), (0, 0, x + 4, 54, 54)], "Iron", n=32)
    for j in range(20):
        t = tau * j / 20
        limb(
            [(51 * cos(t), 51 * sin(t), x, 4, 6), (63 * cos(t), 63 * sin(t), x, 4, 4)],
            "Bronze",
        )
plate([(0, 0, -58, 13, 13), (0, 0, 58, 13, 13)], "Bronze")
plate([(0, 0, -38, 31, 31), (0, 0, 38, 31, 31)], "Oak")
for x in range(-35, 39, 9):
    plate([(0, 0, x, 33, 33), (0, 0, x + 3, 33, 33)], "Iron")
export("LockWindlass")

# A double shell knock, followed by the pincer closing on grit.
rng = Random(491)
rate = 44100
for name, pulses in (
    ("ShellKnock", ((0, 0.08, 640), (0.16, 0.11, 470))),
    ("ClawSnap", ((0, 0.13, 162), (0.035, 0.07, 910))),
):
    samples = array("h")
    for i in range(round(rate * 0.55)):
        t = i / rate
        value = 0.0
        for start, decay, hz in pulses:
            dt = t - start
            if dt >= 0:
                value += exp(-dt * 5 / decay) * (
                    0.45 * sin(tau * hz * dt)
                    + 0.35 * rng.uniform(-1, 1)
                    + 0.2 * sin(tau * hz * 2.68 * dt)
                )
        samples.append(round(23900 * max(-1.0, min(1.0, value))))
    with wave.open(str(Path.cwd() / "Saved" / (name + ".wav")), "wb") as out:
        out.setparams((1, 2, rate, 0, "NONE", ""))
        out.writeframes(samples.tobytes())
