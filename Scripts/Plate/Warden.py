"""The cast mourner. Rigid parts in cm, pivoted as in VaultBellWarden.cpp."""

from math import cos, sin, tau
from pathlib import Path
import sys

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Humans.textures import load, save_rgb, wrapped_noise  # noqa: E402
from Plate.metalwork import Foundry  # noqa: E402

shop = Foundry(Path(sys.argv[-1]))
shop.metal("Brass", "ffde94", 0.57, 0.25, 0.84, 31, 0.027)
shop.metal("Bronze", "ffae69", 0.94, 0.36, 1.4, 59, 0.022, 0.72)
shop.metal("Oxide", "9dbbaa", 1, 0.58, 1.34, 41, 0.014, 0.38)
shop.material("Coal", 0.54, 0.42)
shop.slots["Coal"]["fill"] = 0.007
shop.material("Vigil", 0.3)
shop.slots["Vigil"]["fill"] = 0.83


def weather():
    # Rain tracks pool into blue-green crust. Keep the burnished edges clean.
    dye = load(shop.output, "BronzeDye")[:, :, :3]
    rough = load(shop.output, "BronzeRoughness")[:, :, 0]
    v, u = np.indices(rough.shape) / len(rough)
    noise = wrapped_noise(u, v, 115)
    stain = np.clip(
        (noise(7) + noise(37, 8) * 0.46 + noise(149) * 0.38 - 0.63) * 1.7, 0, 1
    )
    dye = dye + (np.array([0.35, 0.56, 0.49]) - dye) * stain[:, :, None]
    rough += stain * 0.29
    save_rgb(shop, "BronzeDye", dye.transpose(2, 0, 1))
    save_rgb(shop, "BronzeRoughness", (rough,) * 3)


weather()
shell, lame, dome = shop.shell, shop.lame, shop.dome
bronze, gilt, patina = "fff5e5", "fff4ca", "c1ebdc"
dark = "594334"


def band(z, rx, ry, width=2.6, material="Brass", tint=gilt, drop=0):
    shell(
        [
            (0, 0, z + t * width, rx + bevel, ry + bevel, light)
            for t, bevel, light in [
                (-0.5, -1, 0.66),
                (-0.32, 0, 1),
                (0.26, 0, 1.15),
                (0.5, -1, 1),
            ]
        ],
        material,
        tint,
        drop=drop,
        count=48,
    )


def studs(z, rx, ry, size, count, drop=0):
    for i in range(count):
        a = i * tau / count
        shop.rivet((rx * cos(a), ry * sin(a), z - drop * max(0, cos(a)) ** 4), size)


# The monument has no stride. Split sabatons take the load under the mouth
# of a fixed outer bell. A smaller drum rides inside it on the downstroke.
for side in (-1, 1):
    y = 25 * side
    shell(
        [(7, y, 0, 27, 17), (7, y, 4, 28, 18), (7, y, 10, 27, 17), (0, y, 17, 19, 16)],
        "Coal",
        dark,
    )
    for i in range(3):
        lame(
            (14 - i * 7, y, 5 + i * 4), (21 - i, 17), 10, material="Bronze", tint=bronze
        )
    shell(
        [
            (0, y, 14, 14, 14),
            (0, y, 21, 17, 16),
            (0, y, 31, 14, 13),
            (0, y, 47, 19, 18),
            (0, y, 71, 17, 16),
        ],
        "Oxide",
        patina,
    )
    for i in range(2):
        lame(
            (4, y, 29 + i * 8),
            (17 + i, 16 + i),
            14,
            drop=7,
            material="Bronze",
            tint=bronze,
        )
    dome((18, y, 39), (6, 10, 12), "Brass", gilt)
    shop.rivet((24, y, 39), 3, "Oxide")

shell(
    [
        (0, 0, 51, 39, 48, 0.43),
        (0, 0, 55, 44, 54),
        (0, 0, 60, 42, 52),
        (0, 0, 69, 37, 47),
        (0, 0, 80, 33, 41),
        (0, 0, 85, 31, 39),
        (0, 0, 90, 27, 34),
    ],
    "Bronze",
    bronze,
    count=72,
    flutes=0.037,
)
band(54, 46, 56, 4)
band(60, 44, 54, 2)
band(81, 35, 44, 6, "Oxide", patina)
studs(81, 35, 44, 1.85, 20)
for i in range(12):
    a = i * tau / 12
    shell(
        [
            (r * cos(a), (r + 10) * sin(a), z, w, w)
            for z, r, w in [(60, 42, 1.6), (64, 41, 3.2), (71, 37, 2.1), (79, 34, 1.1)]
        ],
        "Brass",
        gilt,
        count=12,
    )
