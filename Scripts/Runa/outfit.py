"""Timber seat and layers of the seated traveller's costume."""

import bpy
from mathutils import Vector
import numpy as np
from math import cos, exp, sin, tau
from Runa.body import blend, seated_elbow, seated_knee


def build(part):
    wood = part.material("Wood", 0.86)
    cloth, hide, brass, trim = weave(part)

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
        leg(part, s, side, cloth, hide)
        sleeve(part, s, side, cloth)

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
        [(20.6, -18.5, 53.4), (25.1, -18.5, 52.8)],
        [0.8, 0.8],
        brass,
        "caad77",
        "pelvis",
    )
    # A worn cross-body strap from the clasp to the bag. Keep it flat
    # against the jacket behind the wrap and curve over the belt.
    profile = [
        (-7, -19, 88),
        (-6, -21, 82),
        (-4, -21.4, 79),
        (-1, -20.45, 76),
        (3, -19.6, 72),
        (8, -16.2, 67),
        (13, -14.8, 63),
        (18, -13.5, 59),
        (23, -9, 55),
    ]
    for offset, r, c in [
        (0, (2.8, 0.5), "70412e"),
        (-2.3, 0.18, "bf8651"),
        (2.3, 0.18, "bf8651"),
    ]:
        part.tube(
            [(x + offset * 0.77, y - 0.3, z + offset * 0.62) for x, y, z in profile],
            [r] * len(profile),
            hide,
            c,
            torso,
            12,
        )
    part.tube(
        [
            (23, -16, 59),
            (23, -17.2, 57),
            (23, -18, 55),
            (23, -17.8, 52),
            (23, -16.3, 50),
        ],
        [(2, 0.55), (1.86, 0.5), (1.88, 0.5), (1.8, 0.47), (1.45, 0.41)],
        hide,
        "633c28",
        "pelvis",
        18,
    )
    mantle(part, cloth, trim)
    scarf(part, cloth)
    clasp(part, brass, hide)
    hood(part, cloth)


