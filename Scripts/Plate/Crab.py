"""Flooded Lock. Articulated pieces in centimetres, +X forward, Z up."""

from math import cos, sin, tau, sqrt
from pathlib import Path
import sys
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import VaultCuts as cuts  # noqa: E402
from Plate.metalwork import Foundry  # noqa: E402
from Humans.textures import save_rgb, wrapped_noise  # noqa: E402


class SiltCrab(Foundry):
    def export(self, name):
        # sRGB paint chips are converted to linear by Blender. Keep the
        # vertex channels linear for the static importer, as on the hound.
        cuts.export(name, colors_type="LINEAR")
        self.meshes.append(name)


crab = SiltCrab(Path(sys.argv[-1]))
shell, dome = crab.shell, crab.dome
crab.metal("Brass", "ffca68", 0.67, 0.29, 1.2, 24, 0.055, 0.77)
crab.material("Amber", 0.22)
crab.slots["Amber"]["fill"] = 0.68
crab.material("Jet", 0.16)


def chitin():
    """Calcified specks and shallow pits on a wet shell, one 34 cm repeat."""
    v, u = np.indices((256, 256)) / 256
    noise = wrapped_noise(u, v, 813)
    silt = 0.12 * noise(5) + 0.09 * noise(18) + 0.035 * noise(155)
    bloom = np.clip(2.2 * noise(42) + 0.3 * noise(130) - 2.08, 0, 1)
    save_rgb(
        crab,
        "Mottle",
        [c + silt + m * bloom for c, m in ((0.77, 0.7), (0.86, 0.34), (0.9, 0.13))],
    )
    roughness = 0.31 + 0.42 * bloom + 0.32 * silt
    save_rgb(crab, "Pitting", [roughness] * 3)
    relief = 0.3 * bloom + 0.9 * silt
    x = np.roll(relief, 1, 1) - np.roll(relief, -1, 1)
    y = np.roll(relief, -1, 0) - np.roll(relief, 1, 0)
    k = 0.5 / np.sqrt(1 + x * x + y * y)
    save_rgb(crab, "ShellNormal", [0.5 + x * k, 0.5 + y * k, 0.5 + k])
    crab.material("Shell", "Pitting", texture="Mottle", normal="ShellNormal")
    crab.scales["Shell"] = 34
    crab.slots["Shell"]["fill"] = 0.031
    grain = 0.83 + noise(6, 96) * 0.088 + noise(125) * 0.03 + 0.45 * silt
    save_rgb(crab, "Striae", (grain, grain, grain))
    crab.material("Ivory", 0.46, texture="Striae")
    crab.slots["Ivory"]["fill"] = 0.046


chitin()
blue = "517f72"
green = "889762"
deep = "384e46"
red = "c66a43"
bone = "fed39c"


def tube(profile, tint, material="Shell", count=16):
    """Curved centreline advancing along X. Sections are (x, y, z, ry, rz, light)."""
    rows = [
        [
            (x, y + ry * cos(tau * i / count), z + rz * sin(tau * i / count))
            for i in range(count)
        ]
        for x, y, z, ry, rz, _ in profile
    ]
    crab.solid(rows, material, tint, [p[-1] for p in profile])


# Wrap a rolled brass rim around the apron. Both rear lobes flare outward.
def skirt(profile, material, tint):
    rows = []
    for r, z, _ in profile:
        row = []
        for j in range(72):
            a = tau * j / 72
            x, y = cos(a), sin(a)
            row.append(
                (
                    r * 55 * x,
                    r * 57 * y * (1 + 0.07 * x + 0.028 * cos(12 * a)),
                    z + 9 * x**4,
                )
            )
        rows.append(row)
    crab.solid(rows, material, tint, [p[-1] for p in profile])


skirt(
    [
        (0.7, -6, 0.45),
        (0.99, -5, 0.84),
        (1, 0, 1),
        (0.98, 7, 1),
        (0.84, 14, 0.85),
        (0.45, 22, 0.5),
    ],
    "Shell",
    deep,
)
skirt(
    [
        (0.95, -6, 0.5),
        (1.005, -5, 1.16),
        (1.022, -2, 1.1),
        (1.02, 0, 1),
        (0.98, 1.2, 0.72),
    ],
    "Brass",
    "fff0bf",
)
for i in range(20):
    a = tau * i / 20
    x, y = cos(a), sin(a)
    crab.rivet(
        (55.4 * x, 57.6 * y * (1 + 0.07 * x + 0.028 * cos(12 * a)), -2 + 9 * x**4), 1.3
    )