shop.export("Pedestal")

# Waist pivot at 86. Broad ribs frame a dial of twelve passenger studs.
shell(
    [
        (0, 0, -22, 24, 29),
        (0, 0, -7, 26, 31),
        (0, 0, 15, 27, 34),
        (0, 0, 55, 33, 39),
        (0, 0, 74, 20, 24),
        (0, 0, 94, 17, 18),
    ],
    "Coal",
    dark,
)
for i in range(3):
    lame((0, 0, -2 + 6 * i), (31 + i, 39 + i), 9, material="Oxide", tint=patina)
shell(
    [
        (0, 0, 13, 31, 40),
        (0, 0, 20, 32, 42),
        (0, 0, 33, 36, 46),
        (0, 0, 51, 40, 50),
        (0, 0, 65, 37, 47),
        (0, 0, 75, 34, 44),
        (0, 0, 84, 22, 28),
    ],
    "Bronze",
    bronze,
    count=72,
    flutes=0.014,
)
band(15, 34, 43, 3)
for side in (-1, 1):
    for i in range(3):
        a = 0.51 + i * 0.33
        shell(
            [
                (r * cos(a), side * (r + 10) * sin(a), z, w, w)
                for z, r, w in [
                    (16, 32, 1.35),
                    (26, 35, 2.1),
                    (48, 41, 3.3),
                    (57, 37, 2.6),
                ]
            ],
            "Brass" if i == 0 else "Oxide",
            gilt if i == 0 else patina,
            count=16,
        )
for z, r in [(62, 45), (73, 42)]:
    lame((0, 0, z), (r, r + 11), 15, material="Oxide", tint=patina, drop=11)
    band(z + 1, r + 0.6, r + 11.6, 3, drop=11)
    studs(z + 6, r - 2, r + 8, 2, 20, 11)
band(83, 30, 36, 4)
dome((38, 0, 39), (7, 19, 20), "Brass", gilt, 32)
dome((42, 0, 39), (5, 16, 17), "Oxide", patina, 32)
for i in range(12):
    a = i * tau / 12
    shop.rivet((45, 13 * cos(a), 39 + 13 * sin(a)), 1.84)
dome((47, 0, 39), (4, 9, 9), "Coal", dark, 24)
shell([(51, 0, 30, 1, 1), (51, 0, 39, 4, 6), (51, 0, 48, 1, 1)], "Brass", gilt, count=8)
shop.export("Carillon")

# A hollow arch on either side holds the tall, three-pointed funeral crown.
dome((0, 0, 20), (22, 22, 24), "Coal", "281d19", 32)
shell(
    [(3, 0, -1, 10, 14), (5, 0, 8, 17, 20), (4, 0, 18, 20, 22), (3, 0, 22, 21, 23)],
    "Oxide",
    patina,
    drop=5,
)
for side in (-1, 1):
    for i in range(3):
        y = side * (4 + 5 * i)
        shell(
            [
                (19 - i, y * 0.54, -3 + 3 * i, 1.1, 0.7),
                (23 - i, y * 0.78, 8, 2.6, 1.7),
                (24 - 1.25 * i, y, 16 + i, 1.5, 1.3),
            ],
            "Brass",
            gilt,
            count=12,
        )
    # Slanted almond of furnace light under the raised brow.
    shell(
        [
            (22, side * 7, 19, 1.2, 3),
            (21, side * 10, 21, 3.6, 7.4),
            (19, side * 12, 23, 3, 6.3),
            (18, side * 15, 25, 1, 2),
        ],
        "Vigil",
        "ff942e",
        count=16,
    )
    dome((0, side * 22, 23), (11, 6, 12), "Brass", gilt, 24)
    dome((0, side * 26, 23), (8, 4, 9), "Oxide", patina, 20)
    shell(
        [
            (0, side * y, z, r, r * 0.74)
            for z, y, r in [
                (15, 24, 4),
                (30, 28, 7),
                (45, 32, 5),
                (59, 31, 3),
                (72, 27, 0.7),
            ]
        ],
        "Brass",
        gilt,
        count=16,
    )
    shell(
        [
            (0, side * y, z, r, r * 0.68)
            for z, y, r in [(31, 16, 6), (39, 22, 4), (52, 28, 2), (57, 31, 1)]
        ],
        "Bronze",
        bronze,
        count=16,
    )
