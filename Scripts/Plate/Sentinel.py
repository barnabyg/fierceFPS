"""The forge watch. Rigid shells share pivots with VaultSentinel.cpp."""

from math import cos, sin
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Plate.metalwork import Foundry  # noqa: E402

shop = Foundry(Path(sys.argv[-1]))
shop.metal("Steel", "eef6ff", 0.71, 0.32, 0.92, 34, 0.011, 0.72)
shop.metal("Brass", "ffd884", 0.73, 0.28, 1, 23, 0.027)
shop.material("Padding", 0.78)
shop.slots["Padding"]["fill"] = 0.013
shop.material("Ember", 0.39)
shop.slots["Ember"]["fill"] = 0.65
shell, dome, lame = shop.shell, shop.dome, shop.lame
dark = "506072"
blue = "91a7bc"
oxblood = "b23f2b"
gold = "ffecc7"

# A fitted foundation keeps light out of the shingled waist and gorget.
shell(
    [
        (0, 0, -14, 14, 20),
        (0, 0, 4, 15, 19),
        (0, 0, 28, 17, 27),
        (0, 0, 44, 13, 20),
        (0, 0, 55, 11, 11),
    ],
    "Padding",
    "462e27",
)
for i in range(3):
    lame((0, 0, -13 + i * 6), (19 - i, 25 - i), 10, drop=2, tint=blue)
shell([(0, 0, -2, 19.3, 25), (0, 0, 3, 18.7, 24)], "Padding", "693727")
for z in (-2.0, 2.0):
    shell([(0, 0, z, 19.5, 25.4), (0, 0, z + 0.75, 19.5, 25.4)], "Brass")
for i in range(-3, 4):
    shop.rivet((19 * cos(i * 0.36), 25 * sin(i * 0.36), 0.4), 1.45 if not i else 0.86)

# Twelve shallow pressed ribs converge on the girdle, leaving a convex breast.
shell(
    [
        (0, 0, 4, 16, 21, 0.55),
        (0, 0, 8, 18, 22, 0.85),
        (1, 0, 17, 20, 25),
        (2, 0, 28, 21, 28),
        (1, 0, 35, 20, 28),
        (0, 0, 42, 16, 25),
        (0, 0, 45, 13, 18, 0.68),
    ],
    flutes=0.048,
    count=72,
)
for side in (-1, 1):
    for i in range(3):
        y = side * (5.0 + i * 6)
        shell(
            [
                (18 - i, y * 0.4, 8, 0.6, 0.38),
                (21.4 - i * 1.5, y * 0.7, 19, 1, 0.78),
                (23 - i * 2.5, y, 28, 1.28, 1.1),
                (19 - i * 2.6, y * 1.11, 36, 1, 0.85),
                (15 - i * 2.25, y * 1.15, 41, 0.52, 0.34),
            ],
            "Brass" if not i else "Steel",
            count=12,
        )
    for i in range(4):
        a = side * (0.36 + i * 0.28)
        shop.rivet((17 * cos(a), 22 * sin(a), 39 - 5 * cos(a)), 0.93)
for i in range(2):
    lame((0, 0, 40 + i * 5), (20 - 3 * i, 25 - 5 * i), 8, drop=7 - i * 2, tint=blue)
shell([(0, 0, 43, 18.6, 22), (0, 0, 44, 18.6, 22)], "Brass", drop=6.4)
# Twisted red mantle edge and raised leather seal at the throat.
for i in range(3):
    shell(
        [
            (i - 1, 0, 45 + 2 * i, 14, 16),
            (i - 1, 0, 46 + 2 * i, 15, 17),
            (0, 0, 48 + 2 * i, 14, 16),
        ],
        "Padding",
        oxblood,
        drop=2,
    )
dome((20, 0, 34), (2.4, 5, 5), "Brass")
dome((22, 0, 34), (1.6, 3.35, 3.35), "Steel", dark)
shop.rivet((23.6, 0, 34), 1.84)
shop.export("Cuirass")

