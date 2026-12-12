"""Timber seat and layers of the seated traveller's costume."""

import bpy
from math import cos, sin, tau
from Runa.body import blend


def build(part):
    wood = part.material("Wood", 0.86)
    weave(part)
    cloth = part.material("Wool", "WoolRoughness", normal="WoolNormal")
    hide = part.material("Leather", 0.61)
    brass = part.material("Brass", 0.37, 0.79)

    def box(x, y, z, w, d, h, c):
        part.rings(
            [
                [
                    (x + w * i, y + d * j, z + k * h)
                    for i, j in [(-1, -1), (1, -1), (1, 1), (-1, 1)]
                ]
                for k in (-1, 1)
            ],
            wood,
            c,
            "pelvis",
        )

    for i in range(5):
        box(0, 4, 4 + i * 8, 23, 19, 3.9, ["503626", "604330", "473224"][i % 3])
    for s in (-1, 1):
        box(19 * s, 4, 20, 2, 20, 20, "302423")
        side = "L" if s > 0 else "R"
        x = 17 * s
        y = -40 + 9 * s
        calf = "calf_" + side
        foot = "foot_" + side
        part.tube(
            [(x, y, 40), (x, y, 45), (x, -26, 49), (s * 12, -13, 50), (s * 9, 4, 50)],
            [7, 9.3, 10.7, 11, 12],
            cloth,
            "293435",
            "thigh_" + side,
            36,
            0.046,
        )
        part.tube(
            [(x, y, z) for z in (7, 12, 15, 19, 25, 31, 34, 38, 43)],
            [6, 6.7, 6, 7, 7.3, 8, 8.5, 8, 8],
            hide,
            "382521",
            calf,
            36,
            0.045,
        )
        part.tube(
            [(x, y, z) for z in (27, 32, 35, 36)],
            [8, 8.6, 9.4, 8.1],
            hide,
            "79432a",
            calf,
            40,
            0.034,
        )
        for direction in (-1, 1):
            part.tube(
                [
                    (x + 7.4 * cos(t), y + 7.4 * sin(t), 14 + 15 * i / 80)
                    for i in range(81)
                    for t in [direction * tau * i / 40]
                ],
                [0.58] * 81,
                hide,
                "986847",
                calf,
                8,
            )
        part.tube(
            [(x, y - 6, 0), (x, y - 6, 2.3), (x, y - 6, 3)],
            [(6.4, 14), (6.8, 14.2), (6.6, 13.9)],
            hide,
            "302423",
            foot,
            32,
        )
        part.tube(
            [(x, y - 6, 2), (x, y - 6, 5), (x, y - 5, 7), (x, y - 2, 10), (x, y, 14)],
            [(6.5, 14), (6.6, 14), (6.5, 13), (6.5, 9), (6, 7)],
            hide,
            "71432e",
            foot,
            32,
        )
        elbow = 64 if s > 0 else 67
        part.tube(
            [
                (s * 18, -5, 90),
                (s * 21, -5, 81),
                (s * 23, -6, 74),
                (s * 23, -9, elbow + 1),
                (s * 22, -13, elbow),
                (s * 20, -17, elbow),
            ],
            [7.7, 8, 7.4, 7.5, 7.1, 6.4],
            cloth,
            "2c4548",
            "arm_" + side,
            32,
            0.062,
        )

    def torso(i, p):
        return (
            blend("pelvis", "spine", (p.z - 50) / 13)
            if p.z < 63
            else blend("spine", "chest", (p.z - 63) / 18)
        )

    part.tube(
        [
            (0, 0, 41),
            (0, 0, 48),
            (0, -1, 58),
            (0, -2, 65),
            (0, -3, 75),
            (0, -4, 86),
            (0, -5, 96),
        ],
        [(20, 15), (23, 16), (19, 14), (17, 14), (20, 16), (22, 16), (12, 10)],
        cloth,
        "30494a",
        torso,
        72,
        0.055,
    )
    part.tube([(0, -1, 56), (0, -1, 62)], [(20, 16)] * 2, hide, "573626", torso, 48)
    part.tube(
        [(23, -9, z) for z in (43, 45, 55, 59)],
        [(5, 5), (8, 6), (8.6, 6.8), (7.5, 5.4)],
        hide,
        "65412f",
        "pelvis",
        32,
    )
    part.tube(
        [(23, -14, 51), (23, -14, 56), (23, -12, 59)],
        [(6, 2.4), (8, 3.6), (7, 3.8)],
        hide,
        "865232",
        "pelvis",
        36,
    )
    part.tube(
        [(20.6, -17.3, 53.4), (25.1, -17.3, 52.8)],
        [0.8, 0.8],
        brass,
        "caad77",
        "pelvis",
    )
    for j in range(3):
        z = 78 + j * 4
        a = 31 - j * 3
        part.tube(
            [(0, -4, z), (0, -4, z + 3), (0, -4, 98)],
            [(a, 19 - j), (a - 0.5, 19 - j), (12, 12)],
            cloth,
            ["203537", "304b4f", "3f5e60"][j],
            "chest",
            72,
            0.037,
        )
    part.tube(
        [
            (31.5 * cos(t), -4 + 19.5 * sin(t), 78 + 0.64 * sin(6 * t))
            for t in [tau * i / 120 for i in range(121)]
        ],
        [0.45] * 121,
        brass,
        "ba9458",
        "chest",
        10,
    )
    for s in (-1, 1):
        for j in range(10):
            t = -tau / 4 + s * (0.17 + j * 0.12)
            part.tube(
                [
                    (a * cos(t + shift), -4 + b * sin(t + shift), z)
                    for a, b, z, shift in [
                        (31, 19.8, 79, 0),
                        (30, 19.9, 81, s * 0.05),
                        (28, 19.4, 83, 0),
                    ]
                ],
                [0.31] * 3,
                cloth,
                "c99a55",
                "chest",
                8,
            )
    part.tube(
        [(0, -20, 84), (0, -23.5, 84), (0, -24, 84)],
        [3, 3.5, 2.8],
        brass,
        "c7964d",
        "chest",
        32,
    )
    part.tube([(0, -24, 84), (0, -24.7, 84)], [2.3, 1.9], hide, "294645", "chest", 32)
    part.tube(
        [
            (-1.5, -24.8, 84),
            (0, -24.9, 86),
            (1.5, -24.8, 84),
            (0, -24.9, 82),
            (-1.5, -24.8, 84),
        ],
        [0.25] * 5,
        brass,
        "f3c275",
        "chest",
    )
    for i in range(5):
        a = 16 - i
        part.rings(
            [
                [
                    (
                        w * cos(t),
                        -9 + d * sin(t),
                        91 + i * 1.9 + lift + 1.7 * sin(t) + 1.3 * cos(t + i * 0.45),
                    )
                    for t in [tau * j / 64 for j in range(64)]
                ]
                for w, d, lift in [
                    (a - 1, 12, -2.1),
                    (a, 13.7, -0.5),
                    (a, 13.3, 0.7),
                    (a - 1, 12, 2),
                ]
            ],
            cloth,
            ["633527", "864130", "723628", "904731", "783a2c"][i],
            "neck",
        )

    def hood(i, p):
        return blend("neck", "head", (p.z - 96) / 11)

    rows = [
        [
            (a * cos(t) * (1 + 0.025 * sin(7 * t)), y, 110 + b * sin(t))
            for t in [tau * j / 80 for j in range(80)]
        ]
        for y, a, b in [
            (10, 2, 3),
            (8, 9, 10),
            (3, 14, 16),
            (-5, 15, 18),
            (-13, 14, 18),
            (-19, 13, 17),
            (-21.8, 12, 16),
            (-21.8, 11, 15),
            (-18, 11, 15),
            (-12, 10, 14),
            (-4, 10, 13),
            (1, 8, 10),
        ]
    ]
    part.rings(rows, cloth, lambda i, p: "385859" if i < 7 * 80 else "182326", hood)
    part.tube(
        [
            (12 * cos(t), -22.1, 110 + 16 * sin(t))
            for t in [tau * j / 100 for j in range(101)]
        ],
        [0.45] * 101,
        cloth,
        "c49c5d",
        hood,
    )


def weave(part):
    # Two crossed courses of thread. Store signed slopes in DX tangent space.
    for name in ("WoolNormal", "WoolRoughness"):
        image = bpy.data.images.new(name, 128, 128, is_data=True)
        pixels: list[float] = []
        for i in range(128 * 128):
            x, y = tau * (i % 128) / 8, tau * (i // 128) / 8
            if name == "WoolNormal":
                pixels.extend(
                    (
                        0.5 + 0.1 * sin(2 * x) * cos(y),
                        0.5 - 0.1 * sin(2 * y) * cos(x),
                        1,
                        1,
                    )
                )
            else:
                pixels.extend((0.84 + 0.06 * cos(x) * cos(y), 0, 0, 1))
        image.pixels[:] = pixels
        image.filepath_raw = str(part.output / (name + ".png"))
        image.file_format = "PNG"
        image.save()