shell(
    [
        (0, 0, 28, 25, 26),
        (0, 0, 34, 26, 25),
        (-2, 0, 46, 22, 22),
        (-3, 0, 57, 15, 16),
        (-3, 0, 63, 9, 9),
        (-2, 0, 69, 4, 4),
    ],
    "Bronze",
    bronze,
    drop=4,
    count=72,
    flutes=0.052,
)
band(29, 28, 28, 4, drop=6)
studs(35, 26, 25, 1.7, 16, 5)
shell(
    [
        (24, 0, 9, 1, 1),
        (26, 0, 24, 4, 3),
        (24, 0, 35, 4, 6),
        (17, 0, 48, 5, 4),
        (9, 0, 60, 6, 3),
        (-1, 0, 70, 7, 5),
        (-3, 0, 81, 1, 1),
    ],
    "Brass",
    gilt,
    count=16,
)
dome((27, 0, 35), (3, 4, 6), "Oxide", patina)
shop.export("Mourner")

# Paired, flared bell shoulders on a ball joint.
dome((0, 0, 0), (20, 20, 20), "Coal", dark, 24)
shell(
    [
        (0, 0, -10, 25, 25),
        (0, 0, -5, 23, 23),
        (0, 0, 4, 21, 21),
        (0, 0, 12, 18, 18),
        (0, 0, 18, 12, 12),
        (0, 0, 22, 5, 5),
    ],
    "Bronze",
    bronze,
    count=48,
    flutes=0.043,
)
band(-10, 26, 26, 4)
band(14, 17, 17, 3)
studs(-4, 23.5, 23.5, 2.3, 12)
dome((0, 0, 21), (7, 7, 5))
shop.export("Canopy")

shell(
    [(0, 0, -41, 11, 11), (0, 0, -32, 13, 13), (0, 0, -12, 16, 15), (0, 0, 0, 13, 13)],
    "Coal",
    dark,
)
for i in range(3):
    lame((0, 0, -31 + i * 7), (16 + i, 16 + i), 11, material="Oxide", tint=patina)
dome((0, 0, -40), (14, 14, 14), "Bronze", bronze, 24)
for side in (-1, 1):
    dome((0, 14 * side, -40), (8, 4, 8))
shop.export("Hinge")

shell(
    [(0, 0, -39, 10, 10), (0, 0, -30, 11, 11), (0, 0, -12, 15, 15), (0, 0, -5, 11, 11)],
    "Bronze",
    bronze,
    count=48,
    flutes=0.07,
)
band(-31, 14, 14, 4)
band(-11, 17, 17, 4)
studs(-17, 14, 14, 1.9, 9)
shop.export("Bracer")
dome((0, 0, 0), (13, 12, 14), "Coal", dark, 24)
for i in range(4):
    z = -10 + 6 * i
    dome((6, 0, z), (10, 12, 3.5), "Bronze", bronze, 16)
    dome((13, 0, z), (4, 7, 3.2), "Bronze", bronze, 16)
    shop.rivet((16, 0, z), 1.6)
dome((5, 9, 5), (8, 5, 4.5), "Bronze", bronze)
shop.export("Knuckles")

# Ringed clapper. The lower lip meets the flags at the end of the stroke.
shell([(0, 0, -67, 5, 5), (0, 0, -37, 4, 4), (0, 0, 20, 5, 5)], "Coal", "a7532c")
for z in [-40, -24, -14, 14]:
    band(z, 6.3, 6.3, 3)
dome((0, 0, 20), (7, 7, 6))
shell(
    [
        (0, 0, -82, 15, 15),
        (0, 0, -79, 18, 18),
        (0, 0, -68, 19, 19),
        (0, 0, -57, 18, 18),
        (0, 0, -51, 14, 14),
        (0, 0, -45, 7, 7),
    ],
    "Bronze",
    bronze,
    count=48,
    flutes=0.065,
)
band(-79, 20, 20, 5)
band(-56, 19, 19, 4)
band(-48, 12, 12, 4)
band(-67, 20, 20, 12, "Oxide", patina)
studs(-67, 20, 20, 2.6, 10)
shop.export("Clapper")
shop.save()