def mantle(part, cloth, trim):
    # Fastened short across the front, over both shoulders and down
    # behind the seat. Keep the border the same width even on the back.
    n = 160
    points = []
    faces = []
    tints = []
    profile = [
        # width, depth, level, fraction of extra length down the back, border V
        (30.7, 18.9, 82.3, 1, 0.04),
        (32, 20, 81.6, 1, 0.08),
        (32.7, 20.6, 81.8, 1, 0.35),
        (32.9, 20.66, 82.35, 1, 0.85),
        (32.85, 20.4, 84.4, 1, 2.9),
        (32.6, 20, 86.45, 1, 4.95),
        (32.1, 19.7, 87.6, 0.95, 6.2),
        (31.2, 19.55, 88.4, 0.80, 7.4),
        (30, 19.15, 89.1, 0.61, 8.3),
        (28.8, 18.32, 89.45, 0.48, 9.2),
        (28.1, 18.11, 90.2, 0.35, 10.3),
        (27.4, 18.4, 91.55, 0.21, 11.1),
        (26.5, 18.7, 92.5, 0.15, 11.7),
        (25.8, 18.45, 93.5, 0.09, 12.5),
        (24.3, 17.7, 94.25, 0.04, 13.3),
        (21, 16.3, 95.5, 0, 14.4),
        (18, 15.2, 97, 0, 15.4),
        (15, 13.4, 98, 0, 16.4),
        (9, 9.4, 96, 0, 17.5),
    ]
    for index, (w, d, z, hang, v) in enumerate(profile):
        for i in range(n):
            a = tau * i / n
            side = sin(a)
            front = cos(a)
            back = max(0, -front)
            # A compressed fold either side of the brooch. The cloth pulls
            # up along each shoulder then falls past the elbow.
            length = 4 * side**4 + 25 * back**2 - 3.4 * sin(2 * a) ** 2
            ripple = (
                0.76 * sin(7 * a + v * 0.21)
                + 0.48 * sin(13 * a - v * 0.14)
                + 0.4 * cos(18 * a + 0.15 * v)
            )
            tension = 1 - 0.75 * max(0, front) ** 10
            fold = tension * ripple * (0.64 + 0.62 * back)
            x = (w + fold) * side
            y = -4.6 - (d + fold) * front + 4.5 * back * hang
            level = (
                z
                - length * hang
                + 1.2 * sin(3 * a + 0.24 * v)
                + 0.55 * sin(8 * a - v * 0.16)
            )
            # Scoop the opening under the scarf. Tension runs diagonally
            # from the pin to the high points of each shoulder.
            throat = max(0, front) ** 6 * min(1, max(0, (v - 4.5) / 10))
            crease = v - 5.6 - 5.9 * abs(side) - 0.52 * sin(4 * a)
            pleat = (
                1.5 * exp(-(((crease - 1.1) / 1.04) ** 2))
                - 1.53 * exp(-(((crease - 0.5) / 0.64) ** 2))
                + 0.78 * exp(-(((crease - 3.3) / 0.8) ** 2))
                - 0.64 * exp(-(((crease - 2.4) / 0.62) ** 2))
            )
            level -= 6.72 * throat + 1.6 * max(0, front) ** 12 + 0.54 * pleat
            y += 5.45 * throat - 0.79 * pleat * max(0, front)
            x += side * pleat
            points.append(Vector((x, y, level)))
            tints.append("5a4944" if index == 0 else "ffffff")
            if index:
                start = (index - 1) * n + i
                end = (index - 1) * n + (i + 1) % n
                u0, u1 = (min(k, n - k) * 10 / n + 0.125 for k in (i, i + 1))
                v0 = profile[index - 1][-1] / 18
                v1 = v / 18
                faces.append(
                    (
                        (start, end, end + n, start + n),
                        ((u0, v0), (u1, v0), (u1, v1), (u0, v1)),
                    )
                )

    def cape(i, p):
        return blend("pelvis", "chest", (p.z - 51) / 25)

    part.surface(points, faces, trim, lambda i, p: tints[i], cape)
    # Dark return lining behind the hem. Lift it inside the shoulder,
    # leaving no open edge as the player walks around the camp.
    rings = [points[i : i + n] for i in range(0, len(points), n)]
    lining = []
    for i in [0, 5, 8, 11, 15, 18]:
        lining.append(
            [(p.x * 0.93, p.y * 0.9, p.z - 0.65) if i else tuple(p) for p in rings[i]]
        )
    part.rings(lining[::-1], cloth, "202e35", cape, False)
    # The edge rolls back over the scarf. Drop it behind the braid
    # on her left side before gathering both ends at the brooch.
    for s in (-1, 1):
        path = [
            (1.9, -23.8, 85, 0.85),
            (4.3, -23.35, 86.1, 1.47),
            (7.4, -22.63, 86.92, 1.65),
            (10.4, -21.22, 88.3, 1.58),
            (13.5, -19.21, 90.2, 1.78),
            (15.5, -16.66, 92.8, 2.05),
            (17.5, -13, 94.5, 1.99),
            (17.9, -9, 95.4, 1.66),
            (16.4, -5, 95, 1.5),
            (14, -2, 94, 1.28),
        ]
        part.tube(
            [(s * x, y + (0.6 if s > 0 else 0), z) for x, y, z, r in path],
            [(r * 1.15, r) for x, y, z, r in path],
            cloth,
            "355d69",
            "chest",
            20,
            0.046,
        )

    # A longer underlayer parts above the hands. A separate return edge
    # catches the light when the raised outer flap casts a shadow.
    rows = []
    for lift, offset in [
        (0.65, -1.1),
        (0, -0.36),
        (0.2, 0.06),
        (0.78, 0.1),
        (2, 0.11),
        (4, -0.26),
        (7, -1.1),
        (10, -2.8),
    ]:
        row = []
        for i in range(n):
            a = tau * i / n
            c = cos(a)
            side = sin(a)
            back = max(0, -c)
            depth = (
                1.3 * sin(5 * a + 0.32 * lift)
                + 0.68 * sin(11 * a - 0.31 * lift)
                + 0.34 * cos(16 * a)
            )
            r = offset + 0.6 * depth
            x = (31.6 + r) * side
            y = -5.8 - (17.1 + r) * c + 6 * back
            z = (
                81
                - 9.6 * side**2
                - 24 * back**2
                + lift
                + 1.18 * sin(4 * a)
                + 0.84 * cos(8 * a)
            )
            row.append((x, y, z))
        rows.append(row)

    def tint(i, p):
        return (
            "20323c",
            "385164",
            "72888a",
            "354963",
            "263948",
            "294251",
            "162933",
            "1c3341",
        )[i // n]

    part.rings(rows, cloth, tint, cape, False)
    for j in range(0, n, 2):
        part.tube(
            [rows[k][j] for k in (0, 1, 2, 3)]
            + [Vector(rows[3][j]).lerp(Vector(rows[4][j]), 0.43 + 0.26 * sin(3 * j))],
            [0.1, 0.14, 0.16, 0.12, 0.08],
            cloth,
            "c29759",
            cape,
            6,
        )


def scarf(part, cloth):
    for j, (width, depth, level, tilt, color) in enumerate(
        [
            (15.8, 14.9, 89.95, 1.85, "a14e38"),
            (14.8, 14.35, 92.8, -1.3, "b96247"),
            (13.85, 13.9, 95.3, 1.63, "964230"),
            (12.5, 13.1, 97.8, -0.86, "b65237"),
        ]
    ):
        rows = []
        for lift, extra in [
            (-2.5, -1.3),
            (-1.3, 0.21),
            (-0.35, 0.75),
            (0.45, 0.64),
            (1.4, 0.23),
            (2.1, -1.75),
        ]:
            row = []
            for i in range(72):
                t = tau * i / 72
                a, b = sin(t), cos(t)
                fold = (
                    extra
                    + 0.48 * sin(6 * t + j)
                    + 0.3 * sin(9 * t - 0.55 * j + 0.3 * lift)
                )
                height = (
                    level
                    + tilt * a
                    - 1.65 * b
                    + 1.53 * sin(3 * t + 0.43 * j)
                    + 0.4 * sin(6 * t + 0.33 * j)
                    + lift
                )
                row.append(((width + fold) * a, -9.4 - (depth + fold) * b, height))
            rows.append(row)
        part.rings(rows, cloth, color, "neck")


def clasp(part, brass, hide):
    # Recessed, darkened channel between two raised rims.
    part.rings(
        [
            [
                (r * cos(t), y, 84 + r * sin(t))
                for t in [tau * j / 48 for j in range(48)]
            ]
            for y, r in zip(
                (-21, -24.7, -25.25, -25.63, -25.7, -25.6, -25.18),
                (3.3, 3.84, 3.79, 3.55, 3.3, 3.14, 3),
            )
        ],
        brass,
        "dfae62",
        "chest",
    )
    part.tube(
        [(0, -25.16, 84), (0, -25.27, 84)], [3.1, 3.02], hide, "372621", "chest", 48
    )
    part.tube(
        [(0, -25.23, 84), (0, -25.52, 84), (0, -25.63, 84)],
        [2.7, 2.5, 2.22],
        brass,
        "af7338",
        "chest",
        48,
    )
    part.tube(
        [(0, -25.6, 84), (0, -25.82, 84), (0, -26.42, 84)],
        [1.94, 1.71, 0.24],
        brass,
        "ffcd7f",
        "chest",
        4,
    )


def hood(part, cloth):
    def bind(i, p):
        return blend("neck", "head", (p.z - 95) / 11)

    def drape(t, depth, width, height):
        a, b = cos(t), sin(t)
        fall = max(-b, 0)
        peak = max(b, 0) ** 10
        fold = (
            0.6 * sin(5 * t + depth * 0.2)
            + 0.58 * cos(9 * t - depth * 0.17)
            + 0.25 * sin(14 * t - 0.22 * depth)
        )
        # Lower sides sit loose against the neck and turn behind the braid.
        r = width * (1 + 0.29 * fall - 0.08 * b) + fold * (0.31 + fall)
        x = a * r
        y = depth + (
            1.75 * fall + 3.5 * fall**4 - 1.65 * peak + 0.45 * sin(5 * t)
        ) * min(1, max(0, -depth / 16))
        z = 110 + b * (height + fold * 0.49 + 1.4 * peak + 5.6 * fall)
        return Vector((x, y + 5 * fall * max(0, depth / 10), z))

    profile = [
        (10, 3, 4),
        (9, 8, 9),
        (7, 11, 12),
        (4, 13.8, 14.3),
        (0.2, 14.9, 15.7),
        (-4, 15.1, 16.6),
        (-8.5, 14.5, 16.8),
        (-11, 14.3, 16.4),
        (-14.6, 14.6, 16.5),
        (-16.7, 14.35, 16.4),
        (-18.4, 13.95, 16.2),
        (-19.4, 13.77, 16.18),
        (-20.45, 13.8, 16.38),
        (-21.3, 13.58, 16.29),
        (-21.62, 13.1, 15.99),
        (-21.5, 12.6, 15.5),
        (-21, 12.28, 15.26),
        (-19.5, 12.05, 15),
        (-16, 11.82, 14.9),
        (-11, 11.7, 14.7),
        (-5, 11.36, 14.1),
        (1.15, 9.8, 11.5),
        (4, 6, 8),
    ]
    n = 96
    rows = [[drape(tau * i / n, *p) for i in range(n)] for p in profile]

    def dye(i, p):
        j = i // n
        return "638c90" if j in (13, 14) else "487081" if j < 15 else "202630"

    part.rings(rows, cloth, dye, bind)
    for j in range(34):
        a = tau * (j + 0.09 * sin(j)) / 34
        if sin(a) < -0.78:
            continue
        stitch = [
            drape(a + 0.007 * (k - 2), *profile[i])
            for k, i in enumerate((11, 12, 13, 14, 15, 16, 17))
        ]
        for k, p in enumerate(stitch):
            p += Vector(
                (cos(a) * cos(0.54 * k), -sin(0.54 * k), sin(a) * cos(0.54 * k))
            ) * (0.12 if k in (1, 2, 3, 4, 5) else -0.2)
        part.tube(
            stitch, [0.12, 0.17, 0.16, 0.17, 0.16, 0.17, 0.12], cloth, "e4c583", bind, 6
        )


def leg(part, s, side, cloth, hide):
    x, y, _ = seated_knee(s)
    calf, foot = "calf_" + side, "foot_" + side

    # Ease a diagonal crease from hip into knee. The back seam flattens
    # against the seat top, and the front bunches above the boot cuff.
    rows = []
    for j, (cx, cy, z, w, d, angle) in enumerate(
        [
            (17, y, 33, 7, 7, 0),
            (17, y, 36, 7.2, 7, 0),
            (17, y, 37, 9, 8.5, 0),
            (17, y, 38, 8.6, 8.1, 0),
            (17, y, 39.5, 8, 7.8, 0.05),
            (17, y, 40, 8.7, 9.2, 0.2),
            (17, y, 42, 9, 9, 0.35),
            (17, y, 44, 8.6, 8.9, 0.5),
            (17, y, 45, 9.5, 9.7, 0.8),
            (17, y, 45.8, 9.5, 10, 1.12),
            (17, y + 1, 46, 9.8, 10.2, 1.35),
            (16, y + 4, 46.5, 9.6, 9.7, 1.5),
            (16, y + 7, 47, 9, 9.5, 1.57),
            (15.5, y + 9, 47, 9.2, 9.8, 1.57),
            (15, y + 10, 47.5, 9.7, 10.2, 1.57),
            (14, y + 12, 47.9, 9.4, 9.5, 1.57),
            (13.2, (y + 12) * 0.8, 48.4, 9.4, 9.9, 1.57),
            (12, (y + 12) * 0.61, 49, 10.5, 10.7, 1.57),
            (11, (y + 12) * 0.53, 49.5, 10, 10, 1.57),
            (11, (y + 12) * 0.41, 50, 11, 10.7, 1.57),
            (10, -4, 50, 11.5, 10.6, 1.57),
            (9, 4, 50, 11, 10.8, 1.57),
            (8, 10, 49, 9, 9, 1.57),
        ]
    ):
        row = []
        for i in range(48):
            a = tau * i / 48
            fold = 0.5 * sin(6 * a + 0.34 * j + s) + 0.27 * cos(10 * a - 0.6 * j)
            gather = 1.28 * sin(2 * a + 0.39 * j) + 0.4 * cos(5 * a)
            depth = (d + fold) * sin(a)
            px = s * cx + (w + fold) * cos(a)
            py = cy + depth * cos(angle) + gather * sin(angle)
            pz = z - depth * sin(angle) + gather * cos(angle)
            if py > -15:
                pz = max(39.7, pz)
            row.append((px, py, pz))
        rows.append(row)
    part.rings(rows, cloth, "474c55", "thigh_" + side)
    # Mended knees. Run the seam over the crown of each leg, turning
    # towards the outside as the cloth is tucked into the gaiter.
    seam = []
    for j, row in enumerate(rows):
        a = round(36 + 1.9 * s + 0.7 * sin(0.3 * j))
        seam.append(Vector(row[a]))
    part.tube(seam, [0.17] * len(seam), cloth, "766155", "thigh_" + side, 7)
    for j in range(1, len(seam) - 1):
        start = seam[j].lerp(seam[j + 1], 0.33)
        end = seam[j].lerp(seam[j + 1], 0.65)
        part.tube(
            [
                start + Vector((-0.35, 0, 0)),
                (start + end) * 0.5 + Vector((0, -0.14, 0.18)),
                end + Vector((0.35, 0, 0)),
            ],
            [0.11, 0.12, 0.09],
            cloth,
            "b49772",
            "thigh_" + side,
            6,
        )

    part.tube(
        [(x, y, z) for z in (7, 10, 12, 14, 16, 19, 25, 31, 34)],
        [6, 6.7, 6.9, 6.1, 6.7, 6.8, 7.1, 7.6, 7.8],
        hide,
        "523938",
        calf,
        36,
        0.035,
    )
    for low, high, r, c in [
        (27, 35, 9, "8d5637"),
        (34, 36, 9.45, "b08358"),
        (26, 28, 8.36, "664234"),
    ]:
        part.tube(
            [(x, y, z) for z in (low, low + 0.42, high - 0.42, high)],
            [r - 0.8, r - 0.47, r, r - 0.6],
            hide,
            c,
            calf,
            40,
            0.018,
        )
    for direction in (-1, 1):
        part.tube(
            [
                (
                    x + (6.86 + 0.64 * i / 80) * cos(t),
                    y + (6.86 + 0.64 * i / 80) * sin(t),
                    14 + 14 * i / 80,
                )
                for i in range(81)
                for t in [direction * tau * i / 40]
            ],
            [0.55] * 81,
            hide,
            "ac7854",
            calf,
            8,
        )
    boot: list[tuple[str, list[tuple[float, float, float, float]]]] = [
        ("342420", [(0, 6.4, 14, 6), (1.9, 6.8, 14.2, 6), (2.3, 6.6, 13.9, 6)]),
        ("ad7b4e", [(2, 6.7, 13.9, 6), (2.45, 6.84, 14.1, 6), (2.8, 6.4, 14, 6)]),
        (
            "734633",
            [
                (2, 6.5, 14, 6),
                (4.5, 6.6, 14, 6),
                (6.2, 6.5, 13.4, 5.8),
                (7.6, 6.4, 12, 5),
                (9, 6.4, 9, 2.7),
                (11, 6.4, 7.5, 1),
                (14, 6, 7, 0),
            ],
        ),
    ]
    for color, profile in boot:
        part.rings(
            [
                [
                    (
                        x + rx * cos(t) * (1 - 0.105 * sin(t)),
                        y - offset + ry * sin(t),
                        z,
                    )
                    for t in [tau * j / 36 for j in range(36)]
                ]
                for z, rx, ry, offset in profile
            ],
            hide,
            color,
            foot,
        )


def sleeve(part, s, side, cloth):
    _, _, elbow = seated_elbow(s)
    rows = []
    # Rucked-up shirt. Swing the seam forward through the elbow into
    # the cuff so the end is hidden inside either dressing.
    for j, (x, y, z, r, pitch) in enumerate(
        [
            (18, -5, 90, 7.8, 0),
            (20, -5, 83, 7, 0),
            (21, -6, 80, 7.32, 0),
            (21.5, -6, 78, 8.3, 0),
            (22, -6, 76.7, 7.7, 0.03),
            (22, -6, 76, 7.2, 0.07),
            (22, -6, 75.2, 8, 0.12),
            (22, -6, 74, 8.4, 0.15),
            (22, -6, 73, 7, 0.18),
            (22, -6, 72, 7.4, 0.21),
            (22, -6, elbow + 4, 7.95, 0.28),
            (22.4, -7, elbow + 2, 7.33, 0.42),
            (22.4, -8, elbow + 1, 7.5, 0.66),
            (22.1, -9, elbow, 7.85, 0.92),
            (22, -10, elbow, 7.6, 1.06),
            (21.8, -12, elbow, 7.1, 1.2),
            (21, -13.4, elbow, 7.58, 1.36),
            (20, -14.5, elbow, 7.16, 1.43),
            (19.9, -15.4, elbow, 7.24, 1.45),
            (19.6, -16.3, elbow, 6.31, 1.53),
            (19, -17.4, elbow, 5.43, 1.57),
        ]
    ):
        row = []
        for i in range(48):
            a = tau * i / 48
            radius = (
                r + 0.48 * sin(6 * a + 0.31 * j + s) + 0.19 * sin(11 * a - 0.65 * j)
            )
            sag = 1.45 * sin(2 * a + 0.23 * j) + 0.52 * cos(3 * a - 0.45 * j)
            row.append(
                (
                    s * x + radius * cos(a),
                    y - radius * sin(a) * cos(pitch) - sag * sin(pitch),
                    z + radius * sin(a) * sin(pitch) - sag * cos(pitch),
                )
            )
        rows.append(row)
    part.rings(rows, cloth, "927866", "arm_" + side)


def weave(part, wear=0.8):
    """Bake seamless colour, DX tangent normals and roughness per 18 cm swatch."""
    size = 512
    v, u = np.indices((size, size)) / size
    rng = np.random.default_rng(63)

    def noise(cells, height=None):
        # Interpolate wrapped dye pools so the weave tiles across large panels.
        grid = rng.standard_normal((height or cells, cells))
        x, y = u * cells, v * len(grid)
        i, j = x.astype(int), y.astype(int)
        a, b = x - i, y - j
        right = (i + 1) % cells
        below = (j + 1) % len(grid)
        return (1 - b) * ((1 - a) * grid[j, i] + a * grid[j, right]) + b * (
            (1 - a) * grid[below, i] + a * grid[below, right]
        )

    def save(label, r, g, b):
        image = bpy.data.images.new(label, size, size, is_data=True)
        pixels = np.stack((r, g, b, np.ones_like(u)), axis=-1).astype("float32")
        image.pixels.foreach_set(pixels.clip(0, 1).ravel())
        image.filepath_raw = str(part.output / (label + ".png"))
        image.file_format = "PNG"
        image.save()

    def swatch(label, color, relief, roughness, metal=0):
        def slope(axis):
            return np.roll(relief, 1, axis) - np.roll(relief, -1, axis)

        x, y = slope(1), -slope(0)
        k = 0.5 / np.sqrt(1 + x * x + y * y)
        save(
            label + "Dye",
            *(color.transpose(2, 0, 1) if color.ndim == 3 else (color, color, color)),
        )
        save(label + "Normal", 0.5 + x * k, 0.5 + y * k, 0.5 + k)
        save(label + "Roughness", roughness, roughness, roughness)
        return part.material(
            label,
            label + "Roughness",
            metal,
            texture=label + "Dye",
            normal=label + "Normal",
        )

    nap = noise(145) * 0.9 + noise(370) * 0.6
    clouds = noise(7) * 0.7 + noise(34) * 0.5
    scuff = np.maximum(0, noise(15, 180) + noise(39) - 1.1) * wear
    creases = np.exp(-abs(noise(6, 12) + 0.09 * noise(20)) * 8)
    warp = np.sin(tau * 64 * u + 0.5 * noise(20, 10))
    weft = np.sin(tau * 64 * v + 0.5 * noise(10, 20))
    yarn = warp * weft + 0.2 * np.cos(tau * 128 * (u - v))
    wool = swatch(
        "Wool",
        0.79 + 0.135 * nap + 0.1 * clouds + 0.14 * yarn + 0.18 * scuff - 0.12 * creases,
        0.28 * yarn + 0.15 * nap + 0.18 * clouds - 0.4 * creases,
        0.83 + 0.07 * nap + 0.06 * clouds,
    )
    grain = noise(64) + 0.7 * nap
    hide = swatch(
        "Leather",
        0.74 + 0.08 * grain + 0.13 * clouds + 0.22 * scuff - 0.14 * creases,
        0.1 * grain + 0.25 * scuff - 0.52 * creases,
        0.52 + 0.06 * grain + 0.11 * clouds - 0.12 * scuff,
    )
    tarnish = wear * np.maximum(0, clouds + 0.5 * nap)
    brass = swatch(
        "Brass",
        0.98 - 0.22 * tarnish - 0.08 * nap,
        0.046 * nap + 0.08 * scuff,
        0.28 + 0.17 * tarnish + 0.06 * nap,
        0.84,
    )
    # The folded mantle hem occupies the bottom quarter of each swatch.
    # Closely spaced diagonal dashes fill each chevron with gold thread.
    x = (u * 12) % 1
    y = 18 * v
    d = abs((u * 4) % 1 - 0.72 + 0.234 * abs(y - 2.78))
    stripe = np.clip((0.079 - d) * 60, 0, 1) * np.clip(
        (1.47 - abs(y - 2.78)) * 24, 0, 1
    )
    thread = np.clip((0.105 - abs(x - 0.34 - 0.26 * y)) * 44, 0, 1) * np.clip(
        (1.04 - y) * 32, 0, 1
    )
    floss = (stripe + thread) * (0.9 + 0.1 * np.sin(tau * (u * 112 + v * 24)))
    edge = np.exp(-(((y - 0.38) / 0.16) ** 2))
    fray = wear * np.exp(-y) * (0.36 * clouds + 0.35 * nap)

    def rgb(hex_color):
        return np.array([int(hex_color[i : i + 2], 16) / 255 for i in (0, 2, 4)])

    teal = rgb("3b6d80")
    gold = rgb("f1c984")
    dye = (teal + (gold - teal) * floss[:, :, None]) * (
        0.85
        + 0.14 * nap
        + 0.1 * clouds
        + 0.16 * yarn
        + 0.17 * scuff
        - 0.1 * creases
        + 0.3 * edge
        + fray
    )[:, :, None]
    trim = swatch(
        "Embroidery",
        dye,
        0.26 * yarn + 0.145 * nap + 0.2 * clouds + 1.3 * floss + 0.68 * edge,
        0.82 + 0.08 * clouds - 0.13 * floss,
    )
    return wool, hide, brass, trim
