"""Wisp parts in centimetres. The petal hinge seats in the root collar, 19 cm below the heart."""

from math import cos, sin, tau
from pathlib import Path
import sys

from mathutils import Vector
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Humans.textures import save_rgb, wrapped_noise  # noqa: E402
from Plate.metalwork import Foundry  # noqa: E402

plant = Foundry(Path(sys.argv[-1]))


def husk():
    """Waxy bloom over flaking bark, with a split running down the grain."""
    v, u = np.indices((512, 512)) / 512
    noise = wrapped_noise(u, v, 314)
    grain = noise(82, 9) + 0.44 * noise(207, 20)
    splits = np.exp(-abs(noise(13, 4) + 0.12 * grain) * 8)
    bloom = np.maximum(0, noise(8) + 0.6 * noise(43) - 0.68)
    wax = 0.85 + 0.08 * grain - 0.37 * splits + 0.09 * bloom
    save_rgb(plant, "RindDye", (wax, wax + 0.05 * bloom, wax + 0.09 * bloom))
    relief = 0.27 * grain - 0.86 * splits + 0.11 * bloom
    dx = np.roll(relief, 1, 1) - np.roll(relief, -1, 1)
    dy = np.roll(relief, -1, 0) - np.roll(relief, 1, 0)
    k = 0.5 / np.sqrt(1 + dx**2 + dy**2)
    save_rgb(plant, "RindNormal", (0.5 + dx * k, 0.5 + dy * k, 0.5 + k))
    save_rgb(plant, "RindRoughness", (0.39 + 0.35 * splits + 0.18 * bloom,) * 3)
    plant.material("Rind", "RindRoughness", texture="RindDye", normal="RindNormal")
    plant.scales["Rind"] = 22
    plant.slots["Rind"]["fill"] = 0.026


husk()
plant.material("Sap", 0.25)
plant.slots["Sap"]["fill"] = 0.145
plant.material("Light", 0.26)
plant.slots["Light"]["fill"] = 0.59
bark, shell, gold, sap = "593931", "3d7974", "ffbc62", "57ebff"


def curl(knots, tint, material="Rind", *, width=1, sides=10):
    """Sweep a ridged oval along a Catmull-Rom spine. Carry the frame through tight turns."""
    points = [Vector(row) for row in knots]
    samples = []
    for i, b in enumerate(points[:-1]):
        a = points[max(i - 1, 0)]
        c = points[i + 1]
        d = points[min(i + 2, len(points) - 1)]
        for j in range(4):
            t = j / 4
            samples.append(
                b
                + 0.5
                * t
                * (c - a + t * (2 * a - 5 * b + 4 * c - d + t * (3 * (b - c) + d - a)))
            )
    samples.append(points[-1])
    rows = []
    across = Vector((0, 1, 0))
    for i, v in enumerate(samples):
        tangent = samples[min(i + 1, len(samples) - 1)].xyz - samples[max(0, i - 1)].xyz
        normal = across.cross(tangent).normalized()
        across = tangent.cross(normal).normalized()
        row = []
        for j in range(sides):
            angle = j * tau / sides
            r = max(0.09, v.w) * (1 + 0.11 * cos(4 * angle))
            row.append(v.xyz + r * (across * width * sin(angle) + normal * cos(angle)))
        rows.append(row)
    plant.solid(rows, material, tint)


