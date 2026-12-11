"""The bell tender. Model the face, coiled white braid and work dress at the seated joints."""

from math import cos, sin, tau
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent / "Explorer"))
from vault_geometry import export, line, oval, surface, tube  # noqa: E402

skin = "9d7159"
silver = ("9b9b90", "d0c8b5", "bab8a7")
rows = [
    (91, -7, 4.9, 4.4),
    (97, -7, 5.4, 4.7),
    (99, -10, 4.5, 6.3),
    (101, -10.2, 6.5, 7.1),
    (104, -9, 8.2, 7.8),
    (108, -8.3, 10, 8.2),
    (112, -8.1, 10.1, 8.3),
    (117, -7.7, 9.9, 8),
    (121, -7, 9.2, 7.8),
    (125, -6, 6.6, 6.5),
    (127, -6, 1, 1),
]
surface(
    [
        [(xr * cos(i * tau / 48), y + yr * sin(i * tau / 48), z) for i in range(48)]
        for z, y, xr, yr in rows
    ],
    skin,
)
for side in [-1, 1]:
    oval((side * 9.6, -8, 109), (1.5, 2, 3.5), skin)
    oval((side * 3.8, -16.0, 111.3), (2.15, 0.60, 0.87), "674536")
    oval((side * 3.8, -16.45, 111.3), (1.8, 0.34, 0.61), "cbb695")
    oval((side * 3.73, -16.76, 111.3), (0.59, 0.18, 0.58), "354846")
    oval((side * 3.73, -16.9, 111.3), (0.3, 0.1, 0.37), "201c19")
    line(
        [
            (side * 1.7, -16.9, 113.1),
            (side * 3.5, -16.66, 113.6),
            (side * 5.6, -15.8, 113.6),
            (side * 6.6, -15.1, 113.1),
        ],
        0.45,
        silver[0],
    )
    line(
        [
            (side * 2.1, -16.6, 110),
            (side * 3.8, -16.5, 109.7),
            (side * 5.5, -15.8, 110.1),
        ],
        0.12,
        "795143",
    )
    line(
        [
            (side * 2, -17, 106.1),
            (side * 3.6, -16.9, 104.8),
            (side * 4.3, -16.3, 103.2),
        ],
        0.15,
        "7b5746",
    )
tube(
    [(0, -17.3, 106.3), (0, -17.5, 107.3), (0, -16.7, 109.4), (0, -16.4, 113.3)],
    [(1.35, 0.65), (1.45, 1.8), (0.9, 1.3), (0.7, 0.75)],
    skin,
    30,
)
line(
    [
        (-2.7, -17, 103.6),
        (-1, -17.45, 103.55),
        (0, -17.6, 103.7),
        (1, -17.45, 103.55),
        (2.7, -17, 103.6),
    ],
    0.24,
    "714338",
)
line([(-1.9, -17.15, 103.1), (0, -17.5, 102.9), (2, -17.15, 103.1)], 0.27, "af7561")
for z in (115.2, 116.4):
    line([(-4, -14.9, z), (0, -16.2, z - 0.22), (4, -14.9, z + 0.12)], 0.13, "805e4c")
# A centre part sweeps into the bun; two heavy plaits hang in front of the shoulders.
for i in range(32):
    a = tau * i / 32
    line(
        [
            (1.5 * cos(a), -6 + 2 * sin(a), 126.5),
            (6 * cos(a), -6 + 6 * sin(a), 124.7),
            (9.6 * cos(a), -5.6 + 8.5 * sin(a), 121.1),
            (10.2 * cos(a), -5.7 + 9.0 * sin(a), 115 + 3.7 * max(0, -sin(a))),
        ],
        1.3,
        silver[i % 3],
    )
oval((0, 3.4, 119.5), (8.8, 6.1, 7.4), silver[0])
for side in [-1, 1]:
    for strand in range(3):
        path = []
        for j in range(30):
            t = j / 29
            a = t * 4 * tau + strand * tau / 3
            path.append(
                (
                    side * (9.4 + 8 * t) + 1.15 * cos(a),
                    -6 - 7 * t + 1.15 * sin(a),
                    116 - 33 * t,
                )
            )
        line(path, 1.12, silver[strand])
    oval((side * 17.4, -13, 83), (1.9, 1.8, 2.7), "a97d39")
export("EddaHead")

tube(
    [(0, 0, 45), (0, 0, 54), (0, -1, 65), (0, -2, 75), (0, -4, 87), (0, -4, 94)],
    [(22, 16), (21, 16), (18, 15), (20, 16), (24, 17), (14, 11)],
    "364c56",
    64,
    0.04,
)
for side in [-1, 1]:
    tube(
        [
            (side * 19, -3, 87),
            (side * 23, -4, 82),
            (side * 25, -8, 72),
            (side * 26, -15, 65),
            (side * 22, -21, 60),
            (side * 14, -24, 56),
        ],
        [8.2, 8.5, 7.6, 7.2, 6.8, 4.8],
        "48575b",
        32,
        0.055,
    )
    tube([(side * 17, -23, 57.5), (side * 13.7, -25, 55.7)], [5.4, 4.9], "aa926c", 32)
    oval((side * 10.8, -26, 54.3), (5.6, 3.3, 3.0), skin)
    for j in range(4):
        line(
            [
                (side * (10.8 + j * 0.8), -27.3, 55.5 - j * 0.45),
                (side * (8.3 + j * 0.5), -29.2, 54.4 - j * 0.6),
                (side * (6.1 + j * 0.6), -29.1, 53.8 - j * 0.62),
            ],
            0.58,
            skin,
        )
export("EddaGown")