# Head origin sits in the collar. The lower face tapers to a keel and overlaps
# the eye recess. The brow dips in the centre, catching two rims of warm light.
dome((0, 0, 14), (14.4, 13, 15), "Padding", "190f11", 24)
shell(
    [(0, 0, 0, 12, 13), (-2, 0, 6, 16, 15), (-3, 0, 13, 17, 15), (-4, 0, 21, 17, 15)],
    "Steel",
    dark,
)
shell(
    [
        (1, 0, 4, 11, 11, 0.65),
        (2, 0, 6, 14, 13),
        (3, 0, 11, 16, 14),
        (3, 0, 16, 16.5, 14),
        (3, 0, 16.7, 16.1, 13.6),
    ],
    "Steel",
    "c6d1db",
    drop=4,
    flutes=0.018,
    count=48,
)
shell([(3, 0, 15.6, 16.8, 14.3), (3, 0, 16.65, 16.8, 14.3)], "Brass", drop=4)
shell(
    [
        (0, 0, 19, 17, 16, 0.5),
        (-1, 0, 21, 17.8, 16.8),
        (-1, 0, 25, 16.8, 16),
        (-2, 0, 30, 14, 14),
        (-2, 0, 34, 10, 10),
        (-3, 0, 36, 6, 6),
        (-3, 0, 37, 2, 2),
    ],
    drop=1.8,
    flutes=0.018,
    count=48,
)
lame((0, 0, 19), (20.9, 17.45), 5, drop=2.3)
shell([(0, 0, 19, 21, 17.4), (0, 0, 20, 21, 17.5)], "Brass", drop=2.3)
for side in (-1, 1):
    dome((14.25, side * 5.3, 15.4), (1.6, 4.3, 0.93), "Ember", "ff9e46")
    dome((0.4, side * 15.8, 18), (3.9, 2.1, 3.9), "Brass")
    dome((0.4, side * 17.6, 18), (2.2, 1.4, 2.2), "Steel", dark)
    for i in range(4):
        a = side * (0.23 + i * 0.22)
        x, y, z = 3 + 16.2 * cos(a), 14 * sin(a), 11 - 4 * cos(a) ** 4
        dome((x, y, z), (0.57, 0.75, 2.66), "Padding", "231b18", 10)
        shop.rivet((x - 0.35, y, z - 3.33), 0.54)
# A swept comb, flanked by two red horsehair ridges, ends in a gilded nasal.
shell(
    [
        (19.3, 0, 5, 0.63, 0.53),
        (19.6, 0, 13, 1.2, 1.25),
        (19.2, 0, 20, 2.1, 2.7),
        (14.7, 0, 25, 2.1, 2.2),
        (10.1, 0, 31, 2.1, 2.2),
        (2, 0, 37, 4.6, 1.5),
        (-7, 0, 39, 6, 1.4),
        (-12, 0, 40, 2, 0.66),
    ],
    "Brass",
    gold,
    count=16,
)
for side in (-1, 1):
    shell(
        [
            (4, side * 2.4, 27, 9, 2),
            (0, side * 2.1, 34, 11, 2),
            (-4, side * 1.8, 40, 9, 1.7),
            (-11, side * 1.4, 44, 6, 1.32),
            (-20, side * 0.9, 45, 4, 0.65),
        ],
        "Padding",
        oxblood,
        count=16,
    )
shop.export("Helm")

# The shoulder cap turns on the same pin as its overlapping upper sleeve.
dome((0, 0, -1), (13.6, 13.6, 13), "Steel", dark, 24)
for i in range(3):
    r = 13 + i * 1.5
    lame((0, 0, -16 + i * 5), (r, r), 9, drop=1.5, tint=blue if i < 2 else "ddeafa")
    shell(
        [(0, 0, -15 + i * 5, r + 0.1, r + 0.1), (0, 0, -14 + i * 5, r + 0.1, r + 0.1)],
        "Brass",
        drop=1.5,
    )
    for j in (-1, 0, 1):
        a = j * 0.88
        shop.rivet(
            ((r - 0.5) * cos(a), (r - 0.5) * sin(a), -12 + i * 5 - 1.5 * cos(a) ** 4),
            0.83,
        )