# One scrolled sepal repeated around the cup. The two-tone raised vein follows
# the turn of the wood into the curled tip. Smaller leaflets branch at the heel.
curl(
    [
        (0, 0, 0, 4.2),
        (12, 0, 4, 5.6),
        (21, 0, 13, 4.2),
        (26, 1, 28, 3.3),
        (29, 3, 40, 3),
        (37, 6, 48, 2.6),
        (45, 7, 45, 2),
        (45, 7, 38, 1.6),
        (40, 6, 37, 1.3),
        (40, 6, 41, 0.35),
    ],
    bark,
    width=1.32,
)
curl(
    [
        (4, 0, 5, 3),
        (14, 0, 11, 3.4),
        (19, 0, 21, 2.4),
        (23, 0, 33, 1.9),
        (24, -1, 46, 1.3),
        (18, -4, 56, 0.14),
    ],
    shell,
    width=2.35,
)
curl(
    [
        (4, 0, -3, 2.4),
        (16, 0, 2, 2.6),
        (25, 0, 12, 2),
        (29, 1, 28, 1.6),
        (32, 3, 40, 1.4),
        (38, 6, 46, 1.1),
        (44, 7, 44, 0.9),
        (44, 7, 39, 0.6),
        (41, 6, 38, 0.18),
    ],
    gold,
)
curl(
    [
        (13, 0, 9, 2),
        (17, 0, 19, 1.6),
        (21, 0, 33, 1.1),
        (23, -1, 46, 0.6),
        (18, -4, 56, 0.12),
    ],
    sap,
    "Sap",
)
curl(
    [(12, 0, 4, 2.6), (25, -3, 6, 2.8), (36, -8, 13, 1.7), (39, -10, 25, 0.2)],
    shell,
    width=2,
)
curl([(18, -2, 4, 1.6), (26, -3, 4, 1.2), (36, -8, 12, 0.9), (39, -10, 25, 0.16)], gold)
for z, x, r in [(14, 26, 1.8), (19, 27.6, 1.4), (24, 28.9, 1.1)]:
    plant.dome((x, 0, z), (r, r, 1.3 * r), "Sap", sap)
plant.dome((40, 6, 41), (1.75, 1.8, 2.1), "Sap", "ffb351")
plant.export("Sepal")

# Tapering aerial roots meet the five pivots within the bowl.
plant.shell(
    [
        (0, 0, -30, 3, 3),
        (0, 0, -26, 9, 9),
        (0, 0, -21, 12, 12),
        (0, 0, -15, 11, 11),
        (0, 0, -12, 8, 8),
    ],
    "Rind",
    bark,
)
for j in range(5):

    def stem(radius, angle, z, size):
        a = tau * j / 5 + angle
        return (radius * cos(a), radius * sin(a), z, size)

    curl(
        [
            stem(5, 0, -16, 4.2),
            stem(10, 0.24, -22, 3.6),
            stem(9, 0.7, -31, 2.7),
            stem(5, 1.7, -38, 1.9),
            stem(9, 2.8, -45, 1.4),
            stem(15, 3.2, -53 + j * 1.5, 0.7),
            stem(15, 3.6, -61 + j * 2.1, 0.15),
        ],
        gold if j % 2 else shell,
    )
    curl(
        [
            stem(8, 0.25, -23, 2.5),
            stem(17, 0.1, -27, 2.1),
            stem(23, -0.15, -23, 1.25),
            stem(25, -0.3, -17, 0.12),
        ],
        gold,
        width=1.4,
    )
plant.export("Root")

# Rib the heart with luminous sap. Turn the longer blue seed along local +Z in flight.
for name, width, tint, stripe in [
    ("Heart", 16, "2099af", "2bffff"),
    ("Seed", 10, "0215b8", "2194ff"),
]:
    plant.shell(
        [
            (0, 0, z, r * width, r * width, light)
            for z, r, light in [
                (-18, 0.2, 0.6),
                (-12, 0.65, 0.8),
                (-5, 0.94, 1),
                (2, 1, 1.18),
                (8, 0.9, 1.25),
                (14, 0.56, 1.18),
                (17, 0.12, 1.14),
            ]
        ],
        "Sap",
        tint,
    )
    for j in range(6):

        def rib(radius, angle, z, size):
            a = tau * j / 6 + angle
            return (radius * width * cos(a), radius * width * sin(a), z, size)

        curl(
            [
                rib(0.11, -0.72, -17, 1.1),
                rib(0.69, -0.55, -12, 1.6),
                rib(0.97, -0.14, -5, 1.9),
                rib(1, 0.2, 2, 2.1),
                rib(0.87, 0.54, 8, 1.9),
                rib(0.55, 0.88, 14, 2),
                rib(0.04, 1.21, 17, 1.2),
            ],
            stripe,
            "Light",
        )
        if name == "Seed":
            curl(
                [
                    rib(0.94, 0, -3, 1.8),
                    rib(1.18, -0.27, -11, 1.6),
                    rib(0.87, -0.85, -23, 0.92),
                    rib(0.23, -1.28, -40, 0.18),
                ],
                "136cff",
                "Sap",
            )
    plant.export(name)
plant.save()
