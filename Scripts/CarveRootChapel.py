"""The apse's exposed root fan, floating calyx and ascending glass call. Units in cm."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
import sys
import wave

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import export, materials, solid  # noqa: E402

materials["Ivory"] = bpy.data.materials.new("Ivory")


def root(knots, material="Ivory", sides=9):
    """Interpolate both the centreline and the taper, with shallow longitudinal ridges."""
    rows = [Vector(row) for row in knots]
    samples = []
    for i, b in enumerate(rows[:-1]):
        a, c, d = rows[max(0, i - 1)], rows[i + 1], rows[min(i + 2, len(rows) - 1)]
        for n in range(5):
            t = n / 5
            samples.append(
                (
                    2 * b
                    + (-a + c) * t
                    + (2 * a - 5 * b + 4 * c - d) * t**2
                    + (-a + 3 * b - 3 * c + d) * t**3
                )
                / 2
            )
    samples.append(rows[-1])
    vertices = []
    faces = [list(range(sides))]
    for j, v in enumerate(samples):
        tangent = (
            samples[min(j + 1, len(samples) - 1)].xyz - samples[max(0, j - 1)].xyz
        ).normalized()
        u = tangent.cross(Vector((1, 0, 0))).normalized()
        w = tangent.cross(u)
        for n in range(sides):
            angle = tau * n / sides
            radius = max(v.w, 0.17) * (1 + 0.12 * cos(3 * angle + j / 14))
            vertices.append(tuple(v.xyz + radius * (u * cos(angle) + w * sin(angle))))
            if j:
                a = (j - 1) * sides + n
                b = (j - 1) * sides + (n + 1) % sides
                faces.append([a, b, b + sides, a + sides])
    faces.append(list(range(len(vertices) - sides, len(vertices))))
    solid(vertices, faces, material, 0, 72)


# Roots descend from a split in the vault, fork around the tablet and thread across the floor.
for limb in range(-3, 4):
    bend = (-24 - 6 * cos(limb), 33 + 40 * limb, 177 - 12 * abs(limb))
    heel = (-51 - 9 * cos(limb), 19 + 76 * limb, 55 - 4 * limb)
    tip = (-125 - 18 * limb, 5 + 85 * limb, 2 - 7 * max(0, limb))
    root(
        [
            (15, 112 + 14 * limb, 379, 10 + limb / 2),
            (3 + 8 * sin(limb), 96 + 22 * limb, 290, 12),
            (*bend, 9),
            (*heel, 5.3),
            (*tip, 0.28),
        ]
    )
    for side in (-1, 1):
        x, y, z = bend
        root(
            [
                (*bend, 5),
                (x - 4, y + side * 25, z - 32, 3.8),
                (x - 18, y + side * 52, z - 59, 2.8),
                (x - 35, y + side * 69, z - 112, 0.22),
            ]
        )
        x, y, z = heel
        root(
            [
                (*heel, 3.4),
                (x - 13, y + side * 22, z - 18, 2.1),
                (x - 32, y + side * 45, z - 32, 0.22),
            ]
        )
export("ApseRoots")

# Five hooked sepals cradle a luminous seed. Each bears a curling filament and a forked tip.
for lobe in range(5):
    theta = tau * lobe / 5

    def spiral(r, twist, z, width):
        return (r * cos(theta + twist), r * sin(theta + twist), z, width)

    # A folded bract grows against each woody stem. Its central keel catches
    # the seedlight while the gaps between neighbouring blades expose the heart.
    blade = []
    veins = []
    for radius, twist, z, spread in [
        (8, -0.42, -18, 0.03),
        (17, -0.12, -8, 0.29),
        (22, 0.12, 5, 0.38),
        (26, 0.27, 16, 0.30),
        (27, 0.40, 25, 0.17),
        (23, 0.54, 34 + lobe, 0.012),
    ]:
        row = [
            spiral(radius - 2, twist - spread, z, 0)[:3],
            spiral(radius + 1.4, twist, z + 0.5, 0)[:3],
            spiral(radius - 2, twist + spread, z, 0)[:3],
            spiral(radius - 3, twist, z - 0.4, 0)[:3],
        ]
        blade.extend(row)
        veins.append((*row[1], 0.55))
    faces = [[0, 1, 2, 3], [20, 21, 22, 23]]
    for start in range(0, len(blade) - 4, 4):
        for j in range(4):
            a, b = start + j, start + (j + 1) % 4
            faces.append([a, b, b + 4, a + 4])
    solid(blade, faces, "Ivory", 0, 48)
    root(veins)
    for side in (-1, 1):
        root(
            [
                spiral(22.8, 0.12, 5, 0.7),
                spiral(25.1, 0.2 + side * 0.13, 12, 0.55),
                spiral(24.5, 0.3 + side * 0.25, 17, 0.19),
            ]
        )
    root(
        [
            spiral(5, -0.5, -20, 5.4),
            spiral(15, -0.1, -9, 6.2),
            spiral(20, 0.18, 12, 4.6),
            spiral(25, 0.28, 27, 2.9),
            spiral(21, 0.55, 36 + lobe, 0.22),
        ]
    )
    root(
        [
            spiral(18, 0.15, 8, 2.7),
            spiral(25, -0.14, 15, 1.9),
            spiral(29, -0.35, 20, 0.22),
        ]
    )
    root(
        [
            spiral(11, -0.2, -13, 3.0),
            spiral(12, -0.8, -25, 2.1),
            spiral(7, -1.25, -37, 1.2),
            spiral(9, -1.78, -48 - 1.5 * lobe, 0.19),
        ]
    )
export("WispCalyx")

samples = array("h")
for i in range(57330):
    t = i / 44100
    phase = tau * (380 * t + 185 * t * t)
    voice = sin(phase) + 0.28 * sin(phase * 2.012) + 0.17 * sin(phase * 3.08)
    swell = sin(t / 1.3 * tau / 2) ** 1.7
    samples.append(
        round(
            12600 * voice * swell * (0.85 + 0.15 * cos(31 * t))
            + 850 * sin(9000 * t) * exp(-14 * t)
        )
    )
with wave.open(str(Path.cwd() / "Saved" / "RootCall.wav"), "wb") as output:
    output.setparams((1, 2, 44100, 0, "NONE", ""))
    output.writeframes(samples.tobytes())
