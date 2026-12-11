"""Model the ferry master's face, beard and belted oilskin around the seated joints."""

from math import cos, sin, tau
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent / "Explorer"))
from vault_geometry import box, export, line, oval, surface, tube  # noqa: E402

skin = "a66c51"
beard = ("605448", "807569", "958b79")
# Broad jaw, weathered cheeks and a broken nose under the storm brim.
rows = [
    (92, -6, 6, 5),
    (98, -7, 6, 5),
    (100, -9, 6.5, 7),
    (103, -9, 9.2, 8.3),
    (107, -8, 10.6, 8.5),
    (112, -8, 10.8, 8.9),
    (117, -7, 10.3, 8.7),
    (122, -6, 9.2, 7.5),
    (126, -5, 5, 5),
]
surface(
    [
        [(rx * cos(tau * i / 44), y + ry * sin(tau * i / 44), z) for i in range(44)]
        for z, y, rx, ry in rows
    ],
    skin,
)
for side in (-1, 1):
    oval((side * 10.1, -7.5, 108), (1.9, 2.4, 3.1), skin)
    oval((side * 4.2, -16.2, 111.4), (2.0, 0.54, 0.78), "c2ab92")
    oval((side * 4.1, -16.68, 111.4), (0.67, 0.25, 0.6), "424a42")
    line(
        [
            (side * 1.6, -16.7, 112.9),
            (side * 4.2, -16.5, 113.8),
            (side * 7.4, -15.4, 113.6),
        ],
        0.68,
        beard[0],
    )
    line(
        [
            (side * 2.6, -16.7, 109.9),
            (side * 5.6, -16.4, 109.55),
            (side * 7.8, -15.8, 110.2),
        ],
        0.22,
        "84533d",
    )
    for strand in range(8):
        a = strand / 7
        line(
            [
                (side * (2 + 8 * a), -16 + 5.0 * a * a, 104 + 5 * a),
                (side * (2 + 7.8 * a), -17.1 + 4.8 * a * a, 101 + 2 * a),
                (side * (1 + 6 * a), -16.8 + 3.6 * a * a, 97 + 1.4 * a),
                (side * 5 * a, -15.5 + 2 * a, 94 + 4 * a),
            ],
            1.35,
            beard[strand % 3],
        )
    line(
        [(0, -18, 105), (side * 2.4, -17.8, 104.7), (side * 5.2, -17.3, 103.6)],
        1.1,
        beard[1],
    )
tube(
    [(0, -17, 106), (-0.45, -18.7, 107.2), (-0.7, -17.8, 109), (0.1, -16.5, 113.4)],
    [(1.85, 0.8), (2.25, 1.4), (1.4, 1.0), (0.8, 0.8)],
    skin,
    22,
)
export("FerrymanHead")

# Turned-back cuffs, corks lashed to a waist rope and hands resting on the knees.
tube(
    [
        (0, 0, 44),
        (0, 0, 54),
        (0, -1, 64),
        (0, -2, 73),
        (0, -3, 84),
        (0, -4, 91),
        (0, -5, 94),
    ],
    [(24, 18), (22, 17), (20, 16), (23, 17), (26, 18), (23, 15), (10, 10)],
    "37463c",
    60,
    0.035,
)
tube([(0, -1, 58), (0, -1, 62)], [(22, 17)] * 2, "785738", 36)
for j in range(7):
    a = (j - 3) * 0.285
    box(20 * sin(a), -16.8 * cos(a) - 1, 60, 2.3, 1.8, 3.8, "a97941")
for side in (-1, 1):
    tube(
        [
            (side * 20, -2, 86),
            (side * 26, -4, 79),
            (side * 29, -9, 65),
            (side * 25, -18, 58),
            (side * 20, -29, 53),
        ],
        [9, 9, 8.4, 8.1, 5.1],
        "445144",
        32,
        0.045,
    )
    tube([(side * 22, -25, 55), (side * 20, -29, 53)], [6.6, 5.4], "9e896b", 28)
    oval((side * 18.5, -31.8, 51.8), (5, 4.7, 2.7), skin)
    for k in range(4):
        x = side * (15.7 + 1.6 * k)
        line(
            [(x, -32.5, 52.2), (x, -36.1, 50.7), (x + side * 0.7, -37, 48.8)], 0.8, skin
        )
    line(
        [(side * 8, -12, 93), (side * 14, -15, 86), (side * 2, -19, 80)], 1.9, "28342d"
    )
for z in [70, 76, 82]:
    oval((1, -19, z), (1.2, 0.8, 1.2), "96743b")
export("Oilskin")