# Swept shields. A narrow bright lip overhangs a deep, dark seam.
for i, (centre, span, height) in enumerate(
    [(-34, 35, 20), (-17, 51, 26), (1, 57, 30), (20, 55, 30), (38, 39, 24)]
):
    rows = []
    profile = [
        (0, 0.9, 0.53),
        (3, 1, 0.76),
        (4.5, 1.02, 1.24),
        (6, 1, 1.06),
        (9, 0.88, 1),
        (11, 0.62, 0.92),
        (12, 0.18, 0.88),
    ]
    for h, r, _ in profile:
        row = []
        for j in range(48):
            a = tau * j / 48
            y = r * sin(a)
            row.append(
                (
                    centre + 14 * r * cos(a) - (5 + i * 2) * y * y,
                    y * span,
                    height + h - 12 - (height - 11) * y * y + 1.5 * cos(4 * a) * r,
                )
            )
        rows.append(row)
    crab.solid(
        rows,
        "Shell",
        [green, blue, "5a8466", blue, green][i],
        [p[-1] for p in profile],
    )

for side in (-1, 1):
    for i in range(4):
        x = 26 - 14 * i
        y = (52 - i) * side
        tube(
            [
                (x - 18, y + side * 15, 10, 0.4, 0.5, 1.32),
                (x - 7, y + side * 5, 10, 5, 5, 1.05),
                (x, y - side * 3, 12, 8, 8, 0.98),
                (x + 8, y - side * 8, 11, 4, 5, 0.54),
            ],
            green,
        )
        crab.rivet((x, y - side * 5, 19), 2.2)
    # Hooded stalks and dark corneas with narrow amber rings.
    y = side * 24
    shell(
        [
            (34, y, 10, 10, 10),
            (39, y, 22, 7.8, 8),
            (44, y, 30, 6, 6),
            (46, y, 34, 5, 5),
        ],
        "Shell",
        deep,
    )
    dome((46, y, 32), (7.4, 7.1, 7), "Shell", red, 24)
    dome((48, y, 34), (6.2, 6.2, 6.2), "Amber", "ff941d", 24)
    dome((50, y, 36), (5.2, 5.5, 5.2), "Jet", "131521", 24)
    dome((52, y - 1, 40), (1.25, 1, 1), "Ivory", "ffffec")
    tube(
        [
            (26, side * 10, 23, 5, 5, 0.62),
            (41, side * 12, 25, 5, 4, 1.05),
            (54, side * 9, 19, 2, 3, 1.2),
            (61, side * 6, 13, 0.4, 0.45, 1.22),
        ],
        green,
    )
crab.export("Carapace")

# Pleated central bellows remain in contact with the raised carapace.
shell(
    [
        (0, 0, -20, 26, 31),
        (0, 0, -14, 38, 42),
        (0, 0, -6, 45, 44),
        (0, 0, 11, 42, 38),
        (0, 0, 21, 31, 26),
        (0, 0, 24, 22, 12),
    ],
    "Shell",
    "532f34",
)
for z in (6, 10, 14, 18):
    shell(
        [
            (0, 0, z - 2, 37, 34),
            (0, 0, z, 44 - z * 0.25, 43 - z * 0.55),
            (0, 0, z + 1, 39 - z * 0.25, 38 - z * 0.55),
        ],
        "Shell",
        red,
    )
for side in (-1, 1):
    for j in range(8):
        x = 7 * j - 24.5
        y = 46 * sqrt(1 - (x / 44) ** 2)
        shell(
            [
                (x - 4, side * (y - 2), -13, 2, 2, 0.46),
                (x - 1, side * y, -7, 2.8, 4, 0.81),
                (x, side * y, 0, 2.85, 5, 1.1),
                (x + 3, side * (y - 2), 8, 2.8, 4, 0.88),
                (x + 5, side * (y - 5), 12, 1.1, 2, 0.45),
            ],
            "Amber",
            "ff8717",
            count=12,
        )
    for j in range(3):
        y = side * (5 + j * 7)
        tube(
            [
                (33, y, 2, 4, 4, 0.5),
                (42, y, -3, 5, 8, 0.89),
                (48, y, -4, 4, 6, 1.1),
                (50, 0.85 * y, -10, 2, 2, 1),
            ],
            red,
        )
