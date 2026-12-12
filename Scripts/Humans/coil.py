"""A pinned three-strand coronet, soft silver temples and a fitted fillet."""

from math import tau, sin, cos
from mathutils import Vector
from Humans.coat import stud
from Humans.surfaces import finish


def build(part, hair, locks, card):
    figure = part.figure

    def place(x, y, z):
        return figure.face(figure.pivot + Vector((x, y, z)))

    def loop(a, r, height):
        # Rise clear of the brows and fall behind the ears towards the nape.
        return place(
            r * 8.54 * sin(a),
            -0.94 - r * 10.12 * cos(a),
            height + 3.06 * cos(a) + 0.28 * sin(3 * a),
        )

    crown = []
    for j in range(22):
        row = []
        t = j / 21
        for i in range(96):
            a = tau * i / 96
            z0 = -3.9 + 10.92 * max(0, cos(a)) ** 1.17
            z = z0 + (14.9 - z0) * t
            r = max(0.026, 1 - max(0, (z - 6.7) / 8.2) ** 2) ** 0.5
            r *= 1.012 + 0.017 * sin(23 * a - 3 * t) + 0.012 * sin(37 * a + 2 * t)
            row.append(place(8.53 * r * sin(a), -0.78 - 10.19 * r * cos(a), z))
        crown.append(row)
    part.rings(crown, hair, "aeafb2", "head")

    # Each lock weaves across the other two and ducks under the next.
    # Start and finish behind the head. Lay a lighter fibre on each lock.
    for i, shade in enumerate(("d8dbe2", "b5bbc4", "faf7e8")):
        path = []
        streak = []
        for k in range(289):
            a = tau * (k / 288 - 0.5)
            phase = 6 * a + tau * i / 3
            r = 0.945 + 0.123 * sin(2 * phase)
            z = 7.52 + 1.48 * sin(phase)
            path.append(loop(a, r, z))
            streak.append(loop(a, r + 0.121, z + 0.39))
        part.tube(path, [1.28] * len(path), hair, shade, "head", 14, 0.044)
        part.tube(streak, [0.091] * len(path), hair, "fffce9", "head", 6)

    for side in (-1, 1):
        # Wisps part over the forehead and escape beside each ear.
        for i in range(13):
            t = i / 12
            shade = ("dedad6", "acaeb3", "fffbed", "a5a6a8")[i % 4]
            knots = [
                (-1.3, -9.31, 7.44, 0.9),
                (side * (1.8 + t), -10.93 + 0.48 * t, 6.96 + 0.81 * t, 1.52),
                (side * (4.8 + t), -9.49 + 0.31 * t, 6.15 + 1.07 * t, 1.72),
                (side * (6.34 + t), -7.31 + 0.64 * t, 4.56 + 1.41 * t, 2),
                (side * (7.01 + 0.7 * t), -5.76 + 0.74 * t, 2.8 + 0.69 * t, 1.72),
                (side * (7.36 + 0.84 * t), -4.95 + 0.9 * t, 1.31, 0.31),
            ]
            card(part, locks, [(*place(x, y, z), w) for x, y, z, w in knots], shade)
            knots = [
                (side * 7.86, -4.4, 4.88, 1.2),
                (side * (7.2 + 1.58 * t), -5.4 + 0.78 * t, 2.84, 1.37),
                (side * (6.42 + 2.11 * t), -6.26 + 0.86 * t, 0.45 + 0.43 * sin(i), 1.3),
                (
                    side * (6.47 + 2.41 * t),
                    -6.91 + 0.93 * t,
                    -1.87 + 1.03 * cos(i),
                    0.87,
                ),
                (side * (6 + 2.24 * t), -6.77 + 0.74 * t, -3.61 + 0.8 * sin(i), 0.67),
                (
                    side * (5.91 + 1.89 * t),
                    -5.07 + 0.92 * t,
                    -5.83 + 1.48 * sin(i),
                    0.11,
                ),
            ]
            card(part, locks, [(*place(x, y, z), w) for x, y, z, w in knots], shade)

    if "fillet" not in part.spec["accessories"]:
        return
    wool = finish(part, "wool")
    brass = finish(part, "brass")
    angles = [tau * i / 96 for i in range(96)]
    rows = [
        [loop(a, r, z) for a in angles]
        for r, z in [
            (1, 3.66),
            (1.089, 3.74),
            (1.106, 4.18),
            (1.106, 5.61),
            (1.08, 5.83),
            (0.98, 5.83),
        ]
    ]
    part.rings(rows, wool, "364663", "head", caps=False)
    for row in (rows[2], rows[3]):
        part.tube(row + row[:1], [0.154] * 97, brass, "e1ae62", "head", 8)
    for i in range(-5, 6):
        a = tau * i / 17
        normal = loop(a, 1, 4.9) - loop(a, 0, 4.9)
        stud(part, brass, loop(a, 1.11, 4.9), normal, "head", 0.87 if i == 0 else 0.49)