shell(
    [
        (0, 0, -3, 15, 15, 0.68),
        (0, 0, 1, 15.4, 15.4),
        (0, 0, 7, 13.5, 13.5),
        (0, 0, 11, 10, 10),
        (0, 0, 13, 5, 5),
        (0, 0, 13.5, 2, 2),
    ],
    flutes=0.035,
    count=48,
)
shop.export("Mantle")
shell(
    [(0, 0, -31, 6.4, 6.4), (0, 0, -22, 8.3, 8.3), (0, 0, 1, 9.5, 9.5)],
    "Padding",
    "714333",
)
for i in range(2):
    lame((0, 0, -23 + i * 7), (9.7 + i, 9.7 + i), 11, tint=blue)
dome((0, 0, -29), (8.45, 8.45, 8.45), "Steel", dark, 20)
shop.export("Sleeve")
shell(
    [(0, 0, -29, 5, 5), (0, 0, -20, 6.5, 6.5), (0, 0, -9, 8, 8), (0, 0, -2, 7, 7)],
    "Padding",
    "563b2a",
)
for i in range(3):
    lame((0, 0, -24 + i * 7), (7.4 + i, 7.4 + i), 10)
    shop.rivet((7 + i, 0, -20 + i * 7), 0.94)
lame((0, 0, -6), (10, 10), 8, material="Brass")
lame((0, 0, -26), (7.8, 7.8), 5, material="Brass")
shop.export("Cuff")
dome((0, 0, 0), (6.8, 6.5, 8), "Padding", "663d2e")
for i in range(4):
    z = -5.4 + 3.4 * i
    dome((2, 0, z), (6, 6.9, 2.2), "Steel", blue, 16)
    dome((6, 0, z), (2.8, 4.6, 1.9), "Steel", "c3ccd5")
dome((1, -4, 4), (5, 3, 4), "Brass")
shop.export("Fist")

# Hip and knee plates overlap at full extension. Split tassets follow the thigh.
shell(
    [(0, 0, -41, 8, 8), (0, 0, -28, 10, 10), (0, 0, -7, 12, 12), (0, 0, 3, 11, 11)],
    "Padding",
    "62352a",
)
for i in range(5):
    r = 11.25 + 0.75 * i
    lame((2, 0, -34 + i * 6), (r, r), 9, drop=3, tint=blue)
    for side in (-1, 1):
        shop.rivet((2 + r * 0.75, side * r * 0.57, -31 + i * 6), 0.93)
dome((0, 0, -41), (8.6, 8.6, 8.6), "Steel", dark, 16)
shop.export("Thigh")
shell(
    [
        (0, 0, -40, 6.5, 6.5),
        (0, 0, -29, 8, 8),
        (-1, 0, -16, 10.25, 10),
        (0, 0, -6, 9, 9),
        (0, 0, 0, 8.5, 8),
    ],
    flutes=0.03,
    count=48,
)
for z, r in ((-34, 8.5), (-13, 11)):
    lame((0, 0, z), (r, r), 6, tint=blue)
lame((0, 0, -7), (11.5, 11.5), 12, material="Brass")
dome((6, 0, 0), (9, 11.2, 10.7), "Steel", "c7d4df", 24)
for side in (-1, 1):
    shell(
        [
            (10, 0, -8, 0.8, 0.5),
            (13, 4 * side, -4, 1.2, 0.8),
            (13.8, 6 * side, 0, 1, 0.84),
            (11, 7.5 * side, 5, 0.7, 0.4),
        ],
        "Brass",
        count=12,
    )
shop.rivet((15, 0, 0), 1.55)
shop.export("Greave")
shell(
    [(6, 0, -9, 16, 9), (6, 0, -6, 16, 9), (6, 0, -3, 15, 9), (0, 0, 5, 8, 8)],
    "Padding",
    "483024",
)
for i in range(3):
    lame((12 - 5 * i, 0, -6 + i * 2), (10, 9), 6, tint=blue)
lame((0, 0, 1), (9, 9), 7)
shop.export("Boot")
shop.save()