crab.export("GillBed")

# Each leg link runs along +X. Distal ivory tips end at exactly 40 cm.
dome((0, 0, 0), (7, 6, 6), "Shell", red)
tube(
    [
        (2, 0, 0, 4, 5, 0.53),
        (9, 0, 0, 7, 6, 1.05),
        (23, 0, 1, 6, 6.6, 1),
        (35, 0, 0, 5, 5.8, 1.14),
        (38, 0, 0, 4, 3.8, 0.72),
    ],
    blue,
)
dome((40, 0, 0), (5, 5, 5), "Shell", red)
crab.export("Merus")
tube(
    [
        (0, 0, 0, 3, 3, 0.52),
        (4, 0, 0, 5, 5, 1.2),
        (11, 0, -1, 4.4, 5.3, 1),
        (23, 0, -1.5, 3.3, 3.5, 0.83),
        (29, 0, -1, 2.5, 3.4, 1.2),
    ],
    green,
)
tube(
    [
        (27, 0, -1, 2.6, 2.6, 0.57),
        (31, 0, -1, 2.4, 2.6, 0.98),
        (38, 0, -0.5, 1.1, 1.3, 0.75),
        (40, 0, 0, 0.42, 0.45, 0.43),
    ],
    bone,
    "Ivory",
)
crab.export("Dactyl")

# Each arm runs from a shoulder ball to the knuckle of the pincer.
dome((0, 0, 0), (10, 10, 9), "Shell", red)
tube(
    [
        (1, 0, 0, 6, 6, 0.5),
        (7, 0, 0, 10, 9, 1.1),
        (17, 0, 2, 9, 9, 1),
        (24, 0, 1, 8, 7, 0.65),
        (32, 0, 0, 7, 8, 1.05),
        (39, 0, 0, 7, 7, 0.87),
    ],
    blue,
)
tube(
    [
        (17, 0, 2, 9, 9, 0.6),
        (18, 0, 2, 10, 10, 1.1),
        (21, 0, 2, 10.2, 10, 1.12),
        (22, 0, 2, 8.7, 9, 0.86),
    ],
    "ffe3af",
    "Brass",
)
crab.export("Carpus")
dome((0, 0, 0), (9, 9, 9), "Shell", red)
tube(
    [
        (1, 0, 0, 7, 7, 0.5),
        (6, 0, 0, 12, 11, 0.9),
        (18, 1, 1, 15, 13, 1.15),
        (25, 4, 1, 13, 11, 1),
        (30, 9, 1, 7, 7, 0.7),
    ],
    blue,
)
tube(
    [
        (20, 10, 1, 7, 7, 0.72),
        (28, 13, 2, 7, 8, 0.95),
        (40, 15, 2, 5.8, 6.1, 1.12),
        (49, 13, 1, 3.9, 4, 1.1),
        (56, 7, 0, 0.7, 0.8, 0.91),
    ],
    bone,
    "Ivory",
)
for j in range(3):
    dome((33 + j * 6, 10, 1), (2.4, 3.5 - j * 0.45, 2.8), "Ivory", bone)
    dome((8 + j * 6, 2, 10 + j), (3.2, 3, 2.6), "Shell", green)
    dome((10 + j * 6, 0, -10 - j * 0.9), (2.8, 2.4, 2.2), "Shell", red)
crab.export("Pincer")
# Inner finger rotates about its own basal condyle.
dome((0, 0, 0), (8, 8, 8), "Shell", red)
tube(
    [
        (0, 0, 0, 6, 6, 0.56),
        (7, -1, 0, 7.5, 8.2, 1.02),
        (19, 1, 0, 5, 6, 1.1),
        (29, 5, 0, 3, 3.2, 1.13),
        (36, 12, 0, 0.55, 0.8, 0.87),
    ],
    bone,
    "Ivory",
)
for j in range(3):
    dome((10 + j * 6, 5 + j * 0.5, 0), (2.6, 3.2, 2.9), "Ivory", bone)
crab.export("Thumb")
crab.save()
