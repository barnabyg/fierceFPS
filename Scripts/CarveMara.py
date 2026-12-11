"""Mara's russet clerk's coat, cap, spectacles and brass tally chain."""

from math import cos, sin, tau
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent / "Explorer"))
from vault_geometry import box, export, line, oval, tube  # noqa: E402

skin, leather, linen, copper = "835239", "512e22", "ded2ae", "c19b5d"
oval((0, -7, 109), (9.2, 8.2, 13), skin)
oval((0, -8, 99), (4.5, 5.2, 6.5), skin)
for side in (-1, 1):
    oval((side * 9, -7, 108), (1.8, 1.7, 3.5), skin)
    oval((side * 3.8, -14.6, 111), (1.9, 0.6, 0.82), "d5c3a5")
    oval((side * 3.8, -15.16, 111), (0.78, 0.21, 0.76), "45342a")
    line(
        [
            (side * 1.8, -15.25, 114),
            (side * 4.3, -14.9, 114.5),
            (side * 6.4, -13.7, 113.7),
        ],
        0.60,
        "3f2b24",
    )
    line(
        [
            (
                side * 3.9 + 3.3 * cos(tau * i / 24),
                -16.0,
                110.4 + 2.5 * sin(tau * i / 24),
            )
            for i in range(25)
        ],
        0.23,
        copper,
    )
    line(
        [(side * 7, -15.9, 111), (side * 9.6, -9, 111), (side * 9.5, -7, 109)],
        0.23,
        copper,
    )
    for j in range(4):
        oval(
            (side * (8.3 + 0.2 * j), -10 + j * 2.5, 113 - j * 0.5),
            (1.7, 2.3, 3.9),
            "4e332a",
        )
line([(-0.7, -16, 111), (0, -16.4, 111.5), (0.7, -16, 111)], 0.23, copper)
oval((0, -15.35, 107.8), (1.6, 2.3, 3), skin)
line([(-2.6, -14.45, 103.6), (-0.4, -15, 103.1), (2.5, -14.65, 103.8)], 0.35, "6b3e35")
oval((0, -6, 119.6), (10.1, 9.2, 6.7), linen)
oval((0, -13, 118.4), (11, 8.4, 1.2), leather)
oval((0, -6.7, 120.5), (10.7, 9.4, 1.2), copper)
for j in range(7):
    line(
        [
            (-7 + j * 2, -11.6, 121.5),
            (-6 + j * 1.7, -10, 124.8),
            (-4 + j * 1.3, -6, 126.2),
        ],
        0.27,
        "c3af87",
    )
export("MaraHead")

tube(
    [(0, 0, 46), (0, -1, 53), (0, -1, 65), (0, -3, 78), (0, -5, 87), (0, -5, 94)],
    [(22, 16), (24, 16), (19, 15), (23, 16), (23, 15), (11, 10)],
    "834535",
    48,
    0.045,
)
for side in (-1, 1):
    tube(
        [
            (side * 19, -3, 86),
            (side * 24, -5, 81),
            (side * 26, -9, 72),
            (side * 26, -15, 64),
            (side * 17, -25, 59),
        ],
        [8.2, 8.4, 7.7, 7.3, 5],
        "94563c",
        24,
        0.05,
    )
    oval((side * 13, -25, 57), (6, 3.8, 3.1), skin)
    for j in range(4):
        line(
            [
                (side * (12 + j * 0.8), -27.3, 58 - j * 0.4),
                (side * (8 + j * 0.8), -29, 56.7 - j * 0.5),
            ],
            0.68,
            skin,
        )
line([(-14, -16, 88), (-7, -19.4, 78), (4, -19, 65), (12, -15, 55)], 2.4, leather)
box(10, -17, 57, 6.4, 2.9, 5.5, "66422c")
for i in range(4):
    line([(7 + i * 1.7, -20.2, 60), (7 + i * 1.7, -20.2, 55)], 0.5, copper)
for z in (69, 76, 83, 90):
    oval((0, -19, z), (0.9, 0.72, 1.1), copper)
export("ClerkCoat")
